// Pack decoded, linear mip planes as rectangles, preserving odd extents.
// The shader wraps within each rectangle, then uses filtered image reads.
// HDR lighting keeps its original discrete cells and probability table.
#include "internal.h"

void bs_vk_free_atlas(Vulkan *v) {
  Atlas *a=&v->atlas;
  if (a->sampler) v->fn.DestroySampler(v->device,a->sampler,NULL);
  if (a->view) v->fn.DestroyImageView(v->device,a->view,NULL);
  if (a->image) v->fn.DestroyImage(v->device,a->image,NULL);
  bs_vk_release(v,a->memory);
  bs_vk_free(v,&a->metadata);
  bs_vk_free(v,&a->records);
  bs_vk_free(v,&a->upload);
  *a=(Atlas){0};
}

static void transition(Vulkan *v,bool ready) {
  VkImageMemoryBarrier change={
    .sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
    .oldLayout=ready ? VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL : VK_IMAGE_LAYOUT_UNDEFINED,
    .newLayout=ready ? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL : VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
    .srcAccessMask=ready ? VK_ACCESS_TRANSFER_WRITE_BIT : 0,
    .dstAccessMask=ready ? VK_ACCESS_SHADER_READ_BIT : VK_ACCESS_TRANSFER_WRITE_BIT,
    .srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,
    .image=v->atlas.image,.subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1}};
  v->fn.CmdPipelineBarrier(v->cmd,ready ? BS_TRANSFER : VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                            ready ? BS_COMPUTE : BS_TRANSFER,0,0,NULL,0,NULL,1,&change);
}

static const char *texture(Vulkan *v,unsigned width,unsigned height) {
  Atlas *a=&v->atlas;
  VkImageCreateInfo image={
    .sType=VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,.imageType=VK_IMAGE_TYPE_2D,
    .format=VK_FORMAT_R32G32B32A32_SFLOAT,.extent={width,height,1},.mipLevels=1,.arrayLayers=1,
    .samples=VK_SAMPLE_COUNT_1_BIT,.tiling=VK_IMAGE_TILING_OPTIMAL,
    .usage=VK_IMAGE_USAGE_TRANSFER_DST_BIT|VK_IMAGE_USAGE_SAMPLED_BIT,
    .sharingMode=VK_SHARING_MODE_EXCLUSIVE,.initialLayout=VK_IMAGE_LAYOUT_UNDEFINED};
  VkImage handle=NULL;
  BS_VK(v->fn.CreateImage(v->device,&image,NULL,&handle));
  a->image=handle;
  VkMemoryRequirements req;
  v->fn.GetImageMemoryRequirements(v->device,a->image,&req);
  BS_CHECK(bs_vk_allocate(v,req,false,false,&a->memory));
  BS_VK(v->fn.BindImageMemory(v->device,a->image,a->memory,0));
  VkImageViewCreateInfo view={
    .sType=VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,.image=a->image,.viewType=VK_IMAGE_VIEW_TYPE_2D,
    .format=image.format,.subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1}};
  VkImageView result=NULL;
  BS_VK(v->fn.CreateImageView(v->device,&view,NULL,&result));
  a->view=result;
  // One physical mip, addressed directly in texels. Pixel centers stay
  // exact even at the edge of two adjacent, odd-sized mip rectangles.
  VkSamplerCreateInfo sampler={
    .unnormalizedCoordinates=VK_TRUE,
    .sType=VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,.magFilter=VK_FILTER_LINEAR,.minFilter=VK_FILTER_LINEAR,
    .mipmapMode=VK_SAMPLER_MIPMAP_MODE_NEAREST,.addressModeU=VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
    .addressModeV=VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,.addressModeW=VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE};
  VkSampler filter=NULL;
  BS_VK(v->fn.CreateSampler(v->device,&sampler,NULL,&filter));
  a->sampler=filter;
  transition(v,false);
  VkBufferImageCopy copy={.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,1},.imageExtent=image.extent};
  v->fn.CmdCopyBufferToImage(v->cmd,a->upload.handle,a->image,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,1,&copy);
  transition(v,true);
  return NULL;
}

// A descriptor followed by at most 15 mip rectangles per role.
static const Mips *role(const Maps *maps,unsigned j) {
  const Image *im=maps->images+j/2;
  return (im->active&(1u<<(j%2))) ? &im->role[j%2] : NULL;
}

static size_t arrange(const Maps *m,V4 *meta,unsigned width) {
  size_t y=0;
  unsigned x=0,row=0;
  for (unsigned j=0;j<2*m->used;j++) {
    const Mips *p=role(m,j);
    if (!p) continue;
    unsigned w=p->width,h=p->height;
    meta[BS_MAP_PLANES*j]=(V4){w,h,p->levels,0};
    for (unsigned k=0;k<p->levels;k++) {
      if (x+w>width) { x=0; y+=row; row=0; }
      meta[BS_MAP_PLANES*j+1+k]=(V4){x,y,w,h};
      if (h>row) row=h;
      x+=w;
      w=(w+1)/2; h=(h+1)/2;
    }
  }
  return y+row ? y+row : 1;
}

const char *bs_vk_atlas(Vulkan *v,const World *w,uint64_t owner) {
  Atlas *a=&v->atlas;
  const Maps *m=w->maps;
  const Dome *d=w->dome;
  int sky=d ? d->source : 0;
  uint64_t sky_stamp=d ? d->stamp : 0;
  if (a->owner==owner && a->version==m->version && a->sky==sky && a->sky_stamp==sky_stamp) return NULL;
  bs_vk_free_atlas(v);
  a->offset=BS_MAP_PLANES*2*m->used;
  size_t cells=d ? (size_t)d->width*d->height : 0;
  size_t bytes=(a->offset+cells+1)*sizeof(V4);
  BS_CHECK(bs_vk_buffer(v,&a->records,bytes,VK_BUFFER_USAGE_TRANSFER_SRC_BIT,true));
  BS_CHECK(bs_vk_buffer(v,&a->metadata,bytes,BS_STORAGE|VK_BUFFER_USAGE_TRANSFER_DST_BIT,false));
  V4 *meta=a->records.host;
  memset(meta,0,bytes);
  for (size_t i=0;i<cells;i++) meta[a->offset+i]=(V4){d->pixels[i].x,d->pixels[i].y,d->pixels[i].z,d->cdf[i]};
  meta[a->offset+cells]=(V4){0,0,0,1};
  unsigned width=1,limit=v->properties.limits.maxImageDimension2D;
  size_t pixels=0;
  for (unsigned j=0;j<2*m->used;j++) {
    const Mips *p=role(m,j);
    if (!p) continue;
    if (p->width>width) width=p->width;
    pixels+=(size_t)p->width*p->height;
  }
  if (width>limit) return "Vulkan texture exceeds maximum image width";
  while (width<limit && (size_t)width*width<pixels) width=width>limit/2 ? limit : 2*width;
  size_t height=arrange(m,meta,width);
  if (height>limit) { width=limit; height=arrange(m,meta,width); }
  if (height>limit) return "Vulkan texture atlas exceeds device image extent";
  BS_CHECK(bs_vk_buffer(v,&a->upload,height*width*sizeof(V4),VK_BUFFER_USAGE_TRANSFER_SRC_BIT,true));
  V4 *out=a->upload.host;
  memset(out,0,a->upload.size);
  for (unsigned j=0;j<2*m->used;j++) {
    const Mips *p=role(m,j);
    if (!p) continue;
    for (unsigned k=0;k<p->levels;k++) {
      V4 rect=meta[BS_MAP_PLANES*j+1+k];
      unsigned x=rect.x,y=rect.y,n=rect.z,h=rect.w;
      const V *src=p->pixels[k];
      for (unsigned r=0;r<h;r++) for (unsigned i=0;i<n;i++) {
        V c=*src++;
        out[(size_t)(y+r)*width+x+i]=(V4){c.x,c.y,c.z,1};
      }
    }
  }
  VkBufferCopy copy={0,0,bytes};
  v->fn.CmdCopyBuffer(v->cmd,a->records.handle,a->metadata.handle,1,&copy);
  bs_vk_barrier(v,BS_TRANSFER,VK_ACCESS_TRANSFER_WRITE_BIT,BS_COMPUTE,VK_ACCESS_SHADER_READ_BIT);
  BS_CHECK(texture(v,width,height));
  a->owner=owner;
  a->version=m->version;
  a->sky=sky;
  a->sky_stamp=sky_stamp;
  return NULL;
}

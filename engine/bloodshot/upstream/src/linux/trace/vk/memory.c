#include "internal.h"

const char *bs_vk_begin(Vulkan *v) {
  unsigned i=v->submitted%Ring;
  v->cmd=v->commands[i];
  if (v->submitted>=Ring) {
    BS_VK(v->fn.WaitForFences(v->device,1,&v->fences[i],1,UINT64_MAX));
    BS_VK(v->fn.ResetFences(v->device,1,&v->fences[i]));
    BS_VK(v->fn.ResetCommandBuffer(v->cmd,0));
  }
  VkCommandBufferBeginInfo begin={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
                                  .flags=VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
  BS_VK(v->fn.BeginCommandBuffer(v->cmd,&begin));
  return NULL;
}

const char *bs_vk_submit(Vulkan *v) {
  BS_VK(v->fn.EndCommandBuffer(v->cmd));
  VkSubmitInfo submit={.sType=VK_STRUCTURE_TYPE_SUBMIT_INFO,
                       .commandBufferCount=1,.pCommandBuffers=&v->cmd};
  BS_VK(v->fn.QueueSubmit(v->queue,1,&submit,v->fences[v->submitted%Ring]));
  v->submitted++;
  return NULL;
}

void bs_vk_barrier(Vulkan *v,uint32_t src,uint32_t access,uint32_t dst,uint32_t need) {
  VkMemoryBarrier b={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER,.srcAccessMask=access,.dstAccessMask=need};
  v->fn.CmdPipelineBarrier(v->cmd,src,dst,0,1,&b,0,NULL,0,NULL);
}

const char *bs_vk_allocate(Vulkan *v,VkMemoryRequirements req,bool host,bool address,VkDeviceMemory *mem) {
  if (req.size>v->maxAllocation) return "Vulkan memory allocation size exceeded";
  if (v->allocations>=v->properties.limits.maxMemoryAllocationCount)
    return "Vulkan memory allocation count exceeded";
  uint32_t need=host ? VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT :
                       VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
  VkMemoryAllocateFlagsInfo flags={.sType=VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO,
                                   .flags=VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT};
  // Keep readback and the retained mesh copies in cacheable memory when
  // available. On discrete adapters the first coherent heap may be PCIe.
  for (unsigned pass=0;pass<=(unsigned)host;pass++) {
    uint32_t desired=need|(host && !pass ? VK_MEMORY_PROPERTY_HOST_CACHED_BIT : 0);
    for (unsigned i=0;i<v->memory.memoryTypeCount;i++) {
      if (!(req.memoryTypeBits&(1u<<i)) || (v->memory.memoryTypes[i].propertyFlags&desired)!=desired) continue;
      if (req.size>v->memory.memoryHeaps[v->memory.memoryTypes[i].heapIndex].size) continue;
      VkMemoryAllocateInfo info={.sType=VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .pNext=address ? &flags : NULL,.allocationSize=req.size,.memoryTypeIndex=i};
      VkDeviceMemory allocation=NULL;
      if (!v->fn.AllocateMemory(v->device,&info,NULL,&allocation)) {
        v->allocations++;
        *mem=allocation;
        return NULL;
      }
    }
  }
  return host ? "Vulkan cannot allocate coherent host memory" : "Vulkan cannot allocate device memory";
}

// Each slot has a fixed usage for its lifetime. Call only when previous
// submissions using the old allocation have completed.
const char *bs_vk_buffer(Vulkan *v,Buffer *b,size_t bytes,uint32_t usage,bool host) {
  if (bytes && b->size>=bytes) return NULL;
  // AS scratch needs storage usage but is never bound to a descriptor.
  if (!bytes || (b!=&v->geo.scratch && (usage&BS_STORAGE) && bytes>v->properties.limits.maxStorageBufferRange))
    return "Vulkan storage buffer size outside device limits";
  bs_vk_free(v,b);
  VkBufferCreateInfo info={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=bytes,
                           .usage=usage,.sharingMode=VK_SHARING_MODE_EXCLUSIVE};
  VkBuffer buffer=NULL;
  BS_VK(v->fn.CreateBuffer(v->device,&info,NULL,&buffer));
  b->handle=buffer;
  VkMemoryRequirements req;
  v->fn.GetBufferMemoryRequirements(v->device,b->handle,&req);
  BS_CHECK(bs_vk_allocate(v,req,host,(usage&BS_ADDRESS)!=0,&b->memory));
  BS_VK(v->fn.BindBufferMemory(v->device,b->handle,b->memory,0));
  if (host) {
    void *p=NULL;
    BS_VK(v->fn.MapMemory(v->device,b->memory,0,bytes,0,&p));
    b->host=p;
  }
  if (usage&BS_ADDRESS) {
    VkBufferDeviceAddressInfo addr={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=b->handle};
    b->address=v->fn.GetBufferDeviceAddress(v->device,&addr);
    if (!b->address) return "missing Vulkan buffer device address";
  }
  b->size=bytes;
  return NULL;
}

void bs_vk_release(Vulkan *v,VkDeviceMemory memory) {
  if (!memory) return;
  v->fn.FreeMemory(v->device,memory,NULL);
  v->allocations--;
}

void bs_vk_free(Vulkan *v,Buffer *b) {
  if (b->host) v->fn.UnmapMemory(v->device,b->memory);
  if (b->handle) v->fn.DestroyBuffer(v->device,b->handle,NULL);
  bs_vk_release(v,b->memory);
  *b=(Buffer){0};
}

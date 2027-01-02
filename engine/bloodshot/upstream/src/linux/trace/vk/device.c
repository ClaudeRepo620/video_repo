// Vulkan 1.2, compute only. No surface, presentation queue, graphics API,
// import library or SDK is required by the executable.
#include "internal.h"
#include <stdio.h>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <dlfcn.h>
// On older glibc these may only be available via a transitive libdl.
// Preserve a working CPU fallback when the loader itself is absent.
#ifdef __GLIBC__
#if !__GLIBC_PREREQ(2,34)
#pragma weak dlopen
#pragma weak dlsym
#pragma weak dlclose
#define BS_OPTIONAL_DL
#endif
#endif
#endif

static PFN_vkGetInstanceProcAddr open_loader(Vulkan *v) {
#ifdef _WIN32
  v->module=LoadLibraryExA("vulkan-1.dll",NULL,LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!v->module) return NULL;
  return (PFN_vkGetInstanceProcAddr)(void *)GetProcAddress(v->module,"vkGetInstanceProcAddr");
#else
#ifdef BS_OPTIONAL_DL
  if (!dlopen || !dlsym || !dlclose) return NULL;
#endif
  v->module=dlopen("libvulkan.so.1",RTLD_NOW|RTLD_LOCAL);
  if (!v->module) return NULL;
  return (PFN_vkGetInstanceProcAddr)dlsym(v->module,"vkGetInstanceProcAddr");
#endif
}

static const char *const required[]={
  VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME,VK_KHR_RAY_QUERY_EXTENSION_NAME,
  VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME,VK_KHR_DEFERRED_HOST_OPERATIONS_EXTENSION_NAME
};
enum { Extensions=sizeof required/sizeof *required };

static bool supported(Vulkan *v,VkPhysicalDevice gpu) {
  uint32_t n=0;
  if (v->fn.EnumerateDeviceExtensionProperties(gpu,NULL,&n,NULL) || !n) return false;
  VkExtensionProperties *props=calloc(n,sizeof *props);
  if (!props) return false;
  bool ok=!v->fn.EnumerateDeviceExtensionProperties(gpu,NULL,&n,props);
  for (unsigned j=0;ok && j<Extensions;j++) {
    ok=false;
    for (unsigned k=0;k<n;k++) if (!strcmp(props[k].extensionName,required[j])) { ok=true; break; }
  }
  free(props);
  return ok;
}

static bool family(Vulkan *v,VkPhysicalDevice gpu,unsigned *which) {
  uint32_t n=0;
  v->fn.GetPhysicalDeviceQueueFamilyProperties(gpu,&n,NULL);
  VkQueueFamilyProperties *queues=calloc(n,sizeof *queues);
  if (!queues) return false;
  v->fn.GetPhysicalDeviceQueueFamilyProperties(gpu,&n,queues);
  unsigned i=0;
  while (i<n && !(queues[i].queueFlags&VK_QUEUE_COMPUTE_BIT)) i++;
  free(queues);
  *which=i;
  return i<n;
}

static const char *choose(Vulkan *v,VkPhysicalDevice gpu,bool force,unsigned *index) {
  VkPhysicalDeviceProperties2 props={.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
  v->fn.GetPhysicalDeviceProperties2(gpu,&props);
  VkPhysicalDeviceProperties *p=&props.properties;
  bool hardware=p->deviceType==VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ||
                p->deviceType==VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU;
  if (!hardware && !force) return "software or non-hardware adapter";
  if (p->apiVersion<VK_API_VERSION_1_2 || !supported(v,gpu))
    return "requires Vulkan 1.2, KHR acceleration structures, ray query, device addresses and deferred host operations";
  if (p->limits.maxPerStageDescriptorStorageBuffers<8 || p->limits.maxDescriptorSetStorageBuffers<8)
    return "Vulkan device needs eight compute storage descriptors";
  VkFormatProperties format;
  v->fn.GetPhysicalDeviceFormatProperties(gpu,VK_FORMAT_R32G32B32_SFLOAT,&format);
  if (!(format.bufferFeatures&VK_FORMAT_FEATURE_ACCELERATION_STRUCTURE_VERTEX_BUFFER_BIT_KHR))
    return "Vulkan does not support float3 acceleration structure vertices";
  v->fn.GetPhysicalDeviceFormatProperties(gpu,VK_FORMAT_R32G32B32A32_SFLOAT,&format);
  uint32_t requiredImage=VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT|VK_FORMAT_FEATURE_TRANSFER_DST_BIT|
                         VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
  if ((format.optimalTilingFeatures&requiredImage)!=requiredImage)
    return "Vulkan requires linearly filterable RGBA32F images";
  if (!family(v,gpu,index)) return "no Vulkan compute queue";
  VkPhysicalDeviceBufferDeviceAddressFeatures address={
    .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES};
  VkPhysicalDeviceAccelerationStructureFeaturesKHR accel={
    .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR,.pNext=&address};
  VkPhysicalDeviceRayQueryFeaturesKHR query={
    .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR,.pNext=&accel};
  VkPhysicalDeviceFeatures2 features={.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,.pNext=&query};
  v->fn.GetPhysicalDeviceFeatures2(gpu,&features);
  if (!address.bufferDeviceAddress || !accel.accelerationStructure || !query.rayQuery)
    return "Vulkan rayQuery, accelerationStructure or bufferDeviceAddress feature unavailable";
  // Enable only what the shader and AS builds actually use.
  address=(VkPhysicalDeviceBufferDeviceAddressFeatures){
    .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES,.bufferDeviceAddress=1};
  accel=(VkPhysicalDeviceAccelerationStructureFeaturesKHR){
    .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR,.pNext=&address,.accelerationStructure=1};
  v->limits=(VkPhysicalDeviceAccelerationStructurePropertiesKHR){
    .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR};
  VkPhysicalDeviceMaintenance3Properties maintenance={
    .sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_3_PROPERTIES,.pNext=&v->limits};
  props.pNext=&maintenance;
  v->fn.GetPhysicalDeviceProperties2(gpu,&props);
  v->maxAllocation=maintenance.maxMemoryAllocationSize;
  float priority=1;
  VkDeviceQueueCreateInfo q={.sType=VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
    .queueFamilyIndex=*index,.queueCount=1,.pQueuePriorities=&priority};
  VkDeviceCreateInfo dev={.sType=VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,.pNext=&query,
    .queueCreateInfoCount=1,.pQueueCreateInfos=&q,.enabledExtensionCount=Extensions,.ppEnabledExtensionNames=required};
  VkDevice device=NULL;
  BS_VK(v->fn.CreateDevice(gpu,&dev,NULL,&device));
  v->device=device;
  v->gpu=gpu;
  v->properties=*p;
  v->software=!hardware;
  v->fn.GetPhysicalDeviceMemoryProperties(gpu,&v->memory);
  return NULL;
}

static const char *discover(Vulkan *v,bool force,unsigned *queue) {
  uint32_t n=0;
  if (v->fn.EnumeratePhysicalDevices(v->instance,&n,NULL) || !n) return "no Vulkan physical device (check ICD)";
  VkPhysicalDevice *gpus=calloc(n,sizeof *gpus);
  if (!gpus) return "cannot enumerate Vulkan devices";
  const char *error="no available Vulkan ray query adapter";
  if (v->fn.EnumeratePhysicalDevices(v->instance,&n,gpus)==VK_SUCCESS) {
    for (unsigned pass=0;pass<=force && error;pass++)
      for (unsigned i=0;i<n && error;i++) error=choose(v,gpus[i],pass!=0,queue);
  }
  free(gpus);
  return error;
}

const char *bs_vk_device(Vulkan *v,bool force) {
  PFN_vkGetInstanceProcAddr proc=open_loader(v);
  if (!proc) return "Vulkan loader unavailable";
  PFN_vkCreateInstance create=(PFN_vkCreateInstance)proc(NULL,"vkCreateInstance");
  if (!create) return "Vulkan missing vkCreateInstance";
  VkApplicationInfo app={.sType=VK_STRUCTURE_TYPE_APPLICATION_INFO,.pApplicationName="Bloodshot",
                         .apiVersion=VK_API_VERSION_1_2};
  VkInstanceCreateInfo info={.sType=VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,.pApplicationInfo=&app};
  VkInstance instance=NULL;
  if (create(&info,NULL,&instance)) return "cannot create Vulkan 1.2 instance (check ICD)";
  v->instance=instance;
#define LOAD(name) if (!(v->fn.name=(PFN_vk##name)proc(v->instance,"vk" #name))) return "missing vk" #name;
  BS_INSTANCE(LOAD)
#undef LOAD
  unsigned queue=0;
  BS_CHECK(discover(v,force,&queue));
#define LOAD(name) if (!(v->fn.name=(PFN_vk##name)v->fn.GetDeviceProcAddr(v->device,"vk" #name))) return "missing vk" #name;
  BS_DEVICE(LOAD)
#undef LOAD
  v->fn.GetDeviceQueue(v->device,queue,0,&v->queue);
  VkCommandPoolCreateInfo pool={.sType=VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
    .flags=VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,.queueFamilyIndex=queue};
  VkCommandPool commands=NULL;
  BS_VK(v->fn.CreateCommandPool(v->device,&pool,NULL,&commands));
  v->pool=commands;
  VkCommandBufferAllocateInfo alloc={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
    .commandPool=v->pool,.level=VK_COMMAND_BUFFER_LEVEL_PRIMARY,.commandBufferCount=Ring};
  BS_VK(v->fn.AllocateCommandBuffers(v->device,&alloc,v->commands));
  VkFenceCreateInfo fence={.sType=VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
  for (unsigned i=0;i<Ring;i++) {
    VkFence handle=NULL;
    BS_VK(v->fn.CreateFence(v->device,&fence,NULL,&handle));
    v->fences[i]=handle;
  }
  if (getenv("BLOODSHOT_GPU_INFO")) fprintf(stderr,"trace: vulkan %s, driver %u, VK_KHR_ray_query\n",
                                            v->properties.deviceName,v->properties.driverVersion);
  return NULL;
}

void bs_vk_close(Vulkan *v) {
  if (v->device && v->fn.DestroyDevice) {
    if (v->queue) {
      v->fn.DeviceWaitIdle(v->device);
      if (v->pool) v->fn.DestroyCommandPool(v->device,v->pool,NULL);
      for (unsigned i=0;i<Ring;i++) if (v->fences[i]) v->fn.DestroyFence(v->device,v->fences[i],NULL);
      bs_vk_free_pipeline(v);
      bs_vk_free_geometry(v);
      bs_vk_free_atlas(v);
      bs_vk_free(v,&v->camera);
      bs_vk_free(v,&v->draws);
      bs_vk_free(v,&v->frame);
      bs_vk_free(v,&v->lookup);
      bs_vk_free(v,&v->tables);
      bs_vk_free(v,&v->pixels);
      bs_vk_free(v,&v->read);
      bs_vk_free(v,&v->aux);
    }
    v->fn.DestroyDevice(v->device,NULL);
  }
  if (v->instance && v->fn.DestroyInstance) v->fn.DestroyInstance(v->instance,NULL);
  if (v->module) {
#ifdef _WIN32
    FreeLibrary(v->module);
#else
    dlclose(v->module);
#endif
  }
  *v=(Vulkan){0};
}

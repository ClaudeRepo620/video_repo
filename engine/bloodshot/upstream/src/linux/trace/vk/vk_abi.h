// Minimal self-contained Vulkan 1.2 + KHR acceleration-structure/ray-query ABI
// for 64-bit Linux and Windows. Typedefs only (no loader, no SDK dependency).
// Handwritten from the Khronos Vulkan specification.
#pragma once

#include "vk_abi_enums.h"
#include "vk_abi_structs.h"
#include "vk_abi_khr.h"

typedef void (VKAPI_PTR *PFN_vkVoidFunction)(void);

// Instance and physical device entry points.
typedef PFN_vkVoidFunction (VKAPI_PTR *PFN_vkGetInstanceProcAddr)(
    VkInstance instance, const char *pName);
typedef VkResult (VKAPI_PTR *PFN_vkCreateInstance)(
    const VkInstanceCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkInstance *pInstance);
typedef void (VKAPI_PTR *PFN_vkDestroyInstance)(
    VkInstance instance, const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkEnumeratePhysicalDevices)(
    VkInstance instance, uint32_t *pPhysicalDeviceCount,
    VkPhysicalDevice *pPhysicalDevices);
typedef void (VKAPI_PTR *PFN_vkGetPhysicalDeviceProperties2)(
    VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties2 *pProperties);
typedef void (VKAPI_PTR *PFN_vkGetPhysicalDeviceFeatures2)(
    VkPhysicalDevice physicalDevice, VkPhysicalDeviceFeatures2 *pFeatures);
typedef void (VKAPI_PTR *PFN_vkGetPhysicalDeviceQueueFamilyProperties)(
    VkPhysicalDevice physicalDevice, uint32_t *pQueueFamilyPropertyCount,
    VkQueueFamilyProperties *pQueueFamilyProperties);
typedef void (VKAPI_PTR *PFN_vkGetPhysicalDeviceMemoryProperties)(
    VkPhysicalDevice physicalDevice,
    VkPhysicalDeviceMemoryProperties *pMemoryProperties);
typedef void (VKAPI_PTR *PFN_vkGetPhysicalDeviceFormatProperties)(
    VkPhysicalDevice physicalDevice, VkFormat format,
    VkFormatProperties *pFormatProperties);
typedef VkResult (VKAPI_PTR *PFN_vkEnumerateDeviceExtensionProperties)(
    VkPhysicalDevice physicalDevice, const char *pLayerName,
    uint32_t *pPropertyCount, VkExtensionProperties *pProperties);

// Device and queue entry points.
typedef VkResult (VKAPI_PTR *PFN_vkCreateDevice)(
    VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkDevice *pDevice);
typedef PFN_vkVoidFunction (VKAPI_PTR *PFN_vkGetDeviceProcAddr)(
    VkDevice device, const char *pName);
typedef void (VKAPI_PTR *PFN_vkDestroyDevice)(
    VkDevice device, const VkAllocationCallbacks *pAllocator);
typedef void (VKAPI_PTR *PFN_vkGetDeviceQueue)(
    VkDevice device, uint32_t queueFamilyIndex, uint32_t queueIndex,
    VkQueue *pQueue);
typedef VkResult (VKAPI_PTR *PFN_vkQueueSubmit)(
    VkQueue queue, uint32_t submitCount, const VkSubmitInfo *pSubmits,
    VkFence fence);
typedef VkResult (VKAPI_PTR *PFN_vkQueueWaitIdle)(VkQueue queue);
typedef VkResult (VKAPI_PTR *PFN_vkDeviceWaitIdle)(VkDevice device);

// Memory and buffer entry points.
typedef VkResult (VKAPI_PTR *PFN_vkAllocateMemory)(
    VkDevice device, const VkMemoryAllocateInfo *pAllocateInfo,
    const VkAllocationCallbacks *pAllocator, VkDeviceMemory *pMemory);
typedef void (VKAPI_PTR *PFN_vkFreeMemory)(
    VkDevice device, VkDeviceMemory memory,
    const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkMapMemory)(
    VkDevice device, VkDeviceMemory memory, VkDeviceSize offset,
    VkDeviceSize size, VkMemoryMapFlags flags, void **ppData);
typedef void (VKAPI_PTR *PFN_vkUnmapMemory)(
    VkDevice device, VkDeviceMemory memory);
typedef VkResult (VKAPI_PTR *PFN_vkCreateBuffer)(
    VkDevice device, const VkBufferCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkBuffer *pBuffer);
typedef void (VKAPI_PTR *PFN_vkDestroyBuffer)(
    VkDevice device, VkBuffer buffer, const VkAllocationCallbacks *pAllocator);
typedef void (VKAPI_PTR *PFN_vkGetBufferMemoryRequirements)(
    VkDevice device, VkBuffer buffer,
    VkMemoryRequirements *pMemoryRequirements);
typedef VkResult (VKAPI_PTR *PFN_vkBindBufferMemory)(
    VkDevice device, VkBuffer buffer, VkDeviceMemory memory,
    VkDeviceSize memoryOffset);
typedef VkDeviceAddress (VKAPI_PTR *PFN_vkGetBufferDeviceAddress)(
    VkDevice device, const VkBufferDeviceAddressInfo *pInfo);

// Image, image view, and sampler entry points.
typedef VkResult (VKAPI_PTR *PFN_vkCreateImage)(
    VkDevice device, const VkImageCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkImage *pImage);
typedef void (VKAPI_PTR *PFN_vkDestroyImage)(
    VkDevice device, VkImage image, const VkAllocationCallbacks *pAllocator);
typedef void (VKAPI_PTR *PFN_vkGetImageMemoryRequirements)(
    VkDevice device, VkImage image,
    VkMemoryRequirements *pMemoryRequirements);
typedef VkResult (VKAPI_PTR *PFN_vkBindImageMemory)(
    VkDevice device, VkImage image, VkDeviceMemory memory,
    VkDeviceSize memoryOffset);
typedef VkResult (VKAPI_PTR *PFN_vkCreateImageView)(
    VkDevice device, const VkImageViewCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkImageView *pView);
typedef void (VKAPI_PTR *PFN_vkDestroyImageView)(
    VkDevice device, VkImageView imageView,
    const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkCreateSampler)(
    VkDevice device, const VkSamplerCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkSampler *pSampler);
typedef void (VKAPI_PTR *PFN_vkDestroySampler)(
    VkDevice device, VkSampler sampler,
    const VkAllocationCallbacks *pAllocator);

// Acceleration structure entry points (VK_KHR_acceleration_structure).
typedef VkResult (VKAPI_PTR *PFN_vkCreateAccelerationStructureKHR)(
    VkDevice device, const VkAccelerationStructureCreateInfoKHR *pCreateInfo,
    const VkAllocationCallbacks *pAllocator,
    VkAccelerationStructureKHR *pAccelerationStructure);
typedef void (VKAPI_PTR *PFN_vkDestroyAccelerationStructureKHR)(
    VkDevice device, VkAccelerationStructureKHR accelerationStructure,
    const VkAllocationCallbacks *pAllocator);
typedef void (VKAPI_PTR *PFN_vkGetAccelerationStructureBuildSizesKHR)(
    VkDevice device, VkAccelerationStructureBuildTypeKHR buildType,
    const VkAccelerationStructureBuildGeometryInfoKHR *pBuildInfo,
    const uint32_t *pMaxPrimitiveCounts,
    VkAccelerationStructureBuildSizesInfoKHR *pSizeInfo);
typedef VkDeviceAddress (VKAPI_PTR *PFN_vkGetAccelerationStructureDeviceAddressKHR)(
    VkDevice device, const VkAccelerationStructureDeviceAddressInfoKHR *pInfo);
typedef void (VKAPI_PTR *PFN_vkCmdBuildAccelerationStructuresKHR)(
    VkCommandBuffer commandBuffer, uint32_t infoCount,
    const VkAccelerationStructureBuildGeometryInfoKHR *pInfos,
    const VkAccelerationStructureBuildRangeInfoKHR *const *ppBuildRangeInfos);

// Synchronization and command buffer entry points.
typedef VkResult (VKAPI_PTR *PFN_vkCreateFence)(
    VkDevice device, const VkFenceCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkFence *pFence);
typedef void (VKAPI_PTR *PFN_vkDestroyFence)(
    VkDevice device, VkFence fence, const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkWaitForFences)(
    VkDevice device, uint32_t fenceCount, const VkFence *pFences,
    VkBool32 waitAll, uint64_t timeout);
typedef VkResult (VKAPI_PTR *PFN_vkResetFences)(
    VkDevice device, uint32_t fenceCount, const VkFence *pFences);
typedef VkResult (VKAPI_PTR *PFN_vkCreateCommandPool)(
    VkDevice device, const VkCommandPoolCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkCommandPool *pCommandPool);
typedef void (VKAPI_PTR *PFN_vkDestroyCommandPool)(
    VkDevice device, VkCommandPool commandPool,
    const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkAllocateCommandBuffers)(
    VkDevice device, const VkCommandBufferAllocateInfo *pAllocateInfo,
    VkCommandBuffer *pCommandBuffers);
typedef VkResult (VKAPI_PTR *PFN_vkResetCommandBuffer)(
    VkCommandBuffer commandBuffer, VkCommandBufferResetFlags flags);
typedef VkResult (VKAPI_PTR *PFN_vkBeginCommandBuffer)(
    VkCommandBuffer commandBuffer, const VkCommandBufferBeginInfo *pBeginInfo);
typedef VkResult (VKAPI_PTR *PFN_vkEndCommandBuffer)(
    VkCommandBuffer commandBuffer);
typedef void (VKAPI_PTR *PFN_vkCmdPipelineBarrier)(
    VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask,
    VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags,
    uint32_t memoryBarrierCount, const VkMemoryBarrier *pMemoryBarriers,
    uint32_t bufferMemoryBarrierCount,
    const VkBufferMemoryBarrier *pBufferMemoryBarriers,
    uint32_t imageMemoryBarrierCount,
    const VkImageMemoryBarrier *pImageMemoryBarriers);
typedef void (VKAPI_PTR *PFN_vkCmdCopyBuffer)(
    VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkBuffer dstBuffer,
    uint32_t regionCount, const VkBufferCopy *pRegions);
typedef void (VKAPI_PTR *PFN_vkCmdCopyBufferToImage)(
    VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage,
    VkImageLayout dstImageLayout, uint32_t regionCount,
    const VkBufferImageCopy *pRegions);

// Descriptor, shader, pipeline, and dispatch entry points.
typedef VkResult (VKAPI_PTR *PFN_vkCreateDescriptorSetLayout)(
    VkDevice device, const VkDescriptorSetLayoutCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkDescriptorSetLayout *pSetLayout);
typedef void (VKAPI_PTR *PFN_vkDestroyDescriptorSetLayout)(
    VkDevice device, VkDescriptorSetLayout descriptorSetLayout,
    const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkCreateDescriptorPool)(
    VkDevice device, const VkDescriptorPoolCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkDescriptorPool *pDescriptorPool);
typedef void (VKAPI_PTR *PFN_vkDestroyDescriptorPool)(
    VkDevice device, VkDescriptorPool descriptorPool,
    const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkAllocateDescriptorSets)(
    VkDevice device, const VkDescriptorSetAllocateInfo *pAllocateInfo,
    VkDescriptorSet *pDescriptorSets);
typedef void (VKAPI_PTR *PFN_vkUpdateDescriptorSets)(
    VkDevice device, uint32_t descriptorWriteCount,
    const VkWriteDescriptorSet *pDescriptorWrites,
    uint32_t descriptorCopyCount, const VkCopyDescriptorSet *pDescriptorCopies);
typedef VkResult (VKAPI_PTR *PFN_vkCreatePipelineLayout)(
    VkDevice device, const VkPipelineLayoutCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkPipelineLayout *pPipelineLayout);
typedef void (VKAPI_PTR *PFN_vkDestroyPipelineLayout)(
    VkDevice device, VkPipelineLayout pipelineLayout,
    const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkCreateShaderModule)(
    VkDevice device, const VkShaderModuleCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkShaderModule *pShaderModule);
typedef void (VKAPI_PTR *PFN_vkDestroyShaderModule)(
    VkDevice device, VkShaderModule shaderModule,
    const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkCreateComputePipelines)(
    VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount,
    const VkComputePipelineCreateInfo *pCreateInfos,
    const VkAllocationCallbacks *pAllocator, VkPipeline *pPipelines);
typedef void (VKAPI_PTR *PFN_vkDestroyPipeline)(
    VkDevice device, VkPipeline pipeline,
    const VkAllocationCallbacks *pAllocator);
typedef VkResult (VKAPI_PTR *PFN_vkCreatePipelineCache)(
    VkDevice device, const VkPipelineCacheCreateInfo *pCreateInfo,
    const VkAllocationCallbacks *pAllocator, VkPipelineCache *pPipelineCache);
typedef VkResult (VKAPI_PTR *PFN_vkGetPipelineCacheData)(
    VkDevice device, VkPipelineCache pipelineCache, size_t *pDataSize,
    void *pData);
typedef void (VKAPI_PTR *PFN_vkDestroyPipelineCache)(
    VkDevice device, VkPipelineCache pipelineCache,
    const VkAllocationCallbacks *pAllocator);
typedef void (VKAPI_PTR *PFN_vkCmdBindPipeline)(
    VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint,
    VkPipeline pipeline);
typedef void (VKAPI_PTR *PFN_vkCmdBindDescriptorSets)(
    VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint,
    VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount,
    const VkDescriptorSet *pDescriptorSets, uint32_t dynamicOffsetCount,
    const uint32_t *pDynamicOffsets);
typedef void (VKAPI_PTR *PFN_vkCmdPushConstants)(
    VkCommandBuffer commandBuffer, VkPipelineLayout layout,
    VkShaderStageFlags stageFlags, uint32_t offset, uint32_t size,
    const void *pValues);
typedef void (VKAPI_PTR *PFN_vkCmdDispatch)(
    VkCommandBuffer commandBuffer, uint32_t groupCountX, uint32_t groupCountY,
    uint32_t groupCountZ);

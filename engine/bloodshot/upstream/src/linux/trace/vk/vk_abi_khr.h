// Self-contained VK_KHR_acceleration_structure and VK_KHR_ray_query ABI
// structures and unions (64-bit Linux and Windows).
// Handwritten from the Khronos Vulkan specification; no SDK dependency.
#pragma once

#include "vk_abi_enums.h"

typedef union VkDeviceOrHostAddressKHR {
  VkDeviceAddress deviceAddress;
  void *hostAddress;
} VkDeviceOrHostAddressKHR;

typedef union VkDeviceOrHostAddressConstKHR {
  VkDeviceAddress deviceAddress;
  const void *hostAddress;
} VkDeviceOrHostAddressConstKHR;

typedef struct VkTransformMatrixKHR {
  float matrix[3][4];
} VkTransformMatrixKHR;

typedef struct VkAabbPositionsKHR {
  float minX;
  float minY;
  float minZ;
  float maxX;
  float maxY;
  float maxZ;
} VkAabbPositionsKHR;

typedef struct VkAccelerationStructureInstanceKHR {
  VkTransformMatrixKHR transform;
  uint32_t instanceCustomIndex : 24;
  uint32_t mask : 8;
  uint32_t instanceShaderBindingTableRecordOffset : 24;
  VkGeometryInstanceFlagsKHR flags : 8;
  uint64_t accelerationStructureReference;
} VkAccelerationStructureInstanceKHR;

typedef struct VkAccelerationStructureGeometryTrianglesDataKHR {
  VkStructureType sType;
  const void *pNext;
  VkFormat vertexFormat;
  VkDeviceOrHostAddressConstKHR vertexData;
  VkDeviceSize vertexStride;
  uint32_t maxVertex;
  VkIndexType indexType;
  VkDeviceOrHostAddressConstKHR indexData;
  VkDeviceOrHostAddressConstKHR transformData;
} VkAccelerationStructureGeometryTrianglesDataKHR;

typedef struct VkAccelerationStructureGeometryAabbsDataKHR {
  VkStructureType sType;
  const void *pNext;
  VkDeviceOrHostAddressConstKHR data;
  VkDeviceSize stride;
} VkAccelerationStructureGeometryAabbsDataKHR;

typedef struct VkAccelerationStructureGeometryInstancesDataKHR {
  VkStructureType sType;
  const void *pNext;
  VkBool32 arrayOfPointers;
  VkDeviceOrHostAddressConstKHR data;
} VkAccelerationStructureGeometryInstancesDataKHR;

typedef union VkAccelerationStructureGeometryDataKHR {
  VkAccelerationStructureGeometryTrianglesDataKHR triangles;
  VkAccelerationStructureGeometryAabbsDataKHR aabbs;
  VkAccelerationStructureGeometryInstancesDataKHR instances;
} VkAccelerationStructureGeometryDataKHR;

typedef struct VkAccelerationStructureGeometryKHR {
  VkStructureType sType;
  const void *pNext;
  VkGeometryTypeKHR geometryType;
  VkAccelerationStructureGeometryDataKHR geometry;
  VkGeometryFlagsKHR flags;
} VkAccelerationStructureGeometryKHR;

typedef struct VkAccelerationStructureBuildGeometryInfoKHR {
  VkStructureType sType;
  const void *pNext;
  VkAccelerationStructureTypeKHR type;
  VkBuildAccelerationStructureFlagsKHR flags;
  VkBuildAccelerationStructureModeKHR mode;
  VkAccelerationStructureKHR srcAccelerationStructure;
  VkAccelerationStructureKHR dstAccelerationStructure;
  uint32_t geometryCount;
  const VkAccelerationStructureGeometryKHR *pGeometries;
  const VkAccelerationStructureGeometryKHR *const *ppGeometries;
  VkDeviceOrHostAddressKHR scratchData;
} VkAccelerationStructureBuildGeometryInfoKHR;

typedef struct VkAccelerationStructureBuildRangeInfoKHR {
  uint32_t primitiveCount;
  uint32_t primitiveOffset;
  uint32_t firstVertex;
  uint32_t transformOffset;
} VkAccelerationStructureBuildRangeInfoKHR;

typedef struct VkAccelerationStructureBuildSizesInfoKHR {
  VkStructureType sType;
  const void *pNext;
  VkDeviceSize accelerationStructureSize;
  VkDeviceSize updateScratchSize;
  VkDeviceSize buildScratchSize;
} VkAccelerationStructureBuildSizesInfoKHR;

typedef struct VkAccelerationStructureCreateInfoKHR {
  VkStructureType sType;
  const void *pNext;
  VkAccelerationStructureCreateFlagsKHR createFlags;
  VkBuffer buffer;
  VkDeviceSize offset;
  VkDeviceSize size;
  VkAccelerationStructureTypeKHR type;
  VkDeviceAddress deviceAddress;
} VkAccelerationStructureCreateInfoKHR;

typedef struct VkAccelerationStructureDeviceAddressInfoKHR {
  VkStructureType sType;
  const void *pNext;
  VkAccelerationStructureKHR accelerationStructure;
} VkAccelerationStructureDeviceAddressInfoKHR;

typedef struct VkWriteDescriptorSetAccelerationStructureKHR {
  VkStructureType sType;
  const void *pNext;
  uint32_t accelerationStructureCount;
  const VkAccelerationStructureKHR *pAccelerationStructures;
} VkWriteDescriptorSetAccelerationStructureKHR;

typedef struct VkPhysicalDeviceAccelerationStructureFeaturesKHR {
  VkStructureType sType;
  void *pNext;
  VkBool32 accelerationStructure;
  VkBool32 accelerationStructureCaptureReplay;
  VkBool32 accelerationStructureIndirectBuild;
  VkBool32 accelerationStructureHostCommands;
  VkBool32 descriptorBindingAccelerationStructureUpdateAfterBind;
} VkPhysicalDeviceAccelerationStructureFeaturesKHR;

typedef struct VkPhysicalDeviceAccelerationStructurePropertiesKHR {
  VkStructureType sType;
  void *pNext;
  uint64_t maxGeometryCount;
  uint64_t maxInstanceCount;
  uint64_t maxPrimitiveCount;
  uint32_t maxPerStageDescriptorAccelerationStructures;
  uint32_t maxPerStageDescriptorUpdateAfterBindAccelerationStructures;
  uint32_t maxDescriptorSetAccelerationStructures;
  uint32_t maxDescriptorSetUpdateAfterBindAccelerationStructures;
  uint32_t minAccelerationStructureScratchOffsetAlignment;
} VkPhysicalDeviceAccelerationStructurePropertiesKHR;

typedef struct VkPhysicalDeviceRayQueryFeaturesKHR {
  VkStructureType sType;
  void *pNext;
  VkBool32 rayQuery;
} VkPhysicalDeviceRayQueryFeaturesKHR;

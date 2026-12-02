#pragma once

#include <cstdint>
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>

namespace shadow_map {

constexpr uint32_t MAP_SIZE = 2048;

struct ShadowMap {
    VkImage image = VK_NULL_HANDLE;
    VmaAllocation allocation = VK_NULL_HANDLE;

    VkImageView image_view = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE;

    VkFormat format = VK_FORMAT_UNDEFINED;
};

bool create(VmaAllocator allocator, ShadowMap& map);
void destroy(VmaAllocator allocator, ShadowMap& map);

}
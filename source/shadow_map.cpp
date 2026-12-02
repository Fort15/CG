#include "shadow_map.hpp"
#include "graphics_internal.hpp"

#include <iostream>

namespace shadow_map {

bool create(VmaAllocator allocator, ShadowMap& map) {
    auto& context = graphics::internal::context;

    const VkFormat candidates[] = {
        VK_FORMAT_D32_SFLOAT,
        VK_FORMAT_D16_UNORM
    };

    for (VkFormat format : candidates) {
        VkFormatProperties properties{};

        vkGetPhysicalDeviceFormatProperties(
            context.physical_device,
            format,
            &properties
        );

        const VkFormatFeatureFlags required =
            VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT |
            VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT |
            VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;

        if ((properties.optimalTilingFeatures & required) == required) {
            map.format = format;
            break;
        }
    }

    if (map.format == VK_FORMAT_UNDEFINED) {
        std::cerr << "No supported shadow map format\n";
        return false;
    }

    const VkImageCreateInfo image_info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = map.format,
        .extent = {
            .width = MAP_SIZE,
            .height = MAP_SIZE,
            .depth = 1
        },
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT |
                 VK_IMAGE_USAGE_SAMPLED_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
    };

    const VmaAllocationCreateInfo alloc_info = {
        .usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE
    };

    if (vmaCreateImage(allocator, &image_info, &alloc_info,
                       &map.image, &map.allocation, nullptr) != VK_SUCCESS) {
        std::cerr << "Failed to create shadow map image\n";
        return false;
    }

    const VkImageViewCreateInfo view_info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = map.image,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = map.format,
        .subresourceRange = {
            .aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        },
    };

    if (vkCreateImageView(context.device, &view_info, nullptr, &map.image_view) != VK_SUCCESS) {
        std::cerr << "Failed to create shadow image view\n";
        destroy(allocator, map);
        return false;
    }

    const VkSamplerCreateInfo sampler_info = {
        .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
        .magFilter = VK_FILTER_LINEAR,
        .minFilter = VK_FILTER_LINEAR,
        .mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST,
        .addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER,
        .addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER,
        .addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER,
        .anisotropyEnable = VK_FALSE,
        .compareEnable = VK_TRUE,
        .compareOp = VK_COMPARE_OP_LESS,
        .minLod = 0.0f,
        .maxLod = 0.0f,
        .borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE,
        .unnormalizedCoordinates = VK_FALSE,
    };

    if (vkCreateSampler(context.device, &sampler_info, nullptr, &map.sampler) != VK_SUCCESS) {
        std::cerr << "Failed to create shadow sampler\n";
        destroy(allocator, map);
        return false;
    }

    std::cout << "Shadow map created: " << MAP_SIZE << "x" << MAP_SIZE << '\n';

    return true;
}

void destroy(VmaAllocator allocator, ShadowMap& map) {
    auto& context = graphics::internal::context;

    if (map.sampler != VK_NULL_HANDLE) {
        vkDestroySampler(context.device, map.sampler, nullptr);
    }

    if (map.image_view != VK_NULL_HANDLE) {
        vkDestroyImageView(context.device, map.image_view, nullptr);
    }

    if (map.image != VK_NULL_HANDLE) {
        vmaDestroyImage(allocator, map.image, map.allocation);
    }

    map = {};
}

} // namespace shadow_map

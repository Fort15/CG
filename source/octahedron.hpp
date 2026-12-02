#pragma once

#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>

#include <cstdint>

namespace octahedron {

constexpr uint32_t FLOOR_FIRST_INDEX = 24;
constexpr uint32_t FLOOR_INDEX_COUNT = 6;

struct Vertex {
    float position[3];
    float normal[3];
    float color[3];
    float uv[2];
};

extern const uint32_t index_count;

bool createBuffers(VmaAllocator allocator);
void destroyBuffers(VmaAllocator allocator);

VkBuffer getVertexBuffer();
VkBuffer getIndexBuffer();

} // namespace octahedron
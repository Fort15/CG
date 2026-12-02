#version 450 core

layout(location = 0) in vec3 in_position;

layout(std140, set = 0, binding = 0) uniform SceneUniforms {
    mat4 view_projection;
    vec4 camera_position;
    vec4 light_direction;
    vec4 light_color;
    vec4 ambient_color;
    uvec4 point_light_count;
    uvec4 spot_light_count;
    mat4 shadow_projection;
} scene;

layout(std140, set = 1, binding = 0) uniform ModelUniforms {
    mat4 model;
    vec4 albedo;
    vec4 specular;
    vec4 params;
} model_data;

void main() {
    vec4 world_pos = model_data.model * vec4(in_position, 1.0);

    gl_Position = scene.shadow_projection * world_pos;
}
//
// Created by sanya on 19.01.2026.
//

#ifndef FOREST_NORMAL_SHADER_H
#define FOREST_NORMAL_SHADER_H



const char vertex_shader_source[] =
        R"(#version 330 core

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform sampler2DShadow shadow_map;
uniform mat4 shadow_projection;

layout (location = 0) in vec3 in_position;
layout (location = 1) in vec3 in_normal;
layout (location = 2) in vec2 in_texcoord;

out vec3 position;
out vec3 normal;
out vec3 in_pos;
out vec2 texcoord;
void main()
{
    in_pos = in_position;
    position = (model * vec4(in_position, 1.0)).xyz;
    gl_Position = projection * view * vec4(position, 1.0);
    normal = normalize(mat3(model) * in_normal);
    texcoord = in_texcoord;
}
)";



const char fragment_shader_source[] =
        R"(#version 330 core
uniform sampler2DShadow shadow_map;

uniform sampler2D smplr;
uniform sampler2D alpha;
uniform mat4 shadow_projection;

in vec3 in_pos;
uniform vec3 camera_position;

uniform vec3 sun_direction;
uniform vec3 sun_color;
uniform float glossiness;
uniform float roughness;
uniform int has_texture;

in vec3 position;
in vec3 normal;
in vec2 texcoord;
layout (location = 0) out vec4 out_color;

vec3 diffuse(vec3 direction, vec3 albedo) {
    return albedo * max(0.0, dot(normal, direction));
}

vec3 specular(vec3 direction, vec3 albedo) {
    vec3 reflected_direction = 2.0 * normal * dot(normal, direction) - direction;
    vec3 view_direction = normalize(camera_position - position);
    float power = 1 / (roughness * roughness) - 1;
    return albedo * glossiness * pow(max(0.0, dot(reflected_direction, view_direction)), power);
}

vec3 phong(vec3 direction, vec3 albedo) {
    return diffuse(direction, albedo) + specular(direction, albedo);
}


vec3 test_shadow(vec4 shadow_coord, vec3 albedo, sampler2DShadow curr_shadow_map) {
    if (abs(shadow_coord.x) < 1.0 && abs(shadow_coord.y) < 1.0) {
        float shadow_depth = shadow_coord.z * 0.5 + 0.5;
        vec2 shadow_texcoord = shadow_coord.xy * 0.5 + 0.5;
        return sun_color * phong(sun_direction, albedo) * texture(curr_shadow_map, vec3(shadow_texcoord, shadow_depth - 0.003));
    }
    else {
        return sun_color * phong(sun_direction, albedo);
    }
}

void main()
{
    if (texture(smplr, texcoord).a < 0.5) {
        out_color = vec4(1,0,0,1);
        return;
    }
    vec3 albedo = texture(smplr, texcoord).rgb;
    float ambient_light = 0.2;
    vec3 color = albedo * ambient_light;
    vec4 shadow_coord0 = shadow_projection * vec4(in_pos, 1.0);
    shadow_coord0 /= shadow_coord0.w;

    vec3 shine = vec3(0, 0, 0);
    int N = 0;
    for (int x = -N; x <= N; x++) {
        for (int y = -N; y <= N; y++) {
            vec4 shadow_coord = shadow_coord0 + vec4(0.01 * x, 0.01 * y, 0, 0);
            shine += test_shadow(shadow_coord, albedo, shadow_map);
        }
    }
    vec3 view_direction = normalize(camera_position - position);

    color += shine / ((2 * N + 1) * (2 * N + 1));
    out_color = vec4(color, 1.0);
}
)";

#endif //FOREST_NORMAL_SHADER_H
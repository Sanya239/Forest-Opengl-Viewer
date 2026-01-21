//
// Created by sanya on 19.01.2026.
//

#ifndef FOREST_BILLBOARD_SHADER_H
#define FOREST_BILLBOARD_SHADER_H


const char billboard_vertex_shader_source[] =
        R"(#version 330 core
            layout (location = 0) in vec3 in_position;
            layout (location = 1) in float in_size;
            layout (location = 2) in vec3 in_base_color;
            layout (location = 3) in float in_rotation;
            
            out vec3 out_position;
            out float out_size;
            out vec3 out_base_color;
            out float out_rotation;
            
            void main()
            {
                gl_Position = vec4(in_position, 1.0);
                out_position = in_position;
                out_size = in_size;
                out_base_color = in_base_color;
                out_rotation = in_rotation;
            }
            )";

const char billboard_geometry_shader_source[] =
        R"(#version 330 core
            uniform mat4 model;
            uniform mat4 view;
            uniform mat4 projection;
            uniform vec3 camera_position;

            layout (points) in;
            layout (triangle_strip, max_vertices = 4) out;

            in vec3 out_position[];
            in float out_size[];
            in vec3 out_base_color[];
            in float out_rotation[];

            out vec2 texcoord;
            out vec3 in_pos;
            out vec3 in_base_color;
            flat out int texture_layer;

            void main()
            {
                vec3 center = out_position[0];
                float size = out_size[0];
                vec3 base_color = out_base_color[0];
                float rotation = out_rotation[0];
                
                in_pos = center;
                vec3 to_camera = normalize(camera_position - center);

                vec3 up = (abs(to_camera.y) < 0.999) ? vec3(0, 1, 0) : vec3(1, 0, 0);
                vec3 x = normalize(cross(up, to_camera));
                vec3 y = normalize(cross(to_camera, x));

                float cos_r = cos(rotation);
                float sin_r = sin(rotation);
                vec3 x_rotated = x * cos_r - y * sin_r;
                vec3 y_rotated = x * sin_r + y * cos_r;
               // x = x_rotated;
                //y = y_rotated;


                vec3 to_camera_flat = normalize(vec3(to_camera.x, 0, to_camera.z));
                float azimuth = atan(to_camera_flat.z, to_camera_flat.x) + rotation;

                if (azimuth < 0.0) azimuth += 6.28318530718;

                int azimuth_index = int(mod(floor(azimuth / (6.28318530718 / 8.0)), 8.0));
                
                float elevation = asin(to_camera.y);
                
                int layer;
                if (elevation > 0.6108652382) {
                    layer = 16 + azimuth_index;
                } else if (elevation > 0.2617993878) {
                    layer = 8 + azimuth_index;
                } else {
                    layer = azimuth_index;
                }
                texture_layer = layer;

                float s = 100.0 * size;

                vec3 world_pos1 = (model * vec4(center + s * x + s * y, 1.0)).xyz;
                gl_Position = projection * view * vec4(world_pos1, 1.0);
                texcoord = vec2(1, 1);
                in_pos = world_pos1;
                in_base_color = base_color;
                EmitVertex();

                vec3 world_pos2 = (model * vec4(center + s * x - s * y, 1.0)).xyz;
                gl_Position = projection * view * vec4(world_pos2, 1.0);
                texcoord = vec2(1, 0);
                in_pos = world_pos2;
                in_base_color = base_color;
                EmitVertex();

                vec3 world_pos3 = (model * vec4(center - s * x + s * y, 1.0)).xyz;
                gl_Position = projection * view * vec4(world_pos3, 1.0);
                texcoord = vec2(0, 1);
                in_pos = world_pos3;
                in_base_color = base_color;
                EmitVertex();

                vec3 world_pos4 = (model * vec4(center - s * x - s * y, 1.0)).xyz;
                gl_Position = projection * view * vec4(world_pos4, 1.0);
                texcoord = vec2(0, 0);
                in_pos = world_pos4;
                in_base_color = base_color;
                EmitVertex();

                EndPrimitive();
            }
            )";

const char billboard_fragment_shader_source[] =
        R"(#version 330 core
            uniform sampler2DArray tree_texture;
            uniform sampler2DArray tree_normal_texture;
            uniform sampler2DShadow shadow_map;
            uniform mat4 shadow_projection;
            uniform vec3 sun_direction;
            uniform vec3 sun_color;

            in vec2 texcoord;
            in vec3 in_pos;
            in vec3 in_base_color;
            flat in int texture_layer;
            layout (location = 0) out vec4 out_color;

            vec3 diffuse(vec3 direction, vec3 albedo, vec3 normal) {
                return albedo * max(0.0, dot(normal, direction));
            }

            vec3 test_shadow(vec4 shadow_coord, vec3 albedo, vec3 normal, sampler2DShadow curr_shadow_map) {
                vec3 light = diffuse(sun_direction, albedo, normal);
                if (abs(shadow_coord.x) < 1.0 && abs(shadow_coord.y) < 1.0) {
                    float shadow_depth = shadow_coord.z * 0.5 + 0.5;
                    vec2 shadow_texcoord = shadow_coord.xy * 0.5 + 0.5;
                    return sun_color * light * texture(curr_shadow_map, vec3(shadow_texcoord, shadow_depth - 0.003));
                }
                else {
                    return sun_color * light;
                }
            }

            void main()
            {
                vec4 color = texture(tree_texture, vec3(texcoord, float(texture_layer)));
                if (color.a < 0.5) {
                    discard;
                }
                vec3 albedo = color.rgb;
                
                albedo = normalize(albedo + in_base_color);
                
                vec4 normal_encoded = texture(tree_normal_texture, vec3(texcoord, float(texture_layer)));
                vec3 normal = normalize(normal_encoded.rgb * 2.0 - 1.0);
                
                float ambient_light = 0.2;
                vec3 final_color = albedo * ambient_light;

                vec4 shadow_coord0 = shadow_projection * vec4(in_pos, 1.0);
                shadow_coord0 /= shadow_coord0.w;
                vec3 shadowed = test_shadow(shadow_coord0, albedo, normal, shadow_map);
                final_color += shadowed;

                out_color = vec4(final_color, color.a);
                //out_color = vec4(normal,1.0);
            }
            )";

#endif //FOREST_BILLBOARD_SHADER_H
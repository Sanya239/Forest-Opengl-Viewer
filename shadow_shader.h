//
// Created by sanya on 19.01.2026.
//

#ifndef FOREST_SHADOW_BILLBOARD_SHADER_H
#define FOREST_SHADOW_BILLBOARD_SHADER_H



const char shadow_vertex_shader_source[] =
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



const char shadow_geometry_shader_source[] =
        R"(#version 330 core
            uniform mat4 model;
            uniform mat4 shadow_projection;
            uniform vec3 sun_direction;

            layout (points) in;
            layout (triangle_strip, max_vertices = 4) out;

            in vec3 out_position[];
            in float out_size[];
            in vec3 out_base_color[];
            in float out_rotation[];

            out vec2 texcoord;
            flat out int texture_layer;

            void main()
            {
                vec3 center = out_position[0];
                float size = out_size[0];
                float rotation = out_rotation[0];

                vec3 to_light = normalize(-sun_direction);
                vec3 up = (abs(to_light.y) < 0.999) ? vec3(0, 1, 0) : vec3(1, 0, 0);
                vec3 x = normalize(cross(up, to_light));
                vec3 y = normalize(cross(to_light, x));

                float cos_r = cos(rotation);
                float sin_r = sin(rotation);
                vec3 x_rotated = x * cos_r - y * sin_r;
                vec3 y_rotated = x * sin_r + y * cos_r;
                //x = x_rotated;
                //y = y_rotated;


                vec3 to_light_flat = normalize(vec3(to_light.x, 0, to_light.z));
                float azimuth = atan(to_light_flat.z, to_light_flat.x) + rotation;
                if (azimuth < 0.0) azimuth += 6.28318530718;
                int azimuth_index = int(mod(floor(azimuth / (6.28318530718 / 8.0)), 8.0));

                float elevation = asin(to_light.y);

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

                gl_Position = shadow_projection * model * vec4(center + s * x + s * y, 1.0);
                texcoord = vec2(1, 1);
                EmitVertex();

                gl_Position = shadow_projection * model * vec4(center + s * x - s * y, 1.0);
                texcoord = vec2(1, 0);
                EmitVertex();

                gl_Position = shadow_projection * model * vec4(center - s * x + s * y, 1.0);
                texcoord = vec2(0, 1);
                EmitVertex();

                gl_Position = shadow_projection * model * vec4(center - s * x - s * y, 1.0);
                texcoord = vec2(0,0);
                EmitVertex();

                EndPrimitive();
            }
            )";



const char shadow_fragment_shader_source[] =
        R"(#version 330 core
            uniform sampler2DArray tree_texture;
            in vec2 texcoord;

            flat in int texture_layer;

            void main()
            {
                vec4 color = texture(tree_texture, vec3(texcoord, float(texture_layer)));
                if (color.a < 0.5) {
                    discard;
                }
            }
            )";
#endif //FOREST_SHADOW_BILLBOARD_SHADER_H
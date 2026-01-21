//
// Created on 19.01.2026.
//

#ifndef FOREST_MATERIAL_RENDER_SHADER_H
#define FOREST_MATERIAL_RENDER_SHADER_H

const char material_render_vertex_shader_source[] =
        R"(#version 330 core
            uniform mat4 model;
            uniform mat4 view;
            uniform mat4 projection;

            layout (location = 0) in vec3 in_position;
            layout (location = 1) in vec3 in_normal;
            layout (location = 2) in vec2 in_texcoord;

            out vec2 texcoord;

            void main()
            {
                gl_Position = projection * view * model * vec4(in_position, 1.0);
                texcoord = in_texcoord;
            }
            )";

const char material_render_fragment_shader_source[] =
        R"(#version 330 core
            uniform sampler2D alpha;
            uniform float glossiness;
            uniform float roughness;
            
            in vec2 texcoord;
            layout (location = 0) out vec4 out_color;

            void main()
            {

                // Store glossiness in R and roughness in G
                // Clamp to [0, 1] range
                out_color = vec4(glossiness, roughness, 0.0, 1.0);
            }
            )";

#endif //FOREST_MATERIAL_RENDER_SHADER_H


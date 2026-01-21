//
// Created on 19.01.2026.
//

#ifndef FOREST_NORMAL_RENDER_SHADER_H
#define FOREST_NORMAL_RENDER_SHADER_H

const char normal_render_vertex_shader_source[] =
        R"(#version 330 core
            uniform mat4 model;
            uniform mat4 view;
            uniform mat4 projection;

            layout (location = 0) in vec3 in_position;
            layout (location = 1) in vec3 in_normal;
            layout (location = 2) in vec2 in_texcoord;

            out vec3 normal;
            out vec2 texcoord;

            void main()
            {
                normal = normalize(mat3(model) * in_normal);
                gl_Position = projection * view * model * vec4(in_position, 1.0);
                texcoord = in_texcoord;
            }
            )";

const char normal_render_fragment_shader_source[] =
         R"(#version 330 core
             uniform sampler2D alpha;
             in vec3 normal;
             in vec2 texcoord;
             layout (location = 0) out vec4 out_color;

             void main()
             {
                 if (texture(alpha, texcoord).r < 0.5) {
                     out_color = vec4(1,0,1,1);
                 }

                 vec3 n = normalize(normal);
                 out_color = vec4(n * 0.5 + 0.5, 1.0);
             }
             )";

#endif //FOREST_NORMAL_RENDER_SHADER_H


//
// Created by sanya on 19.01.2026.
//

#ifndef FOREST_SHADERS_H
#define FOREST_SHADERS_H
#include "normal_shader.h"
#include "billboard_shader.h"
#include "shadow_shader.h"


const char debug_vertex_shader_source[] =
        R"(#version 330 core
            layout (location = 0) in vec2 in_position;
            out vec2 texcoord;
            void main()
            {
                gl_Position = vec4(in_position, 0.0, 1.0);
                texcoord = in_position * 0.5 + 0.5;
            }
            )";

const char debug_fragment_shader_source[] =
        R"(#version 330 core
            uniform sampler2D debug_texture;
            in vec2 texcoord;
            layout (location = 0) out vec4 out_color;
            void main()
            {
                float depth = texture(debug_texture, texcoord).r;
                out_color = vec4(depth, depth, depth, 1.0);
            }
            )";


#endif //FOREST_SHADERS_H
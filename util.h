//
// Created by sanya on 09.11.2025.
//
#pragma once
#ifndef HOMEWORK2_UTIL_H
#define HOMEWORK2_UTIL_H
#ifdef WIN32
#include <SDL.h>
#undef main
#else
#include <SDL2/SDL.h>
#endif

#include <GL/glew.h>

#include <string_view>
#include <stdexcept>
#include <iostream>
#include <chrono>
#include <vector>
// Optional. define TINYOBJLOADER_USE_MAPBOX_EARCUT gives robust triangulation. Requires C++11
#define TINYOBJLOADER_USE_MAPBOX_EARCUT
#include "tinyobjloader/tiny_obj_loader.h"
#define GLM_FORCE_SWIZZLE
#define GLM_ENABLE_EXPERIMENTAL

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtx/string_cast.hpp>

inline glm::vec3 BOUNDING_BOX[2];

struct obj_data {
    struct vertex {
        std::array<float, 3> position;
        std::array<float, 3> normal;
        std::array<float, 2> texcoord;
    };

    std::vector<vertex> vertices;
    std::vector<std::uint32_t> indices;
    GLuint scene_vao, scene_vbo, scene_ebo, texture, alpha;
    float roughness, glossiness;
    std::string texture_path, alpha_path;

    void generate_everything();

    void set_uniforms(GLuint glossiness_location, GLuint roughness_location, GLuint has_alpha_location);

    void draw();
};

std::string to_string(std::string_view str);

void sdl2_fail(std::string_view message);

void glew_fail(std::string_view message, GLenum error);

std::vector<obj_data> create_entities(const tinyobj::attrib_t &attrib,
                                      const std::vector<tinyobj::material_t> &materials,
                                      std::vector<std::vector<tinyobj::index_t> > vertex_by_material,
                                      std::string mtl_search_path);

std::vector<obj_data> parse_entities_from_file(std::string inputfile, std::string mtlfile);

#endif //HOMEWORK2_UTIL_H

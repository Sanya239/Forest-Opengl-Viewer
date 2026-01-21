#define TINYOBJLOADER_IMPLEMENTATION // define this in only *one* .cc
#include "util.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <algorithm>
#include <string>

std::string to_string(std::string_view str) {
    return std::string(str.begin(), str.end());
}

void sdl2_fail(std::string_view message) {
    throw std::runtime_error(to_string(message) + SDL_GetError());
}

void glew_fail(std::string_view message, GLenum error) {
    throw std::runtime_error(to_string(message) + reinterpret_cast<const char *>(glewGetErrorString(error)));
}

void obj_data::generate_everything() {
    glGenVertexArrays(1, &this->scene_vao);
    glBindVertexArray(this->scene_vao);

    glGenBuffers(1, &this->scene_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, this->scene_vbo);
    glBufferData(GL_ARRAY_BUFFER, this->vertices.size() * sizeof(this->vertices[0]), this->vertices.data(),
                 GL_STATIC_DRAW);

    glGenBuffers(1, &this->scene_ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->scene_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, this->indices.size() * sizeof(this->indices[0]), this->indices.data(),
                 GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vertex), (void *) 0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(vertex), (void *) 12);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(vertex), (void *) 24);


    glGenTextures(1, &this->texture);
    glBindTexture(GL_TEXTURE_2D, this->texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    int w, h;
    {
        auto data = stbi_load(this->texture_path.c_str(), &w, &h, NULL, 4);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);
    }


    glGenTextures(1, &this->alpha);
    glBindTexture(GL_TEXTURE_2D, this->alpha);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    {
        auto data = stbi_load(this->alpha_path.c_str(), &w, &h, NULL, 4);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);
    }
}

void obj_data::set_uniforms(GLuint glossiness_location, GLuint roughness_location, GLuint has_alpha_location) {
    glUniform1d(glossiness_location, this->glossiness);
    glUniform1i(roughness_location, this->roughness);
    glUniform1i(has_alpha_location, this->alpha_path.back() != '/');
}

void obj_data::draw() {
    glBindVertexArray(this->scene_vao);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, this->texture);

    if (this->alpha_path.back() != '/') {
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, this->alpha);
    }

    glDrawElements(GL_TRIANGLES, this->indices.size(), GL_UNSIGNED_INT, nullptr);
}

std::vector<obj_data> parse_entities_from_file(std::string inputfile, std::string mtlfile) {
    tinyobj::ObjReader reader;
    tinyobj::ObjReaderConfig reader_config;
    reader_config.mtl_search_path = mtlfile;
    if (!reader.ParseFromFile(inputfile, reader_config)) {
        if (!reader.Error().empty()) {
            std::cerr << "TinyObjReader Error: " << reader.Error();
        }
        exit(1);
    }

    if (!reader.Warning().empty()) {
        std::cout << "TinyObjReader Warning: " << reader.Warning();
    }

    auto &attrib = reader.GetAttrib();
    auto &shapes = reader.GetShapes();
    auto &materials = reader.GetMaterials();


    std::vector<std::vector<tinyobj::index_t> > vertex_by_material(materials.size());
    // Loop over shapes
    for (size_t s = 0; s < shapes.size(); s++) {
        // Loop over faces(polygon)
        size_t index_offset = 0;
        for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++) {
            size_t fv = size_t(shapes[s].mesh.num_face_vertices[f]);

            // Loop over vertices in the face.
            for (size_t v = 0; v < fv; v++) {
                // access to vertex
                tinyobj::index_t idx = shapes[s].mesh.indices[index_offset + v];
                tinyobj::real_t vx = attrib.vertices[3 * size_t(idx.vertex_index) + 0];
                tinyobj::real_t vy = attrib.vertices[3 * size_t(idx.vertex_index) + 1];
                tinyobj::real_t vz = attrib.vertices[3 * size_t(idx.vertex_index) + 2];
                vertex_by_material[shapes[s].mesh.material_ids[f]].push_back(idx);

                // Check if `normal_index` is zero or positive. negative = no normal data
                if (idx.normal_index >= 0) {
                    tinyobj::real_t nx = attrib.normals[3 * size_t(idx.normal_index) + 0];
                    tinyobj::real_t ny = attrib.normals[3 * size_t(idx.normal_index) + 1];
                    tinyobj::real_t nz = attrib.normals[3 * size_t(idx.normal_index) + 2];
                }

                // Check if `texcoord_index` is zero or positive. negative = no texcoord data
                if (idx.texcoord_index >= 0) {
                    tinyobj::real_t tx = attrib.texcoords[2 * size_t(idx.texcoord_index) + 0];
                    tinyobj::real_t ty = attrib.texcoords[2 * size_t(idx.texcoord_index) + 1];
                }

                // Optional: vertex colors
                // tinyobj::real_t red   = attrib.colors[3*size_t(idx.vertex_index)+0];
                // tinyobj::real_t green = attrib.colors[3*size_t(idx.vertex_index)+1];
                // tinyobj::real_t blue  = attrib.colors[3*size_t(idx.vertex_index)+2];
            }
            index_offset += fv;

            // per-face material
            shapes[s].mesh.material_ids[f];
        }
    }

    return create_entities(attrib, materials, vertex_by_material, mtlfile);
}

std::vector<obj_data> create_entities(const tinyobj::attrib_t &attrib,
                                      const std::vector<tinyobj::material_t> &materials,
                                      std::vector<std::vector<tinyobj::index_t> > vertex_by_material,
                                      std::string mtl_search_path) {
    std::vector<obj_data> entities(vertex_by_material.size());
    for (size_t s = 0; s < vertex_by_material.size(); s++) {
        entities[s].texture_path = mtl_search_path + materials[s].diffuse_texname;
        entities[s].alpha_path = mtl_search_path + materials[s].alpha_texname;

        std::replace(entities[s].texture_path.begin(), entities[s].texture_path.end(), '\\', '/');

        entities[s].roughness = materials[s].roughness;
        entities[s].glossiness = materials[s].shininess;
        for (size_t v = 0; v < vertex_by_material[s].size(); v++) {
            tinyobj::index_t idx = vertex_by_material[s][v];
            tinyobj::real_t vx = attrib.vertices[3 * size_t(idx.vertex_index) + 0];
            tinyobj::real_t vy = attrib.vertices[3 * size_t(idx.vertex_index) + 1];
            tinyobj::real_t vz = attrib.vertices[3 * size_t(idx.vertex_index) + 2];
            BOUNDING_BOX[0].x = std::min(BOUNDING_BOX[0].x, vx);
            BOUNDING_BOX[0].y = std::min(BOUNDING_BOX[0].y, vy);
            BOUNDING_BOX[0].z = std::min(BOUNDING_BOX[0].z, vz);
            BOUNDING_BOX[1].x = std::max(BOUNDING_BOX[1].x, vx);
            BOUNDING_BOX[1].y = std::max(BOUNDING_BOX[1].y, vy);
            BOUNDING_BOX[1].z = std::max(BOUNDING_BOX[1].z, vz);
            tinyobj::real_t nx = attrib.normals[3 * size_t(idx.normal_index) + 0];
            tinyobj::real_t ny = attrib.normals[3 * size_t(idx.normal_index) + 1];
            tinyobj::real_t nz = attrib.normals[3 * size_t(idx.normal_index) + 2];
            tinyobj::real_t tx = attrib.texcoords[2 * size_t(idx.texcoord_index) + 0];
            tinyobj::real_t ty = 1 - attrib.texcoords[2 * size_t(idx.texcoord_index) + 1];
            entities[s].vertices.push_back({vx, vy, vz, nx, ny, nz, tx, ty});
            entities[s].indices.push_back(v);
        }
    }
    return entities;
}

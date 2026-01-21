//
// Created by sanya on 19.01.2026.
//

#ifndef FOREST_PROGRAM_H
#define FOREST_PROGRAM_H
#include <map>
#include <stdexcept>
#include <string>
#include <GL/glew.h>


inline GLuint create_shader(const GLenum type, const char *source) {
    GLuint result = glCreateShader(type);
    glShaderSource(result, 1, &source, nullptr);
    glCompileShader(result);
    GLint status;
    glGetShaderiv(result, GL_COMPILE_STATUS, &status);
    if (status != GL_TRUE) {
        GLint info_log_length;
        glGetShaderiv(result, GL_INFO_LOG_LENGTH, &info_log_length);
        std::string info_log(info_log_length, '\0');
        glGetShaderInfoLog(result, info_log.size(), nullptr, info_log.data());
        throw std::runtime_error("Shader compilation failed: " + info_log);
    }
    return result;
}

struct smart_program{

    smart_program(const std::string &vertex_shader_source, const std::string &fragment_shader_source) {
        const auto vertex_shader = create_shader(GL_VERTEX_SHADER, vertex_shader_source.c_str());
        const auto fragment_shader = create_shader(GL_FRAGMENT_SHADER, fragment_shader_source.c_str());

        uid = glCreateProgram();
        glAttachShader(uid, vertex_shader);
        glAttachShader(uid, fragment_shader);
        checkLinkStatus();
    }

    smart_program(const std::string &vertex_shader_source, const std::string &fragment_shader_source, const std::string &geometry_shader_source) {
        const auto vertex_shader = create_shader(GL_VERTEX_SHADER, vertex_shader_source.c_str());
        const auto fragment_shader = create_shader(GL_FRAGMENT_SHADER, fragment_shader_source.c_str());
        const auto geometry_shader = create_shader(GL_GEOMETRY_SHADER, geometry_shader_source.c_str());

        uid = glCreateProgram();
        glAttachShader(uid, vertex_shader);
        glAttachShader(uid, fragment_shader);
        glAttachShader(uid, geometry_shader);

        checkLinkStatus();
    }


    void useProgram() const {
        glUseProgram(uid);
    }

    void addUniform(std::string new_name) {
        uniforms[new_name] = glGetUniformLocation(uid, new_name.c_str());
    }

    GLuint getUniformLocation(const std::string &name) {
        if (uniforms.find(name) == uniforms.end()) {
            throw std::runtime_error("Uniform " + name + " not found");
        }
        return uniforms[name];
    }



private:
    GLuint uid;
    std::map<std::string, GLuint> uniforms;


    void checkLinkStatus() {
        glLinkProgram(uid);
        GLint link_status;
        glGetProgramiv(uid, GL_LINK_STATUS, &link_status);
        if (link_status != GL_TRUE) {
            GLint info_log_length;
            glGetProgramiv(uid, GL_INFO_LOG_LENGTH, &info_log_length);
            std::string info_log(info_log_length, '\0');
            glGetProgramInfoLog(uid, info_log.size(), nullptr, info_log.data());
            throw std::runtime_error("Billboard program linkage failed: " + info_log);
        }
    }
};
#endif //FOREST_PROGRAM_H

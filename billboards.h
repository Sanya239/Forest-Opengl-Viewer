//
// Created by sanya on 19.01.2026.
//

#ifndef FOREST_BILLBOARDS_H
#define FOREST_BILLBOARDS_H
#include <map>
#include <stdexcept>
#include <string>
#include <GL/glew.h>
#include "util.h"
struct billboard_data {
    glm::vec3 position;
    float size;
    glm::vec3 base_color;
    float rotation;
};

#include <random>

float random_float(float x, float y) {
    static thread_local std::mt19937 rng{ std::random_device{}() };
    std::uniform_real_distribution<float> dist(x, y);
    return dist(rng);
}

glm::vec3 random_position(float N) {
    return {
        random_float(-N, N),
        0.f,
        random_float(-N, N)
    };
}


float random_scale() {
    return random_float(0.5, 2.f);
}

glm::vec3 random_color() {
    return {
    random_float(0.f, 1.f),
    random_float(0.f, 1.f),
    random_float(0.f, 1.f)
    };
}

float random_rotation() {
    return random_float(0.f,  6.28318530718);
}

billboard_data random_billboard() {
    return {
    random_position(1000.f),
    random_scale(),
    random_color(),
    0.f,};
}

std::vector<billboard_data> generate_forest() {
    std::vector<billboard_data> billboard_points;
    for (int i =0; i < 1000; i++) {
        billboard_points.push_back(random_billboard());
    }
    return billboard_points;
}


#endif //FOREST_BILLBOARDS_H
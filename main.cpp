#include "billboards.h"
#include "util.h"
#include "shaders.h"
#include "program.h"
#include "normal_render_shader.h"
#include "material_render_shader.h"

struct tree_textures_result {
    GLuint color_texture;
    GLuint normal_texture;
    GLuint depth_texture;
    GLuint material_texture;
};


tree_textures_result create_tree_textures(smart_program color_program, smart_program normal_program, smart_program material_program, obj_data object, int tree_texture_size,
                                          int tree_texture_layers, GLuint &billboard_vao) {
    GLuint tree_texture;
    glGenTextures(1, &tree_texture);
    glBindTexture(GL_TEXTURE_2D_ARRAY, tree_texture);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, tree_texture_size, tree_texture_size, tree_texture_layers, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    GLuint tree_normal_texture;
    glGenTextures(1, &tree_normal_texture);
    glBindTexture(GL_TEXTURE_2D_ARRAY, tree_normal_texture);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, tree_texture_size, tree_texture_size, tree_texture_layers, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    GLuint tree_depth_texture;
    glGenTextures(1, &tree_depth_texture);
    glBindTexture(GL_TEXTURE_2D_ARRAY, tree_depth_texture);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_DEPTH_COMPONENT24, tree_texture_size, tree_texture_size, tree_texture_layers, 0,
                 GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

    GLuint tree_material_texture;
    glGenTextures(1, &tree_material_texture);
    glBindTexture(GL_TEXTURE_2D_ARRAY, tree_material_texture);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, tree_texture_size, tree_texture_size, tree_texture_layers, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    GLuint tree_fb;
    GLuint tree_depth_buffer;
    glGenFramebuffers(1, &tree_fb);
    glGenRenderbuffers(1, &tree_depth_buffer);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, tree_fb);
    glFramebufferTexture(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, tree_texture, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, tree_depth_buffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, tree_texture_size, tree_texture_size);
    glFramebufferRenderbuffer(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, tree_depth_buffer);
    std::cout << "Tree FB complete: " << (glCheckFramebufferStatus(tree_fb) == GL_FRAMEBUFFER_COMPLETE) << std::endl;


    GLuint billboard_vbo;
    glGenVertexArrays(1, &billboard_vao);
    glGenBuffers(1, &billboard_vbo);
    glBindVertexArray(billboard_vao);
    glBindBuffer(GL_ARRAY_BUFFER, billboard_vbo);
    billboard_data billboard_point = {{0, 0, 0}, 1.0f, {0, 0, 0}, 0.0f};
    glBufferData(GL_ARRAY_BUFFER, sizeof(billboard_data), &billboard_point, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(billboard_data), (void *) 0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(billboard_data), (void *) offsetof(billboard_data, size));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(billboard_data), (void *) offsetof(billboard_data, base_color));
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(billboard_data), (void *) offsetof(billboard_data, rotation));



    GLuint tree_temp_texture;
    glGenTextures(1, &tree_temp_texture);
    glBindTexture(GL_TEXTURE_2D, tree_temp_texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, tree_texture_size, tree_texture_size, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 nullptr);

    GLuint tree_temp_fb;
    GLuint tree_temp_depth;
    glGenFramebuffers(1, &tree_temp_fb);
    glGenRenderbuffers(1, &tree_temp_depth);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, tree_temp_fb);
    glFramebufferTexture(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, tree_temp_texture, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, tree_temp_depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, tree_texture_size, tree_texture_size);
    glFramebufferRenderbuffer(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, tree_temp_depth);

    glm::vec3 tree_center(0.0f, 0.0f, 0.0f);
    const float distance = 100.0f;
    const float angled_distance = 100.0f;
    glm::vec3 view_positions[24];
    
    for (int i = 0; i < 8; i++) {
        float angle = i * glm::pi<float>() / 4.0f;
        view_positions[i] = tree_center + glm::vec3(cos(angle) * distance, 0.0f, sin(angle) * distance);
    }
    
    const float elevation_30 = glm::pi<float>() / 6.0f;
    const float cos_elev_30 = cos(elevation_30);
    const float sin_elev_30 = sin(elevation_30);
    for (int i = 0; i < 8; i++) {
        float angle = i * glm::pi<float>() / 4.0f;
        float cos_az = cos(angle);
        float sin_az = sin(angle);
        view_positions[8 + i] = tree_center + glm::vec3(
            cos_az * cos_elev_30 * angled_distance,
            sin_elev_30 * angled_distance,
            sin_az * cos_elev_30 * angled_distance
        );
    }
    
    const float elevation_45 = glm::pi<float>() / 4.0f;
    const float cos_elev_45 = cos(elevation_45);
    const float sin_elev_45 = sin(elevation_45);
    for (int i = 0; i < 8; i++) {
        float angle = i * glm::pi<float>() / 4.0f;
        float cos_az = cos(angle);
        float sin_az = sin(angle);
        view_positions[16 + i] = tree_center + glm::vec3(
            cos_az * cos_elev_45 * angled_distance,
            sin_elev_45 * angled_distance,
            sin_az * cos_elev_45 * angled_distance
        );
    }

    glViewport(0, 0, tree_texture_size, tree_texture_size);
    glEnable(GL_DEPTH_TEST);

    glm::mat4 tree_projection = glm::perspective(glm::pi<float>() / 4.f, 1.0f, 50.f, 1000.f);
    glm::mat4 tree_model(1.0f);

    color_program.useProgram();
    glUniform1i(color_program.getUniformLocation("smplr"), 0);
    glUniform1i(color_program.getUniformLocation("alpha"), 1);
    glUniform3f(color_program.getUniformLocation("sun_color"), 1.f, 1.f, 1.f);
    auto sun_direction = glm::vec3(0, -1, 0);
    glUniform3fv(color_program.getUniformLocation("sun_direction"), 1, reinterpret_cast<float *>(&sun_direction));
    glm::mat4 dummy_shadow = glm::mat4(1.0f);
    glUniformMatrix4fv(color_program.getUniformLocation("shadow_projection"), 1, GL_FALSE, reinterpret_cast<float *>(&dummy_shadow));
   object.set_uniforms(color_program.getUniformLocation("glossiness"), color_program.getUniformLocation("roughness"), color_program.getUniformLocation("has_texture"));

    for (int layer = 0; layer < 24; layer++) {
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, tree_temp_fb);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::vec3 up = glm::vec3(0, 1, 0);
        glm::mat4 tree_view = glm::lookAt(view_positions[layer], tree_center, up);
        auto camera = view_positions[layer];

        glUniformMatrix4fv(color_program.getUniformLocation("model"), 1, GL_FALSE, reinterpret_cast<float *>(&tree_model));
        glUniformMatrix4fv(color_program.getUniformLocation("view"), 1, GL_FALSE, reinterpret_cast<float *>(&tree_view));
        glUniformMatrix4fv(color_program.getUniformLocation("projection"), 1, GL_FALSE, reinterpret_cast<float *>(&tree_projection));
        glUniform3fv(color_program.getUniformLocation("camera_position"), 1, reinterpret_cast<float *>(&camera));

        object.draw();

        glBindFramebuffer(GL_READ_FRAMEBUFFER, tree_temp_fb);
        glReadBuffer(GL_COLOR_ATTACHMENT0);
        glBindTexture(GL_TEXTURE_2D_ARRAY, tree_texture);
        glCopyTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, layer, 0, 0, tree_texture_size, tree_texture_size);

        glBindFramebuffer(GL_READ_FRAMEBUFFER, tree_temp_fb);
        glBindTexture(GL_TEXTURE_2D_ARRAY, tree_depth_texture);
        std::vector<float> depth_data(tree_texture_size * tree_texture_size);
        glReadPixels(0, 0, tree_texture_size, tree_texture_size, GL_DEPTH_COMPONENT, GL_FLOAT, depth_data.data());
        glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, layer, tree_texture_size, tree_texture_size, 1, GL_DEPTH_COMPONENT, GL_FLOAT, depth_data.data());
    }

    GLuint tree_temp_normal_texture;
    glGenTextures(1, &tree_temp_normal_texture);
    glBindTexture(GL_TEXTURE_2D, tree_temp_normal_texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, tree_texture_size, tree_texture_size, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    GLuint tree_temp_normal_fb;
    glGenFramebuffers(1, &tree_temp_normal_fb);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, tree_temp_normal_fb);
    glFramebufferTexture(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, tree_temp_normal_texture, 0);
    glFramebufferRenderbuffer(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, tree_temp_depth);

    normal_program.useProgram();
    glUniform1i(normal_program.getUniformLocation("alpha"), 1);

    for (int layer = 0; layer < 24; layer++) {
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, tree_temp_normal_fb);
        glClearColor(1,1,0,1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::vec3 up = glm::vec3(0, 1, 0);
        glm::mat4 tree_view = glm::lookAt(view_positions[layer], tree_center, up);

        glUniformMatrix4fv(normal_program.getUniformLocation("model"), 1, GL_FALSE, reinterpret_cast<float *>(&tree_model));
        glUniformMatrix4fv(normal_program.getUniformLocation("view"), 1, GL_FALSE, reinterpret_cast<float *>(&tree_view));
        glUniformMatrix4fv(normal_program.getUniformLocation("projection"), 1, GL_FALSE, reinterpret_cast<float *>(&tree_projection));

        object.draw();

        glBindFramebuffer(GL_READ_FRAMEBUFFER, tree_temp_normal_fb);
        glReadBuffer(GL_COLOR_ATTACHMENT0);
        glBindTexture(GL_TEXTURE_2D_ARRAY, tree_normal_texture);
        glCopyTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, layer, 0, 0, tree_texture_size, tree_texture_size);
    }

    GLuint tree_temp_material_texture;
    glGenTextures(1, &tree_temp_material_texture);
    glBindTexture(GL_TEXTURE_2D, tree_temp_material_texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, tree_texture_size, tree_texture_size, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    GLuint tree_temp_material_fb;
    glGenFramebuffers(1, &tree_temp_material_fb);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, tree_temp_material_fb);
    glFramebufferTexture(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, tree_temp_material_texture, 0);
    glFramebufferRenderbuffer(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, tree_temp_depth);

    material_program.useProgram();
    glUniform1i(material_program.getUniformLocation("alpha"), 1);
    glUniform1f(material_program.getUniformLocation("glossiness"), 0.3f);
    glUniform1f(material_program.getUniformLocation("roughness"), 0.7f);

    for (int layer = 0; layer < 24; layer++) {
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, tree_temp_material_fb);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::vec3 up = glm::vec3(0, 1, 0);
        glm::mat4 tree_view = glm::lookAt(view_positions[layer], tree_center, up);

        glUniformMatrix4fv(material_program.getUniformLocation("model"), 1, GL_FALSE, reinterpret_cast<float *>(&tree_model));
        glUniformMatrix4fv(material_program.getUniformLocation("view"), 1, GL_FALSE, reinterpret_cast<float *>(&tree_view));
        glUniformMatrix4fv(material_program.getUniformLocation("projection"), 1, GL_FALSE, reinterpret_cast<float *>(&tree_projection));

        object.draw();

        glBindFramebuffer(GL_READ_FRAMEBUFFER, tree_temp_material_fb);
        glReadBuffer(GL_COLOR_ATTACHMENT0);
        glBindTexture(GL_TEXTURE_2D_ARRAY, tree_material_texture);
        glCopyTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, layer, 0, 0, tree_texture_size, tree_texture_size);
    }

    glDeleteTextures(1, &tree_temp_texture);
    glDeleteTextures(1, &tree_temp_normal_texture);
    glDeleteTextures(1, &tree_temp_material_texture);
    glDeleteFramebuffers(1, &tree_temp_fb);
    glDeleteFramebuffers(1, &tree_temp_normal_fb);
    glDeleteFramebuffers(1, &tree_temp_material_fb);
    glDeleteRenderbuffers(1, &tree_temp_depth);

    glBindBuffer(GL_ARRAY_BUFFER, billboard_vbo);
    std::vector<billboard_data> billboard_points = generate_forest();

    glBufferData(GL_ARRAY_BUFFER, sizeof(billboard_data) * billboard_points.size(), billboard_points.data(), GL_STATIC_DRAW);

    tree_textures_result result;
    result.color_texture = tree_texture;
    result.normal_texture = tree_normal_texture;
    result.depth_texture = tree_depth_texture;
    result.material_texture = tree_material_texture;
    return result;
}

int main()
try {
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
        sdl2_fail("SDL_Init: ");

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    SDL_Window *window = SDL_CreateWindow("Graphics course Forest",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          800, 600,
                                          SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_MAXIMIZED);

    if (!window)
        sdl2_fail("SDL_CreateWindow: ");

    int width, height;
    SDL_GetWindowSize(window, &width, &height);

    SDL_GLContext gl_context = SDL_GL_CreateContext(window);
    if (!gl_context)
        sdl2_fail("SDL_GL_CreateContext: ");

    if (auto result = glewInit(); result != GLEW_NO_ERROR)
        glew_fail("glewInit: ", result);

    if (!GLEW_VERSION_3_3)
        throw std::runtime_error("OpenGL 3.3 is not supported");

    glClearColor(0.8f, 0.8f, 1.f, 0.f);

    auto program = smart_program(vertex_shader_source, fragment_shader_source);
    {
        program.addUniform("model");
        program.addUniform("view");
        program.addUniform("projection");
        program.addUniform("camera_position");
        program.addUniform("sun_color");
        program.addUniform("sun_direction");
        program.addUniform("shadow_projection");
        program.addUniform("shadow_map");
        program.addUniform("smplr");
        program.addUniform("has_texture");
        program.addUniform("alpha");
        program.addUniform("glossiness");
        program.addUniform("roughness");
    }


    auto normal_program = smart_program(normal_render_vertex_shader_source, normal_render_fragment_shader_source);
    normal_program.addUniform("model");
    normal_program.addUniform("view");
    normal_program.addUniform("projection");
    normal_program.addUniform("alpha");

    auto material_program = smart_program(material_render_vertex_shader_source, material_render_fragment_shader_source);
    material_program.addUniform("model");
    material_program.addUniform("view");
    material_program.addUniform("projection");
    material_program.addUniform("alpha");
    material_program.addUniform("glossiness");
    material_program.addUniform("roughness");

    auto billboard_program = smart_program(billboard_vertex_shader_source,billboard_fragment_shader_source, billboard_geometry_shader_source);
    billboard_program.addUniform("model");
    billboard_program.addUniform("view");
    billboard_program.addUniform("projection");
    billboard_program.addUniform("camera_position");
    billboard_program.addUniform("tree_texture");
    billboard_program.addUniform("tree_normal_texture");
    billboard_program.addUniform("shadow_map");
    billboard_program.addUniform("shadow_projection");
    billboard_program.addUniform("sun_direction");
    billboard_program.addUniform("sun_color");

    auto shadow_billboard_program = smart_program(billboard_vertex_shader_source, shadow_fragment_shader_source, shadow_geometry_shader_source);
    shadow_billboard_program.addUniform("model");
    shadow_billboard_program.addUniform("shadow_projection");
    shadow_billboard_program.addUniform("sun_direction");
    shadow_billboard_program.addUniform("tree_texture");

    std::string inputfile = "/home/sanya/CLionProjects/graphics-course-practice/forest/tree/trees9.obj";
    std::string mtl_search_path = "/home/sanya/CLionProjects/graphics-course-practice/forest/tree/";


    auto entities = parse_entities_from_file(inputfile, mtl_search_path);
    entities[0] = entities[4];
    entities.resize(1);
    obj_data floor_obj = {
        std::vector<obj_data::vertex>{
            obj_data::vertex{
                {-1000.0, 0, -1000.0},
                {0.0, 1.0, 0.0},
                {-100.0, -100.0}
            },
            obj_data::vertex{
                {-1000.0, 0, 1000.0},
                {0.0, 1.0, 0.0},
                {-100.0, 100.0}
            },
            obj_data::vertex{
                {1000.0, 0, -1000.0},
                {0.0, 1.0, 0.0},
                {100.0, -100.0}
            },
            obj_data::vertex{
                {1000.0, 0, 1000.0},
                {0.0, 1.0, 0.0},
                {100.0, 100.0}
            },
        },
        std::vector<std::uint32_t>{0, 1, 2, 2, 1, 3},
        0u, 0u, 0u, 0u, 0u,
        1.0, 1.0,
        "/home/sanya/CLionProjects/graphics-course-practice/forest/tree/Texture/daisy.jpg", "/"
    };
    entities.push_back(floor_obj);

    for (auto &scene: entities) {
        scene.generate_everything();
    }

    int shadow_map_size = 4096;
    GLuint shadow_map;
    glGenTextures(1, &shadow_map);
    glBindTexture(GL_TEXTURE_2D, shadow_map);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24,
                 shadow_map_size, shadow_map_size, 0,
                 GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

    GLuint shadow_fb;
    glGenFramebuffers(1, &shadow_fb);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, shadow_fb);
    glFramebufferTexture(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, shadow_map, 0);
    std::cout << (glCheckFramebufferStatus(shadow_fb) == GL_FRAMEBUFFER_COMPLETE) << std::endl;

    int tree_texture_size = 1024;
    int tree_texture_layers = 24;
    GLuint billboard_vao;

    auto tree_textures = create_tree_textures(program, normal_program, material_program, entities[0], tree_texture_size, tree_texture_layers, billboard_vao);
    GLuint tree_texture = tree_textures.color_texture;
    GLuint tree_normal_texture = tree_textures.normal_texture;
    GLuint tree_depth_texture = tree_textures.depth_texture;
    GLuint tree_material_texture = tree_textures.material_texture;

    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);


    auto debug_program = smart_program(debug_vertex_shader_source, debug_fragment_shader_source);
    debug_program.addUniform("debug_texture");

    GLuint debug_vao, debug_vbo;
    glGenVertexArrays(1, &debug_vao);
    glGenBuffers(1, &debug_vbo);
    glBindVertexArray(debug_vao);
    glBindBuffer(GL_ARRAY_BUFFER, debug_vbo);
    float debug_quad_vertices[] = {
        -1.0f, -1.0f,
        1.0f, -1.0f,
        1.0f, 1.0f,
        -1.0f, 1.0f
    };
    glBufferData(GL_ARRAY_BUFFER, sizeof(debug_quad_vertices), debug_quad_vertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *) 0);


    auto last_frame_start = std::chrono::high_resolution_clock::now();

    float time = 0.f;

    float far = 2000.f;
    float near = far / 500.f;

    std::map<SDL_Keycode, bool> button_down;

    glm::vec3 camera_position(0.f, 0.f, 0.f);
    float camera_yaw = glm::pi<float>();
    float camera_pitch = 0.0f;
    float quickness = far / 10;
    bool running = true;
    while (running) {
        for (SDL_Event event; SDL_PollEvent(&event);)
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                case SDL_WINDOWEVENT:
                    switch (event.window.event) {
                        case SDL_WINDOWEVENT_RESIZED:
                            width = event.window.data1;
                            height = event.window.data2;
                            break;
                    }
                    break;
                case SDL_KEYDOWN:
                    button_down[event.key.keysym.sym] = true;
                    break;
                case SDL_KEYUP:
                    button_down[event.key.keysym.sym] = false;
                    break;
            }

        if (!running)
            break;

        auto now = std::chrono::high_resolution_clock::now();
        float dt = std::chrono::duration_cast<std::chrono::duration<float> >(now - last_frame_start).count();
        last_frame_start = now;
        time += dt;

        if (button_down[SDLK_LEFT]) camera_yaw += 1.5f * dt;
        if (button_down[SDLK_RIGHT]) camera_yaw -= 1.5f * dt;
        if (button_down[SDLK_UP]) camera_pitch += 1.0f * dt;
        if (button_down[SDLK_DOWN]) camera_pitch -= 1.0f * dt;

        camera_pitch = glm::clamp(camera_pitch, -glm::half_pi<float>() + 0.1f, glm::half_pi<float>() - 0.1f);

        glm::vec3 camera_front(
            cos(camera_pitch) * sin(camera_yaw),
            sin(camera_pitch),
            cos(camera_pitch) * cos(camera_yaw)
        );
        camera_front = glm::normalize(camera_front);

        glm::vec3 camera_right = glm::normalize(glm::cross(camera_front, glm::vec3(0, 1, 0)));

        float speed = quickness * dt;

        if (button_down[SDLK_w]) camera_position += camera_front * speed;
        if (button_down[SDLK_s]) camera_position -= camera_front * speed;
        if (button_down[SDLK_a]) camera_position -= camera_right * speed;
        if (button_down[SDLK_d]) camera_position += camera_right * speed;
        if (button_down[SDLK_SPACE]) camera_position.y += speed;
        if (button_down[SDLK_LCTRL]) camera_position.y -= speed;

        glm::mat4 view = glm::lookAt(camera_position, camera_position + camera_front, glm::vec3(0, 1, 0));


        glViewport(0, 0, shadow_map_size, shadow_map_size);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, shadow_fb);
        glClear(GL_DEPTH_BUFFER_BIT);
        glClearColor(0.8f, 0.8f, 1.f, 0.f);
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        // glCullFace(GL_FRONT);

        glm::mat4 shadow_model(1.f, 0, 0, 0,
                               0, 1, 0, 0,
                               0, 0, 1, 0,
                               0, 0, 0, 1);
        glm::vec3 sun_direction = glm::normalize(glm::vec3(2 * std::sin(time * 0.5f), 1.f, 2 * std::cos(time * 0.5f)));

        glm::mat4 light_view = glm::lookAt(
            sun_direction * 1300.0f,
            glm::vec3(0.0f),
            glm::vec3(0, 1, 0)
        );

        glm::mat4 light_proj = glm::ortho(
            -2000.f, 2000.f,
            -2000.f, 2000.f,
            0.1f, 2000.f
        );

        glm::mat4 shadow_projection = light_proj * light_view;


        shadow_billboard_program.useProgram();


        glUniformMatrix4fv(shadow_billboard_program.getUniformLocation("model"), 1, GL_FALSE, reinterpret_cast<float *>(&shadow_model));
        glUniformMatrix4fv(shadow_billboard_program.getUniformLocation("shadow_projection"), 1, GL_FALSE,
                           reinterpret_cast<float *>(&shadow_projection));
        glUniform3fv(shadow_billboard_program.getUniformLocation("sun_direction"), 1, reinterpret_cast<float *>(&sun_direction));
        glUniform1i(shadow_billboard_program.getUniformLocation("tree_texture"), 2);
        glActiveTexture(GL_TEXTURE2);
        glBindVertexArray(billboard_vao);
        glDrawArrays(GL_POINTS, 0, 999);


        glViewport(0, 0, width, height);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(0.8f, 0.8f, 1.f, 0.f);

        glEnable(GL_DEPTH_TEST);
        // glEnable(GL_CULL_FACE);
        // glCullFace(GL_BACK);


        glm::mat4 model(1);

        glm::mat4 projection = glm::perspective(glm::pi<float>() / 3.f, (width * 1.f) / height, near, far);


        program.useProgram();

        glActiveTexture(GL_TEXTURE31);
        glUniform1i(program.getUniformLocation("shadow_map"), 31);

        glBindTexture(GL_TEXTURE_2D, shadow_map);


        glUniformMatrix4fv(program.getUniformLocation("model"), 1, GL_FALSE, reinterpret_cast<float *>(&model));
        glUniformMatrix4fv(program.getUniformLocation("view"), 1, GL_FALSE, reinterpret_cast<float *>(&view));
        glUniformMatrix4fv(program.getUniformLocation("projection"), 1, GL_FALSE, reinterpret_cast<float *>(&projection));
        glUniform3fv(program.getUniformLocation("camera_position"), 1, (float *) (&camera_position));
        glUniform3f(program.getUniformLocation("sun_color"), 1.f, 1.f, 1.f);
        glUniform3fv(program.getUniformLocation("sun_direction"), 1, reinterpret_cast<float *>(&sun_direction));

        glUniformMatrix4fv(program.getUniformLocation("shadow_projection"), 1, GL_FALSE, reinterpret_cast<float *>(&shadow_projection));


        glUniform1i(program.getUniformLocation("smplr"), 0);
        glUniform1i(program.getUniformLocation("alpha"), 1);
        // for (auto &scene: entities) {
        //     scene.set_uniforms(glossiness_location, roughness_location, has_texture_location);
        //     scene.draw();
        // }
        entities[1].set_uniforms(program.getUniformLocation("glossiness"), program.getUniformLocation("roughness"), program.getUniformLocation("has_texture"));;
        entities[1].draw();

        glDisable(GL_CULL_FACE);
        billboard_program.useProgram();
        glUniformMatrix4fv(       billboard_program.getUniformLocation("model"), 1, GL_FALSE, reinterpret_cast<float *>(&model));
        glUniformMatrix4fv( billboard_program.getUniformLocation("view"), 1, GL_FALSE, reinterpret_cast<float *>(&view));
        glUniformMatrix4fv( billboard_program.getUniformLocation("projection"), 1, GL_FALSE, reinterpret_cast<float *>(&projection));
        glUniform3fv( billboard_program.getUniformLocation("camera_position"), 1, reinterpret_cast<float *>(&camera_position));
        glUniform1i( billboard_program.getUniformLocation("tree_texture"), 2);
        glUniform1i( billboard_program.getUniformLocation("tree_normal_texture"), 3);

        glUniform1i(billboard_program.getUniformLocation("shadow_map"), 31);
        glUniformMatrix4fv(billboard_program.getUniformLocation("shadow_projection"), 1, GL_FALSE, reinterpret_cast<float *>(&shadow_projection));
        glUniform3fv(billboard_program.getUniformLocation("sun_direction"), 1, reinterpret_cast<float *>(&sun_direction));
        glUniform3f(billboard_program.getUniformLocation("sun_color"), 1.f, 1.f, 1.f);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D_ARRAY, tree_texture);
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D_ARRAY, tree_normal_texture);
        glActiveTexture(GL_TEXTURE31);
        glBindTexture(GL_TEXTURE_2D, shadow_map);
        glBindVertexArray(billboard_vao);
        glDrawArrays(GL_POINTS, 0, 999);

        glDisable(GL_DEPTH_TEST);
        glViewport(0, 0, width / 2, height / 2);

        debug_program.useProgram();
        glUniform1i(debug_program.getUniformLocation("debug_texture"), 31);
        glActiveTexture(GL_TEXTURE31);
        glBindTexture(GL_TEXTURE_2D, shadow_map);
        glBindVertexArray(debug_vao);
        // glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

        glViewport(0, 0, width, height);
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);

        SDL_GL_SwapWindow(window);
    }

    SDL_GL_DeleteContext(gl_context);
    SDL_DestroyWindow(window);
} catch (std::exception const &e) {
    std::cerr << e.what() << std::endl;
    return EXIT_FAILURE;
}

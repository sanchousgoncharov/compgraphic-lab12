#define _USE_MATH_DEFINES
#include <GL/glew.h>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <iostream>
#include <cmath>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "Shaders.h"

using namespace std;

struct Vertex {
    float x, y, z;    
    float r, g, b, a; 
    float u, v;       
};

enum class ShapeType { Tetra, CubeColor, CubeTex, Pie };
ShapeType currentShape = ShapeType::Tetra;

GLuint VBO, VBO_Pie, Task1, Task2, Task3, Task4, tex1, tex2;
glm::mat4 model = glm::translate(glm::mat4(1.0f), { 0, 0, -4 });
glm::mat4 proj;
float mix_val = 0.5f;
glm::vec3 pie_scale(1.0f);

GLuint CompileShader(GLenum type, const char* source) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &source, NULL);
    glCompileShader(s);
    return s;
}

GLuint CreateProg(const char* vs, const char* fs) {
    GLuint p = glCreateProgram();
    glAttachShader(p, CompileShader(GL_VERTEX_SHADER, vs));
    glAttachShader(p, CompileShader(GL_FRAGMENT_SHADER, fs));
    glLinkProgram(p);
    return p;
}

void Init() {
    glewInit();
    glEnable(GL_DEPTH_TEST);
    proj = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);

    vector<Vertex> data = {
        // Тетраэдр
        {0,1,0, 1,0,0,1, 0.5,1}, {0,0,1, 0,1,0,1, 0,0}, {1,0,0, 0,0,1,1, 1,0},
        {0,1,0, 1,0,0,1, 0.5,1}, {0,0,1, 0,1,0,1, 0,0}, {-1,0,0, 1,1,1,1, 1,0},
        {0,1,0, 1,0,0,1, 0.5,1}, {1,0,0, 1,1,1,1, 0,0}, {-1,0,0, 0,0,1,1, 1,0},
        {1,0,0, 1,1,1,1, 1,0}, {-1,0,0, 0,0,1,1, 0,0}, {0,0,1, 0,1,0,1, 0.5,1},
        
        // Куб
        {-1,-1, 1, 1,0,0,1, 0,0}, { 1,-1, 1, 0,1,0,1, 1,0}, { 1, 1, 1, 0,0,1,1, 1,1}, {-1, 1, 1, 1,1,1,1, 0,1},
        {-1,-1,-1, 1,0,0,1, 1,0}, { 1,-1,-1, 0,1,0,1, 0,0}, { 1, 1,-1, 0,0,1,1, 0,1}, {-1, 1,-1, 1,1,1,1, 1,1},
        {-1, 1, 1, 0,1,0,1, 0,0}, { 1, 1, 1, 0,0,1,1, 1,0}, { 1, 1,-1, 1,1,1,1, 1,1}, {-1, 1,-1, 1,0,0,1, 0,1},
        {-1,-1, 1, 0,1,0,1, 0,1}, { 1,-1, 1, 0,0,1,1, 1,1}, { 1,-1,-1, 1,1,1,1, 1,0}, {-1,-1,-1, 1,0,0,1, 0,0},
        { 1,-1, 1, 0,1,0,1, 0,0}, { 1, 1, 1, 0,0,1,1, 0,1}, { 1, 1,-1, 1,1,1,1, 1,1}, { 1,-1,-1, 1,0,0,1, 1,0},
        {-1,-1, 1, 0,1,0,1, 1,0}, {-1, 1, 1, 0,0,1,1, 1,1}, {-1, 1,-1, 1,1,1,1, 0,1}, {-1,-1,-1, 1,0,0,1, 0,0}
    };
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(Vertex), data.data(), GL_STATIC_DRAW);

    vector<Vertex> circle = { {0,0,0, 1,1,1,1, 0.5,0.5} };
    for (int i = 0; i <= 360; i++) {
        float rad = i * (float)M_PI / 180.0f;
        float r = 0.5f + 0.5f * cos(rad);
        float g = 0.5f + 0.5f * cos(rad + 2.0f * (float)M_PI / 3.0f);
        float b = 0.5f + 0.5f * cos(rad + 4.0f * (float)M_PI / 3.0f);
        circle.push_back({ cos(rad), sin(rad), 0, r, g, b, 1, 0, 0 });
    }
    glGenBuffers(1, &VBO_Pie);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Pie);
    glBufferData(GL_ARRAY_BUFFER, circle.size() * sizeof(Vertex), circle.data(), GL_STATIC_DRAW);

    Task1 = CreateProg(vs_source, fs_col_source);
    Task2 = CreateProg(vs_source, fs_mix_col_source);
    Task3 = CreateProg(vs_source, fs_mix_tex_source);
    Task4 = CreateProg(vs_source, fs_col_source);

    int w, h, c;
  
    stbi_set_flip_vertically_on_load(true); 

    unsigned char* d1 = stbi_load("metallica.jpg", &w, &h, &c, 0);
    if(d1){
        glGenTextures(1, &tex1); glBindTexture(GL_TEXTURE_2D, tex1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, (c == 4 ? GL_RGBA : GL_RGB), GL_UNSIGNED_BYTE, d1);
        glGenerateMipmap(GL_TEXTURE_2D); stbi_image_free(d1);
    }

    unsigned char* d2 = stbi_load("wall.png", &w, &h, &c, 0);
    if(d2){
        glGenTextures(1, &tex2); glBindTexture(GL_TEXTURE_2D, tex2);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, (c == 4 ? GL_RGBA : GL_RGB), GL_UNSIGNED_BYTE, d2);
        glGenerateMipmap(GL_TEXTURE_2D); stbi_image_free(d2);
    }
}

void Draw() {
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    GLuint p; int count, offset = 0; GLenum mode = GL_TRIANGLES;
    glm::mat4 currentScale(1.0f);
    glm::mat4 view = glm::rotate(model, 0.6f, { 1, 1, 0 }); 

    switch (currentShape) {
        case ShapeType::Tetra: p = Task1; count = 12; break;
        case ShapeType::CubeColor: p = Task2; count = 24; mode = GL_QUADS; offset = 12; break;
        case ShapeType::CubeTex: p = Task3; count = 24; mode = GL_QUADS; offset = 12; break;
        case ShapeType::Pie: p = Task4; count = 362; mode = GL_TRIANGLE_FAN; currentScale = glm::scale(glm::mat4(1.0f), pie_scale); view = model; break;
    }

    glUseProgram(p);
    glUniformMatrix4fv(glGetUniformLocation(p, "affine"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(p, "proj"), 1, GL_FALSE, glm::value_ptr(proj));
    glUniformMatrix4fv(glGetUniformLocation(p, "scale"), 1, GL_FALSE, glm::value_ptr(currentScale));
    glUniform1f(glGetUniformLocation(p, "mixValue"), mix_val);

    glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, tex1);
    glUniform1i(glGetUniformLocation(p, "t1"), 0);
    glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, tex2);
    glUniform1i(glGetUniformLocation(p, "t2"), 1);

    glBindBuffer(GL_ARRAY_BUFFER, (currentShape == ShapeType::Pie) ? VBO_Pie : VBO);
    glEnableVertexAttribArray(0); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), 0);
    glEnableVertexAttribArray(1); glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2); glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(7 * sizeof(float)));

    glDrawArrays(mode, (currentShape == ShapeType::Pie ? 0 : offset), count);
}

int main() {
    sf::Window window(sf::VideoMode(800, 600), "OpenGL Lab 12", sf::Style::Default, sf::ContextSettings(24));
    window.setFramerateLimit(60);
    Init();
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            if (event.type == sf::Event::KeyPressed) {
                auto k = event.key.code;
                if (k == sf::Keyboard::W) model = glm::translate(model, { 0, 0, 0.1 });
                if (k == sf::Keyboard::S) model = glm::translate(model, { 0, 0, -0.1 });
                if (k == sf::Keyboard::A) model = glm::translate(model, { -0.1, 0, 0 });
                if (k == sf::Keyboard::D) model = glm::translate(model, { 0.1, 0, 0 });
                
               
                if (k == sf::Keyboard::Space)    model = glm::translate(model, { 0, 0.1, 0 });
                if (k == sf::Keyboard::LControl) model = glm::translate(model, { 0, -0.1, 0 });

                if (k == sf::Keyboard::Add) mix_val = min(1.0f, mix_val + 0.05f);
                if (k == sf::Keyboard::Subtract) mix_val = max(0.0f, mix_val - 0.05f);

                if (k == sf::Keyboard::Num1) currentShape = ShapeType::Tetra;
                if (k == sf::Keyboard::Num2) currentShape = ShapeType::CubeColor;
                if (k == sf::Keyboard::Num3) currentShape = ShapeType::CubeTex;
                if (k == sf::Keyboard::Num4) currentShape = ShapeType::Pie;

                if (k == sf::Keyboard::Numpad8) pie_scale.y *= 1.1f;
                if (k == sf::Keyboard::Numpad2) pie_scale.y *= 0.9f;
                if (k == sf::Keyboard::Numpad4) pie_scale.x *= 0.9f;
                if (k == sf::Keyboard::Numpad6) pie_scale.x *= 1.1f;
            }
        }
        Draw();
        window.display();
    }
    return 0;
}

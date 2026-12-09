#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>

class Shader;

class Model {
public:
    explicit Model(const std::string& objPath);
    ~Model();
    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    void draw(const Shader& s, const glm::mat4& model,
              glm::vec3 tint = glm::vec3(1), glm::vec3 emissive = glm::vec3(0)) const;

    bool loaded() const { return !m_parts.empty(); }
    size_t triangleCount() const { return m_triangles; }

    glm::vec3 minBounds{0.0f}, maxBounds{0.0f};

private:
    struct Part {
        unsigned int vao = 0, vbo = 0, ebo = 0;
        int indexCount = 0;
        unsigned int texture = 0;
        glm::vec3 colorMul{1.0f};
    };

    std::vector<Part> m_parts;
    std::vector<unsigned int> m_ownedTextures;
    size_t m_triangles = 0;
};

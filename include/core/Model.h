#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>

class Shader;

// A textured mesh loaded from a Wavefront .obj (+ .mtl + images next to it).
//
//   Model piano(std::string(ASSET_DIR) + "parlor/piano/piano.obj");
//   piano.draw(lit, transform.matrix());
//
// Vertex layout (see README 5.2): location 0 = position, 1 = normal, 2 = uv.
// One sub-mesh per material, each with its own diffuse texture (map_Kd).
// Materials without a texture use a 1x1 white texture tinted by their Kd colour.
// Must be constructed after the OpenGL context exists (i.e. inside Scene::load()).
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

    glm::vec3 minBounds{0.0f}, maxBounds{0.0f};   // in the model's local space

private:
    struct Part {
        unsigned int vao = 0, vbo = 0;
        int vertexCount = 0;
        unsigned int texture = 0;      // never 0 after loading (white fallback)
        glm::vec3 colorMul{1.0f};      // Kd, applied only when there's no texture
    };

    std::vector<Part> m_parts;
    std::vector<unsigned int> m_ownedTextures;
    size_t m_triangles = 0;
    std::string m_path;
};

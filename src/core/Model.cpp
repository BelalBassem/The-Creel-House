#include "core/Model.h"
#include "core/GL.h"
#include "core/Shader.h"

#include <algorithm>
#include <cfloat>
#include <iostream>
#include <map>
#include "stb_image.h"
#include "tiny_obj_loader.h"

namespace {

std::string directoryOf(const std::string& path) {
    const size_t slash = path.find_last_of("/\\");
    return slash == std::string::npos ? std::string("./") : path.substr(0, slash + 1);
}

std::string fileNameOf(const std::string& path) {
    const size_t slash = path.find_last_of("/\\");
    return slash == std::string::npos ? path : path.substr(slash + 1);
}

// 1x1 white texture shared by every model (for materials without map_Kd).
unsigned int whiteTexture() {
    static unsigned int tex = 0;
    if (!tex) {
        const unsigned char white[4] = {255, 255, 255, 255};
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    }
    return tex;
}

// Loads an image as an RGBA texture with mipmaps. Returns 0 on failure.
unsigned int loadTexture(const std::string& path) {
    int w = 0, h = 0, n = 0;
    stbi_set_flip_vertically_on_load(1);   // OBJ UVs start at the bottom-left
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &n, 4);
    if (!data) return 0;

    unsigned int tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_image_free(data);
    return tex;
}

} // namespace

Model::Model(const std::string& objPath) : m_path(objPath) {
    const std::string baseDir = directoryOf(objPath);
    const std::string label = fileNameOf(objPath);

    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;
    const bool ok = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err,
                                     objPath.c_str(), baseDir.c_str(), /*triangulate*/ true);
    if (!err.empty()) std::cerr << "[Model] " << label << ": " << err;
    if (!ok) {
        std::cerr << "[Model] FAILED to load " << objPath << std::endl;
        return;
    }

    // Group triangles by material: bucket i = materials[i], last bucket = no material.
    // Vertex = position(3) normal(3) uv(2).
    std::vector<std::vector<float>> buckets(materials.size() + 1);
    minBounds = glm::vec3(FLT_MAX);
    maxBounds = glm::vec3(-FLT_MAX);

    auto position = [&](int i) {
        return glm::vec3(attrib.vertices[3 * i], attrib.vertices[3 * i + 1], attrib.vertices[3 * i + 2]);
    };

    for (const tinyobj::shape_t& shape : shapes) {
        const auto& idx = shape.mesh.indices;
        for (size_t f = 0; f + 2 < idx.size(); f += 3) {
            const size_t face = f / 3;
            int mat = face < shape.mesh.material_ids.size() ? shape.mesh.material_ids[face] : -1;
            if (mat < 0 || mat >= static_cast<int>(materials.size())) mat = static_cast<int>(materials.size());

            const glm::vec3 p[3] = {position(idx[f].vertex_index), position(idx[f + 1].vertex_index),
                                    position(idx[f + 2].vertex_index)};
            glm::vec3 flat = glm::cross(p[1] - p[0], p[2] - p[0]);
            flat = glm::length(flat) > 0.0f ? glm::normalize(flat) : glm::vec3(0, 1, 0);

            std::vector<float>& out = buckets[mat];
            for (int k = 0; k < 3; ++k) {
                const tinyobj::index_t& ix = idx[f + k];
                glm::vec3 n = flat;
                if (ix.normal_index >= 0) {
                    n = glm::vec3(attrib.normals[3 * ix.normal_index], attrib.normals[3 * ix.normal_index + 1],
                                  attrib.normals[3 * ix.normal_index + 2]);
                }
                glm::vec2 uv(0.0f);
                if (ix.texcoord_index >= 0) {
                    uv = glm::vec2(attrib.texcoords[2 * ix.texcoord_index], attrib.texcoords[2 * ix.texcoord_index + 1]);
                }
                out.insert(out.end(), {p[k].x, p[k].y, p[k].z, n.x, n.y, n.z, uv.x, uv.y});
                minBounds = glm::min(minBounds, p[k]);
                maxBounds = glm::max(maxBounds, p[k]);
            }
        }
    }

    // Textures, loaded once per distinct file.
    std::map<std::string, unsigned int> cache;
    int texturesLoaded = 0;
    auto textureFor = [&](const std::string& rawName) -> unsigned int {
        if (rawName.empty()) return 0;
        std::string name = rawName;
        std::replace(name.begin(), name.end(), '\\', '/');   // paths exported on Windows
        auto it = cache.find(name);
        if (it != cache.end()) return it->second;

        unsigned int tex = loadTexture(baseDir + name);
        if (!tex) tex = loadTexture(baseDir + fileNameOf(name));   // absolute/odd path in .mtl
        if (!tex) tex = loadTexture(name);
        if (tex) {
            m_ownedTextures.push_back(tex);
            ++texturesLoaded;
        } else {
            std::cerr << "[Model] " << label << ": texture not found: " << rawName
                      << " (looked in " << baseDir << ")" << std::endl;
        }
        cache[name] = tex;
        return tex;
    };

    for (size_t b = 0; b < buckets.size(); ++b) {
        const std::vector<float>& data = buckets[b];
        if (data.empty()) continue;

        Part part;
        part.vertexCount = static_cast<int>(data.size() / 8);
        m_triangles += part.vertexCount / 3;
        if (b < materials.size()) {
            const tinyobj::material_t& m = materials[b];
            part.texture = textureFor(m.diffuse_texname);
            if (!part.texture) part.colorMul = glm::vec3(m.diffuse[0], m.diffuse[1], m.diffuse[2]);
        }
        if (!part.texture) part.texture = whiteTexture();

        glGenVertexArrays(1, &part.vao);
        glGenBuffers(1, &part.vbo);
        glBindVertexArray(part.vao);
        glBindBuffer(GL_ARRAY_BUFFER, part.vbo);
        glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);
        const GLsizei stride = 8 * sizeof(float);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glBindVertexArray(0);

        m_parts.push_back(part);
    }

    if (m_parts.empty()) {
        minBounds = maxBounds = glm::vec3(0.0f);
        std::cerr << "[Model] " << label << ": no triangles" << std::endl;
        return;
    }
    std::cout << "[Model] " << label << ": " << m_triangles << " triangles, " << m_parts.size()
              << " part(s), " << texturesLoaded << " texture(s)" << std::endl;
}

Model::~Model() {
    for (const Part& p : m_parts) {
        glDeleteBuffers(1, &p.vbo);
        glDeleteVertexArrays(1, &p.vao);
    }
    if (!m_ownedTextures.empty())
        glDeleteTextures(static_cast<GLsizei>(m_ownedTextures.size()), m_ownedTextures.data());
}

void Model::draw(const Shader& s, const glm::mat4& model, glm::vec3 tint, glm::vec3 emissive) const {
    s.setMat4("u_Model", model);
    s.setVec3("u_Emissive", emissive);
    s.setInt("u_Diffuse", 0);
    glActiveTexture(GL_TEXTURE0);
    for (const Part& p : m_parts) {
        s.setVec3("u_Tint", tint * p.colorMul);
        glBindTexture(GL_TEXTURE_2D, p.texture);
        glBindVertexArray(p.vao);
        glDrawArrays(GL_TRIANGLES, 0, p.vertexCount);
    }
    glBindVertexArray(0);
}

#include "app/Model.h"
#include "app/GL.h"
#include "app/Shader.h"

#include <algorithm>
#include <cfloat>
#include <iostream>
#include <map>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace {

std::string directoryOf(const std::string& path) {
    const size_t slash = path.find_last_of("/\\");
    return slash == std::string::npos ? std::string("./") : path.substr(0, slash + 1);
}

std::string fileNameOf(const std::string& path) {
    const size_t slash = path.find_last_of("/\\");
    return slash == std::string::npos ? path : path.substr(slash + 1);
}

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

unsigned int loadTexture(const std::string& path) {
    int w = 0, h = 0, n = 0;
    stbi_set_flip_vertically_on_load(1);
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

}

Model::Model(const std::string& objPath) {
    const std::string baseDir = directoryOf(objPath);
    const std::string label = fileNameOf(objPath);

    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(objPath, aiProcess_Triangulate |
        aiProcess_GenNormals | aiProcess_JoinIdenticalVertices | aiProcess_PreTransformVertices);
    if (!scene || !scene->mRootNode || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE)) {
        std::cerr << "[Model] FAILED to load " << objPath << ": " << importer.GetErrorString() << std::endl;
        return;
    }

    minBounds = glm::vec3(FLT_MAX);
    maxBounds = glm::vec3(-FLT_MAX);

    std::map<std::string, unsigned int> cache;
    auto textureFor = [&](const std::string& rawName) -> unsigned int {
        if (rawName.empty()) return 0;
        std::string name = rawName;
        std::replace(name.begin(), name.end(), '\\', '/');
        auto it = cache.find(name);
        if (it != cache.end()) return it->second;

        unsigned int tex = loadTexture(baseDir + name);
        if (!tex) tex = loadTexture(baseDir + fileNameOf(name));
        if (!tex) tex = loadTexture(name);
        if (tex) {
            m_ownedTextures.push_back(tex);
        } else {
            std::cerr << "[Model] " << label << ": texture not found: " << rawName
                      << " (looked in " << baseDir << ")" << std::endl;
        }
        cache[name] = tex;
        return tex;
    };

    for (unsigned int meshIndex = 0; meshIndex < scene->mNumMeshes; ++meshIndex) {
        const aiMesh& mesh = *scene->mMeshes[meshIndex];
        std::vector<unsigned int> indices;
        indices.reserve(static_cast<size_t>(mesh.mNumFaces) * 3);
        for (unsigned int i = 0; i < mesh.mNumFaces; ++i) {
            const aiFace& face = mesh.mFaces[i];
            if (face.mNumIndices != 3) continue;
            indices.insert(indices.end(), face.mIndices, face.mIndices + 3);
            for (unsigned int j = 0; j < 3; ++j) {
                const aiVector3D& p = mesh.mVertices[face.mIndices[j]];
                const glm::vec3 position(p.x, p.y, p.z);
                minBounds = glm::min(minBounds, position);
                maxBounds = glm::max(maxBounds, position);
            }
        }
        if (indices.empty()) continue;

        std::vector<float> vertices;
        vertices.reserve(static_cast<size_t>(mesh.mNumVertices) * 8);
        for (unsigned int i = 0; i < mesh.mNumVertices; ++i) {
            const aiVector3D& p = mesh.mVertices[i];
            const aiVector3D normal = mesh.HasNormals() ? mesh.mNormals[i] : aiVector3D(0, 1, 0);
            const aiVector3D uv = mesh.HasTextureCoords(0) ? mesh.mTextureCoords[0][i] : aiVector3D();
            vertices.insert(vertices.end(), {p.x, p.y, p.z, normal.x, normal.y, normal.z, uv.x, uv.y});
        }

        Part part;
        part.indexCount = static_cast<int>(indices.size());
        m_triangles += indices.size() / 3;
        const aiMaterial& material = *scene->mMaterials[mesh.mMaterialIndex];
        aiString diffusePath;
        if (material.GetTexture(aiTextureType_DIFFUSE, 0, &diffusePath) == AI_SUCCESS)
            part.texture = textureFor(diffusePath.C_Str());
        if (!part.texture) {
            aiColor3D diffuse(1, 1, 1);
            aiString name;
            material.Get(AI_MATKEY_NAME, name);
            if (std::string(name.C_Str()) != AI_DEFAULT_MATERIAL_NAME)
                material.Get(AI_MATKEY_COLOR_DIFFUSE, diffuse);
            part.colorMul = glm::vec3(diffuse.r, diffuse.g, diffuse.b);
            part.texture = whiteTexture();
        }

        glGenVertexArrays(1, &part.vao);
        glGenBuffers(1, &part.vbo);
        glGenBuffers(1, &part.ebo);
        glBindVertexArray(part.vao);
        glBindBuffer(GL_ARRAY_BUFFER, part.vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, part.ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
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
              << " part(s), " << m_ownedTextures.size() << " texture(s)" << std::endl;
}

Model::~Model() {
    for (const Part& p : m_parts) {
        glDeleteBuffers(1, &p.ebo);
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
        glDrawElements(GL_TRIANGLES, p.indexCount, GL_UNSIGNED_INT, nullptr);
    }
    glBindVertexArray(0);
}

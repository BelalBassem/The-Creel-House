#ifndef MODEL_H
#define MODEL_H

#include <glad.h>
#include <glm/glm.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "stb_image.h"

#include "mesh.h"
#include "shader.h"

#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <limits>

inline unsigned int TextureFromFile(const std::string& path);

class Model {
public:
    std::vector<Texture> textures_loaded;
    std::vector<Mesh>    meshes;
    std::string directory;

    glm::vec3 minBounds{0.0f}, maxBounds{0.0f};

    Model() = default;

    explicit Model(const std::string& path)
    {
        loadModel(path);
    }

    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    ~Model()
    {
        clear();
    }

    void load(const std::string& path)
    {
        clear();
        loadModel(path);
    }

    void clear()
    {
        meshes.clear();
        for (const Texture& texture : textures_loaded)
            glDeleteTextures(1, &texture.id);
        textures_loaded.clear();
        if (whiteTexture)
            glDeleteTextures(1, &whiteTexture);
        whiteTexture = 0;
        triangles = 0;
        directory.clear();
        minBounds = maxBounds = glm::vec3(0.0f);
    }

    void Draw(const Shader& shader, const glm::mat4& transform,
              glm::vec3 scale = glm::vec3(1.0f), glm::vec3 glow = glm::vec3(0.0f)) const
    {
        shader.setMat4("u_Model", transform);
        shader.setVec3("u_Emissive", glow);
        for (const Mesh& mesh : meshes)
        {
            shader.setVec3("u_Tint", scale * mesh.color);
            mesh.Draw(shader);
        }
    }

private:
    size_t triangles = 0;
    unsigned int whiteTexture = 0;

    static std::string fileName(const std::string& path)
    {
        const size_t slash = path.find_last_of("/\\");
        if (slash == std::string::npos) {
            return path;
        } else {
            return path.substr(slash + 1);
        }
    }

    void loadModel(const std::string& path)
    {
        Assimp::Importer importer;
        const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate |
            aiProcess_GenNormals | aiProcess_JoinIdenticalVertices | aiProcess_PreTransformVertices);
        if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
        {
            std::cerr << "[Model] FAILED to load " << path << ": " << importer.GetErrorString() << std::endl;
            return;
        }

        const size_t slash = path.find_last_of("/\\");
        if (slash == std::string::npos) {
            directory = "./";
        } else {
            directory = path.substr(0, slash + 1);
        }

        minBounds = glm::vec3(std::numeric_limits<float>::max());
        maxBounds = -minBounds;
        processNode(scene->mRootNode, scene);

        if (meshes.empty())
        {
            minBounds = maxBounds = glm::vec3(0.0f);
            std::cerr << "[Model] " << fileName(path) << ": no triangles" << std::endl;
            return;
        }
        std::cout << "[Model] " << fileName(path) << ": " << triangles << " triangles, "
                  << meshes.size() << " part(s), " << textures_loaded.size() << " texture(s)" << std::endl;
    }

    void processNode(aiNode* node, const aiScene* scene)
    {
        for (unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            processMesh(mesh, scene);
        }
        for (unsigned int i = 0; i < node->mNumChildren; i++)
            processNode(node->mChildren[i], scene);
    }

    void processMesh(const aiMesh* mesh, const aiScene* scene)
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture> textures;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++)
        {
            Vertex vertex;
            vertex.Position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);

            if (mesh->HasNormals())
                vertex.Normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
            else
                vertex.Normal = glm::vec3(0.0f, 1.0f, 0.0f);

            if (mesh->mTextureCoords[0])
                vertex.TexCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
            else
                vertex.TexCoords = glm::vec2(0.0f, 0.0f);

            vertices.push_back(vertex);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; i++)
        {
            const aiFace& face = mesh->mFaces[i];
            if (face.mNumIndices != 3)
                continue;
            indices.insert(indices.end(), face.mIndices, face.mIndices + 3);
            for (unsigned int j = 0; j < 3; j++)
            {
                const glm::vec3& position = vertices[face.mIndices[j]].Position;
                minBounds = glm::min(minBounds, position);
                maxBounds = glm::max(maxBounds, position);
            }
        }
        if (indices.empty())
            return;
        triangles += indices.size() / 3;

        glm::vec3 color(1.0f);
        const aiMaterial& material = *scene->mMaterials[mesh->mMaterialIndex];
        aiString path;
        if (material.GetTexture(aiTextureType_DIFFUSE, 0, &path) == AI_SUCCESS)
        {
            const Texture texture = loadMaterialTexture(path.C_Str());
            if (texture.id)
                textures.push_back(texture);
        }
        if (textures.empty())
        {
            aiColor3D diffuse(1.0f, 1.0f, 1.0f);
            aiString name;
            material.Get(AI_MATKEY_NAME, name);
            if (std::string(name.C_Str()) != AI_DEFAULT_MATERIAL_NAME)
                material.Get(AI_MATKEY_COLOR_DIFFUSE, diffuse);
            color = {diffuse.r, diffuse.g, diffuse.b};
            textures.push_back({getWhiteTexture(), {}});
        }

        meshes.emplace_back(std::move(vertices), std::move(indices), std::move(textures));
        meshes.back().color = color;
    }

    Texture loadMaterialTexture(std::string path)
    {
        if (path.empty())
            return {0, {}};
        std::replace(path.begin(), path.end(), '\\', '/');
        for (const Texture& texture : textures_loaded)
            if (texture.path == path)
                return texture;

        unsigned int id = TextureFromFile(directory + path);
        if (!id)
            id = TextureFromFile(directory + fileName(path));
        if (!id)
            id = TextureFromFile(path);
        if (id)
            textures_loaded.push_back({id, path});
        else
            std::cerr << "[Model] texture not found: " << path << " (looked in " << directory << ")" << std::endl;
        return {id, path};
    }

    unsigned int getWhiteTexture()
    {
        if (!whiteTexture)
        {
            const unsigned char pixel[] = {255, 255, 255, 255};
            glGenTextures(1, &whiteTexture);
            glBindTexture(GL_TEXTURE_2D, whiteTexture);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        }
        return whiteTexture;
    }
};

inline unsigned int TextureFromFile(const std::string& path)
{
    int width, height, channels;
    stbi_set_flip_vertically_on_load(1);
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
    if (!data)
        return 0;

    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    return textureID;
}
#endif

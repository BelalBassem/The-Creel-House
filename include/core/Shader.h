#pragma once
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

// A linked vertex + fragment program loaded from two files.
// Compile/link errors are printed with the file name; on failure the program id is 0
// (draw calls then do nothing instead of crashing).
class Shader {
public:
    Shader(const std::string& vertPath, const std::string& fragPath);
    ~Shader();
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;
    bool valid() const { return m_id != 0; }
    unsigned int id() const { return m_id; }

    void setInt(const char* name, int v) const;
    void setFloat(const char* name, float v) const;
    void setBool(const char* name, bool v) const;
    void setVec2(const char* name, const glm::vec2& v) const;
    void setVec3(const char* name, const glm::vec3& v) const;
    void setVec4(const char* name, const glm::vec4& v) const;
    void setMat4(const char* name, const glm::mat4& m) const;

private:
    int location(const char* name) const;   // cached glGetUniformLocation

    unsigned int m_id = 0;
    std::string m_label;                    // "basic.vert + basic.frag", for messages
    mutable std::unordered_map<std::string, int> m_locations;
};

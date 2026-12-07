#include "core/Shader.h"
#include "core/GL.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <glm/gtc/type_ptr.hpp>

namespace {

std::string fileName(const std::string& path) {
    const size_t slash = path.find_last_of("/\\");
    return slash == std::string::npos ? path : path.substr(slash + 1);
}

bool readFile(const std::string& path, std::string& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    out = ss.str();
    return true;
}

unsigned int compile(GLenum type, const std::string& src, const std::string& path) {
    const unsigned int s = glCreateShader(type);
    const char* c = src.c_str();
    glShaderSource(s, 1, &c, nullptr);
    glCompileShader(s);
    int ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        int len = 0;
        glGetShaderiv(s, GL_INFO_LOG_LENGTH, &len);
        std::string log(len > 1 ? len : 1, '\0');
        glGetShaderInfoLog(s, len, nullptr, log.data());
        std::cerr << "[Shader] compile error in " << path << ":\n" << log << std::endl;
        glDeleteShader(s);
        return 0;
    }
    return s;
}

} // namespace

Shader::Shader(const std::string& vertPath, const std::string& fragPath)
    : m_label(fileName(vertPath) + " + " + fileName(fragPath)) {
    std::string vsrc, fsrc;
    if (!readFile(vertPath, vsrc)) { std::cerr << "[Shader] cannot open " << vertPath << std::endl; return; }
    if (!readFile(fragPath, fsrc)) { std::cerr << "[Shader] cannot open " << fragPath << std::endl; return; }

    const unsigned int vs = compile(GL_VERTEX_SHADER, vsrc, vertPath);
    const unsigned int fs = compile(GL_FRAGMENT_SHADER, fsrc, fragPath);
    if (!vs || !fs) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        return;
    }

    const unsigned int prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    glDeleteShader(vs);
    glDeleteShader(fs);

    int ok = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        int len = 0;
        glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
        std::string log(len > 1 ? len : 1, '\0');
        glGetProgramInfoLog(prog, len, nullptr, log.data());
        std::cerr << "[Shader] link error in " << m_label << ":\n" << log << std::endl;
        glDeleteProgram(prog);
        return;
    }
    m_id = prog;
}

Shader::~Shader() {
    if (m_id) glDeleteProgram(m_id);
}

void Shader::use() const { glUseProgram(m_id); }

int Shader::location(const char* name) const {
    if (!m_id) return -1;
    auto it = m_locations.find(name);
    if (it != m_locations.end()) return it->second;
    const int loc = glGetUniformLocation(m_id, name);
    m_locations.emplace(name, loc);   // -1 is cached too: setting a missing uniform is a no-op
    return loc;
}

void Shader::setInt(const char* n, int v) const { glUniform1i(location(n), v); }
void Shader::setFloat(const char* n, float v) const { glUniform1f(location(n), v); }
void Shader::setBool(const char* n, bool v) const { glUniform1i(location(n), v ? 1 : 0); }
void Shader::setVec2(const char* n, const glm::vec2& v) const { glUniform2fv(location(n), 1, glm::value_ptr(v)); }
void Shader::setVec3(const char* n, const glm::vec3& v) const { glUniform3fv(location(n), 1, glm::value_ptr(v)); }
void Shader::setVec4(const char* n, const glm::vec4& v) const { glUniform4fv(location(n), 1, glm::value_ptr(v)); }
void Shader::setMat4(const char* n, const glm::mat4& m) const {
    glUniformMatrix4fv(location(n), 1, GL_FALSE, glm::value_ptr(m));
}

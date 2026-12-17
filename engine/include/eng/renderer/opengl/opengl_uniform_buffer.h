#ifndef OPENGL_UNIFORM_BUFFER_H
#define OPENGL_UNIFORM_BUFFER_H

#include "eng/renderer/buffer/uniform_buffer.h"
#include <glad/glad.h>

namespace eng {
class OpenGLUniformBuffer final : public UniformBuffer {
public:
  explicit OpenGLUniformBuffer(std::size_t size) {
    glGenBuffers(1, &m_id);
    glBindBuffer(GL_UNIFORM_BUFFER, m_id);
    glBufferData(GL_UNIFORM_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, 0, m_id);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
  }
  ~OpenGLUniformBuffer() override {}

  void SetData(const void *data, std::size_t size,
               std::size_t offset = 0) override {
    glBindBuffer(GL_UNIFORM_BUFFER, m_id);
    glBufferSubData(GL_UNIFORM_BUFFER, offset, size, data);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
  }

private:
  GLuint m_id;
  std::size_t m_size = 0;
};
} // namespace eng
#endif

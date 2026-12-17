#ifndef UNIFORM_BUFFER_H
#define UNIFORM_BUFFER_H

#include <cstdio>

namespace eng {
class UniformBuffer {
public:
  virtual ~UniformBuffer() = default;

  virtual void SetData(const void *data, std::size_t size,
                       std::size_t offset = 0) = 0;
};
} // namespace eng
#endif

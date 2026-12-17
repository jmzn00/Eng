#ifndef GRAPHICS_DEVICE_H
#define GRAPHICS_DEVICE_H

#include "eng/renderer/buffer/uniform_buffer.h"
#include <memory>
namespace eng {
class GraphicsDevice {
public:
  virtual std::unique_ptr<UniformBuffer>
  CreateUniformBuffer(std::size_t size) = 0;
};
} // namespace eng
#endif

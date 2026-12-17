#ifndef OPENGL_GRAPHICS_DEVICE_H
#define OPENGL_GRAPHICS_DEVICE_H
#include "eng/graphics/graphics_device.h"
#include "eng/renderer/opengl/opengl_uniform_buffer.h"
namespace eng {

class OpenGLGraphicsDevice final : public GraphicsDevice {
public:
  std::unique_ptr<UniformBuffer>
  CreateUniformBuffer(std::size_t size) override {
    return std::make_unique<OpenGLUniformBuffer>(size);
  }
};
} // namespace eng
#endif

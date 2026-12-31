#ifndef WINDOW_H
#define WINDOW_H

#include <GLFW/glfw3.h>
#include <cstdint>
#include <glad/glad.h>
#include <string>

namespace eng {
enum class GraphicsBackend { OPEN_GL, VULKAN };
class Window {
public:
  explicit Window(uint32_t width, uint32_t height, GraphicsBackend backend);
  ~Window();
  Window(const Window &) = delete;
  Window(Window &&) = delete;
  Window &operator=(const Window &) = delete;
  Window &operator=(Window &&) = delete;

  bool Create(const std::string title);
  void Focus();
  void SetSize(uint32_t width, uint32_t height);
  bool SetIcon(const std::string &path);
  uint32_t GetWidth() const;
  uint32_t GetHeight() const;
  float GetAspect() const;

  GLFWwindow *GetNativeWindow() const;

private:
  GLFWwindow *m_window = nullptr;
  uint32_t m_width;
  uint32_t m_height;
  GraphicsBackend m_backend;
  float m_aspect;
};
} // namespace eng
#endif // !WINDOW_H

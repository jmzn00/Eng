#include "eng/window/window.h"
#include "eng/util/stb_image.h"
#include <GLFW/glfw3.h>

namespace eng {
Window::Window(uint32_t width, uint32_t height, GraphicsBackend backend)
    : m_width{width}, m_height{height}, m_backend{backend},
      m_aspect{static_cast<float>(width) / static_cast<float>(height)} {}
Window::~Window() {
  if (m_window != nullptr) {
    glfwDestroyWindow(m_window);
    m_window = nullptr;
  }
}
bool Window::Create(const std::string title) {
  glfwDefaultWindowHints();

  switch (m_backend) {
  case GraphicsBackend::OPEN_GL:
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    break;
  case GraphicsBackend::VULKAN:
    return false;
    break;
  }

  if (glfwGetPlatform() == GLFW_PLATFORM_WAYLAND) {
    glfwWindowHintString(GLFW_WAYLAND_APP_ID, "com.eng.editor");
  }
  m_window =
      glfwCreateWindow(m_width, m_height, title.c_str(), nullptr, nullptr);
  if (!m_window) {
    return false;
  }
  glfwMakeContextCurrent(m_window);
  return true;
}
void Window::Focus() { glfwFocusWindow(m_window); }
void Window::SetSize(uint32_t width, uint32_t height) {
  m_width = width;
  m_height = height;
  m_aspect = (float)width / (float)height;

  glViewport(0, 0, width, height);
}
bool Window::SetIcon(const std::string &path) {
  GLFWimage icon{};
  icon.pixels = stbi_load(path.c_str(),
                          &icon.width,
                          &icon.height,
                          nullptr,
                          STBI_rgb_alpha);
  if (!icon.pixels) {
    return false;
  }

  glfwSetWindowIcon(m_window, 1, &icon);
  stbi_image_free(icon.pixels);
  return true;
}
float Window::GetAspect() const { return m_aspect; }
uint32_t Window::GetWidth() const { return m_width; }
uint32_t Window::GetHeight() const { return m_height; }
GLFWwindow *Window::GetNativeWindow() const { return m_window; }
} // namespace eng

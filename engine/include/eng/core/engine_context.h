#ifndef ENGINE_CONTEXT_H
#define ENGINE_CONTEXT_H
#include <GLFW/glfw3.h>
#include <eng/core/logger.h>
#include <eng/graphics/graphics_api.h>
#include <eng/input/input.h>
#include <eng/renderer/renderer.h>
#include <eng/window/window.h>

#include <eng/event/event_bus.h>
#include <eng/event/events/window_resize_event.h>

#include <stdexcept>
#include <typeindex>
#include <unordered_map>

namespace eng {
class EngineContext {
public:
  EngineContext(Window &window, Logger &logger, GraphicsAPI &graphics,
                Input &input, Renderer &renderer)
      : m_window{window}, m_logger{logger}, m_graphicsApi{graphics},
        m_input{input}, m_renderer{renderer} {}
  template <typename T> void RegisterSubsystem(T &subsystem) {
    m_subsystems[std::type_index(typeid(T))] = &subsystem;
  }
  template <typename T> T *TryGetSubsystem() const {
    auto it = m_subsystems.find(std::type_index(typeid(T)));
    return it == m_subsystems.end() ? nullptr : static_cast<T *>(it->second);
  }
  template <typename T> T &GetSubsystem() const {
    auto *subsystem = TryGetSubsystem<T>();
    if (!subsystem) {
      throw std::logic_error("SUBSYSTEM NOT REGISTERED");
    }
    return *subsystem;
  }
  GLFWwindow *GetNativeWindow() { return m_window.GetNativeWindow(); }
  Window &GetWindow() const { return m_window; }
  Logger &GetLogger() const { return m_logger; }
  GraphicsAPI &GetGraphicsAPI() const { return m_graphicsApi; }
  Renderer &GetRenderer() const { return m_renderer; }
  Input &GetInput() const { return m_input; }
  Event<WindowResizeEvent> &WindowResizeEvents() { return m_windowResizeEvent; }

private:
  std::unordered_map<std::type_index, void *> m_subsystems;

  Renderer &m_renderer;
  Window &m_window;
  Logger &m_logger;
  GraphicsAPI &m_graphicsApi;
  Input &m_input;

  Event<WindowResizeEvent> m_windowResizeEvent;
};
} // namespace eng
#endif // !ENGINE_CONTEXT_H

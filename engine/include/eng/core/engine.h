#ifndef ENGINE_H
#define ENGINE_H
#include "eng/graphics/graphics_device.h"
#include "eng/platform/launch_options.h"
#include <eng/core/application.h>
#include <eng/core/engine_context.h>
#include <eng/core/logger.h>
#include <eng/graphics/graphics_api.h>
#include <eng/graphics/shader_program.h>
#include <eng/input/input.h>
#include <eng/renderer/renderer.h>
#include <eng/time/time.h>
#include <eng/window/window.h>
#include <glad/glad.h>
#include <memory>

#include <eng/asset/asset_manager.h>

namespace eng {
class Engine {
public:
  explicit Engine(LaunchOptions &options);

private:
  Engine(const Engine &) = delete;
  Engine(Engine &&) = delete;
  Engine &operator=(const Engine &) = delete;
  Engine &operator=(Engine &&) = delete;

  static void FrameBufferSizeCallback(GLFWwindow *window, int width,
                                      int height);
  static void ScrollCallback(GLFWwindow *window, double xOffset,
                             double yOffset);

public:
  bool Init();
  void Run();
  void Destroy();
  void SetApplication(std::unique_ptr<Application> app);
  Application *GetApplication();

private:
  LaunchOptions &m_options;

  std::unique_ptr<EngineContext> m_context;
  std::unique_ptr<Application> m_application;
  std::unique_ptr<Renderer> m_renderer;
  std::unique_ptr<Window> m_window;

  std::unique_ptr<GraphicsDevice> m_graphicsDevice;

  Time m_time{};
  Input m_input{};
  GraphicsAPI m_graphicsApi;
  Logger m_logger;

  AssetManager m_assets{};

  GLuint m_gpuQuery = 0;
  bool m_gpuQueryPending = false;
};
} // namespace eng
#endif // !ENGINE_H

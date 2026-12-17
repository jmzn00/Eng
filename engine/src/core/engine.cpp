#include "GLFW/glfw3.h"
#include "eng/platform/launch_options.h"
#include "eng/window/window.h"
#include <eng/core/engine.h>
#include <eng/profiler/profiler.h>
#include <iostream>

#include "eng/graphics/opengl/opengl_graphics_device.h"

namespace eng {
void Engine::FrameBufferSizeCallback(GLFWwindow *window, int w, int h) {
  auto *engine = static_cast<Engine *>(glfwGetWindowUserPointer(window));

  if (!engine) {
    std::cout << "ENGINE::FRAME_BUFFER_SIZE_CALLBACK:: ENGINE NULL";
    return;
  }
  engine->m_window->SetSize(static_cast<uint32_t>(w), static_cast<uint32_t>(h));

  engine->m_context->WindowResizeEvents().Publish(
      {static_cast<uint32_t>(w), static_cast<uint32_t>(h)});
}
void Engine::ScrollCallback(GLFWwindow *window, double xo, double yo) {
  auto *engine = static_cast<Engine *>(glfwGetWindowUserPointer(window));
  if (!engine) {
    std::cout << "ENGINE::SCROLL_CALLBACK:: ENGINE NULL";
    return;
  }
  engine->m_input.AddScroll(static_cast<float>(xo), static_cast<float>(yo));
}
Engine::Engine(LaunchOptions &options) : m_options{options} {}
bool Engine::Init() {
  if (!m_application) {
    std::cerr << "ENGINE::INIT: NO APPLICATION";
    return false;
  }

  if (!glfwInit()) {
    std::cerr << "ENGINE::INIT: FAILED TO INIT GLFW\n";
    return false;
  }
  GraphicsBackend backend = GraphicsBackend::OPEN_GL;
  switch (backend) {
  case GraphicsBackend::OPEN_GL:
    m_graphicsDevice = std::make_unique<OpenGLGraphicsDevice>();
    break;
  case GraphicsBackend::VULKAN:
    return false;
  default:
    return false;
  }

  m_window = std::make_unique<Window>(static_cast<uint32_t>(m_options.width),
                                      static_cast<uint32_t>(m_options.height),
                                      backend);

  if (!m_window->Create("ENG")) {
    std::cerr << "[ENGINE] FAILED TO CREATE WINDOW";
    return false;
  }
  glfwSetWindowUserPointer(m_window->GetNativeWindow(), this);
  glfwSetFramebufferSizeCallback(m_window->GetNativeWindow(),
                                 FrameBufferSizeCallback);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "ENGINE::INIT: FAILED TO INIT GLAD\n";
    return false;
  }
  if (!m_graphicsApi.Init()) {
    std::cerr << "[ENGINE] FAILED TO INIT GRAPHICS API\n";
    return false;
  }
  if (!m_input.Init(m_window->GetNativeWindow())) {
    std::cerr << "[ENGINE] FAILED TO INIT INPUT\n";
    return false;
  }

  m_assets.Init();
  m_renderer = std::make_unique<Renderer>(*m_graphicsDevice, m_graphicsApi);
  m_context = std::make_unique<EngineContext>(
      *m_window, m_logger, m_graphicsApi, m_input, *m_renderer);

  m_context->RegisterSubsystem(m_input);
  m_context->RegisterSubsystem(*m_window);
  m_context->RegisterSubsystem(m_logger);
  m_context->RegisterSubsystem(m_graphicsApi);
  m_context->RegisterSubsystem(*m_renderer);

  glGenQueries(1, &m_gpuQuery);

  return m_application->Init(*m_context);
}
void Engine::Run() {
  m_graphicsApi.SetClearColor(0.5, 0.5, 0.5, 1);

  while (!m_application->NeedsToBeClosed()) {
    Profiler::Get().BeginFrame();

    if (m_gpuQueryPending) {
      GLint available = GL_FALSE;
      glGetQueryObjectiv(m_gpuQuery, GL_QUERY_RESULT_AVAILABLE, &available);

      if (available) {
        GLuint64 nanoseconds = 0;
        glGetQueryObjectui64v(m_gpuQuery, GL_QUERY_RESULT, &nanoseconds);

        Profiler::Get().SetGpuMs(static_cast<double>(nanoseconds) /
                                 1'000'000.0);

        m_gpuQueryPending = false;
      }
    }

    glfwPollEvents();
    m_input.Update(m_window->GetNativeWindow());
    m_time.Update();

    const bool measureGpu = !m_gpuQueryPending;
    if (measureGpu)
      glBeginQuery(GL_TIME_ELAPSED, m_gpuQuery);

    m_graphicsApi.ClearBuffers();
    m_application->Update(m_time.Delta());

    if (measureGpu) {
      glEndQuery(GL_TIME_ELAPSED);
      m_gpuQueryPending = true;
    }

    glfwSwapBuffers(m_window->GetNativeWindow());

    Profiler::Get().EndFrame();
  }
}
void Engine::Destroy() {
  if (m_application) {
    m_application->Destroy();
    m_application.reset();
  }
  glDeleteQueries(1, &m_gpuQuery);

  m_renderer.reset();
  m_window.reset();
  m_context.reset();

  glfwTerminate();
}
void Engine::SetApplication(std::unique_ptr<Application> app) {
  m_application = std::move(app);
}
Application *Engine::GetApplication() { return m_application.get(); }
} // namespace eng

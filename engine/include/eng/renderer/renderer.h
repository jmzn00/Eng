#ifndef RENDERER_H
#define RENDERER_H

#include "eng/entity/components/light/light_component.h"
#include "eng/graphics/framebuffer.h"
#include "eng/graphics/graphics_api.h"
#include "eng/graphics/graphics_device.h"
#include "eng/renderer/buffer/uniform_buffer.h"
#include "eng/renderer/draw_command.h"
#include "eng/renderer/render_pass.h"
#include "eng/renderer/render_queue.h"
#include "eng/scene/scene_environment.h"

#include <algorithm>
#include <gtc/type_ptr.hpp>
#include <memory>
#include <utility>
#include <vector>

namespace eng {
class Renderer {
public:
  Renderer(GraphicsDevice &device, GraphicsAPI &gapi);
  static Renderer &Get() { return *m_instance; }

  template <typename T, typename... Args> T &AddPass(Args &&...args) {
    static_assert(std::is_base_of_v<RenderPass, T>,
                  "T must derive from RenderPass");

    auto pass = std::make_unique<T>(std::forward<Args>(args)...);

    pass->Init();

    T &ref = *pass;

    auto it =
        std::find_if(m_passes.begin(), m_passes.end(), [&](const auto &other) {
          return static_cast<int>(pass->Stage()) <
                 static_cast<int>(other->Stage());
        });

    m_passes.insert(it, std::move(pass));

    return ref;
  }
  template <typename T> bool HasPass() {
    static_assert(std::is_base_of_v<RenderPass, T>,
                  "T must derive from RenderPass");

    return std::any_of(m_passes.begin(), m_passes.end(), [](const auto &pass) {
      return dynamic_cast<T *>(pass.get()) != nullptr;
    });
  }
  template <typename T> T *GetPass() {
    static_assert(std::is_base_of_v<RenderPass, T>);

    for (auto &pass : m_passes) {
      if (auto *p = dynamic_cast<T *>(pass.get()))
        return p;
    }

    return nullptr;
  }

  void Submit(const DrawCommand &cmd);

  void BeginScene(const RenderCamera &camera,
                  const SceneEnvironment &environment);
  void EndScene();
  void SubmitLight(LightComponent &light);
  void Render(Framebuffer &sceneTarget, Framebuffer &outputTarget);

private:
  void BuildRenderQueue(const RenderCamera &camera);
  inline static Renderer *m_instance = nullptr;

  std::vector<std::unique_ptr<RenderPass>> m_passes;

  std::vector<DrawCommand> m_commands;
  std::vector<LightComponent> m_pointLights;
  std::vector<LightComponent> m_directionalLights;
  std::vector<LightComponent> m_spotLights;

  const SceneEnvironment *m_environment = nullptr;
  const RenderCamera *m_camera = nullptr;

  GraphicsAPI &m_graphicsAPI;

  RenderQueue m_renderQueue;

  std::unique_ptr<UniformBuffer> m_cameraUbo;
};
} // namespace eng
#endif // !RENDERER_H

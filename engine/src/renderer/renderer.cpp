#include "eng/renderer/renderer.h"
#include "eng/graphics/graphics_api.h"
#include "eng/graphics/graphics_device.h"

#include <eng/renderer/passes/debug_pass.h>
#include <eng/renderer/passes/masked_pass.h>
#include <eng/renderer/passes/opaque_pass.h>
#include <eng/renderer/passes/post_process_pass.h>
#include <eng/renderer/passes/skybox_pass.h>
#include <eng/renderer/passes/transparent_pass.h>

namespace eng {
Renderer::Renderer(GraphicsDevice &device, GraphicsAPI &graphicsApi)
    : m_graphicsAPI{graphicsApi} {
  ENG_ASSERT(m_instance == nullptr, "Renderer instance exists");
  m_instance = this;

  AddPass<OpaquePass>();
  AddPass<TransparentPass>();
  AddPass<MaskedPass>();
  AddPass<PostProcessPass>();

  m_cameraUbo = device.CreateUniformBuffer(2 * sizeof(glm::mat4));
}

void Renderer::Submit(const DrawCommand &cmd) {
  m_commands.push_back(cmd);

  switch (cmd.material->GetAlphaMode()) {
  case AlphaMode::Opaque:
    m_renderQueue.opaque.push_back(cmd);
    break;
  case AlphaMode::Mask:
    m_renderQueue.masked.push_back(cmd);
    break;
  case AlphaMode::Blend:
    m_renderQueue.transparent.push_back(cmd);
    break;
  }
}
void Renderer::SubmitLight(LightComponent &light) {
  switch (light.type) {
  case LightType::POINT:
    m_pointLights.push_back(light);
    break;
  case LightType::DIRECTION:
    m_directionalLights.push_back(light);
    break;
  case LightType::SPOT:
    m_spotLights.push_back(light);
    break;
  case LightType::COUNT:
    std::cout << "[RENDERER] INVALID LIGHT TYPE\n";
    break;
  }
}

void Renderer::BeginScene(const RenderCamera &camera,
                          const SceneEnvironment &environment) {
  m_environment = &environment;
  m_camera = &camera;

  m_renderQueue.Clear();
  m_commands.clear();

  m_pointLights.clear();
  m_directionalLights.clear();
  m_spotLights.clear();
}
void Renderer::EndScene() {
  m_camera = nullptr;
  m_environment = nullptr;
}
void Renderer::Render(Framebuffer &sceneTarget, Framebuffer &outputTarget) {
  ENG_ASSERT(m_camera != nullptr, "No active scene");

  BuildRenderQueue(*m_camera);
  constexpr int skyboxUnit = 10;

  RenderContext context{m_graphicsAPI, *m_camera,     m_renderQueue,
                        sceneTarget,   outputTarget,  *m_environment->skybox,
                        skyboxUnit,    m_pointLights, m_directionalLights,
                        m_spotLights};

  Framebuffer::Bind(sceneTarget);
  m_graphicsAPI.ClearBuffers();

  m_cameraUbo->SetData(glm::value_ptr(m_camera->projection), sizeof(glm::mat4),
                       0);
  m_cameraUbo->SetData(glm::value_ptr(m_camera->view), sizeof(glm::mat4),
                       sizeof(glm::mat4));
  m_environment->skybox->Bind(skyboxUnit);

  for (auto &pass : m_passes) {
    pass->Execute(context);
  }
  Framebuffer::BindDefault();
}
void Renderer::BuildRenderQueue(const RenderCamera &camera) {
  // m_renderQueue.commands = m_commands;

  // std::sort(
  //	m_renderQueue.opaque.begin(),
  //	m_renderQueue.opaque.end(),
  //	[&](const DrawCommand& a, const DrawCommand& b)
  //	{
  //		const glm::vec4 aView =
  //			camera.view *
  //			a.worldTransform[3];
  //		const glm::vec4 bView =
  //			camera.view *
  //			b.worldTransform[3];
  //
  //		return aView.z < bView.z;
  //	}
  //);
  std::sort(m_renderQueue.transparent.begin(), m_renderQueue.transparent.end(),
            [&](const DrawCommand &a, const DrawCommand &b) {
              const glm::vec4 aView = camera.view * a.worldTransform[3];
              const glm::vec4 bView = camera.view * b.worldTransform[3];

              return aView.z < bView.z;
            });
}

} // namespace eng

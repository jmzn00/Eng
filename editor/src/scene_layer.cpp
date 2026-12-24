#include "scene_layer.h"
#include "eng/entity/components/camera/camera_component.h"
#include "eng/entity/entity.h"
#include "eng/renderer/render_camera.h"
#include "eng/renderer/viewport.h"
#include "eng/time/stopwatch.h"
#include "viewport/editor_viewport.h"
#include <gtc/matrix_transform.hpp>

namespace eng {
SceneLayer::SceneLayer(EngineContext &ctx, Scene &scene,
                       EditorContext &editorContext)
    : Layer("SceneLayer"), m_engineContext{ctx}, m_scene{scene},
      m_editorContext{editorContext} {
  ctx.GetLogger().Info("[SceneLayer] Initialized");

  m_input = &ctx.GetInput();
}
void SceneLayer::OnAttach() {}
void SceneLayer::Update(float dt) {
  Stopwatch sw{};

  for (auto &viewport : m_editorContext.GetEditorViewports()) {
    viewport->ApplyPendingResize();
    ViewportNavigationInput input{};

    viewport->Update(dt, input);

    const RenderCamera camera = viewport->BuildRenderCamera();
    Viewport &target = viewport->GetRenderViewport();

    target.SetRenderArea();
    m_scene.Render(camera, target.GetSceneTarget(), target.GetOutputTarget());
  }

  Profiler::Get().AddCpuRenderMs(sw.ElapsedMs());
}
void SceneLayer::UpdateCamera(float, Viewport &) {}
} // namespace eng

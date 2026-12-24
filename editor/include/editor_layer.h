#ifndef EDITOR_LAYER_H
#define EDITOR_LAYER_H

#include "editor_component.h"
#include "editor_context.h"
#include "eng/core/engine_context.h"
#include "eng/layer/layer.h"
#include "eng/scene/scene_serializer.h"
#include "entity_component_registry.h"

#include <imgui.h>
#include <imgui_internal.h>
#include <memory>
#include <vector>

namespace eng {
class EditorLayer : public Layer {
public:
  EditorLayer(EngineContext &engineContext, EditorContext &editorContext);
  virtual ~EditorLayer() = default;

  virtual void OnAttach() override;
  virtual void OnDetach() override;

  void Update(float dt) override;
  virtual void OnImGuiRender() override;

private:
  void RegisterComponentEditors(ComponentPropertiesDrawers &drawers);
  void BuildDefaultDockLayout(ImGuiID dockspaceId, const ImVec2 &dockspaceSize);
  bool m_dockLayoutBuilt = false;

  EngineContext &m_engineContext;
  EditorContext &m_editorContext;
  Logger &m_logger;

  std::unique_ptr<SceneSerializer> m_sceneSerializer;
  std::vector<std::unique_ptr<IEditorComponent>> m_components;

  EntityComponentRegistry m_componentRegistry{};
};
} // namespace eng
#endif // !EDITOR_LAYER_H

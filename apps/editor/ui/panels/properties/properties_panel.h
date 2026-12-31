#ifndef PROPERTIES_PANEL_H
#define PROPERTIES_PANEL_H

#include <eng/core/log.h>
#include <eng/scene/scene.h>

#include "editor_component.h"
#include "editor_context.h"

#include "entity_component_registry.h"

namespace eng {
class PropertiesPanel : public IEditorComponent {
public:
  PropertiesPanel(Scene &scene, EditorContext &editorContext,
                  EntityComponentRegistry &components, Logger &log);
  bool Init() override;
  void Update(float dt) override;
  void Draw() override;
  void Destroy() override;

private:
  Scene &m_scene;
  EditorContext &m_editorContext;
  EntityComponentRegistry &m_components;
  Logger &m_log;
};
} // namespace eng
#endif // !PROPERTIES_PANEL_H

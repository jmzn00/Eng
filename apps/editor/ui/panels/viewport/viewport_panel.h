#ifndef VIEWPORT_PANEL_H
#define VIEWPORT_PANEL_H

#include "editor-tools/tool_layer.h"
#include "viewport/editor_viewport.h"
#include <editor_component.h>
#include <string>
namespace eng {
inline std::string MakeViewportWindowName(EditorViewport &viewport) {
  const char *label = "Viewport";
  switch (viewport.GetViewPreset()) {
  case ViewPreset::PERSPECTIVE:
    label = "Perspective";
    break;
  case ViewPreset::FRONT:
    label = "Front";
    break;
  case ViewPreset::SIDE:
    label = "Side";
    break;
  case ViewPreset::TOP:
    label = "Top";
    break;
  }
  return std::string(label) + "###EditorViewport_" +
         std::to_string(viewport.GetID());
}

class ViewportPanel final : public IEditorComponent {
public:
  explicit ViewportPanel(EditorViewport &viewport, ToolLayer &tools)
      : m_viewport(viewport), m_tools(tools) {}
  bool Init() override;
  void Update(float dt) override;
  void Draw() override;
  void Destroy() override {}

private:
  EditorViewport &m_viewport;
  ToolLayer &m_tools;
};
} // namespace eng
#endif

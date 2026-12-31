#ifndef TOOLS_PANEL_H
#define TOOLS_PANEL_H

#include "editor-tools/tool_layer.h"
#include "editor_component.h"

namespace eng {
class EditorIcons;
class ToolsPanel final : public IEditorComponent {
public:
  ToolsPanel(ToolLayer &tools, EditorIcons &icons)
      : m_tools{tools}, m_icons{icons} {}

  bool Init() override;
  void Update(float) override;
  void Draw() override;
  void Destroy() override;

private:
  ToolLayer &m_tools;
  EditorIcons &m_icons;
};
} // namespace eng

#endif

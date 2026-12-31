#ifndef TOOL_LAYER_H
#define TOOL_LAYER_H

#include "eng/layer/layer.h"
#include "tools/editor_tool.h"
#include <memory>
#include <span>
#include <unordered_map>
#include <vector>

namespace eng {
struct ToolInfo {
  std::string id;
  ToolDescriptor descriptor;
};
class ToolLayer final : public Layer {
public:
  explicit ToolLayer(EditorContext &context)
      : Layer("ToolLayer"), m_context(context) {}

  bool Register(std::string id, std::unique_ptr<EditorTool> tool);
  bool Activate(const std::string &id);
  bool IsActive(const std::string &id) const;
  void Deactivate();
  void Cancel();

  void Update(float dt) override;
  void OnImGuiRender() override;
  void OnDetach() override;

  // Called immediately after drawing the viewport image.
  void HandleViewport(EditorViewport &viewport);

  std::span<const ToolInfo> GetTools() const { return m_toolInfos; }

private:
  EditorContext &m_context;
  std::unordered_map<std::string, std::unique_ptr<EditorTool>> m_tools;
  std::vector<ToolInfo> m_toolInfos;
  EditorTool *m_active = nullptr;
  EditorViewport *m_capture = nullptr;
};
} // namespace eng
#endif

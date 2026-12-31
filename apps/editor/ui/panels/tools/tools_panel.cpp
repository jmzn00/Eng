#include "tools_panel.h"
#include "editor_icons.h"
#include <imgui.h>

namespace eng {
bool ToolsPanel::Init() { return true; }
void ToolsPanel::Update(float) {}
void ToolsPanel::Draw() {
  if (ImGui::Begin("Tools")) {
    for (const auto &[id, desc] : m_tools.GetTools()) {
      const auto icon = m_icons.Get(desc.icon);
      const bool active = m_tools.IsActive(id);
      if (active)
        ImGui::PushStyleColor(ImGuiCol_Button,
                              ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));

      ImGui::PushID(id.c_str());
      // Texture2D flips images vertically during loading.
      const bool clicked =
          icon != ImTextureID_Invalid
              ? ImGui::ImageButton("##icon", icon, {24, 24}, {0, 1}, {1, 0})
              : ImGui::Button("?", {32, 32});
      if (clicked)
        m_tools.Activate(id);
      if (ImGui::BeginItemTooltip()) {
        ImGui::TextUnformatted(desc.name.data(),
                               desc.name.data() + desc.name.size());
        if (!desc.description.empty())
          ImGui::TextUnformatted(desc.description.data(),
                                 desc.description.data() +
                                     desc.description.size());
        ImGui::EndTooltip();
      }
      ImGui::PopID();
      if (active)
        ImGui::PopStyleColor();
    }
  }
  ImGui::End();
}
void ToolsPanel::Destroy() {}
} // namespace eng

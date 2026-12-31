#include "viewport_panel.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <imgui.h>

namespace eng {
bool ViewportPanel::Init() { return true; }

void ViewportPanel::Update(float) {}

void ViewportPanel::UpdateCamera(float) {}

void ViewportPanel::Draw() {
  const std::string windowName = MakeViewportWindowName(m_viewport);
  if (ImGui::Begin(windowName.c_str())) {
    const ImVec2 size = ImGui::GetContentRegionAvail();

    const auto width =
        static_cast<uint32_t>(std::max(1.0f, std::floor(size.x)));
    const auto height =
        static_cast<uint32_t>(std::max(1.0f, std::floor(size.y)));

    m_viewport.RequestResize(width, height);

    ImGui::Image(static_cast<ImTextureID>(
                     m_viewport.GetRenderViewport().GetOutputTexture()),
                 size, ImVec2(0, 1), ImVec2(1, 0));

    bool hovered = ImGui::IsWindowHovered();
    bool rmbHeld = ImGui::IsMouseDown(ImGuiMouseButton_Right);

    if (hovered && rmbHeld)
      m_focused = true;

    if (!rmbHeld && m_focused)
      m_focused = false;
  }
  ImGui::End();
}
} // namespace eng

#include "editor-tools/tool_layer.h"
#include <imgui.h>
#include <utility>

#include <iostream>

namespace eng {
bool ToolLayer::Register(std::string id, std::unique_ptr<EditorTool> tool) {
  if (!tool || id.empty()) {
    return false;
  }
  auto [it, inserted] = m_tools.try_emplace(std::move(id), std::move(tool));
  if (!inserted) {
    return false;
  }
  m_toolInfos.push_back({it->first, it->second->GetDescriptor()});

  return true;
}

bool ToolLayer::Activate(const std::string &id) {
  auto it = m_tools.find(id);
  if (it == m_tools.end())
    return false;

  if (m_active != it->second.get()) {
    Deactivate();
    m_active = it->second.get();
    m_active->OnActivate(m_context);
  }
  return true;
}

bool ToolLayer::IsActive(const std::string &id) const {
  auto it = m_tools.find(id);
  return it != m_tools.end() && it->second.get() == m_active;
}

void ToolLayer::Cancel() {
  m_capture = nullptr;
  if (m_active)
    m_active->Cancel(m_context);
}

void ToolLayer::Deactivate() {
  if (m_active) {
    Cancel();
    m_active->OnDeactivate(m_context);
    m_active = nullptr;
  }
}

void ToolLayer::OnDetach() {
  Deactivate();
  m_toolInfos.clear();
  m_tools.clear();
}

void ToolLayer::Update(float dt) {
  if (m_active)
    m_active->Update(m_context, dt);
}

void ToolLayer::OnImGuiRender() {
  // A hidden viewport may have missed the release in the previous frame.
  if ((m_capture && !ImGui::IsMouseDown(ImGuiMouseButton_Left) &&
       !ImGui::IsMouseReleased(ImGuiMouseButton_Left)) ||
      (!ImGui::GetIO().WantTextInput &&
       ImGui::IsKeyPressed(ImGuiKey_Escape, false)))
    Cancel();
}

// called by ViewportPanel
void ToolLayer::HandleViewport(EditorViewport &viewport) {
  if (!m_active ||
      (m_capture ? m_capture != &viewport : !ImGui::IsItemHovered()))
    return;

  const auto &io = ImGui::GetIO();
  const auto origin = ImGui::GetItemRectMin();
  const auto size = ImGui::GetItemRectSize();
  ToolInput input{{io.MousePos.x - origin.x, io.MousePos.y - origin.y},
                  {size.x, size.y},
                  io.KeyShift,
                  io.KeyCtrl,
                  io.KeyAlt};

  if (m_capture) {
    if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
      m_capture = nullptr;
      m_active->OnRelease(m_context, viewport, input);
    } else {
      m_active->OnDrag(m_context, viewport, input);
    }
  } else if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
    if (m_active->OnPress(m_context, viewport, input))
      m_capture = &viewport;
  } else if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
    m_active->OnHover(m_context, viewport, input);
  }
  std::cout << "x: " << input.position.x << " || y: " << input.position.y
            << "\n";
}
} // namespace eng

#include "editor_layer.h"
#include "editor_context.h"
#include "eng/core/engine_context.h"

#include "imgui.h"
#include "panels/console/console.h"
#include "panels/inspector/inspector.h"
#include "panels/post_process/post_process_panel.h"
#include "panels/profiler/profiler_panel.h"
#include "panels/properties/properties_panel.h"
#include "panels/toolbar/toolbar.h"
#include "panels/tools/tools_panel.h"
#include "panels/viewport/viewport_panel.h"

#include <imgui_internal.h>
#include <memory>

namespace eng {
EditorLayer::EditorLayer(EngineContext &engineContext,
                         EditorContext &editorContext, ToolLayer &tools)
    : Layer("EditorLayer"), m_engineContext{engineContext},
      m_editorContext{editorContext}, m_tools{tools},
      m_logger{m_engineContext.GetSubsystem<Logger>()} {}
void EditorLayer::OnAttach() {
  CommandExecutor &commandExecutor = m_editorContext.GetCommandExecutor();
  Scene &currentScene = m_editorContext.GetCurrentScene();

  m_sceneSerializer = std::make_unique<SceneSerializer>(currentScene);

  m_components.push_back(std::make_unique<Console>(commandExecutor, m_logger));
  m_components.push_back(std::make_unique<Inspector>(
      currentScene, m_editorContext, commandExecutor, m_logger));
  m_components.push_back(std::make_unique<PropertiesPanel>(
      currentScene, m_editorContext, m_componentRegistry, m_logger));
  m_components.push_back(
      std::make_unique<Toolbar>(commandExecutor, *m_sceneSerializer,
                                currentScene, m_editorContext, m_logger));
  m_components.push_back(std::make_unique<ProfilerPanel>());

  m_components.push_back(std::make_unique<PostProcessPanel>(commandExecutor));
  m_components.push_back(std::make_unique<ToolsPanel>(m_tools, m_icons));

  for (auto &viewport : m_editorContext.GetEditorViewports()) {
    m_components.push_back(std::make_unique<ViewportPanel>(*viewport, m_tools));
  }
  for (auto &component : m_components) {
    if (!component->Init()) {
      m_logger.Error("[EDITOR] COMPONENT FAILED TO INIT");
    }
  }
}
void EditorLayer::OnDetach() {
  for (auto &component : m_components) {
    component->Destroy();
  }
  m_components.clear();
  m_sceneSerializer.reset();
}
void EditorLayer::Update(float dt) {
  for (auto &component : m_components) {
    component->Update(dt);
  }
}
void EditorLayer::BuildDefaultDockLayout(ImGuiID dockspaceId,
                                         const ImVec2 &dockspaceSize) {
  ImGui::DockBuilderRemoveNode(dockspaceId);

  ImGui::DockBuilderAddNode(dockspaceId, ImGuiDockNodeFlags_DockSpace);
  ImGui::DockBuilderSetNodeSize(dockspaceId, dockspaceSize);

  ImGuiID mainNode = dockspaceId;
  ImGuiID leftNode = 0;
  ImGuiID rightNode = 0;
  ImGuiID bottomNode = 0;

  ImGuiID rightTopNode = 0;
  ImGuiID rightBottomNode = 0;

  ImGui::DockBuilderSplitNode(mainNode, ImGuiDir_Left, 0.05f, &leftNode,
                              &mainNode);
  ImGui::DockBuilderSplitNode(mainNode, ImGuiDir_Right, 0.25f, &rightNode,
                              &mainNode);
  ImGui::DockBuilderSplitNode(rightNode, ImGuiDir_Down, 0.5f, &rightBottomNode,
                              &rightTopNode);
  ImGui::DockBuilderSplitNode(mainNode, ImGuiDir_Down, 0.25f, &bottomNode,
                              &mainNode);

  ImGuiID centerLeft = 0;
  ImGuiID centerRight = 0;

  ImGui::DockBuilderSplitNode(mainNode, ImGuiDir_Left, 0.5f, &centerLeft,
                              &centerRight);

  ImGuiID topLeft = 0;
  ImGuiID btmLeft = 0;
  ImGuiID topRight = 0;
  ImGuiID btmRight = 0;

  ImGui::DockBuilderSplitNode(centerLeft, ImGuiDir_Up, 0.5f, &topLeft,
                              &btmLeft);
  ImGui::DockBuilderSplitNode(centerRight, ImGuiDir_Up, 0.5f, &topRight,
                              &btmRight);

  ImGui::DockBuilderDockWindow("Inspector", rightBottomNode);
  ImGui::DockBuilderDockWindow("Properties", rightTopNode);
  ImGui::DockBuilderDockWindow("Profiler", rightBottomNode);
  ImGui::DockBuilderDockWindow("Console", bottomNode);
  ImGui::DockBuilderDockWindow("PostProcess", rightTopNode);
  ImGui::DockBuilderDockWindow("Tools", leftNode);

  const ImGuiID quadrants[] = {topLeft, topRight, btmLeft, btmRight};
  const auto &viewports = m_editorContext.GetEditorViewports();
  for (std::size_t i = 0; i < viewports.size() && i < 4; ++i) {
    const std::string name = MakeViewportWindowName(*viewports[i]);

    ImGui::DockBuilderDockWindow(name.c_str(), quadrants[i]);
  }

  ImGui::DockBuilderFinish(dockspaceId);
}
void EditorLayer::OnImGuiRender() {
  ImGuiViewport *viewport = ImGui::GetMainViewport();
  const float toolbarHeight = 48.0f;

  ImGui::SetNextWindowPos(
      ImVec2(viewport->Pos.x, viewport->Pos.y + toolbarHeight));
  ImGui::SetNextWindowSize(
      ImVec2(viewport->Size.x, viewport->Size.y - toolbarHeight));
  ImGui::SetNextWindowViewport(viewport->ID);

  ImGuiWindowFlags hostFlags =
      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
      ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
      ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus |
      ImGuiWindowFlags_NoDocking;

  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

  ImGui::Begin("EditorDockspaceHost", nullptr, hostFlags);

  ImGui::PopStyleVar(2);

  ImGuiID dockspaceId = ImGui::GetID("EditorDockspace");
  ImVec2 dockspaceSize = ImGui::GetContentRegionAvail();

  ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f));

  if (!m_dockLayoutBuilt) {
    BuildDefaultDockLayout(dockspaceId, dockspaceSize);
    m_dockLayoutBuilt = true;
  }

  ImGui::End();
  for (auto &component : m_components) {
    component->Draw();
  }
}
} // namespace eng

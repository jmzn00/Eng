#include "editor.h"
#include "editor-tools/tools/select_tool.h"
#include "editor_layer.h"
#include "scene_layer.h"

#include "eng/core/logger.h"
#include "eng/game/game_layer.h"
#include "eng/window/window.h"
#include <imgui.h>

namespace eng {
bool Editor::Init(EngineContext &ctx) {
  ctx.GetWindow().SetIcon(EDITOR_ASSET_DIR "/icons/editor.png");

  m_engineContext = &ctx;
  m_imguiLayer = new ImGuiLayer(ctx.GetNativeWindow(), "ImGuiLayer");
  m_currentScene = std::make_unique<Scene>(ctx, "DefaultScene");

  m_commands.RegisterAll(*m_engineContext, *m_currentScene);
  m_commandContext =
      std::make_unique<CommandContext>(m_engineContext->GetLogger(),
                                       *m_currentScene);
  m_commandExecutor =
      std::make_unique<CommandExecutor>(m_commands, *m_commandContext);

  Logger &logger = m_engineContext->GetSubsystem<Logger>();
  Window &window = m_engineContext->GetSubsystem<Window>();

  for (std::uint32_t i = 0; i < 4; ++i) {
    auto viewport = std::make_unique<EditorViewport>(i + 1);
    if (!viewport->Create(window.GetWidth(), window.GetHeight())) {
      logger.Error("[EDITOR] FAILED TO CREATE VIEWPORT");
      return false;
    }
    viewport->SetViewPreset(static_cast<ViewPreset>(i));
    m_editorViewports.push_back(std::move(viewport));
  }
  m_editorContext = std::make_unique<EditorContext>(*m_commandExecutor,
                                                    *m_currentScene,
                                                    m_editorViewports);
  m_tools = std::make_unique<ToolLayer>(*m_editorContext);
  m_tools->Register("select", std::make_unique<SelectTool>());
  PushOverlay(m_imguiLayer);
  ImGui::GetIO().IniFilename = EDITOR_LAYOUT_PATH;
  PushLayer(new GameLayer(ctx, *m_currentScene));
  PushLayer(m_tools.get());
  PushLayer(new SceneLayer(ctx, *m_currentScene, *m_editorContext));
  PushLayer(new EditorLayer(ctx, *m_editorContext, *m_tools));

  return true;
}
void Editor::Destroy() {
  if (m_tools) {
    m_layerStack.PopLayer(m_tools.get());
    m_tools.reset();
  }
  m_editorContext.reset();
  m_commandExecutor.reset();
  m_commandContext.reset();
  m_currentScene.reset();

  m_imguiLayer = nullptr;
  m_engineContext = nullptr;
}
} // namespace eng

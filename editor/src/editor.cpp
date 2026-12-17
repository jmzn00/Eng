#include "editor.h"
#include "editor_layer.h"
#include "scene_layer.h"
#include <deadlock_layer.h>
#include <eng/game/game_layer.h>

#include "eng/core/logger.h"
#include "eng/window/window.h"

namespace eng {
bool Editor::Init(EngineContext &ctx) {
  m_engineContext = &ctx;
  m_imguiLayer = new ImGuiLayer(ctx.GetNativeWindow(), "ImGuiLayer");
  m_currentScene = std::make_unique<Scene>(ctx, "DefaultScene");

  m_commands.RegisterAll(*m_engineContext, *m_currentScene);
  m_commandContext = std::make_unique<CommandContext>(
      m_engineContext->GetLogger(), *m_currentScene);
  m_commandExecutor =
      std::make_unique<CommandExecutor>(m_commands, *m_commandContext);

  Logger *logger = m_engineContext->TryGetSubsystem<Logger>();
  if (!logger) {
    return false;
  }
  Window *window = m_engineContext->TryGetSubsystem<Window>();
  if (!window) {
    logger->Error("[EDITOR] WINDOW IS NULLPTR");
    return false;
  }

  if (!m_editorViewport.Create(window->GetWidth(), window->GetHeight())) {
    logger->Error("[EDITOR] FAILED TO CREATE EDITOR VIEWPORT");
  }
  if (!m_gameViewport.Create(1, 1)) {
    logger->Error("[EDITOR] FAILED TO CREATE GAME VIEWPORT");
  }

  m_editorContext = std::make_unique<EditorContext>(
      *m_commandExecutor, *m_currentScene, m_editorViewport, m_gameViewport);

  PushOverlay(m_imguiLayer);
  PushLayer(new GameLayer(ctx, *m_currentScene));
  PushLayer(new SceneLayer(ctx, *m_currentScene, *m_editorContext));
  PushLayer(new EditorLayer(ctx, *m_editorContext));

  return true;
}
void Editor::Destroy() {
  m_editorContext.reset();
  m_commandExecutor.reset();
  m_commandContext.reset();
  m_currentScene.reset();

  m_imguiLayer = nullptr;
  m_engineContext = nullptr;
}
} // namespace eng

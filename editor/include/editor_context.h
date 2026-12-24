#ifndef EDITOR_CONTEXT_H
#define EDITOR_CONTEXT_H

#include <cstdint>
#include <eng/camera/camera.h>
#include <eng/command/command_executor.h>
#include <eng/renderer/viewport.h>
#include <eng/scene/scene.h>

#include "viewport/editor_viewport.h"
#include <vector>

namespace eng {
class EditorContext {
public:
  EditorContext(CommandExecutor &commandExecutor, Scene &scene,
                std::vector<std::unique_ptr<EditorViewport>> &editorViewports)
      : m_commandExecutor{commandExecutor}, m_currentScene{scene},
        m_editorViewports{editorViewports} {}

  void SetSelectedEntityId(std::uint32_t entityId) {
    m_selectedEntityId = entityId;
  }
  std::uint32_t GetSelectedEntityId() const { return m_selectedEntityId; }
  CommandExecutor &GetCommandExecutor() const { return m_commandExecutor; }
  Scene &GetCurrentScene() const { return m_currentScene; }
  std::vector<std::unique_ptr<EditorViewport>> &GetEditorViewports() {
    return m_editorViewports;
  }

private:
  std::uint32_t m_selectedEntityId{};
  CommandExecutor &m_commandExecutor;
  Scene &m_currentScene;
  std::vector<std::unique_ptr<EditorViewport>> &m_editorViewports;
};
} // namespace eng
#endif // !EDITOR_CONTEXT_H

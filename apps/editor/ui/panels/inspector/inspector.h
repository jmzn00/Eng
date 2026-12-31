#ifndef INSPECTOR_H
#define INSPECTOR_H

#include "editor_component.h"
#include "editor_context.h"
#include <eng/core/log.h>
#include <eng/scene/scene.h>

#include <eng/command/command_executor.h>

namespace eng {
class Entity;
struct ParentChange {
  std::uint32_t child;
  std::optional<std::uint32_t> parent;
};
class Inspector : public IEditorComponent {
public:
  Inspector(Scene &scene, EditorContext &editorContext,
            CommandExecutor &executor, Logger &log);
  bool Init() override;
  void Update(float dt) override;
  void Draw() override;
  void Destroy() override;

private:
  void DrawEntityNode(Entity &entity);
  Scene &m_scene;

  EditorContext &m_editorContext;
  CommandExecutor &m_executor;
  Logger &m_log;

  char m_renameBuffer[256]{};
  std::optional<ParentChange> m_pendingParentChange;
};
} // namespace eng
#endif // !INSPECTOR_H

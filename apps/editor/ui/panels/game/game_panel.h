#ifndef GAME_PANEL_H
#define GAME_PANEL_H

#include "editor_component.h"
#include "eng/renderer/viewport.h"
#include "eng/scene/scene.h"

namespace eng {

class GamePanel final : public IEditorComponent {
public:
  explicit GamePanel(Scene &scene, Viewport &viewport)
      : m_scene{scene}, m_viewport{viewport} {}
  bool Init() override;
  void Update(float dt) override;
  void Draw() override;
  void Destroy() override;

private:
  Scene &m_scene;
  Viewport &m_viewport;
  bool m_focused{false};
};
} // namespace eng
#endif

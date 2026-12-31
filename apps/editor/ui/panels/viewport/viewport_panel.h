#ifndef VIEWPORT_PANEL_H
#define VIEWPORT_PANEL_H

#include "editor.h"
#include "viewport/editor_viewport.h"
#include <editor_component.h>
#include <eng/camera/camera.h>
#include <eng/scene/scene.h>
#include <string>
namespace eng {
inline std::string MakeViewportWindowName(EditorViewport &viewport) {
  const char *label = "Viewport";
  switch (viewport.GetViewPreset()) {
  case ViewPreset::PERSPECTIVE:
    label = "Perspective";
    break;
  case ViewPreset::FRONT:
    label = "Front";
    break;
  case ViewPreset::SIDE:
    label = "Side";
    break;
  case ViewPreset::TOP:
    label = "Top";
    break;
  }
  return std::string(label) + "###EditorViewport_" +
         std::to_string(viewport.GetID());
}

} // namespace eng
namespace eng {
class ViewportPanel final : public IEditorComponent {
public:
  explicit ViewportPanel(Scene &scene, EditorViewport &viewport)
      : m_scene(scene), m_viewport(viewport) {}
  bool Init() override;
  void Update(float dt) override;
  void Draw() override;
  void Destroy() override {}

private:
  void UpdateCamera(float dt);
  EngineContext *m_engine = nullptr;
  Scene &m_scene;
  EditorViewport &m_viewport;

  bool m_focused = false;
};
} // namespace eng
#endif

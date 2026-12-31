#ifndef EDITOR_VIEWPORT_H
#define EDITOR_VIEWPORT_H

#include "eng/camera/camera.h"
#include "eng/math/ray.h"
#include "eng/renderer/render_camera.h"
#include "eng/renderer/viewport.h"
#include <cstdint>
#include <glm.hpp>

namespace eng {
struct ViewportNavigationInput {
  glm::vec3 movement{0.0f};
  glm::vec2 lookDelta{0.0f};
  glm::vec2 panDelta{0.0f};
  float zoomDelta = 0.0f;
  bool fastMovement = false;
};
enum class ViewPreset { PERSPECTIVE, TOP, FRONT, SIDE };
enum class NavigationMode { FLY, PLANAR };
class EditorViewport {
public:
  explicit EditorViewport(std::uint32_t id) : m_id{id} {}
  bool Create(std::uint32_t width, std::uint32_t height);
  bool Resize(std::uint32_t width, std::uint32_t height);

  void SetViewPreset(ViewPreset preset);
  void Update(float dt, const ViewportNavigationInput &input);
  Ray ScreenToWorldRay(glm::vec2 position, glm::vec2 viewportSize) const;

  void RequestResize(std::uint32_t width, std::uint32_t height);
  void ApplyPendingResize();

  RenderCamera BuildRenderCamera() {
    return {m_camera.GetView(), m_camera.GetProjection(),
            m_camera.GetPosition()};
  }

  Viewport &GetRenderViewport() { return m_viewport; }
  ViewPreset GetViewPreset() { return m_viewPreset; }
  NavigationMode GetNavigationMode() { return m_navigationMode; }
  std::uint32_t GetID() { return m_id; }

private:
  void ConfigurePlanarView(glm::vec3 forward, glm::vec3 up, glm::vec3 target);
  void SetNavigationMode(NavigationMode mode);

  std::uint32_t m_id{0};
  Camera m_camera{};
  Viewport m_viewport{};

  ViewPreset m_viewPreset = ViewPreset::PERSPECTIVE;
  NavigationMode m_navigationMode = NavigationMode::FLY;
};
} // namespace eng

#endif

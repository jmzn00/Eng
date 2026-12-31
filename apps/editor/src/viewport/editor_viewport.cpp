#include "viewport/editor_viewport.h"
#include "eng/camera/camera.h"

namespace eng {
bool EditorViewport::Create(std::uint32_t width, std::uint32_t height) {
  bool complete = m_viewport.Create(width, height);
  if (complete) {
    m_camera.SetViewportSize(width, height);
  }
  return complete;
}
bool EditorViewport::Resize(std::uint32_t width, std::uint32_t height) {
  bool complete = m_viewport.Resize(width, height);
  if (complete) {
    m_camera.SetViewportSize(width, height);
  }
  return complete;
}
void EditorViewport::RequestResize(std::uint32_t width, std::uint32_t height) {
  m_viewport.RequestResize(width, height);
}
void EditorViewport::ApplyPendingResize() {
  const auto oldWidth = m_viewport.GetWidth();
  const auto oldHeight = m_viewport.GetHeight();

  m_viewport.ApplyPendingResize();

  const auto width = m_viewport.GetWidth();
  const auto height = m_viewport.GetHeight();

  if (width != oldWidth || height != oldHeight) {
    m_camera.SetViewportSize(width, height);
  }
}
Ray EditorViewport::ScreenToWorldRay(glm::vec2 position,
                                     glm::vec2 viewportSize) const {
  const float x = (2.0f * position.x) / viewportSize.x - 1.0f;
  const float y = 1.0f - (2.0f * position.y) / viewportSize.y;

  const glm::mat4 invVP =
      glm::inverse(m_camera.GetProjection() * m_camera.GetView());

  glm::vec4 nearPoint = invVP * glm::vec4(x, y, -1.0f, 1.0f);
  glm::vec4 farPoint = invVP * glm::vec4(x, y, 1.0f, 1.0f);

  nearPoint /= nearPoint.w;
  farPoint /= farPoint.w;

  return Ray{glm::vec3(nearPoint),
             glm::normalize(glm::vec3(farPoint) - glm::vec3(nearPoint))};
}
void EditorViewport::SetViewPreset(ViewPreset preset) {
  m_viewPreset = preset;

  glm::vec3 target{};

  switch (preset) {
  case ViewPreset::PERSPECTIVE:
    SetNavigationMode(NavigationMode::FLY);
    m_camera.SetProjectionType(ProjectionType::PERSPECTIVE);
    break;
  case eng::ViewPreset::TOP:
    SetNavigationMode(NavigationMode::PLANAR);
    ConfigurePlanarView({0, -1, 0}, {0, 0, -1}, target);
    break;
  case ViewPreset::FRONT:
    SetNavigationMode(NavigationMode::PLANAR);
    ConfigurePlanarView({0, 0, -1}, {0, 1, 0}, target);
    break;
  case ViewPreset::SIDE:
    SetNavigationMode(NavigationMode::PLANAR);
    ConfigurePlanarView({-1, 0, 0}, {0, 1, 0}, target);
    break;
  }
}
void EditorViewport::SetNavigationMode(NavigationMode mode) {
  if (mode == m_navigationMode) {
    return;
  }
  m_navigationMode = mode;
}
void EditorViewport::ConfigurePlanarView(glm::vec3 forward, glm::vec3 up,
                                         glm::vec3 target) {
  constexpr float distance = 100.0f;

  m_camera.SetProjectionType(ProjectionType::ORTHOGRAPHIC);
  m_camera.SetOrientation(forward, up);
  m_camera.MoveTo(target - forward * distance);
}
void EditorViewport::Update(float dt, const ViewportNavigationInput &input) {
  const float speed = input.fastMovement ? 4.0f : 1.0f;

  const float rotationSpeed = 0.1f;
  const glm::vec3 cameraPosition = m_camera.GetPosition();

  switch (m_navigationMode) {
  case NavigationMode::FLY: {
    m_camera.Yaw += input.lookDelta.x * rotationSpeed;
    m_camera.Pitch -= input.lookDelta.y * rotationSpeed;
    m_camera.Look(m_camera.Pitch, m_camera.Yaw);

    glm::vec3 direction = m_camera.GetRight() * input.movement.x +
                          m_camera.GetUp() * input.movement.y +
                          m_camera.GetForward() * input.movement.z;
    glm::vec3 newPosition = cameraPosition + direction * speed * dt;
    m_camera.MoveTo(newPosition);
    break;
  }
  case NavigationMode::PLANAR: {

    break;
  }
  }
}
} // namespace eng

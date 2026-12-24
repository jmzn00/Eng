#ifndef CAMERA_H
#define CAMERA_H
#include <detail/func_geometric.hpp>
#include <gtc/matrix_transform.hpp>
#include <gtc/quaternion.hpp>
#include <gtc/type_ptr.hpp>
#include <vec3.hpp>
namespace eng {
enum class ProjectionType { PERSPECTIVE, ORTHOGRAPHIC };
class Camera {
public:
  explicit Camera() {
    RecalculateProjection();
    Look(Pitch, Yaw);
  }
  Camera(const Camera &) = delete;
  Camera(Camera &&) = delete;
  Camera &operator=(const Camera &) = delete;
  Camera &operator=(Camera &&) = delete;

  void SetProjectionType(ProjectionType type) {
    m_projectionType = type;
    RecalculateProjection();
  }
  void SetViewportSize(uint32_t w, uint32_t h) {
    if (w == 0 || h == 0) {
      return;
    }
    m_aspectRatio = static_cast<float>(w) / h;
    RecalculateProjection();
  }
  void SetOrthographicHeight(float height) {
    if (height <= 0.0f) {
      return;
    }
    m_orthographicHeight = height;
    RecalculateProjection();
  }
  void SetOrientation(glm::vec3 forward, glm::vec3 upHint) {
    m_forward = glm::normalize(forward);
    m_right = glm::normalize(glm::cross(m_forward, upHint));
    m_up = glm::normalize(glm::cross(m_right, m_forward));

    RecalculateView();
  }
  glm::vec3 GetPosition() const { return m_position; }

  glm::mat4 GetProjection() const { return m_projection; }
  glm::mat4 GetView() const { return m_view; }
  glm::vec3 GetUp() const { return m_up; }
  glm::vec3 GetForward() const { return m_forward; }
  glm::vec3 GetFlatForward() const { return m_flatForward; }
  glm::vec3 GetRight() const { return m_right; }
  void Look(float pitch, float yaw) {
    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    m_forward = glm::normalize(direction);
    RecalculateView();
  }
  void MoveTo(glm::vec3 position) {
    m_position = position;
    RecalculateView();
  }

  float Pitch{};
  float Yaw{-90.0f};

private:
  void RecalculateProjection() {
    switch (m_projectionType) {
    case ProjectionType::PERSPECTIVE:
      m_projection = glm::perspective(glm::radians(m_fov), m_aspectRatio,
                                      m_nearClip, m_farClip);
      break;
    case ProjectionType::ORTHOGRAPHIC: {
      const float halfHeight = m_orthographicHeight * 0.5f;
      const float halfWidth = halfHeight * m_aspectRatio;

      m_projection = glm::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight,
                                m_nearClip, m_farClip);
      break;
    }
    }
  }
  void RecalculateView() {
    m_view = glm::lookAt(m_position, m_position + m_forward, m_up);
  }
  void RecalculateRight() {
    m_right = glm::normalize(glm::cross(m_flatForward, m_up));
  }
  void RecalculateFlatForwarward() {
    m_flatForward = glm::normalize(glm::vec3(m_forward.x, 0.0f, m_forward.z));
  }
  glm::vec3 m_position{0.0, 0.0, 0.0};
  glm::vec3 m_forward{0.0, 0.0, -1.0};
  glm::vec3 m_flatForward{};
  glm::vec3 m_up{0.0, 1.0, 0.0};
  glm::vec3 m_right{};

  glm::mat4 m_projection{1.0};
  glm::mat4 m_view{1.0};

  float m_fov{45.0f};
  float m_aspectRatio{1.0f};
  float m_orthographicHeight{20.0f};
  float m_nearClip{0.1f};
  float m_farClip{1000.0f};

  ProjectionType m_projectionType = ProjectionType::PERSPECTIVE;
};
} // namespace eng
#endif // !CAMERA_H

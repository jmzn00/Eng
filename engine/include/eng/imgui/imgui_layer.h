#ifndef IMGUI_LAYER_H
#define IMGUI_LAYER_H
#include "GLFW/glfw3.h"
#include "eng/layer/layer.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

namespace eng {
class ImGuiLayer : public Layer {
public:
  ImGuiLayer(GLFWwindow *window, const std::string &name);
  ~ImGuiLayer() = default;

  virtual void OnAttach() override;
  virtual void OnDetach() override;

  void Begin();
  void End();

  void SetEditorStyle(ImGuiStyle &style);

private:
  GLFWwindow *m_window;
};
} // namespace eng
#endif // !IMGUI_LAYER_H

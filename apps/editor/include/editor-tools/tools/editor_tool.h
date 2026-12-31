#ifndef EDITOR_TOOL_H
#define EDITOR_TOOL_H

#include <glm.hpp>
#include <string_view>

namespace eng {
class EditorContext;
class EditorViewport;

struct ToolInput {
  // Image-local pixels, measured from the top left. Can leave the image on
  // drag.
  glm::vec2 position;
  glm::vec2 size;
  bool shift;
  bool ctrl;
  bool alt;
};
struct ToolDescriptor {
  std::string_view name;
  std::string_view description;
  std::string_view icon;
};

class EditorTool {
public:
  virtual ~EditorTool() = default;
  virtual void OnActivate(EditorContext &) {}
  virtual void OnDeactivate(EditorContext &) {}
  virtual void Cancel(EditorContext &) {}
  virtual void Update(EditorContext &, float) {}
  virtual ToolDescriptor GetDescriptor() const = 0;

  virtual void OnHover(EditorContext &, EditorViewport &, const ToolInput &) {}
  // Return true to capture this viewport until release or cancellation.
  virtual bool OnPress(EditorContext &, EditorViewport &, const ToolInput &) {
    return false;
  }
  virtual void OnDrag(EditorContext &, EditorViewport &, const ToolInput &) {}
  virtual void OnRelease(EditorContext &, EditorViewport &, const ToolInput &) {
  }
};
} // namespace eng
#endif

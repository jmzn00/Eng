#ifndef PROFILER_PANEL_H
#define PROFILER_PANEL_H

#include <editor_component.h>
#include <eng/core/engine_context.h>
#include <eng/profiler/profiler.h>

namespace eng {
class ProfilerPanel : public IEditorComponent {
public:
  ProfilerPanel();
  bool Init() override;
  void Update(float dt) override;
  void Draw() override;
  void Destroy() override;
};
} // namespace eng
#endif // !PROFILER_PANEL_H

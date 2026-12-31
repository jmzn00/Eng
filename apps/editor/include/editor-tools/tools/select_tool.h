#ifndef SELECT_TOOL_H
#define SELECT_TOOL_H
#include "editor_tool.h"

namespace eng {
class SelectTool final : public EditorTool {
public:
  ToolDescriptor GetDescriptor() const override {
    return {"Select", "Select objects and geometry", "tools/select.png"};
  }
};
} // namespace eng

#endif

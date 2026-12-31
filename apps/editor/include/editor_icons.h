#pragma once

#include <imgui.h>
#include <map>
#include <memory>
#include <string>
#include <string_view>

namespace eng {
class Texture2D;

class EditorIcons {
public:
  ImTextureID Get(std::string_view icon);

private:
  std::map<std::string, std::shared_ptr<Texture2D>, std::less<>> m_icons;
};
} // namespace eng

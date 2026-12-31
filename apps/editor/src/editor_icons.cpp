#include "editor_icons.h"
#include "eng/asset/asset_manager.h"
#include <filesystem>

namespace eng {
ImTextureID EditorIcons::Get(std::string_view icon) {
  auto it = m_icons.find(icon);
  if (it == m_icons.end()) {
    const auto path = std::filesystem::path(EDITOR_ASSET_DIR) / "icons" / icon;
    // Cache missing icons too so the panel can draw a fallback without disk I/O.
    it = m_icons.try_emplace(std::string(icon)).first;
    std::error_code error;
    if (std::filesystem::is_regular_file(path, error))
      it->second = AssetManager::Get().Textures().GetTexture(path.string());
  }
  return it->second ? static_cast<ImTextureID>(it->second->GetId())
                    : ImTextureID_Invalid;
}
} // namespace eng

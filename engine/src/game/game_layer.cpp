#include <eng/game/game_layer.h>

#include <eng/asset/asset_manager.h>
#include <eng/entity/components.h>
#include <eng/entity/entity.h>

namespace eng {
GameLayer::GameLayer(EngineContext &ctx, Scene &scene)
    : Layer("GameLayer"), m_engine{ctx}, m_scene{scene} {}
void GameLayer::OnAttach() {}
void GameLayer::OnDetach() {}
void GameLayer::Update(float dt) {}
} // namespace eng

#pragma once

#include "race.h"
#include <eng/layer/layer.h>
#include <eng/renderer/viewport.h>
#include <eng/scene/scene.h>

namespace night {
class World final : public eng::Layer {
public:
  World(eng::EngineContext &ctx, Race &race);
  void Update(float dt) override;

private:
  Race &race;
  eng::Window &window;
  eng::Viewport viewport;
  eng::Scene scene;
  eng::Entity &ship;
  eng::Entity &camera;
};
} // namespace night

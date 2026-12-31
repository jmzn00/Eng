#pragma once
#include "race.h"
#include <eng/application/application.h>

namespace night {
class NightShift final : public eng::Application {
public:
  bool Init(eng::EngineContext &ctx) override;
  void Destroy() override {}

private:
  Race race;
};
} // namespace night

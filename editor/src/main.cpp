#include "editor.h"
#include <eng/core/engine.h>

enum class CustomMsgTypes : std::uint32_t { FireBullet, MovePlayer };
int main() {

  eng::Engine engine{};

  engine.SetApplication(std::make_unique<eng::Editor>());

  if (engine.Init(1920, 1080)) {
    engine.Run();
  }

  engine.Destroy();

  return 0;
}

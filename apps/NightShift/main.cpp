#include "night_shift.h"
#include <eng/core/engine.h>

int main(int argc, char **argv) {
  eng::LaunchOptions options{1280, 720};
  if (!eng::ParseArgs(argc, argv, options))
    return 1;
  if (options.help) {
    std::cout << "NightShift [--width pixels] [--height pixels]\n";
    return 0;
  }
  eng::Engine engine(options);
  engine.SetApplication(std::make_unique<night::NightShift>());
  bool ready = engine.Init();
  if (ready)
    engine.Run();
  engine.Destroy();
  return ready ? 0 : 1;
}

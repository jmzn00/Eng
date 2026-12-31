#include "editor/include/editor.h"
#include "eng/core/engine.h"
#include "eng/platform/launch_options.h"

int main(int argc, char **argv) {
  eng::LaunchOptions options{};
  if (!eng::ParseArgs(argc, argv, options)) {
    std::cerr << "use --help to see available arguments" << '\n';
    return 1;
  }
  if (options.help) {
    std::cout << "Usage:\n"
              << " --width <pixels> (default: 1920)\n"
              << " --height <pixels> (default: 1080)\n"
              << " --help\n";
    return 0;
  }
  eng::Engine engine{options};
  engine.SetApplication(std::make_unique<eng::Editor>());

  if (engine.Init()) {
    engine.Run();
  }

  engine.Destroy();

  return 0;
}

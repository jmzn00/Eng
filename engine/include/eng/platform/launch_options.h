#ifndef LAUNCH_OPTIONS_H
#define LAUNCH_OPTIONS_H

#include <charconv>
#include <iostream>
#include <string_view>

namespace eng {
struct LaunchOptions {
  int width = 1920;
  int height = 1080;
  bool help = false;
};
inline bool ParsePositiveInt(std::string_view text, int &result) {
  int value = 0;
  const auto [end, error] =
      std::from_chars(text.data(), text.data() + text.size(), value);

  if (error != std::errc{} || end != text.data() + text.size() || value <= 0) {
    return false;
  }
  result = value;
  return true;
}
inline bool ParseArgs(int argc, char **argv, LaunchOptions &options) {
  for (int i = 1; i < argc; ++i) {
    const std::string_view arg = argv[i];

    if (arg == "--help" || arg == "-h") {
      options.help = true;
    } else if (arg == "--width" || arg == "--height") {
      if (i + 1 >= argc) {
        std::cerr << arg << " requires a value" << '\n';
        return false;
      }

      int value = 0;
      if (!ParsePositiveInt(argv[++i], value)) {
        std::cerr << arg << " requires a positive integer" << '\n';
        return false;
      }

      if (arg == "--width") {
        options.width = value;
      } else {
        options.height = value;
      }
    } else {
      std::cerr << "Unknown argument: " << arg << '\n';
      return false;
    }
  }
  return true;
}
} // namespace eng
#endif

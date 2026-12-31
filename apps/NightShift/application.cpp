#include "night_shift.h"
#include "world.h"
#include <cstdio>
#include <imgui.h>

namespace night {
class Pilot final : public eng::Layer {
public:
  Pilot(eng::EngineContext &ctx, Race &race)
      : Layer("Pilot"), ctx(ctx), race(race) {}

  void Update(float) override {
    auto *window = ctx.GetNativeWindow();
    auto &input = ctx.GetInput();
    if (glfwWindowShouldClose(window) || input.IsKeyPressed(GLFW_KEY_ESCAPE))
      eng::Application::Get().SetNeedsToBeClosed(true);

    bool left =
        input.IsKeyPressed(GLFW_KEY_A) || input.IsKeyPressed(GLFW_KEY_LEFT);
    bool right =
        input.IsKeyPressed(GLFW_KEY_D) || input.IsKeyPressed(GLFW_KEY_RIGHT);
    bool space = input.IsKeyPressed(GLFW_KEY_SPACE);
    if (!glfwGetWindowAttrib(window, GLFW_FOCUSED)) {
      if (race.state == Race::Running)
        race.state = Race::Paused;
    } else {
      if (space && !lastSpace)
        race.toggle();
      race.steer((right && !lastRight) - (left && !lastLeft));
    }
    lastSpace = space;
    lastLeft = left;
    lastRight = right;
  }

private:
  eng::EngineContext &ctx;
  Race &race;
  bool lastSpace = false, lastLeft = false, lastRight = false;
};

class Hud final : public eng::Layer {
public:
  explicit Hud(const Race &race) : Layer("HUD"), race(race) {}
  void OnImGuiRender() override {
    auto size = ImGui::GetIO().DisplaySize;
    if (size.x <= 0 || size.y <= 0)
      return;
    auto *draw = ImGui::GetForegroundDrawList();
    const float scale = std::min(size.x / 960, size.y / 540);
    constexpr auto dark = IM_COL32(10, 11, 34, 222);
    constexpr auto aqua = IM_COL32(88, 255, 227, 255);
    auto label = [&](float y, float height, ImU32 color, const char *text) {
      auto *font = ImGui::GetFont();
      float pixels = height * scale;
      float width = font->CalcTextSizeA(pixels, FLT_MAX, 0, text).x;
      draw->AddText(font, pixels, {(size.x - width) / 2, y}, color, text);
    };
    if (race.flash > 0 && race.state == Race::Running)
      draw->AddRectFilled({0, 0}, size,
                          IM_COL32(255, 35, 65, int(235 * race.flash)));

    char status[96];
    std::snprintf(
        status, sizeof status,
        "SHIELDS  %d     /     GATES  %02d of %zu     /     %03d m LEFT",
        race.shields, race.passed, Race::gaps.size(),
        int(std::ceil(Race::finish - race.distance)));
    draw->AddRectFilled({0, 0}, {size.x, 44 * scale}, dark);
    label(11 * scale, 20, IM_COL32_WHITE, status);
    draw->AddRectFilled({0, 44 * scale},
                        {size.x * race.distance / Race::finish, 47 * scale},
                        aqua);
    if (race.state == Race::Running)
      return;
    const char *title = "NIGHT SHIFT";
    const char *hint = "SPACE to start    /    A / D or arrows to switch lanes";
    if (race.state == Race::Paused) {
      title = "PAUSED";
      hint = "SPACE to resume";
    } else if (race.state == Race::Crashed || race.state == Race::Finished) {
      title = race.state == Race::Crashed ? "SHIP LOST" : "FINISH LINE";
      hint = "SPACE to race again";
    }
    float y = size.y * .42f;
    draw->AddRectFilled({size.x / 2 - 350 * scale, y - 10 * scale},
                        {size.x / 2 + 350 * scale, y + 105 * scale}, dark,
                        9 * scale);
    label(y, 42, aqua, title);
    label(y + 47 * scale, 19, IM_COL32_WHITE, hint);
    label(y + 75 * scale, 16, aqua,
          "Fly through the gaps    /    SPACE pauses    /    ESC quits");
  }

private:
  const Race &race;
};

bool NightShift::Init(eng::EngineContext &ctx) {
  glfwSetWindowTitle(ctx.GetNativeWindow(), "Night Shift");
  glfwSwapInterval(1);
  m_imguiLayer = new eng::ImGuiLayer(ctx.GetNativeWindow(), "ImGui");
  PushOverlay(m_imguiLayer);
  ImGui::GetIO().IniFilename = nullptr;
  PushLayer(new Pilot(ctx, race));
  PushLayer(new World(ctx, race));
  PushOverlay(new Hud(race));
  return true;
}
} // namespace night

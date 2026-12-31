#pragma once

#include <algorithm>
#include <array>
#include <cmath>

namespace night {
struct Race {
  // Each checkpoint has a single open lane.
  static constexpr std::array gaps{0,  -1, 0,  1, 0,  -1, 1, 0, 1,
                                   -1, 0,  -1, 1, -1, 0,  1, 0, -1};
  static constexpr float spacing = 24;
  static constexpr float laneWidth = 3;
  static constexpr float finish = spacing * (gaps.size() + 1);

  enum State { Ready, Running, Paused, Crashed, Finished };
  State state = Ready;
  float distance = 0, x = 0;
  int lane = 0, shields = 3, passed = 0;
  float flash = 0;

  void toggle() {
    if (state == Crashed || state == Finished)
      *this = Race{};
    state = state == Running ? Paused : Running;
  }

  void steer(int move) {
    if (state == Running)
      lane = std::clamp(lane + move, -1, 1);
  }

  void update(float dt) {
    if (state != Running)
      return;

    flash = std::max(0.f, flash - dt);
    const float speed = 16 + 14 * distance / finish;
    const float target = lane * laneWidth;
    auto position = [&](float t) {
      return x + std::clamp(target - x, -14 * t, 14 * t);
    };

    // Sample the ship's position exactly as it crosses each gate.
    float toGate = spacing * (passed + 1) - distance;
    if (passed < int(gaps.size()) && toGate <= speed * dt) {
      if (std::abs(position(toGate / speed) - gaps[passed] * laneWidth) >
          0.9f) {
        flash = .4f;
        if (--shields == 0) {
          x = position(toGate / speed);
          distance += toGate;
          state = Crashed;
          return;
        }
      }
      ++passed;
    }
    x = position(dt);
    distance = std::min(finish, distance + speed * dt);
    if (distance >= finish)
      state = Finished;
  }
};
} // namespace night

#include "console.h"
#include <imgui.h>
#include <string>
namespace eng {
Console::Console(CommandExecutor &commandExecutor, Logger &logger)
    : m_commandExecutor{commandExecutor}, m_logger{logger} {}
bool Console::Init() {
  auto &history = m_logger.GetMessageHistory();
  for (auto &msg : history) {
    m_messages.push_back(msg);
  }

  m_logger.AddSink(*this);

  return true;
}
void Console::Destroy() { m_logger.RemoveSink(*this); }
void Console::Write(const Message &message) {
  m_messages.push_back(message);

  m_scroll_to_bottom = true;
}
void Console::Draw() {
  ImGuiViewport *viewport = ImGui::GetMainViewport();
  float height = viewport->Size.y * 0.25f;
  ImGui::SetNextWindowSize(ImVec2(viewport->Size.x, height));
  ImGui::Begin("Console", nullptr, ImGuiWindowFlags_NoCollapse);

  ImGui::BeginChild(
      "ConsoleMessages", ImVec2(0, -ImGui::GetFrameHeightWithSpacing()),
      ImGuiChildFlags_Borders, ImGuiWindowFlags_HorizontalScrollbar);

  for (const Message &message : m_messages) {
    switch (message.level) {
    case Level::Info:
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.0f, 0.0f, 1.0f));
      break;

    case Level::Warning:
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 0.0f, 1.0f));
      break;

    case Level::Error:
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.3f, 0.3f, 1.0f));
      break;
    }

    ImGui::TextUnformatted(message.text.c_str());
    ImGui::PopStyleColor();
  }
  if (m_scroll_to_bottom) {
    ImGui::SetScrollHereY(1.0f);
    m_scroll_to_bottom = false;
  }
  ImGui::EndChild();

  static bool focus_input = true;

  if (focus_input) {
    ImGui::SetKeyboardFocusHere();
    focus_input = false;
  }

  if (ImGui::InputText("##ConsoleInput", m_input, IM_ARRAYSIZE(m_input),
                       ImGuiInputTextFlags_EnterReturnsTrue)) {
    const CommandResult result = m_commandExecutor.Submit(m_input);

    Write({result.succeeded ? Level::Info : Level::Error, result.message});

    m_input[0] = '\0';
    focus_input = true;
  }

  ImGui::End();
}
void Console::Update(float) {}
} // namespace eng

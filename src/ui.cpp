#include "ui.h"

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include "stats.h"

using namespace std;
using namespace ftxui;

void runUi(const string& file_name, const vector<string>& lines) {
  auto screen = ScreenInteractive::Fullscreen();

  auto root = Renderer([&] {
    string title = "LogLens - " + file_name + " (" + formatNumber(lines.size()) + " lines)";
    return vbox({
               text(title) | bold,
               separator(),
               filler(),
               text("q: quit") | dim,
           }) |
           border;
  });

  root |= CatchEvent([&](Event event) {
    if (event == Event::Character('q')) {
      screen.Exit();
      return true;
    }
    return false;
  });

  screen.Loop(root);
}

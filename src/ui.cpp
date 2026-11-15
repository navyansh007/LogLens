#include "ui.h"

#include <cstdio>

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include "parser.h"
#include "stats.h"

using namespace std;
using namespace ftxui;

Stats countLines(const vector<string>& lines) {
  Stats stats;
  for (const string& line : lines) {
    stats.total++;
    auto entry = parseLine(line);
    if (entry) {
      addEntry(stats, *entry);
    }
  }
  return stats;
}

Element statusPanel(const Stats& stats) {
  long groups[6] = {0};
  for (int code = 100; code < 600; code++) {
    groups[code / 100] += stats.status_counts[code];
  }

  Color colors[6] = {Color::White, Color::White, Color::Green, Color::Blue, Color::Yellow, Color::Red};

  Elements rows;
  for (int g = 2; g <= 5; g++) {
    float ratio = 0;
    if (stats.matched > 0) {
      ratio = (float)groups[g] / stats.matched;
    }
    char percent[16];
    snprintf(percent, sizeof(percent), " %5.1f%%", ratio * 100);
    rows.push_back(hbox({
        text(to_string(g) + "xx "),
        gauge(ratio) | flex | color(colors[g]),
        text(percent),
    }));
  }
  return window(text(" Status codes "), vbox(rows));
}

void runUi(const string& file_name, const vector<string>& lines) {
  auto screen = ScreenInteractive::Fullscreen();
  Stats stats = countLines(lines);

  auto root = Renderer([&] {
    string title = "LogLens - " + file_name + " (" + formatNumber(lines.size()) + " lines)";
    return vbox({
               text(title) | bold,
               separator(),
               statusPanel(stats),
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

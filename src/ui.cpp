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

Element topPanel(const string& title, const unordered_map<string, long>& counts) {
  Elements names;
  Elements numbers;
  for (auto& item : topItems(counts, 10)) {
    names.push_back(text(item.first));
    numbers.push_back(text(formatNumber(item.second)));
  }
  if (names.empty()) {
    names.push_back(text("nothing to show") | dim);
  }
  return window(text(" " + title + " "), hbox({
                                             vbox(names) | flex,
                                             text("  "),
                                             vbox(numbers) | align_right,
                                         }));
}

string minuteText(int minute) {
  char buffer[8];
  snprintf(buffer, sizeof(buffer), "%02d:%02d", minute / 60, minute % 60);
  return buffer;
}

Element minutePanel(const Stats& stats) {
  int first = -1;
  int last = -1;
  for (int m = 0; m < 24 * 60; m++) {
    if (stats.minute_counts[m] > 0) {
      if (first == -1) {
        first = m;
      }
      last = m;
    }
  }
  if (first == -1) {
    return window(text(" Requests per minute "), text("nothing to show") | dim);
  }

  auto plot = [&stats, first, last](int width, int height) {
    // Each column covers a few minutes, take the biggest one.
    int minutes = last - first + 1;
    vector<long> columns(width, 0);
    long biggest = 1;
    for (int x = 0; x < width; x++) {
      int start = first + x * minutes / width;
      int end = first + (x + 1) * minutes / width;
      if (end <= start) {
        end = start + 1;
      }
      for (int m = start; m < end && m <= last; m++) {
        if (stats.minute_counts[m] > columns[x]) {
          columns[x] = stats.minute_counts[m];
        }
      }
      if (columns[x] > biggest) {
        biggest = columns[x];
      }
    }

    vector<int> output(width);
    for (int x = 0; x < width; x++) {
      output[x] = columns[x] * height / biggest;
    }
    return output;
  };

  return window(text(" Requests per minute "), vbox({
                                                   graph(plot) | color(Color::Cyan) | size(HEIGHT, EQUAL, 8),
                                                   hbox({
                                                       text(minuteText(first)) | dim,
                                                       filler(),
                                                       text(minuteText(last)) | dim,
                                                   }),
                                               }));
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
               hbox({
                   topPanel("Top endpoints", stats.path_counts) | flex,
                   topPanel("Top IPs", stats.ip_counts) | flex,
               }),
               minutePanel(stats),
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

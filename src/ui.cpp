#include "ui.h"

#include <cstdio>

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include "parser.h"
#include "stats.h"

using namespace std;
using namespace ftxui;

Stats countLines(const vector<string>& lines, const vector<int>& shown) {
  Stats stats;
  for (int index : shown) {
    stats.total++;
    auto entry = parseLine(lines[index]);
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
  for (auto& item : topItems(counts, 5)) {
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
  char buffer[16];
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
                                                   graph(plot) | color(Color::Cyan) | size(HEIGHT, EQUAL, 4),
                                                   hbox({
                                                       text(minuteText(first)) | dim,
                                                       filler(),
                                                       text(minuteText(last)) | dim,
                                                   }),
                                               }));
}

Element linesPanel(const vector<string>& lines, const vector<int>& shown, int scroll) {
  Elements rows;
  for (int i = scroll; i < (int)shown.size() && i < scroll + 100; i++) {
    rows.push_back(text(lines[shown[i]]));
  }
  if (rows.empty()) {
    rows.push_back(text("no matching lines") | dim);
  }

  string title = " Lines " + formatNumber(shown.empty() ? 0 : scroll + 1) + " of " +
                 formatNumber(shown.size()) + " ";
  return window(text(title), vbox(rows) | flex);
}

void runUi(const string& file_name, const vector<string>& lines) {
  auto screen = ScreenInteractive::Fullscreen();

  vector<int> shown;
  for (int i = 0; i < (int)lines.size(); i++) {
    shown.push_back(i);
  }
  Stats stats = countLines(lines, shown);
  int scroll = 0;

  string search;
  string last_search;
  bool searching = false;
  auto input = Input(&search, "press / to search");

  auto root = Renderer(input, [&] {
    if (search != last_search) {
      shown.clear();
      for (int i = 0; i < (int)lines.size(); i++) {
        if (lines[i].find(search) != string::npos) {
          shown.push_back(i);
        }
      }
      stats = countLines(lines, shown);
      scroll = 0;
      last_search = search;
    }

    Element search_box = hbox({text(" Search: "), input->Render() | flex});
    if (searching) {
      search_box = search_box | color(Color::Yellow);
    }

    string help = "/: search   up/down/pgup/pgdn: scroll   q: quit";
    if (searching) {
      help = "type to filter   enter/esc: done";
    }

    string title = "LogLens - " + file_name + " (" + formatNumber(lines.size()) + " lines)";
    return vbox({
               text(title) | bold,
               separator(),
               search_box,
               separator(),
               hbox({
                   statusPanel(stats) | flex,
                   minutePanel(stats) | flex,
               }),
               hbox({
                   topPanel("Top endpoints", stats.path_counts) | flex,
                   topPanel("Top IPs", stats.ip_counts) | flex,
               }),
               linesPanel(lines, shown, scroll) | flex,
               text(help) | dim,
           }) |
           border;
  });

  root |= CatchEvent([&](Event event) {
    if (searching) {
      if (event == Event::Return || event == Event::Escape) {
        searching = false;
        return true;
      }
      return false;
    }

    if (event == Event::Character('q')) {
      screen.Exit();
      return true;
    }
    if (event == Event::Character('/')) {
      searching = true;
      return true;
    }

    int last = (int)shown.size() - 1;
    if (event == Event::ArrowDown) {
      scroll++;
    } else if (event == Event::ArrowUp) {
      scroll--;
    } else if (event == Event::PageDown) {
      scroll += 20;
    } else if (event == Event::PageUp) {
      scroll -= 20;
    } else if (event == Event::Home) {
      scroll = 0;
    } else if (event == Event::End) {
      scroll = last;
    } else {
      // Don't let other keys reach the search box.
      return !event.is_mouse();
    }

    if (scroll > last) {
      scroll = last;
    }
    if (scroll < 0) {
      scroll = 0;
    }
    return true;
  });

  screen.Loop(root);
}

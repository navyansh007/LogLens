#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "filter.h"
#include "parser.h"
#include "reader.h"
#include "stats.h"
#include "ui.h"

using namespace std;

const string VERSION = "1.0.0";

// Prints how to use the program.
void printUsage(ostream& out = cout) {
  out << "Usage: loglens <file> [--status CODE] [--from HH:MM] [--to HH:MM]"
       << " [--search TEXT] [--top N] [--ui]" << endl;
}

// Prints the usage line plus a short explanation of every flag.
void printHelp() {
  printUsage();
  cout << endl;
  cout << "Reads an Nginx/Apache access log and prints a stats summary." << endl;
  cout << endl;
  cout << "  --status CODE   only lines with this status code, like 500" << endl;
  cout << "  --from HH:MM    only lines at or after this time" << endl;
  cout << "  --to HH:MM      only lines at or before this time" << endl;
  cout << "  --search TEXT   only lines that contain TEXT" << endl;
  cout << "  --top N         how many endpoints and IPs to show (default 3)" << endl;
  cout << "  --ui            open the terminal dashboard" << endl;
  cout << "  -v, --version   show the version" << endl;
  cout << "  -h, --help      show this help" << endl;
}

int main(int argc, char* argv[]) {
  for (int i = 1; i < argc; i++) {
    string arg = argv[i];
    if (arg == "-h" || arg == "--help") {
      printHelp();
      return 0;
    }
    if (arg == "-v" || arg == "--version") {
      cout << "loglens " << VERSION << endl;
      return 0;
    }
  }

  if (argc < 2) {
    printUsage(cerr);
    return 1;
  }

  string file_name = argv[1];
  Filter filter;
  int top_n = 3;
  bool ui = false;

  // Read the flags. Each flag needs a value after it.
  for (int i = 2; i < argc; i++) {
    string flag = argv[i];
    if (flag == "--ui") {
      ui = true;
      continue;
    }
    if (i + 1 >= argc) {
      cerr << "Missing value for " << flag << endl;
      printUsage(cerr);
      return 1;
    }
    string value = argv[i + 1];
    i++;

    if (flag == "--status") {
      filter.status = parseStatus(value);
      if (filter.status == -1) {
        cerr << "Bad status code: " << value << endl;
        return 1;
      }
    } else if (flag == "--from" || flag == "--to") {
      int minute = parseTime(value);
      if (minute == -1) {
        cerr << "Bad time (use HH:MM): " << value << endl;
        return 1;
      }
      if (flag == "--from") {
        filter.from_minute = minute;
      } else {
        filter.to_minute = minute;
      }
    } else if (flag == "--search") {
      filter.search = value;
    } else if (flag == "--top") {
      top_n = atoi(value.c_str());
      if (top_n < 1 || top_n > 100) {
        cerr << "Bad --top value (use 1 to 100): " << value << endl;
        return 1;
      }
    } else {
      cerr << "Unknown flag: " << flag << endl;
      printUsage(cerr);
      return 1;
    }
  }

  if (filter.from_minute != -1 && filter.to_minute != -1 &&
      filter.from_minute > filter.to_minute) {
    cerr << "--from must not be later than --to" << endl;
    return 1;
  }

  LineReader reader(1024 * 1024);
  if (!reader.open(file_name)) {
    cerr << "Could not open file: " << file_name << endl;
    return 1;
  }

  auto start = chrono::steady_clock::now();

  Stats stats;
  vector<string> ui_lines;
  string_view line;
  while (reader.nextLine(line)) {
    stats.total++;
    auto entry = parseLine(line);
    if (!entry) {
      stats.bad++;
      continue;
    }
    if (matches(filter, *entry, line)) {
      addEntry(stats, *entry);
      if (ui) {
        ui_lines.push_back(string(line));
      }
    }
  }

  auto end = chrono::steady_clock::now();
  double seconds = chrono::duration<double>(end - start).count();

  if (ui) {
    runUi(file_name, ui_lines);
    return 0;
  }

  printSummary(stats, file_name, seconds, top_n);
  return 0;
}

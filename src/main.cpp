#include <chrono>
#include <fstream>
#include <iostream>
#include <string>

#include "filter.h"
#include "parser.h"
#include "stats.h"

using namespace std;

// Prints how to use the program.
void printUsage() {
  cout << "Usage: loglens <file> [--status CODE]" << endl;
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    printUsage();
    return 1;
  }

  string file_name = argv[1];
  Filter filter;

  // Read the flags. Each flag needs a value after it.
  for (int i = 2; i < argc; i++) {
    string flag = argv[i];
    if (i + 1 >= argc) {
      cout << "Missing value for " << flag << endl;
      printUsage();
      return 1;
    }
    string value = argv[i + 1];
    i++;

    if (flag == "--status") {
      filter.status = parseStatus(value);
      if (filter.status == -1) {
        cout << "Bad status code: " << value << endl;
        return 1;
      }
    } else {
      cout << "Unknown flag: " << flag << endl;
      printUsage();
      return 1;
    }
  }

  ifstream file(file_name);
  if (!file.is_open()) {
    cout << "Could not open file: " << file_name << endl;
    return 1;
  }

  auto start = chrono::steady_clock::now();

  Stats stats;
  string line;
  while (getline(file, line)) {
    stats.total++;
    auto entry = parseLine(line);
    if (!entry) {
      stats.bad++;
      continue;
    }
    if (matches(filter, *entry)) {
      addEntry(stats, *entry);
    }
  }

  auto end = chrono::steady_clock::now();
  double seconds = chrono::duration<double>(end - start).count();

  printSummary(stats, file_name, seconds);
  return 0;
}

#include <chrono>
#include <fstream>
#include <iostream>
#include <string>

#include "parser.h"
#include "stats.h"

using namespace std;

// Prints how to use the program.
void printUsage() {
  cout << "Usage: loglens <file>" << endl;
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    printUsage();
    return 1;
  }

  string file_name = argv[1];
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
    addEntry(stats, *entry);
  }

  auto end = chrono::steady_clock::now();
  double seconds = chrono::duration<double>(end - start).count();

  printSummary(stats, file_name, seconds);
  return 0;
}

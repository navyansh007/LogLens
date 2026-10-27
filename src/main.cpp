#include <cstdio>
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

  cout << "Parsed " << stats.total << " lines, " << stats.bad << " bad lines" << endl;

  cout << "Status codes:" << endl;
  for (auto& item : stats.status_counts) {
    cout << "  " << item.first << ": " << item.second << endl;
  }

  cout << "Top endpoints:" << endl;
  for (auto& item : topItems(stats.path_counts, 3)) {
    cout << "  " << item.first << " (" << item.second << ")" << endl;
  }

  cout << "Top IPs:" << endl;
  for (auto& item : topItems(stats.ip_counts, 3)) {
    cout << "  " << item.first << " (" << item.second << ")" << endl;
  }

  // Find the minute with the most requests.
  int busiest = 0;
  long busiest_count = 0;
  for (auto& item : stats.minute_counts) {
    if (item.second > busiest_count) {
      busiest = item.first;
      busiest_count = item.second;
    }
  }
  printf("Busiest minute: %02d:%02d (%ld requests)\n",
         busiest / 60, busiest % 60, busiest_count);
  return 0;
}

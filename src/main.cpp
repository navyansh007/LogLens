#include <fstream>
#include <iostream>
#include <string>

#include "parser.h"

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

  long total = 0;
  long bad = 0;
  string line;
  while (getline(file, line)) {
    total++;
    auto entry = parseLine(line);
    if (!entry) {
      bad++;
    }
  }

  cout << "Parsed " << total << " lines, " << bad << " bad lines" << endl;
  return 0;
}

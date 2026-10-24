#include <iostream>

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

  cout << "Reading " << argv[1] << endl;
  return 0;
}

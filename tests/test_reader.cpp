// Tests for the chunked line reader.

#include <cstdio>
#include <string>
#include <vector>

#include "../src/reader.h"
#include "check.h"

using namespace std;

vector<string> readAll(const string& text, int buffer_size) {
  string file_name = "test_reader_tmp.txt";
  FILE* f = fopen(file_name.c_str(), "wb");
  fwrite(text.data(), 1, text.size(), f);
  fclose(f);

  vector<string> lines;
  LineReader reader(buffer_size);
  if (reader.open(file_name)) {
    string_view line;
    while (reader.nextLine(line)) {
      lines.push_back(string(line));
    }
  }
  remove(file_name.c_str());
  return lines;
}

int main() {
  vector<string> lines = readAll("one\ntwo\nthree\n", 1024);
  check(lines.size() == 3, "three lines");
  check(lines.size() == 3 && lines[0] == "one" && lines[2] == "three", "line text");

  lines = readAll("one\ntwo\nthree\n", 4);
  check(lines.size() == 3 && lines[1] == "two" && lines[2] == "three", "lines across chunks");

  lines = readAll("a very long line here\nb\n", 3);
  check(lines.size() == 2 && lines[0] == "a very long line here", "line longer than buffer");

  lines = readAll("no newline at end", 5);
  check(lines.size() == 1 && lines[0] == "no newline at end", "last line without newline");

  lines = readAll("a\n\nb\n", 1024);
  check(lines.size() == 3 && lines[1] == "", "empty line is kept");

  lines = readAll("", 1024);
  check(lines.empty(), "empty file");

  LineReader reader(1024);
  check(!reader.open("does_not_exist.log"), "missing file fails to open");

  return finish();
}

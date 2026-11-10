// Reads a file in big chunks and hands out one line at a time.

#ifndef LOGLENS_READER_H_
#define LOGLENS_READER_H_

#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

using namespace std;

class LineReader {
 public:
  LineReader(size_t buffer_size);
  ~LineReader();

  bool open(const string& file_name);

  // The line is only valid until the next call.
  bool nextLine(string_view& line);

 private:
  FILE* file = nullptr;
  vector<char> buffer;
  size_t pos = 0;
  size_t end = 0;
  bool file_done = false;
  string leftover;
  bool clear_leftover = false;
};

#endif  // LOGLENS_READER_H_

#include "reader.h"

#include <cstring>

using namespace std;

LineReader::LineReader(size_t buffer_size) {
  buffer.resize(buffer_size);
}

LineReader::~LineReader() {
  if (file != nullptr) {
    fclose(file);
  }
}

bool LineReader::open(const string& file_name) {
  file = fopen(file_name.c_str(), "rb");
  return file != nullptr;
}

bool LineReader::nextLine(string_view& line) {
  if (clear_leftover) {
    leftover.clear();
    clear_leftover = false;
  }

  while (true) {
    char* start = buffer.data() + pos;
    char* newline = nullptr;
    if (pos < end) {
      newline = (char*)memchr(start, '\n', end - pos);
    }

    if (newline != nullptr) {
      size_t length = newline - start;
      if (leftover.empty()) {
        line = string_view(start, length);
      } else {
        // The line started in the last chunk.
        leftover.append(start, length);
        line = leftover;
        clear_leftover = true;
      }
      pos += length + 1;
      return true;
    }

    // No newline left, save the rest for the next chunk.
    if (pos < end) {
      leftover.append(start, end - pos);
    }
    pos = 0;
    end = 0;

    if (file_done) {
      if (leftover.empty()) {
        return false;
      }
      line = leftover;
      clear_leftover = true;
      return true;
    }

    end = fread(buffer.data(), 1, buffer.size(), file);
    if (end == 0) {
      file_done = true;
    }
  }
}

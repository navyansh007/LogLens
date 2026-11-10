#include "reader.h"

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
    for (size_t i = pos; i < end; i++) {
      if (buffer[i] == '\n') {
        if (leftover.empty()) {
          line = string_view(&buffer[pos], i - pos);
        } else {
          // The line started in the last chunk.
          leftover.append(&buffer[pos], i - pos);
          line = leftover;
          clear_leftover = true;
        }
        pos = i + 1;
        return true;
      }
    }

    // No newline left, save the rest for the next chunk.
    if (pos < end) {
      leftover.append(&buffer[pos], end - pos);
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

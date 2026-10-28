#include "filter.h"

using namespace std;

// Returns true if c is between '0' and '9'.
static bool isDigit(char c) {
  return c >= '0' && c <= '9';
}

int parseStatus(const string& text) {
  if (text.size() != 3) {
    return -1;
  }
  for (char c : text) {
    if (!isDigit(c)) {
      return -1;
    }
  }
  return stoi(text);
}

bool matches(const Filter& filter, const LogEntry& entry) {
  if (filter.status != -1 && entry.status != filter.status) {
    return false;
  }
  return true;
}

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

int parseTime(const string& text) {
  if (text.size() != 5 || text[2] != ':') {
    return -1;
  }
  if (!isDigit(text[0]) || !isDigit(text[1]) || !isDigit(text[3]) || !isDigit(text[4])) {
    return -1;
  }
  int hour = (text[0] - '0') * 10 + (text[1] - '0');
  int minute = (text[3] - '0') * 10 + (text[4] - '0');
  if (hour > 23 || minute > 59) {
    return -1;
  }
  return hour * 60 + minute;
}

bool matches(const Filter& filter, const LogEntry& entry, string_view line) {
  if (filter.status != -1 && entry.status != filter.status) {
    return false;
  }

  int minute = entry.hour * 60 + entry.minute;
  if (filter.from_minute != -1 && minute < filter.from_minute) {
    return false;
  }
  if (filter.to_minute != -1 && minute > filter.to_minute) {
    return false;
  }

  if (!filter.search.empty() && line.find(filter.search) == string_view::npos) {
    return false;
  }
  return true;
}

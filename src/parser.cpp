#include "parser.h"

using namespace std;

// Turns a string of digits into an int. Returns -1 if it has a non-digit.
static long toNumber(string_view text) {
  if (text.empty()) {
    return -1;
  }
  long result = 0;
  for (char c : text) {
    if (c < '0' || c > '9') {
      return -1;
    }
    result = result * 10 + (c - '0');
  }
  return result;
}

optional<LogEntry> parseLine(string_view line) {
  LogEntry entry;

  // IP is everything before the first space.
  size_t space = line.find(' ');
  if (space == string_view::npos || space == 0) {
    return nullopt;
  }
  entry.ip = line.substr(0, space);

  // Time is inside [ ], like 28/Nov/2026:14:32:01 +0530.
  size_t open_bracket = line.find('[', space);
  size_t close_bracket = line.find(']', open_bracket);
  if (open_bracket == string_view::npos || close_bracket == string_view::npos) {
    return nullopt;
  }
  string_view time_text = line.substr(open_bracket + 1, close_bracket - open_bracket - 1);

  // Hour starts right after the first ':'.
  size_t colon = time_text.find(':');
  if (colon == string_view::npos || colon + 8 > time_text.size()) {
    return nullopt;
  }
  long hour = toNumber(time_text.substr(colon + 1, 2));
  long minute = toNumber(time_text.substr(colon + 4, 2));
  long second = toNumber(time_text.substr(colon + 7, 2));
  if (hour < 0 || minute < 0 || second < 0) {
    return nullopt;
  }
  entry.hour = hour;
  entry.minute = minute;
  entry.second = second;

  // Request is inside quotes, like "GET /api/login HTTP/1.1".
  size_t quote_start = line.find('"', close_bracket);
  size_t quote_end = line.find('"', quote_start + 1);
  if (quote_start == string_view::npos || quote_end == string_view::npos) {
    return nullopt;
  }
  string_view request = line.substr(quote_start + 1, quote_end - quote_start - 1);

  size_t first_space = request.find(' ');
  size_t second_space = request.find(' ', first_space + 1);
  if (first_space == string_view::npos || second_space == string_view::npos) {
    return nullopt;
  }
  entry.method = request.substr(0, first_space);
  entry.path = request.substr(first_space + 1, second_space - first_space - 1);

  // Status and bytes come after the request.
  size_t status_start = quote_end + 2;
  size_t status_end = line.find(' ', status_start);
  if (status_end == string_view::npos) {
    return nullopt;
  }
  long status = toNumber(line.substr(status_start, status_end - status_start));
  if (status < 0) {
    return nullopt;
  }
  entry.status = status;

  size_t bytes_end = line.find(' ', status_end + 1);
  long bytes = toNumber(line.substr(status_end + 1, bytes_end - status_end - 1));
  // "-" means no bytes were sent.
  entry.bytes = bytes < 0 ? 0 : bytes;

  return entry;
}

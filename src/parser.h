// Parses Nginx/Apache "combined" access log lines.

#ifndef LOGLENS_PARSER_H_
#define LOGLENS_PARSER_H_

#include <optional>
#include <string_view>

using namespace std;

// One parsed log line. The text fields point into the line, so keep the line alive.
struct LogEntry {
  string_view ip;
  int hour = 0;
  int minute = 0;
  int second = 0;
  string_view method;
  string_view path;
  int status = 0;
  long bytes = 0;
};

// Parses one log line. Returns nullopt if the line is broken.
optional<LogEntry> parseLine(string_view line);

#endif  // LOGLENS_PARSER_H_

// Parses Nginx/Apache "combined" access log lines.

#ifndef LOGLENS_PARSER_H_
#define LOGLENS_PARSER_H_

#include <optional>
#include <string>

using namespace std;

// One parsed log line.
struct LogEntry {
  string ip;
  int hour = 0;
  int minute = 0;
  int second = 0;
  string method;
  string path;
  int status = 0;
  long bytes = 0;
};

// Parses one log line. Returns nullopt if the line is broken.
optional<LogEntry> parseLine(const string& line);

#endif  // LOGLENS_PARSER_H_

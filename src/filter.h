// Decides which log entries the user wants to see.

#ifndef LOGLENS_FILTER_H_
#define LOGLENS_FILTER_H_

#include <string>
#include <string_view>

#include "parser.h"

using namespace std;

// Filters from the command line. -1 or "" means not set.
struct Filter {
  int status = -1;
  int from_minute = -1;  // hour * 60 + minute
  int to_minute = -1;
  string search;
};

// Turns "500" into 500. Returns -1 if it is not a 3 digit code.
int parseStatus(const string& text);

// Turns "HH:MM" into minutes since midnight. Returns -1 if invalid.
int parseTime(const string& text);

// Returns true if the entry passes every filter that is set.
bool matches(const Filter& filter, const LogEntry& entry, string_view line);

#endif  // LOGLENS_FILTER_H_

// Tests for the command line filters.

#include <string>

#include "../src/filter.h"
#include "check.h"

using namespace std;

// Makes an entry with just the fields the filters look at.
LogEntry makeEntry(int status, int hour, int minute) {
  LogEntry entry;
  entry.status = status;
  entry.hour = hour;
  entry.minute = minute;
  return entry;
}

int main() {
  check(parseStatus("500") == 500, "status 500 parses");
  check(parseStatus("50") == -1, "two digit status is rejected");
  check(parseStatus("5x0") == -1, "non digit status is rejected");
  check(parseStatus("") == -1, "empty status is rejected");

  check(parseTime("00:00") == 0, "midnight parses");
  check(parseTime("14:32") == 14 * 60 + 32, "14:32 parses");
  check(parseTime("23:59") == 23 * 60 + 59, "23:59 parses");
  check(parseTime("24:00") == -1, "hour 24 is rejected");
  check(parseTime("10:60") == -1, "minute 60 is rejected");
  check(parseTime("1:30") == -1, "short time is rejected");
  check(parseTime("10-30") == -1, "wrong separator is rejected");

  Filter empty;
  check(matches(empty, makeEntry(200, 10, 0), "anything"), "empty filter matches everything");

  Filter status;
  status.status = 500;
  check(matches(status, makeEntry(500, 10, 0), ""), "status filter keeps 500");
  check(!matches(status, makeEntry(200, 10, 0), ""), "status filter drops 200");

  Filter range;
  range.from_minute = parseTime("10:00");
  range.to_minute = parseTime("11:00");
  check(matches(range, makeEntry(200, 10, 0), ""), "from is inclusive");
  check(matches(range, makeEntry(200, 11, 0), ""), "to is inclusive");
  check(!matches(range, makeEntry(200, 9, 59), ""), "before range is dropped");
  check(!matches(range, makeEntry(200, 11, 1), ""), "after range is dropped");

  Filter search;
  search.search = "login";
  check(matches(search, makeEntry(200, 10, 0), "GET /api/login"), "search finds text");
  check(!matches(search, makeEntry(200, 10, 0), "GET /home"), "search drops other lines");

  return finish();
}

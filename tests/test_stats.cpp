// Tests for the stats counters and top item search.

#include <string>
#include <unordered_map>

#include "../src/stats.h"
#include "check.h"

using namespace std;

int main() {
  unordered_map<string, long> counts = {{"/a", 5}, {"/b", 20}, {"/c", 1}, {"/d", 12}};

  auto top = topItems(counts, 2);
  check(top.size() == 2, "top 2 returns 2 items");
  check(top.size() == 2 && top[0].first == "/b" && top[1].first == "/d", "top 2 is sorted");

  auto all = topItems(counts, 10);
  check(all.size() == 4, "asking for more than exist returns all");
  check(all.size() == 4 && all[3].first == "/c", "smallest is last");

  check(topItems({}, 3).empty(), "empty map gives empty list");

  Stats stats;
  LogEntry entry;
  entry.ip = "1.2.3.4";
  entry.path = "/home";
  entry.status = 404;
  entry.hour = 14;
  entry.minute = 32;
  addEntry(stats, entry);
  addEntry(stats, entry);
  check(stats.matched == 2, "matched counts entries");
  check(stats.status_counts[404] == 2, "status is counted");
  check(stats.path_counts["/home"] == 2, "path is counted");
  check(stats.ip_counts["1.2.3.4"] == 2, "ip is counted");
  check(stats.minute_counts[14 * 60 + 32] == 2, "minute is counted");

  check(formatNumber(0) == "0", "format 0");
  check(formatNumber(999) == "999", "format 999");
  check(formatNumber(1000) == "1,000", "format 1000");
  check(formatNumber(1234567) == "1,234,567", "format 1234567");
  check(formatNumber(-45000) == "-45,000", "format negative");

  return finish();
}

// Counts status codes, paths and IPs.

#ifndef LOGLENS_STATS_H_
#define LOGLENS_STATS_H_

#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "parser.h"

using namespace std;

// All the counters for one run.
struct Stats {
  long total = 0;
  long bad = 0;
  map<int, long> status_counts;
  unordered_map<string, long> path_counts;
  unordered_map<string, long> ip_counts;
};

// Adds one entry to the counters.
void addEntry(Stats& stats, const LogEntry& entry);

// Returns the n items with the highest counts, biggest first.
vector<pair<string, long>> topItems(const unordered_map<string, long>& counts, int n);

#endif  // LOGLENS_STATS_H_

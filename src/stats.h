// Counts status codes, paths, IPs and requests per minute.

#ifndef LOGLENS_STATS_H_
#define LOGLENS_STATS_H_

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
  long matched = 0;
  long status_counts[600] = {0};  // Index is the status code.
  unordered_map<string, long> path_counts;
  unordered_map<string, long> ip_counts;
  long minute_counts[24 * 60] = {0};  // Index is hour * 60 + minute.
};

// Adds one entry to the counters.
void addEntry(Stats& stats, const LogEntry& entry);

// Returns the n items with the highest counts, biggest first.
vector<pair<string, long>> topItems(const unordered_map<string, long>& counts, int n);

// Turns 1234567 into "1,234,567".
string formatNumber(long n);

// Prints a text summary of the stats.
// top_n is how many endpoints and IPs to show.
void printSummary(const Stats& stats, const string& file_name, double seconds, int top_n);

#endif  // LOGLENS_STATS_H_

#include "stats.h"

#include <algorithm>

using namespace std;

void addEntry(Stats& stats, const LogEntry& entry) {
  stats.status_counts[entry.status]++;
  stats.path_counts[entry.path]++;
  stats.ip_counts[entry.ip]++;
  stats.minute_counts[entry.hour * 60 + entry.minute]++;
}

// Used to sort pairs by count, biggest first.
static bool biggerCount(const pair<string, long>& a, const pair<string, long>& b) {
  return a.second > b.second;
}

vector<pair<string, long>> topItems(const unordered_map<string, long>& counts, int n) {
  vector<pair<string, long>> items(counts.begin(), counts.end());
  if (n > (int)items.size()) {
    n = items.size();
  }
  partial_sort(items.begin(), items.begin() + n, items.end(), biggerCount);
  items.resize(n);
  return items;
}

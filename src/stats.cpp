#include "stats.h"

#include <algorithm>
#include <cstdio>

using namespace std;

void addEntry(Stats& stats, const LogEntry& entry) {
  stats.matched++;
  stats.status_counts[entry.status]++;
  stats.path_counts[string(entry.path)]++;
  stats.ip_counts[string(entry.ip)]++;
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

string formatNumber(long n) {
  string digits = to_string(n < 0 ? -n : n);
  string result;
  int count = 0;
  for (int i = (int)digits.size() - 1; i >= 0; i--) {
    result.insert(result.begin(), digits[i]);
    count++;
    if (count % 3 == 0 && i > 0) {
      result.insert(result.begin(), ',');
    }
  }
  return n < 0 ? "-" + result : result;
}

void printSummary(const Stats& stats, const string& file_name, double seconds, int top_n) {
  printf("File: %s  (%s lines, %s bad, parsed in %.2fs)\n",
         file_name.c_str(), formatNumber(stats.total).c_str(),
         formatNumber(stats.bad).c_str(), seconds);
  printf("Matched lines:  %s\n", formatNumber(stats.matched).c_str());

  if (stats.matched == 0) {
    return;
  }

  // Group status codes into 2xx, 3xx, 4xx and 5xx.
  long groups[6] = {0};
  for (auto& item : stats.status_counts) {
    int group = item.first / 100;
    if (group >= 1 && group <= 5) {
      groups[group] += item.second;
    }
  }
  printf("Status codes:  ");
  for (int g = 2; g <= 5; g++) {
    printf(" %dxx %.1f%%  ", g, groups[g] * 100.0 / stats.matched);
  }
  printf("\n");

  printf("Top endpoints: ");
  for (auto& item : topItems(stats.path_counts, top_n)) {
    printf(" %s (%s) ", item.first.c_str(), formatNumber(item.second).c_str());
  }
  printf("\n");

  printf("Top IPs:       ");
  for (auto& item : topItems(stats.ip_counts, top_n)) {
    printf(" %s (%s) ", item.first.c_str(), formatNumber(item.second).c_str());
  }
  printf("\n");

  // Find the minute with the most requests.
  int busiest = 0;
  long busiest_count = 0;
  for (auto& item : stats.minute_counts) {
    if (item.second > busiest_count) {
      busiest = item.first;
      busiest_count = item.second;
    }
  }
  printf("Busiest minute: %02d:%02d (%s requests)\n",
         busiest / 60, busiest % 60, formatNumber(busiest_count).c_str());
}

// Simple parser tests. Prints PASS/FAIL for each check.

#include <iostream>
#include <string>

#include "../src/parser.h"

using namespace std;

int failures = 0;

// Prints the result of one check.
void check(bool condition, const string& name) {
  if (condition) {
    cout << "PASS: " << name << endl;
  } else {
    cout << "FAIL: " << name << endl;
    failures++;
  }
}

int main() {
  string good = "192.168.1.5 - - [28/Nov/2026:14:32:01 +0530] \"GET /api/login HTTP/1.1\" 200 512 \"-\" \"Mozilla/5.0\"";
  auto entry = parseLine(good);
  check(entry.has_value(), "normal line parses");
  check(entry && entry->ip == "192.168.1.5", "ip");
  check(entry && entry->hour == 14 && entry->minute == 32 && entry->second == 1, "time");
  check(entry && entry->method == "GET", "method");
  check(entry && entry->path == "/api/login", "path");
  check(entry && entry->status == 200, "status");
  check(entry && entry->bytes == 512, "bytes");

  check(!parseLine(""), "empty line is rejected");
  check(!parseLine("this is a broken line"), "garbage is rejected");
  check(!parseLine("1.2.3.4 - - [28/Nov/2026:14:32:01 +0530]"), "missing request is rejected");
  check(!parseLine("1.2.3.4 - - [28/Nov/2026:14:32:01 +0530] \"GET /home HTTP/1.1\" abc 10"),
        "bad status is rejected");

  // Nginx writes "-" when no bytes were sent.
  auto no_bytes = parseLine("1.2.3.4 - - [28/Nov/2026:09:05:00 +0530] \"GET /home HTTP/1.1\" 304 - \"-\" \"curl\"");
  check(no_bytes.has_value(), "dash bytes line parses");
  check(no_bytes && no_bytes->bytes == 0, "dash bytes is 0");

  cout << (failures == 0 ? "All tests passed" : "Some tests failed") << endl;
  return failures == 0 ? 0 : 1;
}

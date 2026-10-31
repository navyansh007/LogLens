// Tiny test helper shared by all test files. Prints PASS/FAIL for each check.

#ifndef LOGLENS_TESTS_CHECK_H_
#define LOGLENS_TESTS_CHECK_H_

#include <iostream>
#include <string>

inline int failures = 0;

// Prints the result of one check.
inline void check(bool condition, const std::string& name) {
  if (condition) {
    std::cout << "PASS: " << name << std::endl;
  } else {
    std::cout << "FAIL: " << name << std::endl;
    failures++;
  }
}

// Prints the final line and returns the exit code for main().
inline int finish() {
  std::cout << (failures == 0 ? "All tests passed" : "Some tests failed") << std::endl;
  return failures == 0 ? 0 : 1;
}

#endif  // LOGLENS_TESTS_CHECK_H_

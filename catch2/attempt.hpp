#pragma once

#include <cstdlib>
#include <cstring>
#include <initializer_list>

// See the jest fixture's attempt.js for why the flakiness is manufactured this way.
inline bool is_first_attempt() {
  const char* a = std::getenv("GITHUB_RUN_ATTEMPT");
  return a == nullptr || std::strcmp(a, "1") == 0;
}

inline int total(std::initializer_list<int> items) {
  int sum = 0;
  for (int i : items) sum += i;
  return sum;
}

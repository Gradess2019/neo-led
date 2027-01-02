// Stands in for the Arduino core on a computer: just what NeoLED uses, with pretend time.
#pragma once

#include <cctype>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

struct String : std::string {
  using std::string::string;
};

struct PretendSerial {
  void println(const char*) {}
  template <class... Args>
  void printf(const char*, Args...) {}
};
inline PretendSerial Serial;

inline unsigned long pretendMillis = 1;
inline unsigned long millis() { return pretendMillis; }
inline long random(long low, long high) { return low + rand() % (high - low); }
inline long random(long high) { return random(0, high); }

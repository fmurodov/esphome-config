#pragma once
#include <cmath>
#include <string>
#include <utility>
#include <vector>

namespace radar {

struct Plane {
  std::string hex, callsign, type, reg;
  std::string alert;  // reason ("EMERGENCY", "MILITARY", ...), empty if none
  float lat, lon, hdg, gs;  // gs in kt
  int alt;                  // ft, -1 unknown
  int rate;                 // ft/min
  std::vector<std::pair<float, float>> trail;  // earlier lat/lon, oldest first
};

// Not an ESPHome global: those are declared before this header is included
inline std::vector<Plane> planes;

// Range presets: ring 3 of 4 is this many nm, so the outer ring is 4/3 of it.
static const int RING3_NM[] = {3, 5, 8, 13};
inline float outer_km(int range_index) { return RING3_NM[range_index] * 1.852f * 4.0f / 3.0f; }

// km east (e) and north (n) of the home position
inline void offset_km(float lat0, float lon0, float lat, float lon, float &e, float &n) {
  e = (lon - lon0) * 111.32f * cosf(lat0 * M_PI / 180.0f);
  n = (lat - lat0) * 110.574f;
}

// Printable ASCII only: the fonts carry no other glyphs
inline std::string ascii(const std::string &s, size_t max_len) {
  std::string out;
  for (char c : s) {
    if (c >= 0x20 && c <= 0x7e && !(out.empty() && c == ' ')) out += c;
    if (out.size() >= max_len) break;
  }
  while (!out.empty() && out.back() == ' ') out.pop_back();
  return out;
}

}  // namespace radar

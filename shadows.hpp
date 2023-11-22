#pragma once
#include "skyline.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>

namespace sun {
struct Light {
  bool west;
  int rise, run, minutes;
};
struct Fraction {
  std::int64_t top, bottom;
  bool operator<(const Fraction &other) const {
    return top * other.bottom < other.top * bottom;
  }
  long double value() const { return static_cast<long double>(top) / bottom; }
};

struct Band {
  long double left, right;
  int minutes;
};
struct Roof {
  int left, right, height;
  std::vector<Band> bands;
};

// Transform a roof point into a signed intercept x*rise + h*run.
// At the next roof a ray clears every previous one once its intercept
// reaches the maximum seen to date.
inline std::vector<Roof> expose(const std::vector<Building> &buildings,
                                const std::vector<Light> &schedule) {
  if (buildings.empty() || schedule.empty() || schedule.size() > 1440)
    throw std::invalid_argument(
        "provide buildings and 1..1440 lighting intervals");
  for (auto b : buildings)
    if (b.left < -100000 || b.right > 100000 || b.height > 100000)
      throw std::invalid_argument("coordinates outside supported range");
  auto profile = skyline(buildings);
  std::vector<Roof> roofs;
  for (size_t i = 1; i < profile.size(); ++i) {
    auto [x, h] = profile[i - 1];
    if (h)
      roofs.push_back({x, profile[i].first, h, {}});
  }
  if (roofs.size() * schedule.size() > 2000000)
    throw std::invalid_argument(
        "limit the input to two million roof / light pairs");
  std::vector<std::map<Fraction, int>> changes(roofs.size());
  for (size_t k = 0; k < roofs.size(); ++k) {
    changes[k][{roofs[k].left, 1}] = 0;
    changes[k][{roofs[k].right, 1}] = 0;
  }
  for (auto light : schedule) {
    auto [west, rise, run, duration] = light;
    if (rise < 1 || run < 1 || rise > 1000 || run > 1000 || duration < 1 ||
        duration > 1440)
      throw std::invalid_argument(
          "light expects rise and run 1..1000, duration 1..1440");
    long long horizon = std::numeric_limits<long long>::lowest() / 2;
    for (size_t j = 0; j < roofs.size(); ++j) {
      auto k = west ? j : roofs.size() - 1 - j;
      const auto &roof = roofs[k];
      long long start = (west ? roof.left : -roof.right) * rise;
      long long end = (west ? roof.right : -roof.left) * rise;
      long long offset = roof.height * run;
      long long boundary = std::max(start, horizon - offset);
      if (boundary < end) {
        changes[k][{west ? boundary : -end, rise}] += duration;
        changes[k][{west ? end : -boundary, rise}] -= duration;
      }
      horizon = std::max(horizon, end + offset);
    }
  }
  for (size_t k = 0; k < roofs.size(); ++k) {
    auto &roof = roofs[k];
    int minutes = 0;
    long double last = roof.left;
    for (auto [at, delta] : changes[k]) {
      if (!delta && at.value() != roof.right)
        continue;
      if (last < at.value())
        roof.bands.push_back({last, at.value(), minutes});
      last = at.value();
      minutes += delta;
    }
  }
  return roofs;
}
} // namespace sun

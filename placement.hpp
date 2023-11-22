#pragma once
#include "shadows.hpp"
#include <cmath>

namespace sun {
struct Placement {
  long double left, right;
  int height;
  long double meter_minutes;
};

class Integral {
  const std::vector<Band> &intervals;
  std::vector<long double> prefix;

public:
  explicit Integral(const Roof &r) : intervals(r.bands), prefix{0} {
    for (auto band : intervals)
      prefix.push_back(prefix.back() + (band.right - band.left) * band.minutes);
  }
  long double at(long double x) const {
    auto it = std::lower_bound(
        intervals.begin(), intervals.end(), x,
        [](const Band &b, long double q) { return b.right < q; });
    if (it == intervals.end())
      return prefix.back();
    return prefix[it - intervals.begin()] + (x - it->left) * it->minutes;
  }
};

inline Placement best_strip(const std::vector<Roof> &roofs, long double width) {
  if (!std::isfinite(width) || width < .001L)
    throw std::invalid_argument("strip width must be at least 0.001");
  Placement winner{0, 0, 0, -1};
  for (auto &roof : roofs) {
    if (roof.right - roof.left < width)
      continue;
    Integral sum(roof);
    // Between two consecutive events neither exposed edge of the strip
    // changes band. The integral is linear there, so inspect either end.
    auto consider = [&](long double x) {
      if (x < roof.left || x > roof.right - width)
        return;
      long double value = sum.at(x + width) - sum.at(x);
      bool tie = std::abs(value - winner.meter_minutes) <= 1e-8L;
      if ((!tie && value > winner.meter_minutes) || (tie && x < winner.left))
        winner = {x, x + width, roof.height, value};
    };
    consider(roof.left);
    consider(roof.right - width);
    for (auto band : roof.bands) {
      consider(band.left);
      consider(band.left - width);
    }
  }
  if (winner.height == 0)
    throw std::domain_error("no single flat roof fits that strip");
  return winner;
}
} // namespace sun

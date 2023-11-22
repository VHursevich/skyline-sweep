#include "placement.hpp"
#include <cassert>
#include <random>

// All generated slopes have rise 1, 2 or 3. Every shadow endpoint is then
// on a one-sixth grid, so these midpoints cover every change exactly.
int direct(const std::vector<Building> &buildings,
           const std::vector<sun::Light> &lights, double x, int h) {
  int minutes = 0;
  for (auto l : lights) {
    bool blocked = false;
    for (auto b : buildings) {
      double gap = l.west ? x - b.right : b.left - x;
      if (gap > 0 && (b.height - h) * l.run > l.rise * gap)
        blocked = true;
    }
    if (!blocked)
      minutes += l.minutes;
  }
  return minutes;
}

int main() {
  std::mt19937 rng(815);
  for (int trial = 0; trial < 350; trial++) {
    std::vector<Building> buildings;
    std::vector<sun::Light> lights;
    for (int k = 0; k < 8; ++k) {
      int a = int(rng() % 20) - 10;
      buildings.push_back({a, a + 1 + int(rng() % 7), int(rng() % 10) + 1});
      lights.push_back({bool(rng() % 2), int(rng() % 3) + 1, int(rng() % 5) + 1,
                        int(rng() % 60) + 1});
    }
    auto roofs = sun::expose(buildings, lights);
    int units = 1 + int(rng() % 30);
    int best = -1;
    for (auto &roof : roofs) {
      std::vector<int> samples;
      for (int k = 6 * roof.left; k < 6 * roof.right; ++k) {
        double x = (k + .5) / 6;
        int expected = direct(buildings, lights, x, roof.height);
        int found = 0;
        for (auto band : roof.bands)
          if (band.left <= x && x < band.right) {
            ++found;
            assert(expected == band.minutes);
          }
        assert(found == 1);
        samples.push_back(expected);
      }
      for (int i = 0; i + units <= int(samples.size()); ++i) {
        int sum = 0;
        for (int j = 0; j < units; ++j)
          sum += samples[i + j];
        best = std::max(best, sum);
      }
    }
    try {
      auto chosen = sun::best_strip(roofs, units / 6.L);
      assert(best >= 0);
      assert(std::abs(6 * chosen.meter_minutes - best) < 1e-8);
    } catch (const std::domain_error &) {
      assert(best == -1);
    }
  }
}

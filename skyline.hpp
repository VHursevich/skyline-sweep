#pragma once
#include <map>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>
struct Building {
  int left, right, height;
};
using Profile = std::vector<std::pair<int, int>>;
inline Profile skyline(const std::vector<Building> &buildings) {
  std::map<int, std::vector<int>> events;
  for (auto [l, r, h] : buildings) {
    if (l >= r || h <= 0)
      throw std::invalid_argument("invalid building");
    events[l].push_back(h);
    events[r].push_back(-h);
  }
  std::multiset<int> active{0};
  Profile out;
  for (auto &[x, changes] : events) {
    for (auto h : changes) {
      if (h > 0)
        active.insert(h);
      else
        active.erase(active.find(-h));
    }
    int y = *active.rbegin();
    if (out.empty() || out.back().second != y)
      out.emplace_back(x, y);
  }
  return out;
}

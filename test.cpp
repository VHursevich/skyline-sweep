#include "skyline.hpp"
#include <cassert>
int main() {
  assert(skyline({}).empty());
  Profile expected = {{0, 3}, {1, 5}, {2, 3}, {7, 0}};
  assert(skyline({{0, 4, 3}, {1, 2, 5}, {4, 7, 3}, {0, 2, 3}}) == expected);
  Profile gaps = {{-3, 1}, {-1, 0}, {1, 1}, {2, 0}};
  assert(skyline({{-3, -1, 1}, {1, 2, 1}}) == gaps);
  try {
    skyline({{1, 1, 1}});
    assert(false);
  } catch (const std::invalid_argument &) {
  }
}

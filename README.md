# City silhouette

Buildings are triples of left edge, right edge and height. The output follows the upper envelope from left to right, recording a point only when the visible height changes.

```text
[0,4) × 3   [1,2) × 5   [4,7) × 3
(0,3) → (1,5) → (2,3) → (7,0)
```

Group all events at x before observing the active maximum. This suppresses the spurious gap at x = 4. A multiset preserves duplicate heights. Time is O(n log n).

Include `skyline.hpp` in a C++17 program. Run the boundary examples with `g++ -std=c++17 -Wall -Wextra -pedantic test.cpp -o check && ./check`.

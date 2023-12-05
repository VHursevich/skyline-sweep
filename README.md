# Which part of the terrace gets the most sun?

The highest roofs receive all 435 minutes of direct light in [this section](terrace.txt). Neither has room for an eight-metre planting strip. On the lower terrace, moving the strip across a shadow boundary changes its average exposure.

```sh
make
./skyline-sweep 8 < terrace.txt > exposure.csv
```

The program prints the winning placement on stderr. The CSV records each flat interval with constant exposure. Here the best eight metres run from **9 to 17** at a height of 4 m. Six metres receive 330 minutes each and two receive 300. The mean is 322.5 minutes.

| Required width | Winning interval | Mean minutes |
| ---: | --- | ---: |
| 2 m | [0, 2] | 435 |
| 6 m | [9, 15] | 330 |
| 8 m | [9, 17] | 322.5 |
| 12 m | [9, 21] | 305 |
| 18 m | [4, 22] | 275.83 |
| 19 m | No continuous roof fits | — |

## Describe a section

```text
roof 0 3 10
roof 4 22 4
west 1 2 60
```

A roof row gives left and right horizontal coordinates followed by height, in whole metres. Coordinates increase toward the east. A light row names the side of incoming light, then its rise, run and duration in minutes. In this example a six-metre difference in elevation casts a twelve-metre shadow from the right edge of the high roof. The lower roof receives light from x = 15 onward.

Each light row represents a disjoint time block supplied by the user. This is a geometric cross-section with a fixed sun direction within each block. It ignores out-of-plane shadows, weather, reflections and seasonal variation. Durations measure direct exposure only.

## Three sweeps

1. [Silhouette](skyline.hpp). Group all building starts and ends at each coordinate, then read the highest active roof. A multiset preserves duplicate heights. Adjacent spans of equal height merge.
2. [Shadows](shadows.hpp). Scan toward the east for western light, reversing the axis for eastern light. Keep the highest upstream value of `x × rise + height × run`. Intersecting that ray with the current roof gives the shadow boundary. Rational coordinates group coincident changes before the program converts them to decimal output.
3. [Placement](placement.hpp). Integrate the resulting exposure bands by prefix sums. Sliding a fixed-width window changes its total linearly until one edge crosses a band boundary. Test those positions and both ends of each roof. Ties within 10⁻⁸ metre-minutes favor the leftmost placement.

Use coordinates from −100,000 to 100,000, positive heights up to 100,000, rise and run from 1 to 1,000, and a strip at least 0.001 m wide. The input allows 1–1,440 light rows of 1–1,440 minutes each and up to two million roof-span / light pairs. Exit 1 means no placement fits, exit 2 means invalid input.

Run `make test` with C++17 and Python 3 for the original skyline cases, CLI checks and 350 generated sections. The independent oracle casts rays against every building on a one-sixth-metre grid. The generated slopes place every possible shadow edge on that grid, allowing exhaustive comparison of strip integrals.

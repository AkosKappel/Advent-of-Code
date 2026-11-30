# Advent of Code 2015 · C

My solutions to [Advent of Code 2015](https://adventofcode.com/2015), 50 of 50 stars. Part of the [Advent of Code](../README.md) collection.

**Toolchain:** C23 with GCC, `make`, and clang-format 23.1.5 for formatting.

Solutions live in `src/`, one file per day with its tests. `src/aoc.h` holds the shared runner and test helpers, and `src/md5.c` the MD5 that some puzzles need. Inputs are in `data/inputs/` and puzzle examples in `data/examples/`.

## Run a day

```bash
make scaffold DAY=5          # create src/05.c, download the input and puzzle text
make solve DAY=5             # both parts
make submit DAY=5 PART=1     # submit part 1
```

Downloads use [aoc-cli](https://github.com/scarvalhojr/aoc-cli) with the session cookie in the `ADVENT_OF_CODE_SESSION_COOKIE` environment variable.

## Tests

Tests check each day's answers for my own input and, where the puzzle provides them, for its examples. They build with the address and undefined-behaviour sanitizers, so memory errors fail the run. CI runs only the example tests, because some solution tests are slow.

```bash
make test               # every day
make test DAY=5         # one day
make test EXAMPLES=1    # example tests only
make fmt-check          # formatting
```

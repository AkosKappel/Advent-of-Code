# Advent of Code 2017 · Rust

My solutions to [Advent of Code 2017](https://adventofcode.com/2017), 50 of 50 stars. Part of the [Advent of Code](../README.md) collection.

**Toolchain:** Rust 1.100 (see `rust-toolchain.toml`)

Solutions live in `src/bin/`, one file per day with its tests. Inputs are in `data/inputs/` and puzzle examples in `data/examples/`.

## Run a day

```bash
cargo scaffold 5 --download    # create src/bin/05.rs, download the input and puzzle text
cargo solve 5                  # both parts
cargo solve 5 --submit 1       # submit part 1
cargo all                      # every day
cargo time 5                   # benchmark one day, `--all --store` writes the table below
```

Downloads use [aoc-cli](https://github.com/scarvalhojr/aoc-cli) with the session cookie in the `ADVENT_OF_CODE_SESSION_COOKIE` environment variable.

## Tests

Tests check each day's answers for my own input and, where the puzzle provides them, for its examples. CI runs only the example tests, because some solution tests are slow.

```bash
cargo test                # all tests
cargo test example        # example tests only
cargo test --bin 05       # one day
```

## Benchmarks

<!--- benchmarking table --->

Project setup based on [fspoettel/advent-of-code-rust](https://github.com/fspoettel/advent-of-code-rust) (MIT, see `LICENSE`).

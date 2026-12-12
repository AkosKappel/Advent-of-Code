# Advent of Code 2026 · Ruby

My solutions to [Advent of Code 2026](https://adventofcode.com/2026), 24 of 24 stars. Part of the [Advent of Code](../README.md) collection.

**Toolchain:** Ruby 4.0 (see `.tool-versions`) with Bundler, Rake, Minitest and RuboCop.

Solutions live in `lib/`, one module per day (`lib/day05.rb`), with their tests in `test/`. `lib/aoc.rb` holds the shared runner. Inputs are in `data/inputs/`.

## Run a day

```bash
bundle install
bundle exec rake scaffold DAY=5          # create lib/day05.rb and its test, download the input and puzzle text
bundle exec rake solve DAY=5             # both parts
bundle exec rake submit DAY=5 PART=1     # submit part 1
```

Downloads use [aoc-cli](https://github.com/scarvalhojr/aoc-cli) with the session cookie in the `ADVENT_OF_CODE_SESSION_COOKIE` environment variable.

## Tests

Tests check each day's answers for my own input and, where the puzzle provides them, for its examples. CI runs only the example tests, because some solution tests are slow.

```bash
bundle exec rake test                # every day
bundle exec rake test DAY=5          # one day
bundle exec rake test EXAMPLES=1     # example tests only
bundle exec rake lint                # style and formatting
```

## Days

| Day | Puzzle | Solution | Tests |
| ---: | --- | --- | --- |
| 1 | [Dusty Shed](https://adventofcode.com/2026/day/1) | [day01.rb](lib/day01.rb) | [day01_test.rb](test/day01_test.rb) |
| 2 | [Fulminating Farmland](https://adventofcode.com/2026/day/2) | [day02.rb](lib/day02.rb) | [day02_test.rb](test/day02_test.rb) |
| 3 | [Foggy Forest](https://adventofcode.com/2026/day/3) | [day03.rb](lib/day03.rb) | [day03_test.rb](test/day03_test.rb) |
| 4 | [Perilous Pier](https://adventofcode.com/2026/day/4) | [day04.rb](lib/day04.rb) | [day04_test.rb](test/day04_test.rb) |
| 5 | [Rhythmic Factory](https://adventofcode.com/2026/day/5) | [day05.rb](lib/day05.rb) | [day05_test.rb](test/day05_test.rb) |
| 6 | [Obscured Airfield](https://adventofcode.com/2026/day/6) | [day06.rb](lib/day06.rb) | [day06_test.rb](test/day06_test.rb) |
| 7 | [Lava Flows](https://adventofcode.com/2026/day/7) | [day07.rb](lib/day07.rb) | [day07_test.rb](test/day07_test.rb) |
| 8 | [Word Pass](https://adventofcode.com/2026/day/8) | [day08.rb](lib/day08.rb) | [day08_test.rb](test/day08_test.rb) |
| 9 | [Peaceful Parlor](https://adventofcode.com/2026/day/9) | [day09.rb](lib/day09.rb) | [day09_test.rb](test/day09_test.rb) |
| 10 | [Icy Expanse](https://adventofcode.com/2026/day/10) | [day10.rb](lib/day10.rb) | [day10_test.rb](test/day10_test.rb) |
| 11 | [Sprawling Warehouse](https://adventofcode.com/2026/day/11) | [day11.rb](lib/day11.rb) | [day11_test.rb](test/day11_test.rb) |
| 12 | [Unfathomable Workshop](https://adventofcode.com/2026/day/12) | [day12.rb](lib/day12.rb) | [day12_test.rb](test/day12_test.rb) |

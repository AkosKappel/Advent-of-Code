# Advent of Code 2026 · Ruby

My solutions to [Advent of Code 2026](https://adventofcode.com/2026), in progress. Part of the [Advent of Code](../README.md) collection.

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

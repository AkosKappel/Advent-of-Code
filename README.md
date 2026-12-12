# Advent of Code

My solutions to [Advent of Code](https://adventofcode.com) puzzles, written in a different language every year.

**[Browse them all on the dashboard](https://aoc.akoskappel.dev/)**, an advent calendar of every puzzle with links to its solution and tests.

**Case study:** [akoskappel.dev/projects/advent-of-code](https://akoskappel.dev/projects/advent-of-code)

**548 / 548 stars** across 12 years and 12 languages. Every solution is tested against my own input and, where the puzzle provides them, its examples.

| Year | Language | Stars | Tests |
| :---: | --- | :---: | --- |
| [2015](./2015) | <img src='./misc/c.svg' alt='' width='16' height='16' /> C | 50 / 50 ⭐ | [![2015 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2015.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2015.yml) |
| [2016](./2016) | <img src='./misc/cpp.svg' alt='' width='16' height='16' /> C++ | 50 / 50 ⭐ | [![2016 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2016.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2016.yml) |
| [2017](./2017) | <img src='./misc/rust.svg' alt='' width='16' height='16' /> Rust | 50 / 50 ⭐ | [![2017 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2017.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2017.yml) |
| [2018](./2018) | <img src='./misc/go.svg' alt='' width='16' height='16' /> Go | 50 / 50 ⭐ | [![2018 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2018.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2018.yml) |
| [2019](./2019) | <img src='./misc/java.svg' alt='' width='16' height='16' /> Java | 50 / 50 ⭐ | [![2019 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2019.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2019.yml) |
| [2020](./2020) | <img src='./misc/kotlin.svg' alt='' width='16' height='16' /> Kotlin | 50 / 50 ⭐ | [![2020 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2020.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2020.yml) |
| [2021](./2021) | <img src='./misc/python.svg' alt='' width='16' height='16' /> Python | 50 / 50 ⭐ | [![2021 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2021.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2021.yml) |
| [2022](./2022) | <img src='./misc/typescript.svg' alt='' width='16' height='16' /> TypeScript | 50 / 50 ⭐ | [![2022 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2022.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2022.yml) |
| [2023](./2023) | <img src='./misc/javascript.svg' alt='' width='16' height='16' /> JavaScript | 50 / 50 ⭐ | [![2023 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2023.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2023.yml) |
| [2024](./2024) | <img src='./misc/csharp.svg' alt='' width='16' height='16' /> C# | 50 / 50 ⭐ | [![2024 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2024.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2024.yml) |
| [2025](./2025) | <img src='./misc/elixir.svg' alt='' width='16' height='16' /> Elixir | 24 / 24 ⭐ | [![2025 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2025.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2025.yml) |
| [2026](./2026) | <img src='./misc/ruby.svg' alt='' width='16' height='16' /> Ruby | 24 / 24 ⭐ | [![2026 tests](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2026.yml/badge.svg)](https://github.com/AkosKappel/Advent-of-Code/actions/workflows/2026.yml) |

## Running the tests

Each year is a self-contained project. Every day has two kinds of tests:

- **Example tests** run the samples from the puzzle description. They are fast, and CI runs only these.
- **Solution tests** run my full puzzle input. Some of them take a while.

From inside a year's folder, run all tests with the project's usual test command, or only the example tests with:

| Year | Example tests only |
| :---: | --- |
| 2015 | `make test EXAMPLES=1` |
| 2016 | `make test EXAMPLES=1` |
| 2017 | `cargo test example` |
| 2018 | `go test ./... -run //Example` |
| 2019 | `mvn test -Dtest='*Test*#testExample*'` |
| 2020 | `./gradlew test --tests '*example*'` |
| 2021 | `cd tests && PYTHONPATH=.. python -m pytest -k example` |
| 2022 | `npx jest -t example` |
| 2023 | `npx jest -t example` |
| 2024 | `dotnet test --filter 'Name~Example'` |
| 2025 | `mix test --only test:'test part1 example' --only test:'test part2 example'` |
| 2026 | `bundle exec rake test EXAMPLES=1` |

## Dashboard

The dashboard is generated from this README and the solution files by `site/build.py`, and GitHub Actions deploys it on every push to `main`. To build it locally, run `python3 site/build.py` and open `_site/index.html`.

## Puzzles

<details>
<summary><b>2015</b> · C · 50 ⭐</summary>

<table>
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2015/day/1">Not Quite Lisp</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2015/day/2">I Was Told There Would Be No Math</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2015/day/3">Perfectly Spherical Houses in a Vacuum</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2015/day/4">The Ideal Stocking Stuffer</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2015/day/5">Doesn't He Have Intern-Elves For This?</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2015/day/6">Probably a Fire Hazard</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2015/day/7">Some Assembly Required</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2015/day/8">Matchsticks</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2015/day/9">All in a Single Night</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2015/day/10">Elves Look, Elves Say</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2015/day/11">Corporate Policy</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2015/day/12">JSAbacusFramework.io</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2015/day/13">Knights of the Dinner Table</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2015/day/14">Reindeer Olympics</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2015/day/15">Science for Hungry People</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2015/day/16">Aunt Sue</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2015/day/17">No Such Thing as Too Much</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2015/day/18">Like a GIF For Your Yard</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2015/day/19">Medicine for Rudolph</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2015/day/20">Infinite Elves and Infinite Houses</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2015/day/21">RPG Simulator 20XX</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2015/day/22">Wizard Simulator 20XX</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2015/day/23">Opening the Turing Lock</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2015/day/24">It Hangs in the Balance</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2015/day/25">Let It Snow</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2016</b> · C++ · 50 ⭐</summary>

<table>
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2016/day/1">No Time for a Taxicab</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2016/day/2">Bathroom Security</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2016/day/3">Squares With Three Sides</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2016/day/4">Security Through Obscurity</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2016/day/5">How About a Nice Game of Chess?</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2016/day/6">Signals and Noise</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2016/day/7">Internet Protocol Version 7</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2016/day/8">Two-Factor Authentication</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2016/day/9">Explosives in Cyberspace</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2016/day/10">Balance Bots</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2016/day/11">Radioisotope Thermoelectric Generators</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2016/day/12">Leonardo's Monorail</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2016/day/13">A Maze of Twisty Little Cubicles</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2016/day/14">One-Time Pad</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2016/day/15">Timing is Everything</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2016/day/16">Dragon Checksum</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2016/day/17">Two Steps Forward</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2016/day/18">Like a Rogue</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2016/day/19">An Elephant Named Joseph</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2016/day/20">Firewall Rules</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2016/day/21">Scrambled Letters and Hash</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2016/day/22">Grid Computing</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2016/day/23">Safe Cracking</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2016/day/24">Air Duct Spelunking</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2016/day/25">Clock Signal</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2017</b> · Rust · 50 ⭐</summary>

<table>
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2017/day/1">Inverse Captcha</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2017/day/2">Corruption Checksum</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2017/day/3">Spiral Memory</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2017/day/4">High-Entropy Passphrases</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2017/day/5">A Maze of Twisty Trampolines, All Alike</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2017/day/6">Memory Reallocation</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2017/day/7">Recursive Circus</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2017/day/8">I Heard You Like Registers</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2017/day/9">Stream Processing</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2017/day/10">Knot Hash</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2017/day/11">Hex Ed</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2017/day/12">Digital Plumber</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2017/day/13">Packet Scanners</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2017/day/14">Disk Defragmentation</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2017/day/15">Dueling Generators</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2017/day/16">Permutation Promenade</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2017/day/17">Spinlock</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2017/day/18">Duet</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2017/day/19">A Series of Tubes</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2017/day/20">Particle Swarm</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2017/day/21">Fractal Art</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2017/day/22">Sporifica Virus</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2017/day/23">Coprocessor Conflagration</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2017/day/24">Electromagnetic Moat</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2017/day/25">The Halting Problem</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2018</b> · Go · 50 ⭐</summary>

<table>
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2018/day/1">Chronal Calibration</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2018/day/2">Inventory Management System</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2018/day/3">No Matter How You Slice It</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2018/day/4">Repose Record</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2018/day/5">Alchemical Reduction</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2018/day/6">Chronal Coordinates</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2018/day/7">The Sum of Its Parts</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2018/day/8">Memory Maneuver</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2018/day/9">Marble Mania</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2018/day/10">The Stars Align</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2018/day/11">Chronal Charge</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2018/day/12">Subterranean Sustainability</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2018/day/13">Mine Cart Madness</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2018/day/14">Chocolate Charts</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2018/day/15">Beverage Bandits</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2018/day/16">Chronal Classification</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2018/day/17">Reservoir Research</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2018/day/18">Settlers of The North Pole</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2018/day/19">Go With The Flow</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2018/day/20">A Regular Map</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2018/day/21">Chronal Conversion</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2018/day/22">Mode Maze</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2018/day/23">Experimental Emergency Teleportation</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2018/day/24">Immune System Simulator 20XX</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2018/day/25">Four-Dimensional Adventure</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2019</b> · Java · 50 ⭐</summary>

<table style="text-align: center; width: 1200px;">
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2019/day/1">The Tyranny of the Rocket Equation</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2019/day/2">1202 Program Alarm</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2019/day/3">Crossed Wires</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2019/day/4">Secure Container</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2019/day/5">Sunny with a Chance of Asteroids</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2019/day/6">Universal Orbit Map</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2019/day/7">Amplification Circuit</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2019/day/8">Space Image Format</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2019/day/9">Sensor Boost</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2019/day/10">Monitoring Station</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2019/day/11">Space Police</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2019/day/12">The N-Body Problem</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2019/day/13">Care Package</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2019/day/14">Space Stoichiometry</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2019/day/15">Oxygen System</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2019/day/16">Flawed Frequency Transmission</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2019/day/17">Set and Forget</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2019/day/18">Many-Worlds Interpretation</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2019/day/19">Tractor Beam</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2019/day/20">Donut Maze</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2019/day/21">Springdroid Adventure</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2019/day/22">Slam Shuffle</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2019/day/23">Category Six</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2019/day/24">Planet of Discord</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2019/day/25">Cryostasis</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2020</b> · Kotlin · 50 ⭐</summary>

<table style="text-align: center; width: 1200px;">
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2020/day/1">Report Repair</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2020/day/2">Password Philosophy</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2020/day/3">Toboggan Trajectory</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2020/day/4">Passport Processing</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2020/day/5">Binary Boarding</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2020/day/6">Custom Customs</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2020/day/7">Handy Haversacks</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2020/day/8">Handheld Halting</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2020/day/9">Encoding Error</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2020/day/10">Adapter Array</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2020/day/11">Seating System</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2020/day/12">Rain Risk</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2020/day/13">Shuttle Search</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2020/day/14">Docking Data</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2020/day/15">Rambunctious Recitation</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2020/day/16">Ticket Translation</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2020/day/17">Conway Cubes</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2020/day/18">Operation Order</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2020/day/19">Monster Messages</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2020/day/20">Jurassic Jigsaw</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2020/day/21">Allergen Assessment</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2020/day/22">Crab Combat</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2020/day/23">Crab Cups</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2020/day/24">Lobby Layout</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2020/day/25">Combo Breaker</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2021</b> · Python · 50 ⭐</summary>

<table style="text-align: center; width: 1200px;">
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2021/day/1">Sonar Sweep</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2021/day/2">Dive!</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2021/day/3">Binary Diagnostic</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2021/day/4">Giant Squid</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2021/day/5">Hydrothermal Venture</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2021/day/6">Lanternfish</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2021/day/7">The Treachery of Whales</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2021/day/8">Seven Segment Search</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2021/day/9">Smoke Basin</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2021/day/10">Syntax Scoring</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2021/day/11">Dumbo Octopus</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2021/day/12">Passage Pathing</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2021/day/13">Transparent Origami</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2021/day/14">Extended Polymerization</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2021/day/15">Chiton</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2021/day/16">Packet Decoder</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2021/day/17">Trick Shot</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2021/day/18">Snailfish</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2021/day/19">Beacon Scanner</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2021/day/20">Trench Map</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2021/day/21">Dirac Dice</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2021/day/22">Reactor Reboot</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2021/day/23">Amphipod</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2021/day/24">Arithmetic Logic Unit</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2021/day/25">Sea Cucumber</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2022</b> · TypeScript · 50 ⭐</summary>

<table style="text-align: center; width: 1200px;">
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2022/day/1">Calorie Counting</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2022/day/2">Rock Paper Scissors</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2022/day/3">Rucksack Reorganization</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2022/day/4">Camp Cleanup</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2022/day/5">Supply Stacks</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2022/day/6">Tuning Trouble</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2022/day/7">No Space Left On Device</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2022/day/8">Treetop Tree House</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2022/day/9">Rope Bridge</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2022/day/10">Cathode-Ray Tube</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2022/day/11">Monkey in the Middle</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2022/day/12">Hill Climbing Algorithm</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2022/day/13">Distress Signal</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2022/day/14">Regolith Reservoir</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2022/day/15">Beacon Exclusion Zone</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2022/day/16">Proboscidea Volcanium</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2022/day/17">Pyroclastic Flow</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2022/day/18">Boiling Boulders</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2022/day/19">Not Enough Minerals</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2022/day/20">Grove Positioning System</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2022/day/21">Monkey Math</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2022/day/22">Monkey Map</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2022/day/23">Unstable Diffusion</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2022/day/24">Blizzard Basin</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2022/day/25">Full of Hot Air</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2023</b> · JavaScript · 50 ⭐</summary>

<table>
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2023/day/1">Trebuchet?!</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2023/day/2">Cube Conundrum</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2023/day/3">Gear Ratios</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2023/day/4">Scratchcards</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2023/day/5">If You Give A Seed A Fertilizer</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2023/day/6">Wait For It</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2023/day/7">Camel Cards</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2023/day/8">Haunted Wasteland</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2023/day/9">Mirage Maintenance</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2023/day/10">Pipe Maze</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
    <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2023/day/11">Cosmic Expansion</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2023/day/12">Hot Springs</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2023/day/13">Point of Incidence</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2023/day/14">Parabolic Reflector Dish</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2023/day/15">Lens Library</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2023/day/16">The Floor Will Be Lava</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2023/day/17">Clumsy Crucible</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2023/day/18">Lavaduct Lagoon</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2023/day/19">Aplenty</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2023/day/20">Pulse Propagation</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2023/day/21">Step Counter</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2023/day/22">Sand Slabs</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2023/day/23">A Long Walk</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2023/day/24">Never Tell Me The Odds</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2023/day/25">Snowverload</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2024</b> · C# · 50 ⭐</summary>

<table style="text-align: center; width: 1200px;">
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2024/day/1">Historian Hysteria</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2024/day/2">Red-Nosed Reports</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2024/day/3">Mull It Over</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2024/day/4">Ceres Search</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2024/day/5">Print Queue</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2024/day/6">Guard Gallivant</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2024/day/7">Bridge Repair</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2024/day/8">Resonant Collinearity</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2024/day/9">Disk Fragmenter</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2024/day/10">Hoof It</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2024/day/11">Plutonian Pebbles</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2024/day/12">Garden Groups</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 13</b><br>
      <a href="https://adventofcode.com/2024/day/13">Claw Contraption</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 14</b><br>
      <a href="https://adventofcode.com/2024/day/14">Restroom Redoubt</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 15</b><br>
      <a href="https://adventofcode.com/2024/day/15">Warehouse Woes</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 16</b><br>
      <a href="https://adventofcode.com/2024/day/16">Reindeer Maze</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 17</b><br>
      <a href="https://adventofcode.com/2024/day/17">Chronospatial Computer</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 18</b><br>
      <a href="https://adventofcode.com/2024/day/18">RAM Run</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 19</b><br>
      <a href="https://adventofcode.com/2024/day/19">Linen Layout</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 20</b><br>
      <a href="https://adventofcode.com/2024/day/20">Race Condition</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 21</b><br>
      <a href="https://adventofcode.com/2024/day/21">Keypad Conundrum</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 22</b><br>
      <a href="https://adventofcode.com/2024/day/22">Monkey Market</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 23</b><br>
      <a href="https://adventofcode.com/2024/day/23">LAN Party</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 24</b><br>
      <a href="https://adventofcode.com/2024/day/24">Crossed Wires</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 25</b><br>
      <a href="https://adventofcode.com/2024/day/25">Code Chronicle</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2025</b> · Elixir · 24 ⭐</summary>

<table style="text-align: center; width: 1200px;">
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2025/day/1">Secret Entrance</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2025/day/2">Gift Shop</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2025/day/3">Lobby</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2025/day/4">Printing Department</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2025/day/5">Cafeteria</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2025/day/6">Trash Compactor</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2025/day/7">Laboratories</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2025/day/8">Playground</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2025/day/9">Movie Theater</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2025/day/10">Factory</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2025/day/11">Reactor</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2025/day/12">Christmas Tree Farm</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

<details>
<summary><b>2026</b> · Ruby · 24 ⭐</summary>

<table>
  <tr>
    <td>
      <b>Day 1</b><br>
      <a href="https://adventofcode.com/2026/day/1">Dusty Shed</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 2</b><br>
      <a href="https://adventofcode.com/2026/day/2">Fulminating Farmland</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 3</b><br>
      <a href="https://adventofcode.com/2026/day/3">Foggy Forest</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 4</b><br>
      <a href="https://adventofcode.com/2026/day/4">Perilous Pier</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 5</b><br>
      <a href="https://adventofcode.com/2026/day/5">Rhythmic Factory</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 6</b><br>
      <a href="https://adventofcode.com/2026/day/6">Obscured Airfield</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 7</b><br>
      <a href="https://adventofcode.com/2026/day/7">Lava Flows</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 8</b><br>
      <a href="https://adventofcode.com/2026/day/8">Word Pass</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 9</b><br>
      <a href="https://adventofcode.com/2026/day/9">Peaceful Parlor</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 10</b><br>
      <a href="https://adventofcode.com/2026/day/10">Icy Expanse</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
  <tr>
    <td>
      <b>Day 11</b><br>
      <a href="https://adventofcode.com/2026/day/11">Sprawling Warehouse</a><br>
      <span>⭐⭐</span>
    </td>
    <td>
      <b>Day 12</b><br>
      <a href="https://adventofcode.com/2026/day/12">Unfathomable Workshop</a><br>
      <span>⭐⭐</span>
    </td>
  </tr>
</table>

</details>

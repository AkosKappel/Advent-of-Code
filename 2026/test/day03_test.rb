# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day03'

class Day03Test < Minitest::Test
  ONE_SQUARE = [
    %w[#...# ..... ..... ..... #...#],
    %w[.#..# ..... ..... .#..# .....],
    %w[..... ..... .##.. .##.. .....],
    %w[#.### .##.# ##.## .#.#. .##.#]
  ].freeze

  TWO_SQUARES = [
    %w[#..# .##. .##. #..#],
    %w[#...# ..... ..#.# ..... #.#.#],
    %w[#...#.. ....... ..#...# ....... #...#.. ....... ..#...#],
    %w[.##.. .##.# ..... #.##. ..##.]
  ].freeze

  def test_part_one_example
    ONE_SQUARE.each { |map| assert_equal 1, Day03.part_one(map.join("\n")) }
    TWO_SQUARES.each { |map| assert_equal 2, Day03.part_one(map.join("\n")) }
    assert_equal 5, Day03.part_one(%w[#.#.# ..... #.#.# ..... #.#.#].join("\n"))
    assert_equal 30, Day03.part_one((['#####'] * 5).join("\n"))
  end

  ROTATED = {
    %w[#...# ..... ..... ..... #...#] => 1,
    %w[.#... ....# ..... #.... ...#.] => 1,
    %w[..#.. ..... #...# ..... ..#..] => 1,
    %w[....#.. ....... #...... ....... ......# ....... ..#....] => 1,
    %w[#..#..# ....... ....... #..#..# ....... ....... #..#..#] => 6,
    %w[..#.... ....#.. .#....# ...#... #....#. ..#.... ....#..] => 6,
    %w[#.### .##.# ##.## .#.#. .##.#] => 5,
    ['#######'] * 7 => 196
  }.freeze

  def test_part_two_example
    ROTATED.each { |map, squares| assert_equal squares, Day03.part_two(map.join("\n")) }
  end

  def test_part_one_input
    assert_equal 303, Day03.part_one(AOC.input(3))
  end

  def test_part_two_input
    assert_equal 1147, Day03.part_two(AOC.input(3))
  end
end

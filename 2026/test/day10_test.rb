# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day10'

class Day10Test < Minitest::Test
  EXAMPLE = <<~INPUT
    ###################
    #@#...#@....#@....#
    #.#.#.#.###.#.#####
    #...#.#.#.#.#.#...#
    #.#####.#.#.#.#.#.#
    #....S#...#S#...#S#
    ###################

    #########################
    #@..#.#@....#@..#.#@....#
    #.###.#.#####.#.#.#####.#
    #.....#.#...#.#.#.#.#...#
    #####.#.#.###.###.#.#.###
    #....S#....S#....S#....S#
    #########################

    #########################
    #@..#...#@....#.#@......#
    #.#.#.#.#.#####.#.#.#####
    #.#...#.#.#.....#.#.....#
    #.#######.#.###.#.#####.#
    #...#...#.#...#.#.#...#.#
    #.#.#.###.###.#.#.###.#.#
    #.#....S#.....#S#...#..S#
    #########################
  INPUT

  def regions = Day10.regions(EXAMPLE)

  def test_fewest_moves_example
    assert_equal([28, 36, 48], regions.map { |grid| Day10.fewest_moves(grid) })
  end

  def test_fewest_broadcasts_example
    assert_equal([21, 16, 34], regions.map { |grid| Day10.fewest_broadcasts(grid) })
  end

  def test_part_one_example
    assert_equal 48_384, Day10.part_one(EXAMPLE)
  end

  def test_part_two_example
    assert_equal 21 * 16 * 34, Day10.part_two(EXAMPLE)
  end

  def test_part_one_input
    assert_equal 43_687_987_200, Day10.part_one(AOC.input(10))
  end

  def test_part_two_input
    assert_equal 916_164_000, Day10.part_two(AOC.input(10))
  end
end

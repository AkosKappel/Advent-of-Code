# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day12'

class Day12Test < Minitest::Test
  EXAMPLE = <<~INPUT
    Room "T":

    92tt9
    2929t
    TTt2T
    ttt29
    99t9t

    ##.##
    ##..#
    ..#..
    #...#
    ##.##

    Room "t":

    t9tt9
    9t2tt
    t9t9t
    tt22t
    9tt29

    ##.##
    ##..#
    ..#..
    #..##
    ##.##

    Room "9":

    92229
    ttt9t
    t2ttt
    t9t29
    9tt9t

    ##.##
    ###.#
    ..#..
    #.###
    ##.##

    Room "2":

    92299
    222t2
    222t2
    9t222
    29229

    ##.##
    #..##
    ..#..
    ##..#
    ##.##
  INPUT

  def test_part_one_example_without_expansions
    assert_equal 40, Day12.part_one(EXAMPLE, 0)
  end

  def test_part_one_example
    assert_equal 19_472_200, Day12.part_one(EXAMPLE)
  end

  def test_part_one_input
    assert_equal 822_133_334_854_362, Day12.part_one(AOC.input(12))
  end
end

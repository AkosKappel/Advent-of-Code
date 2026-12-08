# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day06'

class Day06Test < Minitest::Test
  EXAMPLE = <<~INPUT
    7-8
    6-9,8
    1-4,6
    5-7,6,2
    9-2,4
    3-1
    8-3
  INPUT

  EXAMPLE_ANCHORS = { 1 => Complex(11, 20), 2 => Complex(10, 22), 3 => Complex(12, 20) }.freeze

  def test_part_one_example
    assert_equal 6, Day06.part_one(EXAMPLE)
  end

  def test_part_two_example
    assert_equal '12,22', Day06.part_two(EXAMPLE, anchors: EXAMPLE_ANCHORS, light: 7)
  end

  def test_part_one_input
    assert_equal 1487, Day06.part_one(AOC.input(6))
  end

  def test_part_two_input
    assert_equal '42,55', Day06.part_two(AOC.input(6))
  end
end

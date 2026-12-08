# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day07'

class Day07Test < Minitest::Test
  EXAMPLE = <<~INPUT
    A is at 10606,13707
    B is +17,-161 from A
    C is -91,+60 from D
    E is at 10379,13888
    G is +0,-0 from H
    SHOVEL is between F and C
    F is at 9960,13817
    D is between E and B
  INPUT

  # Both rules about X have two unknowns, so only solving them together places it.
  JOINT = <<~INPUT
    A is at 0,0
    B is at 9,3
    X is between A and Y
    Y is between X and B
  INPUT

  def test_part_one_example
    assert_equal '10185,13797', Day07.part_one(EXAMPLE)
  end

  def test_part_two_example
    assert_equal '3,1', Day07.part_two(JOINT)
  end

  def test_part_one_input
    assert_equal '10473,16877', Day07.part_one(AOC.input(7))
  end

  def test_part_two_input
    assert_equal '12939,11091', Day07.part_two(AOC.input(7))
  end
end

# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day01'

class Day01Test < Minitest::Test
  EXAMPLE = <<~INPUT
    57
    57
    55
    57
    76
    78
    57
    45
    43
    78
    43
    76
    43
    78
    57
    45
    57
    76
    43
    43
    76
  INPUT

  def test_part_one_example
    assert_equal 186_276, Day01.part_one(EXAMPLE)
  end

  def test_part_two_example
    assert_equal 193_050, Day01.part_two(EXAMPLE)
  end

  def test_part_one_input
    assert_equal 20_065_374, Day01.part_one(AOC.input(1))
  end

  def test_part_two_input
    assert_equal 226_130_328, Day01.part_two(AOC.input(1))
  end
end

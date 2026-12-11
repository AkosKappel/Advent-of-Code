# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day11'

class Day11Test < Minitest::Test
  EXAMPLE = <<~INPUT
    acc = acc + 48 if acc < 460
    acc = 1538 - acc
    acc = 2109 - acc if acc > 1055
    acc = acc + 513
    acc = acc + -8 if acc > 1554
    acc = 3937 - acc
    acc = 4773 - acc if acc > 2385
    acc = acc + 1 if acc > 2380
    acc = 4765 - acc if acc < 2382
    acc = acc + -1 if acc < 2384
    acc = 4769 - acc if acc < 2385
    acc = acc + -359
  INPUT

  def test_part_one_example
    assert_equal 3545, Day11.part_one(EXAMPLE)
  end

  def test_part_two_example
    assert_equal 40, Day11.part_two(EXAMPLE)
  end

  def test_preimage_matches_running_forwards
    program = Day11.program(EXAMPLE)
    expected = (0..1000).select { |id| Day11.run(program, id) == Day11::ITEM }
    found = program.reverse.reduce([[Day11::ITEM, Day11::ITEM]]) { |ranges, instruction| instruction.preimage(ranges) }
    assert_equal(expected, found.flat_map { |low, high| (low..high).to_a })
  end

  def test_part_one_input
    assert_equal 11_223_038, Day11.part_one(AOC.input(11))
  end

  def test_part_two_input
    assert_equal 157_523_398_050_348, Day11.part_two(AOC.input(11))
  end
end

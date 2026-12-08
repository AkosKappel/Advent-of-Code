# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day08'

class Day08Test < Minitest::Test
  EXAMPLE = <<~INPUT
    Seed: abcde
    Password start: 60
    Password length: 8
  INPUT

  EXTENDED = 'abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc'

  def test_extended_example
    assert_equal EXTENDED, Day08.password('abcde', 1, EXTENDED.size)
  end

  def test_part_one_example
    assert_equal 'dceacbed', Day08.part_one(EXAMPLE)
  end

  def test_part_two_example
    assert_equal 'edebcaac', Day08.part_two(EXAMPLE)
  end

  def test_part_one_input
    assert_equal 'pdtcsgcmgdtcmwpd', Day08.part_one(AOC.input(8))
  end

  def test_part_two_input
    assert_equal 'wpdtmcsgwpddgmwp', Day08.part_two(AOC.input(8))
  end
end

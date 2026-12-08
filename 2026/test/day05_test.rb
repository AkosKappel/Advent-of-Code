# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day05'

class Day05Test < Minitest::Test
  EXAMPLE = '[9] [*9] [/2] [1->9] [oct] [bksp]'

  def test_part_one_example
    assert_equal 4268, Day05.part_one(EXAMPLE)
  end

  def test_buttons
    [['3', 0, 3], ['3', 3, 33], ['*11', 123, 1353], ['/7', 118, 16], ['1->8', 101, 808], ['0->8', 0, 8],
     ['oct', 123, 173], ['bksp', 26, 2], ['bksp', 2, 0]].each do |label, before, after|
      assert_equal after, Day05.button(label).call(before), "[#{label}] on #{before}"
    end
  end

  def test_part_two_example
    assert_equal 35_332_647, Day05.part_two(EXAMPLE)
  end

  def test_part_one_input
    assert_equal 24_948, Day05.part_one(AOC.input(5))
  end

  def test_part_two_input
    assert_equal 37_933_554, Day05.part_two(AOC.input(5))
  end
end

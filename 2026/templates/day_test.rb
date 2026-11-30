# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/dayDAY_ID'

class DayDAY_IDTest < Minitest::Test
  EXAMPLE = <<~INPUT
  INPUT

  def test_part_one_example
    assert_nil DayDAY_ID.part_one(EXAMPLE)
  end

  def test_part_two_example
    assert_nil DayDAY_ID.part_two(EXAMPLE)
  end

  def test_part_one_input
    assert_nil DayDAY_ID.part_one(AOC.input(DAY_NUMBER))
  end

  def test_part_two_input
    assert_nil DayDAY_ID.part_two(AOC.input(DAY_NUMBER))
  end
end

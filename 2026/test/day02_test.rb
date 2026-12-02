# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day02'

class Day02Test < Minitest::Test
  def test_part_one_example
    assert_equal 16, Day02.part_one('obbvb')
    assert_equal 11, Day02.part_one('roygbv')
    assert_equal 30, Day02.part_one('vbgyor')
    assert_equal 35, Day02.part_one('vvvvvv')
  end

  def test_part_two_example
    assert_equal 32, Day02.part_two('rybryb')
    assert_equal 33, Day02.part_two('vrvbvg')
    assert_equal 55, Day02.part_two('groovyyoyo')
    assert_equal 103, Day02.part_two('roygbvroygbvroygbv')
  end

  def test_part_one_input
    assert_equal 3315, Day02.part_one(AOC.input(2))
  end

  def test_part_two_input
    assert_equal 5407, Day02.part_two(AOC.input(2))
  end
end

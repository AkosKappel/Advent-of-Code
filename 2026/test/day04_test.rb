# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day04'

class Day04Test < Minitest::Test
  BARCODES = <<~INPUT
    rgbrgbrgbr
    ?rv
    o??v???y
    ??bg?v??
    ??b?????
    ???
  INPUT

  DOCUMENT = <<~INPUT
    rro??
    ?g
    ?g???
    ??r?????
    ??g?
    ??
    yy?v?o
    ???v
    b?g??
    ?y??v?or
    ????r?o
    ??
    ?????
    ?r??v?r
  INPUT

  def test_part_one_example
    assert_equal 16, Day04.part_one(BARCODES)
  end

  def test_part_two_example
    assert_equal 16, Day04.part_two(DOCUMENT)
  end

  def test_part_one_input
    assert_equal 7936, Day04.part_one(AOC.input(4))
  end

  def test_part_two_input
    assert_equal 1532, Day04.part_two(AOC.input(4))
  end
end

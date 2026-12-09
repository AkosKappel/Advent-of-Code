# frozen_string_literal: true

require_relative 'test_helper'
require_relative '../lib/day09'

class Day09Test < Minitest::Test
  SMALL = <<~INPUT
    ...#..
    ......
    F...F.
    L..7..
    ......
    ...#..
  INPUT

  SMALL_REPAIRED = %w[F-7#F7 L..... F..JF. L..7.. F..... L-J#LJ].freeze

  LOOP = <<~INPUT
    F-7
    |#|
    L-J
  INPUT

  LARGE = <<~INPUT
    ..........
    .|.F..|...
    ..|....-..
    ...L.F-..J
    L...#...-.
    .....-...|
    ..7#L..|..
    |.........
    ..||..-.-.
    ..........
  INPUT

  LARGE_REPAIRED = %w[
    F7F-.....7 |||F..|L.. ..||FJL-.. ...LJF-..J L..7#L..-7
    F..JF-.F7| |F7#L..||| |||F...JLJ ||||..---7 LJLJL----J
  ].freeze

  def test_repair_example
    assert_equal SMALL_REPAIRED, Day09.repair(SMALL.lines.map(&:chomp))
    assert_equal LARGE_REPAIRED, Day09.repair(LARGE.lines.map(&:chomp))
  end

  def test_part_one_example
    assert_equal 290_521, Day09.part_one(SMALL)
    assert_equal 50_104, Day09.part_one(LOOP)
    assert_equal 1_853_455, Day09.part_one(LARGE)
  end

  def test_part_two_example
    assert_equal 662_985, Day09.part_two(SMALL)
    assert_equal 2_663_193, Day09.part_two(LARGE)
  end

  def test_part_one_input
    assert_equal 7_987_654_246, Day09.part_one(AOC.input(9))
  end

  def test_part_two_input
    assert_equal 8_697_144_750, Day09.part_two(AOC.input(9))
  end
end

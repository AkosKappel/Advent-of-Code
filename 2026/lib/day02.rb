# frozen_string_literal: true

# Day 2: Fulminating Farmland
module Day02
  module_function

  COLORS = 'roygbv'

  # Total distance from a red waypoint, always moving to the next waypoint of the given color.
  def part_one(input)
    travel(colors(input))
  end

  # Total distance when each move uses the remaining color that goes furthest.
  def part_two(input)
    left = colors(input).tally
    position = 0
    order = Array.new(left.values.sum) do
      color = left.keys.max_by { |c| distance(position, c) }
      left.delete(color) if (left[color] -= 1).zero?
      position = color
    end
    travel(order)
  end

  def colors(input) = input.strip.each_char.map { |color| COLORS.index(color) }

  def distance(from, to) = ((to - from - 1) % COLORS.size) + 1

  def travel(order)
    position = 0
    order.sum { |color| distance(position, position = color) }
  end
end

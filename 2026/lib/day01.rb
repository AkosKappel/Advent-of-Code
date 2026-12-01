# frozen_string_literal: true

# Day 1: Dusty Shed
module Day01
  module_function

  # The product of the three IDs that appear most often.
  def part_one(input)
    input.split.map(&:to_i).tally.max_by(3) { |_id, count| count }.map(&:first).reduce(:*)
  end

  def part_two(_input)
    nil
  end
end

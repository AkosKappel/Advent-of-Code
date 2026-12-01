# frozen_string_literal: true

# Day 1: Dusty Shed
module Day01
  module_function

  # The product of the three IDs that appear most often.
  def part_one(input)
    product(counts(input).max_by(3) { |_id, count| count })
  end

  # The product of the three IDs that appear least often.
  def part_two(input)
    product(counts(input).min_by(3) { |_id, count| count })
  end

  def counts(input) = input.split.map(&:to_i).tally

  def product(id_counts) = id_counts.map(&:first).reduce(:*)
end

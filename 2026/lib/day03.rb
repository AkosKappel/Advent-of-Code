# frozen_string_literal: true

# Day 3: Foggy Forest
module Day03
  module_function

  # Number of grid-aligned squares with a tree on every corner.
  def part_one(input)
    squares(input) { |edge| edge.imag.zero? }
  end

  # Number of squares at any rotation with a tree on every corner.
  def part_two(input)
    squares(input) { true }
  end

  # Trees are complex numbers (column + row i). Of a square's four edge vectors (v, vi, -v, -vi) exactly one
  # points right and not up, so counting only that edge from each corner counts every square once.
  def squares(input, &)
    trees = trees(input)
    trees.sum do |corner|
      trees.count do |other|
        edge = other - corner
        next false unless edge.real.positive? && !edge.imag.negative? && yield(edge)

        side = edge * 1i
        trees.include?(corner + side) && trees.include?(other + side)
      end
    end
  end

  def trees(input)
    input.lines.each_with_index.flat_map do |line, row|
      line.chomp.chars.each_index.select { |col| line[col] == '#' }.map { |col| Complex(col, row) }
    end.to_set
  end
end

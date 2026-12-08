# frozen_string_literal: true

# Day 4: Perilous Pier
module Day04
  module_function

  # Total length of the shortest repeating instruction lists that reprint every barcode.
  def part_one(input)
    input.split.sum { |barcode| period(barcode) }
  end

  # Shortest instruction list for the whole document read as one barcode.
  def part_two(input)
    period(input.delete("\n"))
  end

  # A period works when every position it maps together holds at most one known color.
  # Most lengths fail on an early conflict, so checking each length in turn stays fast.
  def period(barcode)
    known = barcode.each_char.with_index.reject { |pair| pair.first == '?' }
    (1..barcode.size).find do |length|
      slots = Array.new(length)
      known.all? { |color, index| (slots[index % length] ||= color) == color }
    end
  end
end

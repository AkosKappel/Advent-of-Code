# frozen_string_literal: true

# Day 11: Sprawling Warehouse
module Day11
  module_function

  ITEM = 2026

  # Location the logistics software reports for item 2026.
  def part_one(input)
    run(program(input), ITEM)
  end

  # Number of location IDs the software maps to item 2026.
  def part_two(input)
    program(input).reverse.reduce([[ITEM, ITEM]]) { |ranges, instruction| instruction.preimage(ranges) }
                  .sum { |low, high| high - low + 1 }
  end

  # The software runs backwards on sorted, disjoint ranges of values [low, high], since following
  # single values back can double them at every condition.
  Instruction = Struct.new(:negate, :value, :comparison, :limit) do
    def apply(acc)
      return acc if comparison && !acc.public_send(comparison, limit)

      negate ? value - acc : acc + value
    end

    def preimage(ranges)
      applied, skipped = condition
      found = ranges.flat_map do |low, high|
        before = negate ? [value - high, value - low] : [low - value, high - value]
        [intersect(before, applied), skipped && intersect([low, high], skipped)]
      end
      Day11.merge(found.compact)
    end

    private

    # Values that run the instruction and values that skip it (nil when it always runs).
    def condition
      case comparison
      when :< then [[-Float::INFINITY, limit - 1], [limit, Float::INFINITY]]
      when :> then [[limit + 1, Float::INFINITY], [-Float::INFINITY, limit]]
      else [[-Float::INFINITY, Float::INFINITY], nil]
      end
    end

    def intersect((low, high), (from, to))
      range = [[low, from].max, [high, to].min]
      range if range[0] <= range[1]
    end
  end

  def merge(ranges)
    ranges.sort_by(&:first).each_with_object([]) do |(low, high), merged|
      if merged.any? && low <= merged[-1][1] + 1
        merged[-1][1] = [merged[-1][1], high].max
      else
        merged << [low, high]
      end
    end
  end

  def run(instructions, acc) = instructions.reduce(acc) { |value, instruction| instruction.apply(value) }

  def program(input)
    input.lines.map do |line|
      match = line.match(/acc = (?:acc \+ (-?\d+)|(-?\d+) - acc)(?: if acc ([<>]) (-?\d+))?/)
      Instruction.new(match[2] ? true : false, Integer(match[1] || match[2]), match[3]&.to_sym, match[4]&.to_i)
    end
  end
end

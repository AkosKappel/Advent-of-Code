# frozen_string_literal: true

# Day 8: Word Pass
module Day08
  module_function

  # The password read from the extended seed.
  def part_one(input)
    password(*parse(input))
  end

  # The password once the start moves 100 trillion letters further along.
  def part_two(input)
    seed, start, length = parse(input)
    password(seed, start + 100_000_000_000_000, length)
  end

  def password(seed, start, length)
    (start...(start + length)).map { |position| letter_at(seed, position) }.join
  end

  # Traces a 1-based position back to the seed. Step n appends letters n through 2n - 1 reversed, and
  # after step n the string is seed.size + n(n + 1) / 2 long, so each position comes from a much
  # earlier one.
  def letter_at(seed, position)
    while position > seed.size
      step = first_step_reaching(position - seed.size)
      offset = position - seed.size - ((step - 1) * step / 2)
      position = (2 * step) - offset
    end
    seed[position - 1]
  end

  # Smallest n with n(n + 1) / 2 >= added.
  def first_step_reaching(added)
    step = (Integer.sqrt((8 * added) + 1) - 1) / 2
    step * (step + 1) / 2 < added ? step + 1 : step
  end

  def parse(input)
    seed, start, length = input.lines.map { |line| line.split(': ').last.strip }
    [seed, Integer(start, 10), Integer(length, 10)]
  end
end

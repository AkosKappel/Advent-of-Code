# frozen_string_literal: true

# Day 5: Rhythmic Factory
module Day05
  module_function

  # Sum of every number the microwave can show after at most three presses.
  def part_one(input)
    reachable(buttons(input), 3).sum
  end

  # Sum of every number a four-digit screen can show after any number of presses.
  def part_two(input)
    reachable(buttons(input), Float::INFINITY, limit: 9999).sum
  end

  # Breadth-first over press counts; a press that would push the value past the limit does nothing.
  def reachable(buttons, presses, limit: Float::INFINITY)
    seen = Set[0]
    frontier = seen
    1.step(presses) do
      frontier = frontier.flat_map { |value| buttons.map { |button| button.call(value) } }
                         .reject { |value| value > limit }.to_set - seen
      break if frontier.empty?

      seen |= frontier
    end
    seen
  end

  def buttons(input)
    input.scan(/\[([^\]]+)\]/).flatten.map { |label| button(label) }
  end

  def button(label)
    case label
    when 'oct' then ->(value) { value.to_s(8).to_i }
    when 'bksp' then ->(value) { value / 10 }
    when /\A\*(\d+)\z/ then factor = ::Regexp.last_match(1).to_i
                            ->(value) { value * factor }
    when %r{\A/(\d+)\z} then divisor = ::Regexp.last_match(1).to_i
                             ->(value) { value / divisor }
    when /\A(\d+)->(\d+)\z/ then from, to = ::Regexp.last_match.captures
                                 ->(value) { value.to_s.gsub(from, to).to_i }
    when /\A\d+\z/ then ->(value) { "#{value.nonzero?}#{label}".to_i }
    else raise ArgumentError, "Unknown button [#{label}]"
    end
  end
end

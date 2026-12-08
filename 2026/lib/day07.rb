# frozen_string_literal: true

# Day 7: Lava Flows
module Day07
  module_function

  # Coordinates of the shovel.
  def part_one(input)
    coordinates(locate(input).fetch('SHOVEL'))
  end

  # Coordinates of the location named X, which only the rules taken together pin down.
  def part_two(input)
    coordinates(locate(input).fetch('X'))
  end

  def coordinates(position) = "#{position.real.to_i},#{position.imag.to_i}"

  # Gauss-Jordan elimination over every rule. Positions are complex numbers with rational parts, so
  # halfway points stay exact. Returns the locations the rules fix to a single point.
  def locate(input)
    pivots = {}
    input.each_line do |line|
      row = equation(line)
      pivots.each { |name, pivot| eliminate(row, name, pivot) }
      next if row.first.empty?

      name, coefficient = row.first.first
      row.first.transform_values! { |value| value / coefficient }
      row[1] /= coefficient
      pivots.each_value { |pivot| eliminate(pivot, name, row) }
      pivots[name] = row
    end
    pivots.select { |_, (terms, _)| terms.size == 1 }.transform_values(&:last)
  end

  # Subtracts the pivot row from row so that name drops out of it.
  def eliminate(row, name, pivot)
    terms, = row
    factor = terms[name] or return
    pivot.first.each { |other, value| terms[other] = terms.fetch(other, 0) - (factor * value) }
    terms.delete_if { |_, value| value.zero? }
    row[1] -= factor * pivot.last
  end

  # Returns [{name => coefficient}, constant] for the rule on one line.
  def equation(line)
    case line.split
    in [name, 'is', 'at', at] then [{ name => 1r }, point(at)]
    in [name, 'is', offset, 'from', base] then [{ name => 1r, base => -1r }, point(offset)]
    in [name, 'is', 'between', one, 'and', other] then [{ name => 2r, one => -1r, other => -1r }, 0]
    end
  end

  def point(text) = Complex(*text.split(',').map { |number| Integer(number, 10) })
end

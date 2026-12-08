# frozen_string_literal: true

# Day 6: Obscured Airfield
module Day06
  module_function

  ANCHORS = { 1 => Complex(47, 30), 2 => Complex(29, 59), 3 => Complex(56, 35) }.freeze

  # ID of the light in the middle of the grid.
  def part_one(input)
    layout = layout(wires(input))
    middle = (Math.sqrt(layout.size).to_i - 1) / 2
    layout.key(Complex(middle, middle))
  end

  # Coordinates of light 2026 once lights 1, 2 and 3 sit on their anchors.
  def part_two(input, anchors: ANCHORS, light: 2026)
    position = orient(layout(wires(input)), anchors)[light]
    "#{position.real},#{position.imag}"
  end

  # Lights as complex numbers (x + yi) on an n by n grid, in some orientation. Measured from corner (0, 0)
  # a light is x + y wires away, and from the corner (n - 1, 0) it is n - 1 - x + y away.
  def layout(wires)
    side = Math.sqrt(wires.size).to_i - 1
    origin = wires.keys.find { |light| wires[light].size == 2 }
    from_origin = distances(wires, origin)
    across = from_origin.keys.find { |light| from_origin[light] == side && wires[light].size == 2 }
    from_across = distances(wires, across)
    wires.keys.to_h do |light|
      y = (from_origin[light] + from_across[light] - side) / 2
      [light, Complex(from_origin[light] - y, y)]
    end
  end

  # Tries each rotation, with and without a flip, shifted so the first anchor lines up.
  def orient(layout, anchors)
    first_light, first_target = anchors.first
    [1, 1i, -1, -1i].product([false, true]).each do |turn, flip|
      place = ->(z) { turn * (flip ? z.conj : z) }
      shift = first_target - place.call(layout[first_light])
      next unless anchors.all? { |light, target| place.call(layout[light]) + shift == target }

      return layout.transform_values { |z| place.call(z) + shift }
    end
    raise ArgumentError, 'No orientation fits the anchors'
  end

  def distances(wires, start)
    distance = { start => 0 }
    queue = [start]
    queue.each do |light|
      wires[light].each do |neighbor|
        next if distance.key?(neighbor)

        distance[neighbor] = distance[light] + 1
        queue << neighbor
      end
    end
    distance
  end

  def wires(input)
    wires = Hash.new { |hash, light| hash[light] = [] }
    input.each_line do |line|
      light, others = line.split('-')
      others.split(',').map(&:to_i).each do |other|
        wires[light.to_i] << other
        wires[other] << light.to_i
      end
    end
    wires
  end
end

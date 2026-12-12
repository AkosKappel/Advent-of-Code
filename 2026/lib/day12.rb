# frozen_string_literal: true

# Day 12: Unfathomable Workshop
module Day12
  module_function

  TOP = 0
  BOTTOM = 1
  LEFT = 2
  RIGHT = 3
  OPPOSITE = [BOTTOM, TOP, RIGHT, LEFT].freeze
  STEP = [[-1, 0], [1, 0], [0, -1], [0, 1]].freeze

  # A room, or a block of rooms after some expansions, reduces to the doors on its outer walls and
  # the distances between them. Door = [side, offset along that side in rooms], ports lists the doors
  # that connect to another door, and dist[i][j] is the distance between ports i and j (nil if none).
  Block = Struct.new(:ports, :dist) do
    def index = @index ||= ports.each_with_index.to_h
  end

  # Fewest steps across the workshop after eight recursive expansions of room T.
  def part_one(input, expansions = 8)
    rooms = parse(input)
    size = rooms.first[1][0].size
    blocks = (0...expansions).reduce(rooms.transform_values { room(it[1]) }) do |inner, level|
      rooms.transform_values { expand(it[0], inner, size**level) }
    end
    grid = rooms.fetch('T')[0]
    sources = grid.each_index.flat_map do |row|
      blocks[grid[row][0]].ports.each_index.filter_map { |i| [row, 0, i] if blocks[grid[row][0]].ports[i][0] == LEFT }
    end
    distances = shortest(grid, blocks, sources)
    distances.filter_map do |(row, col, i), d|
      d if col == grid.size - 1 && blocks[grid[row][col]].ports[i][0] == RIGHT
    end.min
  end

  # The block a recursive diagram makes from blocks of the given width.
  def expand(grid, inner, width)
    size = grid.size
    doors = []
    grid.each_with_index do |line, row|
      line.each_char.with_index do |name, col|
        inner[name].ports.each_with_index do |(side, offset), i|
          outer = { TOP => row.zero? && col, BOTTOM => row == size - 1 && col,
                    LEFT => col.zero? && row, RIGHT => col == size - 1 && row }[side]
          doors << [[side, (outer * width) + offset], [row, col, i]] if outer
        end
      end
    end
    dist = doors.map do |_, node|
      distances = shortest(grid, inner, [node])
      doors.map { distances[it[1]] }
    end
    prune(doors.map(&:first), dist)
  end

  # Drops dead-end doors, which lead nowhere else in the block.
  def prune(doors, dist)
    live = doors.each_index.select { |i| dist[i].each_with_index.any? { |d, j| d && j != i } }
    Block.new(live.map { doors[it] }, live.map { |i| live.map { dist[i][it] } })
  end

  # Distances to door nodes [row, col, port] in a grid of blocks; facing doors are one step apart.
  # Queue-based Bellman-Ford rather than Dijkstra, since Ruby has no heap and the graphs are small.
  def shortest(grid, blocks, sources)
    size = grid.size
    distances = sources.to_h { [it, 0] }
    queue = sources.dup
    until queue.empty?
      node = queue.shift
      row, col, i = node
      block = blocks[grid[row][col]]
      edges = block.dist[i].each_with_index.filter_map { |d, j| [[row, col, j], d] if d && j != i }
      side, offset = block.ports[i]
      across_row = row + STEP[side][0]
      across_col = col + STEP[side][1]
      if across_row.between?(0, size - 1) && across_col.between?(0, size - 1)
        j = blocks[grid[across_row][across_col]].index[[OPPOSITE[side], offset]]
        edges << [[across_row, across_col, j], 1] if j
      end
      edges.each do |target, d|
        next if distances[target] && distances[target] <= distances[node] + d

        distances[target] = distances[node] + d
        queue << target
      end
    end
    distances
  end

  # A mundane room as a block one room wide, with a door in the middle of each wall.
  def room(map)
    size = map.size
    middle = size / 2
    cells = [[0, middle], [size - 1, middle], [middle, 0], [middle, size - 1]]
    dist = cells.map do |start|
      distances = { start => 0 }
      queue = [start]
      queue.each do |r, c|
        STEP.each do |dy, dx|
          cell = [r + dy, c + dx]
          next unless cell.all? { it.between?(0, size - 1) } && map[cell[0]][cell[1]] == '.' && !distances.key?(cell)

          distances[cell] = distances[[r, c]] + 1
          queue << cell
        end
      end
      cells.map { distances[it] }
    end
    prune([TOP, BOTTOM, LEFT, RIGHT].map { [it, 0] }, dist)
  end

  # Room name => [recursive diagram, mundane diagram].
  def parse(input)
    input.scan(/Room "(.)":\n\n((?:.+\n)+)\n((?:.+\n?)+)/).to_h do |name, recursive, mundane|
      [name, [recursive.split, mundane.split]]
    end
  end
end

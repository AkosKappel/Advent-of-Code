# frozen_string_literal: true

# Day 10: Icy Expanse
module Day10
  module_function

  # Product over the regions of the fewest moves that put every robot in its own shelter.
  def part_one(input)
    regions(input).map { |grid| fewest_moves(grid) }.reduce(:*)
  end

  # Product over the regions of the fewest broadcast instructions that leave every robot in a shelter.
  def part_two(input)
    regions(input).map { |grid| fewest_broadcasts(grid) }.reduce(:*)
  end

  # Every robot is sealed in its own compartment with one shelter, so robots never meet and a state
  # is just the tuple of their positions. A* over those tuples, guided by the exact answer for every
  # small group of robots on its own (a pattern database): the whole group needs at least as many
  # instructions as any part of it.
  def fewest_broadcasts(grid, group_size: 3)
    robots = Robot.all(grid)
    groups = (0...robots.size).to_a.combination([group_size, robots.size].min).map { |ids| Group.new(robots, ids) }
    estimate = ->(state) { groups.map { |group| group.distance(state) }.max }
    a_star(robots, estimate)
  end

  # The estimate is consistent, so the first time the goal leaves the queue its cost is the minimum.
  def a_star(robots, estimate)
    start = Array.new(robots.size, 0)
    goal = robots.map(&:shelter)
    cost = { start => 0 }
    queue = Hash.new { |hash, key| hash[key] = [] } # buckets by cost plus estimate
    queue[estimate[start]] << start
    bound = 0
    loop do
      bound += 1 while queue[bound].empty?
      state = queue[bound].pop
      steps = cost[state]
      next if steps + estimate[state] < bound # queued again later with a lower cost
      return steps if state == goal

      4.times do |direction|
        moved = state.each_with_index.map { |cell, robot| robots[robot].moves[direction][cell] }
        next if cost.fetch(moved, Float::INFINITY) <= steps + 1

        remaining = estimate[moved] or next # the shelters are out of reach for this group
        cost[moved] = steps + 1
        queue[steps + 1 + remaining] << moved
      end
    end
  end

  # A robot's compartment as a small automaton: cells numbered from 0 (its start), what each of the
  # four instructions does to each cell, and which cell is the shelter.
  Robot = Struct.new(:moves, :shelter) do
    def self.all(grid)
      Day10.cells(grid, '@').map do |start|
        cells = Day10.distances_from(grid, start).keys
        index = cells.each_with_index.to_h
        moves = [[-1, 0], [1, 0], [0, -1], [0, 1]].map do |dr, dc|
          cells.map { |r, c| index.fetch([r + dr, c + dc], index[[r, c]]) }
        end
        new(moves, cells.index { |r, c| grid[r][c] == 'S' })
      end
    end

    def size = moves[0].size

    # For each instruction and cell, the cells that instruction moves here.
    def sources
      @sources ||= moves.map do |move|
        move.each_with_index.with_object(Array.new(move.size) { [] }) { |(to, from), list| list[to] << from }
      end
    end
  end

  # Exact instructions left for a few robots on their own, for every tuple of their positions, found
  # by a breadth-first search backwards from the shelters.
  class Group
    def initialize(robots, ids)
      @ids = ids
      @robots = ids.map { |id| robots[id] }
      @distances = Array.new(@robots.map(&:size).reduce(:*))
      search
    end

    def distance(state) = @distances[key(@ids.map { |id| state[id] })]

    private

    def search
      frontier = [@robots.map(&:shelter)]
      @distances[key(frontier[0])] = 0
      steps = 0
      until frontier.empty?
        steps += 1
        frontier = frontier.flat_map { |cells| earlier(cells) }.select do |cells|
          @distances[key(cells)].nil? && (@distances[key(cells)] = steps)
        end
      end
    end

    def earlier(cells)
      (0...4).flat_map do |direction|
        options = cells.each_with_index.map { |cell, i| @robots[i].sources[direction][cell] }
        options[0].product(*options[1..])
      end
    end

    def key(cells) = cells.each_with_index.reduce(0) { |sum, (cell, i)| (sum * @robots[i].size) + cell }
  end

  # Cheapest assignment of robots to shelters by walking distance. Robots never have to block each
  # other: moving them in the right order lets each one take its shortest path.
  def fewest_moves(grid)
    robots = cells(grid, '@')
    shelters = cells(grid, 'S')
    distances = robots.map { |robot| distances_from(grid, robot).values_at(*shelters) }
    # best[taken] is the cheapest way to send the first taken.count robots to the shelters in taken.
    best = { 0 => 0 }
    distances.each do |row|
      best = best.each_with_object({}) do |(taken, cost), next_best|
        row.each_with_index do |distance, shelter|
          next if distance.nil? || taken[shelter] == 1

          key = taken | (1 << shelter)
          next_best[key] = [next_best[key], cost + distance].compact.min
        end
      end
    end
    best.values.min
  end

  def distances_from(grid, start)
    distances = { start => 0 }
    queue = [start]
    queue.each do |r, c|
      [[r - 1, c], [r + 1, c], [r, c - 1], [r, c + 1]].each do |next_cell|
        next if grid[next_cell[0]][next_cell[1]] == '#' || distances.key?(next_cell)

        distances[next_cell] = distances[[r, c]] + 1
        queue << next_cell
      end
    end
    distances
  end

  def cells(grid, tile)
    grid.each_with_index.flat_map { |row, r| (0...row.size).select { |c| row[c] == tile }.map { |c| [r, c] } }
  end

  def regions(input) = input.split(/\n\s*\n/).map { |region| region.lines.map(&:chomp) }
end

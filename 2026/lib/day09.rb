# frozen_string_literal: true

# Day 9: Peaceful Parlor
module Day09
  module_function

  PRINT_TIMES = { '|' => 2, '-' => 3, 'F' => 5, '7' => 7, 'L' => 11, 'J' => 13 }.freeze

  # Total print time of every trace that is intact or can be deduced.
  def part_one(input)
    print_time(repair(parse(input)))
  end

  # Total print time once every damaged trace is part of a single closed loop.
  def part_two(input)
    print_time(repair(parse(input), single_loop: true))
  end

  def repair(grid, single_loop: false)
    board = Board.new(grid, single_loop:)
    board.propagate or raise 'the intact traces contradict each other'
    (single_loop ? board.solve : board)&.to_grid or raise 'no single loop fits the board'
  end

  def print_time(grid)
    grid.each_with_index.sum do |row, r|
      row.each_char.with_index.sum { |tile, c| PRINT_TIMES.fetch(tile, 0) * (1 + r + (1000 * c)) }
    end
  end

  def parse(input) = input.lines.map(&:chomp).reject(&:empty?)

  # Every link between two neighbouring tiles is on, off or unknown (nil). A trace has exactly two
  # links on, so a tile with two links on turns the rest off and one with two links off turns the
  # rest on. With single_loop, a link that would close a loop before it covers every tile is off.
  class Board
    UP = 0
    DOWN = 1
    LEFT = 2
    RIGHT = 3
    SHAPES = { '|' => [UP, DOWN], '-' => [LEFT, RIGHT], 'F' => [DOWN, RIGHT],
               '7' => [DOWN, LEFT], 'L' => [UP, RIGHT], 'J' => [UP, LEFT] }.freeze

    def initialize(grid, single_loop:)
      @grid = grid
      @width = grid[0].size
      @single_loop = single_loop
      cells = grid.size * @width
      @none = 2 * cells # stands for the links off the board edge, which are always off
      @links = Array.new(@none + 1)
      @links[@none] = false
      @sides = Array.new(cells) { |cell| sides_of(cell, grid.size) }
      @blocked = grid.join.each_char.map { |tile| tile == '#' }
      @ends = Array.new(cells) { |cell| cell } # the far end of the path a path end belongs to
      @loop_size = grid.join.count('^#')
      @links_on = 0
      @queue = []
      seed
    end

    def initialize_copy(source)
      super
      @links = source.links.dup
      @ends = source.ends.dup
      @queue = []
    end

    # Applies the rules until nothing changes. Nil on a contradiction.
    def propagate
      while (cell = @queue.pop)
        next if @blocked[cell]

        links = @sides[cell].map { |link| @links[link] }
        on = links.count(true)
        off = links.count(false)
        return nil if on > 2 || off > 2
        next unless links.include?(nil)

        fill = on == 2 ? false : (true if off == 2)
        next if fill.nil?
        return nil unless @sides[cell].all? { |link| !@links[link].nil? || set(link, fill) }
      end
      self
    end

    # Guesses a link at a tile with one link on, propagates, and backtracks on a contradiction.
    def solve
      link = next_guess
      return self if link.nil?

      [true, false].each do |value|
        guess = dup
        result = guess.set(link, value) && guess.propagate && guess.solve
        return result if result
      end
      nil
    end

    def to_grid
      @grid.each_with_index.map do |row, r|
        row.each_char.with_index.map do |tile, c|
          sides = @sides[(r * @width) + c]
          next tile unless tile == '.' && sides.none? { |link| @links[link].nil? }

          SHAPES.key((0..3).select { |side| @links[sides[side]] }) || tile
        end.join
      end
    end

    def set(link, value)
      return @links[link] == value unless @links[link].nil?

      @links[link] = value
      from, to = cells_of(link)
      @queue << from << to
      value && @single_loop ? join(from, to) : true
    end

    protected

    attr_reader :links, :ends

    private

    def seed
      @grid.join.each_char.with_index do |tile, cell|
        @sides[cell].each { |link| set(link, false) } if tile == '#'
        SHAPES.fetch(tile, []).each { |side| set(@sides[cell][side], true) }
        @queue << cell
      end
    end

    # Joins the paths ending at from and to. Closing a path into a loop is only allowed with every tile
    # in it, and the link that would close the new path too early is off.
    def join(from, to)
      @links_on += 1
      first = @ends[from]
      last = @ends[to]
      return @links_on == @loop_size if first == to

      @ends[first] = last
      @ends[last] = first
      closing = link_between(first, last)
      closing.nil? || !@links[closing].nil? || @links_on + 1 == @loop_size || set(closing, false)
    end

    def next_guess
      @sides.each_with_index do |sides, cell|
        next if @blocked[cell]

        links = sides.map { |link| @links[link] }
        return sides[links.index(nil)] if links.count(true) == 1 && links.include?(nil)
      end
      @sides.flatten.find { |link| @links[link].nil? }
    end

    def sides_of(cell, height)
      r, c = cell.divmod(@width)
      [r.positive? ? down_link(cell - @width) : @none, r < height - 1 ? down_link(cell) : @none,
       c.positive? ? cell - 1 : @none, c < @width - 1 ? cell : @none]
    end

    def down_link(cell) = (@none / 2) + cell

    def cells_of(link)
      link < @none / 2 ? [link, link + 1] : [link - (@none / 2), link - (@none / 2) + @width]
    end

    def link_between(from, to)
      from, to = to, from if to < from
      if to == from + 1 && to % @width != 0 then from
      elsif to == from + @width then down_link(from)
      end
    end
  end
end

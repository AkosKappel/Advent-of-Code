# frozen_string_literal: true

# Shared runner. A day is a module like Day05 in lib/day05.rb with part_one and
# part_two methods that take the input text; a part that returns nil is unsolved.
module AOC
  ROOT = File.expand_path('..', __dir__)

  module_function

  def input(day)
    path = File.join(ROOT, format('data/inputs/%02d.txt', day))
    abort "could not read #{path} (run `rake download DAY=#{day}`)" unless File.exist?(path)
    File.read(path)
  end

  # Runs every part the day defines and prints its answer and how long it took.
  def run(day)
    require_relative format('day%02d', day)
    solution = Object.const_get(format('Day%02d', day))
    text = input(day)
    %i[part_one part_two].each.with_index(1) do |part, number|
      next unless solution.respond_to?(part)

      start = Process.clock_gettime(Process::CLOCK_MONOTONIC)
      answer = solution.public_send(part, text)
      ms = (Process.clock_gettime(Process::CLOCK_MONOTONIC) - start) * 1000
      puts answer.nil? ? "Part #{number}: unsolved" : "Part #{number}: #{answer} (#{ms.round(3)} ms)"
    end
  end
end

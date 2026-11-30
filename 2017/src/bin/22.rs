advent_of_code::solution!(22);

use std::collections::HashMap;

const CLEAN: u8 = 0;
const INFECTED: u8 = 2;

/// Runs the carrier and counts the bursts that infect a node. Node states go
/// clean, weakened, infected, flagged, then back to clean; `advance` is how
/// many states a burst moves a node on (2 skips weakened and flagged).
fn infections(input: &str, bursts: usize, advance: u8) -> u64 {
    let size = input.lines().count() as i32;
    let mut nodes: HashMap<(i32, i32), u8> = HashMap::new();
    for (row, line) in input.lines().enumerate() {
        for (col, c) in line.bytes().enumerate() {
            if c == b'#' {
                nodes.insert((row as i32, col as i32), INFECTED);
            }
        }
    }
    let (mut row, mut col) = (size / 2, size / 2);
    // Directions in clockwise order, starting up.
    let directions = [(-1, 0), (0, 1), (1, 0), (0, -1)];
    let mut facing = 0;
    let mut infected = 0;
    for _ in 0..bursts {
        let node = nodes.entry((row, col)).or_insert(CLEAN);
        // Clean turns left, weakened goes straight, infected turns right and
        // flagged reverses: that is `state + 3` right turns.
        facing = (facing + usize::from(*node) + 3) % 4;
        *node = (*node + advance) % 4;
        if *node == INFECTED {
            infected += 1;
        }
        row += directions[facing].0;
        col += directions[facing].1;
    }
    infected
}

pub fn part_one(input: &str) -> Option<u64> {
    Some(infections(input, 10_000, 2))
}

pub fn part_two(input: &str) -> Option<u64> {
    Some(infections(input, 10_000_000, 1))
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        let input = read_file("examples", DAY);
        assert_eq!(infections(&input, 7, 2), 5);
        assert_eq!(infections(&input, 70, 2), 41);
        assert_eq!(part_one(&input), Some(5587));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(5369));
    }

    #[test]
    fn part_two_example() {
        let input = read_file("examples", DAY);
        assert_eq!(infections(&input, 100, 1), 26);
        assert_eq!(part_two(&input), Some(2511944));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(2510774));
    }
}

advent_of_code::solution!(17);

pub fn part_one(input: &str) -> Option<u64> {
    let steps: usize = input.trim().parse().ok()?;
    let mut buffer = vec![0];
    let mut position = 0;
    for value in 1..=2017 {
        position = (position + steps) % buffer.len() + 1;
        buffer.insert(position, value);
    }
    buffer.get((position + 1) % buffer.len()).copied()
}

/// The value after 0 once `inserts` values are in. 0 never moves from index 0,
/// so only insertions at index 1 matter and the buffer itself is not needed.
fn after_zero(steps: usize, inserts: usize) -> u64 {
    let mut position = 0;
    let mut after = 0;
    for len in 1..=inserts {
        position = (position + steps) % len + 1;
        if position == 1 {
            after = len as u64;
        }
    }
    after
}

pub fn part_two(input: &str) -> Option<u64> {
    Some(after_zero(input.trim().parse().ok()?, 50_000_000))
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one("3"), Some(638));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(1306));
    }

    #[test]
    fn part_two_example() {
        // The puzzle gives no example, so these follow part 1's walkthrough.
        assert_eq!(after_zero(3, 4), 2);
        assert_eq!(after_zero(3, 9), 9);
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(20430489));
    }
}

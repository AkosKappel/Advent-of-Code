advent_of_code::solution!(15);

use std::iter::successors;

fn starts(input: &str) -> Option<(u64, u64)> {
    let mut values = input
        .lines()
        .map(|line| line.rsplit(' ').next()?.parse().ok());
    Some((values.next()??, values.next()??))
}

/// The values a generator produces, keeping only multiples of `multiple`.
fn generator(start: u64, factor: u64, multiple: u64) -> impl Iterator<Item = u64> {
    successors(Some(start), move |&value| {
        Some(value * factor % 2_147_483_647)
    })
    .skip(1)
    .filter(move |value| value.is_multiple_of(multiple))
}

/// Counts the pairs, out of the first `pairs`, whose lowest 16 bits match.
fn judge(input: &str, pairs: usize, multiples: (u64, u64)) -> Option<u64> {
    let (a, b) = starts(input)?;
    let a = generator(a, 16807, multiples.0);
    let b = generator(b, 48271, multiples.1);
    let matches = a
        .zip(b)
        .take(pairs)
        .filter(|(a, b)| a & 0xffff == b & 0xffff)
        .count();
    Some(matches as u64)
}

pub fn part_one(input: &str) -> Option<u64> {
    judge(input, 40_000_000, (1, 1))
}

pub fn part_two(input: &str) -> Option<u64> {
    judge(input, 5_000_000, (4, 8))
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(judge(&read_file("examples", DAY), 5, (1, 1)), Some(1));
        assert_eq!(part_one(&read_file("examples", DAY)), Some(588));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(594));
    }

    #[test]
    fn part_two_example() {
        // The first match comes at pair 1056.
        assert_eq!(judge(&read_file("examples", DAY), 1055, (4, 8)), Some(0));
        assert_eq!(judge(&read_file("examples", DAY), 1056, (4, 8)), Some(1));
        assert_eq!(part_two(&read_file("examples", DAY)), Some(309));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(328));
    }
}

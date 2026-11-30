advent_of_code::solution!(4);

use std::collections::HashSet;

/// Counts the passphrases in which no two words share the same `key`.
fn count_valid<'a, K: Eq + std::hash::Hash>(
    input: &'a str,
    key: impl Fn(&'a str) -> K,
) -> Option<u64> {
    let valid = input.lines().filter(|line| {
        let mut seen = HashSet::new();
        line.split_whitespace().all(|word| seen.insert(key(word)))
    });
    Some(valid.count() as u64)
}

pub fn part_one(input: &str) -> Option<u64> {
    count_valid(input, |word| word)
}

pub fn part_two(input: &str) -> Option<u64> {
    // Anagrams have the same letters once sorted.
    count_valid(input, |word| {
        let mut letters: Vec<char> = word.chars().collect();
        letters.sort_unstable();
        letters
    })
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one("aa bb cc dd ee"), Some(1));
        assert_eq!(part_one("aa bb cc dd aa"), Some(0));
        assert_eq!(part_one("aa bb cc dd aaa"), Some(1));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(466));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two("abcde fghij"), Some(1));
        assert_eq!(part_two("abcde xyz ecdab"), Some(0));
        assert_eq!(part_two("a ab abc abd abf abj"), Some(1));
        assert_eq!(part_two("iiii oiii ooii oooi oooo"), Some(1));
        assert_eq!(part_two("oiii ioii iioi iiio"), Some(0));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(251));
    }
}

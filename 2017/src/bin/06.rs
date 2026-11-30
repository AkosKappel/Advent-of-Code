advent_of_code::solution!(6);

use std::cmp::Reverse;
use std::collections::HashMap;

/// Redistributes until a configuration repeats. Returns the number of cycles
/// done by then and the length of the loop that was found.
fn reallocate(input: &str) -> Option<(u64, u64)> {
    let mut banks: Vec<u64> = input
        .split_whitespace()
        .map(|n| n.parse().ok())
        .collect::<Option<_>>()?;
    let mut seen = HashMap::new();
    for cycle in 0.. {
        if let Some(first) = seen.insert(banks.clone(), cycle) {
            return Some((cycle, cycle - first));
        }
        // Reverse the index so ties go to the lowest-numbered bank.
        let (start, &blocks) = banks
            .iter()
            .enumerate()
            .max_by_key(|&(i, &blocks)| (blocks, Reverse(i)))?;
        banks[start] = 0;
        for i in 1..=blocks as usize {
            let len = banks.len();
            banks[(start + i) % len] += 1;
        }
    }
    unreachable!("the cycle counter is unbounded")
}

pub fn part_one(input: &str) -> Option<u64> {
    reallocate(input).map(|(cycles, _)| cycles)
}

pub fn part_two(input: &str) -> Option<u64> {
    reallocate(input).map(|(_, loop_len)| loop_len)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one(&read_file("examples", DAY)), Some(5));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(5042));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two(&read_file("examples", DAY)), Some(4));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(1086));
    }
}

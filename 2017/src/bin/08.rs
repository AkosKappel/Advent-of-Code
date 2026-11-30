advent_of_code::solution!(8);

use std::collections::HashMap;

/// Runs the instructions and returns the largest register value at the end
/// and the largest value any register held along the way.
fn run(input: &str) -> Option<(i64, i64)> {
    let mut registers: HashMap<&str, i64> = HashMap::new();
    let mut highest = 0;
    for line in input.lines() {
        let [target, op, amount, "if", reg, cmp, value] =
            line.split_whitespace().collect::<Vec<_>>()[..]
        else {
            return None;
        };
        let (amount, value): (i64, i64) = (amount.parse().ok()?, value.parse().ok()?);
        let current = *registers.entry(reg).or_insert(0);
        let holds = match cmp {
            "<" => current < value,
            "<=" => current <= value,
            ">" => current > value,
            ">=" => current >= value,
            "==" => current == value,
            "!=" => current != value,
            _ => return None,
        };
        if holds {
            let delta = match op {
                "inc" => amount,
                "dec" => -amount,
                _ => return None,
            };
            let register = registers.entry(target).or_insert(0);
            *register += delta;
            highest = highest.max(*register);
        }
    }
    Some((registers.into_values().max()?, highest))
}

pub fn part_one(input: &str) -> Option<i64> {
    run(input).map(|(last, _)| last)
}

pub fn part_two(input: &str) -> Option<i64> {
    run(input).map(|(_, highest)| highest)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one(&read_file("examples", DAY)), Some(1));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(4066));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two(&read_file("examples", DAY)), Some(10));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(4829));
    }
}

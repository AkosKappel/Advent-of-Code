advent_of_code::solution!(5);

/// Follows the jumps until one leaves the list, changing each offset with
/// `update` after using it, and returns the number of steps taken.
fn escape(input: &str, update: impl Fn(i64) -> i64) -> Option<u64> {
    let mut offsets: Vec<i64> = input
        .lines()
        .map(|line| line.trim().parse().ok())
        .collect::<Option<_>>()?;
    let mut position = 0;
    let mut steps = 0;
    while let Some(offset) = offsets.get_mut(position) {
        let jump = *offset;
        *offset = update(jump);
        steps += 1;
        // A jump below zero fails the conversion, which also means escaping.
        match usize::try_from(position as i64 + jump) {
            Ok(next) => position = next,
            Err(_) => break,
        }
    }
    Some(steps)
}

pub fn part_one(input: &str) -> Option<u64> {
    escape(input, |offset| offset + 1)
}

pub fn part_two(input: &str) -> Option<u64> {
    escape(
        input,
        |offset| if offset >= 3 { offset - 1 } else { offset + 1 },
    )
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
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(388611));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two(&read_file("examples", DAY)), Some(10));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(27763113));
    }
}

advent_of_code::solution!(1);

pub fn part_one(input: &str) -> Option<u64> {
    let digits: Vec<u64> = input
        .trim()
        .chars()
        .map(|c| c.to_digit(10).map(u64::from))
        .collect::<Option<_>>()?;
    // The list is circular, so the last digit is compared with the first.
    let next = digits.iter().cycle().skip(1);
    Some(
        digits
            .iter()
            .zip(next)
            .filter(|(a, b)| a == b)
            .map(|(a, _)| a)
            .sum(),
    )
}

pub fn part_two(_input: &str) -> Option<u64> {
    None
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one("1122"), Some(3));
        assert_eq!(part_one("1111"), Some(4));
        assert_eq!(part_one("1234"), Some(0));
        assert_eq!(part_one("91212129"), Some(9));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(1097));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two(&read_file("examples", DAY)), None);
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), None);
    }
}

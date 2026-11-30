advent_of_code::solution!(1);

/// Sums the digits that match the digit `offset` steps ahead in the circular list.
fn captcha(input: &str, offset: impl Fn(usize) -> usize) -> Option<u64> {
    let digits: Vec<u64> = input
        .trim()
        .chars()
        .map(|c| c.to_digit(10).map(u64::from))
        .collect::<Option<_>>()?;
    let ahead = digits.iter().cycle().skip(offset(digits.len()));
    Some(
        digits
            .iter()
            .zip(ahead)
            .filter(|(a, b)| a == b)
            .map(|(a, _)| a)
            .sum(),
    )
}

pub fn part_one(input: &str) -> Option<u64> {
    captcha(input, |_| 1)
}

pub fn part_two(input: &str) -> Option<u64> {
    captcha(input, |len| len / 2)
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
        assert_eq!(part_two("1212"), Some(6));
        assert_eq!(part_two("1221"), Some(0));
        assert_eq!(part_two("123425"), Some(4));
        assert_eq!(part_two("123123"), Some(12));
        assert_eq!(part_two("12131415"), Some(4));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(1188));
    }
}

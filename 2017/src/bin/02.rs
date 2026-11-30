advent_of_code::solution!(2);

fn rows(input: &str) -> impl Iterator<Item = Vec<u64>> + '_ {
    input.lines().map(|line| {
        line.split_whitespace()
            .map(|n| n.parse().expect("cells are numbers"))
            .collect()
    })
}

pub fn part_one(input: &str) -> Option<u64> {
    rows(input)
        .map(|row| Some(row.iter().max()? - row.iter().min()?))
        .sum()
}

pub fn part_two(input: &str) -> Option<u64> {
    rows(input)
        .map(|row| {
            row.iter()
                .find_map(|&a| row.iter().find(|&&b| a != b && a % b == 0).map(|b| a / b))
        })
        .sum()
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one("5 1 9 5\n7 5 3\n2 4 6 8"), Some(18));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(36766));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two("5 9 2 8\n9 4 7 3\n3 8 6 5"), Some(9));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(261));
    }
}

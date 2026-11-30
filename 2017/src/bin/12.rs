advent_of_code::solution!(12);

/// Splits the programs into connected groups and returns each program's group.
/// Programs are listed in ID order, so line `i` holds the pipes of program `i`.
fn groups(input: &str) -> Option<Vec<usize>> {
    let pipes: Vec<Vec<usize>> = input
        .lines()
        .map(|line| {
            let (_, to) = line.split_once(" <-> ")?;
            to.split(", ").map(|id| id.parse().ok()).collect()
        })
        .collect::<Option<_>>()?;
    let mut group = vec![usize::MAX; pipes.len()];
    let mut count = 0;
    for start in 0..pipes.len() {
        if group[start] != usize::MAX {
            continue;
        }
        let mut stack = vec![start];
        while let Some(program) = stack.pop() {
            if group[program] == usize::MAX {
                group[program] = count;
                stack.extend(&pipes[program]);
            }
        }
        count += 1;
    }
    Some(group)
}

pub fn part_one(input: &str) -> Option<u64> {
    let group = groups(input)?;
    Some(group.iter().filter(|&&g| g == group[0]).count() as u64)
}

pub fn part_two(input: &str) -> Option<u64> {
    // Groups are numbered from 0 in order, so the highest number gives the count.
    groups(input)?.into_iter().max().map(|g| g as u64 + 1)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one(&read_file("examples", DAY)), Some(6));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(134));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two(&read_file("examples", DAY)), Some(2));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(193));
    }
}

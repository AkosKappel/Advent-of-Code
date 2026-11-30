advent_of_code::solution!(9);

/// Reads the stream once and returns the total group score and the number of
/// characters inside garbage that were not canceled.
fn process(input: &str) -> (u64, u64) {
    let (mut depth, mut score, mut garbage) = (0, 0, 0);
    let mut in_garbage = false;
    let mut chars = input.trim().chars();
    while let Some(c) = chars.next() {
        match (in_garbage, c) {
            (true, '!') => {
                chars.next();
            }
            (true, '>') => in_garbage = false,
            (true, _) => garbage += 1,
            (false, '<') => in_garbage = true,
            (false, '{') => {
                depth += 1;
                score += depth;
            }
            (false, '}') => depth -= 1,
            _ => {}
        }
    }
    (score, garbage)
}

pub fn part_one(input: &str) -> Option<u64> {
    Some(process(input).0)
}

pub fn part_two(input: &str) -> Option<u64> {
    Some(process(input).1)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one("{}"), Some(1));
        assert_eq!(part_one("{{{}}}"), Some(6));
        assert_eq!(part_one("{{},{}}"), Some(5));
        assert_eq!(part_one("{{{},{},{{}}}}"), Some(16));
        assert_eq!(part_one("{<a>,<a>,<a>,<a>}"), Some(1));
        assert_eq!(part_one("{{<ab>},{<ab>},{<ab>},{<ab>}}"), Some(9));
        assert_eq!(part_one("{{<!!>},{<!!>},{<!!>},{<!!>}}"), Some(9));
        assert_eq!(part_one("{{<a!>},{<a!>},{<a!>},{<ab>}}"), Some(3));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(7616));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two("<>"), Some(0));
        assert_eq!(part_two("<random characters>"), Some(17));
        assert_eq!(part_two("<<<<>"), Some(3));
        assert_eq!(part_two("<{!>}>"), Some(2));
        assert_eq!(part_two("<!!>"), Some(0));
        assert_eq!(part_two("<!!!>>"), Some(0));
        assert_eq!(part_two(r#"<{o"i!a,<{i<a>"#), Some(10));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(3838));
    }
}

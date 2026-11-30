advent_of_code::solution!(13);

/// Parses `depth: range` lines.
fn layers(input: &str) -> Option<Vec<(u64, u64)>> {
    input
        .lines()
        .map(|line| {
            let (depth, range) = line.split_once(": ")?;
            Some((depth.parse().ok()?, range.parse().ok()?))
        })
        .collect()
}

/// A scanner is back at the top every `2 * (range - 1)` picoseconds, and the
/// packet reaches layer `depth` at picosecond `delay + depth`.
fn caught(delay: u64, depth: u64, range: u64) -> bool {
    (delay + depth).is_multiple_of(2 * (range - 1))
}

pub fn part_one(input: &str) -> Option<u64> {
    let severity = layers(input)?
        .into_iter()
        .filter(|&(depth, range)| caught(0, depth, range))
        .map(|(depth, range)| depth * range)
        .sum();
    Some(severity)
}

pub fn part_two(input: &str) -> Option<u64> {
    let layers = layers(input)?;
    // Tries every delay in turn, which takes a few million checks here.
    // Sieving out each scanner's period would scale better for larger inputs.
    (0..).find(|&delay| {
        layers
            .iter()
            .all(|&(depth, range)| !caught(delay, depth, range))
    })
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one(&read_file("examples", DAY)), Some(24));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(3184));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two(&read_file("examples", DAY)), Some(10));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(3878062));
    }
}

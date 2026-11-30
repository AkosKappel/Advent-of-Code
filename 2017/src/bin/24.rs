advent_of_code::solution!(24);

fn components(input: &str) -> Option<Vec<(u64, u64)>> {
    input
        .lines()
        .map(|line| {
            let (a, b) = line.split_once('/')?;
            Some((a.parse().ok()?, b.parse().ok()?))
        })
        .collect()
}

/// Extends the bridge from `port` with every unused matching component and
/// returns the best `(length, strength)` found, comparing them by `key`.
fn best<K: Ord>(
    components: &[(u64, u64)],
    used: &mut [bool],
    port: u64,
    key: &impl Fn((u64, u64)) -> K,
) -> (u64, u64) {
    let mut top = (0, 0);
    for i in 0..components.len() {
        let (a, b) = components[i];
        if used[i] || (a != port && b != port) {
            continue;
        }
        used[i] = true;
        let other = if a == port { b } else { a };
        let (length, strength) = best(components, used, other, key);
        used[i] = false;
        let bridge = (length + 1, strength + a + b);
        if key(bridge) > key(top) {
            top = bridge;
        }
    }
    top
}

pub fn part_one(input: &str) -> Option<u64> {
    let components = components(input)?;
    let mut used = vec![false; components.len()];
    Some(best(&components, &mut used, 0, &|(_, strength)| strength).1)
}

pub fn part_two(input: &str) -> Option<u64> {
    let components = components(input)?;
    let mut used = vec![false; components.len()];
    // Tuples compare by length first, then by strength.
    Some(best(&components, &mut used, 0, &|bridge| bridge).1)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one(&read_file("examples", DAY)), Some(31));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(1695));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two(&read_file("examples", DAY)), Some(19));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(1673));
    }
}

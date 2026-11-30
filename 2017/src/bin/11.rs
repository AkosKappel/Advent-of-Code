advent_of_code::solution!(11);

/// Walks the path in axial hex coordinates and returns the final distance
/// from the start and the furthest distance reached along the way.
fn walk(input: &str) -> Option<(u64, u64)> {
    let (mut q, mut r) = (0i64, 0i64);
    let mut furthest = 0;
    for step in input.trim().split(',') {
        let (dq, dr) = match step {
            "n" => (0, -1),
            "s" => (0, 1),
            "ne" => (1, -1),
            "sw" => (-1, 1),
            "se" => (1, 0),
            "nw" => (-1, 0),
            _ => return None,
        };
        q += dq;
        r += dr;
        furthest = furthest.max(distance(q, r));
    }
    Some((distance(q, r), furthest))
}

fn distance(q: i64, r: i64) -> u64 {
    (q.unsigned_abs() + r.unsigned_abs() + (q + r).unsigned_abs()) / 2
}

pub fn part_one(input: &str) -> Option<u64> {
    walk(input).map(|(last, _)| last)
}

pub fn part_two(input: &str) -> Option<u64> {
    walk(input).map(|(_, furthest)| furthest)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one("ne,ne,ne"), Some(3));
        assert_eq!(part_one("ne,ne,sw,sw"), Some(0));
        assert_eq!(part_one("ne,ne,s,s"), Some(2));
        assert_eq!(part_one("se,sw,se,sw,sw"), Some(3));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(761));
    }

    #[test]
    fn part_two_example() {
        // The puzzle gives no examples, so these reuse part 1's paths.
        assert_eq!(part_two("ne,ne,ne"), Some(3));
        assert_eq!(part_two("ne,ne,sw,sw"), Some(2));
        assert_eq!(part_two("se,sw,se,sw,sw"), Some(3));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(1542));
    }
}

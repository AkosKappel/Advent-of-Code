advent_of_code::solution!(3);

use std::collections::HashMap;
use std::iter::{once, repeat_n};

/// Grid positions in the order the spiral allocates them, starting at square 1.
/// The spiral walks right, up, left and down, and the side length grows
/// by one after every second turn: 1, 1, 2, 2, 3, 3, ...
fn spiral() -> impl Iterator<Item = (i64, i64)> {
    let directions = [(1, 0), (0, 1), (-1, 0), (0, -1)].into_iter().cycle();
    let moves = (1..)
        .flat_map(|len| [len, len])
        .zip(directions)
        .flat_map(|(len, dir)| repeat_n(dir, len));
    once((0, 0)).chain(moves.scan((0, 0), |(x, y), (dx, dy)| {
        *x += dx;
        *y += dy;
        Some((*x, *y))
    }))
}

pub fn part_one(input: &str) -> Option<u64> {
    let square: usize = input.trim().parse().ok()?;
    let (x, y) = spiral().nth(square.checked_sub(1)?)?;
    Some(x.unsigned_abs() + y.unsigned_abs())
}

pub fn part_two(input: &str) -> Option<u64> {
    let target: u64 = input.trim().parse().ok()?;
    let mut values = HashMap::from([((0, 0), 1)]);
    spiral().skip(1).find_map(|(x, y)| {
        let value = (-1..=1)
            .flat_map(|dx| (-1..=1).map(move |dy| (x + dx, y + dy)))
            .filter_map(|neighbor| values.get(&neighbor))
            .sum();
        values.insert((x, y), value);
        (value > target).then_some(value)
    })
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one("1"), Some(0));
        assert_eq!(part_one("12"), Some(3));
        assert_eq!(part_one("23"), Some(2));
        assert_eq!(part_one("1024"), Some(31));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(480));
    }

    #[test]
    fn part_two_example() {
        // The first value written after each of these, read off the example grid.
        assert_eq!(part_two("1"), Some(2));
        assert_eq!(part_two("5"), Some(10));
        assert_eq!(part_two("26"), Some(54));
        assert_eq!(part_two("147"), Some(304));
        assert_eq!(part_two("747"), Some(806));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(349975));
    }
}

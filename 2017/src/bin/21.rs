advent_of_code::solution!(21);

use std::collections::HashMap;

type Grid = Vec<Vec<bool>>;

fn pattern(text: &str) -> Grid {
    text.split('/')
        .map(|row| row.bytes().map(|c| c == b'#').collect())
        .collect()
}

fn rotate(grid: &Grid) -> Grid {
    let n = grid.len();
    (0..n)
        .map(|i| (0..n).map(|j| grid[n - 1 - j][i]).collect())
        .collect()
}

/// Maps every rotation and flip of each rule's input to its output, so a
/// square can be looked up as it is.
fn rules(input: &str) -> Option<HashMap<Grid, Grid>> {
    let mut rules = HashMap::new();
    for line in input.lines() {
        let (from, to) = line.split_once(" => ")?;
        let (mut from, to) = (pattern(from), pattern(to));
        for _ in 0..4 {
            let flipped = from
                .iter()
                .map(|row| row.iter().rev().copied().collect())
                .collect();
            rules.insert(flipped, to.clone());
            from = rotate(&from);
            rules.insert(from.clone(), to.clone());
        }
    }
    Some(rules)
}

/// Splits the grid into 2x2 or 3x3 squares and replaces each by its rule's output.
fn enhance(grid: &Grid, rules: &HashMap<Grid, Grid>) -> Option<Grid> {
    let n = grid.len();
    let k = if n.is_multiple_of(2) { 2 } else { 3 };
    let mut next = vec![vec![false; n / k * (k + 1)]; n / k * (k + 1)];
    for row in 0..n / k {
        for col in 0..n / k {
            let square: Grid = (0..k)
                .map(|i| grid[row * k + i][col * k..(col + 1) * k].to_vec())
                .collect();
            for (i, line) in rules.get(&square)?.iter().enumerate() {
                let start = col * (k + 1);
                next[row * (k + 1) + i][start..start + k + 1].copy_from_slice(line);
            }
        }
    }
    Some(next)
}

fn pixels_on(input: &str, iterations: usize) -> Option<u64> {
    let rules = rules(input)?;
    let mut grid = pattern(".#./..#/###");
    for _ in 0..iterations {
        grid = enhance(&grid, &rules)?;
    }
    Some(grid.iter().flatten().filter(|&&on| on).count() as u64)
}

pub fn part_one(input: &str) -> Option<u64> {
    pixels_on(input, 5)
}

pub fn part_two(input: &str) -> Option<u64> {
    pixels_on(input, 18)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(pixels_on(&read_file("examples", DAY), 2), Some(12));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(179));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(2766750));
    }
}

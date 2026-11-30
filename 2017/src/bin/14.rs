advent_of_code::solution!(14);

use advent_of_code::knot_hash::knot_hash;

/// Builds the 128x128 disk, where `true` marks a used square.
fn disk(key: &str) -> Vec<Vec<bool>> {
    (0..128)
        .map(|row| {
            knot_hash(&format!("{}-{row}", key.trim()))
                .iter()
                .flat_map(|byte| (0..8).rev().map(move |bit| byte >> bit & 1 == 1))
                .collect()
        })
        .collect()
}

pub fn part_one(input: &str) -> Option<u64> {
    let used = disk(input).iter().flatten().filter(|&&used| used).count();
    Some(used as u64)
}

pub fn part_two(input: &str) -> Option<u64> {
    let mut disk = disk(input);
    let mut regions = 0;
    for start in (0..128).flat_map(|row| (0..128).map(move |col| (row, col))) {
        if !disk[start.0][start.1] {
            continue;
        }
        regions += 1;
        // Clear the whole region so none of its squares start another one.
        let mut stack = vec![start];
        while let Some((row, col)) = stack.pop() {
            if !std::mem::take(&mut disk[row][col]) {
                continue;
            }
            let neighbors = [
                (row.wrapping_sub(1), col),
                (row + 1, col),
                (row, col.wrapping_sub(1)),
                (row, col + 1),
            ];
            stack.extend(neighbors.into_iter().filter(|&(r, c)| r < 128 && c < 128));
        }
    }
    Some(regions)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one("flqrgnkx"), Some(8108));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(8214));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two("flqrgnkx"), Some(1242));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(1093));
    }
}

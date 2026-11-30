advent_of_code::solution!(10);

/// Ties the knots for `rounds` rounds over a circle of `size` marks.
fn knot(size: usize, lengths: &[usize], rounds: usize) -> Vec<u8> {
    let mut marks: Vec<u8> = (0..size).map(|i| i as u8).collect();
    // Rotate the circle so the current position is always at index 0, and
    // undo the total rotation at the end.
    let mut offset = 0;
    let mut skip = 0;
    for _ in 0..rounds {
        for &len in lengths {
            marks[..len].reverse();
            let step = (len + skip) % size;
            marks.rotate_left(step);
            offset = (offset + step) % size;
            skip += 1;
        }
    }
    marks.rotate_right(offset);
    marks
}

fn checksum(input: &str, size: usize) -> Option<u64> {
    let lengths: Vec<usize> = input
        .trim()
        .split(',')
        .map(|n| n.parse().ok())
        .collect::<Option<_>>()?;
    let marks = knot(size, &lengths, 1);
    Some(u64::from(marks[0]) * u64::from(marks[1]))
}

pub fn part_one(input: &str) -> Option<u64> {
    checksum(input, 256)
}

pub fn part_two(input: &str) -> Option<String> {
    let lengths: Vec<usize> = input
        .trim()
        .bytes()
        .chain([17, 31, 73, 47, 23])
        .map(usize::from)
        .collect();
    let sparse = knot(256, &lengths, 64);
    let dense = sparse
        .chunks(16)
        .map(|block| block.iter().fold(0, |a, b| a ^ b));
    Some(dense.map(|byte| format!("{byte:02x}")).collect())
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(checksum("3,4,1,5", 5), Some(12));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(40132));
    }

    #[test]
    fn part_two_example() {
        let hash = |s: &str| part_two(s).unwrap();
        assert_eq!(hash(""), "a2582a3a0e66e6e86e3812dcb672a272");
        assert_eq!(hash("AoC 2017"), "33efeb34ea91902bb2f59c9920caa6cd");
        assert_eq!(hash("1,2,3"), "3efbe78a8d82f29979031a4aa0b16a9d");
        assert_eq!(hash("1,2,4"), "63960835bcdc130f0b66d7ff4f6a5a8e");
    }

    #[test]
    fn part_two_input() {
        assert_eq!(
            part_two(&read_file("inputs", DAY)).as_deref(),
            Some("35b028fe2c958793f7d5a61d07a008c8")
        );
    }
}

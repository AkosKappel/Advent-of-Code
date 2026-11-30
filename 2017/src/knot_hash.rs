//! The Knot Hash from day 10, also used by day 14.

/// Ties the knots for `rounds` rounds over a circle of `size` marks.
pub fn knot(size: usize, lengths: &[usize], rounds: usize) -> Vec<u8> {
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

/// The full 16-byte Knot Hash of an ASCII string.
pub fn knot_hash(input: &str) -> Vec<u8> {
    let lengths: Vec<usize> = input
        .bytes()
        .chain([17, 31, 73, 47, 23])
        .map(usize::from)
        .collect();
    knot(256, &lengths, 64)
        .chunks(16)
        .map(|block| block.iter().fold(0, |a, b| a ^ b))
        .collect()
}

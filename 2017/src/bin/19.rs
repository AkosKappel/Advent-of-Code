advent_of_code::solution!(19);

/// Follows the path from the top and returns the letters seen and the steps taken.
fn follow(input: &str) -> Option<(String, u64)> {
    let grid: Vec<&[u8]> = input.lines().map(str::as_bytes).collect();
    // Lines can be shorter than the diagram is wide, so missing cells are blank.
    let at = |row: usize, col: usize| {
        grid.get(row)
            .and_then(|line| line.get(col))
            .copied()
            .unwrap_or(b' ')
    };
    let (mut row, mut col) = (0, grid.first()?.iter().position(|&c| c == b'|')?);
    let (mut dr, mut dc) = (1isize, 0isize);
    let mut letters = String::new();
    let mut steps = 0;
    loop {
        let cell = at(row, col);
        match cell {
            b' ' => return Some((letters, steps)),
            b'+' => {
                // Turn to whichever side continues the path.
                let turns = [(dc, dr), (-dc, -dr)];
                (dr, dc) = turns.into_iter().find(|&(r, c)| {
                    let next = at(row.wrapping_add_signed(r), col.wrapping_add_signed(c));
                    next != b' '
                })?;
            }
            c if c.is_ascii_alphabetic() => letters.push(char::from(c)),
            _ => {}
        }
        steps += 1;
        row = row.wrapping_add_signed(dr);
        col = col.wrapping_add_signed(dc);
    }
}

pub fn part_one(input: &str) -> Option<String> {
    follow(input).map(|(letters, _)| letters)
}

pub fn part_two(input: &str) -> Option<u64> {
    follow(input).map(|(_, steps)| steps)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(
            part_one(&read_file("examples", DAY)).as_deref(),
            Some("ABCDEF")
        );
    }

    #[test]
    fn part_one_input() {
        assert_eq!(
            part_one(&read_file("inputs", DAY)).as_deref(),
            Some("BPDKCZWHGT")
        );
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two(&read_file("examples", DAY)), Some(38));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(17728));
    }
}

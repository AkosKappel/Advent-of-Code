advent_of_code::solution!(16);

/// Performs one dance on `line` in place.
fn dance(line: &mut [u8], moves: &str) -> Option<()> {
    for step in moves.trim().split(',') {
        let (kind, args) = step.split_at(1);
        match kind {
            "s" => line.rotate_right(args.parse().ok()?),
            "x" => {
                let (a, b) = args.split_once('/')?;
                line.swap(a.parse().ok()?, b.parse().ok()?);
            }
            "p" => {
                let (a, b) = args.split_once('/')?;
                let a = line.iter().position(|&c| c == a.as_bytes()[0])?;
                let b = line.iter().position(|&c| c == b.as_bytes()[0])?;
                line.swap(a, b);
            }
            _ => return None,
        }
    }
    Some(())
}

/// Dances `times` times with `programs` programs. The line soon returns to an
/// earlier order, so only the dances after the last full loop are needed.
fn dances(moves: &str, programs: u8, times: usize) -> Option<String> {
    let mut line: Vec<u8> = (b'a'..b'a' + programs).collect();
    let mut seen = vec![line.clone()];
    for done in 1..=times {
        dance(&mut line, moves)?;
        if let Some(start) = seen.iter().position(|order| *order == line) {
            let period = done - start;
            line = seen[start + (times - start) % period].clone();
            break;
        }
        seen.push(line.clone());
    }
    String::from_utf8(line).ok()
}

pub fn part_one(input: &str) -> Option<String> {
    dances(input, 16, 1)
}

pub fn part_two(input: &str) -> Option<String> {
    dances(input, 16, 1_000_000_000)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(dances("s1,x3/4,pe/b", 5, 1).as_deref(), Some("baedc"));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(
            part_one(&read_file("inputs", DAY)).as_deref(),
            Some("eojfmbpkldghncia")
        );
    }

    #[test]
    fn part_two_example() {
        assert_eq!(dances("s1,x3/4,pe/b", 5, 2).as_deref(), Some("ceadb"));
        // The example loops back to `abcde`, and a billion dances is a whole number of loops.
        assert_eq!(
            dances("s1,x3/4,pe/b", 5, 1_000_000_001).as_deref(),
            Some("baedc")
        );
    }

    #[test]
    fn part_two_input() {
        assert_eq!(
            part_two(&read_file("inputs", DAY)).as_deref(),
            Some("iecopnahgdflmkjb")
        );
    }
}

advent_of_code::solution!(25, 1);

use std::collections::VecDeque;

/// What a state does for one tape value: the value to write, the move and
/// the next state.
type Rule = (bool, isize, usize);

/// The last word of a line without its trailing `.` or `:`.
fn last_word(line: &str) -> &str {
    line.trim_end_matches(['.', ':'])
        .rsplit(' ')
        .next()
        .unwrap_or("")
}

fn state(name: &str) -> Option<usize> {
    Some(usize::from(name.bytes().next()? - b'A'))
}

/// Parses the blueprint into the start state, the step count and each state's
/// rules for a 0 and a 1 under the cursor.
fn blueprint(input: &str) -> Option<(usize, usize, Vec<[Rule; 2]>)> {
    let mut blocks = input.split("\n\n");
    let mut header = blocks.next()?.lines();
    let start = state(last_word(header.next()?))?;
    let steps = header.next()?.split(' ').nth(5)?.parse().ok()?;
    let mut rules = Vec::new();
    for block in blocks {
        let lines: Vec<&str> = block.lines().map(last_word).collect();
        let rule = |at: usize| -> Option<Rule> {
            let write = lines.get(at + 1)? == &"1";
            let step = if lines.get(at + 2)? == &"right" {
                1
            } else {
                -1
            };
            Some((write, step, state(lines.get(at + 3)?)?))
        };
        rules.push([rule(1)?, rule(5)?]);
    }
    Some((start, steps, rules))
}

pub fn part_one(input: &str) -> Option<u64> {
    let (mut state, steps, rules) = blueprint(input)?;
    let mut tape = VecDeque::from([false]);
    let mut cursor = 0;
    for _ in 0..steps {
        let (write, step, next) = rules[state][usize::from(tape[cursor])];
        tape[cursor] = write;
        state = next;
        // Grow the tape by a blank slot when the cursor walks off either end.
        match cursor.checked_add_signed(step) {
            None => tape.push_front(false),
            Some(i) if i == tape.len() => {
                tape.push_back(false);
                cursor = i;
            }
            Some(i) => cursor = i,
        }
    }
    Some(tape.iter().filter(|&&one| one).count() as u64)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one(&read_file("examples", DAY)), Some(3));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(2474));
    }
}

advent_of_code::solution!(23);

/// Runs the program from `a`, stopping when it leaves the code or reaches
/// instruction `stop`. Returns the registers and the number of `mul`s run.
fn run(code: &[Vec<&str>], a: i64, stop: usize) -> ([i64; 8], u64) {
    let mut registers = [0; 8];
    registers[0] = a;
    let value = |registers: &[i64; 8], operand: &str| {
        operand
            .parse()
            .unwrap_or_else(|_| registers[usize::from(operand.as_bytes()[0] - b'a')])
    };
    let mut pc = 0;
    let mut muls = 0;
    while let Some(op) = usize::try_from(pc)
        .ok()
        .filter(|&pc| pc != stop)
        .and_then(|pc| code.get(pc))
    {
        let y = value(&registers, op[2]);
        let x = usize::from(op[1].as_bytes()[0].wrapping_sub(b'a'));
        match op[0] {
            "set" => registers[x] = y,
            "sub" => registers[x] -= y,
            "mul" => {
                registers[x] *= y;
                muls += 1;
            }
            "jnz" if value(&registers, op[1]) != 0 => {
                pc += y;
                continue;
            }
            _ => {}
        }
        pc += 1;
    }
    (registers, muls)
}

fn parse(input: &str) -> Vec<Vec<&str>> {
    input
        .lines()
        .map(|l| l.split_whitespace().collect())
        .collect()
}

pub fn part_one(input: &str) -> Option<u64> {
    Some(run(&parse(input), 0, usize::MAX).1)
}

/// What the program computes in `h`, without its slow loops. Its setup (up to
/// `set f 1`) fills `b` and `c`, then for every `b` from `b` to `c` in steps
/// taken from its last `sub b`, it tests all pairs `d * e == b` and counts `b`
/// in `h` if one is found: `h` counts the composite numbers in that range.
fn composites(code: &[Vec<&str>], a: i64) -> Option<u64> {
    let loop_start = code.iter().position(|op| op[..2] == ["set", "f"])?;
    let (registers, _) = run(code, a, loop_start);
    let (b, c) = (registers[1], registers[2]);
    let step = code.iter().rev().find(|op| op[..2] == ["sub", "b"])?[2];
    let step = usize::try_from(-step.parse::<i64>().ok()?).ok()?;
    let is_composite = |n: i64| (2..).take_while(|d| d * d <= n).any(|d| n % d == 0);
    Some((b..=c).step_by(step).filter(|&n| is_composite(n)).count() as u64)
}

pub fn part_two(input: &str) -> Option<u64> {
    composites(&parse(input), 1)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(6241));
    }

    #[test]
    fn part_two_example() {
        // In debug mode the program is fast enough to run, so its `h` checks
        // the reading of the loops.
        let input = read_file("inputs", DAY);
        let code = parse(&input);
        let (registers, _) = run(&code, 0, usize::MAX);
        assert_eq!(composites(&code, 0), Some(registers[7] as u64));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(909));
    }
}

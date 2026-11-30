advent_of_code::solution!(18);

use std::collections::VecDeque;

/// What a program stops on: a value it sends, a `rcv` into a register, or the end.
enum Event {
    Send(i64),
    Receive(usize),
    Halt,
}

struct Program<'a> {
    code: Vec<Vec<&'a str>>,
    registers: [i64; 26],
    pc: i64,
}

impl<'a> Program<'a> {
    fn new(input: &'a str, id: i64) -> Self {
        let code = input
            .lines()
            .map(|l| l.split_whitespace().collect())
            .collect();
        let mut registers = [0; 26];
        registers[register("p")] = id;
        Program {
            code,
            registers,
            pc: 0,
        }
    }

    fn value(&self, operand: &str) -> i64 {
        operand
            .parse()
            .unwrap_or_else(|_| self.registers[register(operand)])
    }

    /// Runs until the next `snd`, `rcv` or the end of the program. A `snd`
    /// moves past itself, a `rcv` waits for `receive` or `skip`.
    fn run(&mut self) -> Event {
        while let Some(op) = usize::try_from(self.pc)
            .ok()
            .and_then(|pc| self.code.get(pc))
        {
            let x = register(op[1]);
            let y = op.get(2).map(|y| self.value(y)).unwrap_or(0);
            match op[0] {
                "snd" => {
                    let value = self.value(op[1]);
                    self.pc += 1;
                    return Event::Send(value);
                }
                "rcv" => return Event::Receive(x),
                "set" => self.registers[x] = y,
                "add" => self.registers[x] += y,
                "mul" => self.registers[x] *= y,
                "mod" => self.registers[x] = self.registers[x].rem_euclid(y),
                "jgz" if self.value(op[1]) > 0 => {
                    self.pc += y;
                    continue;
                }
                _ => {}
            }
            self.pc += 1;
        }
        Event::Halt
    }

    fn receive(&mut self, x: usize, value: i64) {
        self.registers[x] = value;
        self.pc += 1;
    }

    fn skip(&mut self) {
        self.pc += 1;
    }
}

/// Maps a register name to its index. A number in register position (as in
/// `jgz 1 3`) maps to an unused index that is never read.
fn register(name: &str) -> usize {
    let byte = name.as_bytes()[0];
    if byte.is_ascii_lowercase() {
        usize::from(byte - b'a')
    } else {
        25
    }
}

pub fn part_one(input: &str) -> Option<i64> {
    let mut program = Program::new(input, 0);
    let mut last_sound = None;
    loop {
        match program.run() {
            Event::Send(sound) => last_sound = Some(sound),
            Event::Receive(x) if program.registers[x] != 0 => return last_sound,
            Event::Receive(_) => program.skip(),
            Event::Halt => return None,
        }
    }
}

pub fn part_two(input: &str) -> Option<u64> {
    let mut programs = [Program::new(input, 0), Program::new(input, 1)];
    let mut inboxes = [VecDeque::new(), VecDeque::new()];
    let mut sent_by_one = 0;
    // Run each program until it waits or ends, and stop once neither moves.
    loop {
        let mut progressed = false;
        for id in 0..2 {
            loop {
                match programs[id].run() {
                    Event::Send(value) => {
                        inboxes[1 - id].push_back(value);
                        sent_by_one += id as u64;
                    }
                    Event::Receive(x) => match inboxes[id].pop_front() {
                        Some(value) => programs[id].receive(x, value),
                        None => break,
                    },
                    Event::Halt => break,
                }
                progressed = true;
            }
        }
        if !progressed {
            return Some(sent_by_one);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one(&read_file("examples", DAY)), Some(4));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(1187));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(
            part_two("snd 1\nsnd 2\nsnd p\nrcv a\nrcv b\nrcv c\nrcv d"),
            Some(3)
        );
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(5969));
    }
}

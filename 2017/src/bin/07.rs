advent_of_code::solution!(7);

use std::collections::{HashMap, HashSet};
use std::ops::ControlFlow::{self, Break, Continue};

struct Program<'a> {
    weight: u64,
    above: Vec<&'a str>,
}

/// Parses lines like `fwft (72) -> ktlj, cntj, xhth` into programs by name.
fn parse(input: &str) -> Option<HashMap<&str, Program<'_>>> {
    input
        .lines()
        .map(|line| {
            let (program, above) = line.split_once(" -> ").unwrap_or((line, ""));
            let (name, weight) = program.split_once(" (")?;
            let weight = weight.strip_suffix(')')?.parse().ok()?;
            let above = above.split(", ").filter(|s| !s.is_empty()).collect();
            Some((name, Program { weight, above }))
        })
        .collect()
}

/// The bottom program is the only one no other program holds up.
fn bottom<'a>(programs: &HashMap<&'a str, Program<'a>>) -> Option<&'a str> {
    let held: HashSet<&str> = programs
        .values()
        .flat_map(|p| p.above.iter().copied())
        .collect();
    programs.keys().copied().find(|name| !held.contains(name))
}

pub fn part_one(input: &str) -> Option<&str> {
    bottom(&parse(input)?)
}

/// Continues with the total weight of the tower on `name`, or breaks with the
/// corrected weight once an unbalanced disc is found. Checking the towers above
/// first means the first unbalanced disc found is the one holding the wrong program.
fn balance(programs: &HashMap<&str, Program>, name: &str) -> ControlFlow<u64, u64> {
    let program = &programs[name];
    let mut towers = Vec::new();
    for &above in &program.above {
        towers.push((above, balance(programs, above)?));
    }
    let odd = towers
        .iter()
        .find(|(_, total)| towers.iter().filter(|(_, t)| t == total).count() == 1);
    let common = towers
        .iter()
        .find(|(_, total)| Some(total) != odd.map(|(_, t)| t));
    if let (Some(&(odd, odd_total)), Some(&(_, common_total))) = (odd, common) {
        return Break(programs[odd].weight + common_total - odd_total);
    }
    Continue(program.weight + towers.iter().map(|(_, total)| total).sum::<u64>())
}

pub fn part_two(input: &str) -> Option<u64> {
    let programs = parse(input)?;
    match balance(&programs, bottom(&programs)?) {
        Break(corrected) => Some(corrected),
        Continue(_) => None,
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one(&read_file("examples", DAY)), Some("tknk"));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some("airlri"));
    }

    #[test]
    fn part_two_example() {
        assert_eq!(part_two(&read_file("examples", DAY)), Some(60));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(1206));
    }
}

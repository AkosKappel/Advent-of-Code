advent_of_code::solution!(20);

use std::collections::HashMap;

type Vec3 = [i64; 3];

struct Particle {
    p: Vec3,
    v: Vec3,
    a: Vec3,
}

impl Particle {
    /// Position after `t` ticks. Velocity grows by `a` before each move, so
    /// the moves sum to `v*t + a*t*(t+1)/2`.
    fn at(&self, t: i64) -> Vec3 {
        std::array::from_fn(|i| self.p[i] + self.v[i] * t + self.a[i] * t * (t + 1) / 2)
    }
}

/// Parses lines like `p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>`.
fn particles(input: &str) -> Option<Vec<Particle>> {
    input
        .lines()
        .map(|line| {
            let mut vectors = line.split('<').skip(1).map(|part| {
                let mut numbers = part.split('>').next()?.split(',');
                let mut next = || numbers.next()?.trim().parse().ok();
                Some([next()?, next()?, next()?])
            });
            let mut next = || vectors.next().flatten();
            Some(Particle {
                p: next()?,
                v: next()?,
                a: next()?,
            })
        })
        .collect()
}

fn distance(position: Vec3) -> u64 {
    position.iter().map(|c| c.unsigned_abs()).sum()
}

pub fn part_one(input: &str) -> Option<u64> {
    // Far enough out, acceleration decides who is closest, then velocity, then
    // position, so the closest particle at a huge tick stays closest.
    let (index, _) = particles(input)?
        .iter()
        .enumerate()
        .min_by_key(|(_, particle)| distance(particle.at(1_000_000)))?;
    Some(index as u64)
}

pub fn part_two(input: &str) -> Option<u64> {
    let mut alive = particles(input)?;
    // Collisions in these inputs all happen within the first few dozen ticks;
    // 1000 ticks leaves a wide margin. Solving the per-axis quadratics for
    // exact collision times would remove the guess.
    for t in 1..=1000 {
        let mut count: HashMap<Vec3, usize> = HashMap::new();
        for particle in &alive {
            *count.entry(particle.at(t)).or_default() += 1;
        }
        alive.retain(|particle| count[&particle.at(t)] == 1);
    }
    Some(alive.len() as u64)
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code::template::read_file;

    #[test]
    fn part_one_example() {
        assert_eq!(part_one(&read_file("examples", DAY)), Some(0));
    }

    #[test]
    fn part_one_input() {
        assert_eq!(part_one(&read_file("inputs", DAY)), Some(170));
    }

    #[test]
    fn part_two_example() {
        let input = "p=<-6,0,0>, v=< 3,0,0>, a=< 0,0,0>
p=<-4,0,0>, v=< 2,0,0>, a=< 0,0,0>
p=<-2,0,0>, v=< 1,0,0>, a=< 0,0,0>
p=< 3,0,0>, v=<-1,0,0>, a=< 0,0,0>";
        assert_eq!(part_two(input), Some(1));
    }

    #[test]
    fn part_two_input() {
        assert_eq!(part_two(&read_file("inputs", DAY)), Some(571));
    }
}

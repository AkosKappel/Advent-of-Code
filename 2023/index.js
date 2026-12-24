require('dotenv').config();
const fs = require('fs');
const path = require('path');
const { performance } = require('perf_hooks');

const YEAR = 2023;
const DAY = process.argv[2] || 1;
const PART = process.argv[3] || 0;

if (!DAY) {
  throw new Error(
    'Please supply a day to test using the format `npm run day {day} {part}`',
  );
}

const day = require('./src/day' + DAY);

// Checks the status first, so an error page is never saved as the input.
const download = async () => {
  const response = await fetch(
    `https://adventofcode.com/${YEAR}/day/${DAY}/input`,
    {
      headers: {
        cookie: `session=${process.env.AOC_SESSION}`,
        'user-agent': 'github.com/AkosKappel/Advent-of-Code',
      },
    },
  );
  if (!response.ok) {
    throw new Error(`Input download failed with status ${response.status}`);
  }
  return response.text();
};

const inputPath = path.join(__dirname, 'inputs', `input${DAY}.txt`);
const input = fs.existsSync(inputPath)
  ? Promise.resolve(fs.readFileSync(inputPath, 'utf8'))
  : download().then((data) => {
      fs.writeFileSync(inputPath, data);
      return data;
    });

input.then((data) => {

  // Run the solution part specified
  if (PART) {
    const start = performance.now();
    const solution = day[`part${PART}`](data);
    const end = performance.now();
    console.log(`Part ${PART}: ${solution} in ${(end - start).toFixed(2)}ms\n`);
    return;
  }

  // Run both parts
  const startPart1 = performance.now();
  const solutionPart1 = day.part1(data);
  const endPart1 = performance.now();
  console.log(`Part 1: ${solutionPart1} in ${(endPart1 - startPart1).toFixed(2)}ms\n`);

  const startPart2 = performance.now();
  const solutionPart2 = day.part2(data);
  const endPart2 = performance.now();
  console.log(`Part 2: ${solutionPart2} in ${(endPart2 - startPart2).toFixed(2)}ms\n`);
});

#define DAY 21
#include "aoc.h"

#include <stdbool.h>

typedef struct {
    long long cost, damage, armor;
} item;

static const item WEAPONS[] = {{8, 4, 0}, {10, 5, 0}, {25, 6, 0}, {40, 7, 0}, {74, 8, 0}};
// The first armor and the first two rings are "none", since both are optional.
static const item ARMORS[] = {{0, 0, 0},  {13, 0, 1}, {31, 0, 2},
                              {53, 0, 3}, {75, 0, 4}, {102, 0, 5}};
static const item RINGS[] = {{0, 0, 0},   {0, 0, 0},  {25, 1, 0}, {50, 2, 0},
                             {100, 3, 0}, {20, 0, 1}, {40, 0, 2}, {80, 0, 3}};

#define COUNT(array) (int)(sizeof(array) / sizeof(array)[0])

typedef struct {
    long long hit_points, damage, armor;
} fighter;

static long long turns_to_beat(fighter attacker, fighter defender) {
    long long hit = attacker.damage - defender.armor;
    hit = hit > 1 ? hit : 1;
    return (defender.hit_points + hit - 1) / hit;
}

// The player strikes first, so a tie in turns goes to the player.
static bool player_wins(fighter player, fighter boss) {
    return turns_to_beat(player, boss) <= turns_to_beat(boss, player);
}

// The cheapest winning loadout, or with `losing` the most expensive losing one.
static long long shop(const char *input, long long player_hit_points, bool losing) {
    fighter boss;
    if (sscanf(input, "Hit Points: %lld Damage: %lld Armor: %lld", &boss.hit_points, &boss.damage,
               &boss.armor) != 3) {
        return UNSOLVED;
    }
    long long answer = losing ? 0 : LLONG_MAX;
    for (int w = 0; w < COUNT(WEAPONS); w++) {
        for (int a = 0; a < COUNT(ARMORS); a++) {
            for (int r1 = 0; r1 < COUNT(RINGS); r1++) {
                for (int r2 = r1 + 1; r2 < COUNT(RINGS); r2++) {
                    item parts[] = {WEAPONS[w], ARMORS[a], RINGS[r1], RINGS[r2]};
                    fighter player = {player_hit_points, 0, 0};
                    long long cost = 0;
                    for (int i = 0; i < 4; i++) {
                        cost += parts[i].cost;
                        player.damage += parts[i].damage;
                        player.armor += parts[i].armor;
                    }
                    bool wins = player_wins(player, boss);
                    if (!losing && wins && cost < answer) {
                        answer = cost;
                    }
                    if (losing && !wins && cost > answer) {
                        answer = cost;
                    }
                }
            }
        }
    }
    return answer;
}

static long long part_one(const char *input) { return shop(input, 100, false); }

static long long part_two(const char *input) { return shop(input, 100, true); }

#ifdef TEST
static void test_examples(void) {
    CHECK(player_wins((fighter){8, 5, 5}, (fighter){12, 7, 2}), 1);
    CHECK(player_wins((fighter){8, 5, 5}, (fighter){13, 7, 2}), 0);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 121);
    CHECK(part_two(input), 201);
}
#endif

AOC_MAIN

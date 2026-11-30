#define DAY 22
#include "aoc.h"

#include <stdbool.h>

typedef struct {
    long long hit_points, mana, boss_hit_points;
    int shield, poison, recharge; // turns left on each effect
} state;

typedef struct {
    long long boss_damage;
    bool hard; // the player loses 1 hit point at the start of each of their turns
} rules;

enum { MISSILE, DRAIN, SHIELD, POISON, RECHARGE, SPELLS };
static const long long COST[SPELLS] = {53, 73, 113, 173, 229};

// Applies the active effects at the start of a turn and returns the armor.
static long long apply_effects(state *s) {
    long long armor = 0;
    if (s->shield > 0) {
        armor = 7;
        s->shield--;
    }
    if (s->poison > 0) {
        s->boss_hit_points -= 3;
        s->poison--;
    }
    if (s->recharge > 0) {
        s->mana += 101;
        s->recharge--;
    }
    return armor;
}

// Tries every spell on the player's turn, then plays the boss's turn, keeping
// the cheapest win in *best. Branches that already cost more are dropped.
static void fight(state s, long long spent, const rules *r, long long *best) {
    if (r->hard && --s.hit_points <= 0) {
        return;
    }
    apply_effects(&s);
    if (s.boss_hit_points <= 0) {
        *best = spent < *best ? spent : *best;
        return;
    }
    for (int spell = 0; spell < SPELLS; spell++) {
        if (COST[spell] > s.mana || spent + COST[spell] >= *best || (spell == SHIELD && s.shield) ||
            (spell == POISON && s.poison) || (spell == RECHARGE && s.recharge)) {
            continue;
        }
        state next = s;
        next.mana -= COST[spell];
        switch (spell) {
        case MISSILE:
            next.boss_hit_points -= 4;
            break;
        case DRAIN:
            next.boss_hit_points -= 2;
            next.hit_points += 2;
            break;
        case SHIELD:
            next.shield = 6;
            break;
        case POISON:
            next.poison = 6;
            break;
        case RECHARGE:
            next.recharge = 5;
            break;
        }
        // The boss's turn.
        long long armor = apply_effects(&next);
        if (next.boss_hit_points <= 0) {
            long long cost = spent + COST[spell];
            *best = cost < *best ? cost : *best;
            continue;
        }
        long long hit = r->boss_damage - armor;
        next.hit_points -= hit > 1 ? hit : 1;
        if (next.hit_points > 0) {
            fight(next, spent + COST[spell], r, best);
        }
    }
}

static long long least_mana(long long hit_points, long long mana, long long boss_hit_points,
                            long long boss_damage, bool hard) {
    state start = {hit_points, mana, boss_hit_points, 0, 0, 0};
    rules r = {boss_damage, hard};
    long long best = LLONG_MAX;
    fight(start, 0, &r, &best);
    return best == LLONG_MAX ? UNSOLVED : best;
}

static long long solve(const char *input, bool hard) {
    long long boss_hit_points, boss_damage;
    if (sscanf(input, "Hit Points: %lld Damage: %lld", &boss_hit_points, &boss_damage) != 2) {
        return UNSOLVED;
    }
    return least_mana(50, 500, boss_hit_points, boss_damage, hard);
}

static long long part_one(const char *input) { return solve(input, false); }

static long long part_two(const char *input) { return solve(input, true); }

#ifdef TEST
static void test_examples(void) {
    // Poison, then Magic Missile.
    CHECK(least_mana(10, 250, 13, 8, false), 173 + 53);
    // Recharge, Shield, Drain, Poison, then Magic Missile.
    CHECK(least_mana(10, 250, 14, 8, false), 229 + 113 + 73 + 173 + 53);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 900);
    CHECK(part_two(input), 1216);
}
#endif

AOC_MAIN

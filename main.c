#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef unsigned int uint;

typedef enum {
    STRIKEOUT,
    GROUNDOUT,
    FLYOUT,
    WALK,
    SINGLE,
    DOUBLE,
    TRIPLE,
    HOMERUN,
} Outcome;

typedef enum {
    LEFT,
    RIGHT,
    SWITCH,
} Handedness;

typedef struct {
    uint player_id;
    Handedness throws;
    Handedness bats;

    uint con_r;
    uint con_l;
    uint pow_r;
    uint pow_l;
    uint eye_r;
    uint eye_l;

    uint stu_r;
    uint stu_l;
    uint mov_r;
    uint mov_l;
    uint com_r;
    uint com_l;
} Player;

typedef struct {
    int con;
    int pow;
    int eye;

    int stu;
    int mov;
    int com;
} MatchupRatings;

MatchupRatings get_ratings(const Player* pitcher, const Player* batter) {
    Handedness bat_side = batter->bats;
    if (batter->bats == SWITCH) {
        bat_side = (pitcher->throws == RIGHT) ? LEFT : RIGHT;
    }

    MatchupRatings r;

    if (pitcher->throws == RIGHT) {
        r.con = batter->con_r;
        r.pow = batter->pow_r;
        r.eye = batter->eye_r;
    } else {
        r.con = batter->con_l;
        r.pow = batter->pow_l;
        r.eye = batter->eye_l;
    }

    if (batter->bats == RIGHT) {
        r.stu = pitcher->stu_r;
        r.mov = pitcher->mov_r;
        r.com = pitcher->com_r;
    } else {
        r.stu = pitcher->stu_l;
        r.mov = pitcher->mov_l;
        r.com = pitcher->com_l;
    }

    return r;
}

float random_float(void) {
    return (float)rand() / ((float)RAND_MAX + 1.0f);
}

Outcome resolve_hit(MatchupRatings r) {
    float double_chance = 0.228f - (((r.stu + r.mov) / 2) - ((r.con + r.pow) / 2)) * 0.002f;
    float triple_chance = 0.022f - (((r.stu + r.mov) / 2) - ((r.con + r.pow) / 2)) * 0.002f;

    float roll = random_float();  

    if (roll < double_chance) {
        return DOUBLE;
    }

    if (roll < double_chance + triple_chance) {
        return TRIPLE;
    }
    
    return SINGLE;
}

Outcome resolve_bip(MatchupRatings r) {
    float out_chance = 0.7f + (r.stu - r.con) * 0.017f;

    float roll = random_float();

    if (roll < out_chance) {
        if (roll < 0.5) {
            return GROUNDOUT;
        } else {
            return FLYOUT;
        }
    } else {
        return resolve_hit(r);
    }
}

Outcome resolve_pa(MatchupRatings r) {
    float k_chance = 0.215f + (r.stu - r.con) * 0.017f;
    float bb_chance = 0.082f - (r.com - r.eye) * 0.015f;
    float hr_chance = 0.030f - (r.mov - r.pow) * 0.005f;

    float roll = random_float();

    if (roll < k_chance) {
        return STRIKEOUT;
    }

    if (roll < k_chance + bb_chance) {
        return WALK;
    }

    if (roll < k_chance + bb_chance + hr_chance) {
        return HOMERUN;
    }

    return resolve_bip(r);
}

Outcome matchup(const Player* pitcher, const Player* batter) {
    MatchupRatings r = get_ratings(pitcher, batter);
    
    return resolve_pa(r);
}

int main() {
    srand((unsigned int)time(NULL));
    
    Player bat = { 
        .player_id = 1, 
        .bats = RIGHT, 
        .throws = LEFT, 
        .con_l = 5,
        .pow_l = 5,
        .eye_l = 5,
        .con_r = 5,
        .pow_r = 5,
        .eye_r = 5
    };

    Player arm = { 
        .player_id = 1, 
        .bats = RIGHT, 
        .throws = LEFT, 
        .stu_l = 5,
        .mov_l = 5,
        .com_l = 5,
        .stu_r = 5,
        .mov_r = 5,
        .com_r = 5,
    };

    float batting_avg, on_base_pct, slugging_pct, hr_rate, bb_rate, so_rate;

    int plate_apps = 0; 
    int singles = 0;
    int doubles = 0;
    int triples = 0;
    int homeruns = 0;
    int walks = 0;
    int strikeouts = 0;

    for (size_t i = 0; i < 100000; i++) {
        plate_apps++;
        Outcome res = matchup(&arm, &bat);
        switch (res) {
            case WALK: {
                walks++;
                break;
            }
            case STRIKEOUT: {
                strikeouts++;
                break;
            }
            case HOMERUN: {
                homeruns++;
                break;
            }
            case SINGLE: {
                singles++;
                break;
            }
            case DOUBLE: {
                doubles++;
                break;
            }
            case TRIPLE: {
                triples++;
                break;
            }   
            default: {
                break;
            }
        }
        
    }
    int hits = singles + doubles + triples + homeruns;
    int at_bats = plate_apps - walks;

    batting_avg = (float)hits / at_bats;
    on_base_pct = (float)(hits + walks) / plate_apps;
    slugging_pct = (float)(singles + (2 * doubles) + (3 * triples) + (4 * homeruns)) / at_bats;
    so_rate = (float)strikeouts / plate_apps;
    bb_rate = (float)walks / plate_apps;
    hr_rate = (float)homeruns / plate_apps;
    
    printf("PA: %i H: %i 2B: %i 3B: %i\nBA: %.3f OBP: %.3f SLG: %.3f\nHR: %i HR%%: %.2f%%\nBB: %i BB%%: %.2f%%\nSO: %i SO%%: %.2f%%\n", 
            plate_apps, hits, doubles, triples, batting_avg, on_base_pct, slugging_pct, homeruns, hr_rate * 100, walks, bb_rate * 100, strikeouts, so_rate * 100);

    return 0;
}
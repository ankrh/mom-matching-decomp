#include "MOM.H"
char g_M354A[2] = {1, 0};
int personality_weights[6][6] = {{0, 1, 1, 1, 5, 2}, {1, 2, 3, 1, 2, 1}, {1, 2, 2, 5, 0, 0}, {0, 1, 2, 0, 2, 5}, {3, 3, 2, 1, 1, 0}, {0, 0, 0, 0, 0, 0}}; /* [primary realm][personality]: draw weights for a computer wizard */
int objective_weights[6][5] = {{0, 2, 2, 4, 2}, {0, 1, 4, 2, 3}, {0, 3, 2, 2, 3}, {0, 2, 3, 4, 1}, {0, 4, 1, 1, 4}, {0, 0, 0, 0, 0}}; /* [primary realm][objective]: draw weights for a computer wizard */
struct Hero_Template hero_templates[35] = {{0, 0, 0x1000, 0, 0, 0, 0, 0}, {0, 0, 0x8000, 0, 0, 0, 0, 0}, {0, 1, 0x200000, 2, 42, 48, 0, 0}, {0, 0, 0x20000000, 0, 0, 0, 0, 0}, {0, 0, 0, 1, 2, 0, 0, 0}, {0, 0, 0x40000001, 1, 46, 53, 0, 0}, {1, 0, 0, 0, 0, 0, 0, 0}, {1, 1, 0x40000000, 2, 125, 0, 0, 0}, {1, 0, 0x40000040, 0, 0, 0, 0, 0}, {0, 0, -0x30000000, 0, 0, 0, 0, 0}, {0, 0, 0, 2, 13, 22, 5, 0}, {1, 0, 0x4000000, 0, 0, 0, 0, 0}, {1, 2, 0, 1, 86, 88, 94, 0}, {1, 1, 0x40000, 3, 83, 96, 90, 109}, {1, 0, 64, 0, 0, 0, 0, 0}, {1, 1, 0, 2, 47, 44, 0, 0}, {0, 0, 0x8000, 1, 2, 7, 0, 0}, {2, 0, 0x8000, 0, 0, 0, 0, 0}, {2, 1, 0x50000000, 3, 169, 170, 174, 172}, {2, 2, 0, 1, 0, 0, 0, 0}, {2, 0, 64, 0, 0, 0, 0, 0}, {1, 0, 17, 0, 0, 0, 0, 0}, {1, 0, 0x50008040, 0, 0, 0, 0, 0}, {1, 1, 0, 5, 91, 101, 104, 0}, {5, 2, 0, 1, 0, 0, 0, 0}, {2, 1, 0x40000000, 3, 50, 53, 67, 0}, {1, 0, 0x9209, 0, 0, 0, 0, 0}, {0, 0, 0x72040000, 4, 134, 125, 140, 150}, {1, 0, 0x1010008, 0, 0, 0, 0, 0}, {1, 0, 0x9048, 0, 0, 0, 0, 0}, {3, 2, 0x40000040, 1, 41, 56, 0, 0}, {1, 0, 0x20001012, 0, 0, 0, 0, 0}, {2, 1, 0x40000, 4, 162, 165, 195, 182}, {3, 2, 0x41000, 3, 0, 0, 0, 0}, {2, 2, 0x1011002, 5, 128, 125, 126, 141}};
/*
 * Assigns AI wizards, copies spell picks to each AI player, initializes spells, and clears two
 * globals.
 */
void far FUN_M45880(void)
{
    register int i, j;
    FUN_M465BE();
    for (i = 1; i < num_players; i++) {
        for (j = 0; j < 13; j++) {
            starting_spells[i].nature_common_spells[j] = default_starting_spells.nature_common_spells[j];
            starting_spells[i].sorcery_common_spells[j] = default_starting_spells.sorcery_common_spells[j];
            starting_spells[i].chaos_common_spells[j] = default_starting_spells.chaos_common_spells[j];
            starting_spells[i].life_common_spells[j] = default_starting_spells.life_common_spells[j];
            starting_spells[i].death_common_spells[j] = default_starting_spells.death_common_spells[j];
        }
    }
    FUN_M46FA6();
    g_M843C = 0;
    g_M8130 = 0;
}

/*
 * Initializes player data and relations, copies player attributes, and sets starting values by
 * difficulty.
 */
void far FUN_M45943(void)
{
    register int i;
    Draw_Building_Worlds_Progress(100);
    Clear_Item_List();
    Init_Hero_Stats();
    Init_Wizard_Starting_Values();
    Init_Wizard_AI_State();
    FUN_M45D32();
    Set_Summoning_Circle_And_Mastery();
    Clear_End_Of_Turn_Summary();
    for (i = 0; i < num_players; i++)
        wizard_records[i].capital_race = city_list[i].race;
    Init_Wizard_Relations();
    wizard_records[0].gold = (5 - game_difficulty) * 25;
    for (i = 1; i < num_players; i++) {
        wizard_records[i].gold = 150;
        summoning_circle_countdown[i] = Roll_Die(40) + 80;
    }
}

/* Sets the starting relations of each pair of wizards from their spell books (at least -90):
   Death and Chaos lower them; Life raises them, or lowers them if either has Death; the books of
   each realm but Death that both hold raise them. Also clears peace turns, Grand Vizier off. */
void far Init_Wizard_Relations(void)
{
    int i;
    int j;
    int relation;
    int death_books;
    int life_books;
    int chaos_books;
    int shared_books;
    int own_books;

    grand_vizier = 0;
    for (i = 0; i < num_players; i++) {
        for (j = i + 1; j < num_players; j++) {
            relation = 0;
            death_books = wizard_records[i].spell_books[4];
            if (wizard_records[j].spell_books[4] > death_books) death_books = wizard_records[j].spell_books[4];
            life_books = wizard_records[i].spell_books[3];
            life_books += wizard_records[j].spell_books[3];
            chaos_books = wizard_records[i].spell_books[2];
            if (wizard_records[j].spell_books[2] > chaos_books) chaos_books = wizard_records[j].spell_books[2];
            relation = 0; /* a second time: the bytes keep both stores */
            if (life_books > 0 && death_books > 0) {
                relation -= (life_books + death_books) * 5;
            } else {
                relation += life_books * 2;
                relation -= death_books * 3;
            }
            relation -= chaos_books * 2;
            shared_books = wizard_records[j].spell_books[1];
            own_books = wizard_records[i].spell_books[1];
            if (own_books < shared_books) shared_books = own_books;
            relation += shared_books * 2;
            shared_books = wizard_records[j].spell_books[2];
            own_books = wizard_records[i].spell_books[2];
            if (own_books < shared_books) shared_books = own_books;
            relation += shared_books * 2;
            shared_books = wizard_records[j].spell_books[0];
            own_books = wizard_records[i].spell_books[0];
            if (own_books < shared_books) shared_books = own_books;
            relation += shared_books * 2;
            shared_books = wizard_records[j].spell_books[3];
            own_books = wizard_records[i].spell_books[3];
            if (own_books < shared_books) shared_books = own_books;
            relation += shared_books * 2;
            if (relation < -90) relation = -90;
            wizard_records[i].relations[j] = relation;
            wizard_records[j].relations[i] = relation;
            wizard_records[i].base_relations[j] = relation;
            wizard_records[j].base_relations[i] = relation;
            wizard_records[i].peace_turns[j] = 0;
            wizard_records[j].peace_turns[i] = 0;
        }
    }
}

/* Empties the item list (a cost of 0 marks a record unused) and marks none of the premade
   ITEMDATA.LBX items given out. */
void far Clear_Item_List(void)
{
    register int i;
    for (i = 0; i < 138; i++)
        item_list[i].cost = 0;
    for (i = 0; i < 250; i++)
        premade_items_used[i] = 0;
}

/* Puts each wizard's summoning circle at its fortress and sets the research the Spell of
   Mastery takes, 3000 less for a wizard with 11 books of one realm. */
void far Set_Summoning_Circle_And_Mastery(void)
{
    register int i;
    for (i = 0; i < num_players; i++) {
        wizard_records[i].summoning_circle_plane = wizard_fortresses[i].plane;
        wizard_records[i].summoning_circle_x = wizard_fortresses[i].x;
        wizard_records[i].summoning_circle_y = wizard_fortresses[i].y;
        wizard_records[i].spell_of_mastery_research = spell_data[213].research_cost;
        if (wizard_records[i].spell_books[0] == 11 || wizard_records[i].spell_books[1] == 11 ||
            wizard_records[i].spell_books[2] == 11 || wizard_records[i].spell_books[3] == 11 ||
            wizard_records[i].spell_books[4] == 11)
            wizard_records[i].spell_of_mastery_research -= 3000;
    }
}

/*
 * For each player picks the two highest f_5A traits into f_4C4/f_4C6; for the AI players also
 * grants starting f_264 spells by the top trait and draws f_18/f_1A by Roll_Die from
 * personality_weights/objective_weights weights adjusted by the f_64..f_73 flags.
 */
void far FUN_M45D32(void)
{
    int best;
    int a;
    int b;
    int first;
    int second;
    int remaining;
    int total;
    int w1[6];
    int w2[6];
    int i;
    int p;

    first = 0;
    best = wizard_records[0].spell_books[0];
    for (i = 1; i < 5; i++) {
        if (wizard_records[0].spell_books[i] > best) {
            first = i;
            best = wizard_records[0].spell_books[i];
        }
    }
    second = 0;
    best = wizard_records[0].spell_books[0];
    for (i = 1; i < 5; i++) {
        if (wizard_records[0].spell_books[i] > best && first != i) {
            second = i;
            best = wizard_records[0].spell_books[i];
        }
    }
    if (wizard_records[0].spell_books[second] == 0) second = first;
    wizard_records[0].primary_realm = first;
    wizard_records[0].secondary_realm = second;
    for (p = 1; p < num_players; p++) {
        first = 0;
        best = wizard_records[p].spell_books[0];
        for (i = 1; i < 5; i++) {
            if (wizard_records[p].spell_books[i] > best) {
                first = i;
                best = wizard_records[p].spell_books[i];
            }
        }
        switch (first) {
        case 0: wizard_records[p].spell_status[0][8] = 2; break;
        case 3: wizard_records[p].spell_status[3][8] = 2; break;
        case 4: wizard_records[p].spell_status[4][5] = 2; break;
        case 2: wizard_records[p].spell_status[2][3] = 2; break;
        case 1: wizard_records[p].spell_status[1][8] = 2; break;
        }
        if (game_difficulty >= 3) {
            switch (first) {
            case 0:
                if (wizard_records[p].spell_status[0][19] == 0) wizard_records[p].spell_status[0][19] = 1;
                break;
            case 3:
                if (wizard_records[p].spell_status[0][15] == 0) wizard_records[p].spell_status[3][15] = 1;
                break;
            case 4:
                if (wizard_records[p].spell_status[0][19] == 0) wizard_records[p].spell_status[4][19] = 1;
                break;
            case 2:
                if (wizard_records[p].spell_status[0][19] == 0) wizard_records[p].spell_status[2][19] = 1;
                break;
            case 1:
                if (wizard_records[p].spell_status[0][19] == 0) wizard_records[p].spell_status[1][19] = 1;
                break;
            }
        }
        second = 0;
        best = wizard_records[p].spell_books[0];
        for (i = 1; i < 5; i++) {
            if (wizard_records[p].spell_books[i] > best && first != i) {
                second = i;
                best = wizard_records[p].spell_books[i];
            }
        }
        if (wizard_records[p].spell_books[second] == 0) second = first;
        wizard_records[p].primary_realm = first;
        wizard_records[p].secondary_realm = second;
        for (i = 0; i < 6; i++) w1[i] = personality_weights[first][i];
        for (i = 0; i < 5; i++) w2[i] = objective_weights[first][i];
        if (wizard_records[p].warlord == 1) {
            w1[1] += 2;
            w1[2] += 3;
            w2[1] += 2;
            w2[4] += 3;
        }
        if (wizard_records[p].chaos_mastery == 1) {
            w1[3] += 3;
            w2[2]++;
        }
        if (wizard_records[p].nature_mastery == 1) {
            w1[4] += 3;
            w2[2]++;
        }
        if (wizard_records[p].infernal_power == 1) w1[0] += 4;
        if (wizard_records[p].divine_power == 1) w1[5] += 4;
        if (wizard_records[p].channeler == 1) w1[2] += 2;
        if (wizard_records[p].alchemy == 1) w2[3] += 2;
        if (wizard_records[p].archmage == 1) w2[2] += 4;
        if (wizard_records[p].myrran == 1) w2[4] += 4;
        if (wizard_records[p].conjurer == 1) w2[1] += 3;
        if (first == 3) w1[0] = 0;
        if (first == 4) w1[5] = 0;
        total = 0;
        for (i = 0; i < 6; i++) total += w1[i];
        remaining = Roll_Die(total);
        a = 0;
        remaining -= w1[0];
        while (remaining > 0 && a < 5) {
            a++;
            remaining -= w1[a];
        }
        total = 0;
        for (i = 0; i < 5; i++) total += w2[i];
        remaining = Roll_Die(total);
        b = 0;
        remaining -= w2[0];
        while (remaining > 0 && b < 4) {
            b++;
            remaining -= w2[b];
        }
        wizard_records[p].personality = a;
        wizard_records[p].objective = b;
    }
}

/* Clears each wizard's AI timers and sets to -1 its peace turns toward every wizard, its
   target_wizard_idx (none) and the unknown f_4B6, f_4B8 and f_4BC. */
void far Init_Wizard_AI_State(void)
{
    register int i, j;
    for (i = 0; i < num_players; i++) {
        wizard_records[i].hostility_timer = 0;
        wizard_records[i].ai_mode_timer = 0;
        wizard_records[i].power_distribution_timer = 0;
        for (j = 0; j < num_players; j++)
            wizard_records[i].peace_turns[j] = -1;
        wizard_records[i].f_4B6 = -1;
        wizard_records[i].f_4B8 = -1;
        wizard_records[i].target_wizard_idx = -1;
        wizard_records[i].f_4BC = -1;
    }
}

/* Gives each wizard its starting values: fame (10 if Famous), casting skill twice its spell
   books (plus 5 books with Archmage), an even power distribution, tax rate 2, no global
   enchantments, an empty vault and no heroes. */
void far Init_Wizard_Starting_Values(void)
{
    int i;
    int starting_skill;
    int j;

    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].famous == 1)
            wizard_records[i].fame = 10;
        else
            wizard_records[i].fame = 0;
        starting_skill = wizard_records[i].spell_books[0] + wizard_records[i].spell_books[1] + wizard_records[i].spell_books[2] +
            wizard_records[i].spell_books[3] + wizard_records[i].spell_books[4];
        if (wizard_records[i].archmage != 0) starting_skill += 5;
        starting_skill += starting_skill;
        wizard_records[i].skill = 0;
        wizard_records[i].skill_points = 0;
        while (wizard_records[i].skill < starting_skill) {
            wizard_records[i].skill_points++;
            wizard_records[i].skill = Calculate_Skill(i);
        }
        wizard_records[i].researching_spell = 0;
        wizard_records[i].mana = 0;
        wizard_records[i].research_left = 0;
        wizard_records[i].skill_percent = 33;
        wizard_records[i].mana_percent = 33;
        wizard_records[i].research_percent = 34;
        wizard_records[i].spell_status[5][12] = 3;
        wizard_records[i].casting_spell = 0;
        wizard_records[i].casting_cost_left = 0;
        wizard_records[i].enchantments[0] = 0;
        wizard_records[i].enchantments[1] = 0;
        wizard_records[i].enchantments[2] = 0;
        wizard_records[i].enchantments[3] = 0;
        wizard_records[i].enchantments[4] = 0;
        wizard_records[i].enchantments[5] = 0;
        wizard_records[i].enchantments[6] = 0;
        wizard_records[i].enchantments[7] = 0;
        wizard_records[i].enchantments[8] = 0;
        wizard_records[i].enchantments[9] = 0;
        wizard_records[i].enchantments[10] = 0;
        wizard_records[i].enchantments[11] = 0;
        wizard_records[i].enchantments[12] = 0;
        wizard_records[i].enchantments[13] = 0;
        wizard_records[i].enchantments[14] = 0;
        wizard_records[i].enchantments[15] = 0;
        wizard_records[i].enchantments[16] = 0;
        wizard_records[i].enchantments[17] = 0;
        wizard_records[i].enchantments[18] = 0;
        wizard_records[i].enchantments[19] = 0;
        wizard_records[i].volcanoes = 0;
        wizard_records[i].enchantments[22] = 0;
        wizard_records[i].tax_rate = 2;
        wizard_records[i].vault_items[0] = -1;
        wizard_records[i].vault_items[1] = -1;
        wizard_records[i].vault_items[2] = -1;
        wizard_records[i].vault_items[3] = -1;
        for (j = 0; j < 6; j++)
            wizard_records[i].heroes[j].unit_idx = -1;
    }
}

/*
 * Gives each AI player a distinct random wizard from the preset_wizards table (name, f_5A book
 * counts, f_64 retort), trims books and retorts by difficulty game_difficulty, adds random
 * books/retorts until a difficulty limit, retries the whole draw if too few or many have f_6D,
 * then assigns each AI a distinct f_16 realm.
 */
void far FUN_M465BE(void)
{
    int k;
    int found;
    int pick;
    int n;
    int roll;
    int total;
    int amt;
    int realm;
    int base;
    signed char *flags;
    int used[5];
    int limit;
    int cnt;
    int w[5];
    int m;
    int sum;
    int i;
    int j;

    for (j = 0; j < 5; j++) used[j] = 0;
    used[wizard_records[0].banner] = 1;
restart:
    for (i = 1; i < num_players; i++) {
    again:
        found = 0;
        pick = Roll_Die(14) - 1;
        for (k = 0; k < i; k++)
            if (wizard_records[k].portrait == pick) found = 1;
        if (found == 1) goto again;
        wizard_records[i].portrait = pick;
    }
    for (i = 1; i < num_players; i++)
        strcpy(wizard_records[i].name, preset_wizards[wizard_records[i].portrait].name);
    for (i = 1; i < num_players; i++) {
        wizard_records[i].spell_books[3] = preset_wizards[wizard_records[i].portrait].spell_books[0];
        wizard_records[i].spell_books[4] = preset_wizards[wizard_records[i].portrait].spell_books[3];
        wizard_records[i].spell_books[2] = preset_wizards[wizard_records[i].portrait].spell_books[4];
        wizard_records[i].spell_books[0] = preset_wizards[wizard_records[i].portrait].spell_books[2];
        wizard_records[i].spell_books[1] = preset_wizards[wizard_records[i].portrait].spell_books[1];
        if (Roll_Die(5) == 1 && game_difficulty > 2) Concentrate_Spell_Books(i);
        flags = &wizard_records[i].alchemy;
        for (j = 0; j < 18; j++) flags[j] = 0;
        if (preset_wizards[wizard_records[i].portrait].retort != -1)
            flags[preset_wizards[wizard_records[i].portrait].retort] = 1;
    }
    for (i = 1; i < num_players; i++) {
        switch (game_difficulty) {
        case 0: n = 0; break;
        case 1: n = 0; break;
        case 2: n = Roll_Die(3); break;
        case 3: n = Roll_Die(3) + Roll_Die(3); break;
        case 4: n = Roll_Die(5) + Roll_Die(5); break;
        case 5: n = Roll_Die(8) + Roll_Die(8); break;
        }
        flags = &wizard_records[i].alchemy;
        for (j = 0; j < n; j++) {
            roll = Roll_Die(6);
            switch (roll) {
            case 1:
                if (wizard_records[i].spell_books[3] > 1) wizard_records[i].spell_books[3]--;
                break;
            case 2:
                if (wizard_records[i].spell_books[4] > 1) wizard_records[i].spell_books[4]--;
                break;
            case 3:
                if (wizard_records[i].spell_books[2] > 1) wizard_records[i].spell_books[2]--;
                break;
            case 4:
                if (wizard_records[i].spell_books[0] > 1) wizard_records[i].spell_books[0]--;
                break;
            case 5:
                if (wizard_records[i].spell_books[1] > 1) wizard_records[i].spell_books[1]--;
                break;
            case 6:
                flags = &wizard_records[i].alchemy;
                for (k = 0; k < 18; k++) flags[j] = 0;
                break;
            }
        }
    }
    for (i = 1; i < num_players; i++) {
        flags = &wizard_records[i].alchemy;
        total = wizard_records[i].spell_books[3] + wizard_records[i].spell_books[4] + wizard_records[i].spell_books[0] +
                wizard_records[i].spell_books[2] + wizard_records[i].spell_books[1];
        base = total;
        for (j = 0; j < 18; j++) {
            if (flags[j] != 0) {
                if (j == 9) total += 3;
                else if (j == 1 || j == 5 || j == 6 || j == 13 || j == 8) total += 2;
                else total++;
            }
        }
        limit = 11;
        if (game_difficulty == 3) limit = 13;
        if (game_difficulty == 4) limit = 15;
        while (total < limit) {
            roll = Roll_Die(8);
            amt = Roll_Die(4) + 1;
            if (amt + total > limit) amt = limit - total;
            if (amt + base > 12) amt = 12 - base;
            if (amt <= 0) roll = 6;
            if (roll == 6) amt = 1;
            switch (roll) {
            case 1:
                if (wizard_records[i].spell_books[3] < 11 && wizard_records[i].spell_books[4] == 0)
                    wizard_records[i].spell_books[3] += amt;
                if (wizard_records[i].spell_books[3] > 11) wizard_records[i].spell_books[3] = 11;
                break;
            case 2:
                if (wizard_records[i].spell_books[4] < 11 && wizard_records[i].spell_books[3] == 0)
                    wizard_records[i].spell_books[4] += amt;
                if (wizard_records[i].spell_books[4] > 11) wizard_records[i].spell_books[4] = 11;
                break;
            case 3:
                if (wizard_records[i].spell_books[0] < 11) wizard_records[i].spell_books[0] += amt;
                if (wizard_records[i].spell_books[0] > 11) wizard_records[i].spell_books[0] = 11;
                break;
            case 4:
                if (wizard_records[i].spell_books[1] < 11) wizard_records[i].spell_books[1] += amt;
                if (wizard_records[i].spell_books[1] > 11) wizard_records[i].spell_books[1] = 11;
                break;
            case 5:
                if (wizard_records[i].spell_books[2] < 11) wizard_records[i].spell_books[2] += amt;
                if (wizard_records[i].spell_books[2] > 11) wizard_records[i].spell_books[2] = 11;
                break;
            case 6:
            case 7:
            case 8:
                amt = Roll_Die(18) - 1;
                if (amt >= 2 && amt <= 6) {
                    for (m = 0; m <= 4; m++) w[m] = wizard_records[i].spell_books[m];
                    if (wizard_records[i].chaos_mastery > 0) w[2] = 0;
                    if (wizard_records[i].nature_mastery > 0) w[0] = 0;
                    if (wizard_records[i].sorcery_mastery > 0) w[1] = 0;
                    if (wizard_records[i].divine_power > 0 || limit - 2 < total) w[3] = 0;
                    if (wizard_records[i].infernal_power > 0 || limit - 2 < total) w[4] = 0;
                    sum = 0;
                    for (m = 0; m <= 4; m++) sum += w[m];
                    if (sum > 0) {
                        amt = Pick_By_Weight(w, 5) + 2;
                        if (amt == 2) amt = 3;
                        else if (amt == 3) amt = 4;
                        else if (amt == 4) amt = 2;
                        else if (amt == 5) amt = 6;
                        else if (amt == 6) amt = 5;
                        flags[amt] = 1;
                    }
                } else if (amt == 1 || amt == 8 || amt == 13) {
                    if (limit - 1 > total) flags[amt] = 1;
                } else if (amt == 9) {
                    if (limit - 2 > total) flags[amt] = 1;
                } else {
                    flags[amt] = 1;
                }
                break;
            }
            total = wizard_records[i].spell_books[3] + wizard_records[i].spell_books[4] + wizard_records[i].spell_books[0] +
                    wizard_records[i].spell_books[2] + wizard_records[i].spell_books[1];
            base = total;
            for (j = 0; j < 18; j++) {
                if (flags[j] != 0) {
                    if (j == 9) total += 3;
                    else if (j == 1 || j == 5 || j == 6 || j == 13 || j == 8) total += 2;
                    else total++;
                }
            }
        }
    }
    cnt = 0;
    for (j = 1; j < num_players; j++)
        if (wizard_records[j].myrran != 0) cnt++;
    if ((cnt < 1 || cnt > 2) && game_difficulty > 2 && num_players > 3) {
        goto restart;
        preset_wizards[7].retort = -1;
        preset_wizards[7].spell_books[4] = 7;
    }
    for (i = 1; i < num_players; i++) {
        if (wizard_records[i].spell_books[0] > 3 && used[1] == 0) {
            wizard_records[i].banner = 1;
            used[1] = 1;
        } else if (wizard_records[i].spell_books[2] > 3 && used[3] == 0) {
            wizard_records[i].banner = 3;
            used[3] = 1;
        } else if (wizard_records[i].spell_books[1] > 3 && used[0] == 0) {
            wizard_records[i].banner = 0;
            used[0] = 1;
        } else if (wizard_records[i].spell_books[4] > 3 && used[2] == 0) {
            wizard_records[i].banner = 2;
            used[2] = 1;
        } else {
        pick_realm:
            realm = Roll_Die(5) - 1;
            if (used[realm] == 1) goto pick_realm;
            used[realm] = 1;
            wizard_records[i].banner = realm;
        }
    }
}

/*
 * For each player clears f_264 and fills it per realm from the f_5A book counts: all of a realm at
 * 11, else the starting_spells picks plus Roll_Die draws for the four tiers; realm 5 gets fixed
 * entries, more if f_75 is set.
 */
void far FUN_M46FA6(void)
{
    int w;
    int r;
    int k;
    int n;
    int pick;
    int m;
    int cnt;
    int taken[10];
    int i;

    for (w = 0; w < num_players; w++) {
        for (r = 0; r < 6; r++)
            for (k = 0; k < 40; k++)
                wizard_records[w].spell_status[r][k] = 0;
        for (r = 0; r < 6; r++) {
            if (r == 5) {
                wizard_records[w].spell_status[r][0] = 1;
                wizard_records[w].spell_status[r][1] = 1;
                wizard_records[w].spell_status[r][2] = 1;
                wizard_records[w].spell_status[r][3] = 1;
                wizard_records[w].spell_status[r][4] = 1;
                wizard_records[w].spell_status[r][5] = 1;
                wizard_records[w].spell_status[r][6] = 1;
                wizard_records[w].spell_status[r][7] = 1;
                wizard_records[w].spell_status[r][8] = 1;
                wizard_records[w].spell_status[r][9] = 1;
                wizard_records[w].spell_status[r][10] = 1;
                wizard_records[w].spell_status[r][11] = 1;
                wizard_records[w].spell_status[r][13] = 2;
            } else if (wizard_records[w].spell_books[r] != 0) {
                if (wizard_records[w].spell_books[r] == 11) {
                    for (i = 0; i < 40; i++)
                        wizard_records[w].spell_status[r][i] = 1;
                    switch (r) {
                    case 0:
                        for (m = 0; m < 10; m++)
                            wizard_records[w].spell_status[r][m] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].nature_uncommon_rare_spells[0] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].nature_uncommon_rare_spells[1] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].nature_uncommon_rare_spells[2] - 1) % 40] = 2;
                        break;
                    case 4:
                        for (m = 0; m < 10; m++)
                            wizard_records[w].spell_status[r][m] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].death_uncommon_rare_spells[0] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].death_uncommon_rare_spells[1] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].death_uncommon_rare_spells[2] - 1) % 40] = 2;
                        break;
                    case 2:
                        for (m = 0; m < 10; m++)
                            wizard_records[w].spell_status[r][m] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].chaos_uncommon_rare_spells[0] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].chaos_uncommon_rare_spells[1] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].chaos_uncommon_rare_spells[2] - 1) % 40] = 2;
                        break;
                    case 3:
                        for (m = 0; m < 10; m++)
                            wizard_records[w].spell_status[r][m] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].life_uncommon_rare_spells[0] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].life_uncommon_rare_spells[1] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].life_uncommon_rare_spells[2] - 1) % 40] = 2;
                        break;
                    case 1:
                        for (m = 0; m < 10; m++)
                            wizard_records[w].spell_status[r][m] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].sorcery_uncommon_rare_spells[0] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].sorcery_uncommon_rare_spells[1] - 1) % 40] = 2;
                        wizard_records[w].spell_status[r][(starting_spells[w].sorcery_uncommon_rare_spells[2] - 1) % 40] = 2;
                        break;
                    }
                } else {
                    for (i = 0; i < 10; i++)
                        taken[i] = 0;
                    switch (wizard_records[w].spell_books[r]) {
                    case 1: n = 3; break;
                    case 2: n = 5; break;
                    case 3: n = 6; break;
                    case 4: n = 7; break;
                    case 5: n = 8; break;
                    case 6: n = 9; break;
                    case 7: n = 10; break;
                    case 8: n = 10; break;
                    case 9: n = 10; break;
                    case 10: n = 10; break;
                    }
                    switch (r) {
                    case 0:
                        for (i = 0; i < wizard_records[w].spell_books[r] - 1; i++)
                            wizard_records[w].spell_status[r][(starting_spells[w].nature_common_spells[i] - 1) % 40] = 2;
                        break;
                    case 3:
                        for (i = 0; i < wizard_records[w].spell_books[r] - 1; i++)
                            wizard_records[w].spell_status[r][(starting_spells[w].life_common_spells[i] - 1) % 40] = 2;
                        break;
                    case 4:
                        for (i = 0; i < wizard_records[w].spell_books[r] - 1; i++)
                            wizard_records[w].spell_status[r][(starting_spells[w].death_common_spells[i] - 1) % 40] = 2;
                        break;
                    case 2:
                        for (i = 0; i < wizard_records[w].spell_books[r] - 1; i++)
                            wizard_records[w].spell_status[r][(starting_spells[w].chaos_common_spells[i] - 1) % 40] = 2;
                        break;
                    case 1:
                        for (i = 0; i < wizard_records[w].spell_books[r] - 1; i++)
                            wizard_records[w].spell_status[r][(starting_spells[w].sorcery_common_spells[i] - 1) % 40] = 2;
                        break;
                    }
                    for (cnt = wizard_records[w].spell_books[r] - 1; cnt < n; ) {
                        i = Roll_Die(10) - 1;
                        if (wizard_records[w].spell_status[r][i] == 0)
                            wizard_records[w].spell_status[r][i] = 1;
                        cnt = 0;
                        for (i = 0; i < 10; i++)
                            if (wizard_records[w].spell_status[r][i] != 0)
                                cnt++;
                    }
                    if (wizard_records[w].spell_books[r] > 7) {
                        for (i = 0; i < 10; i++)
                            wizard_records[w].spell_status[r][i + 10] = 1;
                    } else {
                        for (i = 0; i < 10; i++)
                            taken[i] = 0;
                        switch (wizard_records[w].spell_books[r]) {
                        case 1: n = 1; break;
                        case 2: n = 2; break;
                        case 3: n = 3; break;
                        case 4: n = 4; break;
                        case 5: n = 5; break;
                        case 6: n = 6; break;
                        case 7: n = 8; break;
                        case 8: n = 10; break;
                        case 9: n = 10; break;
                        case 10: n = 10; break;
                        }
                        for (i = 0; i < n; i++) {
                        pick10:
                            pick = Roll_Die(10) - 1;
                            if (taken[pick] == 1) goto pick10;
                            taken[pick] = 1;
                        }
                        for (i = 0; i < 10; i++)
                            if (taken[i] == 1)
                                wizard_records[w].spell_status[r][i + 10] = 1;
                    }
                    if (wizard_records[w].spell_books[r] > 9) {
                        for (i = 0; i < 10; i++)
                            wizard_records[w].spell_status[r][i + 20] = 1;
                    } else {
                        for (i = 0; i < 10; i++)
                            taken[i] = 0;
                        switch (wizard_records[w].spell_books[r]) {
                        case 1: n = 0; break;
                        case 2: n = 1; break;
                        case 3: n = 2; break;
                        case 4: n = 3; break;
                        case 5: n = 4; break;
                        case 6: n = 5; break;
                        case 7: n = 6; break;
                        case 8: n = 7; break;
                        case 9: n = 9; break;
                        }
                        for (i = 0; i < n; i++) {
                        pick20:
                            pick = Roll_Die(10) - 1;
                            if (taken[pick] == 1) goto pick20;
                            taken[pick] = 1;
                        }
                        for (i = 0; i < 10; i++)
                            if (taken[i] == 1)
                                wizard_records[w].spell_status[r][i + 20] = 1;
                    }
                    if (wizard_records[w].spell_books[r] > 9) {
                        for (i = 0; i < 10; i++)
                            wizard_records[w].spell_status[r][i + 30] = 1;
                    } else {
                        for (i = 0; i < 10; i++)
                            taken[i] = 0;
                        switch (wizard_records[w].spell_books[r]) {
                        case 1: n = 0; break;
                        case 2: n = 0; break;
                        case 3: n = 1; break;
                        case 4: n = 2; break;
                        case 5: n = 3; break;
                        case 6: n = 4; break;
                        case 7: n = 5; break;
                        case 8: n = 6; break;
                        case 9: n = 7; break;
                        }
                        for (i = 0; i < n; i++) {
                        pick30:
                            pick = Roll_Die(10) - 1;
                            if (taken[pick] == 1) goto pick30;
                            taken[pick] = 1;
                        }
                        for (i = 0; i < 10; i++)
                            if (taken[i] == 1)
                                wizard_records[w].spell_status[r][i + 30] = 1;
                    }
                }
            }
        }
        wizard_records[w].spell_status[5][0] = 2;
        if (wizard_records[w].artificer != 0) {
            wizard_records[w].spell_status[5][6] = 2;
            wizard_records[w].spell_status[5][10] = 2;
        }
    }
}

/* Starts a new game's random events: none under way, the last event's turn set to 50. */
void far Init_Random_Events(void)
{
    random_events->last_event_turn = 50;
    random_events->meteor_status = 0;
    random_events->gift_status = 0;
    random_events->disjunction_status = 0;
    random_events->marriage_status = 0;
    random_events->earthquake_status = 0;
    random_events->pirates_status = 0;
    random_events->plague_status = 0;
    random_events->rebellion_status = 0;
    random_events->donation_status = 0;
    random_events->depletion_status = 0;
    random_events->new_mine_status = 0;
    random_events->population_boom_status = 0;
    random_events->good_moon_status = 0;
    random_events->bad_moon_status = 0;
    random_events->red_conjunction_status = 0;
    random_events->green_conjunction_status = 0;
    random_events->blue_conjunction_status = 0;
    random_events->mana_short_status = 0;
}

/* Rolls each wizard's heroes for a new game: from each hero type's template, its hero
   abilities, Caster rank and spells, with its random picks drawn; every hero for hire at level 0. */
void far Init_Hero_Stats(void)
{
    int player;
    int hero_type;
    int caster;
    int mage_picks;
    int any_picks;
    long abilities;
    register int fighter_picks;

    for (player = 0; player < 5; player++) {
        for (hero_type = 0; hero_type < 35; hero_type++) {
            hero_stats[player][hero_type].level = 0;
            fighter_picks = 0;
            mage_picks = 0;
            any_picks = 0;
            switch (hero_templates[hero_type].random_ability_kind) {
            case 0: fighter_picks = hero_templates[hero_type].random_abilities; break;
            case 1: mage_picks = hero_templates[hero_type].random_abilities; break;
            case 2: any_picks = hero_templates[hero_type].random_abilities; break;
            }
            abilities = hero_templates[hero_type].abilities;
            caster = hero_templates[hero_type].caster;
            if (any_picks > 0) {
                fighter_picks = any_picks;
                mage_picks = any_picks;
            }
            /* each pick spends one of both counts; a fighter ability needs a fighter pick left, a
               mage ability a mage pick; picking an ability the hero has upgrades it to its super form
               ("abilities = abilities | ..." because ^= and |= compile differently) */
            while (fighter_picks > 0 || mage_picks > 0) {
                switch (Roll_Die(14)) {
                case 1:  /* Leadership */
                    if (!(abilities & 2) && fighter_picks > 0) {
                        if (abilities & 1) {
                            abilities = abilities ^ 1;
                            abilities = abilities | 2;
                        } else
                            abilities = abilities | 1;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 2:  /* Legendary */
                    if (!(abilities & 0x10) && fighter_picks > 0) {
                        if (abilities & 8) {
                            abilities = abilities ^ 8;
                            abilities = abilities | 0x10;
                        } else
                            abilities = abilities | 8;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 3:  /* Armsmaster */
                    if (!(abilities & 0x400) && fighter_picks > 0) {
                        if (abilities & 0x200) {
                            abilities = abilities ^ 0x200;
                            abilities = abilities | 0x400;
                        } else
                            abilities = abilities | 0x200;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 4:  /* Blademaster */
                    if (!(abilities & 0x80) && fighter_picks > 0) {
                        if (abilities & 0x40) {
                            abilities = abilities ^ 0x40;
                            abilities = abilities | 0x80;
                        } else
                            abilities = abilities | 0x40;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 5:  /* Might */
                    if (!(abilities & 0x10000L) && fighter_picks > 0) {
                        if (abilities & 0x8000L) {
                            abilities = abilities ^ 0x8000L;
                            abilities = abilities | 0x10000L;
                        } else
                            abilities = abilities | 0x8000L;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 6:  /* Constitution */
                    if (!(abilities & 0x2000) && fighter_picks > 0) {
                        if (abilities & 0x1000) {
                            abilities = abilities ^ 0x1000;
                            abilities = abilities | 0x2000;
                        } else
                            abilities = abilities | 0x1000;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 7:  /* Arcane Power, not for the Knight; super only with a magical ranged attack */
                    if (!(abilities & 0x80000L) && mage_picks > 0 && hero_type != 31) {
                        if ((abilities & 0x40000L) && magic_exe_unit_types[hero_type].ranged_attack_type >= 31 && magic_exe_unit_types[hero_type].ranged_attack_type <= 38) {
                            abilities = abilities ^ 0x40000L;
                            abilities = abilities | 0x80000L;
                        } else
                            abilities = abilities | 0x40000L;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 8:  /* Prayermaster */
                    if (!(abilities & 0x2000000L) && mage_picks > 0) {
                        if (abilities & 0x1000000L) {
                            abilities = abilities ^ 0x1000000L;
                            abilities = abilities | 0x2000000L;
                        } else
                            abilities = abilities | 0x1000000L;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 9:  /* Caster */
                    if (mage_picks > 0) {
                        caster++;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 10:  /* Noble, not for the Chosen */
                    if (!(abilities & 0x20000000L) && hero_type != 34) {
                        abilities = abilities | 0x20000000L;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 11:  /* Charmed, not for a hero with Magic Immunity */
                    if (!(abilities & 0x10000000L) && !(magic_exe_unit_types[hero_type].immunities & 0x20)) {
                        abilities = abilities | 0x10000000L;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 12:  /* Lucky; the original has no break here, so the roll goes on to Agility */
                    if (!(abilities & 0x8000000L)) {
                        abilities = abilities | 0x8000000L;
                        fighter_picks--;
                        mage_picks--;
                    }
                case 13:  /* Agility */
                    if (!(abilities & 0x4000000L) && fighter_picks > 0) {
                        if (abilities & 0x80000000L) {
                            abilities = abilities ^ 0x80000000L;
                            abilities = abilities | 0x4000000L;
                        } else
                            abilities = abilities | 0x80000000L;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 14:  /* Sage */
                    if (!(abilities & 0x400000L) && mage_picks > 0) {
                        if (abilities & 0x200000L) {
                            abilities = abilities ^ 0x200000L;
                            abilities = abilities | 0x400000L;
                        } else
                            abilities = abilities | 0x200000L;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                }
            }
            hero_stats[player][hero_type].abilities = abilities;
            hero_stats[player][hero_type].caster = caster;
            hero_stats[player][hero_type].spells[0] = hero_templates[hero_type].spell_1;
            hero_stats[player][hero_type].spells[1] = hero_templates[hero_type].spell_2;
            hero_stats[player][hero_type].spells[2] = hero_templates[hero_type].spell_3;
            hero_stats[player][hero_type].spells[3] = hero_templates[hero_type].spell_4;
        }
    }
}

/* Empties the End of Turn Summary's logs, ready for the events of a new turn. */
void far Clear_End_Of_Turn_Summary(void)
{
    magic_exe_num_disbanded_units = 0;
    magic_exe_num_killed_units = 0;
    magic_num_unit_spells_dissipated = 0;
    magic_num_city_spells_dissipated = 0;
    magic_global_spells_dissipated = 0;
    magic_exe_num_grown_cities = 0;
    magic_exe_num_city_deaths = 0;
    magic_destroyed_buildings_count = 0;
    magic_exe_num_deserted_outposts = 0;
    magic_exe_num_grown_outposts = 0;
}

/* Fills slots[3] with the item slots of hero unit type unit_type by its slot kind, as FUN_A66D0
   does; a slot is 1 sword, 2 bow, 3 sword or stave, 4 stave, 5 armor, 6 misc. */
void far Get_Hero_Item_Slots(register int unit_type, register int *slots)
{
    if (magic_exe_unit_types[unit_type].building_2_or_slots == 2) {
        slots[0] = 3;
        slots[1] = 5;
        slots[2] = 6;
    } else if (magic_exe_unit_types[unit_type].building_2_or_slots == 3) {
        slots[0] = 4;
        slots[1] = 6;
        slots[2] = 6;
    } else if (magic_exe_unit_types[unit_type].building_2_or_slots == 1) {
        slots[0] = 2;
        slots[1] = 5;
        slots[2] = 6;
    } else {
        slots[0] = 1;
        slots[1] = 5;
        slots[2] = 6;
    }
}

/* Gathers a computer wizard's spell books into fewer realms: for each pair of realms in turn
   (Death or Life against Chaos, Nature, Sorcery; Sorcery against Chaos, Nature) that the wizard
   both holds, a coin flip moves all the books of one realm into the other. */
void far Concentrate_Spell_Books(int player)
{
    /* spell_books by realm: 0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death */
    if (wizard_records[player].spell_books[4] != 0 && wizard_records[player].spell_books[2] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[4] += wizard_records[player].spell_books[2];
            wizard_records[player].spell_books[2] = 0;
        } else {
            wizard_records[player].spell_books[2] += wizard_records[player].spell_books[4];
            wizard_records[player].spell_books[4] = 0;
        }
    }
    if (wizard_records[player].spell_books[4] != 0 && wizard_records[player].spell_books[0] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[4] += wizard_records[player].spell_books[0];
            wizard_records[player].spell_books[0] = 0;
        } else {
            wizard_records[player].spell_books[0] += wizard_records[player].spell_books[4];
            wizard_records[player].spell_books[4] = 0;
        }
    }
    if (wizard_records[player].spell_books[4] != 0 && wizard_records[player].spell_books[1] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[4] += wizard_records[player].spell_books[1];
            wizard_records[player].spell_books[1] = 0;
        } else {
            wizard_records[player].spell_books[1] += wizard_records[player].spell_books[4];
            wizard_records[player].spell_books[4] = 0;
        }
    }
    if (wizard_records[player].spell_books[3] != 0 && wizard_records[player].spell_books[2] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[3] += wizard_records[player].spell_books[2];
            wizard_records[player].spell_books[2] = 0;
        } else {
            wizard_records[player].spell_books[2] += wizard_records[player].spell_books[3];
            wizard_records[player].spell_books[3] = 0;
        }
    }
    if (wizard_records[player].spell_books[3] != 0 && wizard_records[player].spell_books[0] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[3] += wizard_records[player].spell_books[0];
            wizard_records[player].spell_books[0] = 0;
        } else {
            wizard_records[player].spell_books[0] += wizard_records[player].spell_books[3];
            wizard_records[player].spell_books[3] = 0;
        }
    }
    if (wizard_records[player].spell_books[3] != 0 && wizard_records[player].spell_books[1] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[3] += wizard_records[player].spell_books[1];
            wizard_records[player].spell_books[1] = 0;
        } else {
            wizard_records[player].spell_books[1] += wizard_records[player].spell_books[3];
            wizard_records[player].spell_books[3] = 0;
        }
    }
    if (wizard_records[player].spell_books[1] != 0 && wizard_records[player].spell_books[2] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[1] += wizard_records[player].spell_books[2];
            wizard_records[player].spell_books[2] = 0;
        } else {
            wizard_records[player].spell_books[2] += wizard_records[player].spell_books[1];
            wizard_records[player].spell_books[1] = 0;
        }
    }
    if (wizard_records[player].spell_books[1] != 0 && wizard_records[player].spell_books[0] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[1] += wizard_records[player].spell_books[0];
            wizard_records[player].spell_books[0] = 0;
        } else {
            wizard_records[player].spell_books[0] += wizard_records[player].spell_books[1];
            wizard_records[player].spell_books[1] = 0;
        }
    }
}

/* Returns the casting skill that player's skill points give: each point of skill costs two
   points more than the last (2, 4, 6, ...); Archmage adds 10. */
int far Calculate_Skill(register int player)
{
    register int step = 0;
    register int skill = 0;
    long points = 0;

    while (wizard_records[player].skill_points > points) {
        skill++;
        step += 2;
        points += step;
    }
    if (wizard_records[player].archmage > 0)
        skill += 10;
    return skill;
}

/* Picks one of count choices at random, each as likely as its weight; returns 0 if all weigh
   nothing. Halves every weight, in the caller's array, until they sum to less than 512. */
int far Pick_By_Weight(int *weight_list, int count)
{
    int i, remaining, pick, j;
    register int *weights = weight_list;
    register unsigned total;

restart:
    total = 0;
    for (i = 0; i < count; i++) {
        total += weights[i];
        if (total >= 512) {
            for (j = 0; j < count; j++)
                weights[j] = (unsigned)weights[j] >> 1;
            goto restart;
        }
    }
    if (total == 0)
        return 0;
    remaining = Roll_Die(total) - weights[0];
    pick = 0;
    while (remaining > 0 && pick < count - 1) {
        pick++;
        remaining = remaining - weights[pick];  /* not -=, which compiles differently */
    }
    return pick;
}


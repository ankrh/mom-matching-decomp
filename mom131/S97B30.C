/* FUN_97B30: adds record unit_count to unit_list (type, side, x, y, z; type traits from unit_types), returning 0 when the table is full (950 for side != 0 / 980 unless src is 2000, or 1000); for a source 0..1999 in city_list it sets f_0E from its f_24/f_26/f_5B, f_17 by City_Weapon_Quality, uses up a charge (f_14) for types with unit_types f_1E bit 0x20 (returning 0 with a message if the source's square matches a wizard_fortresses entry), then applies the side's wizard_records f_64/f_482[11] and sets f_0C by Calc_Unit_Level; for src < -1 f_0E is level_experience[abs(src) - 1]; on success counts unit_count up and returns 1.
   FUN_98369: picks a random type for player p (kind 0: 1..0x22, 1: 1..0x18, 2: 0x18..0x21, falling back to kind 0) whose hero_stats f_00 is not negative, whose wizard_records f_5A[3]/f_5A[4] is positive for types 0x1B/0x1C/0x1D/0x20, and whose (unit_types f_0A - 100) / 10 is at most Wizard_Fame(p) (200 for mode 1), trying 10 times (100 for mode > 0) while unit_count + 1 < 1000; returns the type or -1.
   FUN_98918: returns 0 unless 0 <= n <= unit_count; else loads record n into *battle_unit by Load_Battle_Unit and returns its rating: Defense_Rating(f_0D * f_10 - f_39, f_05), plus twice Ranged_Attack_Rating(f_01, f_0D, f_1E | f_2A) when f_02 / 10 is at most 3 and f_02 is not -1, plus Melee_Attack_Rating(f_00, f_01 or 0, f_0D, f_1E | f_28, f_02 or -1), taking f_01/f_02 only when f_02 is at least 100.
   Calculate_Wizard_Skill: returns a wizard's casting skill from its skill points (the least n for which 2 + 4 + ... + 2n reaches them), plus 10 for Archmage.
   Calculate_Spell_Cost: returns a wizard's casting cost for a spell: its cost, half again for Nature and Life spells under any wizard's Evil Omens, five times overland for eligibility 0, 2 and 3, less Spell_Cost_Reduction's percent.
   Spell_Cost_Reduction: returns a wizard's casting cost reduction for a spell, in percent: 10 per spell book of its realm above 7, 15 for Nature, Sorcery or Chaos Mastery, 50 for Artificer on item creation, 25 for Conjurer on summoning, 25 for Runemaster on Arcane.
   Count_Wizard_Heroes: returns how many heroes a wizard has.
   Count_Dead_Heroes: returns how many of a wizard's heroes are dead (hero_stats level negative, but not -20).
   Calculate_Unit_Movement: returns a unit's movement in half moves: its type's, at least 3 moves with Flight and 2 with Chaos Channels wings, one more with Endurance, plus its hero items' movement; a ship's is half again or halved by Wind Mastery, its owner's or another wizard's.
   Unit_Not_Fantastic_Or_Undead: returns 1 if a unit is neither fantastic nor undead (one Chaos Channels, Call Chaos or Black Channels may change), else 0.
   Power_Cheat: the PWR cheat: gives every wizard 10000 mana, gold and skill points and the casting skill they bring, and teaches every learnable spell; clears the human wizard's research choices and casts Detect Magic for them.
   Set_Unit_Type_Upkeep_And_Sounds: sets the gold upkeep of the hero and normal unit types to cost / 50 rounded up (none for each race's Spearmen), and every unit type's move and attack sounds.
   Remove_City_Production_Reports: removes a city's production reports and renumbers those of the cities after it, as the city is removed from city_list (without rechecking the report moved into a removed one's place). */
#include "MOM.H"

int far FUN_97B30(int type, int side, int x, int y, int z, int src)
{
    int i;

    if (side != 0 && unit_count > 950 && src != 2000) return 0;
    if (src != 2000 && unit_count > 980) return 0;
    if (unit_count == 1000) return 0;
    unit_list[unit_count].x = x;
    unit_list[unit_count].y = y;
    unit_list[unit_count].plane = z;
    unit_list[unit_count].owner = side;
    unit_list[unit_count].movement = unit_types[type].movement;
    unit_list[unit_count].unit_type = type;
    unit_list[unit_count].hero_idx = -1;
    unit_list[unit_count].in_tower = 0;
    unit_list[unit_count].finished = 1;
    unit_list[unit_count].moves = 0;
    unit_list[unit_count].scouting = unit_types[type].scouting;
    unit_list[unit_count].dest_x = 0;
    unit_list[unit_count].dest_y = 0;
    unit_list[unit_count].order = 0;
    unit_list[unit_count].level = 0;
    unit_list[unit_count].experience = 0;
    unit_list[unit_count].damage = 0;
    unit_list[unit_count].draw_priority = 0;
    unit_list[unit_count].enchantments = 0;
    unit_list[unit_count].mutations = 0;
    unit_list[unit_count].f_10 = 0;
    unit_list[unit_count].road_turns_left = -1;
    if (src >= 0 && src < 2000) {
        if (city_list[src].buildings[5] == 1 || city_list[src].buildings[5] == 0)
            unit_list[unit_count].experience = level_experience[1];
        if (city_list[src].buildings[7] == 1 || city_list[src].buildings[7] == 0)
            unit_list[unit_count].experience = level_experience[2];
        if ((signed char)city_list[src].city_spells[0x18] > 0)
            unit_list[unit_count].experience = level_experience[3];
        unit_list[unit_count].mutations = City_Weapon_Quality(src);
        if (unit_types[type].abilities & 0x20) {
            city_list[src].population = city_list[src].population - 1;
            if (city_list[src].population == 0) {
                city_list[src].population_tens = 3;
                if (city_list[src].owner < num_players) {
                    for (i = 0; i < num_players; i++) {
                        if (city_list[src].x == wizard_fortresses[i].x
                            && city_list[src].y == wizard_fortresses[i].y
                            && city_list[src].plane == wizard_fortresses[i].plane) {
                            city_list[src].population = city_list[src].population + 1;
                            if (i == 0) {
                                FUN_08C3F("message", 0, message_buffer, 0xB, 1, 0x96);
                                FUN_CF636(message_buffer);
                            }
                            return 0;
                        }
                    }
                }
                FUN_3E82A(src);
            }
        }
        if (wizard_records[side].alchemy > 0 && unit_list[unit_count].mutations == 0)
            unit_list[unit_count].mutations = 1;
        if (wizard_records[side].enchantments[11] > 0 && !(unit_types[type].abilities & 1))
            FUN_A4DEF(unit_count);
        unit_list[unit_count].level = Calc_Unit_Level(unit_count);
    } else if (src < -1) {
        src = abs(src) - 1;
        unit_list[unit_count].experience = level_experience[src];
        unit_list[unit_count].level = Calc_Unit_Level(unit_count);
    }
    unit_count++;
    return 1;
}

/* Returns the wizard's casting skill: the least n whose 2 + 4 + ... + 2n reaches its skill
   points, plus 10 for Archmage. */
int far Calculate_Wizard_Skill(int player)
{
    int step;
    int skill;
    long points;

    step = 0;
    skill = 0;
    points = 0;
    while (wizard_records[player].skill_points > points) {
        skill++;
        step += 2;
        points += step;
    }
    if (wizard_records[player].archmage > 0) skill += 10;
    return skill;
}

/* Returns the wizard's casting cost for spell, in combat (in_combat 1) or overland (0): half again
   for Nature and Life spells under any wizard's Evil Omens, five times overland for eligibility
   0, 2 and 3, less Spell_Cost_Reduction's percent. */
int far Calculate_Spell_Cost(int player, int spell, int in_combat)
{
    int i;
    int evil_omens;
    int reduction;
    int cost;

    reduction = Spell_Cost_Reduction(player, spell);
    cost = spell_data[spell].cost;
    if (spell_data[spell].realm == 0 || spell_data[spell].realm == 3) {
        evil_omens = 0;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[1] > 0) evil_omens = 1;
        }
        if (evil_omens == 1) cost = cost * 3 / 2;
    }
    if ((spell_data[spell].eligibility == 0 || spell_data[spell].eligibility == 2 || spell_data[spell].eligibility == 3)
        && in_combat == 0)
        cost = cost * 5;
    cost -= (long)cost * reduction / 100;
    return cost;
}
/* Returns the percent the wizard's spell books above 7 in spell's realm, its masteries and
   Artificer (item creation), Conjurer (summoning) and Runemaster (Arcane) take off its cost. */
int far Spell_Cost_Reduction(int player, int spell)
{
    int extra_books;
    int spell_books;
    int percent;

    percent = 0;
    if (spell_data[spell].realm != 5)
        spell_books = wizard_records[player].spell_books[spell_data[spell].realm];
    else
        spell_books = 0;
    if (spell_books > 7) {
        extra_books = spell_books - 7;
        percent += extra_books * 10;
    }
    if (spell_data[spell].realm == 0 && wizard_records[player].nature_mastery > 0) percent += 15;
    if (spell_data[spell].realm == 1 && wizard_records[player].sorcery_mastery > 0) percent += 15;
    if (spell_data[spell].realm == 2 && wizard_records[player].chaos_mastery > 0) percent += 15;
    if (wizard_records[player].artificer > 0 && spell_data[spell].type == 11) percent += 50;
    if (wizard_records[player].conjurer > 0 && spell_data[spell].type == 0) percent += 25;
    if (spell_data[spell].realm == 5 && wizard_records[player].runemaster > 0) percent += 25;
    return percent;
}

/* Returns how many of its six hero places the wizard has filled. */
int far Count_Wizard_Heroes(int player)
{
    int heroes;
    int i;

    heroes = 0;
    for (i = 0; i < 6; i++) {
        if (wizard_records[player].heroes[i].unit_idx != -1) heroes++;
    }
    return heroes;
}

/* Returns how many of the wizard's 34 heroes are dead: hero_stats level negative, -20 being
   hired or gone. */
int far Count_Dead_Heroes(int player)
{
    int i;
    int dead;

    dead = 0;
    for (i = 0; i < 0x22; i++) {
        if (hero_stats[player][i].level < 0 && hero_stats[player][i].level != -20) dead++;
    }
    return dead;
}

int far FUN_98369(int p, int mode, int kind)
{
    int found;
    int limit;
    int tries;
    int maxTries;
    int i;

    tries = 0;
    if (mode > 0) maxTries = 100;
    else maxTries = 10;
    limit = Wizard_Fame(p);
    if (mode == 1) limit = 200;
    found = 0;
retry:
    if (unit_count + 1 < 1000) {
        do {
            tries++;
            if (kind == 0) i = FUN_0FFA8(0x22) - 1;
            else if (kind == 1) i = FUN_0FFA8(0x18) - 1;
            else i = FUN_0FFA8(10) + 0x17;
            if (hero_stats[p][i].level >= 0
                && ((i != 0x1B && i != 0x1C) || wizard_records[p].spell_books[3] > 0)
                && ((i != 0x1D && i != 0x20) || wizard_records[p].spell_books[4] > 0)
                && (unit_types[i].cost - 100) / 10 <= limit)
                found = 1;
        } while (found == 0 && tries < maxTries);
    }
    if (kind == 2 && found == 0) {
        kind = 0;
        goto retry;
    }
    if (found == 0) return -1;
    else return i;
}

/* Returns the unit's movement in half moves: its type's, at least 3 moves with Flight (0x20000)
   and 2 with Chaos Channels wings (mutation 8), a move more with Endurance (0x2000), plus its
   hero items' movement; a ship's is half again or halved as more wizards' Wind Mastery is its
   owner's or not. Enchantments and item powers share their bits. */
int far Calculate_Unit_Movement(int unit)
{
    int item_endurance;
    int item_movement;
    int wind_mastery;
    int *items;
    long enchantments;
    int i;
    int movement;

    item_movement = 0;
    item_endurance = 0;
    enchantments = 0;
    if (unit_list[unit].hero_idx > -1) {
        items = wizard_records[unit_list[unit].owner].heroes[unit_list[unit].hero_idx].items;
        for (i = 0; i < 3; i++) {
            if (items[i] > -1) {
                if ((long)(item_list[items[i]].powers & 0x2000) > 0) item_endurance = 1;
                enchantments = enchantments | item_list[items[i]].powers;
                item_movement += item_list[items[i]].movement;
            }
        }
    }
    movement = unit_types[unit_list[unit].unit_type].movement;
    enchantments = enchantments | unit_list[unit].enchantments;
    if (movement < 6 && (enchantments & 0x20000L)) movement = 6;
    if ((unit_list[unit].mutations & 8) && movement < 4) movement = 4;
    if ((enchantments & 0x2000) > 0 || item_endurance == 1) movement += 2;
    movement += item_movement;
    if (unit_types[unit_list[unit].unit_type].transport_capacity > 0) {
        wind_mastery = 0;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[4] > 0) {
                if (unit_list[unit].owner == i) wind_mastery++;
                else wind_mastery--;
            }
        }
        if (wind_mastery > 0) movement = movement * 3 / 2;
        if (wind_mastery < 0) movement = movement / 2;
    }
    return movement;
}

/* Returns 1 if the unit is neither fantastic (unit type ability 1) nor undead (mutation 0x20),
   as Chaos Channels and Call Chaos need (Black Channels takes undead too); else 0. */
int far Unit_Not_Fantastic_Or_Undead(int unit)
{
    int ok;

    ok = 1;
    if ((unit_types[unit_list[unit].unit_type].abilities & 1) || (unit_list[unit].mutations & 0x20)) ok = 0;
    return ok;
}

/* The PWR cheat of the magic screen: every wizard gets 10000 mana, gold and skill points, the
   skill they give, and every learnable spell; the human wizard loses its research choices and
   gets Detect Magic. */
void far Power_Cheat(void)
{
    int realm;
    int j;
    int i;

    for (i = 0; i < 8; i++) wizard_records[0].research_spells[i] = 0;
    for (i = 0; i < num_players; i++) {
        wizard_records[i].mana = 10000;
        wizard_records[i].gold = 10000;
        wizard_records[i].skill_points = 10000;
        wizard_records[i].skill = Calculate_Wizard_Skill(i);
        wizard_records[i].skill_left = wizard_records[i].skill;
        for (realm = 0; realm <= 5; realm++) {
            for (j = 0; j < 40; j++) {
                if (wizard_records[i].spell_status[realm][j] % 2 == 1)
                    wizard_records[i].spell_status[realm][j] = 2;
            }
        }
    }
    wizard_records[0].enchantments[22] = 1;     /* Detect Magic */
    wizard_records[0].researching_spell = 0;
}

/* Returns a unit type's combat rating, as the AI weighs a lair's guards: the Defense_Rating of
   all its figures' hit points, twice its Ranged_Attack_Rating (rocks, missiles, magic) and
   its Melee_Attack_Rating with any Thrown, Breath or Gaze (ranged attack type 100 and up). */
int far Unit_Type_Rating(int unit_type)
{
    int hit_points;     /* later the Thrown, Breath or Gaze range: one variable, as the bytes need */
    int rating;

    rating = 0;
    hit_points = unit_types[unit_type].hit_points * unit_types[unit_type].figures;
    rating += Defense_Rating(hit_points, unit_types[unit_type].defense);
    if (unit_types[unit_type].ranged_attack_type / 10 <= 3)
        rating += Ranged_Attack_Rating(unit_types[unit_type].range, unit_types[unit_type].figures,
                                       unit_types[unit_type].attack_flags) * 2;
    /* arguments are evaluated right to left: the last one sets the range passed second */
    rating += Melee_Attack_Rating(unit_types[unit_type].melee, hit_points, unit_types[unit_type].figures,
                                  unit_types[unit_type].attack_flags,
                                  unit_types[unit_type].ranged_attack_type >= 100
                                      ? (hit_points = unit_types[unit_type].range, unit_types[unit_type].ranged_attack_type)
                                      : (hit_points = 0, -1));
    return rating;
}

int far FUN_98918(int n)
{
    int v;
    int t;

    if (n < 0 || n > unit_count) return 0;
    v = 0;
    Load_Battle_Unit(n, battle_unit);
    t = battle_unit->figures * battle_unit->hit_points - battle_unit->front_figure_damage;
    v += Defense_Rating(t, battle_unit->defense);
    if (battle_unit->ranged_attack_type / 10 <= 3 && battle_unit->ranged_attack_type != -1)
        v += Ranged_Attack_Rating(battle_unit->range, battle_unit->figures, battle_unit->attack_flags | battle_unit->ranged_attack_flags) * 2;
    v += Melee_Attack_Rating(battle_unit->melee, t, battle_unit->figures, battle_unit->attack_flags | battle_unit->melee_attack_flags,
                   battle_unit->ranged_attack_type >= 100 ? (t = battle_unit->range, battle_unit->ranged_attack_type)
                                       : (t = 0, -1));
    return v;
}

/* Sets the gold upkeep of the heroes and normal unit types (all before the first fantastic one,
   0x9A) to cost / 50 rounded up, none for each race's Spearmen, and every unit type's sounds. */
void far Set_Unit_Type_Upkeep_And_Sounds(void)
{
    int unit_type;

    for (unit_type = 0; unit_type < 0x9A; unit_type++) {
        switch (unit_type) {
        /* the Spearmen of each of the 14 races */
        case 0x27: case 0x2E: case 0x39: case 0x42: case 0x4C: case 0x53: case 0x59:
        case 0x5F: case 0x68: case 0x72: case 0x78: case 0x7F: case 0x89: case 0x93:
            unit_types[unit_type].upkeep = 0;
            break;
        default:
            unit_types[unit_type].upkeep = (unit_types[unit_type].cost - 1) / 50 + 1;
        }
    }
    unit_types[0].sounds = 0x66;
    unit_types[1].sounds = 0x66;
    unit_types[2].sounds = 0x67;
    unit_types[3].sounds = 0x66;
    unit_types[4].sounds = 0x66;
    unit_types[5].sounds = 0x66;
    unit_types[6].sounds = 0x66;
    unit_types[7].sounds = 0x66;
    unit_types[8].sounds = 0x66;
    unit_types[9].sounds = 0x66;
    unit_types[10].sounds = 0x67;
    unit_types[11].sounds = 0x66;
    unit_types[12].sounds = 0x66;
    unit_types[13].sounds = 0x67;
    unit_types[14].sounds = 0x66;
    unit_types[15].sounds = 0x67;
    unit_types[16].sounds = 0x66;
    unit_types[17].sounds = 0x86;
    unit_types[18].sounds = 0x67;
    unit_types[19].sounds = 0x66;
    unit_types[20].sounds = 0x66;
    unit_types[21].sounds = 0x66;
    unit_types[22].sounds = 0x66;
    unit_types[23].sounds = 0x67;
    unit_types[24].sounds = 0x66;
    unit_types[25].sounds = 0x67;
    unit_types[26].sounds = 0x66;
    unit_types[27].sounds = 0x67;
    unit_types[28].sounds = 0x66;
    unit_types[29].sounds = 0x66;
    unit_types[30].sounds = 0x66;
    unit_types[31].sounds = 0x66;
    unit_types[32].sounds = 0x67;
    unit_types[33].sounds = 0x66;
    unit_types[34].sounds = 0x66;
    unit_types[35].sounds = 0x86;
    unit_types[36].sounds = 0x86;
    unit_types[37].sounds = 0x86;
    unit_types[38].sounds = 0x86;
    unit_types[39].sounds = 0x56;
    unit_types[40].sounds = 0x56;
    unit_types[41].sounds = 0x56;
    unit_types[42].sounds = 0x66;
    unit_types[43].sounds = 0x97;
    unit_types[44].sounds = 0x96;
    unit_types[45].sounds = 0x56;
    unit_types[46].sounds = 0x56;
    unit_types[47].sounds = 0x56;
    unit_types[48].sounds = 0x56;
    unit_types[49].sounds = 0x56;
    unit_types[50].sounds = 0x97;
    unit_types[51].sounds = 0x97;
    unit_types[52].sounds = 0x56;
    unit_types[53].sounds = 0x96;
    unit_types[54].sounds = 0x66;
    unit_types[55].sounds = 0x83;
    unit_types[56].sounds = 0x55;
    unit_types[57].sounds = 0x56;
    unit_types[58].sounds = 0x56;
    unit_types[59].sounds = 0x56;
    unit_types[60].sounds = 0x66;
    unit_types[61].sounds = 0x97;
    unit_types[62].sounds = 0x96;
    unit_types[63].sounds = 0x06;
    unit_types[64].sounds = 0x97;
    unit_types[65].sounds = 0x86;
    unit_types[66].sounds = 0x86;
    unit_types[67].sounds = 0x86;
    unit_types[68].sounds = 0x86;
    unit_types[69].sounds = 0x86;
    unit_types[70].sounds = 0x87;
    unit_types[71].sounds = 0x87;
    unit_types[72].sounds = 0x86;
    unit_types[73].sounds = 0x96;
    unit_types[74].sounds = 0x74;
    unit_types[75].sounds = 0x86;
    unit_types[76].sounds = 0x56;
    unit_types[77].sounds = 0x56;
    unit_types[78].sounds = 0x56;
    unit_types[79].sounds = 0x56;
    unit_types[80].sounds = 0x96;
    unit_types[81].sounds = 0xD6;
    unit_types[82].sounds = 0x96;
    unit_types[83].sounds = 0x56;
    unit_types[84].sounds = 0x56;
    unit_types[85].sounds = 0x56;
    unit_types[86].sounds = 0x56;
    unit_types[87].sounds = 0x96;
    unit_types[88].sounds = 0x96;
    unit_types[89].sounds = 0x56;
    unit_types[90].sounds = 0x56;
    unit_types[91].sounds = 0x56;
    unit_types[92].sounds = 0x97;
    unit_types[93].sounds = 0x96;
    unit_types[94].sounds = 0x96;
    unit_types[95].sounds = 0x56;
    unit_types[96].sounds = 0x56;
    unit_types[97].sounds = 0x56;
    unit_types[98].sounds = 0x66;
    unit_types[99].sounds = 0x97;
    unit_types[100].sounds = 0x96;
    unit_types[101].sounds = 0x56;
    unit_types[102].sounds = 0x66;
    unit_types[103].sounds = 0x86;
    unit_types[104].sounds = 0x56;
    unit_types[105].sounds = 0x56;
    unit_types[106].sounds = 0x56;
    unit_types[107].sounds = 0x66;
    unit_types[108].sounds = 0x97;
    unit_types[109].sounds = 0x97;
    unit_types[110].sounds = 0x56;
    unit_types[111].sounds = 0x96;
    unit_types[112].sounds = 0x56;
    unit_types[113].sounds = 0x66;
    unit_types[114].sounds = 0x96;
    unit_types[115].sounds = 0x96;
    unit_types[116].sounds = 0x96;
    unit_types[117].sounds = 0x96;
    unit_types[118].sounds = 0x96;
    unit_types[119].sounds = 0x96;
    unit_types[120].sounds = 0x56;
    unit_types[121].sounds = 0x56;
    unit_types[122].sounds = 0x56;
    unit_types[123].sounds = 0x56;
    unit_types[124].sounds = 0x97;
    unit_types[125].sounds = 0x96;
    unit_types[126].sounds = 0xD6;
    unit_types[127].sounds = 0x56;
    unit_types[128].sounds = 0x56;
    unit_types[129].sounds = 0x56;
    unit_types[130].sounds = 0x97;
    unit_types[131].sounds = 0x97;
    unit_types[132].sounds = 0x96;
    unit_types[133].sounds = 0x66;
    unit_types[134].sounds = 0x56;
    unit_types[135].sounds = 0x56;
    unit_types[136].sounds = 0x84;
    unit_types[137].sounds = 0x56;
    unit_types[138].sounds = 0x56;
    unit_types[139].sounds = 0x56;
    unit_types[140].sounds = 0x56;
    unit_types[141].sounds = 0x66;
    unit_types[142].sounds = 0x97;
    unit_types[143].sounds = 0x97;
    unit_types[144].sounds = 0x56;
    unit_types[145].sounds = 0x96;
    unit_types[146].sounds = 0x74;
    unit_types[147].sounds = 0x55;
    unit_types[148].sounds = 0x55;
    unit_types[149].sounds = 0x55;
    unit_types[150].sounds = 0x97;
    unit_types[151].sounds = 0x95;
    unit_types[152].sounds = 0x55;
    unit_types[153].sounds = 0xA2;
    unit_types[154].sounds = 0x93;
    unit_types[155].sounds = 0x93;
    unit_types[156].sounds = 0x82;
    unit_types[157].sounds = 0xD5;
    unit_types[158].sounds = 0x83;
    unit_types[159].sounds = 0x82;
    unit_types[160].sounds = 0x82;
    unit_types[161].sounds = 0x82;
    unit_types[162].sounds = 0x86;
    unit_types[163].sounds = 0xA1;
    unit_types[164].sounds = 0x70;
    unit_types[165].sounds = 0x96;
    unit_types[166].sounds = 0x96;
    unit_types[167].sounds = 0x93;
    unit_types[168].sounds = 0x93;
    unit_types[169].sounds = 0x82;
    unit_types[170].sounds = 0x82;
    unit_types[171].sounds = 0x82;
    unit_types[172].sounds = 0x66;
    unit_types[173].sounds = 0x71;
    unit_types[174].sounds = 0x96;
    unit_types[175].sounds = 0xB3;
    unit_types[176].sounds = 0x83;
    unit_types[177].sounds = 0x86;
    unit_types[178].sounds = 0x86;
    unit_types[179].sounds = 0x93;
    unit_types[180].sounds = 0x87;
    unit_types[181].sounds = 0x87;
    unit_types[182].sounds = 0xD2;
    unit_types[183].sounds = 0x93;
    unit_types[184].sounds = 0xD5;
    unit_types[185].sounds = 0xA5;
    unit_types[186].sounds = 0x72;
    unit_types[187].sounds = 0xA1;
    unit_types[188].sounds = 0xA1;
    unit_types[189].sounds = 0xC0;
    unit_types[190].sounds = 0x08;
    unit_types[191].sounds = 0x08;
    unit_types[192].sounds = 0x08;
    unit_types[193].sounds = 0xA5;
    unit_types[194].sounds = 0x82;
    unit_types[195].sounds = 0xB6;
    unit_types[196].sounds = 0x70;
    unit_types[197].sounds = 0x92;
}

/* Removes the production reports of city, which is leaving city_list, and renumbers those of
   the cities after it. The report moved into a removed one's place is not checked again. */
void far Remove_City_Production_Reports(int city)
{
    int i;
    int j;

    /* "x = x - 1" on these signed chars, not "x--": the compiler gives each its own code */
    for (i = 0; i < num_production_reports; i++) {
        if (production_reports[i].city > city) {
            production_reports[i].city = production_reports[i].city - 1;
        } else if (production_reports[i].city == city) {
            for (j = i; j < num_production_reports; j++)
                production_reports[j].city = production_reports[j + 1].city;
            num_production_reports = num_production_reports - 1;
        }
    }
}


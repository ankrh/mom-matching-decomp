/*
   FUN_97B30: adds record unit_count to unit_list (type, side, x, y, z; type traits from unit_types), returning 0 when the table is full (950 for side != 0 / 980 unless src is 2000, or 1000); for a source 0..1999 in city_list it sets f_0E from its f_24/f_26/f_5B, f_17 by FUN_ED297, uses up a charge (f_14) for types with unit_types f_1E bit 0x20 (returning 0 with a message if the source's square matches a wizard_fortresses entry), then applies the side's wizard_records f_64/f_482[11] and sets f_0C by Calc_Unit_Level; for src < -1 f_0E is level_experience[abs(src) - 1]; on success counts unit_count up and returns 1.
   FUN_9801A: returns the least n for which 2 + 4 + ... + 2n reaches player p's long at wizard_records offset 0x25E, plus 10 if p's f_6E is positive.
   FUN_9807C: returns player p's cost for a spell: spell_data f_1A, times 3/2 for realms 0/3 if any player has wizard_records f_482[1] positive, times 5 for f_18 of 0/2/3 unless flag is set, then reduced by FUN_98189's percentage.
   FUN_98189: returns player p's percentage bonus for a spell: 10 per wizard_records f_5A count above 7 for the spell's realm (spell_data f_17, none for realm 5), plus 15 for realms 0/1/2 with f_67/f_68/f_66, 50 for f_75 with f_15 == 11, 25 for f_73 with f_15 == 0, and 25 for realm 5 with f_72.
   FUN_982E9: returns how many of player p's six 0x1C-byte slots at wizard_records offset 0x76 hold a word other than -1.
   FUN_9831B: returns how many of player p's 0x22 hero_stats records have a negative f_00 other than -20.
   FUN_98369: picks a random type for player p (kind 0: 1..0x22, 1: 1..0x18, 2: 0x18..0x21, falling back to kind 0) whose hero_stats f_00 is not negative, whose wizard_records f_5A[3]/f_5A[4] is positive for types 0x1B/0x1C/0x1D/0x20, and whose (unit_types f_0A - 100) / 10 is at most Wizard_Fame(p) (200 for mode 1), trying 10 times (100 for mode > 0) while unit_count + 1 < 1000; returns the type or -1.
   FUN_98494: returns unit n's value from its type's unit_types f_09: raised to 6 if its flags (f_18 or'd with its wizard_records slot's three item_list f_2E) have 0x20000, to 4 if f_17 has 8, plus 2 for flag 0x2000, plus the slot items' f_27; for types with unit_types f_14 it is times 3/2 or halved as more or fewer players with wizard_records f_482[4] are its owner than not.
   FUN_986BD: returns 0 if unit n's type has unit_types f_1E bit 1 or its f_17 has 0x20, else 1.
   FUN_98706: clears wizard_records[0].f_34[0..7]; for each player sets f_25C, f_356 and the long f_25E to 10000, f_56 and f_54 to FUN_9801A(p), and turns each odd byte of the 6x40 table f_264 into 2; then sets wizard_records[0].f_482[22] to 1 and wizard_records[0].f_262 to 0.
   FUN_987FF: returns type n's rating from its unit_types fields: Defense_Rating(f_12 * f_15, f_07), plus twice Ranged_Attack_Rating(f_03, f_15, f_20) when f_04 / 10 is at most 3, plus Melee_Attack_Rating(f_02, f_03 or 0, f_15, f_20, f_04 or -1), taking f_03/f_04 only when f_04 is at least 100.
   FUN_98918: returns 0 unless 0 <= n <= unit_count; else loads record n into *battle_unit by FUN_8EAB9 and returns its rating: Defense_Rating(f_0D * f_10 - f_39, f_05), plus twice Ranged_Attack_Rating(f_01, f_0D, f_1E | f_2A) when f_02 / 10 is at most 3 and f_02 is not -1, plus Melee_Attack_Rating(f_00, f_01 or 0, f_0D, f_1E | f_28, f_02 or -1), taking f_01/f_02 only when f_02 is at least 100.
   FUN_98A30: sets unit_types f_0C for types 0..0x99 to (unit_types f_0A - 1) / 50 + 1, or 0 for the 14 types 0x27, 0x2E, ..., 0x93, then stores a constant in unit_types f_22 for each of types 0..197.
   FUN_98EAF: for the num_production_reports entries of production_reports, lowers each f_00 above n by 1 and removes each entry whose f_00 equals n by shifting the later entries' f_00 down and lowering num_production_reports (without rechecking the entry moved into its place).
 */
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
        unit_list[unit_count].mutations = FUN_ED297(src);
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

int far FUN_9801A(int p)
{
    int step;
    int n;
    long sum;

    step = 0;
    n = 0;
    sum = 0;
    while (wizard_records[p].skill_points > sum) {
        n++;
        step += 2;
        sum += step;
    }
    if (wizard_records[p].archmage > 0) n += 10;
    return n;
}

int far FUN_9807C(int p, int spell, int flag)
{
    int i;
    int found;
    int pct;
    int cost;

    pct = FUN_98189(p, spell);
    cost = spell_data[spell].cost;
    if (spell_data[spell].realm == 0 || spell_data[spell].realm == 3) {
        found = 0;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[1] > 0) found = 1;
        }
        if (found == 1) cost = cost * 3 / 2;
    }
    if ((spell_data[spell].eligibility == 0 || spell_data[spell].eligibility == 2 || spell_data[spell].eligibility == 3)
        && flag == 0)
        cost = cost * 5;
    cost -= (long)cost * pct / 100;
    return cost;
}
int far FUN_98189(int p, int spell)
{
    int extra;
    int books;
    int pct;

    pct = 0;
    if (spell_data[spell].realm != 5)
        books = wizard_records[p].spell_books[spell_data[spell].realm];
    else
        books = 0;
    if (books > 7) {
        extra = books - 7;
        pct += extra * 10;
    }
    if (spell_data[spell].realm == 0 && wizard_records[p].nature_mastery > 0) pct += 15;
    if (spell_data[spell].realm == 1 && wizard_records[p].sorcery_mastery > 0) pct += 15;
    if (spell_data[spell].realm == 2 && wizard_records[p].chaos_mastery > 0) pct += 15;
    if (wizard_records[p].artificer > 0 && spell_data[spell].type == 11) pct += 50;
    if (wizard_records[p].conjurer > 0 && spell_data[spell].type == 0) pct += 25;
    if (spell_data[spell].realm == 5 && wizard_records[p].runemaster > 0) pct += 25;
    return pct;
}

int far FUN_982E9(int p)
{
    int n;
    int i;

    n = 0;
    for (i = 0; i < 6; i++) {
        if (wizard_records[p].heroes[i].unit_idx != -1) n++;
    }
    return n;
}

int far FUN_9831B(int p)
{
    int i;
    int n;

    n = 0;
    for (i = 0; i < 0x22; i++) {
        if (hero_stats[p][i].level < 0 && hero_stats[p][i].level != -20) n++;
    }
    return n;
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

int far FUN_98494(int n)
{
    int flagB;
    int bonus;
    int balance;
    int *slot;
    long flags;
    int i;
    int v;

    bonus = 0;
    flagB = 0;
    flags = 0;
    if (unit_list[n].hero_idx > -1) {
        slot = wizard_records[unit_list[n].owner].heroes[unit_list[n].hero_idx].items;
        for (i = 0; i < 3; i++) {
            if (slot[i] > -1) {
                if ((long)(item_list[slot[i]].powers & 0x2000) > 0) flagB = 1;
                flags = flags | item_list[slot[i]].powers;
                bonus += item_list[slot[i]].movement;
            }
        }
    }
    v = unit_types[unit_list[n].unit_type].movement;
    flags = flags | unit_list[n].enchantments;
    if (v < 6 && (flags & 0x20000L)) v = 6;
    if ((unit_list[n].mutations & 8) && v < 4) v = 4;
    if ((flags & 0x2000) > 0 || flagB == 1) v += 2;
    v += bonus;
    if (unit_types[unit_list[n].unit_type].transport_capacity > 0) {
        balance = 0;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[4] > 0) {
                if (unit_list[n].owner == i) balance++;
                else balance--;
            }
        }
        if (balance > 0) v = v * 3 / 2;
        if (balance < 0) v = v / 2;
    }
    return v;
}

int far FUN_986BD(int n)
{
    int ok;

    ok = 1;
    if ((unit_types[unit_list[n].unit_type].abilities & 1) || (unit_list[n].mutations & 0x20)) ok = 0;
    return ok;
}

void far FUN_98706(void)
{
    int k;
    int j;
    int i;

    for (i = 0; i < 8; i++) wizard_records[0].research_spells[i] = 0;
    for (i = 0; i < num_players; i++) {
        wizard_records[i].mana = 10000;
        wizard_records[i].gold = 10000;
        wizard_records[i].skill_points = 10000;
        wizard_records[i].skill = FUN_9801A(i);
        wizard_records[i].skill_left = wizard_records[i].skill;
        for (k = 0; k <= 5; k++) {
            for (j = 0; j < 40; j++) {
                if (wizard_records[i].spell_status[k][j] % 2 == 1)
                    wizard_records[i].spell_status[k][j] = 2;
            }
        }
    }
    wizard_records[0].enchantments[22] = 1;
    wizard_records[0].researching_spell = 0;
}

int far FUN_987FF(int n)
{
    int t;
    int v;

    v = 0;
    t = unit_types[n].hit_points * unit_types[n].figures;
    v += Defense_Rating(t, unit_types[n].defense);
    if (unit_types[n].ranged_attack_type / 10 <= 3)
        v += Ranged_Attack_Rating(unit_types[n].range, unit_types[n].figures, unit_types[n].attack_flags) * 2;
    v += Melee_Attack_Rating(unit_types[n].melee, t, unit_types[n].figures, unit_types[n].attack_flags,
                   unit_types[n].ranged_attack_type >= 100 ? (t = unit_types[n].range, unit_types[n].ranged_attack_type)
                                         : (t = 0, -1));
    return v;
}

int far FUN_98918(int n)
{
    int v;
    int t;

    if (n < 0 || n > unit_count) return 0;
    v = 0;
    FUN_8EAB9(n, battle_unit);
    t = battle_unit->figures * battle_unit->hit_points - battle_unit->front_figure_damage;
    v += Defense_Rating(t, battle_unit->defense);
    if (battle_unit->ranged_attack_type / 10 <= 3 && battle_unit->ranged_attack_type != -1)
        v += Ranged_Attack_Rating(battle_unit->range, battle_unit->figures, battle_unit->attack_flags | battle_unit->ranged_attack_flags) * 2;
    v += Melee_Attack_Rating(battle_unit->melee, t, battle_unit->figures, battle_unit->attack_flags | battle_unit->melee_attack_flags,
                   battle_unit->ranged_attack_type >= 100 ? (t = battle_unit->range, battle_unit->ranged_attack_type)
                                       : (t = 0, -1));
    return v;
}

void far FUN_98A30(void)
{
    int i;

    for (i = 0; i < 0x9A; i++) {
        switch (i) {
        case 0x27: case 0x2E: case 0x39: case 0x42: case 0x4C: case 0x53: case 0x59:
        case 0x5F: case 0x68: case 0x72: case 0x78: case 0x7F: case 0x89: case 0x93:
            unit_types[i].upkeep = 0;
            break;
        default:
            unit_types[i].upkeep = (unit_types[i].cost - 1) / 50 + 1;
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

void far FUN_98EAF(int n)
{
    int i;
    int j;

    for (i = 0; i < num_production_reports; i++) {
        if (production_reports[i].city > n) {
            production_reports[i].city = production_reports[i].city - 1;
        } else if (production_reports[i].city == n) {
            for (j = i; j < num_production_reports; j++)
                production_reports[j].city = production_reports[j + 1].city;
            num_production_reports = num_production_reports - 1;
        }
    }
}


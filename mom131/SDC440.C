/* FUN_DC440: weighs player p's candidate unit types (wizard_records[p].f_34) by adjusted cost and
   type and picks one by weighted chance into wizard_records[p].f_262; with none, clears it and returns 0.
   FUN_DCD26: lists player p's unit types (AI_List_Known_Spells), picks a unit type by the choice FUN_DCE25
   returns (0, 0xCB, 0xD5 or a picker FUN_DDDD5 .. AI_Pick_Disjunction), drops it to 0 if its spell_data f_1A/50
   exceeds f_25C/10 plus Wizard_Net_Income's third value, and passes it to FUN_B0F84(p, type, unset local).
   FUN_DCE25: weighs 11 choices for player p (index 1 by Count_Wizard_Heroes, enemy nodes and Summoning_Circle_At_Fortress; 4 and
   5 by own/other players' cities, nodes, units and f_482[0..21] flags; 7 by wizard_records[p].f_4BA, the
   wizard FUN_06F96 picks from wizard_records f_152/f_1A0/f_158; 2, 3, 8, 9, 6, 10 by ai_known_spell_groups kinds and spells
   p has) and returns the index FUN_06F96 picks, choice 0 weighted 1.
   FUN_DDDD5: weighs 42 unit types player p has (f_236 == 2) in ai_spell_weights, mostly by squared cost/10,
   damped when other players have certain settings, and returns the type FUN_06F96 picks (0 if none).
   AI_List_Known_Spells: lists in ai_known_spells the spells the player knows, but for those of a fixed set of
   AI groups, and marks each listed spell's group in ai_known_spell_groups (count in ai_num_known_spells).
   FUN_DE6E2: gives fixed weights in ai_spell_weights to 40 unit types player p has (f_236 == 2), some only
   while certain flags are clear, damps them when other players have certain settings, and returns
   the type FUN_06F96 picks (0 if none).
   FUN_DECC8: weighs 4 unit types player p has (f_236 == 2) in ai_spell_weights by cost/10, damped when other
   players have certain settings, and returns the type FUN_06F96 picks (0 if none).
   FUN_DEE53: weighs 20 unit types player p has (f_236 == 2) in ai_spell_weights by cost/10 (0x87 by cost/20
   and only if More_Myrror_Cities_Than_Human(p)), most only while a flag f_482[0..23] is clear, damps them when other
   players have certain settings, and returns the type FUN_06F96 picks (0 if none).
   FUN_DF35C: weighs 19 unit types player p has (f_236 == 2) in ai_spell_weights by cost/2..10 (two also need
   f_25C >= 3000 or f_482[14] clear), zeroes ten of them unless Wizard_Knows_Any_City(p), damps them when other
   players have certain settings, and returns the type FUN_06F96 picks (0 if none).
   FUN_DF758: weighs 19 unit types player p has (f_236 == 2) in ai_spell_weights, each only when its target
   search (AI_Find_Wall_Of_Stone_City .. FUN_E0B51) finds one, damps them when other players have certain settings,
   and returns the type FUN_06F96 picks (0 if none).
   AI_Life_Spells_Opposed: returns 1 if any wizard has Evil Omens, which hinders Life spells, else 0.
   AI_Chaos_Spells_Opposed: returns 1 if any wizard has Tranquility or Nature's Wrath, which hinder Chaos spells, else 0.
   AI_Death_Spells_Opposed: returns 1 if any wizard has Life Force or Nature's Wrath, which hinder Death spells, else 0.
   AI_Nature_Spells_Opposed: returns 1 if any wizard has Evil Omens, which hinders Nature spells, else 0 (same as AI_Life_Spells_Opposed).
   AI_Pick_Disenchant: returns Disenchant True if the player knows it, else Disenchant Area if known, else 0.
   AI_Pick_Disjunction: returns Disjunction True if the player knows it, else Disjunction if known, else 0.
   AI_Find_Wall_Of_Stone_City: stores in *city the player's most valuable city (ai_city_own_value) without City Walls,
   for Wall of Stone, and returns 1; returns 0 if there is none.
   AI_Find_Transmute_Square: of the squares within 2 of the player's cities, takes one with Iron Ore, Coal or Silver Ore
   by the most valuable city, for Transmute, stores its x, y and plane and returns 1; else 0.
   AI_Find_Change_Terrain_Square: as AI_Find_Transmute_Square, but takes squares for which Square_Is_Desert or Square_Is_Swamp returns 1.
   AI_Find_Flying_Fortress_City: for Flying Fortress, stores in *city the player's fortress city and returns 1 if that city
   already has Flying Fortress (a quirk of the code), else returns 0.
   AI_Find_Earth_Gate_City: as AI_Find_Wall_Of_Stone_City, but takes the player's cities without Earth Gate.
   AI_Find_Gaias_Blessing_City: as AI_Find_Wall_Of_Stone_City, but takes the player's cities without Gaia's Blessing.
   AI_Find_Wall_Of_Fire_City: as AI_Find_Wall_Of_Stone_City, but takes the player's cities without Wall of Fire.
   AI_Find_Wall_Of_Darkness_City: as AI_Find_Wall_Of_Stone_City, but takes the player's cities without Wall of Darkness.
   AI_Find_Heavenly_Light_City: as AI_Find_Wall_Of_Stone_City, but takes the player's cities without Heavenly Light.
   AI_Find_Altar_Of_Battle_City: as AI_Find_Wall_Of_Stone_City, but takes the player's cities without Altar of Battle.
   AI_Find_Stream_Of_Life_City: as AI_Find_Wall_Of_Stone_City, but takes the player's cities without Stream of Life.
   AI_Find_Inspirations_City: as AI_Find_Wall_Of_Stone_City, but takes the player's cities without Inspirations.
   AI_Find_Prosperity_City: as AI_Find_Wall_Of_Stone_City, but takes the player's cities without Prosperity.
   AI_Pick_Astral_Gate_City: as AI_Find_Wall_Of_Stone_City, but takes owner's records with f_57 == 0.
   AI_Pick_Dark_Rituals_City: as AI_Find_Wall_Of_Stone_City, but takes owner's records with f_45 == 0 and f_36 of 0 or 1.
   AI_Pick_Cloud_Of_Shadow_City: as AI_Find_Wall_Of_Stone_City, but takes owner's records with f_49 == 0.
   FUN_E08AD: of owner's records with ai_city_own_value[i] above the best so far, takes one whose flag
   (f_4C..f_50) for kind wizard_records[0].f_4C4, else for kind wizard_records[0].f_4C6, is clear, else one in 10 at random with a
   random kind 0-4; stores the last taken index in *out and its kind in *kind_out and returns 1, else 0.
   FUN_E0B51: when kind wizard_records[0].f_4C4 or wizard_records[0].f_4C6 is 4 or 2, else one time in 10 at random, does as AI_Find_Wall_Of_Stone_City
   for owner's records with f_59 == 0; else returns 0.
   FUN_E0C05: for each unit type player p has (f_236 == 2), calls Far_String_Copy(near_buffer, 0, its spell_data
   record) and FUN_0D192(0x14, n, near_buffer), n counting 0, 1, ...; then calls Copy_Shown_Page_To_Back_Page, Disable_Redraw_Routine
   and FUN_1BF7E.
   FUN_E0C7A: unless Is_Debug_Disabled returns 1 (then returns 0), calls Far_String_Copy(near_buffer, 0, spell_data record
   type), strcat(near_buffer, " could not be found for CP." at ds:0x70F8) and FUN_07689(near_buffer).
   FUN_E0F89: for kind 5 runs the target search (AI_Find_Wall_Of_Stone_City .. FUN_E38DE) for unit type `type`; for
   kind 6 takes the city_list record with the highest ai_city_enemy_value[i] that Far_Test_Bit accepts and whose flags
   for that type are clear, stores it in *out and returns 1 (0 if none); else calls FUN_E0C7A(type).
   Wizard_Knows_Any_City: returns 1 if Far_Test_Bit(p, &f_1A) accepts any of the first city_count city_list records, else 0.
   FUN_E1330: for kind 0, maps 33 unit spell types to a 32-bit flag mask (one bit each, 0 for 0x5D
   and 0xAD) and option flags and returns AI_Pick_Unit_Enchantment_Target(p, mask, out, ...); type 0x33 returns 0; else
   calls FUN_E0C7A(type) and returns 0.
   FUN_E1AEB: for spell 0xBA with ai_num_hostile_wizards set, picks owner 0 (1 in 2) or FUN_0FFA8(ai_num_hostile_wizards), stores in
   *out the magic_nodes node of that f_03 with f_2E bit 1 and the highest f_04 (> 0) and returns 1; else 0.
   FUN_E1BB3: for spell 0x4C or 0xD2/0x3D, weighs each other wizard's flags f_482[0..23] (some by the
   player's f_4C4/f_4C6), stores the wizard and flag with the highest weight in *target and *item and
   returns 1 (0 if none); for other spells calls FUN_E0C7A(type).
   FUN_E25A2: picks a target square for spell type by calling that type's search (AI_Find_Transmute_Square ..
   AI_Pick_Natures_Cures_Square) with owner and the out pointers and returns its result; else calls FUN_E0C7A(type).
   AI_Pick_Enemy_Group_Square: of the enemy_groups sites, takes the one with the highest f_04 that Wrapped_Distance puts near an
   owner's city_list or unit_list record on its plane (indexed by the site's i, a quirk of the code), stores
   its x, y and plane in *out_x, *out_y, *out_plane and returns 1; else 0.
   FUN_E2904: picks a random city_list record of owner (up to 200 tries), then steps x+r, y+r, x-r, y-r
   around its square for r up to 9 until Square_Takes_Floating_Island returns 1 there, stores that x, y and the plane in
   *out_x, *out_y, *out_plane and returns 1; else 0.
   FUN_E2C5F: stores in *out_x, *out_y, *out_plane the square of a city_list record of owner 0 with f_4B (1 in 2
   each), else owner's best f_2E-bit-1 magic_nodes node, else owner's city_list record with f_44/46/47/4A and
   the highest ai_city_own_value[i], else (if an owner-0 unit stands on wizard_fortresses[owner]'s terrain) unit_list at that
   last index (a quirk of the code), and returns 1; else 0.
   FUN_E3016: of the city_list records not owned by owner or 5, with ai_city_enemy_value[i] above the best so far and
   Far_Test_Bit(owner, &f_1A) accepting, tries up to 25 random non-corner squares within 2 that pass
   Square_Is_Land and fail Square_Is_Volcano/EDAF6 (and, unless mode is 0x55, Square_Is_Mountain/ED8B7/ECC94/EC85C); stores
   the last found square's x, y and the last record's plane in *out_x, *out_y, *out_plane, returns 1; else 0.
   FUN_E3269: as FUN_E3016 with no mode, testing Far_Test_Bit before ai_city_enemy_value[i] and always requiring the
   square to fail Square_Is_Hills/ED904/EC85C (not Square_Is_River).
   AI_Pick_Plane_Shift_Square: of the plane-0 ai_own_groups sites with f_03 bit 0x80 and no city_list record on their x, y, takes
   the one with the highest f_04 that Square_Is_Sailable (f_03 bit 1) returns 1 for, else Wrapped_Square_Is_Ocean_Or_Shore returns 0
   for, stores its x, y and plane in *out_x, *out_y, *out_plane and returns 1; else 0.
   FUN_E36FC: returns 0 if ai_num_hostile_wizards is 0; for spells 0xAB, 0xB1, 0xBF and 0x3A, stores in *out ai_hostile_wizards[0]
   (1 in 2) or ai_hostile_wizards[FUN_0FFA8(ai_num_hostile_wizards) - 1] and returns 1 if that player's f_52 is set and
   spell_data[f_52].f_1A - f_4E <= player p's f_25C - 50, else 0; for other spells calls FUN_E0C7A(type).
   FUN_E37BE: returns FUN_E08AD(p, out, kind_out).
   FUN_E38DE: finds the city_list record on wizard_fortresses[owner]'s square (returns 0 if none); if it is not also
   on wizard_records[owner]'s f_2E/f_30/f_32 square, sets summoning_circle_countdown[owner] to 2d50 and stores it in *out; else
   sets summoning_circle_countdown[owner] to 20 + d30, picks owner's square_landmass region with the most other-owner minus own
   records, and stores in *out owner's record there with the highest f_14 (other than that record).
   AI_Find_Move_Fortress_City: for Move Fortress, stores in *city the player's city with the strongest own units
   (ai_city_own_strength), if stronger than the fortress city, and returns 1; returns 0 if there is none.
   AI_Pick_Astral_Gate_City: the AI's Astral Gate target: owner's city without it with the highest ai_city_own_value.
   AI_Pick_Dark_Rituals_City: the AI's Dark Rituals target: owner's city with a Temple and without it, highest ai_city_own_value.
   AI_Pick_Cloud_Of_Shadow_City: the AI's Cloud of Shadow target: owner's city without it with the highest ai_city_own_value.
   AI_Cancel_Harmful_Enchantments: cancels a computer wizard's Enchantments that work against its realms, and all of them at 0 mana.
   AI_Pick_Unit_Enchantment_Target: the AI's unit enchantment target: the unit with the highest upkeep, lacking the enchantment, in
   its strongest group outside its cities (else the group at its fortress).
   AI_Pick_Enchant_Road_Square: the AI's Enchant Road target: the square of the city with the highest ai_city_own_strength
   whose square has a road but no enchanted road.
   AI_Pick_Natures_Cures_Square: the AI's Nature's Cures target: the square of owner's most damaged unit.
   More_Myrror_Cities_Than_Human: whether owner has more cities on Myrror than the human player (whose counts start unset).
   Square_Takes_Floating_Island: whether the AI may summon a Floating Island on a square: ocean or shore, save tiles 18 and 197-200.
   Summoning_Circle_At_Fortress: whether owner's Summoning Circle stands in its fortress city. */
#include "MOM.H"
int ai_spell_weights[50]; /* chance weight of each candidate spell, by its slot in the picking routine */
int ai_needs_melder; /* 1 if a node on the summoning circle's plane is not the AI's and it has no Meld With Node unit there, else 0 */

int far FUN_DC440(int p)
{
    int *units;
    int *q;
    int sel;
    int base;
    int n;
    int t;
    int j;
    int v10;
    int v12;
    int v14;
    int type;
    long total;
    long best;
    unsigned cost[8];
    long w[8];
    int have[92];
    int i;

    units = wizard_records[p].research_spells;
    q = wizard_records[p].spell_books;
    n = 0;
    for (i = 0; i < 8; i++)
        if (units[i] != 0)
            n++;
    if (n == 0) {
        wizard_records[p].researching_spell = 0;
        wizard_records[p].research_percent = 0;
        wizard_records[p].mana_percent = 50;
        wizard_records[p].skill_percent = 50;
        return 0;
    }
    wizard_records[p].researching_spell = 1;
    wizard_records[p].power_distribution_timer = 0;
    FUN_CB353(p);
    Mana_Research_Skill_Income(&v12, &v10, &v14, p);
    for (i = 0; i < n; i++) {
        if (units[i] == 0xD5)
            cost[i] = wizard_records[p].spell_of_mastery_research;
        else
            cost[i] = spell_data[units[i]].research_cost;
        t = Spell_Research_Bonus(p, spell_data[units[i]].realm);
        cost[i] = cost[i] * 100L / (t + 100L);
    }
    for (i = 0; i <= 90; i++)
        have[i] = 0;
    for (i = 0; i < 6; i++)
        for (j = 0; j < 40; j++)
            if (wizard_records[p].spell_status[i][j] == 2)
                have[spell_data[i * 40 + j + 1].ai_group] = 1;
    best = 0;
    for (i = 0; i < n; i++) {
        type = spell_data[units[i]].ai_group;
        w[i] = cost[i];
        base = w[i];
        if (have[type] == 1) {
            w[i] <<= 2;
        } else {
            if (have[type] == 0 && (type == 0x10 || type == 0x23 || type == 0x3B || type == 0x51))
                w[i] /= 10;
            if (have[type] == 0
                && (type == 0x05 || type == 0x18 || type == 0x2F || type == 0x46
                    || type == 0x11 || type == 0x24 || type == 0x3C || type == 0x52
                    || type == 0x0C || type == 0x1F || type == 0x37 || type == 0x4D
                    || type == 0x10 || type == 0x23 || type == 0x3B || type == 0x51))
                w[i] /= 5;
        }
        if (wizard_records[p].objective == 1 && (type == 0x10 || type == 0x23 || type == 0x3B || type == 0x51))
            w[i] /= 2;
        if (have[type] == 0 && type == 0x10)
            w[i] /= 10;
        if (have[type] == 0 && type == 0x23)
            w[i] /= 7;
        if (have[type] == 0 && type == 0x3B)
            w[i] /= 5;
        if (have[type] == 0 && type == 0x51)
            w[i] /= 3;
        if (((wizard_records[0].primary_realm == 4 || wizard_records[0].primary_realm == 2) && units[i] == 0x9B) || units[i] == 0x48)
            w[i] /= 2;
        if (units[i] == 0xCC)
            w[i] /= 2;
        if (units[i] == 0xD2)
            w[i] /= 2;
        if (units[i] == 0x34)
            w[i] /= 5;
        if (units[i] == 0x3D)
            w[i] /= 5;
        if (units[i] == 0xD0)
            w[i] /= 5;
        if (units[i] == 0xCB)
            w[i] <<= 1;
        if (have[spell_data[units[i]].ai_group] == 1)
            w[i] *= 3;
        if (cost[i] / 20 > v10)
            w[i] *= 2;
        if (cost[i] / 50 > v10)
            w[i] *= 5;
        if (w[i] < 1 && base > 0)
            w[i] = 1;
        if (spell_data[units[i]].ai_group == 0)
            w[i] = 0;
        if (w[i] > best)
            best = w[i];
    }
    total = 0;
    for (i = 0; i < n; i++) {
        if (w[i] != 0) {
            w[i] = 52 - w[i] * 50 / best;
            if (w[i] < 0)
                w[i] = 1;
        }
        total += w[i];
    }
    sel = FUN_0702B(w, n);
    wizard_records[p].researching_spell = units[sel];
}

void far FUN_DCD26(int p)
{
    int choice;
    int x;
    int lim;
    char *has;
    int a;
    int b;
    int c;
    int type;

    has = wizard_records[p].spell_status[0] - 1;
    AI_List_Known_Spells(p);
    choice = FUN_DCE25(p);
    switch (choice) {
    case 0:
        type = 0;
        break;
    case 1:
        type = FUN_DDDD5(p);
        break;
    case 2:
        type = FUN_DE6E2(p);
        break;
    case 3:
        type = FUN_DF758(p);
        break;
    case 4:
        type = AI_Pick_Disenchant(p);
        break;
    case 5:
        type = AI_Pick_Disjunction(p);
        break;
    case 6:
        type = 0xCB;
        break;
    case 7:
        type = FUN_DF35C(p);
        break;
    case 8:
        type = FUN_DECC8(p);
        break;
    case 9:
        type = FUN_DEE53(p);
        break;
    case 10:
        type = 0xD5;
        break;
    }
    Wizard_Net_Income(p, &a, &b, &c);
    lim = wizard_records[p].mana / 10 + c;
    if (spell_data[type].cost / 50 > lim)
        type = 0;
    FUN_B0F84(p, type, x);
}
int far FUN_DCE25(int p)
{
    int region;
    int plane;
    int found;
    int flag;
    int terrain;
    int count;
    long sum1;
    long sum2;
    char *has;
    int w2[6];
    int w[12];
    int i;

    has = wizard_records[p].spell_status[0] - 1;
    for (i = 0; i <= 10; i++)
        w[i] = 0;
    if (game_turn < 50)
        w[0] = 50 - game_turn;
    plane = wizard_records[p].summoning_circle_plane;
    region = square_landmass[plane][wizard_records[p].summoning_circle_y][wizard_records[p].summoning_circle_x];
    found = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].x == wizard_records[p].summoning_circle_x && city_list[i].y == wizard_records[p].summoning_circle_y
            && city_list[i].plane == wizard_records[p].summoning_circle_plane)
            found = i;
    w[1] = 100;
    w[1] += (6 - Count_Wizard_Heroes(p)) * 10;
    if (wizard_records[p].ai_mode == 3)
        w[1] += 30;
    flag = 0;
    ai_needs_melder = 0;
    for (i = 0; i < unit_count; i++)
        if (unit_list[i].owner == p && unit_list[i].plane == plane
            && (unit_types[unit_list[i].unit_type].abilities & 0x400))
            flag = 1;
    if (flag == 0) {
        for (i = 0; i < 30 && ai_needs_melder == 0; i++)
            if (magic_nodes[i].plane == plane && magic_nodes[i].owner != p)
                ai_needs_melder = 1;
        if (ai_needs_melder == 1)
            w[1] += 30;
    }
    sum1 = 0;
    for (i = 0; i < ai_num_own_groups; i++)
        sum1 += ai_own_groups[i].strength;
    sum2 = 0;
    for (i = 0; i < ai_num_enemy_groups; i++)
        sum2 += enemy_groups[i].strength;
    if (wizard_records[p].conjurer != 0 || wizard_records[p].channeler != 0)
        w[1] = w[1] * 3 / 2;
    if (Summoning_Circle_At_Fortress(p) == 0)
        w[1] *= 5;
    if (has[0xCC] == 2 || has[0x34] == 2) {
        for (i = 0; i < city_count; i++) {
            if (city_list[i].owner == p) {
                if (city_list[i].city_spells[0x44 - 0x43])
                    w[4] += 40;
                if (city_list[i].city_spells[0x46 - 0x43])
                    w[4] += 40;
                if (city_list[i].city_spells[0x47 - 0x43])
                    w[4] += 40;
                if (city_list[i].city_spells[0x48 - 0x43])
                    w[4] += 40;
                if (city_list[i].city_spells[0x4A - 0x43])
                    w[4] += 40;
            }
            if (city_list[i].owner == 0 && city_list[i].city_spells[0x4B - 0x43])
                w[4] += 300;
        }
        for (i = 0; i < 30; i++)
            if (magic_nodes[i].owner == p && (magic_nodes[i].f_2E & 1) > 0)
                w[4] += 100;
        terrain = square_landmass[wizard_fortresses[p].plane][wizard_fortresses[p].y][wizard_fortresses[p].x];
        for (i = 0; i < unit_count; i++)
            if (unit_list[i].owner == 0 && unit_list[i].enchantments != 0
                && square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == terrain)
                w[4] += 5;
    }
    if (has[0xD2] == 2 || has[0x3D] == 2) {
        for (i = 0; i < num_players; i++) {
            if (i == p)
                continue;
            if (wizard_records[p].primary_realm != 4 && wizard_records[i].enchantments[0])
                w[5] += 100;
            if (wizard_records[i].enchantments[1] && (wizard_records[i].primary_realm == 3 || wizard_records[i].primary_realm == 0))
                w[5] += 300;
            if (wizard_records[i].enchantments[1] && (wizard_records[i].secondary_realm == 3 || wizard_records[i].secondary_realm == 0))
                w[5] += 150;
            if (wizard_records[i].enchantments[2])
                w[5] += 100;
            if (wizard_records[i].enchantments[3])
                w[5] += 25;
            if (wizard_records[i].enchantments[4])
                w[5] += 25;
            if (wizard_records[i].enchantments[5])
                w[5] += 2000;
            if (wizard_records[i].enchantments[3])
                w[5] += 25;
            if (wizard_records[i].enchantments[8] && (wizard_records[i].primary_realm == 4 || wizard_records[i].primary_realm == 2))
                w[5] += 400;
            if (wizard_records[i].enchantments[8] && (wizard_records[i].secondary_realm == 4 || wizard_records[i].secondary_realm == 2))
                w[5] += 200;
            if (wizard_records[i].enchantments[9])
                w[5] += 50;
            if (wizard_records[i].enchantments[10] && wizard_records[i].primary_realm != 2 && wizard_records[i].secondary_realm != 2)
                w[5] += 100;
            if (wizard_records[i].enchantments[11])
                w[5] += 200;
            if (wizard_records[i].enchantments[12])
                w[5] += 50;
            if (wizard_records[i].enchantments[13])
                w[5] += 100;
            if (wizard_records[i].enchantments[14])
                w[5] += 200;
            if (wizard_records[i].enchantments[15] && wizard_records[i].primary_realm == 2)
                w[5] += 500;
            if (wizard_records[i].enchantments[15] && wizard_records[i].secondary_realm == 2)
                w[5] += 250;
            if (wizard_records[i].enchantments[16] && wizard_records[i].primary_realm == 4)
                w[5] += 500;
            if (wizard_records[i].enchantments[16] && wizard_records[i].secondary_realm == 4)
                w[5] += 250;
            if (wizard_records[i].enchantments[17])
                w[5] += 100;
            if (wizard_records[i].enchantments[18])
                w[5] += 10;
            if (wizard_records[i].enchantments[19])
                w[5] += 100;
            if (wizard_records[i].enchantments[20] && (i == 0 || FUN_0FFA8(5) == 1))
                w[5] += 200;
            if (wizard_records[i].enchantments[20])
                w[5] += 25;
            if (wizard_records[i].enchantments[21])
                w[5] += 200;
        }
    }
    if (has[0xD5] == 2)
        w[10] = 500;
    if (ai_num_hostile_wizards > 0) {
        for (i = 0; i < 6; i++)
            w2[i] = 0;
        for (i = 0; i < ai_num_hostile_wizards; i++) {
            w2[i] = 100 - wizard_records[p].relations[ai_hostile_wizards[i]] - wizard_records[p].hidden_relations[ai_hostile_wizards[i]] * 2;
            if (w2[i] < 0)
                w2[i] = 0;
            if (wizard_records[p].treaty[ai_hostile_wizards[i]] >= 3)
                w2[i] += 50;
            if (ai_hostile_wizards[i] == 0)
                w2[i] *= game_difficulty + 1;
        }
        wizard_records[p].target_wizard_idx = FUN_06F96(w2, ai_num_hostile_wizards);
    } else
        wizard_records[p].target_wizard_idx = -1;
    if (wizard_records[p].target_wizard_idx != -1) {
        if (ai_known_spell_groups[0x0E] == 1 || ai_known_spell_groups[0x21] == 1 || ai_known_spell_groups[0x39] == 1 || ai_known_spell_groups[0x4F] == 1
            || ai_known_spell_groups[0x29] == 1 || ai_known_spell_groups[0x27] == 1 || ai_known_spell_groups[0x09] == 1 || ai_known_spell_groups[0x1C] == 1
            || ai_known_spell_groups[0x34] == 1 || ai_known_spell_groups[0x4A] == 1 || ai_known_spell_groups[0x54] == 1
            || wizard_records[p].historian[0x3B5 - 0x362] == 1 || ai_known_spell_groups[0x56] == 1 || ai_known_spell_groups[0x26] == 1)
            w[7] = (w2[wizard_records[p].target_wizard_idx] + personality_relation_bonus[wizard_records[p].personality + 11]) / 4;
    }
    if (w[7] < 0)
        w[7] = 0;
    if (ai_known_spell_groups[0x08] == 1 || ai_known_spell_groups[0x1B] == 1) {
        if (wizard_records[0].contacted[p] == 1)
            w[3] = 50;
        else
            w[3] = 5;
    }
    if (ai_known_spell_groups[0x33] == 1 || ai_known_spell_groups[0x49] == 1 || ai_known_spell_groups[0x25] == 1 || ai_known_spell_groups[0x42] == 1)
        w[3] = 150;
    if (ai_known_spell_groups[0x06] == 1 || ai_known_spell_groups[0x19] == 1 || ai_known_spell_groups[0x30] == 1 || ai_known_spell_groups[0x47] == 1) {
        if (game_turn < 50)
            w[2] = 0;
        else if (game_turn < 200)
            w[2] = 100;
        else
            w[2] = 200;
    }
    if (ai_known_spell_groups[0x07] == 1 || ai_known_spell_groups[0x1A] == 1 || ai_known_spell_groups[0x32] == 1 || ai_known_spell_groups[0x48] == 1
        || ai_known_spell_groups[0x0A] == 1 || ai_known_spell_groups[0x1D] == 1 || ai_known_spell_groups[0x35] == 1 || ai_known_spell_groups[0x4B] == 1
        || ai_known_spell_groups[0x12] == 1) {
        if (game_turn > 20 && game_turn < 200)
            w[2] += (250 - game_turn) / 2;
        else
            w[2] += 25;
    }
    if (has[0x26] == 2 && wizard_records[p].enchantments[9] == 0)
        w[9] += 100;
    if (has[0x28] == 2 && wizard_records[p].enchantments[8] == 0
        && (wizard_records[0].primary_realm == 4 || wizard_records[0].secondary_realm == 4 || wizard_records[0].primary_realm == 2 || wizard_records[0].secondary_realm == 2))
        w[8] += 100;
    if (has[0x39] == 2 && wizard_records[p].enchantments[4] == 0)
        w[9] += 75;
    if (has[0xD1] == 2 && wizard_records[p].enchantments[23] == 0)
        w[9] += 500;
    if (has[0x3B] == 2 && wizard_records[p].enchantments[3] == 0)
        w[9] += 100;
    if (has[0x4F] == 2 && wizard_records[p].enchantments[5] == 0)
        w[8] += 100;
    if (has[0x4C] == 2)
        w[9] += 100;
    if (has[0x72] == 2 && wizard_records[p].enchantments[12] == 0)
        w[9] += 100;
    if (has[0x74] == 2 && wizard_records[p].enchantments[10] == 0)
        w[9] += 100;
    if (has[0x75] == 2 && wizard_records[p].enchantments[11] == 0)
        w[9] += 100;
    if (has[0x71] == 2 && wizard_records[p].enchantments[13] == 0)
        w[9] += 100;
    if (has[0x78] == 2 && wizard_records[p].enchantments[14] == 0)
        w[9] += 100;
    if (has[0x7F] == 2 && wizard_records[p].enchantments[18] == 0)
        w[9] += 100;
    if (has[0x9A] == 2 && wizard_records[p].enchantments[19] == 0)
        w[9] += 100;
    if (has[0xA0] == 2 && wizard_records[p].enchantments[21] == 0)
        w[9] += 100;
    if (has[0x9E] == 2 && wizard_records[p].enchantments[17] == 0)
        w[9] += 100;
    if (has[0x4B] == 2)
        w[9] += 100;
    if (has[0xC7] == 2)
        w[9] += 100;
    if (has[0x9C] == 2 && wizard_records[p].enchantments[16] == 0 && (wizard_records[0].primary_realm == 4 || wizard_records[0].secondary_realm == 4))
        w[8] += 100;
    if (has[0x9D] == 2 && wizard_records[p].enchantments[15] == 0 && (wizard_records[0].primary_realm == 2 || wizard_records[0].secondary_realm == 2))
        w[8] += 100;
    if (has[0xC5] == 2 && wizard_records[p].enchantments[0] == 0)
        w[9] += 100;
    if (has[0xC6] == 2 && wizard_records[p].enchantments[1] == 0
        && (wizard_records[0].primary_realm == 3 || wizard_records[0].secondary_realm == 3 || wizard_records[0].primary_realm == 0 || wizard_records[0].secondary_realm == 0))
        w[8] += 100;
    if (has[0xBC] == 2 && wizard_records[p].enchantments[2] == 0)
        w[9] += 100;
    if (w[9] > 400)
        w[9] = 300;
    if (has[0x87] == 2 && wizard_records[p].enchantments[20] == 0 && More_Myrror_Cities_Than_Human(p) == 1)
        w[9] += 50;
    if (wizard_records[p].mana < 200) {
        w[9] = 0;
        w[8] = 0;
    }
    if (has[0xCB] == 2 && summoning_circle_countdown[p] < 0) {
        count = 0;
        for (i = 0; i < city_count; i++)
            if (city_list[i].owner == p)
                count++;
        if (count > 0)
            w[6] = 100;
    }
    w[0] = 1;
    return FUN_06F96(w, 11);
}

/* Lists in ai_known_spells the spells the player knows, but for those of a fixed set of AI groups,
   and marks each listed spell's group in ai_known_spell_groups. */
void far AI_List_Known_Spells(int player)
{
    int group;
    int spell;
    int realm;
    int slot;
    int ai_group;

    ai_num_known_spells = 0;
    for (group = 0; group <= 90; group++)
        ai_known_spell_groups[group] = 0;
    for (realm = 0; realm < 6; realm++)
        for (slot = 0; slot < 40; slot++) {
            if (wizard_records[player].spell_status[realm][slot] == 2) {
                spell = realm * 40 + slot + 1;
                ai_group = spell_data[spell].ai_group;
                if (ai_group != 0x05 && ai_group != 0x18 && ai_group != 0x2F && ai_group != 0x46
                    && ai_group != 0x0C && ai_group != 0x1F && ai_group != 0x37 && ai_group != 0x4D
                    && ai_group != 0x10 && ai_group != 0x23 && ai_group != 0x3B && ai_group != 0x51
                    && ai_group != 0x11 && ai_group != 0x24 && ai_group != 0x3C && ai_group != 0x52
                    && ai_group != 0x01 && ai_group != 0x14 && ai_group != 0x2B && ai_group != 0x13
                    && ai_group != 0x00) {
                    ai_known_spells[ai_num_known_spells] = spell;
                    ai_known_spell_groups[ai_group] = 1;
                    ai_num_known_spells++;
                }
            }
        }
}
int far FUN_DDDD5(int p)
{
    char *has;
    int i;
    int found;
    int r;

    has = wizard_records[p].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (has[0x06] == 2)
        ai_spell_weights[1] = spell_data[0x06].cost / 10;
    if (has[0x09] == 2)
        ai_spell_weights[2] = spell_data[0x09].cost / 10;
    if (has[0x0E] == 2)
        ai_spell_weights[3] = spell_data[0x0E].cost / 10;
    if (has[0x14] == 2)
        ai_spell_weights[4] = spell_data[0x14].cost / 10;
    if (has[0x17] == 2)
        ai_spell_weights[5] = spell_data[0x17].cost / 10;
    if (has[0x1B] == 2)
        ai_spell_weights[6] = spell_data[0x1B].cost / 10;
    if (has[0x20] == 2)
        ai_spell_weights[7] = spell_data[0x20].cost / 10;
    if (has[0x24] == 2)
        ai_spell_weights[8] = spell_data[0x24].cost / 10;
    if (has[0x27] == 2)
        ai_spell_weights[9] = spell_data[0x27].cost / 10;
    if (has[0x2B] == 2 && ai_num_transports < 10 && game_turn / 60 > ai_num_transports)
        ai_spell_weights[10] = spell_data[0x2B].cost / 5;
    if (has[0x41] == 2)
        ai_spell_weights[11] = spell_data[0x41].cost / 10;
    if (has[0x47] == 2)
        ai_spell_weights[12] = spell_data[0x47].cost / 10;
    if (has[0x4E] == 2)
        ai_spell_weights[13] = spell_data[0x4E].cost / 10;
    if (has[0x54] == 2)
        ai_spell_weights[14] = spell_data[0x54].cost / 10;
    if (has[0x5F] == 2)
        ai_spell_weights[15] = spell_data[0x5F].cost / 10;
    if (has[0x61] == 2)
        ai_spell_weights[16] = spell_data[0x61].cost / 10;
    if (has[0x67] == 2)
        ai_spell_weights[17] = spell_data[0x67].cost / 10;
    if (has[0x5C] == 2)
        ai_spell_weights[18] = spell_data[0x5C].cost / 10;
    if (has[0x64] == 2)
        ai_spell_weights[19] = spell_data[0x64].cost / 10;
    if (has[0x6A] == 2)
        ai_spell_weights[20] = spell_data[0x6A].cost / 10;
    if (has[0x6F] == 2)
        ai_spell_weights[21] = spell_data[0x6F].cost / 10;
    if (has[0x76] == 2)
        ai_spell_weights[22] = spell_data[0x76].cost / 10;
    if (has[0x88] == 2)
        ai_spell_weights[23] = spell_data[0x88].cost / 10;
    if (has[0x93] == 2)
        ai_spell_weights[24] = spell_data[0x93].cost / 10;
    if (has[0x9F] == 2)
        ai_spell_weights[25] = spell_data[0x9F].cost / 10;
    ai_spell_weights[26] = 0;
    if (has[0xA1] == 2)
        ai_spell_weights[27] = spell_data[0xA1].cost / 10;
    if (has[0xA6] == 2)
        ai_spell_weights[28] = spell_data[0xA6].cost / 10;
    if (has[0xB0] == 2)
        ai_spell_weights[29] = spell_data[0xB0].cost / 10;
    if (has[0xB8] == 2)
        ai_spell_weights[31] = spell_data[0xB8].cost / 10;
    if (has[0xB4] == 2)
        ai_spell_weights[32] = spell_data[0xB4].cost / 10;
    if (has[0xC1] == 2)
        ai_spell_weights[33] = spell_data[0xC1].cost / 10;
    if (has[0xC8] == 2)
        ai_spell_weights[34] = spell_data[0xC8].cost / 10;
    ai_spell_weights[1] *= ai_spell_weights[1];
    ai_spell_weights[2] *= ai_spell_weights[2];
    ai_spell_weights[3] *= ai_spell_weights[3];
    ai_spell_weights[4] *= ai_spell_weights[4];
    ai_spell_weights[5] *= ai_spell_weights[5];
    ai_spell_weights[6] *= ai_spell_weights[6];
    ai_spell_weights[7] *= ai_spell_weights[7];
    ai_spell_weights[8] *= ai_spell_weights[8];
    ai_spell_weights[9] *= ai_spell_weights[9];
    ai_spell_weights[10] *= ai_spell_weights[10];
    ai_spell_weights[12] *= ai_spell_weights[12];
    ai_spell_weights[13] *= ai_spell_weights[13];
    ai_spell_weights[14] *= ai_spell_weights[14];
    ai_spell_weights[15] *= ai_spell_weights[15];
    ai_spell_weights[16] *= ai_spell_weights[16];
    ai_spell_weights[17] *= ai_spell_weights[17];
    ai_spell_weights[18] *= ai_spell_weights[18];
    ai_spell_weights[19] *= ai_spell_weights[19];
    ai_spell_weights[20] *= ai_spell_weights[20];
    ai_spell_weights[21] *= ai_spell_weights[21];
    ai_spell_weights[22] *= ai_spell_weights[22];
    ai_spell_weights[23] *= ai_spell_weights[23];
    ai_spell_weights[24] *= ai_spell_weights[24];
    ai_spell_weights[25] *= ai_spell_weights[25];
    ai_spell_weights[26] *= ai_spell_weights[26];
    ai_spell_weights[27] *= ai_spell_weights[27];
    ai_spell_weights[28] *= ai_spell_weights[28];
    ai_spell_weights[29] *= ai_spell_weights[29];
    ai_spell_weights[31] *= ai_spell_weights[31];
    ai_spell_weights[32] *= ai_spell_weights[32];
    ai_spell_weights[33] *= ai_spell_weights[33];
    ai_spell_weights[34] *= ai_spell_weights[34];
    if (has[0x85] == 2 && Count_Wizard_Heroes(p) < 6 && Count_Dead_Heroes(p) > 0)
        ai_spell_weights[35] = 100;
    ai_spell_weights[36] = 0;
    ai_spell_weights[37] = 0;
    if (has[0x81] == 2) {
        if (ai_needs_melder == 1)
            ai_spell_weights[36] = 200;
        else
            ai_spell_weights[36] = 0;
    } else if (has[0xC9] == 2) {
        if (ai_needs_melder == 1)
            ai_spell_weights[37] = 100;
        else
            ai_spell_weights[37] = 0;
    }
    if (has[0xCF] == 2) {
        if (wizard_records[p].artificer != 0)
            ai_spell_weights[38] = 30;
        else
            ai_spell_weights[38] = 20;
    }
    if (has[0xD3] == 2) {
        if (wizard_records[p].artificer != 0)
            ai_spell_weights[39] = 40;
        else
            ai_spell_weights[39] = 30;
    }
    found = 0;
    for (i = 0; i < unit_count; i++)
        if (unit_list[i].owner == p && unit_list[i].unit_type == 0x27)
            found = 1;
    if (Count_Wizard_Heroes(p) < 6) {
        if (has[0x8E] == 2 && found == 1)
            ai_spell_weights[40] = 500;
        else if (has[0xD4] == 2)
            ai_spell_weights[41] = 400;
        else if (has[0xD0] == 2)
            ai_spell_weights[42] = 200;
    }
    if (has[0x11] == 2)
        ai_spell_weights[43] = spell_data[0x11].cost / 5;
    if (AI_Life_Spells_Opposed() == 1) {
        ai_spell_weights[23] = ai_spell_weights[23] * 2 / 3;
        ai_spell_weights[24] = ai_spell_weights[24] * 2 / 3;
        ai_spell_weights[25] = ai_spell_weights[25] * 2 / 3;
        ai_spell_weights[26] = ai_spell_weights[26] * 2 / 3;
        ai_spell_weights[35] = ai_spell_weights[35] * 2 / 3;
        ai_spell_weights[36] = ai_spell_weights[36] * 2 / 3;
        ai_spell_weights[40] = ai_spell_weights[40] * 2 / 3;
    }
    if (AI_Nature_Spells_Opposed() == 1) {
        ai_spell_weights[1] = ai_spell_weights[1] * 2 / 3;
        ai_spell_weights[2] = ai_spell_weights[2] * 2 / 3;
        ai_spell_weights[3] = ai_spell_weights[3] * 2 / 3;
        ai_spell_weights[4] = ai_spell_weights[4] * 2 / 3;
        ai_spell_weights[5] = ai_spell_weights[5] * 2 / 3;
        ai_spell_weights[6] = ai_spell_weights[6] * 2 / 3;
        ai_spell_weights[7] = ai_spell_weights[7] * 2 / 3;
        ai_spell_weights[8] = ai_spell_weights[8] * 2 / 3;
        ai_spell_weights[9] = ai_spell_weights[9] * 2 / 3;
        ai_spell_weights[10] = ai_spell_weights[10] * 2 / 3;
        ai_spell_weights[43] = ai_spell_weights[43] * 2 / 3;
    }
    if (AI_Death_Spells_Opposed() == 1)
        for (i = 27; i <= 34; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
    if (AI_Chaos_Spells_Opposed() == 1)
        for (i = 14; i <= 22; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
    r = FUN_06F96(ai_spell_weights, 50);
    switch (r) {
    case 1: return 0x06;
    case 2: return 0x09;
    case 3: return 0x0E;
    case 4: return 0x14;
    case 5: return 0x17;
    case 6: return 0x1B;
    case 7: return 0x20;
    case 8: return 0x24;
    case 9: return 0x27;
    case 10: return 0x2B;
    case 11: return 0x41;
    case 12: return 0x47;
    case 13: return 0x4E;
    case 14: return 0x54;
    case 15: return 0x5F;
    case 16: return 0x61;
    case 17: return 0x67;
    case 18: return 0x5C;
    case 19: return 0x64;
    case 20: return 0x6A;
    case 21: return 0x6F;
    case 22: return 0x76;
    case 23: return 0x88;
    case 24: return 0x93;
    case 25: return 0x9F;
    case 26:
    case 27: return 0xA1;
    case 28: return 0xA6;
    case 29: return 0xB0;
    case 31: return 0xB8;
    case 32: return 0xB4;
    case 33: return 0xC1;
    case 34: return 0xC8;
    case 35: return 0x85;
    case 36: return 0x81;
    case 37: return 0xC9;
    case 38: return 0xCF;
    case 39: return 0xD3;
    case 40: return 0x8E;
    case 41: return 0xD4;
    case 42: return 0xD0;
    case 43: return 0x11;
    }
    return 0;
}
int far FUN_DE6E2(int p)
{
    char *has;
    int i;
    int r;

    has = wizard_records[p].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (has[0x02] == 2)
        ai_spell_weights[1] = 5;
    if (has[0x07] == 2)
        ai_spell_weights[2] = 15;
    if (has[0x15] == 2)
        ai_spell_weights[3] = 5;
    if (has[0x18] == 2)
        ai_spell_weights[4] = 30;
    if (has[0x1F] == 2)
        ai_spell_weights[5] = 10;
    if (has[0x29] == 2)
        ai_spell_weights[6] = 5;
    if (has[0x33] == 2)
        ai_spell_weights[7] = 0;
    if (has[0x45] == 2)
        ai_spell_weights[9] = 20;
    if (has[0x5E] == 2)
        ai_spell_weights[10] = 30;
    if (has[0x56] == 2)
        ai_spell_weights[11] = 15;
    if (has[0x63] == 2)
        ai_spell_weights[12] = 10;
    if (has[0x7C] == 2)
        ai_spell_weights[13] = 10;
    if (has[0x79] == 2)
        ai_spell_weights[14] = 5;
    if (has[0x7E] == 2)
        ai_spell_weights[15] = 10;
    if (has[0x82] == 2)
        ai_spell_weights[16] = 10;
    if (has[0x83] == 2)
        ai_spell_weights[17] = 5;
    if (has[0x8F] == 2)
        ai_spell_weights[18] = 20;
    if (has[0x8D] == 2)
        ai_spell_weights[19] = 30;
    if (has[0x90] == 2)
        ai_spell_weights[20] = 5;
    if (has[0xA4] == 2)
        ai_spell_weights[21] = 10;
    if (has[0xB5] == 2)
        ai_spell_weights[23] = 5;
    if (has[0x08] == 2)
        ai_spell_weights[24] = 30;
    if (has[0x10] == 2)
        ai_spell_weights[25] = 5;
    if (has[0x21] == 2)
        ai_spell_weights[26] = 0;
    if (has[0x38] == 2)
        ai_spell_weights[27] = 25;
    if (has[0x3F] == 2)
        ai_spell_weights[28] = 50;
    if (has[0x7B] == 2)
        ai_spell_weights[29] = 10;
    if (has[0x84] == 2 && wizard_records[0].enchantments[20] == 0 && wizard_records[1].enchantments[20] == 0
        && wizard_records[2].enchantments[20] == 0 && wizard_records[3].enchantments[20] == 0)
        ai_spell_weights[30] = 20;
    if (has[0x8A] == 2)
        ai_spell_weights[31] = 5;
    if (has[0x13] == 2)
        ai_spell_weights[32] = 5;
    if (has[0x37] == 2)
        ai_spell_weights[33] = 10;
    if (has[0x36] == 2)
        ai_spell_weights[34] = 10;
    if (has[0x3E] == 2)
        ai_spell_weights[35] = 40;
    if (has[0x5D] == 2 && wizard_records[p].enchantments[11] == 0)
        ai_spell_weights[36] = 25;
    if (has[0xAD] == 2 && wizard_records[p].enchantments[2] == 0)
        ai_spell_weights[37] = 25;
    if (has[0xAF] == 2)
        ai_spell_weights[38] = 25;
    if (has[0x2C] == 2)
        ai_spell_weights[39] = 10;
    if (has[0x04] == 2)
        ai_spell_weights[40] = 10;
    if (AI_Life_Spells_Opposed() == 1) {
        for (i = 13; i <= 20; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
        ai_spell_weights[29] = ai_spell_weights[29] * 2 / 3;
        ai_spell_weights[30] = ai_spell_weights[30] * 2 / 3;
        ai_spell_weights[31] = ai_spell_weights[31] * 2 / 3;
    }
    if (AI_Nature_Spells_Opposed() == 1) {
        for (i = 1; i <= 5; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
        ai_spell_weights[24] = ai_spell_weights[24] * 2 / 3;
        ai_spell_weights[25] = ai_spell_weights[25] * 2 / 3;
        ai_spell_weights[26] = ai_spell_weights[26] * 2 / 3;
        ai_spell_weights[32] = ai_spell_weights[32] * 2 / 3;
        ai_spell_weights[40] = ai_spell_weights[40] / 2;
    }
    if (AI_Death_Spells_Opposed() == 1) {
        for (i = 21; i <= 23; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
        i = 37;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else
            ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        i = 38;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else
            ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
    }
    if (AI_Chaos_Spells_Opposed() == 1) {
        for (i = 10; i <= 12; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
        i = 36;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else
            ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
    }
    r = FUN_06F96(ai_spell_weights, 50);
    switch (r) {
    case 1: return 0x02;
    case 2: return 0x07;
    case 3: return 0x15;
    case 4: return 0x18;
    case 5: return 0x1F;
    case 6: return 0x29;
    case 7: break;
    case 9: return 0x45;
    case 10: return 0x5E;
    case 11: return 0x56;
    case 12: return 0x63;
    case 13: return 0x7C;
    case 14: return 0x79;
    case 15: return 0x7E;
    case 16: return 0x82;
    case 17: return 0x83;
    case 18: return 0x8F;
    case 19: return 0x8D;
    case 20: return 0x90;
    case 21: return 0xA4;
    case 23: return 0xB5;
    case 24: return 0x08;
    case 25: return 0x10;
    case 26: return 0x21;
    case 27: return 0x38;
    case 28: return 0x3F;
    case 29: return 0x7B;
    case 30: return 0x84;
    case 31: return 0x8A;
    case 32: return 0x13;
    case 33: return 0x37;
    case 34: return 0x36;
    case 35: return 0x3E;
    case 36: return 0x5D;
    case 37: return 0xAD;
    case 38: return 0xAF;
    case 39: return 0x2C;
    case 40: return 0x04;
    }
    return 0;
}

int far FUN_DECC8(int p)
{
    char *has;
    int i;
    int r;

    has = wizard_records[p].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (has[0x28] == 2)
        ai_spell_weights[1] = spell_data[0x28].cost / 10;
    if (has[0x9C] == 2)
        ai_spell_weights[2] = spell_data[0x9C].cost / 10;
    if (has[0x9D] == 2)
        ai_spell_weights[3] = spell_data[0x9D].cost / 10;
    if (has[0xC6] == 2)
        ai_spell_weights[4] = spell_data[0xC6].cost / 10;
    if (AI_Life_Spells_Opposed() == 1)
        for (i = 2; i <= 3; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Nature_Spells_Opposed() == 1)
        for (i = 1; i <= 1; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Death_Spells_Opposed() == 1)
        for (i = 4; i <= 4; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
    r = FUN_06F96(ai_spell_weights, 50);
    switch (r) {
    case 1: return 0x28;
    case 2: return 0x9C;
    case 3: return 0x9D;
    case 4: return 0xC6;
    }
    return 0;
}
int far FUN_DEE53(int p)
{
    char *has;
    int i;
    int r;

    has = wizard_records[p].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (has[0x26] == 2 && wizard_records[p].enchantments[9] == 0)
        ai_spell_weights[1] = spell_data[0x26].cost / 10;
    if (has[0x39] == 2 && wizard_records[p].enchantments[4] == 0)
        ai_spell_weights[2] = spell_data[0x39].cost / 10;
    if (has[0x3B] == 2 && wizard_records[p].enchantments[3] == 0)
        ai_spell_weights[3] = spell_data[0x3B].cost / 10;
    if (has[0x4B] == 2)
        ai_spell_weights[4] = spell_data[0x4B].cost / 10;
    if (has[0x4F] == 2 && wizard_records[p].enchantments[5] == 0)
        ai_spell_weights[5] = spell_data[0x4F].cost / 10;
    if (has[0x4C] == 2)
        ai_spell_weights[6] = spell_data[0x4C].cost / 10;
    if (has[0x72] == 2 && wizard_records[p].enchantments[12] == 0)
        ai_spell_weights[7] = spell_data[0x72].cost / 10;
    if (has[0x74] == 2 && wizard_records[p].enchantments[10] == 0)
        ai_spell_weights[8] = spell_data[0x74].cost / 10;
    if (has[0x75] == 2 && wizard_records[p].enchantments[11] == 0)
        ai_spell_weights[9] = spell_data[0x75].cost / 10;
    if (has[0x71] == 2 && wizard_records[p].enchantments[13] == 0)
        ai_spell_weights[10] = spell_data[0x71].cost / 10;
    if (has[0x78] == 2 && wizard_records[p].enchantments[14] == 0)
        ai_spell_weights[11] = spell_data[0x78].cost / 10;
    if (has[0x7F] == 2 && wizard_records[p].enchantments[18] == 0)
        ai_spell_weights[12] = spell_data[0x7F].cost / 10;
    if (has[0x87] == 2 && wizard_records[p].enchantments[20] == 0 && More_Myrror_Cities_Than_Human(p))
        ai_spell_weights[13] = spell_data[0x87].cost / 20;
    if (has[0x9A] == 2 && wizard_records[p].enchantments[19] == 0)
        ai_spell_weights[14] = spell_data[0x9A].cost / 10;
    if (has[0xA0] == 2 && wizard_records[p].enchantments[21] == 0)
        ai_spell_weights[15] = spell_data[0xA0].cost / 10;
    if (has[0x9E] == 2 && wizard_records[p].enchantments[17] == 0)
        ai_spell_weights[16] = spell_data[0x9E].cost / 10;
    if (has[0xC5] == 2 && wizard_records[p].enchantments[0] == 0)
        ai_spell_weights[17] = spell_data[0xC5].cost / 10;
    if (has[0xC7] == 2)
        ai_spell_weights[18] = spell_data[0xC7].cost / 10;
    if (has[0xBC] == 2 && wizard_records[p].enchantments[2] == 0)
        ai_spell_weights[19] = spell_data[0xBC].cost / 10;
    if (has[0xD1] == 2 && wizard_records[p].enchantments[23] == 0)
        ai_spell_weights[20] = spell_data[0xD1].cost / 10;
    if (AI_Life_Spells_Opposed() == 1)
        for (i = 12; i <= 16; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Nature_Spells_Opposed() == 1)
        for (i = 1; i <= 1; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Death_Spells_Opposed() == 1)
        for (i = 17; i <= 19; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
    if (AI_Chaos_Spells_Opposed() == 1)
        for (i = 7; i <= 11; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
    r = FUN_06F96(ai_spell_weights, 50);
    switch (r) {
    case 1: return 0x26;
    case 2: return 0x39;
    case 3: return 0x3B;
    case 4: return 0x4B;
    case 5: return 0x4F;
    case 6: return 0x4C;
    case 7: return 0x72;
    case 8: return 0x74;
    case 9: return 0x75;
    case 10: return 0x71;
    case 11: return 0x78;
    case 12: return 0x7F;
    case 13: return 0x87;
    case 14: return 0x9A;
    case 15: return 0xA0;
    case 16: return 0x9E;
    case 17: return 0xC5;
    case 18: return 0xC7;
    case 19: return 0xBC;
    case 20: return 0xD1;
    }
    return 0;
}
int far FUN_DF35C(int p)
{
    char *has;
    int i;
    int r;

    has = wizard_records[p].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (has[0x19] == 2)
        ai_spell_weights[1] = spell_data[0x19].cost / 10;
    if (has[0x1A] == 2)
        ai_spell_weights[2] = spell_data[0x1A].cost / 10;
    if (has[0x3A] == 2)
        ai_spell_weights[3] = spell_data[0x3A].cost / 2;
    if (has[0x44] == 2)
        ai_spell_weights[4] = spell_data[0x44].cost / 5;
    if (has[0x50] == 2 && wizard_records[p].mana >= 3000)
        ai_spell_weights[5] = spell_data[0x50].cost / 10;
    if (has[0x55] == 2)
        ai_spell_weights[6] = spell_data[0x55].cost / 5;
    if (has[0x6B] == 2)
        ai_spell_weights[7] = spell_data[0x6B].cost / 10;
    if (has[0x62] == 2 && wizard_records[p].enchantments[14] == 0)
        ai_spell_weights[8] = spell_data[0x62].cost / 10;
    if (has[0x6E] == 2)
        ai_spell_weights[10] = spell_data[0x6E].cost / 3;
    if (has[0x77] == 2)
        ai_spell_weights[11] = spell_data[0x77].cost / 2;
    if (has[0xBD] == 2)
        ai_spell_weights[12] = spell_data[0xBD].cost / 5;
    if (has[0xBA] == 2)
        ai_spell_weights[13] = spell_data[0xBA].cost / 3;
    if (has[0xBB] == 2)
        ai_spell_weights[14] = spell_data[0xBB].cost / 10;
    if (has[0xAB] == 2)
        ai_spell_weights[15] = spell_data[0xAB].cost / 5;
    if (has[0xB7] == 2)
        ai_spell_weights[16] = spell_data[0xB7].cost / 5;
    if (has[0xB1] == 2)
        ai_spell_weights[17] = spell_data[0xB1].cost / 10;
    if (has[0xC4] == 2)
        ai_spell_weights[18] = spell_data[0xC4].cost / 2;
    if (has[0xBE] == 2)
        ai_spell_weights[19] = spell_data[0xBE].cost / 5;
    if (has[0xBF] == 2)
        ai_spell_weights[20] = spell_data[0xBF].cost / 5;
    if (Wizard_Knows_Any_City(p) == 0) {
        ai_spell_weights[16] = 0;
        ai_spell_weights[19] = 0;
        ai_spell_weights[18] = 0;
        ai_spell_weights[12] = 0;
        ai_spell_weights[2] = 0;
        ai_spell_weights[10] = 0;
        ai_spell_weights[6] = 0;
        ai_spell_weights[8] = 0;
        ai_spell_weights[11] = 0;
        ai_spell_weights[13] = 0;
    }
    if (AI_Nature_Spells_Opposed() == 1)
        for (i = 1; i <= 2; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Death_Spells_Opposed() == 1)
        for (i = 12; i <= 20; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
    if (AI_Chaos_Spells_Opposed() == 1)
        for (i = 7; i <= 11; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
    r = FUN_06F96(ai_spell_weights, 50);
    switch (r) {
    case 1: return 0x19;
    case 2: return 0x1A;
    case 3: return 0x3A;
    case 4: return 0x44;
    case 5: return 0x50;
    case 6: return 0x55;
    case 7: return 0x6B;
    case 8: return 0x62;
    case 10: return 0x6E;
    case 11: return 0x77;
    case 12: return 0xBD;
    case 13: return 0xBA;
    case 14: return 0xBB;
    case 15: return 0xAB;
    case 16: return 0xB7;
    case 17: return 0xB1;
    case 18: return 0xC4;
    case 19: return 0xBE;
    case 20: return 0xBF;
    }
    return 0;
}
int far FUN_DF758(int p)
{
    int x;
    int y;
    int idx;
    int plane;
    int kind;
    int r;
    char *has;
    int i;

    has = wizard_records[p].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (has[0x03] == 2 && AI_Find_Wall_Of_Stone_City(p, &idx) == 1)
        ai_spell_weights[1] = game_turn / 6;
    if (has[0x12] == 2 && AI_Find_Transmute_Square(p, &x, &y, &plane) == 1)
        ai_spell_weights[2] = 200;
    if (has[0x0F] == 2 && AI_Find_Change_Terrain_Square(p, &x, &y, &plane) == 1)
        ai_spell_weights[3] = 50;
    if (has[0x1C] == 2 && AI_Find_Move_Fortress_City(p, &idx) == 1)
        ai_spell_weights[5] = game_turn / 15;
    if (has[0x25] == 2 && AI_Find_Earth_Gate_City(p, &idx) == 1)
        ai_spell_weights[6] = game_turn / 15;
    if (has[0x1D] == 2 && AI_Find_Gaias_Blessing_City(p, &idx) == 1)
        ai_spell_weights[7] = 300;
    if (has[0x4D] == 2 && AI_Find_Flying_Fortress_City(p, &idx) == 1)
        ai_spell_weights[8] = 100;
    if (has[0x57] == 2 && AI_Find_Wall_Of_Fire_City(p, &idx) == 1)
        ai_spell_weights[9] = game_turn / 20;
    if (has[0x8B] == 2 && AI_Find_Heavenly_Light_City(p, &idx) == 1)
        ai_spell_weights[10] = game_turn / 25;
    if (has[0x94] == 2 && AI_Find_Stream_Of_Life_City(p, &idx) == 1)
        ai_spell_weights[11] = game_turn / 10;
    if (has[0x98] == 2 && AI_Find_Inspirations_City(p, &idx) == 1)
        ai_spell_weights[12] = 300;
    if (has[0x91] == 2 && AI_Find_Prosperity_City(p, &idx) == 1)
        ai_spell_weights[13] = 300;
    if (has[0x99] == 2 && AI_Pick_Astral_Gate_City(p, &idx) == 1)
        ai_spell_weights[14] = 0;
    if (has[0xA3] == 2 && AI_Pick_Dark_Rituals_City(p, &idx) == 1)
        ai_spell_weights[15] = 100;
    if (has[0xB9] == 2 && AI_Pick_Cloud_Of_Shadow_City(p, &idx) == 1)
        ai_spell_weights[16] = game_turn / 20;
    if (has[0x48] == 2 && FUN_E08AD(p, &idx, &kind) == 1)
        ai_spell_weights[17] = 100;
    if (has[0x9B] == 2 && FUN_E0B51(p, &idx) == 1)
        ai_spell_weights[18] = 100;
    if (has[0xB2] == 2 && AI_Find_Wall_Of_Darkness_City(p, &idx) == 1)
        ai_spell_weights[19] = game_turn / 20;
    if (has[0x92] == 2 && AI_Find_Altar_Of_Battle_City(p, &idx) == 1)
        ai_spell_weights[20] = 50;
    if (AI_Life_Spells_Opposed() == 1) {
        for (i = 10; i <= 14; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
        ai_spell_weights[18] = ai_spell_weights[18] * 2 / 3;
        ai_spell_weights[20] = ai_spell_weights[20] * 2 / 3;
    }
    if (AI_Nature_Spells_Opposed() == 1)
        for (i = 1; i <= 7; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Death_Spells_Opposed() == 1) {
        for (i = 15; i <= 16; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else
                ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
        }
        i = 19;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else
            ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
    }
    if (AI_Chaos_Spells_Opposed() == 1) {
        i = 9;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else
            ai_spell_weights[i] = ai_spell_weights[i] < 50 ? ai_spell_weights[i] / 3 : ai_spell_weights[i] / 2;
    }
    r = FUN_06F96(ai_spell_weights, 50);
    switch (r) {
    case 1: return 0x03;
    case 2: return 0x12;
    case 3: return 0x0F;
    case 5: return 0x1C;
    case 6: return 0x25;
    case 7: return 0x1D;
    case 8: return 0x4D;
    case 9: return 0x57;
    case 10: return 0x8B;
    case 11: return 0x94;
    case 12: return 0x98;
    case 13: return 0x91;
    case 14: return 0x99;
    case 15: return 0xA3;
    case 16: return 0xB9;
    case 17: return 0x48;
    case 18: return 0x9B;
    case 19: return 0xB2;
    case 20: return 0x92;
    }
    return 0;
}

/* Global enchantments by index in a wizard's record: 1 Evil Omens, 8 Nature's Wrath,
   15 Tranquility, 16 Life Force. Each test below counts the asking wizard too. */

/* Returns 1 if any wizard has Evil Omens, which hinders Life spells, else 0. */
int far AI_Life_Spells_Opposed(void)
{
    int player;

    for (player = 0; player < num_players; player++)
        if (wizard_records[player].enchantments[1] != 0)
            return 1;
    return 0;
}
/* Returns 1 if any wizard has Tranquility or Nature's Wrath, which hinder Chaos spells, else 0. */
int far AI_Chaos_Spells_Opposed(void)
{
    int player;

    for (player = 0; player < num_players; player++) {
        if (wizard_records[player].enchantments[15] != 0)
            return 1;
        if (wizard_records[player].enchantments[8] != 0)
            return 1;
    }
    return 0;
}

/* Returns 1 if any wizard has Life Force or Nature's Wrath, which hinder Death spells, else 0. */
int far AI_Death_Spells_Opposed(void)
{
    int player;

    for (player = 0; player < num_players; player++) {
        if (wizard_records[player].enchantments[16] != 0)
            return 1;
        if (wizard_records[player].enchantments[8] != 0)
            return 1;
    }
    return 0;
}
/* Returns 1 if any wizard has Evil Omens, which hinders Nature spells, else 0 (as AI_Life_Spells_Opposed). */
int far AI_Nature_Spells_Opposed(void)
{
    int player;

    for (player = 0; player < num_players; player++)
        if (wizard_records[player].enchantments[1] != 0)
            return 1;
    return 0;
}

/* Returns the Disenchant the player knows, Disenchant True before Disenchant Area, else 0. */
int far AI_Pick_Disenchant(int player)
{
    char *spell_status;  /* by spell number */

    spell_status = wizard_records[player].spell_status[0] - 1;
    if (spell_status[0x34] == 2)  /* Disenchant True */
        return 0x34;
    if (spell_status[0xCC] == 2)  /* Disenchant Area */
        return 0xCC;
    return 0;
}

/* Returns the Disjunction the player knows, Disjunction True before Disjunction, else 0. */
int far AI_Pick_Disjunction(int player)
{
    char *spell_status;  /* by spell number */

    spell_status = wizard_records[player].spell_status[0] - 1;
    if (spell_status[0x3D] == 2)  /* Disjunction True */
        return 0x3D;
    if (spell_status[0xD2] == 2)  /* Disjunction */
        return 0xD2;
    return 0;
}

/* Wall of Stone's target: stores in *city the player's most valuable city without City Walls and
   returns 1; returns 0 if there is none. */
int far AI_Find_Wall_Of_Stone_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].buildings[35] == -1  /* City Walls */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}

/* The computer wizard's Astral Gate target: of owner's cities without Astral Gate, stores the one
   with the highest ai_city_own_value in *city and returns 1; returns 0 if there is none. */
/* Transmute's target: of the squares within 2 of the player's cities, takes one with Iron Ore, Coal
   or Silver Ore by the most valuable city, stores its x, y and plane and returns 1; else 0. */
int far AI_Find_Transmute_Square(int player, int *out_x, int *out_y, int *out_plane)
{
    int best_city;
    int best_value;
    int dx;
    int dy;
    int plane;
    int best_x;
    int best_y;
    int best_plane;
    int i;
    int y;
    int x;

/* The computer wizard's Dark Rituals target: of owner's cities with a Temple (built or replaced) and
   without Dark Rituals, stores the one with the highest ai_city_own_value in *city and returns 1; else 0. */
    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != player)
            continue;
        plane = city_list[i].plane;
        for (dy = -2; dy < 3; dy++) {
            y = dy + city_list[i].y;
            if (y < 0)
                continue;
            if (y >= 40)
                continue;
            for (dx = -2; dx < 3; dx++) {
                x = city_list[i].x + dx;
                if (x < 0)
                    x += 60;
                if (x >= 60)
                    x -= 60;
                /* meant for specials 1 to 3, Iron Ore, Coal and Silver Ore; the bit tests also
                   take others, a quirk of the code */
                if ((square_terrain_specials[plane][y][x] & 2 || square_terrain_specials[plane][y][x] & 1 || square_terrain_specials[plane][y][x] & 3)
                    && ai_city_own_value[i] > best_value) {
                    best_city = i;
                    best_value = ai_city_own_value[i];
                    best_x = x;
                    best_y = y;
                    best_plane = plane;
                }
            }
        }
    }
    if (best_city == -1)
        return 0;
    *out_x = best_x;
    *out_y = best_y;
    *out_plane = best_plane;
    return 1;
}

/* Change Terrain's target: of the Desert and Swamp squares within 2 of owner's cities, takes one by
   the most valuable city, stores its x, y and plane and returns 1; else 0. */
int far AI_Find_Change_Terrain_Square(int owner, int *out_x, int *out_y, int *out_plane)
{
    int best_city;
    int best_value;
    int dx;
    int dy;
    int plane;
    int y;
    int best_x;
    int best_y;
    int best_plane;
    int i;
    int x;

    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != owner)
            continue;
        plane = city_list[i].plane;
        for (dy = -2; dy < 3; dy++) {
            y = dy + city_list[i].y;
            if (y < 0)
                continue;
            if (y >= 40)
                continue;
            for (dx = -2; dx < 3; dx++) {
                x = city_list[i].x + dx;
                if (x < 0)
                    x += 60;
                if (x >= 60)
                    x -= 60;
                if ((Square_Is_Desert(x, y, plane) == 1 || Square_Is_Swamp(x, y, plane) == 1)
                    && ai_city_own_value[i] > best_value) {
                    best_city = i;
                    best_value = ai_city_own_value[i];
                    best_x = x;
                    best_y = y;
                    best_plane = plane;
                }
            }
        }
    }
    if (best_city == -1)
        return 0;
    *out_x = best_x;
    *out_y = best_y;
    *out_plane = best_plane;
    return 1;
}

/* Move Fortress's target: stores in *city the player's city whose own units are the strongest,
   if stronger than the fortress city's, and returns 1; returns 0 if there is none. */
int far AI_Find_Move_Fortress_City(int player, int *city)
{
    int best_city;
    int best_strength;
    int fortress_city;
    int i;

    for (i = 0; i < city_count; i++)
        if (city_list[i].x == wizard_fortresses[player].x && city_list[i].y == wizard_fortresses[player].y
            && city_list[i].plane == wizard_fortresses[player].plane)
            fortress_city = i;
    best_city = -1;
    best_strength = ai_city_own_strength[fortress_city];
    for (i = 0; i < city_count; i++)
        if (i != fortress_city && city_list[i].owner == player && ai_city_own_strength[i] > best_strength) {
            best_city = i;
            best_strength = ai_city_own_strength[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}

/* Flying Fortress's target: stores in *city the player's fortress city and returns 1 if that city
   already has Flying Fortress (a quirk of the code), else returns 0. */
int far AI_Find_Flying_Fortress_City(int player, int *city)
{
    int result;
    int fortress_city;
    int i;

    for (i = 0; i < city_count; i++)
        if (city_list[i].x == wizard_fortresses[player].x && city_list[i].y == wizard_fortresses[player].y
            && city_list[i].plane == wizard_fortresses[player].plane)
            fortress_city = i;
    if (city_list[fortress_city].city_spells[8] == 0)  /* Flying Fortress */
        result = -1;
    else
        result = fortress_city;
    if (result == -1)
        return 0;
    *city = result;
    return 1;
}
/* Earth Gate's target: stores in *city the player's most valuable city without Earth Gate and
   returns 1; returns 0 if there is none. */
int far AI_Find_Earth_Gate_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

/* Each turn a computer wizard cancels its Enchantments that work against its own realms (Eternal Night
   unless Death, Evil Omens if Life or Nature, Chaos Surge unless Chaos, Tranquility if Chaos, Life Force
   if Death), and all of them once its mana runs out. */
    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].city_spells[15] == 0  /* Earth Gate */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}
/* Gaia's Blessing's target: stores in *city the player's most valuable city without Gaia's
   Blessing and returns 1; returns 0 if there is none. */
int far AI_Find_Gaias_Blessing_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].city_spells[17] == 0  /* Gaia's Blessing */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}
/* Wall of Fire's target: stores in *city the player's most valuable city without Wall of Fire and
   returns 1; returns 0 if there is none. */
int far AI_Find_Wall_Of_Fire_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].city_spells[0] == 0  /* Wall of Fire */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}
/* Wall of Darkness's target: stores in *city the player's most valuable city without Wall of
   Darkness and returns 1; returns 0 if there is none. */
int far AI_Find_Wall_Of_Darkness_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

/* The computer wizard's unit enchantment target: in player's strongest group outside its cities (else
   the group at its fortress), stores in *unit the unit with the highest upkeep that lacks
   enchantment_bit and passes the filters, and returns 1; returns 0 if there is none. no_fantastic
   leaves out fantastic units, fantastic_only all others, above_type_28 unit types up to 0x28;
   movement_spell admits Floating Island and rates units whose type flies or swims at 0. */
    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].city_spells[23] == 0  /* Wall of Darkness */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}

/* Heavenly Light's target: stores in *city the player's most valuable city without Heavenly Light
   and returns 1; returns 0 if there is none. */
int far AI_Find_Heavenly_Light_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].city_spells[21] == 0  /* Heavenly Light */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}

/* Altar of Battle's target: stores in *city the player's most valuable city without Altar of
   Battle and returns 1; returns 0 if there is none. */
int far AI_Find_Altar_Of_Battle_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].city_spells[24] == 0  /* Altar of Battle */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}

/* Whether owner's Summoning Circle stands in its fortress city: 1 if so, else 0 (0 too if either
   square has no city). */
/* Stream of Life's target: stores in *city the player's most valuable city without Stream of Life
   and returns 1; returns 0 if there is none. */
int far AI_Find_Stream_Of_Life_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].city_spells[16] == 0  /* Stream of Life */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}

/* Inspirations' target: stores in *city the player's most valuable city without Inspirations and
   returns 1; returns 0 if there is none. */
int far AI_Find_Inspirations_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].city_spells[18] == 0  /* Inspirations */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}

/* Prosperity's target: stores in *city the player's most valuable city without Prosperity and
   returns 1; returns 0 if there is none. */
int far AI_Find_Prosperity_City(int player, int *city)
{
    int best_city;
    int best_value;
    int i;

    best_city = -1;
    best_value = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == player && city_list[i].city_spells[19] == 0  /* Prosperity */
            && ai_city_own_value[i] > best_value) {
            best_city = i;
            best_value = ai_city_own_value[i];
        }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}

int far AI_Pick_Astral_Gate_City(int owner, int *city)
{
    int best;
    int max;
    int i;

    best = -1;
    max = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == owner && city_list[i].city_spells[0x57 - 0x43] == 0  /* Astral Gate */
            && ai_city_own_value[i] > max) {
            best = i;
            max = ai_city_own_value[i];
        }
    if (best == -1)
        return 0;
    *city = best;
    return 1;
}

int far AI_Pick_Dark_Rituals_City(int owner, int *city)
{
    int best;
    int max;
    int i;

    best = -1;
    max = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == owner && city_list[i].city_spells[0x45 - 0x43] == 0  /* Dark Rituals */
            && (city_list[i].buildings[0x36 - 0x1F] == 1 || city_list[i].buildings[0x36 - 0x1F] == 0)  /* Temple */
            && ai_city_own_value[i] > max) {
            best = i;
            max = ai_city_own_value[i];
        }
    if (best == -1)
        return 0;
    *city = best;
    return 1;
}

int far AI_Pick_Cloud_Of_Shadow_City(int owner, int *city)
{
    int best;
    int max;
    int i;

    best = -1;
    max = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == owner && city_list[i].city_spells[0x49 - 0x43] == 0  /* Cloud of Shadow */
            && ai_city_own_value[i] > max) {
            best = i;
            max = ai_city_own_value[i];
        }
    if (best == -1)
        return 0;
    *city = best;
    return 1;
}

int far FUN_E08AD(int owner, int *out, int *kind_out)
{
    int max;
    int first;
    int second;
    int kind;
    int best;
    int i;

    best = -1;
    max = 0;
    first = wizard_records[0].primary_realm;
    second = wizard_records[0].secondary_realm;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != owner)
            continue;
        if (ai_city_own_value[i] <= max)
            continue;
        if (first == 0 && city_list[i].city_spells[0x4C - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 0;
        } else if (first == 2 && city_list[i].city_spells[0x4E - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 2;
        } else if (first == 1 && city_list[i].city_spells[0x4D - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 1;
        } else if (first == 4 && city_list[i].city_spells[0x50 - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 4;
        } else if (first == 3 && city_list[i].city_spells[0x4F - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 3;
        } else if (second == 0 && city_list[i].city_spells[0x4C - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 0;
        } else if (second == 2 && city_list[i].city_spells[0x4E - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 2;
        } else if (second == 1 && city_list[i].city_spells[0x4D - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 1;
        } else if (second == 4 && city_list[i].city_spells[0x50 - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 4;
        } else if (second == 3 && city_list[i].city_spells[0x4F - 0x43] == 0) {
            best = i;
            max = ai_city_own_value[i];
            kind = 3;
        } else if (FUN_0FFA8(10) == 1) {
            best = i;
            max = ai_city_own_value[i];
            kind = FUN_0FFA8(5) - 1;
        }
    }
    if (best == -1)
        return 0;
    *out = best;
    *kind_out = kind;
    return 1;
}

int far FUN_E0B51(int owner, int *out)
{
    int max;
    int first;
    int second;
    int best;
    int i;

    best = -1;
    max = 0;
    first = wizard_records[0].primary_realm;
    second = wizard_records[0].secondary_realm;
    if (first == 4 || second == 4 || first == 2 || second == 2 || FUN_0FFA8(10) == 1)
        for (i = 0; i < city_count; i++)
            if (city_list[i].owner == owner && ai_city_own_value[i] > max && city_list[i].city_spells[0x59 - 0x43] == 0) {
                best = i;
                max = ai_city_own_value[i];
            }
    if (best == -1)
        return 0;
    *out = best;
    return 1;
}

void far FUN_E0C05(int p)
{
    char *has;
    int row;
    int i;

    has = wizard_records[p].spell_status[0] - 1;
    row = 0;
    for (i = 0; i < 0xD3; i++) {
        if (has[i] == 2) {
            Far_String_Copy(near_buffer, 0, &spell_data[i]);
            FUN_0D192(0x14, row, near_buffer);
            row++;
        }
    }
    Copy_Shown_Page_To_Back_Page();
    Disable_Redraw_Routine();
    FUN_1BF7E();
}

int far FUN_E0C7A(int type)
{
    if (Is_Debug_Disabled() == 1)
        return 0;
    Far_String_Copy(near_buffer, 0, &spell_data[type]);
    strcat(near_buffer, " could not be found for CP.");
    FUN_07689(near_buffer);
}

void far AI_Cancel_Harmful_Enchantments(int player)
{
    /* Eternal Night */
    if (wizard_records[player].enchantments[0] != 0 && wizard_records[player].primary_realm != 4 && wizard_records[player].secondary_realm != 4)
        wizard_records[player].enchantments[0] = 0;
    /* Evil Omens */
    if (wizard_records[player].enchantments[1] != 0 &&
        (wizard_records[player].primary_realm == 3 || wizard_records[player].secondary_realm == 3 ||
         wizard_records[player].primary_realm == 0 || wizard_records[player].secondary_realm == 0))
        wizard_records[player].enchantments[1] = 0;
    /* Chaos Surge */
    if (wizard_records[player].enchantments[10] != 0 && wizard_records[player].primary_realm != 2 && wizard_records[player].secondary_realm != 2)
        wizard_records[player].enchantments[10] = 0;
    /* Tranquility */
    if (wizard_records[player].enchantments[15] != 0 && (wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2))
        wizard_records[player].enchantments[15] = 0;
    /* Life Force */
    if (wizard_records[player].enchantments[16] != 0 && (wizard_records[player].primary_realm == 4 || wizard_records[player].secondary_realm == 4))
        wizard_records[player].enchantments[16] = 0;
    if (wizard_records[player].mana == 0) {
        /* one statement each, not a loop: the code clears the 24 one by one */
        wizard_records[player].enchantments[0] = 0;
        wizard_records[player].enchantments[1] = 0;
        wizard_records[player].enchantments[2] = 0;
        wizard_records[player].enchantments[3] = 0;
        wizard_records[player].enchantments[4] = 0;
        wizard_records[player].enchantments[5] = 0;
        wizard_records[player].enchantments[6] = 0;
        wizard_records[player].enchantments[7] = 0;
        wizard_records[player].enchantments[8] = 0;
        wizard_records[player].enchantments[9] = 0;
        wizard_records[player].enchantments[10] = 0;
        wizard_records[player].enchantments[11] = 0;
        wizard_records[player].enchantments[12] = 0;
        wizard_records[player].enchantments[13] = 0;
        wizard_records[player].enchantments[14] = 0;
        wizard_records[player].enchantments[15] = 0;
        wizard_records[player].enchantments[16] = 0;
        wizard_records[player].enchantments[17] = 0;
        wizard_records[player].enchantments[18] = 0;
        wizard_records[player].enchantments[19] = 0;
        wizard_records[player].enchantments[20] = 0;
        wizard_records[player].enchantments[21] = 0;
        wizard_records[player].enchantments[22] = 0;
        wizard_records[player].enchantments[23] = 0;
    }
}

int far FUN_E0F89(int kind, int *out, int type, int p)
{
    int mode;
    int blocked;
    int i;
    int best;
    int max;

    if (kind == 5) {
        switch (type) {
        case 0xB2: return AI_Find_Wall_Of_Darkness_City(p, out);
        case 0x03: return AI_Find_Wall_Of_Stone_City(p, out);
        case 0x1C: return AI_Find_Move_Fortress_City(p, out);
        case 0x25: return AI_Find_Earth_Gate_City(p, out);
        case 0x4D: return AI_Find_Flying_Fortress_City(p, out);
        case 0x57: return AI_Find_Wall_Of_Fire_City(p, out);
        case 0x8B: return AI_Find_Heavenly_Light_City(p, out);
        case 0x92: return AI_Find_Altar_Of_Battle_City(p, out);
        case 0x98: return AI_Find_Inspirations_City(p, out);
        case 0x94: return AI_Find_Stream_Of_Life_City(p, out);
        case 0x99: return AI_Pick_Astral_Gate_City(p, out);
        case 0x91: return AI_Find_Prosperity_City(p, out);
        case 0x9B: return FUN_E0B51(p, out);
        case 0xB9: return AI_Pick_Cloud_Of_Shadow_City(p, out);
        case 0xCB: return FUN_E38DE(p, out);
        case 0xA3: return AI_Pick_Dark_Rituals_City(p, out);
        case 0x1D: return AI_Find_Gaias_Blessing_City(p, out);
        default: FUN_E0C7A(type);
        }
    } else if (kind == 6) {
        if (type == 0x1A || type == 0x6E || type == 0x77)
            mode = 0;
        else if (type == 0xB7 || type == 0xBE || type == 0xC4 || type == 0xBD)
            mode = 1;
        else
            FUN_E0C7A(type);
        best = -1;
        max = 0;
        for (i = 0; i < city_count; i++) {
            if (ai_city_enemy_value[i] > max && city_list[i].owner != 5 && city_list[i].city_spells[0x59 - 0x43] == 0
                && ((mode == 0 && city_list[i].city_spells[0x4E - 0x43] == 0)
                    || (mode == 1 && city_list[i].city_spells[0x50 - 0x43] == 0))
                && (type != 0xB7 || wizard_records[city_list[i].owner].spell_books[4] != 0)
                && Far_Test_Bit(p, &city_list[i].known_to_wizards) != 0) {
            blocked = 0;
            switch (type) {
            case 0x1A: break;
            case 0x6E:
                if (city_list[i].city_spells[0x44 - 0x43] != 0)
                    blocked = 1;
                break;
            case 0x77: break;
            case 0xB7:
                if (city_list[i].city_spells[0x46 - 0x43] != 0)
                    blocked = 1;
                break;
            case 0xBE:
                if (city_list[i].city_spells[0x47 - 0x43] != 0)
                    blocked = 1;
                break;
            case 0xC4:
                if (city_list[i].city_spells[0x48 - 0x43] != 0)
                    blocked = 1;
                break;
            case 0xBD:
                if (city_list[i].city_spells[0x4A - 0x43] != 0)
                    blocked = 1;
                break;
            }
            if (blocked == 0) {
                max = ai_city_enemy_value[i];
                best = i;
            }
            }
        }
        if (best == -1)
            return 0;
        *out = best;
        return 1;
    } else
        FUN_E0C7A(type);
}

/* Returns 1 if the player knows of any city (its bit in known_to_wizards), else 0. */
int far Wizard_Knows_Any_City(int player)
{
    int i;

    for (i = 0; i < city_count; i++)
        if (Far_Test_Bit(player, &city_list[i].known_to_wizards) != 0)
            return 1;
    return 0;
}
int far FUN_E1330(int kind, int *out, int type, int p)
{
    if (kind == 0) {
        switch (type) {
        case 0x02: return AI_Pick_Unit_Enchantment_Target(p, 0x00000200L, out, 0, 0, 0, 0, 0);
        case 0x07: return AI_Pick_Unit_Enchantment_Target(p, 0x00000800L, out, 0, 0, 0, 0, 0);
        case 0x08: return AI_Pick_Unit_Enchantment_Target(p, 0x00000100L, out, 0, 0, 0, 1, 0);
        case 0x10: return AI_Pick_Unit_Enchantment_Target(p, 0x00000080L, out, 0, 0, 0, 0, 0);
        case 0x15: return AI_Pick_Unit_Enchantment_Target(p, 0x00000400L, out, 0, 0, 0, 0, 0);
        case 0x18: return AI_Pick_Unit_Enchantment_Target(p, 0x00001000L, out, 0, 0, 0, 0, 0);
        case 0x1F: return AI_Pick_Unit_Enchantment_Target(p, 0x00000040L, out, 0, 0, 0, 0, 0);
        case 0x29: return AI_Pick_Unit_Enchantment_Target(p, 0x00040000L, out, 0, 0, 0, 0, 0);
        case 0x33: return 0;
        case 0x38: return AI_Pick_Unit_Enchantment_Target(p, 0x00020000L, out, 0, 0, 0, 1, 0);
        case 0x36: return AI_Pick_Unit_Enchantment_Target(p, 0x00004000L, out, 0, 1, 0, 0, 0);
        case 0x3F: return AI_Pick_Unit_Enchantment_Target(p, 0x00010000L, out, 0, 0, 0, 0, 0);
        case 0x45: return AI_Pick_Unit_Enchantment_Target(p, 0x00080000L, out, 0, 0, 0, 0, 0);
        case 0x3E: return AI_Pick_Unit_Enchantment_Target(p, 0x00008000L, out, 0, 0, 0, 0, 0);
        case 0x5D: return AI_Pick_Unit_Enchantment_Target(p, 0x00000000L, out, 1, 0, 0, 0, 0);
        case 0x56: return AI_Pick_Unit_Enchantment_Target(p, 0x00200000L, out, 1, 0, 0, 0, 0);
        case 0x63: return AI_Pick_Unit_Enchantment_Target(p, 0x00000001L, out, 0, 0, 0, 0, 0);
        case 0x7C: return AI_Pick_Unit_Enchantment_Target(p, 0x00800000L, out, 1, 0, 0, 0, 0);
        case 0x04: return AI_Pick_Unit_Enchantment_Target(p, 0x08000000L, out, 1, 0, 0, 0, 0);
        case 0x79: return AI_Pick_Unit_Enchantment_Target(p, 0x02000000L, out, 0, 0, 0, 0, 0);
        case 0x7B: return AI_Pick_Unit_Enchantment_Target(p, 0x00002000L, out, 0, 0, 0, 0, 0);
        case 0x7E: return AI_Pick_Unit_Enchantment_Target(p, 0x20000000L, out, 0, 0, 0, 0, 0);
        case 0x82: return AI_Pick_Unit_Enchantment_Target(p, 0x01000000L, out, 0, 0, 0, 0, 0);
        case 0x83: return AI_Pick_Unit_Enchantment_Target(p, 0x00400000L, out, 0, 0, 0, 0, 0);
        case 0x8F: return AI_Pick_Unit_Enchantment_Target(p, 0x80000000L, out, 0, 0, 0, 0, 0);
        case 0x8A: return AI_Pick_Unit_Enchantment_Target(p, 0x10000000L, out, 0, 0, 0, 1, 0);
        case 0x8D: return AI_Pick_Unit_Enchantment_Target(p, 0x04000000L, out, 0, 0, 0, 0, 0);
        case 0x90: return AI_Pick_Unit_Enchantment_Target(p, 0x40000000L, out, 0, 0, 0, 0, 0);
        case 0xA4: return AI_Pick_Unit_Enchantment_Target(p, 0x00000008L, out, 0, 0, 0, 0, 0);
        case 0xAD: return AI_Pick_Unit_Enchantment_Target(p, 0x00000000L, out, 1, 0, 1, 0, 0);
        case 0xAF: return AI_Pick_Unit_Enchantment_Target(p, 0x00000010L, out, 0, 0, 0, 0, 0);
        case 0xB5: return AI_Pick_Unit_Enchantment_Target(p, 0x00000020L, out, 0, 0, 0, 0, 0);
        case 0x5E: return AI_Pick_Unit_Enchantment_Target(p, 0x00100000L, out, 1, 0, 0, 0, 0);
        case 0x2C: return AI_Pick_Unit_Enchantment_Target(p, 0x00000002L, out, 0, 0, 0, 0, 0);
        default: FUN_E0C7A(type);
        }
    } else
        FUN_E0C7A(type);
    return 0;
}

int far AI_Pick_Unit_Enchantment_Target(int player, long enchantment_bit, int *unit, int no_fantastic, int fantastic_only,
                  int above_type_28, int movement_spell, int unused)
{
    int value;
    int best;
    int plane;
    int max;
    int in_city;
    int group;
    register int i;
    register int j;

    group = -1;
    max = 0;
    for (i = 0; i < ai_num_own_groups; i++) {
        in_city = 0;
        /* The code compares these as ints (cwde on both sides), the unit_list ones below as bytes. */
        for (j = 0; j < city_count && in_city == 0; j++)
            if (ai_own_groups[i].x == (int)city_list[j].x && ai_own_groups[i].y == (int)city_list[j].y
                && ai_own_groups[i].plane == (int)city_list[j].plane)
                in_city = 1;
        if (in_city == 0 && ai_own_groups[i].strength > max) {
            group = i;
            max = ai_own_groups[i].strength;
        }
    }
    if (group == -1)
        for (i = 0; i < ai_num_own_groups; i++)
            if (ai_own_groups[i].x == (int)wizard_fortresses[player].x && ai_own_groups[i].y == (int)wizard_fortresses[player].y
                && ai_own_groups[i].plane == (int)wizard_fortresses[player].plane)
                group = i;
    best = -1;
    max = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x != ai_own_groups[group].x)
            continue;
        if (unit_list[i].y != ai_own_groups[group].y)
            continue;
        if (unit_list[i].plane != ai_own_groups[group].plane)
            continue;
        if (no_fantastic != 0 && unit_list[i].unit_type >= 0x9A)  /* 0x9A Magic Spirit, the first fantastic unit */
            continue;
        if (fantastic_only != 0 && unit_list[i].unit_type < 0x9A)
            continue;
        if (unit_types[unit_list[i].unit_type].transport_capacity != 0)
            continue;
        if (unit_types[unit_list[i].unit_type].abilities & 0x20)   /* Create Outpost */
            continue;
        if (unit_types[unit_list[i].unit_type].abilities & 0x400)  /* Meld With Node */
            continue;
        if (above_type_28 != 0 && unit_list[i].unit_type <= 0x28)
            continue;
        if (unit_list[i].enchantments & enchantment_bit)
            continue;
        if (movement_spell != 1 && unit_list[i].unit_type == 0xBE)  /* Floating Island */
            continue;
        value = unit_types[unit_list[i].unit_type].upkeep;
        plane = unit_list[i].plane;  /* never used */
        if (movement_spell == 1) {
            if (unit_types[unit_list[i].unit_type].abilities & 0x20)
                value *= 20;
            if (unit_types[unit_list[i].unit_type].movement_flags & 8 || unit_types[unit_list[i].unit_type].movement_flags & 4)
                value = 0;
        }
        if (value > max) {
            best = i;
            max = value;
        }
    }
    if (best == -1)
        return 0;
    *unit = best;
    return 1;
}
int far FUN_E1AEB(int *out, int spell)
{
    int plane;
    int max;
    int best;
    int i;

    if (spell != 0xBA || ai_num_hostile_wizards == 0)
        return 0;
    if (FUN_0FFA8(2) == 1)
        plane = 0;
    else
        plane = FUN_0FFA8(ai_num_hostile_wizards);
    best = -1;
    max = 0;
    for (i = 0; i < 30; i++)
        if (magic_nodes[i].owner == plane && magic_nodes[i].power > max && (magic_nodes[i].f_2E & 1) == 1) {
            max = magic_nodes[i].power;
            best = i;
        }
    if (best == -1)
        return 0;
    *out = best;
    return 1;
}
int far FUN_E1BB3(int *target, int *item, int type, int player)
{
    int p;
    int i;
    int j;
    int best_item;
    int best_p;
    int max;
    char w[6][25];

    for (i = 0; i < 6; i++)
        for (j = 0; j < 25; j++)
            w[i][j] = 0;
    p = 0;
    if (type == 0x4C) {
        for (i = 0; i < num_players; i++) {
            if (i == player)
                continue;
            p = i;
            if (wizard_records[p].enchantments[0] != 0) {
                if (wizard_records[player].primary_realm == 4 || wizard_records[player].secondary_realm == 4)
                    w[p][0] = 30;
                else
                    w[p][0] = 100;
            }
            if (wizard_records[p].enchantments[1] != 0)
                w[p][1] = 10;
            if (wizard_records[p].enchantments[2] != 0)
                w[p][2] = 50;
            if (wizard_records[p].enchantments[3] != 0)
                w[p][3] = 20;
            if (wizard_records[p].enchantments[4] != 0)
                w[p][4] = 15;
            if (wizard_records[p].enchantments[5] != 0)
                w[p][5] = 100;
            if (wizard_records[p].enchantments[6] != 0)
                w[p][6] = 10;
            if (wizard_records[p].enchantments[7] != 0)
                w[p][7] = 10;
            if (wizard_records[p].enchantments[8] != 0)
                w[p][8] = 20;
            if (wizard_records[p].enchantments[9] != 0)
                w[p][9] = 20;
            if (wizard_records[p].enchantments[10] != 0) {
                if (wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    w[p][10] = 30;
                else
                    w[p][10] = 100;
            }
            if (wizard_records[p].enchantments[11] != 0)
                w[p][11] = 50;
            if (wizard_records[p].enchantments[12] != 0)
                w[p][12] = 20;
            if (wizard_records[p].enchantments[13] != 0)
                w[p][13] = 30;
            if (wizard_records[p].enchantments[14] != 0)
                w[p][14] = 40;
            if (wizard_records[p].enchantments[15] != 0)
                w[p][15] = 30;
            if (wizard_records[p].enchantments[16] != 0)
                w[p][16] = 30;
            if (wizard_records[p].enchantments[17] != 0)
                w[p][17] = 20;
            if (wizard_records[p].enchantments[18] != 0)
                w[p][18] = 15;
            if (wizard_records[p].enchantments[19] != 0)
                w[p][19] = 30;
            if (wizard_records[p].enchantments[20] != 0)
                w[p][20] = 10;
            if (wizard_records[p].enchantments[21] != 0)
                w[p][21] = 60;
            if (wizard_records[p].enchantments[22] != 0)
                w[p][22] = 1;
            if (wizard_records[p].enchantments[23] != 0)
                w[p][23] = 1;
        }
        best_item = -1;
        best_p = -1;
        max = 0;
        for (p = 0; p < 6; p++)
            for (i = 0; i < 25; i++)
                if (w[p][i] > max) {
                    best_p = p;
                    max = w[p][i];
                    best_item = i;
                }
        if (best_item == -1) {
fail:
            return 0;
        }
        goto found;
    } else if (type == 0xD2 || type == 0x3D) {
        for (i = 0; i < num_players; i++) {
            if (i == player)
                continue;
            p = i;
            if (wizard_records[p].enchantments[0] != 0) {
                if (wizard_records[player].primary_realm == 3 || wizard_records[player].secondary_realm == 3)
                    w[p][0] = 200;
                else
                    w[p][0] = 50;
            }
            if (wizard_records[p].enchantments[1] != 0) {
                if (wizard_records[player].primary_realm == 3 || wizard_records[player].secondary_realm == 3
                    || wizard_records[player].primary_realm == 0 || wizard_records[player].secondary_realm == 0)
                    w[p][1] = 200;
                else
                    w[p][1] = 0;
            }
            if (wizard_records[p].enchantments[2] != 0)
                w[p][2] = 50;
            if (wizard_records[p].enchantments[3] != 0)
                w[p][3] = 20;
            if (wizard_records[p].enchantments[4] != 0)
                w[p][4] = 15;
            if (wizard_records[p].enchantments[5] != 0)
                w[p][5] = 250;
            if (wizard_records[p].enchantments[6] != 0)
                w[p][6] = 10;
            if (wizard_records[p].enchantments[7] != 0)
                w[p][7] = 10;
            if (wizard_records[p].enchantments[8] != 0) {
                if (wizard_records[player].primary_realm == 4 || wizard_records[player].secondary_realm == 4
                    || wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    w[p][8] = 200;
                else
                    w[p][8] = 0;
            }
            if (wizard_records[p].enchantments[9] != 0) {
                if (wizard_records[player].primary_realm == 4)
                    w[p][9] = 0;
                else
                    w[p][9] = 50;
            }
            if (wizard_records[p].enchantments[10] != 0) {
                if (wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    w[p][10] = 0;
                else
                    w[p][10] = 100;
            }
            if (wizard_records[p].enchantments[11] != 0)
                w[p][11] = 50;
            if (wizard_records[p].enchantments[12] != 0)
                w[p][12] = 20;
            if (wizard_records[p].enchantments[13] != 0)
                w[p][13] = 30;
            if (wizard_records[p].enchantments[14] != 0)
                w[p][14] = 40;
            if (wizard_records[p].enchantments[15] != 0) {
                if (wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    w[p][15] = 200;
                else
                    w[p][15] = 0;
            }
            if (wizard_records[p].enchantments[16] != 0) {
                if (wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    w[p][16] = 200;
                else
                    w[p][16] = 0;
            }
            if (wizard_records[p].enchantments[17] != 0)
                w[p][17] = 20;
            if (wizard_records[p].enchantments[18] != 0)
                w[p][18] = 15;
            if (wizard_records[p].enchantments[19] != 0)
                w[p][19] = 30;
            if (wizard_records[p].enchantments[20] != 0)
                w[p][20] = 10;
            if (wizard_records[p].enchantments[21] != 0)
                w[p][21] = 60;
            if (wizard_records[p].enchantments[22] != 0)
                w[p][22] = 1;
            if (wizard_records[p].enchantments[23] != 0)
                w[p][23] = 1;
        }
        best_item = -1;
        best_p = -1;
        max = 0;
        for (p = 0; p < num_players; p++)
            for (i = 0; i < 25; i++)
                if (w[p][i] > max) {
                    best_p = p;
                    max = w[p][i];
                    best_item = i;
                }
        if (best_item == -1)
            goto fail;
found:
        *target = best_p;
        *item = best_item;
        return 1;
    }
    FUN_E0C7A(type);
}

/* Stores kind in an unused local at the end, as the code does. */
int far FUN_E25A2(int kind, int *out_x, int *out_y, int *out_plane, int type, int owner)
{
    int k;

    if (type == 0x12)
        return AI_Find_Transmute_Square(owner, out_x, out_y, out_plane);
    else if (type == 0x0F)
        return AI_Find_Change_Terrain_Square(owner, out_x, out_y, out_plane);
    else if (type == 0x19 || type == 0x6B || type == 0xBB || type == 0x44)
        return AI_Pick_Enemy_Group_Square(owner, out_x, out_y, out_plane);
    else if (type == 0x2B)
        return FUN_E2904(owner, out_x, out_y, out_plane);
    else if (type == 0x37)
        return AI_Pick_Enchant_Road_Square(owner, out_x, out_y, out_plane);
    else if (type == 0x34 || type == 0xCC)
        return FUN_E2C5F(owner, out_x, out_y, out_plane);
    else if (type == 0x55 || type == 0x62)
        return FUN_E3016(owner, out_x, out_y, out_plane, type);
    else if (type == 0x84)
        return AI_Pick_Plane_Shift_Square(owner, out_x, out_y, out_plane);
    else if (type == 0x13)
        return AI_Pick_Natures_Cures_Square(owner, out_x, out_y, out_plane);
    else
        FUN_E0C7A(type);
    k = kind;
}
/* The target of Ice Storm, Fire Storm, Black Wind and Stasis: stores the square of the strongest enemy
   group that owner's cities (within their scouting range) or units (within 2) see and returns 1; else 0.
   The distance checks index city_list and unit_list by i, not j, as the code does. */
int far AI_Pick_Enemy_Group_Square(int owner, int *out_x, int *out_y, int *out_plane)
{
    int best_x;
    int best_y;
    int best_plane;
    unsigned best_strength;
    int range;
    int found;
    int x;
    int y;
    int plane;
    register int i;
    register int j;

    best_x = -1;
    best_strength = 0;
    for (i = 0; i < ai_num_enemy_groups; i++) {
        if (enemy_groups[i].strength > best_strength) {
            found = 0;
            x = enemy_groups[i].x;
            y = enemy_groups[i].y;
            plane = enemy_groups[i].plane;
            for (j = 0; j < city_count && found == 0; j++) {
                if (city_list[j].owner != owner)
                    continue;
                if (city_list[j].plane != plane)
                    continue;
                range = 2;
                if (city_list[j].buildings[35] == 1)  /* City Walls */
                    range = 3;
                if (city_list[j].buildings[18] == 1)  /* Oracle */
                    range = 5;
                if (Wrapped_Distance(x, y, city_list[i].x, city_list[i].y, 60) <= range) {
                    best_strength = enemy_groups[i].strength;
                    best_x = x;
                    best_y = y;
                    best_plane = plane;
                    found = 1;
                }
            }
            if (found == 0) {
                range = 2;
                for (j = 0; j < unit_count && found == 0; j++)
                    if (unit_list[j].owner == owner && unit_list[j].plane == plane
                        && Wrapped_Distance(x, y, unit_list[i].x, unit_list[i].y, 60) <= range) {
                        best_strength = enemy_groups[i].strength;
                        best_x = x;
                        best_y = y;
                        best_plane = plane;
                        found = 1;
                    }
            }
        }
    }
    if (best_x == -1)
        return 0;
    *out_x = best_x;
    *out_y = best_y;
    *out_plane = best_plane;
    return 1;
}
int far FUN_E2904(int owner, int *out_x, int *out_y, int *out_plane)
{
    int x;
    int y;
    int dir;
    int plane;
    int side;
    int found_x;
    int found_y;
    int o;
    int tries;
    int idx;
    register int r;
    register int found;

    o = owner;
    found = 0;
    for (tries = 0; tries < 200 && found == 0; tries++) {
        idx = FUN_0FFA8(city_count) - 1;
        if (city_list[idx].owner == owner) {
            found = 1;
            plane = city_list[idx].plane;
            x = city_list[idx].x;
            y = city_list[idx].y;
        }
    }
    if (found == 0)
        return 0;
    r = 0;
    dir = 1;
    side = 0;
    found = 0;
    while (found == 0 && r < 10) {
        if (dir == 0) {
            if (side == 0) {
                if (Square_Takes_Floating_Island(x + r, y, plane) == 1) {
                    found = 1;
                    found_x = x + r;
                    found_y = y;
                }
                side = 1;
            } else {
                if (Square_Takes_Floating_Island(x, y + r, plane) == 1) {
                    found = 1;
                    found_x = x;
                    found_y = y + r;
                }
                side = 0;
                dir = 1;
            }
        } else {
            if (side == 0) {
                if (Square_Takes_Floating_Island(x - r, y, plane) == 1) {
                    found = 1;
                    found_x = x - r;
                    found_y = y;
                }
                side = 1;
            } else {
                if (Square_Takes_Floating_Island(x, y - r, plane) == 1) {
                    found = 1;
                    found_x = x;
                    found_y = y - r;
                }
                side = 0;
                r++;
                dir = 0;
            }
        }
    }
    if (found == 0)
        return 0;
    *out_x = found_x;
    *out_y = found_y;
    *out_plane = plane;
    return 1;
}
/* The computer wizard's Enchant Road target: of all cities, the one with the highest
   ai_city_own_strength whose square has a road but no enchanted road; stores its square and returns 1,
   else 0. owner is copied but unused. The square tests use the city's own square for every dx, dy,
   not the square dx, dy from it, as the code does. */
int far AI_Pick_Enchant_Road_Square(int owner, int *out_x, int *out_y, int *out_plane)
{
    int dx;
    int dy;
    int strength;
    int max;
    int has_road;
    int has_enchanted_road;
    int unused_owner;
    register int i;
    register int best;

    unused_owner = owner;
    best = -1;
    max = 0;
    for (i = 0; i < city_count; i++) {
        strength = ai_city_own_strength[i];
        if (strength > max) {
            has_road = 0;
            has_enchanted_road = 0;
            for (dy = -2; dy < 3; dy++) {
                for (dx = -2; dx < 3; dx++) {
                    if (dx == 0 && dy == 0)
                        continue;
                    if (square_flags[city_list[i].plane][city_list[i].y][city_list[i].x] & 8) {
                        has_road = 1;
                        if (square_flags[city_list[i].plane][city_list[i].y][city_list[i].x] & 0x10)
                            has_enchanted_road = 1;
                    }
                }
            }
            if (has_road == 1 && has_enchanted_road == 0) {
                best = i;
                max = strength;
            }
        }
    }
    if (best == -1)
        return 0;
    *out_x = city_list[best].x;
    *out_y = city_list[best].y;
    *out_plane = city_list[best].plane;
    return 1;
}
/* The unit result reads unit_list at best_stack, not best_unit, as the code does. */
int far FUN_E2C5F(int owner, int *out_x, int *out_y, int *out_plane)
{
    int max;
    int best_node;
    int best_stack;
    int best_unit;
    int terrain;
    register int i;

    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == 0 && city_list[i].city_spells[0x4B - 0x43] != 0 && FUN_0FFA8(2) == 1) {
            *out_x = city_list[i].x;
            *out_y = city_list[i].y;
            *out_plane = city_list[i].plane;
            return 1;
        }
    best_node = -1;
    max = 0;
    for (i = 0; i < 30; i++)
        if (magic_nodes[i].owner == owner && (magic_nodes[i].f_2E & 1) > 0 && magic_nodes[i].power > max) {
            best_node = i;
            max = magic_nodes[i].power;
        }
    if (best_node != -1) {
        *out_x = magic_nodes[best_node].x;
        *out_y = magic_nodes[best_node].y;
        *out_plane = magic_nodes[best_node].plane;
        return 1;
    }
    best_stack = -1;
    max = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == owner
            && (city_list[i].city_spells[0x47 - 0x43] != 0 || city_list[i].city_spells[0x4A - 0x43] != 0
                || city_list[i].city_spells[0x44 - 0x43] != 0 || city_list[i].city_spells[0x46 - 0x43] != 0)
            && ai_city_own_value[i] > max) {
            best_stack = i;
            max = ai_city_own_value[i];
        }
    if (best_stack != -1) {
        *out_x = city_list[best_stack].x;
        *out_y = city_list[best_stack].y;
        *out_plane = city_list[best_stack].plane;
        return 1;
    }
    terrain = square_landmass[wizard_fortresses[owner].plane][wizard_fortresses[owner].y][wizard_fortresses[owner].x];
    best_unit = -1;
    max = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner != 0)
            continue;
        if (unit_list[i].enchantments == 0)
            continue;
        if (square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == terrain
            && unit_types[unit_list[i].unit_type].cost > max) {
            best_unit = i;
            max = unit_types[unit_list[i].unit_type].cost;
        }
    }
    if (best_unit != -1) {
        *out_x = unit_list[best_stack].x;
        *out_y = unit_list[best_stack].y;
        *out_plane = unit_list[best_stack].plane;
        return 1;
    }
    return 0;
}

/* The result's plane is the last tried record's, not best_plane, as the code does. */
int far FUN_E3016(int owner, int *out_x, int *out_y, int *out_plane, int mode)
{
    int max;
    int found;
    int dx;
    int dy;
    int done;
    int tries;
    int best_x;
    int best_y;
    int y;
    int best_plane;
    int plane;
    int corner;
    register int i;
    register int x;

    found = -1;
    max = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == owner)
            continue;
        if (city_list[i].owner == 5)
            continue;
        if (ai_city_enemy_value[i] <= max)
            continue;
        if (Far_Test_Bit(owner, &city_list[i].known_to_wizards) == 0)
            continue;
        plane = city_list[i].plane;
        for (tries = 0, done = 0; tries < 25 && done == 0; tries++) {
            dx = FUN_0FFA8(5) - 3;
            dy = FUN_0FFA8(5) - 3;
            if ((dx == -2 && (dy == -2 || dy == 2)) || (dx == 2 && (dy == -2 || dy == 2)))
                corner = 1;
            else
                corner = 0;
            x = dx + city_list[i].x;
            y = dy + city_list[i].y;
            if (corner == 0 && x > 0 && x < 60 && y > 0 && y < 40
                && Square_Is_Land(x, y, plane) == 1 && Square_Is_Volcano(x, y, plane) == 0
                && Square_Has_Corruption(x, y, plane) == 0
                && (mode == 0x55
                    || (Square_Is_Mountain(x, y, plane) == 0 && Square_Is_Hills(x, y, plane) == 0
                        && Square_Is_River(x, y, plane) == 0 && Square_Is_Node(x, y, plane) == 0))) {
                found = i;
                max = ai_city_enemy_value[i];
                best_x = x;
                best_y = y;
                best_plane = plane;
                done = 1;
            }
        }
    }
    if (found != -1) {
        *out_x = best_x;
        *out_y = best_y;
        *out_plane = plane;
        return 1;
    }
    return 0;
}
/* The result's plane is the last tried record's, not best_plane, as the code does. */
int far FUN_E3269(int owner, int *out_x, int *out_y, int *out_plane)
{
    int max;
    int found;
    int dx;
    int dy;
    int done;
    int tries;
    int best_x;
    int best_y;
    int y;
    int best_plane;
    int plane;
    int corner;
    register int i;
    register int x;

    found = -1;
    max = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == owner)
            continue;
        if (city_list[i].owner == 5)
            continue;
        if (Far_Test_Bit(owner, &city_list[i].known_to_wizards) == 0)
            continue;
        if (ai_city_enemy_value[i] <= max)
            continue;
        plane = city_list[i].plane;
        for (tries = 0, done = 0; tries < 25 && done == 0; tries++) {
            dx = FUN_0FFA8(5) - 3;
            dy = FUN_0FFA8(5) - 3;
            if ((dx == -2 && (dy == -2 || dy == 2)) || (dx == 2 && (dy == -2 || dy == 2)))
                corner = 1;
            else
                corner = 0;
            x = dx + city_list[i].x;
            y = dy + city_list[i].y;
            if (corner == 0 && x > 0 && x < 60 && y > 0 && y < 40
                && Square_Is_Land(x, y, plane) == 1 && Square_Is_Volcano(x, y, plane) == 0
                && Square_Has_Corruption(x, y, plane) == 0 && Square_Is_Hills(x, y, plane) == 0
                && Square_Is_Mountain(x, y, plane) == 0 && Square_Is_Node(x, y, plane) == 0) {
                found = i;
                max = ai_city_enemy_value[i];
                best_x = x;
                best_y = y;
                best_plane = plane;
                done = 1;
            }
        }
    }
    if (found != -1) {
        *out_x = best_x;
        *out_y = best_y;
        *out_plane = plane;
        return 1;
    }
    return 0;
}

/* Plane Shift's target: of the AI's own groups on Arcanus with a unit that can Create Outpost and
   not on the x, y of a city on either plane, stores the square of the strongest whose Myrror square
   takes it (sailable for a group with a transport, else land) and returns 1; else 0. The first
   parameter, the owner, is the loop index, overwritten before use, as the code does. */
int far AI_Pick_Plane_Shift_Square(register int i, int *out_x, int *out_y, int *out_plane)
{
    int best_strength;
    int strength;
    int city;
    int best;

    best = -1;
    best_strength = 0;
    for (i = 0; i < ai_num_own_groups; i++) {
        strength = ai_own_groups[i].strength;
        if ((ai_own_groups[i].flags & 0x80) == 0)  /* no unit that can Create Outpost */
            strength = 0;
        for (city = 0; city < city_count; city++)
            if (ai_own_groups[i].x == city_list[city].x && ai_own_groups[i].y == city_list[city].y)
                strength = 0;
        if (ai_own_groups[i].plane != 0)
            continue;
        if (strength <= best_strength)
            continue;
        if (ai_own_groups[i].flags & 1) {  /* has a transport */
            if (Square_Is_Sailable(ai_own_groups[i].x, ai_own_groups[i].y, 1) == 1) {
                best = i;
                best_strength = strength;
            }
        } else if (Wrapped_Square_Is_Ocean_Or_Shore(ai_own_groups[i].x, ai_own_groups[i].y, 1) == 0) {
            best = i;
            best_strength = strength;
        }
    }
    if (best == -1)
        return 0;
    *out_x = ai_own_groups[best].x;
    *out_y = ai_own_groups[best].y;
    *out_plane = ai_own_groups[best].plane;
    return 1;
}
/* The computer wizard's Nature's Cures target: stores the square of owner's most damaged unit and
   returns 1; returns 0 if none of its units is damaged. */
int far AI_Pick_Natures_Cures_Square(int owner, int *out_x, int *out_y, int *out_plane)
{
    int max;
    int damage;
    int best;
    int i;

    best = -1;
    max = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner == owner) {
            damage = unit_list[i].damage;
            if (damage > max) {
                best = i;
                max = damage;
            }
        }
    }
    if (best == -1)
        return 0;
    *out_x = unit_list[best].x;
    *out_y = unit_list[best].y;
    *out_plane = unit_list[best].plane;
    return 1;
}
int far FUN_E36FC(int *out, int type, int p)
{
    if (ai_num_hostile_wizards == 0)
        return 0;
    if (type == 0xAB || type == 0xB1 || type == 0xBF || type == 0x3A) {
        *out = FUN_0FFA8(2) == 1 ? ai_hostile_wizards[0] : ai_hostile_wizards[FUN_0FFA8(ai_num_hostile_wizards) - 1];
        if (wizard_records[*out].casting_spell == 0)
            return 0;
        if (spell_data[wizard_records[*out].casting_spell].cost - wizard_records[*out].casting_cost_left > wizard_records[p].mana - 50)
            return 0;
        return 1;
    } else
        FUN_E0C7A(type);
}
int far FUN_E37BE(int *out, int *kind_out, int p)
{
    return FUN_E08AD(p, out, kind_out);
}
/* Whether owner has more cities on Myrror than the human player (wizard 0): 1 if so, else 0. The
   code never sets the human's counts to 0 before counting, a quirk of the original. */
int far More_Myrror_Cities_Than_Human(int owner)
{
    int i;
    int own_myrror;
    int own_arcanus;
    int human_arcanus;
    int human_myrror;

    own_arcanus = 0;
    own_myrror = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == 0) {
            if (city_list[i].plane == 0)
                human_arcanus++;
            else
                human_myrror++;
        } else if (city_list[i].owner == owner) {
            if (city_list[i].plane == 0)
                own_arcanus++;
            else
                own_myrror++;
        }
    }
    if (own_myrror > human_myrror)
        return 1;
    return 0;
}
/* Whether the computer may summon a Floating Island on square x, y of plane: 1 for ocean and shore
   tiles (square_terrain mod 762, as Square_Is_Ocean_Or_Shore), save tiles 18 and 197-200; else 0. */
int far Square_Takes_Floating_Island(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % 762;
    if (tile >= 602)
        return 0;
    if (tile > 472)
        return 1;
    if (tile > 467)
        return 0;
    if (tile > 451)
        return 1;
    if (tile > 232)
        return 0;
    if (tile > 200)
        return 1;
    if (tile > 161)
        return 0;
    if (tile == 1)
        return 0;
    if (tile == 18)
        return 0;
    return 1;
}

int far FUN_E38DE(int owner, int *out)
{
    int best_unit;
    int best;
    int best_terrain;
    int j;
    int at_site;
    int at_home;
    int terrain;
    int others;
    int own;
    int best_plane;
    int plane;
    int score;
    register int i;

    at_site = -1;
    at_home = -1;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == wizard_fortresses[owner].x && city_list[i].y == wizard_fortresses[owner].y
            && city_list[i].plane == wizard_fortresses[owner].plane)
            at_site = i;
        if (city_list[i].x == wizard_records[owner].summoning_circle_x && city_list[i].y == wizard_records[owner].summoning_circle_y
            && city_list[i].plane == wizard_records[owner].summoning_circle_plane)
            at_home = i;
    }
    if (at_site == -1)
        return 0;
    if (at_home == -1 || at_site != at_home) {
        summoning_circle_countdown[owner] = FUN_0FFA8(50) + FUN_0FFA8(50);
        *out = at_site;
        return 1;
    } else {
        summoning_circle_countdown[owner] = FUN_0FFA8(30) + 20;
        best = -100;
        best_terrain = -1;
        best_plane = 0;
        for (i = 0; i < city_count; i++) {
            if (city_list[i].owner != owner)
                continue;
            others = 0;
            own = 0;
            plane = city_list[i].plane;
            terrain = square_landmass[plane][city_list[i].y][city_list[i].x];
            if (terrain == best_terrain)
                continue;
            for (j = 0; j < city_count; j++) {
                if (city_list[j].plane == plane
                    && square_landmass[plane][city_list[j].y][city_list[j].x] == terrain) {
                    if (city_list[j].owner == owner)
                        own++;
                    else
                        others++;
                }
            }
            score = others - own;
            if (score > best) {
                best = score;
                best_terrain = terrain;
                best_plane = plane;
            }
        }
        if (best_terrain == -1)
            return 0;
        best_unit = -1;
        best = 0;
        for (i = 0; i < city_count; i++) {
            if (i == at_site)
                continue;
            if (square_landmass[city_list[i].plane][city_list[i].y][city_list[i].x] == best_terrain
                && city_list[i].plane == best_plane && city_list[i].owner == owner
                && city_list[i].population > best) {
                best = city_list[i].population;
                best_unit = i;
            }
        }
        if (best_unit == -1)
            return 0;
        *out = best_unit;
        return 1;
    }
}

int far Summoning_Circle_At_Fortress(int owner)
{
    int fortress_city;
    int circle_city;
    register int i;

    fortress_city = -1;
    circle_city = -1;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == wizard_fortresses[owner].x && city_list[i].y == wizard_fortresses[owner].y
            && city_list[i].plane == wizard_fortresses[owner].plane)
            fortress_city = i;
        if (city_list[i].x == wizard_records[owner].summoning_circle_x && city_list[i].y == wizard_records[owner].summoning_circle_y
            && city_list[i].plane == wizard_records[owner].summoning_circle_plane)
            circle_city = i;
    }
    if (fortress_city == -1 || circle_city == -1 || circle_city != fortress_city)
        return 0;
    else
        return 1;
}















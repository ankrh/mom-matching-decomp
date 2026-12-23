#include "GLOBALS.H"
int ai_spell_weights[50]; /* chance weight of each candidate spell, by its slot in the picking routine */
int ai_needs_melder; /* 1 if a node on the summoning circle's plane is not the AI's and it has no Meld With Node unit there, else 0 */

/*
 * A computer wizard picks the spell to research among its research_spells, by chance, the cheaper to
 * research the likelier, favouring AI groups it knows no spell of. Returns 0 with no candidates.
 * Changed in CP 1.60 (IW141): each spell's weight is divided by its research priority from CP's
 * spell data (/2 + 2), Flight, Dispel Magic True, Invulnerability, Incarnation, Summon Hero and
 * Enchant Item are favoured (weight /5) in place of Consecration and Spell Ward (/2), Disenchant
 * Area /3 and Disenchant True /7, Summon Champion replaces Summon Hero, a known spell group counts
 * 4 times, long research is penalised less (x2, not x5), and the scale becomes 81 - weight x 80 /
 * highest.
 * Changed in CP 1.60 (W166DIPL): a spell's value counts half in the computer wizards' choice of
 * research.
 * Changed in CP 1.60 (W228AI): the spell group of Invulnerability is also favoured, and a
 * Militarist favours the group of Flame Strike, Holy Word and Call Chaos in place of Spell Lock's.
 */
int far AI_Pick_Research_Spell(int player)
{
    int *candidates;    /* research_spells: spell numbers, the first num_candidates of them filled */
    int *unused_spell_books;   /* set and never used */
    int pick;
    int adjusted_cost;
    int num_candidates;
    int bonus;
    int slot;
    int research;
    int mana;
    int skill;
    int ai_group;
    long total_weight;  /* summed and never used */
    long max_weight;
    unsigned research_costs[8];
    long weights[8];    /* first the cost-based weight, lower is better; then turned to a chance */
    int known_groups[92];  /* by AI group: 1 if the wizard knows a spell of it */
    int i;

    candidates = wizard_records[player].research_spells;
    unused_spell_books = wizard_records[player].spell_books;
    num_candidates = 0;
    for (i = 0; i < 8; i++)
        if (candidates[i] != 0)
            num_candidates++;
    if (num_candidates == 0) {
        wizard_records[player].researching_spell = 0;
        wizard_records[player].research_percent = 0;
        wizard_records[player].mana_percent = 50;
        wizard_records[player].skill_percent = 50;
        return 0;
    }
    /* a stand-in spell while it chooses, and the power distribution set anew at once */
    wizard_records[player].researching_spell = 1;
    wizard_records[player].power_distribution_timer = 0;
    AI_Set_Power_Distribution(player);
    Mana_Research_Skill_Income(&mana, &research, &skill, player);
    for (i = 0; i < num_candidates; i++) {
        if (candidates[i] == 0xD5)  /* Spell of Mastery */
            research_costs[i] = wizard_records[player].spell_of_mastery_research;
        else
            research_costs[i] = spell_data[candidates[i]].research_cost;
        /* BUG: passes the spell's realm (0..5) where Spell_Research_Bonus takes a spell number, so
           every candidate gets the bonus of spells 0..5, Nature's, not its own realm's or Conjurer's;
           the computer wizards weigh their research choices on the wrong costs. Fixed in CP 1.60
           (W651FIX). */
        bonus = Spell_Research_Bonus(player, spell_data[candidates[i]].realm);
        research_costs[i] = research_costs[i] * 100L / (bonus + 100L);
    }
    for (i = 0; i <= 90; i++)
        known_groups[i] = 0;
    for (i = 0; i < 6; i++)
        for (slot = 0; slot < 40; slot++)
            if (wizard_records[player].spell_status[i][slot] == 2)
                known_groups[spell_data[i * 40 + slot + 1].ai_group] = 1;
    max_weight = 0;
    for (i = 0; i < num_candidates; i++) {
        ai_group = spell_data[candidates[i]].ai_group;
        weights[i] = research_costs[i];
        adjusted_cost = weights[i];
        if (known_groups[ai_group] == 1) {
            weights[i] <<= 2;
        } else {
            if (known_groups[ai_group] == 0 && (ai_group == 0x10 || ai_group == 0x23 || ai_group == 0x3B || ai_group == 0x51))
                weights[i] /= 10;
            if (known_groups[ai_group] == 0
                && (ai_group == 0x05 || ai_group == 0x18 || ai_group == 0x2F || ai_group == 0x46
                    || ai_group == 0x11 || ai_group == 0x24 || ai_group == 0x3C || ai_group == 0x52
                    || ai_group == 0x0C || ai_group == 0x1F || ai_group == 0x37 || ai_group == 0x4D
                    || ai_group == 0x10 || ai_group == 0x23 || ai_group == 0x3B || ai_group == 0x51))
                weights[i] /= 5;
        }
        if (wizard_records[player].objective == 1  /* Militarist */
            && (ai_group == 0x10 || ai_group == 0x23 || ai_group == 0x3B || ai_group == 0x51))
            weights[i] /= 2;
        if (known_groups[ai_group] == 0 && ai_group == 0x10)
            weights[i] /= 10;
        if (known_groups[ai_group] == 0 && ai_group == 0x23)
            weights[i] /= 7;
        if (known_groups[ai_group] == 0 && ai_group == 0x3B)
            weights[i] /= 5;
        if (known_groups[ai_group] == 0 && ai_group == 0x51)
            weights[i] /= 3;
        /* Consecration while the human player's main realm is Death or Chaos; Spell Ward always */
        if (((wizard_records[0].primary_realm == 4 || wizard_records[0].primary_realm == 2) && candidates[i] == 0x9B)
            || candidates[i] == 0x48)
            weights[i] /= 2;
        if (candidates[i] == 0xCC)  /* Disenchant Area */
            weights[i] /= 2;
        if (candidates[i] == 0xD2)  /* Disjunction */
            weights[i] /= 2;
        if (candidates[i] == 0x34)  /* Disenchant True */
            weights[i] /= 5;
        if (candidates[i] == 0x3D)  /* Disjunction True */
            weights[i] /= 5;
        if (candidates[i] == 0xD0)  /* Summon Hero */
            weights[i] /= 5;
        if (candidates[i] == 0xCB)  /* Summoning Circle */
            weights[i] <<= 1;
        if (known_groups[spell_data[candidates[i]].ai_group] == 1)
            weights[i] *= 3;
        if (research_costs[i] / 20 > research)  /* over 20 turns of research */
            weights[i] *= 2;
        if (research_costs[i] / 50 > research)
            weights[i] *= 5;
        if (weights[i] < 1 && adjusted_cost > 0)
            weights[i] = 1;
        if (spell_data[candidates[i]].ai_group == 0)
            weights[i] = 0;
        if (weights[i] > max_weight)
            max_weight = weights[i];
    }
    total_weight = 0;
    for (i = 0; i < num_candidates; i++) {
        if (weights[i] != 0) {
            weights[i] = 52 - weights[i] * 50 / max_weight;  /* 2 for the heaviest .. 52 */
            if (weights[i] < 0)
                weights[i] = 1;
        }
        total_weight += weights[i];
    }
    pick = Pick_By_Long_Weight(weights, num_candidates);
    wizard_records[player].researching_spell = candidates[pick];
    /* no return value here: the caller ignores it */
}

/*
 * A computer wizard picks the overland spell to cast next: the kind by chance (AI_Pick_Spell_Kind), then
 * the spell of that kind; it casts nothing when a fiftieth of the cost exceeds a tenth of its mana plus its mana income.
 * Changed in CP 1.60 (IW142): the computer casts nothing when the spell's cost / 50 + 2 exceeds its
 * mana / 20 plus its mana income (was cost / 50 above mana / 10 plus income), but always casts
 * Spell of Mastery.
 */
void far AI_Pick_Overland_Spell(int player)
{
    int kind;
    int slot;           /* never set: Start_Casting_Overland_Spell uses it only for the human player */
    int affordable;
    char *unused_spell_status; /* set and never used */
    int gold;
    int food;
    int mana;
    int spell;

    unused_spell_status = wizard_records[player].spell_status[0] - 1;
    AI_List_Known_Spells(player);
    kind = AI_Pick_Spell_Kind(player);
    switch (kind) {
    case 0:
        spell = 0;
        break;
    case 1:
        spell = AI_Pick_Summoning_Spell(player);
        break;
    case 2:
        spell = AI_Pick_Unit_Spell(player);
        break;
    case 3:
        spell = AI_Pick_City_Spell(player);
        break;
    case 4:
        spell = AI_Pick_Disenchant(player);
        break;
    case 5:
        spell = AI_Pick_Disjunction(player);
        break;
    case 6:
        spell = 0xCB;  /* Summoning Circle */
        break;
    case 7:
        spell = AI_Pick_Hostile_Spell(player);
        break;
    case 8:
        spell = AI_Pick_Opposing_Enchantment(player);
        break;
    case 9:
        spell = AI_Pick_Enchantment(player);
        break;
    case 10:
        spell = 0xD5;  /* Spell of Mastery */
        break;
    }
    Wizard_Net_Income(player, &gold, &food, &mana);
    affordable = wizard_records[player].mana / 10 + mana;
    if (spell_data[spell].cost / 50 > affordable)
        spell = 0;
    Start_Casting_Overland_Spell(player, spell, slot);
}
/*
 * A computer wizard picks by weighted chance the kind of overland spell to cast this turn, as AI_Pick_Overland_Spell
 * goes on: 0 none, 1 summoning, 2 spells on its own units, 3 spells on its own cities and lands,
 * 4 Disenchant, 5 Disjunction, 6 Summoning Circle, 7 against its target wizard, 8 Enchantments that
 * hinder other realms, 9 its other Enchantments, 10 Spell of Mastery.
 * Also sets target_wizard_idx (a place in ai_hostile_wizards) and ai_needs_melder.
 * Changed in CP 1.60 (W230AI): an enemy's Flying Fortress weighs 40, not 300, toward disenchanting,
 * and the enemy enchantments weigh less toward Disjunction: Eternal Night 12, Zombie Mastery 10,
 * Aura of Majesty 3 and 0, Wind Mastery 3, Herb Mastery 5, Chaos Surge 25, Doom Mastery 15, Crusade
 * 50, Just Cause 0, Holy Arms 20, Charm of Life 25.
 * Changed in CP 1.60 (W259DIPL): enchantments of wizards it is allied with no longer count toward
 * Disjunction.
 * Changed in CP 1.60 (W389DIPL): the weight for a hostile spell at a wizard uses that wizard's
 * hidden relation toward the caster, not the caster's toward it.
 */
int far AI_Pick_Spell_Kind(int player)
{
    int unused_circle_landmass;  /* set and never used */
    int circle_plane;
    int unused_circle_city;      /* set and never used */
    int has_melder;
    int fortress_landmass;
    int num_cities;
    long own_strength;    /* summed and never used */
    long enemy_strength;  /* summed and never used */
    char *spell_status;   /* by spell number */
    int hostile_weights[6];  /* by place in ai_hostile_wizards */
    int kind_weights[12];
    int i;

    spell_status = wizard_records[player].spell_status[0] - 1;
    for (i = 0; i <= 10; i++)
        kind_weights[i] = 0;
    if (game_turn < 50)
        kind_weights[0] = 50 - game_turn;  /* overwritten with 1 at the end */
    circle_plane = wizard_records[player].summoning_circle_plane;
    unused_circle_landmass = square_landmass[circle_plane][wizard_records[player].summoning_circle_y][wizard_records[player].summoning_circle_x];
    unused_circle_city = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].x == wizard_records[player].summoning_circle_x && city_list[i].y == wizard_records[player].summoning_circle_y
            && city_list[i].plane == wizard_records[player].summoning_circle_plane)
            unused_circle_city = i;
    /* summoning: more for each hero short of six, more with no Meld With Node unit on the
       summoning circle's plane while a node there is not the wizard's, more for a Conjurer or
       Channeler, and five times as much with the Summoning Circle away from the fortress */
    kind_weights[1] = 100;
    kind_weights[1] += (6 - Count_Wizard_Heroes(player)) * 10;
    if (wizard_records[player].ai_mode == 3)
        kind_weights[1] += 30;
    has_melder = 0;
    ai_needs_melder = 0;
    for (i = 0; i < unit_count; i++)
        if (unit_list[i].owner == player && unit_list[i].plane == circle_plane
            && (unit_types[unit_list[i].unit_type].abilities & ABILITY_MELD_WITH_NODE))
            has_melder = 1;
    if (has_melder == 0) {
        for (i = 0; i < 30 && ai_needs_melder == 0; i++)
            if (magic_nodes[i].plane == circle_plane && magic_nodes[i].owner != player)
                ai_needs_melder = 1;
        if (ai_needs_melder == 1)
            kind_weights[1] += 30;
    }
    own_strength = 0;
    for (i = 0; i < ai_num_own_groups; i++)
        own_strength += ai_own_groups[i].strength;
    enemy_strength = 0;
    for (i = 0; i < ai_num_enemy_groups; i++)
        enemy_strength += enemy_groups[i].strength;
    if (wizard_records[player].conjurer != 0 || wizard_records[player].channeler != 0)
        kind_weights[1] = kind_weights[1] * 3 / 2;
    if (Summoning_Circle_At_Fortress(player) == 0)
        kind_weights[1] *= 5;
    /* Disenchant: curses on the wizard's own cities, its warped nodes, the human player's Flying
       Fortresses and enchanted units on the landmass of the wizard's fortress */
    if (spell_status[0xCC] == 2 || spell_status[0x34] == 2) {  /* Disenchant Area, Disenchant True */
        for (i = 0; i < city_count; i++) {
            if (city_list[i].owner == player) {
                if (city_list[i].city_spells[1])  /* Chaos Rift */
                    kind_weights[4] += 40;
                if (city_list[i].city_spells[3])  /* Evil Presence */
                    kind_weights[4] += 40;
                if (city_list[i].city_spells[4])  /* Cursed Lands */
                    kind_weights[4] += 40;
                if (city_list[i].city_spells[5])  /* Pestilence */
                    kind_weights[4] += 40;
                if (city_list[i].city_spells[7])  /* Famine */
                    kind_weights[4] += 40;
            }
            if (city_list[i].owner == 0 && city_list[i].city_spells[8])  /* Flying Fortress */
                kind_weights[4] += 300;
        }
        for (i = 0; i < 30; i++)
            if (magic_nodes[i].owner == player && (magic_nodes[i].flags & NODE_WARPED) > 0)
                kind_weights[4] += 100;
        fortress_landmass = square_landmass[wizard_fortresses[player].plane][wizard_fortresses[player].y][wizard_fortresses[player].x];
        for (i = 0; i < unit_count; i++)
            if (unit_list[i].owner == 0 && unit_list[i].enchantments != 0
                && square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == fortress_landmass)
                kind_weights[4] += 5;
    }
    /* Disjunction: the other wizards' enchantments */
    if (spell_status[0xD2] == 2 || spell_status[0x3D] == 2) {  /* Disjunction, Disjunction True */
        for (i = 0; i < num_players; i++) {
            if (i == player)
                continue;
            /* BUG: Evil Omens, Nature's Wrath, Chaos Surge, Tranquility and Life Force below are
               weighed by the realms of i, the wizard who cast them, not of the wizard they would hurt,
               as Eternal Night is; the computer wizards rarely see these as worth a Disjunction. */
            if (wizard_records[player].primary_realm != 4 && wizard_records[i].enchantments[0])  /* Eternal Night */
                kind_weights[5] += 100;
            if (wizard_records[i].enchantments[1] && (wizard_records[i].primary_realm == 3 || wizard_records[i].primary_realm == 0))  /* Evil Omens */
                kind_weights[5] += 300;
            if (wizard_records[i].enchantments[1] && (wizard_records[i].secondary_realm == 3 || wizard_records[i].secondary_realm == 0))
                kind_weights[5] += 150;
            if (wizard_records[i].enchantments[2])  /* Zombie Mastery */
                kind_weights[5] += 100;
            if (wizard_records[i].enchantments[3])  /* Aura of Majesty */
                kind_weights[5] += 25;
            if (wizard_records[i].enchantments[4])  /* Wind Mastery */
                kind_weights[5] += 25;
            if (wizard_records[i].enchantments[5])  /* Suppress Magic */
                kind_weights[5] += 2000;
            /* BUG: Aura of Majesty again, where Time Stop (6) or Nature Awareness (7) was surely
               meant: Aura of Majesty counts twice and those two not at all. */
            if (wizard_records[i].enchantments[3])
                kind_weights[5] += 25;
            if (wizard_records[i].enchantments[8] && (wizard_records[i].primary_realm == 4 || wizard_records[i].primary_realm == 2))  /* Nature's Wrath */
                kind_weights[5] += 400;
            if (wizard_records[i].enchantments[8] && (wizard_records[i].secondary_realm == 4 || wizard_records[i].secondary_realm == 2))
                kind_weights[5] += 200;
            if (wizard_records[i].enchantments[9])  /* Herb Mastery */
                kind_weights[5] += 50;
            if (wizard_records[i].enchantments[10] && wizard_records[i].primary_realm != 2 && wizard_records[i].secondary_realm != 2)  /* Chaos Surge */
                kind_weights[5] += 100;
            if (wizard_records[i].enchantments[11])  /* Doom Mastery */
                kind_weights[5] += 200;
            if (wizard_records[i].enchantments[12])  /* Great Wasting */
                kind_weights[5] += 50;
            if (wizard_records[i].enchantments[13])  /* Meteor Storm */
                kind_weights[5] += 100;
            if (wizard_records[i].enchantments[14])  /* Armageddon */
                kind_weights[5] += 200;
            if (wizard_records[i].enchantments[15] && wizard_records[i].primary_realm == 2)  /* Tranquility */
                kind_weights[5] += 500;
            if (wizard_records[i].enchantments[15] && wizard_records[i].secondary_realm == 2)
                kind_weights[5] += 250;
            if (wizard_records[i].enchantments[16] && wizard_records[i].primary_realm == 4)  /* Life Force */
                kind_weights[5] += 500;
            if (wizard_records[i].enchantments[16] && wizard_records[i].secondary_realm == 4)
                kind_weights[5] += 250;
            if (wizard_records[i].enchantments[17])  /* Crusade */
                kind_weights[5] += 100;
            if (wizard_records[i].enchantments[18])  /* Just Cause */
                kind_weights[5] += 10;
            if (wizard_records[i].enchantments[19])  /* Holy Arms */
                kind_weights[5] += 100;
            if (wizard_records[i].enchantments[20] && (i == 0 || Roll_Die(5) == 1))  /* Planar Seal */
                kind_weights[5] += 200;
            if (wizard_records[i].enchantments[20])
                kind_weights[5] += 25;
            if (wizard_records[i].enchantments[21])  /* Charm of Life */
                kind_weights[5] += 200;
        }
    }
    if (spell_status[0xD5] == 2)  /* Spell of Mastery */
        kind_weights[10] = 500;
    /* the target wizard: the likelier the worse the relations, at war, and the human player by difficulty */
    if (ai_num_hostile_wizards > 0) {
        for (i = 0; i < 6; i++)
            hostile_weights[i] = 0;
        for (i = 0; i < ai_num_hostile_wizards; i++) {
            hostile_weights[i] = 100 - wizard_records[player].relations[ai_hostile_wizards[i]]
                                 - wizard_records[player].hidden_relations[ai_hostile_wizards[i]] * 2;
            if (hostile_weights[i] < 0)
                hostile_weights[i] = 0;
            if (wizard_records[player].treaty[ai_hostile_wizards[i]] >= 3)  /* war */
                hostile_weights[i] += 50;
            if (ai_hostile_wizards[i] == 0)
                hostile_weights[i] *= game_difficulty + 1;
        }
        wizard_records[player].target_wizard_idx = Pick_By_Weight(hostile_weights, ai_num_hostile_wizards);
    } else
        wizard_records[player].target_wizard_idx = -1;
    if (wizard_records[player].target_wizard_idx != -1) {
        /* BUG: wizard_records[player].historian[0x53], one of the Historian graph's scores, stands
           among the AI groups where an ai_known_spell_groups entry was surely meant; a score of 1
           there counts as a known spell against the target wizard. Fixed in CP 1.60 (W229AI). */
        if (ai_known_spell_groups[0x0E] == 1 || ai_known_spell_groups[0x21] == 1 || ai_known_spell_groups[0x39] == 1 || ai_known_spell_groups[0x4F] == 1
            || ai_known_spell_groups[0x29] == 1 || ai_known_spell_groups[0x27] == 1 || ai_known_spell_groups[0x09] == 1 || ai_known_spell_groups[0x1C] == 1
            || ai_known_spell_groups[0x34] == 1 || ai_known_spell_groups[0x4A] == 1 || ai_known_spell_groups[0x54] == 1
            || wizard_records[player].historian[0x53] == 1 || ai_known_spell_groups[0x56] == 1 || ai_known_spell_groups[0x26] == 1)
            kind_weights[7] = (hostile_weights[wizard_records[player].target_wizard_idx]
                               + personality_relation_bonus[wizard_records[player].personality + 11]) / 4;
    }
    if (kind_weights[7] < 0)
        kind_weights[7] = 0;
    if (ai_known_spell_groups[0x08] == 1 || ai_known_spell_groups[0x1B] == 1) {
        if (wizard_records[0].contacted[player] == 1)
            kind_weights[3] = 50;
        else
            kind_weights[3] = 5;
    }
    if (ai_known_spell_groups[0x33] == 1 || ai_known_spell_groups[0x49] == 1 || ai_known_spell_groups[0x25] == 1 || ai_known_spell_groups[0x42] == 1)
        kind_weights[3] = 150;
    if (ai_known_spell_groups[0x06] == 1 || ai_known_spell_groups[0x19] == 1 || ai_known_spell_groups[0x30] == 1 || ai_known_spell_groups[0x47] == 1) {
        if (game_turn < 50)
            kind_weights[2] = 0;
        else if (game_turn < 200)
            kind_weights[2] = 100;
        else
            kind_weights[2] = 200;
    }
    if (ai_known_spell_groups[0x07] == 1 || ai_known_spell_groups[0x1A] == 1 || ai_known_spell_groups[0x32] == 1 || ai_known_spell_groups[0x48] == 1
        || ai_known_spell_groups[0x0A] == 1 || ai_known_spell_groups[0x1D] == 1 || ai_known_spell_groups[0x35] == 1 || ai_known_spell_groups[0x4B] == 1
        || ai_known_spell_groups[0x12] == 1) {
        if (game_turn > 20 && game_turn < 200)
            kind_weights[2] += (250 - game_turn) / 2;
        else
            kind_weights[2] += 25;
    }
    /* enchantments the wizard knows and has not cast, and Spell Binding, Great Unsummoning and Death
       Wish: 8 those that AI_Pick_Opposing_Enchantment casts, mostly against the human player's realms, 9 the rest */
    if (spell_status[0x26] == 2 && wizard_records[player].enchantments[9] == 0)  /* Herb Mastery */
        kind_weights[9] += 100;
    if (spell_status[0x28] == 2 && wizard_records[player].enchantments[8] == 0  /* Nature's Wrath */
        && (wizard_records[0].primary_realm == 4 || wizard_records[0].secondary_realm == 4 || wizard_records[0].primary_realm == 2 || wizard_records[0].secondary_realm == 2))
        kind_weights[8] += 100;
    if (spell_status[0x39] == 2 && wizard_records[player].enchantments[4] == 0)  /* Wind Mastery */
        kind_weights[9] += 75;
    if (spell_status[0xD1] == 2 && wizard_records[player].enchantments[23] == 0)  /* Awareness */
        kind_weights[9] += 500;
    if (spell_status[0x3B] == 2 && wizard_records[player].enchantments[3] == 0)  /* Aura of Majesty */
        kind_weights[9] += 100;
    /* BUG: Suppress Magic weighs kind 8, but AI_Pick_Opposing_Enchantment never picks it (AI_Pick_Enchantment, kind 9, does): the
       wizard casts Nature's Wrath, Life Force, Tranquility or Evil Omens instead, or nothing. Fixed
       in CP 1.60 (W229AI). */
    if (spell_status[0x4F] == 2 && wizard_records[player].enchantments[5] == 0)  /* Suppress Magic */
        kind_weights[8] += 100;
    if (spell_status[0x4C] == 2)  /* Spell Binding */
        kind_weights[9] += 100;
    if (spell_status[0x72] == 2 && wizard_records[player].enchantments[12] == 0)  /* Great Wasting */
        kind_weights[9] += 100;
    if (spell_status[0x74] == 2 && wizard_records[player].enchantments[10] == 0)  /* Chaos Surge */
        kind_weights[9] += 100;
    if (spell_status[0x75] == 2 && wizard_records[player].enchantments[11] == 0)  /* Doom Mastery */
        kind_weights[9] += 100;
    if (spell_status[0x71] == 2 && wizard_records[player].enchantments[13] == 0)  /* Meteor Storm */
        kind_weights[9] += 100;
    if (spell_status[0x78] == 2 && wizard_records[player].enchantments[14] == 0)  /* Armageddon */
        kind_weights[9] += 100;
    if (spell_status[0x7F] == 2 && wizard_records[player].enchantments[18] == 0)  /* Just Cause */
        kind_weights[9] += 100;
    if (spell_status[0x9A] == 2 && wizard_records[player].enchantments[19] == 0)  /* Holy Arms */
        kind_weights[9] += 100;
    if (spell_status[0xA0] == 2 && wizard_records[player].enchantments[21] == 0)  /* Charm of Life */
        kind_weights[9] += 100;
    if (spell_status[0x9E] == 2 && wizard_records[player].enchantments[17] == 0)  /* Crusade */
        kind_weights[9] += 100;
    if (spell_status[0x4B] == 2)  /* Great Unsummoning */
        kind_weights[9] += 100;
    if (spell_status[0xC7] == 2)  /* Death Wish */
        kind_weights[9] += 100;
    if (spell_status[0x9C] == 2 && wizard_records[player].enchantments[16] == 0  /* Life Force */
        && (wizard_records[0].primary_realm == 4 || wizard_records[0].secondary_realm == 4))
        kind_weights[8] += 100;
    if (spell_status[0x9D] == 2 && wizard_records[player].enchantments[15] == 0  /* Tranquility */
        && (wizard_records[0].primary_realm == 2 || wizard_records[0].secondary_realm == 2))
        kind_weights[8] += 100;
    if (spell_status[0xC5] == 2 && wizard_records[player].enchantments[0] == 0)  /* Eternal Night */
        kind_weights[9] += 100;
    if (spell_status[0xC6] == 2 && wizard_records[player].enchantments[1] == 0  /* Evil Omens */
        && (wizard_records[0].primary_realm == 3 || wizard_records[0].secondary_realm == 3 || wizard_records[0].primary_realm == 0 || wizard_records[0].secondary_realm == 0))
        kind_weights[8] += 100;
    if (spell_status[0xBC] == 2 && wizard_records[player].enchantments[2] == 0)  /* Zombie Mastery */
        kind_weights[9] += 100;
    if (kind_weights[9] > 400)
        kind_weights[9] = 300;
    if (spell_status[0x87] == 2 && wizard_records[player].enchantments[20] == 0 && More_Myrror_Cities_Than_Human(player) == 1)  /* Planar Seal */
        kind_weights[9] += 50;
    if (wizard_records[player].mana < 200) {
        kind_weights[9] = 0;
        kind_weights[8] = 0;
    }
    if (spell_status[0xCB] == 2 && summoning_circle_countdown[player] < 0) {  /* Summoning Circle */
        num_cities = 0;
        for (i = 0; i < city_count; i++)
            if (city_list[i].owner == player)
                num_cities++;
        if (num_cities > 0)
            kind_weights[6] = 100;
    }
    kind_weights[0] = 1;
    return Pick_By_Weight(kind_weights, 11);
}

/* Lists in unused_ai_known_spells the spells the player knows, but for those of a fixed set of AI groups,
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
                    /* LATENT BUG: unused_ai_known_spells has room for 50 spells, but a wizard may know more;
                       the rest overwrite ai_landmass_own_strength, which nothing reads before
                       AI_Evaluate_Landmasses fills it again, and nothing reads unused_ai_known_spells.
                       Fixed in CP 1.60 (IW143). */
                    unused_ai_known_spells[ai_num_known_spells] = spell;
                    ai_known_spell_groups[ai_group] = 1;
                    ai_num_known_spells++;
                }
            }
        }
}
/*
 * A computer wizard picks the summoning to cast among those it knows, by weighted chance, the dearer
 * creatures likelier; also Floating Island, a spirit to meld with nodes, the hero spells, Enchant
 * Item and Create Artifact; lowered for realms an Enchantment hinders.
 * Returns the spell number, 0 for none.
 * Changed in CP 1.60 (W533AI): with no summoning spell to cast it goes on into AI_Pick_Unit_Spell's
 * code and picks a unit enchantment.
 */
int far AI_Pick_Summoning_Spell(int player)
{
    char *spell_status;  /* by spell number */
    int i;
    int owns_spearmen;
    int pick;

    spell_status = wizard_records[player].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    /* the creatures: a tenth of the casting cost, squared below */
    if (spell_status[0x06] == 2)  /* War Bears */
        ai_spell_weights[1] = spell_data[0x06].cost / 10;
    if (spell_status[0x09] == 2)  /* Sprites */
        ai_spell_weights[2] = spell_data[0x09].cost / 10;
    if (spell_status[0x0E] == 2)  /* Giant Spiders */
        ai_spell_weights[3] = spell_data[0x0E].cost / 10;
    if (spell_status[0x14] == 2)  /* Basilisk */
        ai_spell_weights[4] = spell_data[0x14].cost / 10;
    if (spell_status[0x17] == 2)  /* Stone Giant */
        ai_spell_weights[5] = spell_data[0x17].cost / 10;
    if (spell_status[0x1B] == 2)  /* Gorgons */
        ai_spell_weights[6] = spell_data[0x1B].cost / 10;
    if (spell_status[0x20] == 2)  /* Behemoth */
        ai_spell_weights[7] = spell_data[0x20].cost / 10;
    if (spell_status[0x24] == 2)  /* Colossus */
        ai_spell_weights[8] = spell_data[0x24].cost / 10;
    if (spell_status[0x27] == 2)  /* Great Wyrm */
        ai_spell_weights[9] = spell_data[0x27].cost / 10;
    /* Floating Island: while the wizard has fewer than 10 transports and fewer than one per 60 turns */
    if (spell_status[0x2B] == 2 && ai_num_transports < 10 && game_turn / 60 > ai_num_transports)
        ai_spell_weights[10] = spell_data[0x2B].cost / 5;
    if (spell_status[0x41] == 2)  /* Storm Giant */
        ai_spell_weights[11] = spell_data[0x41].cost / 10;
    if (spell_status[0x47] == 2)  /* Djinn */
        ai_spell_weights[12] = spell_data[0x47].cost / 10;
    if (spell_status[0x4E] == 2)  /* Sky Drake */
        ai_spell_weights[13] = spell_data[0x4E].cost / 10;
    if (spell_status[0x54] == 2)  /* Hell Hounds */
        ai_spell_weights[14] = spell_data[0x54].cost / 10;
    if (spell_status[0x5F] == 2)  /* Gargoyles */
        ai_spell_weights[15] = spell_data[0x5F].cost / 10;
    if (spell_status[0x61] == 2)  /* Doom Bat */
        ai_spell_weights[16] = spell_data[0x61].cost / 10;
    if (spell_status[0x67] == 2)  /* Chaos Spawn */
        ai_spell_weights[17] = spell_data[0x67].cost / 10;
    if (spell_status[0x5C] == 2)  /* Fire Giant */
        ai_spell_weights[18] = spell_data[0x5C].cost / 10;
    if (spell_status[0x64] == 2)  /* Chimeras */
        ai_spell_weights[19] = spell_data[0x64].cost / 10;
    if (spell_status[0x6A] == 2)  /* Efreet */
        ai_spell_weights[20] = spell_data[0x6A].cost / 10;
    if (spell_status[0x6F] == 2)  /* Hydra */
        ai_spell_weights[21] = spell_data[0x6F].cost / 10;
    if (spell_status[0x76] == 2)  /* Great Drake */
        ai_spell_weights[22] = spell_data[0x76].cost / 10;
    if (spell_status[0x88] == 2)  /* Unicorns */
        ai_spell_weights[23] = spell_data[0x88].cost / 10;
    if (spell_status[0x93] == 2)  /* Angel */
        ai_spell_weights[24] = spell_data[0x93].cost / 10;
    if (spell_status[0x9F] == 2)  /* Arch Angel */
        ai_spell_weights[25] = spell_data[0x9F].cost / 10;
    ai_spell_weights[26] = 0;     /* an unused slot, as is 30 */
    if (spell_status[0xA1] == 2)  /* Skeletons */
        ai_spell_weights[27] = spell_data[0xA1].cost / 10;
    if (spell_status[0xA6] == 2)  /* Ghouls */
        ai_spell_weights[28] = spell_data[0xA6].cost / 10;
    if (spell_status[0xB0] == 2)  /* Night Stalker */
        ai_spell_weights[29] = spell_data[0xB0].cost / 10;
    if (spell_status[0xB8] == 2)  /* Wraiths */
        ai_spell_weights[31] = spell_data[0xB8].cost / 10;
    if (spell_status[0xB4] == 2)  /* Shadow Demons */
        ai_spell_weights[32] = spell_data[0xB4].cost / 10;
    if (spell_status[0xC1] == 2)  /* Death Knights */
        ai_spell_weights[33] = spell_data[0xC1].cost / 10;
    if (spell_status[0xC8] == 2)  /* Demon Lord */
        ai_spell_weights[34] = spell_data[0xC8].cost / 10;
    /* BUG: Storm Giant (slot 11) is left out of the squaring, so its weight stays a tenth of its
       cost while the other creatures' are squared; the computer wizards almost never summon it.
       Fixed in CP 1.60 (IW144). */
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
    /* Resurrection, while a hero is dead and the wizard has room for one */
    if (spell_status[0x85] == 2 && Count_Wizard_Heroes(player) < 6 && Count_Dead_Heroes(player) > 0)
        ai_spell_weights[35] = 100;
    ai_spell_weights[36] = 0;
    ai_spell_weights[37] = 0;
    /* a spirit to meld with nodes: Guardian Spirit, else Magic Spirit */
    if (spell_status[0x81] == 2) {
        if (ai_needs_melder == 1)
            ai_spell_weights[36] = 200;
        else
            ai_spell_weights[36] = 0;
    } else if (spell_status[0xC9] == 2) {
        if (ai_needs_melder == 1)
            ai_spell_weights[37] = 100;
        else
            ai_spell_weights[37] = 0;
    }
    if (spell_status[0xCF] == 2) {  /* Enchant Item */
        if (wizard_records[player].artificer != 0)
            ai_spell_weights[38] = 30;
        else
            ai_spell_weights[38] = 20;
    }
    if (spell_status[0xD3] == 2) {  /* Create Artifact */
        if (wizard_records[player].artificer != 0)
            ai_spell_weights[39] = 40;
        else
            ai_spell_weights[39] = 30;
    }
    /* BUG: unit type 0x27 is Barbarian Spearmen, which has nothing to do with Incarnation (it
       summons Torin the Chosen, 0x22): the computer wizards weigh Incarnation only while they own
       Barbarian Spearmen. Fixed in CP 1.60 (IW144). */
    owns_spearmen = 0;
    for (i = 0; i < unit_count; i++)
        if (unit_list[i].owner == player && unit_list[i].unit_type == 0x27)
            owns_spearmen = 1;
    if (Count_Wizard_Heroes(player) < 6) {
        if (spell_status[0x8E] == 2 && owns_spearmen == 1)  /* Incarnation */
            ai_spell_weights[40] = 500;
        else if (spell_status[0xD4] == 2)  /* Summon Champion */
            ai_spell_weights[41] = 400;
        else if (spell_status[0xD0] == 2)  /* Summon Hero */
            ai_spell_weights[42] = 200;
    }
    if (spell_status[0x11] == 2)  /* Cockatrices */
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
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] /= 2;
        }
    if (AI_Chaos_Spells_Opposed() == 1)
        for (i = 14; i <= 22; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] /= 2;
        }
    pick = Pick_By_Weight(ai_spell_weights, 50);
    switch (pick) {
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
/*
 * The computer wizard's choice of a spell for its own units (most of them unit enchantments) or
 * Enchant Road to cast, by fixed weights among those it knows, lowered for realms an Enchantment
 * hinders; returns the spell number, or 0.
 */
int far AI_Pick_Unit_Spell(int player)
{
    char *spell_status;  /* the wizard's spell_status, indexed by spell number */
    int i;
    int pick;

    spell_status = wizard_records[player].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (spell_status[0x02] == 2)  /* Resist Elements */
        ai_spell_weights[1] = 5;
    if (spell_status[0x07] == 2)  /* Stone Skin */
        ai_spell_weights[2] = 15;
    if (spell_status[0x15] == 2)  /* Elemental Armor */
        ai_spell_weights[3] = 5;
    if (spell_status[0x18] == 2)  /* Iron Skin */
        ai_spell_weights[4] = 30;
    if (spell_status[0x1F] == 2)  /* Regeneration */
        ai_spell_weights[5] = 10;
    if (spell_status[0x29] == 2)  /* Resist Magic */
        ai_spell_weights[6] = 5;
    if (spell_status[0x33] == 2)  /* Blur, never chosen */
        ai_spell_weights[7] = 0;
    if (spell_status[0x45] == 2)  /* Magic Immunity */
        ai_spell_weights[9] = 20;
    if (spell_status[0x5E] == 2)  /* Flame Blade */
        ai_spell_weights[10] = 30;
    if (spell_status[0x56] == 2)  /* Eldritch Weapon */
        ai_spell_weights[11] = 15;
    if (spell_status[0x63] == 2)  /* Immolation */
        ai_spell_weights[12] = 10;
    if (spell_status[0x7C] == 2)  /* Holy Weapon */
        ai_spell_weights[13] = 10;
    if (spell_status[0x79] == 2)  /* Bless */
        ai_spell_weights[14] = 5;
    if (spell_status[0x7E] == 2)  /* Holy Armor */
        ai_spell_weights[15] = 10;
    if (spell_status[0x82] == 2)  /* Heroism */
        ai_spell_weights[16] = 10;
    if (spell_status[0x83] == 2)  /* True Sight */
        ai_spell_weights[17] = 5;
    if (spell_status[0x8F] == 2)  /* Invulnerability */
        ai_spell_weights[18] = 20;
    if (spell_status[0x8D] == 2)  /* Lionheart */
        ai_spell_weights[19] = 30;
    if (spell_status[0x90] == 2)  /* Righteousness */
        ai_spell_weights[20] = 5;
    if (spell_status[0xA4] == 2)  /* Cloak of Fear */
        ai_spell_weights[21] = 10;
    if (spell_status[0xB5] == 2)  /* Wraith Form */
        ai_spell_weights[23] = 5;
    if (spell_status[0x08] == 2)  /* Water Walking */
        ai_spell_weights[24] = 30;
    if (spell_status[0x10] == 2)  /* Path Finding */
        ai_spell_weights[25] = 5;
    if (spell_status[0x21] == 2)  /* Entangle, never chosen */
        ai_spell_weights[26] = 0;
    if (spell_status[0x38] == 2)  /* Flight */
        ai_spell_weights[27] = 25;
    if (spell_status[0x3F] == 2)  /* Wind Walking */
        ai_spell_weights[28] = 50;
    if (spell_status[0x7B] == 2)  /* Endurance */
        ai_spell_weights[29] = 10;
    /* Plane Shift, unless a wizard has Planar Seal (enchantment 20). */
    /* BUG: only wizards 0 to 3 are looked at; with four opponents wizard 4's Planar Seal goes
       unseen, and the computer may still cast Plane Shift, which the seal makes useless. */
    if (spell_status[0x84] == 2 && wizard_records[0].enchantments[20] == 0 && wizard_records[1].enchantments[20] == 0
        && wizard_records[2].enchantments[20] == 0 && wizard_records[3].enchantments[20] == 0)
        ai_spell_weights[30] = 20;
    if (spell_status[0x8A] == 2)  /* Planar Travel */
        ai_spell_weights[31] = 5;
    if (spell_status[0x13] == 2)  /* Nature's Cures */
        ai_spell_weights[32] = 5;
    if (spell_status[0x37] == 2)  /* Enchant Road */
        ai_spell_weights[33] = 10;
    if (spell_status[0x36] == 2)  /* Spell Lock */
        ai_spell_weights[34] = 10;
    if (spell_status[0x3E] == 2)  /* Invisibility */
        ai_spell_weights[35] = 40;
    if (spell_status[0x5D] == 2 && wizard_records[player].enchantments[11] == 0)  /* Chaos Channels, not under its own Doom Mastery */
        ai_spell_weights[36] = 25;
    if (spell_status[0xAD] == 2 && wizard_records[player].enchantments[2] == 0)  /* Lycanthropy, not under its own Zombie Mastery */
        ai_spell_weights[37] = 25;
    if (spell_status[0xAF] == 2)  /* Black Channels */
        ai_spell_weights[38] = 25;
    if (spell_status[0x2C] == 2)  /* Guardian Wind */
        ai_spell_weights[39] = 10;
    if (spell_status[0x04] == 2)  /* Giant Strength */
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
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] = ai_spell_weights[i] / 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
        i = 37;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] = ai_spell_weights[i] / 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
        i = 38;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] = ai_spell_weights[i] / 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
    }
    if (AI_Chaos_Spells_Opposed() == 1) {
        for (i = 10; i <= 12; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] = ai_spell_weights[i] / 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
        i = 36;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] = ai_spell_weights[i] / 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
    }
    pick = Pick_By_Weight(ai_spell_weights, 50);
    switch (pick) {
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

/*
 * The computer wizard's choice among the Enchantments that hinder other realms (Nature's Wrath,
 * Life Force, Tranquility, Evil Omens) it knows, weighted by cost, lowered for realms an
 * Enchantment hinders; returns the spell number, or 0.
 */
int far AI_Pick_Opposing_Enchantment(int player)
{
    char *spell_status;  /* the wizard's spell_status, indexed by spell number */
    int i;
    int pick;

    spell_status = wizard_records[player].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    /* BUG: unlike AI_Pick_Enchantment, none of these skips an Enchantment the wizard already has:
       once one of them is in effect the computer may cast it again, spending its mana for nothing.
       Fixed in CP 1.60 (W231AI). */
    if (spell_status[0x28] == 2)  /* Nature's Wrath */
        ai_spell_weights[1] = spell_data[0x28].cost / 10;
    if (spell_status[0x9C] == 2)  /* Life Force */
        ai_spell_weights[2] = spell_data[0x9C].cost / 10;
    if (spell_status[0x9D] == 2)  /* Tranquility */
        ai_spell_weights[3] = spell_data[0x9D].cost / 10;
    if (spell_status[0xC6] == 2)  /* Evil Omens */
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
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] = ai_spell_weights[i] / 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    pick = Pick_By_Weight(ai_spell_weights, 50);
    switch (pick) {
    case 1: return 0x28;
    case 2: return 0x9C;
    case 3: return 0x9D;
    case 4: return 0xC6;
    }
    return 0;
}
/*
 * The computer wizard's choice of an Enchantment it lacks, or of Great Unsummoning, Spell Binding
 * or Death Wish, weighted by cost, lowered for realms an Enchantment hinders; returns the spell
 * number, or 0.
 */
int far AI_Pick_Enchantment(int player)
{
    char *spell_status;  /* the wizard's spell_status, indexed by spell number */
    int i;
    int pick;

    spell_status = wizard_records[player].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (spell_status[0x26] == 2 && wizard_records[player].enchantments[9] == 0)  /* Herb Mastery */
        ai_spell_weights[1] = spell_data[0x26].cost / 10;
    if (spell_status[0x39] == 2 && wizard_records[player].enchantments[4] == 0)  /* Wind Mastery */
        ai_spell_weights[2] = spell_data[0x39].cost / 10;
    if (spell_status[0x3B] == 2 && wizard_records[player].enchantments[3] == 0)  /* Aura of Majesty */
        ai_spell_weights[3] = spell_data[0x3B].cost / 10;
    if (spell_status[0x4B] == 2)  /* Great Unsummoning */
        ai_spell_weights[4] = spell_data[0x4B].cost / 10;
    if (spell_status[0x4F] == 2 && wizard_records[player].enchantments[5] == 0)  /* Suppress Magic */
        ai_spell_weights[5] = spell_data[0x4F].cost / 10;
    if (spell_status[0x4C] == 2)  /* Spell Binding */
        ai_spell_weights[6] = spell_data[0x4C].cost / 10;
    if (spell_status[0x72] == 2 && wizard_records[player].enchantments[12] == 0)  /* Great Wasting */
        ai_spell_weights[7] = spell_data[0x72].cost / 10;
    if (spell_status[0x74] == 2 && wizard_records[player].enchantments[10] == 0)  /* Chaos Surge */
        ai_spell_weights[8] = spell_data[0x74].cost / 10;
    if (spell_status[0x75] == 2 && wizard_records[player].enchantments[11] == 0)  /* Doom Mastery */
        ai_spell_weights[9] = spell_data[0x75].cost / 10;
    if (spell_status[0x71] == 2 && wizard_records[player].enchantments[13] == 0)  /* Meteor Storm */
        ai_spell_weights[10] = spell_data[0x71].cost / 10;
    if (spell_status[0x78] == 2 && wizard_records[player].enchantments[14] == 0)  /* Armageddon */
        ai_spell_weights[11] = spell_data[0x78].cost / 10;
    if (spell_status[0x7F] == 2 && wizard_records[player].enchantments[18] == 0)  /* Just Cause */
        ai_spell_weights[12] = spell_data[0x7F].cost / 10;
    if (spell_status[0x87] == 2 && wizard_records[player].enchantments[20] == 0 && More_Myrror_Cities_Than_Human(player))  /* Planar Seal */
        ai_spell_weights[13] = spell_data[0x87].cost / 20;
    if (spell_status[0x9A] == 2 && wizard_records[player].enchantments[19] == 0)  /* Holy Arms */
        ai_spell_weights[14] = spell_data[0x9A].cost / 10;
    if (spell_status[0xA0] == 2 && wizard_records[player].enchantments[21] == 0)  /* Charm of Life */
        ai_spell_weights[15] = spell_data[0xA0].cost / 10;
    if (spell_status[0x9E] == 2 && wizard_records[player].enchantments[17] == 0)  /* Crusade */
        ai_spell_weights[16] = spell_data[0x9E].cost / 10;
    if (spell_status[0xC5] == 2 && wizard_records[player].enchantments[0] == 0)  /* Eternal Night */
        ai_spell_weights[17] = spell_data[0xC5].cost / 10;
    if (spell_status[0xC7] == 2)  /* Death Wish */
        ai_spell_weights[18] = spell_data[0xC7].cost / 10;
    if (spell_status[0xBC] == 2 && wizard_records[player].enchantments[2] == 0)  /* Zombie Mastery */
        ai_spell_weights[19] = spell_data[0xBC].cost / 10;
    if (spell_status[0xD1] == 2 && wizard_records[player].enchantments[23] == 0)  /* Awareness */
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
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] = ai_spell_weights[i] / 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    if (AI_Chaos_Spells_Opposed() == 1)
        for (i = 7; i <= 11; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] = ai_spell_weights[i] / 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    pick = Pick_By_Weight(ai_spell_weights, 50);
    switch (pick) {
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
/*
 * The computer wizard's choice of a spell against another wizard's cities, nodes, units or mana,
 * weighted by cost; the city spells, Corruption, Raise Volcano and Warp Node only once it knows
 * of a city.
 * Returns the spell number, or 0.
 * Changed in CP 1.60 (W232AI): the curses get fixed weights (Ice Storm 3, Earthquake 10, Spell
 * Blast 15, Stasis 1, Time Stop 150, Corruption 15, Fire Storm 4, Raise Volcano 25, Chaos Rift 40,
 * Call the Void 200, Famine 30, Warp Node 15, Black Wind 5, Drain Power 20, Evil Presence 30,
 * Subversion 40, Pestilence 60, Cursed Lands 15, Cruel Unminding 50), and Time Stop only with 5000
 * mana or more and not already in effect.
 */
int far AI_Pick_Hostile_Spell(int player)
{
    char *spell_status;  /* the wizard's spell_status, indexed by spell number */
    int i;
    int pick;

    spell_status = wizard_records[player].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (spell_status[0x19] == 2)  /* Ice Storm */
        ai_spell_weights[1] = spell_data[0x19].cost / 10;
    if (spell_status[0x1A] == 2)  /* Earthquake */
        ai_spell_weights[2] = spell_data[0x1A].cost / 10;
    if (spell_status[0x3A] == 2)  /* Spell Blast */
        ai_spell_weights[3] = spell_data[0x3A].cost / 2;
    if (spell_status[0x44] == 2)  /* Stasis */
        ai_spell_weights[4] = spell_data[0x44].cost / 5;
    if (spell_status[0x50] == 2 && wizard_records[player].mana >= 3000)  /* Time Stop */
        ai_spell_weights[5] = spell_data[0x50].cost / 10;
    if (spell_status[0x55] == 2)  /* Corruption */
        ai_spell_weights[6] = spell_data[0x55].cost / 5;
    if (spell_status[0x6B] == 2)  /* Fire Storm */
        ai_spell_weights[7] = spell_data[0x6B].cost / 10;
    if (spell_status[0x62] == 2 && wizard_records[player].enchantments[14] == 0)  /* Raise Volcano, not under its own Armageddon */
        ai_spell_weights[8] = spell_data[0x62].cost / 10;
    if (spell_status[0x6E] == 2)  /* Chaos Rift */
        ai_spell_weights[10] = spell_data[0x6E].cost / 3;
    if (spell_status[0x77] == 2)  /* Call the Void */
        ai_spell_weights[11] = spell_data[0x77].cost / 2;
    if (spell_status[0xBD] == 2)  /* Famine */
        ai_spell_weights[12] = spell_data[0xBD].cost / 5;
    if (spell_status[0xBA] == 2)  /* Warp Node */
        ai_spell_weights[13] = spell_data[0xBA].cost / 3;
    if (spell_status[0xBB] == 2)  /* Black Wind */
        ai_spell_weights[14] = spell_data[0xBB].cost / 10;
    if (spell_status[0xAB] == 2)  /* Drain Power */
        ai_spell_weights[15] = spell_data[0xAB].cost / 5;
    if (spell_status[0xB7] == 2)  /* Evil Presence */
        ai_spell_weights[16] = spell_data[0xB7].cost / 5;
    if (spell_status[0xB1] == 2)  /* Subversion */
        ai_spell_weights[17] = spell_data[0xB1].cost / 10;
    if (spell_status[0xC4] == 2)  /* Pestilence */
        ai_spell_weights[18] = spell_data[0xC4].cost / 2;
    if (spell_status[0xBE] == 2)  /* Cursed Lands */
        ai_spell_weights[19] = spell_data[0xBE].cost / 5;
    if (spell_status[0xBF] == 2)  /* Cruel Unminding */
        ai_spell_weights[20] = spell_data[0xBF].cost / 5;
    if (Wizard_Knows_Any_City(player) == 0) {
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
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] = ai_spell_weights[i] / 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    /* BUG: Corruption (6), a Chaos spell, lies outside the slots lowered here: under Tranquility or
       Nature's Wrath the computer picks it as often as ever, while every other Chaos spell is cut. */
    if (AI_Chaos_Spells_Opposed() == 1)
        for (i = 7; i <= 11; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] = ai_spell_weights[i] / 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    pick = Pick_By_Weight(ai_spell_weights, 50);
    switch (pick) {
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
/*
 * The computer wizard's choice of a spell on its own cities or lands (a city enchantment, Move
 * Fortress, Transmute or Change Terrain) among those it knows that have a target now, by fixed or
 * turn-based weights, lowered for realms an Enchantment hinders; returns the spell number, or 0.
 * Changed in CP 1.60 (W233AI): the computer never casts Move Fortress.
 * Changed in CP 1.60 (W343AI): the computer can cast Astral Gate, at weight 15 (was 0).
 * Changed in CP 1.60 (W533AI): with no city spell to cast it goes on into AI_Pick_Summoning_Spell's
 * code: a summoning spell, or failing that a unit enchantment.
 */
int far AI_Pick_City_Spell(int player)
{
    int x;      /* x, y, city, plane, realm: the targets the searches find, not used here */
    int y;
    int city;
    int plane;
    int realm;
    int pick;
    char *spell_status;  /* the wizard's spell_status, indexed by spell number */
    int i;

    spell_status = wizard_records[player].spell_status[0] - 1;
    for (i = 0; i < 50; i++)
        ai_spell_weights[i] = 0;
    if (spell_status[0x03] == 2 && AI_Find_Wall_Of_Stone_City(player, &city) == 1)
        ai_spell_weights[1] = game_turn / 6;
    if (spell_status[0x12] == 2 && AI_Find_Transmute_Square(player, &x, &y, &plane) == 1)
        ai_spell_weights[2] = 200;
    if (spell_status[0x0F] == 2 && AI_Find_Change_Terrain_Square(player, &x, &y, &plane) == 1)
        ai_spell_weights[3] = 50;
    if (spell_status[0x1C] == 2 && AI_Find_Move_Fortress_City(player, &city) == 1)
        ai_spell_weights[5] = game_turn / 15;
    if (spell_status[0x25] == 2 && AI_Find_Earth_Gate_City(player, &city) == 1)
        ai_spell_weights[6] = game_turn / 15;
    if (spell_status[0x1D] == 2 && AI_Find_Gaias_Blessing_City(player, &city) == 1)
        ai_spell_weights[7] = 300;
    if (spell_status[0x4D] == 2 && AI_Find_Flying_Fortress_City(player, &city) == 1)
        ai_spell_weights[8] = 100;
    if (spell_status[0x57] == 2 && AI_Find_Wall_Of_Fire_City(player, &city) == 1)
        ai_spell_weights[9] = game_turn / 20;
    if (spell_status[0x8B] == 2 && AI_Find_Heavenly_Light_City(player, &city) == 1)
        ai_spell_weights[10] = game_turn / 25;
    if (spell_status[0x94] == 2 && AI_Find_Stream_Of_Life_City(player, &city) == 1)
        ai_spell_weights[11] = game_turn / 10;
    if (spell_status[0x98] == 2 && AI_Find_Inspirations_City(player, &city) == 1)
        ai_spell_weights[12] = 300;
    if (spell_status[0x91] == 2 && AI_Find_Prosperity_City(player, &city) == 1)
        ai_spell_weights[13] = 300;
    if (spell_status[0x99] == 2 && AI_Pick_Astral_Gate_City(player, &city) == 1)  /* never chosen */
        ai_spell_weights[14] = 0;
    if (spell_status[0xA3] == 2 && AI_Pick_Dark_Rituals_City(player, &city) == 1)
        ai_spell_weights[15] = 100;
    if (spell_status[0xB9] == 2 && AI_Pick_Cloud_Of_Shadow_City(player, &city) == 1)
        ai_spell_weights[16] = game_turn / 20;
    if (spell_status[0x48] == 2 && AI_Pick_Spell_Ward_City(player, &city, &realm) == 1)
        ai_spell_weights[17] = 100;
    if (spell_status[0x9B] == 2 && AI_Pick_Consecration_City(player, &city) == 1)
        ai_spell_weights[18] = 100;
    if (spell_status[0xB2] == 2 && AI_Find_Wall_Of_Darkness_City(player, &city) == 1)
        ai_spell_weights[19] = game_turn / 20;
    if (spell_status[0x92] == 2 && AI_Find_Altar_Of_Battle_City(player, &city) == 1)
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
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] = ai_spell_weights[i] / 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
        i = 19;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] = ai_spell_weights[i] / 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
    }
    if (AI_Chaos_Spells_Opposed() == 1) {
        i = 9;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] = ai_spell_weights[i] / 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
    }
    pick = Pick_By_Weight(ai_spell_weights, 50);
    switch (pick) {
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
/* Returns 1 if any wizard has Evil Omens, which hinders Nature spells, else 0 (as AI_Life_Spells_Opposed).
   Changed in CP 1.60 (W441AI, W527AI): its bytes hold part of AI_Pick_Enemy_Land_Square's new
   code. */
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

/* Returns the Disjunction the player knows, Disjunction True before Disjunction, else 0.
   Changed in CP 1.60 (W234AI): the computer picks Spell Binding first, before Disjunction True and
   Disjunction. */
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

/* Transmute's target: of the squares within 2 of the player's cities, takes one with Iron Ore, Coal
   or Silver Ore (or more, see the BUG below) by the most valuable city, stores its x, y and plane
   and returns 1; returns 0 if there is none.
   Changed in CP 1.60 (W817FIX): the computer aims Transmute only at Silver Ore. */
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
                /* BUG: meant for specials 1 to 3, Iron Ore, Coal and Silver Ore, which Transmute turns
                   into Gold Ore, Gems and Mithril Ore, but the bit tests take any special with bit 0 or
                   1 set: the computer may also turn its Gems into Coal or its Mithril Ore into Silver
                   Ore, or waste the spell on Adamantium Ore or Crysx Crystals, which it leaves as they are */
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

/* Change Terrain's target: of the Desert and Swamp squares within 2 of the player's cities, takes
   one by the most valuable city, stores its x, y and plane and returns 1; returns 0 if there is none. */
int far AI_Find_Change_Terrain_Square(int player, int *out_x, int *out_y, int *out_plane)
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
   already has Flying Fortress (see the BUG below), else returns 0. */
int far AI_Find_Flying_Fortress_City(int player, int *city)
{
    int result;
    int fortress_city;
    int i;

    for (i = 0; i < city_count; i++)
        if (city_list[i].x == wizard_fortresses[player].x && city_list[i].y == wizard_fortresses[player].y
            && city_list[i].plane == wizard_fortresses[player].plane)
            fortress_city = i;
    /* BUG: the test is the wrong way round: the computer aims Flying Fortress only at a fortress city
       that already has it, never at one without, so it never gives itself a Flying Fortress. Fixed
       in CP 1.60 (W235AI). */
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

/* The computer wizard's Astral Gate target: of owner's cities without Astral Gate, stores the one
   with the highest ai_city_own_value in *city and returns 1; returns 0 if there is none.
   Changed in CP 1.60 (W342AI): the computer never casts Astral Gate on its fortress city. */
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

/* The computer wizard's Dark Rituals target: of owner's cities with a Temple (built or replaced) and
   without Dark Rituals, stores the one with the highest ai_city_own_value in *city and returns 1; else 0. */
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

/* The computer wizard's Cloud of Shadow target: of owner's cities without Cloud of Shadow, stores the
   one with the highest ai_city_own_value in *city and returns 1; returns 0 if there is none. */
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

/*
 * The computer wizard's Spell Ward target: owner's most valuable city that lacks the ward against
 * the human player's (wizard 0's) first realm, else second, else one time in 10 a random ward.
 * Stores the city in *city and the ward's realm (0 Nature .. 4 Death) in *realm and returns 1; else 0.
 * Changed in CP 1.60 (W236AI): the chance of a random ward is 1 in 25, not 1 in 10.
 */
int far AI_Pick_Spell_Ward_City(int owner, int *city, int *realm)
{
    int max_value;
    int human_primary;
    int human_secondary;
    int ward;
    int best_city;
    int i;

    best_city = -1;
    max_value = 0;
    human_primary = wizard_records[0].primary_realm;
    human_secondary = wizard_records[0].secondary_realm;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != owner)
            continue;
        if (ai_city_own_value[i] <= max_value)
            continue;
        if (human_primary == 0 && city_list[i].city_spells[0x4C - 0x43] == 0) {         /* Nature Ward */
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 0;
        } else if (human_primary == 2 && city_list[i].city_spells[0x4E - 0x43] == 0) {  /* Chaos Ward */
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 2;
        } else if (human_primary == 1 && city_list[i].city_spells[0x4D - 0x43] == 0) {  /* Sorcery Ward */
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 1;
        } else if (human_primary == 4 && city_list[i].city_spells[0x50 - 0x43] == 0) {  /* Death Ward */
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 4;
        } else if (human_primary == 3 && city_list[i].city_spells[0x4F - 0x43] == 0) {  /* Life Ward */
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 3;
        } else if (human_secondary == 0 && city_list[i].city_spells[0x4C - 0x43] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 0;
        } else if (human_secondary == 2 && city_list[i].city_spells[0x4E - 0x43] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 2;
        } else if (human_secondary == 1 && city_list[i].city_spells[0x4D - 0x43] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 1;
        } else if (human_secondary == 4 && city_list[i].city_spells[0x50 - 0x43] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 4;
        } else if (human_secondary == 3 && city_list[i].city_spells[0x4F - 0x43] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = 3;
        } else if (Roll_Die(10) == 1) {
            /* BUG: the random ward is not checked against the city's: the computer may cast Spell
               Ward for a ward the city already has, and the spell is wasted. */
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = Roll_Die(5) - 1;
        }
    }
    if (best_city == -1)
        return 0;
    *city = best_city;
    *realm = ward;
    return 1;
}

/*
 * The computer wizard's Consecration target: when the human player's (wizard 0's) first or second
 * realm is Death or Chaos, else one time in 10, stores in *city owner's most valuable city without
 * Consecration and returns 1; else returns 0.
 */
int far AI_Pick_Consecration_City(int owner, int *city)
{
    int max_value;
    int human_primary;
    int human_secondary;
    int best_city;
    int i;

    best_city = -1;
    max_value = 0;
    human_primary = wizard_records[0].primary_realm;
    human_secondary = wizard_records[0].secondary_realm;
    if (human_primary == 4 || human_secondary == 4 || human_primary == 2 || human_secondary == 2 || Roll_Die(10) == 1)
        for (i = 0; i < city_count; i++)
            if (city_list[i].owner == owner && ai_city_own_value[i] > max_value
                && city_list[i].city_spells[0x59 - 0x43] == 0) {  /* Consecration */
                best_city = i;
                max_value = ai_city_own_value[i];
            }
    if (best_city == -1)
        return 0;
    *city = best_city;
    return 1;
}

/*
 * Debugging aid, called nowhere: lists the names of the spells a wizard knows down the screen,
 * one per line, and waits for a key.
 */
void far Unused_Debug_List_Known_Spells(int player)
{
    char *spell_status;  /* the wizard's spell_status, indexed by spell number */
    int row;
    int spell;

    spell_status = wizard_records[player].spell_status[0] - 1;
    row = 0;
    /* LATENT BUG: stops before spell 0xD3, so Create Artifact, Summon Champion, Spell of Mastery
       and Spell of Return are never listed; only a debugging build calling this would show it. */
    for (spell = 0; spell < 0xD3; spell++) {
        if (spell_status[spell] == 2) {
            Far_String_Copy(near_buffer, 0, &spell_data[spell]);
            Draw_Debug_String(0x14, row, near_buffer);
            row++;
        }
    }
    Copy_Shown_Page_To_Back_Page();
    Disable_Redraw_Routine();
    Wait_For_Input();
}

/*
 * Quits with "<spell> could not be found for CP." when the computer player has no target routine
 * for the spell; with debugging disabled it returns 0 instead and the caller goes on.
 */
int far AI_Quit_Spell_Not_Found(int spell)
{
    if (Is_Debug_Disabled() == 1)
        return 0;
    Far_String_Copy(near_buffer, 0, &spell_data[spell]);
    strcat(near_buffer, " could not be found for CP.");
    Quit_With_Message(near_buffer);
}

/* Each turn a computer wizard cancels its Enchantments that work against its own realms (Eternal Night
   unless Death, Evil Omens if Life or Nature, Chaos Surge unless Chaos, Tranquility if Chaos, Life Force
   if Death), and all of them once its mana runs out.
   Changed in CP 1.60 (IW145): running out of mana no longer cancels all the computer's
   enchantments, and it cancels Evil Omens when the human player (wizard 0) has Life or Nature
   books.
   Changed in CP 1.60 (W237AI): the computer cancels its Time Stop once its mana falls below 1424,
   not only at 0, clearing its caster, and no longer cancels Suppress Magic.
   Changed in CP 1.60 (W294AI): each turn it also has the computer wizard re-equip its heroes from
   their items and vault (AI_Distribute_Hero_Items). */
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

/*
 * The computer player's target city for a city spell: for target kind 5 (its own city) the
 * spell's own picker; for kind 6 (an enemy city: a curse, Earthquake or Call the Void) the city it
 * knows of with the highest ai_city_enemy_value that has no Consecration, ward or the curse already.
 * Stores the city_list index in *city and returns 1, or 0 if none; a spell it does not list
 * goes to AI_Quit_Spell_Not_Found.
 * Changed in CP 1.60 (W280AI): for Earthquake the computer passes over cities with Nature's Eye, in
 * place of the Consecration and Chaos Ward tests.
 */
int far AI_Pick_City_Spell_Target(int target_kind, int *city, int spell, int player)
{
    int death_curse;  /* 0 Earthquake, Chaos Rift or Call the Void (Chaos Ward bars); 1 a Death curse (Death Ward) */
    int has_curse;
    int i;
    int best_city;
    int max_value;

    if (target_kind == 5) {
        switch (spell) {
        case 0xB2: return AI_Find_Wall_Of_Darkness_City(player, city);
        case 0x03: return AI_Find_Wall_Of_Stone_City(player, city);
        case 0x1C: return AI_Find_Move_Fortress_City(player, city);
        case 0x25: return AI_Find_Earth_Gate_City(player, city);
        case 0x4D: return AI_Find_Flying_Fortress_City(player, city);
        case 0x57: return AI_Find_Wall_Of_Fire_City(player, city);
        case 0x8B: return AI_Find_Heavenly_Light_City(player, city);
        case 0x92: return AI_Find_Altar_Of_Battle_City(player, city);
        case 0x98: return AI_Find_Inspirations_City(player, city);
        case 0x94: return AI_Find_Stream_Of_Life_City(player, city);
        case 0x99: return AI_Pick_Astral_Gate_City(player, city);
        case 0x91: return AI_Find_Prosperity_City(player, city);
        case 0x9B: return AI_Pick_Consecration_City(player, city);
        case 0xB9: return AI_Pick_Cloud_Of_Shadow_City(player, city);
        case 0xCB: return AI_Pick_Summoning_Circle_City(player, city);
        case 0xA3: return AI_Pick_Dark_Rituals_City(player, city);
        case 0x1D: return AI_Find_Gaias_Blessing_City(player, city);
        default: AI_Quit_Spell_Not_Found(spell);
        }
    } else if (target_kind == 6) {
        /* Earthquake, Chaos Rift, Call the Void */
        if (spell == 0x1A || spell == 0x6E || spell == 0x77)
            death_curse = 0;
        /* Evil Presence, Cursed Lands, Pestilence, Famine */
        else if (spell == 0xB7 || spell == 0xBE || spell == 0xC4 || spell == 0xBD)
            death_curse = 1;
        else
            AI_Quit_Spell_Not_Found(spell);
        best_city = -1;
        max_value = 0;
        for (i = 0; i < city_count; i++) {
            if (ai_city_enemy_value[i] > max_value && city_list[i].owner != 5
                && city_list[i].city_spells[0x59 - 0x43] == 0                                  /* Consecration */
                && ((death_curse == 0 && city_list[i].city_spells[0x4E - 0x43] == 0)           /* Chaos Ward */
                    || (death_curse == 1 && city_list[i].city_spells[0x50 - 0x43] == 0))       /* Death Ward */
                /* Evil Presence only on an owner with Death books, the only one it takes power from
                   (the human player's casting refuses those owners instead) */
                && (spell != 0xB7 || wizard_records[city_list[i].owner].spell_books[4] != 0)
                && Far_Test_Bit(player, &city_list[i].known_to_wizards) != 0) {
                has_curse = 0;
                switch (spell) {
                case 0x1A: break;
                case 0x6E:  /* Chaos Rift */
                    if (city_list[i].city_spells[0x44 - 0x43] != 0)
                        has_curse = 1;
                    break;
                case 0x77: break;
                case 0xB7:  /* Evil Presence */
                    if (city_list[i].city_spells[0x46 - 0x43] != 0)
                        has_curse = 1;
                    break;
                case 0xBE:  /* Cursed Lands */
                    if (city_list[i].city_spells[0x47 - 0x43] != 0)
                        has_curse = 1;
                    break;
                case 0xC4:  /* Pestilence */
                    if (city_list[i].city_spells[0x48 - 0x43] != 0)
                        has_curse = 1;
                    break;
                case 0xBD:  /* Famine */
                    if (city_list[i].city_spells[0x4A - 0x43] != 0)
                        has_curse = 1;
                    break;
                }
                if (has_curse == 0) {
                    max_value = ai_city_enemy_value[i];
                    best_city = i;
                }
            }
        }
        if (best_city == -1)
            return 0;
        *city = best_city;
        return 1;
    } else
        AI_Quit_Spell_Not_Found(spell);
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
/*
 * The computer player's target unit for a unit spell (target kind 0): passes the spell's
 * enchantment bit and limits to AI_Pick_Unit_Enchantment_Target, which stores the unit in *unit.
 * Returns 1 if it found one, else 0; Blur is never cast. Chaos Channels and Lycanthropy, whose
 * special routines call it too, pass no bit; Word of Recall, which Cast_Word_Of_Recall passes,
 * is not listed, so for it the routine quits (AI_Quit_Spell_Not_Found) or returns 0.
 */
int far AI_Pick_Unit_Spell_Target(int target_kind, int *unit, int spell, int player)
{
    if (target_kind == 0) {
        switch (spell) {
        case 0x02: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_RESIST_ELEMENTS, unit, 0, 0, 0, 0, 0);
        case 0x07: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_STONE_SKIN, unit, 0, 0, 0, 0, 0);
        case 0x08: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_WATER_WALKING, unit, 0, 0, 0, 1, 0);
        case 0x10: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_PATH_FINDING, unit, 0, 0, 0, 0, 0);
        case 0x15: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_ELEMENTAL_ARMOR, unit, 0, 0, 0, 0, 0);
        case 0x18: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_IRON_SKIN, unit, 0, 0, 0, 0, 0);
        case 0x1F: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_REGENERATION, unit, 0, 0, 0, 0, 0);
        case 0x29: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_RESIST_MAGIC, unit, 0, 0, 0, 0, 0);
        case 0x33: return 0;  /* Blur */
        case 0x38: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_FLIGHT, unit, 0, 0, 0, 1, 0);
        case 0x36: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_SPELL_LOCK, unit, 0, 1, 0, 0, 0);
        case 0x3F: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_WIND_WALKING, unit, 0, 0, 0, 0, 0);
        case 0x45: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_MAGIC_IMMUNITY, unit, 0, 0, 0, 0, 0);
        case 0x3E: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_INVISIBILITY, unit, 0, 0, 0, 0, 0);
        case 0x5D: return AI_Pick_Unit_Enchantment_Target(player, 0L, unit, 1, 0, 0, 0, 0);  /* Chaos Channels */
        case 0x56: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_ELDRITCH_WEAPON, unit, 1, 0, 0, 0, 0);
        case 0x63: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_IMMOLATION, unit, 0, 0, 0, 0, 0);
        case 0x7C: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_HOLY_WEAPON, unit, 1, 0, 0, 0, 0);
        case 0x04: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_GIANT_STRENGTH, unit, 1, 0, 0, 0, 0);
        case 0x79: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_BLESS, unit, 0, 0, 0, 0, 0);
        case 0x7B: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_ENDURANCE, unit, 0, 0, 0, 0, 0);
        case 0x7E: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_HOLY_ARMOR, unit, 0, 0, 0, 0, 0);
        case 0x82: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_HEROISM, unit, 0, 0, 0, 0, 0);
        case 0x83: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_TRUE_SIGHT, unit, 0, 0, 0, 0, 0);
        case 0x8F: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_INVULNERABILITY, unit, 0, 0, 0, 0, 0);
        case 0x8A: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_PLANAR_TRAVEL, unit, 0, 0, 0, 1, 0);
        case 0x8D: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_LIONHEART, unit, 0, 0, 0, 0, 0);
        case 0x90: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_RIGHTEOUSNESS, unit, 0, 0, 0, 0, 0);
        case 0xA4: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_CLOAK_OF_FEAR, unit, 0, 0, 0, 0, 0);
        case 0xAD: return AI_Pick_Unit_Enchantment_Target(player, 0L, unit, 1, 0, 1, 0, 0);  /* Lycanthropy */
        case 0xAF: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_BLACK_CHANNELS, unit, 0, 0, 0, 0, 0);
        case 0xB5: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_WRAITH_FORM, unit, 0, 0, 0, 0, 0);
        case 0x5E: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_FLAME_BLADE, unit, 1, 0, 0, 0, 0);
        case 0x2C: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_GUARDIAN_WIND, unit, 0, 0, 0, 0, 0);
        default: AI_Quit_Spell_Not_Found(spell);
        }
    } else
        AI_Quit_Spell_Not_Found(spell);
    return 0;
}

/* The computer wizard's unit spell target: in player's strongest group outside its cities (else
   the group at its fortress), stores in *unit the unit with the highest upkeep that lacks
   enchantment_bit and passes the filters, and returns 1; returns 0 if there is none. Transports and
   units that can Create Outpost or Meld With Node are never taken. no_fantastic leaves out fantastic
   units, fantastic_only all others, above_type_28 unit types up to 0x28 (the heroes, the ships, the
   Catapult and the first two Barbarian units); movement_spell (Water Walking, Flight, Planar Travel)
   admits Floating Island and rates units whose type flies or swims at 0. */
int far AI_Pick_Unit_Enchantment_Target(int player, long enchantment_bit, int *unit, int no_fantastic, int fantastic_only,
                  int above_type_28, int movement_spell, int unused)
{
    int value;
    int best;
    int unused_plane;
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
    /* BUG: group is not checked for -1: when player has no group with strength outside its cities and
       none at its fortress, the square is read from the bytes before ai_own_groups, and as the owner
       is not checked either, the spell may go on any unit, even another wizard's, that stands there.
       Fixed in CP 1.60 (W303AI). */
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
        if (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST)
            continue;
        if (unit_types[unit_list[i].unit_type].abilities & ABILITY_MELD_WITH_NODE)
            continue;
        if (above_type_28 != 0 && unit_list[i].unit_type <= 0x28)
            continue;
        if (unit_list[i].enchantments & enchantment_bit)
            continue;
        if (movement_spell != 1 && unit_list[i].unit_type == 0xBE)  /* Floating Island */
            continue;
        value = unit_types[unit_list[i].unit_type].upkeep;
        unused_plane = unit_list[i].plane;  /* never used */
        if (movement_spell == 1) {
            /* BUG: units that can Create Outpost were passed over above, so this never applies: the
               computer never casts Water Walking, Flight or Planar Travel on its Settlers, as the
               weight is meant to make it do. Fixed in CP 1.60 (W303AI). */
            if (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST)
                value *= 20;
            if (unit_types[unit_list[i].unit_type].movement_flags & ABILITY_FLYING || unit_types[unit_list[i].unit_type].movement_flags & ABILITY_SWIMMING)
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
/*
 * The computer wizard's Warp Node target: picks the human player (wizard 0) one time in 2, else
 * another wizard, stores in *node that wizard's most powerful node that is already warped (see the
 * BUGs below) and returns 1; else returns 0. Returns 0 too for a spell other than Warp Node.
 */
int far AI_Pick_Warp_Node_Target(int *node, int spell)
{
    int target_wizard;
    int max_power;
    int best_node;
    int i;

    if (spell != 0xBA || ai_num_hostile_wizards == 0)
        return 0;
    if (Roll_Die(2) == 1)
        target_wizard = 0;
    else
        /* BUG: takes the roll, 1 to ai_num_hostile_wizards, as a wizard number instead of
           ai_hostile_wizards[roll - 1] (as AI_Pick_Wizard_Spell_Target does), so the computer may aim Warp Node at
           a wizard it is at peace with, or at its own nodes. Fixed in CP 1.60 (W510AI). */
        target_wizard = Roll_Die(ai_num_hostile_wizards);
    best_node = -1;
    max_power = 0;
    for (i = 0; i < 30; i++)
        /* BUG: takes only nodes already warped (NODE_WARPED, which Warp Node sets and the human
           player's own casting refuses), so the computer's Warp Node never warps a fresh node.
           Fixed in CP 1.60 (W510AI). */
        if (magic_nodes[i].owner == target_wizard && magic_nodes[i].power > max_power && (magic_nodes[i].flags & NODE_WARPED) == 1) {
            max_power = magic_nodes[i].power;
            best_node = i;
        }
    if (best_node == -1)
        return 0;
    *node = best_node;
    return 1;
}
/*
 * The computer player's target for Spell Binding, Disjunction or Disjunction True: weighs each other
 * wizard's Enchantments by the player's realms and stores the wizard and enchantment index with the
 * highest weight in *wizard and *enchantment. Returns 1, or 0 if there is none.
 * Changed in CP 1.60 (W260DIPL): the computer's Disjunction and Disjunction True pass over the
 * enchantments of wizards it is allied with.
 */
int far AI_Pick_Enemy_Enchantment(int *wizard, int *enchantment, int spell, int player)
{
    int other;
    int i;
    int j;
    int best_enchantment;
    int best_wizard;
    int max_weight;
    /* BUG: signed char, as the code compares it: the weights of 200 and 250 wrap below 0 and never
       win, so the computer's Disjunction never ends the Enchantments it rates highest (Suppress
       Magic, and those that work against its realms, as Tranquility against a Chaos wizard). Fixed
       in CP 1.60 (W238FIX). */
    char weights[6][25];

    for (i = 0; i < 6; i++)
        for (j = 0; j < 25; j++)
            weights[i][j] = 0;
    other = 0;
    if (spell == 0x4C) {  /* Spell Binding */
        for (i = 0; i < num_players; i++) {
            if (i == player)
                continue;
            other = i;
            if (wizard_records[other].enchantments[0] != 0) {   /* Eternal Night */
                if (wizard_records[player].primary_realm == 4 || wizard_records[player].secondary_realm == 4)
                    weights[other][0] = 30;
                else
                    weights[other][0] = 100;
            }
            if (wizard_records[other].enchantments[1] != 0)     /* Evil Omens */
                weights[other][1] = 10;
            if (wizard_records[other].enchantments[2] != 0)     /* Zombie Mastery */
                weights[other][2] = 50;
            if (wizard_records[other].enchantments[3] != 0)     /* Aura of Majesty */
                weights[other][3] = 20;
            if (wizard_records[other].enchantments[4] != 0)     /* Wind Mastery */
                weights[other][4] = 15;
            if (wizard_records[other].enchantments[5] != 0)     /* Suppress Magic */
                weights[other][5] = 100;
            if (wizard_records[other].enchantments[6] != 0)     /* Time Stop */
                weights[other][6] = 10;
            if (wizard_records[other].enchantments[7] != 0)     /* Nature Awareness */
                weights[other][7] = 10;
            if (wizard_records[other].enchantments[8] != 0)     /* Nature's Wrath */
                weights[other][8] = 20;
            if (wizard_records[other].enchantments[9] != 0)     /* Herb Mastery */
                weights[other][9] = 20;
            if (wizard_records[other].enchantments[10] != 0) {  /* Chaos Surge */
                if (wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    weights[other][10] = 30;
                else
                    weights[other][10] = 100;
            }
            if (wizard_records[other].enchantments[11] != 0)    /* Doom Mastery */
                weights[other][11] = 50;
            if (wizard_records[other].enchantments[12] != 0)    /* Great Wasting */
                weights[other][12] = 20;
            if (wizard_records[other].enchantments[13] != 0)    /* Meteor Storm */
                weights[other][13] = 30;
            if (wizard_records[other].enchantments[14] != 0)    /* Armageddon */
                weights[other][14] = 40;
            if (wizard_records[other].enchantments[15] != 0)    /* Tranquility */
                weights[other][15] = 30;
            if (wizard_records[other].enchantments[16] != 0)    /* Life Force */
                weights[other][16] = 30;
            if (wizard_records[other].enchantments[17] != 0)    /* Crusade */
                weights[other][17] = 20;
            if (wizard_records[other].enchantments[18] != 0)    /* Just Cause */
                weights[other][18] = 15;
            if (wizard_records[other].enchantments[19] != 0)    /* Holy Arms */
                weights[other][19] = 30;
            if (wizard_records[other].enchantments[20] != 0)    /* Planar Seal */
                weights[other][20] = 10;
            if (wizard_records[other].enchantments[21] != 0)    /* Charm of Life */
                weights[other][21] = 60;
            if (wizard_records[other].enchantments[22] != 0)    /* Detect Magic */
                weights[other][22] = 1;
            if (wizard_records[other].enchantments[23] != 0)    /* Awareness */
                weights[other][23] = 1;
        }
        best_enchantment = -1;
        best_wizard = -1;
        max_weight = 0;
        for (other = 0; other < 6; other++)
            for (i = 0; i < 25; i++)
                if (weights[other][i] > max_weight) {
                    best_wizard = other;
                    max_weight = weights[other][i];
                    best_enchantment = i;
                }
        if (best_enchantment == -1)
            return 0;
        *wizard = best_wizard;
        *enchantment = best_enchantment;
        return 1;
    } else if (spell == 0xD2 || spell == 0x3D) {  /* Disjunction, Disjunction True */
        for (i = 0; i < num_players; i++) {
            if (i == player)
                continue;
            other = i;
            if (wizard_records[other].enchantments[0] != 0) {   /* Eternal Night */
                if (wizard_records[player].primary_realm == 3 || wizard_records[player].secondary_realm == 3)
                    weights[other][0] = 200;
                else
                    weights[other][0] = 50;
            }
            if (wizard_records[other].enchantments[1] != 0) {   /* Evil Omens */
                if (wizard_records[player].primary_realm == 3 || wizard_records[player].secondary_realm == 3
                    || wizard_records[player].primary_realm == 0 || wizard_records[player].secondary_realm == 0)
                    weights[other][1] = 200;
                else
                    weights[other][1] = 0;
            }
            if (wizard_records[other].enchantments[2] != 0)     /* Zombie Mastery */
                weights[other][2] = 50;
            if (wizard_records[other].enchantments[3] != 0)     /* Aura of Majesty */
                weights[other][3] = 20;
            if (wizard_records[other].enchantments[4] != 0)     /* Wind Mastery */
                weights[other][4] = 15;
            if (wizard_records[other].enchantments[5] != 0)     /* Suppress Magic */
                weights[other][5] = 250;
            if (wizard_records[other].enchantments[6] != 0)     /* Time Stop */
                weights[other][6] = 10;
            if (wizard_records[other].enchantments[7] != 0)     /* Nature Awareness */
                weights[other][7] = 10;
            if (wizard_records[other].enchantments[8] != 0) {   /* Nature's Wrath */
                if (wizard_records[player].primary_realm == 4 || wizard_records[player].secondary_realm == 4
                    || wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    weights[other][8] = 200;
                else
                    weights[other][8] = 0;
            }
            if (wizard_records[other].enchantments[9] != 0) {   /* Herb Mastery */
                if (wizard_records[player].primary_realm == 4)
                    weights[other][9] = 0;
                else
                    weights[other][9] = 50;
            }
            if (wizard_records[other].enchantments[10] != 0) {  /* Chaos Surge */
                if (wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    weights[other][10] = 0;
                else
                    weights[other][10] = 100;
            }
            if (wizard_records[other].enchantments[11] != 0)    /* Doom Mastery */
                weights[other][11] = 50;
            if (wizard_records[other].enchantments[12] != 0)    /* Great Wasting */
                weights[other][12] = 20;
            if (wizard_records[other].enchantments[13] != 0)    /* Meteor Storm */
                weights[other][13] = 30;
            if (wizard_records[other].enchantments[14] != 0)    /* Armageddon */
                weights[other][14] = 40;
            if (wizard_records[other].enchantments[15] != 0) {  /* Tranquility */
                if (wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    weights[other][15] = 200;
                else
                    weights[other][15] = 0;
            }
            if (wizard_records[other].enchantments[16] != 0) {  /* Life Force */
                if (wizard_records[player].primary_realm == 2 || wizard_records[player].secondary_realm == 2)
                    weights[other][16] = 200;
                else
                    weights[other][16] = 0;
            }
            if (wizard_records[other].enchantments[17] != 0)    /* Crusade */
                weights[other][17] = 20;
            if (wizard_records[other].enchantments[18] != 0)    /* Just Cause */
                weights[other][18] = 15;
            if (wizard_records[other].enchantments[19] != 0)    /* Holy Arms */
                weights[other][19] = 30;
            if (wizard_records[other].enchantments[20] != 0)    /* Planar Seal */
                weights[other][20] = 10;
            if (wizard_records[other].enchantments[21] != 0)    /* Charm of Life */
                weights[other][21] = 60;
            if (wizard_records[other].enchantments[22] != 0)    /* Detect Magic */
                weights[other][22] = 1;
            if (wizard_records[other].enchantments[23] != 0)    /* Awareness */
                weights[other][23] = 1;
        }
        best_enchantment = -1;
        best_wizard = -1;
        max_weight = 0;
        for (other = 0; other < num_players; other++)
            for (i = 0; i < 25; i++)
                if (weights[other][i] > max_weight) {
                    best_wizard = other;
                    max_weight = weights[other][i];
                    best_enchantment = i;
                }
        if (best_enchantment == -1)
            return 0;
        *wizard = best_wizard;
        *enchantment = best_enchantment;
        return 1;
    }
    AI_Quit_Spell_Not_Found(spell);
}

/*
 * The computer player's target square for a spell cast on a map square: the spell's own picker
 * stores x, y and plane and gives 1, or 0 if none. target_kind is not used.
 */
int far AI_Pick_Square_Spell_Target(int target_kind, int *out_x, int *out_y, int *out_plane, int spell, int owner)
{
    int unused_kind;

    if (spell == 0x12)  /* Transmute */
        return AI_Find_Transmute_Square(owner, out_x, out_y, out_plane);
    else if (spell == 0x0F)  /* Change Terrain */
        return AI_Find_Change_Terrain_Square(owner, out_x, out_y, out_plane);
    else if (spell == 0x19 || spell == 0x6B || spell == 0xBB || spell == 0x44)  /* Ice Storm, Fire Storm, Black Wind, Stasis */
        return AI_Pick_Enemy_Group_Square(owner, out_x, out_y, out_plane);
    else if (spell == 0x2B)  /* Floating Island */
        return AI_Pick_Floating_Island_Square(owner, out_x, out_y, out_plane);
    else if (spell == 0x37)  /* Enchant Road */
        return AI_Pick_Enchant_Road_Square(owner, out_x, out_y, out_plane);
    else if (spell == 0x34 || spell == 0xCC)  /* Disenchant True, Disenchant Area */
        return AI_Pick_Disenchant_Square(owner, out_x, out_y, out_plane);
    else if (spell == 0x55 || spell == 0x62)  /* Corruption, Raise Volcano */
        return AI_Pick_Enemy_Land_Square(owner, out_x, out_y, out_plane, spell);
    else if (spell == 0x84)  /* Plane Shift */
        return AI_Pick_Plane_Shift_Square(owner, out_x, out_y, out_plane);
    else if (spell == 0x13)  /* Nature's Cures */
        return AI_Pick_Natures_Cures_Square(owner, out_x, out_y, out_plane);
    else
        AI_Quit_Spell_Not_Found(spell);
    unused_kind = target_kind;  /* an unused local the code stores target_kind in, kept for the bytes */
}
/* The computer wizard's Ice Storm, Fire Storm, Black Wind or Stasis target: stores the square of the
   strongest enemy group within 2 squares of one of owner's cities (3 with City Walls, 5 with an
   Oracle) or units, and returns 1; else 0. */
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
                /* BUG: city_list[i], the city with the enemy group's own index, not city j, and below
                   unit_list[i], not unit j: the computer measures the distance from the wrong city or
                   unit (from past the last city once i reaches city_count), so it targets groups
                   far from its cities and units and passes over ones near them. Fixed in CP 1.60
                   (W468FIX). */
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
/*
 * The computer wizard's Floating Island target: picks one of owner's cities at random (up to 200
 * tries), then looks along the four straight lines from it, 0 to 9 squares out, for a square that
 * takes a Floating Island; stores that square and returns 1, else 0.
 */
int far AI_Pick_Floating_Island_Square(int owner, int *out_x, int *out_y, int *out_plane)
{
    int x;
    int y;
    int negative;  /* 1 to look at x - r, then y - r; 0 at x + r, then y + r */
    int plane;
    int on_y;      /* 0 to look along x, 1 along y */
    int found_x;
    int found_y;
    int unused_owner;
    int tries;
    int city;
    register int r;
    register int found;

    unused_owner = owner;
    found = 0;
    for (tries = 0; tries < 200 && found == 0; tries++) {
        city = Roll_Die(city_count) - 1;
        if (city_list[city].owner == owner) {
            found = 1;
            plane = city_list[city].plane;
            x = city_list[city].x;
            y = city_list[city].y;
        }
    }
    if (found == 0)
        return 0;
    r = 0;
    negative = 1;
    on_y = 0;
    found = 0;
    /* BUG: x +- r is not wrapped round the map and y +- r is not kept within it, so from a city
       near the map's edge the test reads squares of another row or plane and may place the
       island off the map (x below 0 or above 59, y outside 0-39). */
    while (found == 0 && r < 10) {
        if (negative == 0) {
            if (on_y == 0) {
                if (Square_Takes_Floating_Island(x + r, y, plane) == 1) {
                    found = 1;
                    found_x = x + r;
                    found_y = y;
                }
                on_y = 1;
            } else {
                if (Square_Takes_Floating_Island(x, y + r, plane) == 1) {
                    found = 1;
                    found_x = x;
                    found_y = y + r;
                }
                on_y = 0;
                negative = 1;
            }
        } else {
            if (on_y == 0) {
                if (Square_Takes_Floating_Island(x - r, y, plane) == 1) {
                    found = 1;
                    found_x = x - r;
                    found_y = y;
                }
                on_y = 1;
            } else {
                if (Square_Takes_Floating_Island(x, y - r, plane) == 1) {
                    found = 1;
                    found_x = x;
                    found_y = y - r;
                }
                on_y = 0;
                r++;
                negative = 0;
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
/* The computer wizard's Enchant Road target: of the cities its units stand in, the one with the
   strongest garrison (ai_city_own_strength) that has a road but no enchanted road; stores its square
   and returns 1, else 0. owner is copied but unused. */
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
                    /* BUG: tests the city's own square each time, not the square dx, dy from it, so
                       the roads around the city count for nothing: a city whose own road is enchanted
                       is never chosen, however many plain roads lie around it. */
                    if (square_flags[city_list[i].plane][city_list[i].y][city_list[i].x] & SQUARE_ROAD) {
                        has_road = 1;
                        if (square_flags[city_list[i].plane][city_list[i].y][city_list[i].x] & SQUARE_ENCHANTED_ROAD)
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
/*
 * The computer wizard's Disenchant True or Disenchant Area target: one time in 2 a human player's
 * (wizard 0's) city with Flying Fortress, else owner's most powerful warped node, else owner's most
 * valuable city under Chaos Rift, Evil Presence, Cursed Lands or Famine, else the costliest enchanted
 * unit of the human player on the landmass of owner's fortress. Stores its square and returns 1; else 0.
 */
int far AI_Pick_Disenchant_Square(int owner, int *out_x, int *out_y, int *out_plane)
{
    int max;
    int best_node;
    int best_city;
    int best_unit;
    int landmass;
    register int i;

    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == 0 && city_list[i].city_spells[0x4B - 0x43] != 0 && Roll_Die(2) == 1) {  /* Flying Fortress */
            *out_x = city_list[i].x;
            *out_y = city_list[i].y;
            *out_plane = city_list[i].plane;
            return 1;
        }
    best_node = -1;
    max = 0;
    for (i = 0; i < 30; i++)
        if (magic_nodes[i].owner == owner && (magic_nodes[i].flags & NODE_WARPED) > 0 && magic_nodes[i].power > max) {
            best_node = i;
            max = magic_nodes[i].power;
        }
    if (best_node != -1) {
        *out_x = magic_nodes[best_node].x;
        *out_y = magic_nodes[best_node].y;
        *out_plane = magic_nodes[best_node].plane;
        return 1;
    }
    best_city = -1;
    max = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == owner
            && (city_list[i].city_spells[0x47 - 0x43] != 0 || city_list[i].city_spells[0x4A - 0x43] != 0     /* Cursed Lands, Famine */
                || city_list[i].city_spells[0x44 - 0x43] != 0 || city_list[i].city_spells[0x46 - 0x43] != 0)  /* Chaos Rift, Evil Presence */
            && ai_city_own_value[i] > max) {
            best_city = i;
            max = ai_city_own_value[i];
        }
    if (best_city != -1) {
        *out_x = city_list[best_city].x;
        *out_y = city_list[best_city].y;
        *out_plane = city_list[best_city].plane;
        return 1;
    }
    landmass = square_landmass[wizard_fortresses[owner].plane][wizard_fortresses[owner].y][wizard_fortresses[owner].x];
    best_unit = -1;
    max = 0;
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].owner != 0)
            continue;
        if (unit_list[i].enchantments == 0)
            continue;
        if (square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == landmass
            && unit_types[unit_list[i].unit_type].cost > max) {
            best_unit = i;
            max = unit_types[unit_list[i].unit_type].cost;
        }
    }
    if (best_unit != -1) {
        /* BUG: reads unit_list at best_city, which is -1 here, not at best_unit, so the square
           comes from the bytes before the first unit and the Disenchant is cast at a square
           that has nothing to do with the unit chosen. */
        *out_x = unit_list[best_city].x;
        *out_y = unit_list[best_city].y;
        *out_plane = unit_list[best_city].plane;
        return 1;
    }
    return 0;
}

/*
 * The computer wizard's Corruption or Raise Volcano target (spell): of the enemy cities owner knows
 * of, the most valuable one with a land square within 2 (not a corner of the 5x5) that is no volcano
 * and has no corruption, nor for Raise Volcano a mountain, hills, river or node, found in 25 random
 * tries; stores that square and returns 1, else 0.
 * Changed in CP 1.60 (W286AI): the computer makes 100 tries, not 25, to find a square.
 * Changed in CP 1.60 (W441AI, W472FIX): the computer favours squares with a mineral (+100), takes
 * the best of all its tries, and passes over cities of no enemy value.
 * Changed in CP 1.60 (W527AI): for Raise Volcano and Corruption the computer picks the enemy square
 * with the most food, and no longer passes over squares by the volcano test.
 */
int far AI_Pick_Enemy_Land_Square(int owner, int *out_x, int *out_y, int *out_plane, int spell)
{
    int max_value;
    int best_city;
    int dx;
    int dy;
    int square_found;
    int tries;
    int best_x;
    int best_y;
    int y;
    int unused_best_plane;  /* set but never read; see the BUG below */
    int plane;
    int corner;
    register int i;
    register int x;

    best_city = -1;
    max_value = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == owner)
            continue;
        if (city_list[i].owner == 5)  /* neutral */
            continue;
        if (ai_city_enemy_value[i] <= max_value)
            continue;
        if (Far_Test_Bit(owner, &city_list[i].known_to_wizards) == 0)
            continue;
        plane = city_list[i].plane;
        for (tries = 0, square_found = 0; tries < 25 && square_found == 0; tries++) {
            dx = Roll_Die(5) - 3;
            dy = Roll_Die(5) - 3;
            if ((dx == -2 && (dy == -2 || dy == 2)) || (dx == 2 && (dy == -2 || dy == 2)))
                corner = 1;
            else
                corner = 0;
            x = dx + city_list[i].x;
            y = dy + city_list[i].y;
            if (corner == 0 && x > 0 && x < 60 && y > 0 && y < 40
                && Square_Is_Land(x, y, plane) == 1 && Square_Is_Volcano(x, y, plane) == 0
                && Square_Has_Corruption(x, y, plane) == 0
                && (spell == 0x55  /* Corruption */
                    || (Square_Is_Mountain(x, y, plane) == 0 && Square_Is_Hills(x, y, plane) == 0
                        && Square_Is_River(x, y, plane) == 0 && Square_Is_Node(x, y, plane) == 0))) {
                best_city = i;
                max_value = ai_city_enemy_value[i];
                best_x = x;
                best_y = y;
                unused_best_plane = plane;
                square_found = 1;
            }
        }
    }
    if (best_city != -1) {
        *out_x = best_x;
        *out_y = best_y;
        /* BUG: plane, not best_plane: the plane of the last city tried, so when a later, more
           valuable city on the other plane gave no square, the spell lands on the other plane.
           Fixed in CP 1.60 (W441AI). */
        *out_plane = plane;
        return 1;
    }
    return 0;
}
/*
 * Never called: as AI_Pick_Enemy_Land_Square does for Raise Volcano, but allowing rivers. Stores a land square near
 * the most valuable enemy city owner knows of that is no volcano, mountain, hills or node and has no
 * corruption, and returns 1; else 0.
 */
int far Unused_AI_Pick_Enemy_Flat_Square(int owner, int *out_x, int *out_y, int *out_plane)
{
    int max_value;
    int best_city;
    int dx;
    int dy;
    int square_found;
    int tries;
    int best_x;
    int best_y;
    int y;
    int unused_best_plane;  /* set but never read; see the LATENT BUG below */
    int plane;
    int corner;
    register int i;
    register int x;

    best_city = -1;
    max_value = 0;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == owner)
            continue;
        if (city_list[i].owner == 5)  /* neutral */
            continue;
        if (Far_Test_Bit(owner, &city_list[i].known_to_wizards) == 0)
            continue;
        if (ai_city_enemy_value[i] <= max_value)
            continue;
        plane = city_list[i].plane;
        for (tries = 0, square_found = 0; tries < 25 && square_found == 0; tries++) {
            dx = Roll_Die(5) - 3;
            dy = Roll_Die(5) - 3;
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
                best_city = i;
                max_value = ai_city_enemy_value[i];
                best_x = x;
                best_y = y;
                unused_best_plane = plane;
                square_found = 1;
            }
        }
    }
    if (best_city != -1) {
        *out_x = best_x;
        *out_y = best_y;
        /* LATENT BUG: plane, not best_plane, as in AI_Pick_Enemy_Land_Square; a caller would get the plane of the
           last city tried, not of the square found. */
        *out_plane = plane;
        return 1;
    }
    return 0;
}

/* The computer wizard's Plane Shift target: of its groups (ai_own_groups) on Arcanus with a unit
   that can Create Outpost and not on the x, y of a city on either plane, stores the square of the
   strongest whose Myrror square takes it (sailable for a group with a transport, else land) and
   returns 1; else 0. The first parameter, the owner, is the loop index, overwritten before use, as
   the code does. */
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
        if ((ai_own_groups[i].flags & AI_GROUP_CREATE_OUTPOST) == 0)
            strength = 0;
        for (city = 0; city < city_count; city++)
            if (ai_own_groups[i].x == city_list[city].x && ai_own_groups[i].y == city_list[city].y)
                strength = 0;
        if (ai_own_groups[i].plane != 0)
            continue;
        if (strength <= best_strength)
            continue;
        if (ai_own_groups[i].flags & AI_GROUP_TRANSPORT) {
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
/*
 * The computer player's target wizard for Drain Power, Subversion, Cruel Unminding or Spell Blast:
 * one of the wizards it is hostile to (the first in its list one time in 2), stored in *wizard.
 * Returns 1 if that wizard is casting a spell whose mana so far, what Spell Blast costs, leaves
 * player 50 mana; else 0.
 */
int far AI_Pick_Wizard_Spell_Target(int *wizard, int spell, int player)
{
    if (ai_num_hostile_wizards == 0)
        return 0;
    if (spell == 0xAB || spell == 0xB1 || spell == 0xBF || spell == 0x3A) {  /* Drain Power, Subversion, Cruel Unminding, Spell Blast */
        *wizard = Roll_Die(2) == 1 ? ai_hostile_wizards[0] : ai_hostile_wizards[Roll_Die(ai_num_hostile_wizards) - 1];
        /* BUG: Spell Blast's test, made for all four spells: Drain Power, Subversion and Cruel
           Unminding, which need no spell to blast, find no target unless the wizard is casting an
           overland spell that player could pay to blast. Fixed in CP 1.60 (W239FIX). */
        if (wizard_records[*wizard].casting_spell == 0)
            return 0;
        if (spell_data[wizard_records[*wizard].casting_spell].cost - wizard_records[*wizard].casting_cost_left > wizard_records[player].mana - 50)
            return 0;
        return 1;
    } else
        AI_Quit_Spell_Not_Found(spell);
}
/* The computer player's Spell Ward target, with its arguments in the order of the other spell
   target pickers: as AI_Pick_Spell_Ward_City, the city in *city and the ward's realm in *realm. */
int far AI_Pick_Spell_Ward_Target(int *city, int *realm, int player)
{
    return AI_Pick_Spell_Ward_City(player, city, realm);
}
/* Whether owner has more cities on Myrror than the human player (wizard 0): 1 if so, else 0. */
int far More_Myrror_Cities_Than_Human(int owner)
{
    int i;
    int own_myrror;
    int own_arcanus;
    int human_arcanus;
    int human_myrror;

    own_arcanus = 0;
    own_myrror = 0;
    /* BUG: human_arcanus and human_myrror are never set to 0, so the human's cities are counted on top
       of whatever the stack held: whether a computer wizard weighs Planar Seal goes by that, not by
       the cities on Myrror. */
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
/* Whether square x, y of plane takes a Floating Island: 1 for ocean and shore tiles (square_terrain
   mod 762, as Square_Is_Ocean_Or_Shore), save tiles 18 and 197-200; else 0. */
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

/*
 * The computer wizard's Summoning Circle target: with the circle away from owner's fortress city,
 * that city; else the most populous of owner's other cities on the landmass where others' cities
 * (neutral ones too) most outnumber its own. Sets the turns until it thinks of moving the circle again
 * (summoning_circle_countdown: 2-100 for the fortress city, 21-50 for another), stores the city in
 * *city and returns 1; returns 0 if owner has no fortress city or no such other city.
 * Changed in CP 1.60 (IW147): the computer moves its summoning circle after 2d15 turns, not 2d50,
 * away from its fortress and after 10 + d12, not 20 + d30, at it.
 */
int far AI_Pick_Summoning_Circle_City(int owner, int *city)
{
    int best_city;
    int best;           /* the best score, then the best population */
    int best_landmass;
    int j;
    int fortress_city;
    int circle_city;
    int landmass;
    int other_cities;
    int own_cities;
    int best_plane;
    int plane;
    int score;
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
    if (fortress_city == -1)
        return 0;
    if (circle_city == -1 || fortress_city != circle_city) {
        summoning_circle_countdown[owner] = Roll_Die(50) + Roll_Die(50);
        *city = fortress_city;
        return 1;
    } else {  /* the else, though the branch above returns, is needed for the bytes */
        summoning_circle_countdown[owner] = Roll_Die(30) + 20;
        best = -100;
        best_landmass = -1;
        best_plane = 0;
        for (i = 0; i < city_count; i++) {
            if (city_list[i].owner != owner)
                continue;
            other_cities = 0;
            own_cities = 0;
            plane = city_list[i].plane;
            landmass = square_landmass[plane][city_list[i].y][city_list[i].x];
            if (landmass == best_landmass)
                continue;
            for (j = 0; j < city_count; j++) {
                if (city_list[j].plane == plane
                    && square_landmass[plane][city_list[j].y][city_list[j].x] == landmass) {
                    if (city_list[j].owner == owner)
                        own_cities++;
                    else
                        other_cities++;
                }
            }
            score = other_cities - own_cities;
            if (score > best) {
                best = score;
                best_landmass = landmass;
                best_plane = plane;
            }
        }
        if (best_landmass == -1)
            return 0;
        best_city = -1;
        best = 0;
        for (i = 0; i < city_count; i++) {
            if (i == fortress_city)
                continue;
            if (square_landmass[city_list[i].plane][city_list[i].y][city_list[i].x] == best_landmass
                && city_list[i].plane == best_plane && city_list[i].owner == owner
                && city_list[i].population > best) {
                best = city_list[i].population;
                best_city = i;
            }
        }
        if (best_city == -1)
            return 0;
        *city = best_city;
        return 1;
    }
}

/* Whether owner's Summoning Circle stands in its fortress city: 1 if so, else 0 (0 too if either
   square has no city). */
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















/*
 * The computer wizards' overland magic: what they research, what they cast next, the target of each
 * spell, and the Enchantments they give up.
 */
#include "GLOBALS.H"
int ai_spell_weights[NUM_AI_PICKS]; /* chance weight of each candidate spell, by its slot in the picking routine */
int ai_needs_melder; /* 1 if a node on the summoning circle's plane is not the AI's and it has no Meld With
                        Node unit there, else 0 */

/*
 * A computer wizard picks the spell to research among its research_spells, by chance, the cheaper to
 * research the likelier, favoring AI groups it knows no spell of. Returns 0 with no candidates.
 * Changed in CP 1.60 (IW141): each spell's weight is divided by its research priority from CP's
 * spell data (/2 + 2), Flight, Dispel Magic True, Invulnerability, Incarnation, Summon Hero and
 * Enchant Item are favored (weight /5) in place of Consecration and Spell Ward (/2), Disenchant
 * Area /3 and Disenchant True /7, Summon Champion replaces Summon Hero, a known spell group counts
 * 4 times, long research is penalized less (x2, not x5), and the scale becomes 81 - weight x 80 /
 * highest.
 * Changed in CP 1.60 (W166DIPL): a spell's value counts half in the computer wizards' choice of
 * research.
 * Changed in CP 1.60 (W228AI): the spell group of Invulnerability is also favored, and a
 * Militarist favors the group of Flame Strike, Holy Word and Call Chaos in place of Spell Lock's.
 */
int far AI_Pick_Research_Spell(int player)
{
    int *candidates;    /* research_spells: spell numbers, the first num_candidates of them filled */
    int *unused_spell_books;
    int pick;
    int adjusted_cost;
    int num_candidates;
    int bonus;
    int slot;
    int research;
    int mana;
    int skill;
    int ai_group;
    long unused_total_weight;
    long max_weight;
    unsigned research_costs[NUM_RESEARCH_CHOICES];
    long weights[NUM_RESEARCH_CHOICES];    /* first the cost-based weight, lower is better; then turned to a chance */
    int known_groups[NUM_SPELL_GROUPS];  /* by AI group: 1 if the wizard knows a spell of it */
    int i;

    candidates = wizard_records[player].research_spells;
    unused_spell_books = wizard_records[player].spell_books;
    num_candidates = 0;
    for (i = 0; i < NUM_RESEARCH_CHOICES; i++)
        if (candidates[i] != SPELL_NONE)
            num_candidates++;
    if (num_candidates == 0) {
        wizard_records[player].researching_spell = SPELL_NONE;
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
        if (candidates[i] == SPELL_SPELL_OF_MASTERY)
            research_costs[i] = wizard_records[player].spell_of_mastery_research;
        else
            research_costs[i] = spell_data[candidates[i]].research_cost;
        /* BUG: the computer wizards weigh their research choices on the wrong costs: every
           candidate gets the research bonus of a Nature spell, not its own realm's or Conjurer's.
           Spell_Research_Bonus is passed the spell's realm (0..5) where it takes a spell number,
           and spells 0..5 are Nature's. Fixed in CP 1.60 (W651FIX). */
        bonus = Spell_Research_Bonus(player, spell_data[candidates[i]].realm);
        research_costs[i] = research_costs[i] * 100L / (bonus + 100L);
    }
    for (i = 0; i <= SPELL_GROUP_SPELL_OF_MASTERY; i++)
        known_groups[i] = 0;
    for (i = 0; i < NUM_REALMS; i++)
        for (slot = 0; slot < SPELLS_PER_REALM; slot++)
            if (wizard_records[player].spell_status[i][slot] == SPELL_STATUS_KNOWN)
                known_groups[spell_data[i * SPELLS_PER_REALM + slot + 1].ai_group] = 1;
    max_weight = 0;
    for (i = 0; i < num_candidates; i++) {
        ai_group = spell_data[candidates[i]].ai_group;
        weights[i] = research_costs[i];
        adjusted_cost = weights[i];
        if (known_groups[ai_group] == 1) {
            weights[i] <<= 2;
        } else {
            if (known_groups[ai_group] == 0 && (ai_group == SPELL_GROUP_COMBAT_SUMMONING_1
                || ai_group == SPELL_GROUP_COMBAT_SUMMONING_2 || ai_group == SPELL_GROUP_COMBAT_SUMMONING_3
                || ai_group == SPELL_GROUP_COMBAT_SUMMONING_4))
                weights[i] /= 10;
            if (known_groups[ai_group] == 0
                && (ai_group == SPELL_GROUP_COMBAT_ATTACK_1 || ai_group == SPELL_GROUP_COMBAT_ATTACK_2
                    || ai_group == SPELL_GROUP_COMBAT_ATTACK_3 || ai_group == SPELL_GROUP_COMBAT_ATTACK_4
                    || ai_group == SPELL_GROUP_COMBAT_ENCHANTMENT_1 || ai_group == SPELL_GROUP_COMBAT_ENCHANTMENT_2
                    || ai_group == SPELL_GROUP_COMBAT_ENCHANTMENT_3 || ai_group == SPELL_GROUP_COMBAT_ENCHANTMENT_4
                    || ai_group == SPELL_GROUP_COMBAT_SPECIAL_1 || ai_group == SPELL_GROUP_COMBAT_SPECIAL_2
                    || ai_group == SPELL_GROUP_COMBAT_SPECIAL_3 || ai_group == SPELL_GROUP_COMBAT_SPECIAL_4
                    || ai_group == SPELL_GROUP_COMBAT_SUMMONING_1 || ai_group == SPELL_GROUP_COMBAT_SUMMONING_2
                    || ai_group == SPELL_GROUP_COMBAT_SUMMONING_3 || ai_group == SPELL_GROUP_COMBAT_SUMMONING_4))
                weights[i] /= 5;
        }
        if (wizard_records[player].objective == OBJECTIVE_MILITARIST
            && (ai_group == SPELL_GROUP_COMBAT_SUMMONING_1 || ai_group == SPELL_GROUP_COMBAT_SUMMONING_2
            || ai_group == SPELL_GROUP_COMBAT_SUMMONING_3 || ai_group == SPELL_GROUP_COMBAT_SUMMONING_4))
            weights[i] /= 2;
        if (known_groups[ai_group] == 0 && ai_group == SPELL_GROUP_COMBAT_SUMMONING_1)
            weights[i] /= 10;
        if (known_groups[ai_group] == 0 && ai_group == SPELL_GROUP_COMBAT_SUMMONING_2)
            weights[i] /= 7;
        if (known_groups[ai_group] == 0 && ai_group == SPELL_GROUP_COMBAT_SUMMONING_3)
            weights[i] /= 5;
        if (known_groups[ai_group] == 0 && ai_group == SPELL_GROUP_COMBAT_SUMMONING_4)
            weights[i] /= 3;
        /* Consecration while the human player's main realm is Death or Chaos; Spell Ward always */
        if (((wizard_records[PLAYER_HUMAN].primary_realm == REALM_DEATH
            || wizard_records[PLAYER_HUMAN].primary_realm == REALM_CHAOS) && candidates[i] == SPELL_CONSECRATION)
            || candidates[i] == SPELL_SPELL_WARD)
            weights[i] /= 2;
        if (candidates[i] == SPELL_DISENCHANT_AREA)
            weights[i] /= 2;
        if (candidates[i] == SPELL_DISJUNCTION)
            weights[i] /= 2;
        if (candidates[i] == SPELL_DISENCHANT_TRUE)
            weights[i] /= 5;
        if (candidates[i] == SPELL_DISJUNCTION_TRUE)
            weights[i] /= 5;
        if (candidates[i] == SPELL_SUMMON_HERO)
            weights[i] /= 5;
        if (candidates[i] == SPELL_SUMMONING_CIRCLE)
            weights[i] <<= 1;
        if (known_groups[spell_data[candidates[i]].ai_group] == 1)
            weights[i] *= 3;
        if (research_costs[i] / 20 > research)  /* over 20 turns of research */
            weights[i] *= 2;
        if (research_costs[i] / 50 > research)
            weights[i] *= 5;
        if (weights[i] < 1 && adjusted_cost > 0)
            weights[i] = 1;
        if (spell_data[candidates[i]].ai_group == SPELL_GROUP_NONE)
            weights[i] = 0;
        if (weights[i] > max_weight)
            max_weight = weights[i];
    }
    unused_total_weight = 0;
    for (i = 0; i < num_candidates; i++) {
        if (weights[i] != 0) {
            weights[i] = 52 - weights[i] * 50 / max_weight;  /* 2 for the heaviest .. 52 */
            if (weights[i] < 0)
                weights[i] = 1;
        }
        unused_total_weight += weights[i];
    }
    pick = Pick_By_Long_Weight(weights, num_candidates);
    wizard_records[player].researching_spell = candidates[pick];
    /* no return value here: the caller ignores it */
}

/*
 * A computer wizard picks the overland spell to cast next: the kind by chance (AI_Pick_Spell_Kind), then
 * the spell of that kind; it casts nothing when a fiftieth of the cost exceeds a tenth of its mana plus its
 * mana income.
 * Changed in CP 1.60 (IW142): the computer casts nothing when the spell's cost / 50 + 2 exceeds its
 * mana / 20 plus its mana income (was cost / 50 above mana / 10 plus income), but always casts
 * Spell of Mastery.
 */
void far AI_Pick_Overland_Spell(int player)
{
    int kind;
    int slot;           /* never set: Start_Casting_Overland_Spell uses it only for the human player */
    int affordable;
    char *unused_spell_status;
    int gold;
    int food;
    int mana;
    int spell;

    unused_spell_status = wizard_records[player].spell_status[0] - 1;
    AI_List_Known_Spells(player);
    kind = AI_Pick_Spell_Kind(player);
    switch (kind) {
    case AI_SPELL_KIND_NONE:
        spell = SPELL_NONE;
        break;
    case AI_SPELL_KIND_SUMMONING:
        spell = AI_Pick_Summoning_Spell(player);
        break;
    case AI_SPELL_KIND_UNIT:
        spell = AI_Pick_Unit_Spell(player);
        break;
    case AI_SPELL_KIND_CITY:
        spell = AI_Pick_City_Spell(player);
        break;
    case AI_SPELL_KIND_DISENCHANT:
        spell = AI_Pick_Disenchant(player);
        break;
    case AI_SPELL_KIND_DISJUNCTION:
        spell = AI_Pick_Disjunction(player);
        break;
    case AI_SPELL_KIND_SUMMONING_CIRCLE:
        spell = SPELL_SUMMONING_CIRCLE;
        break;
    case AI_SPELL_KIND_HOSTILE:
        spell = AI_Pick_Hostile_Spell(player);
        break;
    case AI_SPELL_KIND_OPPOSING_ENCHANTMENT:
        spell = AI_Pick_Opposing_Enchantment(player);
        break;
    case AI_SPELL_KIND_ENCHANTMENT:
        spell = AI_Pick_Enchantment(player);
        break;
    case AI_SPELL_KIND_SPELL_OF_MASTERY:
        spell = SPELL_SPELL_OF_MASTERY;
        break;
    }
    Wizard_Net_Income(player, &gold, &food, &mana);
    affordable = wizard_records[player].mana / 10 + mana;
    if (spell_data[spell].cost / 50 > affordable)
        spell = SPELL_NONE;
    Start_Casting_Overland_Spell(player, spell, slot);
}

/*
 * A computer wizard picks by weighted chance the kind of overland spell to cast this turn, as AI_Pick_Overland_Spell
 * goes on; returns an AI_SPELL_KIND_ constant.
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
    int unused_circle_landmass;
    int circle_plane;
    int unused_circle_city;
    int has_melder;
    int fortress_landmass;
    int num_cities;
    long unused_own_strength;
    long unused_enemy_strength;
    char *spell_status;   /* by spell number */
    int hostile_weights[NUM_PLAYERS];  /* by place in ai_hostile_wizards */
    int kind_weights[12];
    int i;

    spell_status = wizard_records[player].spell_status[0] - 1;
    for (i = 0; i <= NUM_AI_SPELL_KINDS - 1; i++)
        kind_weights[i] = 0;
    if (game_turn < 50)
        kind_weights[AI_SPELL_KIND_NONE] = 50 - game_turn;  /* overwritten with 1 at the end */
    circle_plane = wizard_records[player].summoning_circle_plane;
    unused_circle_landmass = square_landmass[circle_plane][wizard_records[player].summoning_circle_y]
        [wizard_records[player].summoning_circle_x];
    unused_circle_city = 0;
    for (i = 0; i < city_count; i++)
        if (city_list[i].x == wizard_records[player].summoning_circle_x
            && city_list[i].y == wizard_records[player].summoning_circle_y
            && city_list[i].plane == wizard_records[player].summoning_circle_plane)
            unused_circle_city = i;
    /* summoning: more for each hero short of six, more with no Meld With Node unit on the
       summoning circle's plane while a node there is not the wizard's, more for a Conjurer or
       Channeler, and five times as much with the Summoning Circle away from the fortress */
    kind_weights[AI_SPELL_KIND_SUMMONING] = 100;
    kind_weights[AI_SPELL_KIND_SUMMONING] += (6 - Count_Wizard_Heroes(player)) * 10;
    if (wizard_records[player].ai_mode == AI_MODE_LOW_UPKEEP)
        kind_weights[AI_SPELL_KIND_SUMMONING] += 30;
    has_melder = 0;
    ai_needs_melder = 0;
    for (i = 0; i < unit_count; i++)
        if (unit_list[i].owner == player && unit_list[i].plane == circle_plane
            && (unit_types[unit_list[i].unit_type].abilities & ABILITY_MELD_WITH_NODE))
            has_melder = 1;
    if (has_melder == 0) {
        for (i = 0; i < NUM_NODES && ai_needs_melder == 0; i++)
            if (magic_nodes[i].plane == circle_plane && magic_nodes[i].owner != player)
                ai_needs_melder = 1;
        if (ai_needs_melder == 1)
            kind_weights[AI_SPELL_KIND_SUMMONING] += 30;
    }
    unused_own_strength = 0;
    for (i = 0; i < ai_num_own_groups; i++)
        unused_own_strength += ai_own_groups[i].strength;
    unused_enemy_strength = 0;
    for (i = 0; i < ai_num_enemy_groups; i++)
        unused_enemy_strength += enemy_groups[i].strength;
    if (wizard_records[player].conjurer != 0 || wizard_records[player].channeler != 0)
        kind_weights[AI_SPELL_KIND_SUMMONING] = kind_weights[AI_SPELL_KIND_SUMMONING] * 3 / 2;
    if (Summoning_Circle_At_Fortress(player) == 0)
        kind_weights[AI_SPELL_KIND_SUMMONING] *= 5;
    /* Disenchant: curses on the wizard's own cities, its warped nodes, the human player's Flying
       Fortresses and enchanted units on the landmass of the wizard's fortress */
    if (spell_status[SPELL_DISENCHANT_AREA] == SPELL_STATUS_KNOWN
        || spell_status[SPELL_DISENCHANT_TRUE] == SPELL_STATUS_KNOWN) {
        for (i = 0; i < city_count; i++) {
            if (city_list[i].owner == player) {
                if (city_list[i].city_spells[CITY_SPELL_CHAOS_RIFT])
                    kind_weights[AI_SPELL_KIND_DISENCHANT] += 40;
                if (city_list[i].city_spells[CITY_SPELL_EVIL_PRESENCE])
                    kind_weights[AI_SPELL_KIND_DISENCHANT] += 40;
                if (city_list[i].city_spells[CITY_SPELL_CURSED_LANDS])
                    kind_weights[AI_SPELL_KIND_DISENCHANT] += 40;
                if (city_list[i].city_spells[CITY_SPELL_PESTILENCE])
                    kind_weights[AI_SPELL_KIND_DISENCHANT] += 40;
                if (city_list[i].city_spells[CITY_SPELL_FAMINE])
                    kind_weights[AI_SPELL_KIND_DISENCHANT] += 40;
            }
            if (city_list[i].owner == PLAYER_HUMAN && city_list[i].city_spells[CITY_SPELL_FLYING_FORTRESS])
                kind_weights[AI_SPELL_KIND_DISENCHANT] += 300;
        }
        for (i = 0; i < NUM_NODES; i++)
            if (magic_nodes[i].owner == player && (magic_nodes[i].flags & NODE_WARPED) > 0)
                kind_weights[AI_SPELL_KIND_DISENCHANT] += 100;
        fortress_landmass = square_landmass[wizard_fortresses[player].plane][wizard_fortresses[player].y]
            [wizard_fortresses[player].x];
        for (i = 0; i < unit_count; i++)
            if (unit_list[i].owner == PLAYER_HUMAN && unit_list[i].enchantments != 0
                && square_landmass[unit_list[i].plane][unit_list[i].y][unit_list[i].x] == fortress_landmass)
                kind_weights[AI_SPELL_KIND_DISENCHANT] += 5;
    }
    /* Disjunction: the other wizards' enchantments */
    if (spell_status[SPELL_DISJUNCTION] == SPELL_STATUS_KNOWN
        || spell_status[SPELL_DISJUNCTION_TRUE] == SPELL_STATUS_KNOWN) {
        for (i = 0; i < num_players; i++) {
            if (i == player)
                continue;
            /* BUG: the computer wizards rarely see another wizard's Evil Omens, Nature's Wrath,
               Chaos Surge, Tranquility or Life Force as worth a Disjunction, even when it hurts them.
               These are weighed by the realms of i, the wizard who cast them, not of player, as
               Eternal Night is. */
            if (wizard_records[player].primary_realm != REALM_DEATH
                && wizard_records[i].enchantments[GLOBAL_ETERNAL_NIGHT])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 100;
            if (wizard_records[i].enchantments[GLOBAL_EVIL_OMENS]
                && (wizard_records[i].primary_realm == REALM_LIFE
                || wizard_records[i].primary_realm == REALM_NATURE))
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 300;
            if (wizard_records[i].enchantments[GLOBAL_EVIL_OMENS]
                && (wizard_records[i].secondary_realm == REALM_LIFE
                || wizard_records[i].secondary_realm == REALM_NATURE))
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 150;
            if (wizard_records[i].enchantments[GLOBAL_ZOMBIE_MASTERY])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 100;
            if (wizard_records[i].enchantments[GLOBAL_AURA_OF_MAJESTY])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 25;
            if (wizard_records[i].enchantments[GLOBAL_WIND_MASTERY])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 25;
            if (wizard_records[i].enchantments[GLOBAL_SUPPRESS_MAGIC])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 2000;
            /* BUG: another wizard's Aura of Majesty counts twice toward a Disjunction, and Time Stop
               and Nature Awareness not at all. enchantments[GLOBAL_AURA_OF_MAJESTY] is tested again where
               Time Stop or Nature Awareness was surely meant. */
            if (wizard_records[i].enchantments[GLOBAL_AURA_OF_MAJESTY])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 25;
            if (wizard_records[i].enchantments[GLOBAL_NATURES_WRATH]
                && (wizard_records[i].primary_realm == REALM_DEATH
                || wizard_records[i].primary_realm == REALM_CHAOS))
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 400;
            if (wizard_records[i].enchantments[GLOBAL_NATURES_WRATH]
                && (wizard_records[i].secondary_realm == REALM_DEATH
                || wizard_records[i].secondary_realm == REALM_CHAOS))
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 200;
            if (wizard_records[i].enchantments[GLOBAL_HERB_MASTERY])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 50;
            if (wizard_records[i].enchantments[GLOBAL_CHAOS_SURGE]
                && wizard_records[i].primary_realm != REALM_CHAOS
                && wizard_records[i].secondary_realm != REALM_CHAOS)
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 100;
            if (wizard_records[i].enchantments[GLOBAL_DOOM_MASTERY])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 200;
            if (wizard_records[i].enchantments[GLOBAL_GREAT_WASTING])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 50;
            if (wizard_records[i].enchantments[GLOBAL_METEOR_STORM])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 100;
            if (wizard_records[i].enchantments[GLOBAL_ARMAGEDDON])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 200;
            if (wizard_records[i].enchantments[GLOBAL_TRANQUILITY] && wizard_records[i].primary_realm == REALM_CHAOS)
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 500;
            if (wizard_records[i].enchantments[GLOBAL_TRANQUILITY] && wizard_records[i].secondary_realm == REALM_CHAOS)
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 250;
            if (wizard_records[i].enchantments[GLOBAL_LIFE_FORCE] && wizard_records[i].primary_realm == REALM_DEATH)
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 500;
            if (wizard_records[i].enchantments[GLOBAL_LIFE_FORCE] && wizard_records[i].secondary_realm == REALM_DEATH)
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 250;
            if (wizard_records[i].enchantments[GLOBAL_CRUSADE])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 100;
            if (wizard_records[i].enchantments[GLOBAL_JUST_CAUSE])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 10;
            if (wizard_records[i].enchantments[GLOBAL_HOLY_ARMS])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 100;
            if (wizard_records[i].enchantments[GLOBAL_PLANAR_SEAL] && (i == PLAYER_HUMAN || Roll_Die(5) == 1))
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 200;
            if (wizard_records[i].enchantments[GLOBAL_PLANAR_SEAL])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 25;
            if (wizard_records[i].enchantments[GLOBAL_CHARM_OF_LIFE])
                kind_weights[AI_SPELL_KIND_DISJUNCTION] += 200;
        }
    }
    if (spell_status[SPELL_SPELL_OF_MASTERY] == SPELL_STATUS_KNOWN)
        kind_weights[AI_SPELL_KIND_SPELL_OF_MASTERY] = 500;
    /* the target wizard: the likelier the worse the relations, at war, and the human player by difficulty */
    if (ai_num_hostile_wizards > 0) {
        for (i = 0; i < NUM_PLAYERS; i++)
            hostile_weights[i] = 0;
        for (i = 0; i < ai_num_hostile_wizards; i++) {
            hostile_weights[i] = 100 - wizard_records[player].relations[ai_hostile_wizards[i]]
                                 - wizard_records[player].hidden_relations[ai_hostile_wizards[i]] * 2;
            if (hostile_weights[i] < 0)
                hostile_weights[i] = 0;
            if (wizard_records[player].treaty[ai_hostile_wizards[i]] >= TREATY_WAR)
                hostile_weights[i] += 50;
            if (ai_hostile_wizards[i] == PLAYER_HUMAN)
                hostile_weights[i] *= game_difficulty + 1;
        }
        wizard_records[player].target_wizard_idx = Pick_By_Weight(hostile_weights, ai_num_hostile_wizards);
    } else
        wizard_records[player].target_wizard_idx = -1;
    if (wizard_records[player].target_wizard_idx != -1) {
        /* BUG: a computer wizard whose Historian score at entry 83 (SPELL_GROUP_GREAT_UNSUMMONING)
           is 1 weighs casting a spell against its target wizard as though it knew one.
           wizard_records[player].historian stands among the AI groups where an
           ai_known_spell_groups entry was surely meant. Fixed in CP 1.60 (W229AI). */
        if (ai_known_spell_groups[SPELL_GROUP_CITY_CURSE_1] == 1
            || ai_known_spell_groups[SPELL_GROUP_CITY_CURSE_2] == 1
            || ai_known_spell_groups[SPELL_GROUP_CITY_CURSE_3] == 1
            || ai_known_spell_groups[SPELL_GROUP_CITY_CURSE_4] == 1
            || ai_known_spell_groups[SPELL_GROUP_WARP_NODE] == 1
            || ai_known_spell_groups[SPELL_GROUP_STASIS] == 1
            || ai_known_spell_groups[SPELL_GROUP_OVERLAND_ATTACK_1] == 1
            || ai_known_spell_groups[SPELL_GROUP_OVERLAND_ATTACK_2] == 1
            || ai_known_spell_groups[SPELL_GROUP_OVERLAND_ATTACK_3] == 1
            || ai_known_spell_groups[SPELL_GROUP_OVERLAND_ATTACK_4] == 1
            || ai_known_spell_groups[SPELL_GROUP_TIME_STOP] == 1
            || wizard_records[player].historian[SPELL_GROUP_GREAT_UNSUMMONING] == 1
            || ai_known_spell_groups[SPELL_GROUP_DEATH_WISH] == 1
            || ai_known_spell_groups[SPELL_GROUP_AGAINST_WIZARD] == 1)
            kind_weights[AI_SPELL_KIND_HOSTILE] =
                (hostile_weights[wizard_records[player].target_wizard_idx]
                    + personality_hostility_bonus[wizard_records[player].personality])
                    / 4;
    }
    if (kind_weights[AI_SPELL_KIND_HOSTILE] < 0)
        kind_weights[AI_SPELL_KIND_HOSTILE] = 0;
    /* city spells: the lesser ones weigh little until the human player has met it, the greater ones always much */
    if (ai_known_spell_groups[SPELL_GROUP_CITY_1] == 1 || ai_known_spell_groups[SPELL_GROUP_CITY_2] == 1) {
        if (wizard_records[PLAYER_HUMAN].contacted[player] == 1)
            kind_weights[AI_SPELL_KIND_CITY] = 50;
        else
            kind_weights[AI_SPELL_KIND_CITY] = 5;
    }
    if (ai_known_spell_groups[SPELL_GROUP_CITY_3] == 1 || ai_known_spell_groups[SPELL_GROUP_CITY_4] == 1
        || ai_known_spell_groups[SPELL_GROUP_CHANGE_TERRAIN] == 1
        || ai_known_spell_groups[SPELL_GROUP_CITY_WARD] == 1)
        kind_weights[AI_SPELL_KIND_CITY] = 150;
    /* unit spells: those of movement gain weight over the game, those of strength and protection lose it */
    if (ai_known_spell_groups[SPELL_GROUP_MOVEMENT_1] == 1 || ai_known_spell_groups[SPELL_GROUP_MOVEMENT_2] == 1
        || ai_known_spell_groups[SPELL_GROUP_MOVEMENT_3] == 1
        || ai_known_spell_groups[SPELL_GROUP_MOVEMENT_4] == 1) {
        if (game_turn < 50)
            kind_weights[AI_SPELL_KIND_UNIT] = 0;
        else if (game_turn < 200)
            kind_weights[AI_SPELL_KIND_UNIT] = 100;
        else
            kind_weights[AI_SPELL_KIND_UNIT] = 200;
    }
    if (ai_known_spell_groups[SPELL_GROUP_UNIT_STRENGTH_1] == 1
        || ai_known_spell_groups[SPELL_GROUP_UNIT_STRENGTH_2] == 1
        || ai_known_spell_groups[SPELL_GROUP_UNIT_STRENGTH_3] == 1
        || ai_known_spell_groups[SPELL_GROUP_UNIT_STRENGTH_4] == 1
        || ai_known_spell_groups[SPELL_GROUP_UNIT_PROTECTION_1] == 1
        || ai_known_spell_groups[SPELL_GROUP_UNIT_PROTECTION_2] == 1
        || ai_known_spell_groups[SPELL_GROUP_UNIT_PROTECTION_3] == 1
        || ai_known_spell_groups[SPELL_GROUP_UNIT_PROTECTION_4] == 1
        || ai_known_spell_groups[SPELL_GROUP_HEALING] == 1) {
        if (game_turn > 20 && game_turn < 200)
            kind_weights[AI_SPELL_KIND_UNIT] += (250 - game_turn) / 2;
        else
            kind_weights[AI_SPELL_KIND_UNIT] += 25;
    }
    /* enchantments the wizard knows and has not cast, and Spell Binding, Great Unsummoning and
       Death Wish: AI_SPELL_KIND_OPPOSING_ENCHANTMENT for those that hinder mostly the human
       player's realms, AI_SPELL_KIND_ENCHANTMENT for the rest */
    if (spell_status[SPELL_HERB_MASTERY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_HERB_MASTERY] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_NATURES_WRATH] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_NATURES_WRATH] == 0
        && (wizard_records[PLAYER_HUMAN].primary_realm == REALM_DEATH
        || wizard_records[PLAYER_HUMAN].secondary_realm == REALM_DEATH
        || wizard_records[PLAYER_HUMAN].primary_realm == REALM_CHAOS
        || wizard_records[PLAYER_HUMAN].secondary_realm == REALM_CHAOS))
        kind_weights[AI_SPELL_KIND_OPPOSING_ENCHANTMENT] += 100;
    if (spell_status[SPELL_WIND_MASTERY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_WIND_MASTERY] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 75;
    if (spell_status[SPELL_AWARENESS] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_AWARENESS] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 500;
    if (spell_status[SPELL_AURA_OF_MAJESTY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_AURA_OF_MAJESTY] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    /* BUG: knowing Suppress Magic makes a computer wizard cast Nature's Wrath, Life Force,
       Tranquility or Evil Omens, or nothing, more often, not Suppress Magic. Its weight goes to
       AI_SPELL_KIND_OPPOSING_ENCHANTMENT, and AI_Pick_Opposing_Enchantment never picks it
       (AI_Pick_Enchantment does). Fixed in CP 1.60 (W229AI). */
    if (spell_status[SPELL_SUPPRESS_MAGIC] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_SUPPRESS_MAGIC] == 0)
        kind_weights[AI_SPELL_KIND_OPPOSING_ENCHANTMENT] += 100;
    if (spell_status[SPELL_SPELL_BINDING] == SPELL_STATUS_KNOWN)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_GREAT_WASTING] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_GREAT_WASTING] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_CHAOS_SURGE] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_CHAOS_SURGE] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_DOOM_MASTERY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_DOOM_MASTERY] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_METEOR_STORM] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_METEOR_STORM] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_ARMAGEDDON] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_ARMAGEDDON] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_JUST_CAUSE] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_JUST_CAUSE] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_HOLY_ARMS] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_HOLY_ARMS] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_CHARM_OF_LIFE] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_CHARM_OF_LIFE] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_CRUSADE] == SPELL_STATUS_KNOWN && wizard_records[player].enchantments[GLOBAL_CRUSADE] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_GREAT_UNSUMMONING] == SPELL_STATUS_KNOWN)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_DEATH_WISH] == SPELL_STATUS_KNOWN)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_LIFE_FORCE] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_LIFE_FORCE] == 0
        && (wizard_records[PLAYER_HUMAN].primary_realm == REALM_DEATH
        || wizard_records[PLAYER_HUMAN].secondary_realm == REALM_DEATH))
        kind_weights[AI_SPELL_KIND_OPPOSING_ENCHANTMENT] += 100;
    if (spell_status[SPELL_TRANQUILITY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_TRANQUILITY] == 0
        && (wizard_records[PLAYER_HUMAN].primary_realm == REALM_CHAOS
        || wizard_records[PLAYER_HUMAN].secondary_realm == REALM_CHAOS))
        kind_weights[AI_SPELL_KIND_OPPOSING_ENCHANTMENT] += 100;
    if (spell_status[SPELL_ETERNAL_NIGHT] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_ETERNAL_NIGHT] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (spell_status[SPELL_EVIL_OMENS] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_EVIL_OMENS] == 0
        && (wizard_records[PLAYER_HUMAN].primary_realm == REALM_LIFE
        || wizard_records[PLAYER_HUMAN].secondary_realm == REALM_LIFE
        || wizard_records[PLAYER_HUMAN].primary_realm == REALM_NATURE
        || wizard_records[PLAYER_HUMAN].secondary_realm == REALM_NATURE))
        kind_weights[AI_SPELL_KIND_OPPOSING_ENCHANTMENT] += 100;
    if (spell_status[SPELL_ZOMBIE_MASTERY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_ZOMBIE_MASTERY] == 0)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 100;
    if (kind_weights[AI_SPELL_KIND_ENCHANTMENT] > 400)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] = 300;
    if (spell_status[SPELL_PLANAR_SEAL] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_PLANAR_SEAL] == 0
        && More_Myrror_Cities_Than_Human(player) == 1)
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] += 50;
    /* no enchantments with little mana left */
    if (wizard_records[player].mana < 200) {
        kind_weights[AI_SPELL_KIND_ENCHANTMENT] = 0;
        kind_weights[AI_SPELL_KIND_OPPOSING_ENCHANTMENT] = 0;
    }
    /* moving the Summoning Circle, once its countdown has run out */
    if (spell_status[SPELL_SUMMONING_CIRCLE] == SPELL_STATUS_KNOWN && summoning_circle_countdown[player] < 0) {
        num_cities = 0;
        for (i = 0; i < city_count; i++)
            if (city_list[i].owner == player)
                num_cities++;
        if (num_cities > 0)
            kind_weights[AI_SPELL_KIND_SUMMONING_CIRCLE] = 100;
    }
    kind_weights[AI_SPELL_KIND_NONE] = 1;
    return Pick_By_Weight(kind_weights, NUM_AI_SPELL_KINDS);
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
    for (group = 0; group <= SPELL_GROUP_SPELL_OF_MASTERY; group++)
        ai_known_spell_groups[group] = 0;
    for (realm = 0; realm < NUM_REALMS; realm++)
        for (slot = 0; slot < SPELLS_PER_REALM; slot++) {
            if (wizard_records[player].spell_status[realm][slot] == SPELL_STATUS_KNOWN) {
                spell = realm * SPELLS_PER_REALM + slot + 1;
                ai_group = spell_data[spell].ai_group;
                if (ai_group != SPELL_GROUP_COMBAT_ATTACK_1 && ai_group != SPELL_GROUP_COMBAT_ATTACK_2
                    && ai_group != SPELL_GROUP_COMBAT_ATTACK_3 && ai_group != SPELL_GROUP_COMBAT_ATTACK_4
                    && ai_group != SPELL_GROUP_COMBAT_SPECIAL_1 && ai_group != SPELL_GROUP_COMBAT_SPECIAL_2
                    && ai_group != SPELL_GROUP_COMBAT_SPECIAL_3 && ai_group != SPELL_GROUP_COMBAT_SPECIAL_4
                    && ai_group != SPELL_GROUP_COMBAT_SUMMONING_1 && ai_group != SPELL_GROUP_COMBAT_SUMMONING_2
                    && ai_group != SPELL_GROUP_COMBAT_SUMMONING_3 && ai_group != SPELL_GROUP_COMBAT_SUMMONING_4
                    && ai_group != SPELL_GROUP_COMBAT_ENCHANTMENT_1
                    && ai_group != SPELL_GROUP_COMBAT_ENCHANTMENT_2
                    && ai_group != SPELL_GROUP_COMBAT_ENCHANTMENT_3
                    && ai_group != SPELL_GROUP_COMBAT_ENCHANTMENT_4
                    && ai_group != SPELL_GROUP_DISPEL_1 && ai_group != SPELL_GROUP_DISPEL_2
                    && ai_group != SPELL_GROUP_DISPEL_3 && ai_group != SPELL_GROUP_SPELL_LOCK
                    && ai_group != SPELL_GROUP_NONE) {
                    /* LATENT BUG: a computer wizard that knows more than 50 of these spells would
                       spoil its landmass strengths. unused_ai_known_spells has room for 50, and the
                       rest run on into ai_landmass_own_strength; nothing shows it, as nothing reads
                       that before AI_Evaluate_Landmasses fills it again, nor reads
                       unused_ai_known_spells. Fixed in CP 1.60 (IW143). */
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
    for (i = 0; i < NUM_AI_PICKS; i++)
        ai_spell_weights[i] = 0;
    /* the creatures: a tenth of the casting cost, squared below */
    if (spell_status[SPELL_WAR_BEARS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_WAR_BEARS] = spell_data[SPELL_WAR_BEARS].cost / 10;
    if (spell_status[SPELL_SPRITES] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_SPRITES] = spell_data[SPELL_SPRITES].cost / 10;
    if (spell_status[SPELL_GIANT_SPIDERS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_GIANT_SPIDERS] = spell_data[SPELL_GIANT_SPIDERS].cost / 10;
    if (spell_status[SPELL_BASILISK] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_BASILISK] = spell_data[SPELL_BASILISK].cost / 10;
    if (spell_status[SPELL_STONE_GIANT] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_STONE_GIANT] = spell_data[SPELL_STONE_GIANT].cost / 10;
    if (spell_status[SPELL_GORGONS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_GORGONS] = spell_data[SPELL_GORGONS].cost / 10;
    if (spell_status[SPELL_BEHEMOTH] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_BEHEMOTH] = spell_data[SPELL_BEHEMOTH].cost / 10;
    if (spell_status[SPELL_COLOSSUS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_COLOSSUS] = spell_data[SPELL_COLOSSUS].cost / 10;
    if (spell_status[SPELL_GREAT_WYRM] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_GREAT_WYRM] = spell_data[SPELL_GREAT_WYRM].cost / 10;
    /* Floating Island: while the wizard has fewer than 10 transports and fewer than one per 60 turns */
    if (spell_status[SPELL_FLOATING_ISLAND] == SPELL_STATUS_KNOWN && ai_num_transports < 10
        && game_turn / 60 > ai_num_transports)
        ai_spell_weights[AI_PICK_FLOATING_ISLAND] = spell_data[SPELL_FLOATING_ISLAND].cost / 5;
    if (spell_status[SPELL_STORM_GIANT] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_STORM_GIANT] = spell_data[SPELL_STORM_GIANT].cost / 10;
    if (spell_status[SPELL_DJINN] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_DJINN] = spell_data[SPELL_DJINN].cost / 10;
    if (spell_status[SPELL_SKY_DRAKE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_SKY_DRAKE] = spell_data[SPELL_SKY_DRAKE].cost / 10;
    if (spell_status[SPELL_HELL_HOUNDS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_HELL_HOUNDS] = spell_data[SPELL_HELL_HOUNDS].cost / 10;
    if (spell_status[SPELL_GARGOYLES] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_GARGOYLES] = spell_data[SPELL_GARGOYLES].cost / 10;
    if (spell_status[SPELL_DOOM_BAT] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_DOOM_BAT] = spell_data[SPELL_DOOM_BAT].cost / 10;
    if (spell_status[SPELL_CHAOS_SPAWN] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_CHAOS_SPAWN] = spell_data[SPELL_CHAOS_SPAWN].cost / 10;
    if (spell_status[SPELL_FIRE_GIANT] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_FIRE_GIANT] = spell_data[SPELL_FIRE_GIANT].cost / 10;
    if (spell_status[SPELL_CHIMERAS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_CHIMERAS] = spell_data[SPELL_CHIMERAS].cost / 10;
    if (spell_status[SPELL_EFREET] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_EFREET] = spell_data[SPELL_EFREET].cost / 10;
    if (spell_status[SPELL_HYDRA] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_HYDRA] = spell_data[SPELL_HYDRA].cost / 10;
    if (spell_status[SPELL_GREAT_DRAKE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_GREAT_DRAKE] = spell_data[SPELL_GREAT_DRAKE].cost / 10;
    if (spell_status[SPELL_UNICORNS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_UNICORNS] = spell_data[SPELL_UNICORNS].cost / 10;
    if (spell_status[SPELL_ANGEL] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_ANGEL] = spell_data[SPELL_ANGEL].cost / 10;
    if (spell_status[SPELL_ARCH_ANGEL] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_ARCH_ANGEL] = spell_data[SPELL_ARCH_ANGEL].cost / 10;
    ai_spell_weights[AI_PICK_LIFE_UNUSED] = 0;     /* stands for no spell, nor does 30 */
    if (spell_status[SPELL_SKELETONS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_SKELETONS] = spell_data[SPELL_SKELETONS].cost / 10;
    if (spell_status[SPELL_GHOULS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_GHOULS] = spell_data[SPELL_GHOULS].cost / 10;
    if (spell_status[SPELL_NIGHT_STALKER] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_NIGHT_STALKER] = spell_data[SPELL_NIGHT_STALKER].cost / 10;
    if (spell_status[SPELL_WRAITHS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_WRAITHS] = spell_data[SPELL_WRAITHS].cost / 10;
    if (spell_status[SPELL_SHADOW_DEMONS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_SHADOW_DEMONS] = spell_data[SPELL_SHADOW_DEMONS].cost / 10;
    if (spell_status[SPELL_DEATH_KNIGHTS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_DEATH_KNIGHTS] = spell_data[SPELL_DEATH_KNIGHTS].cost / 10;
    if (spell_status[SPELL_DEMON_LORD] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_DEMON_LORD] = spell_data[SPELL_DEMON_LORD].cost / 10;
    /* BUG: the computer wizards almost never summon Storm Giants. AI_PICK_STORM_GIANT is left out of the
       squaring, so its weight stays a tenth of the cost while the other creatures' are squared.
       Fixed in CP 1.60 (IW144). */
    ai_spell_weights[AI_PICK_WAR_BEARS] *= ai_spell_weights[AI_PICK_WAR_BEARS];
    ai_spell_weights[AI_PICK_SPRITES] *= ai_spell_weights[AI_PICK_SPRITES];
    ai_spell_weights[AI_PICK_GIANT_SPIDERS] *= ai_spell_weights[AI_PICK_GIANT_SPIDERS];
    ai_spell_weights[AI_PICK_BASILISK] *= ai_spell_weights[AI_PICK_BASILISK];
    ai_spell_weights[AI_PICK_STONE_GIANT] *= ai_spell_weights[AI_PICK_STONE_GIANT];
    ai_spell_weights[AI_PICK_GORGONS] *= ai_spell_weights[AI_PICK_GORGONS];
    ai_spell_weights[AI_PICK_BEHEMOTH] *= ai_spell_weights[AI_PICK_BEHEMOTH];
    ai_spell_weights[AI_PICK_COLOSSUS] *= ai_spell_weights[AI_PICK_COLOSSUS];
    ai_spell_weights[AI_PICK_GREAT_WYRM] *= ai_spell_weights[AI_PICK_GREAT_WYRM];
    ai_spell_weights[AI_PICK_FLOATING_ISLAND] *= ai_spell_weights[AI_PICK_FLOATING_ISLAND];
    ai_spell_weights[AI_PICK_DJINN] *= ai_spell_weights[AI_PICK_DJINN];
    ai_spell_weights[AI_PICK_SKY_DRAKE] *= ai_spell_weights[AI_PICK_SKY_DRAKE];
    ai_spell_weights[AI_PICK_HELL_HOUNDS] *= ai_spell_weights[AI_PICK_HELL_HOUNDS];
    ai_spell_weights[AI_PICK_GARGOYLES] *= ai_spell_weights[AI_PICK_GARGOYLES];
    ai_spell_weights[AI_PICK_DOOM_BAT] *= ai_spell_weights[AI_PICK_DOOM_BAT];
    ai_spell_weights[AI_PICK_CHAOS_SPAWN] *= ai_spell_weights[AI_PICK_CHAOS_SPAWN];
    ai_spell_weights[AI_PICK_FIRE_GIANT] *= ai_spell_weights[AI_PICK_FIRE_GIANT];
    ai_spell_weights[AI_PICK_CHIMERAS] *= ai_spell_weights[AI_PICK_CHIMERAS];
    ai_spell_weights[AI_PICK_EFREET] *= ai_spell_weights[AI_PICK_EFREET];
    ai_spell_weights[AI_PICK_HYDRA] *= ai_spell_weights[AI_PICK_HYDRA];
    ai_spell_weights[AI_PICK_GREAT_DRAKE] *= ai_spell_weights[AI_PICK_GREAT_DRAKE];
    ai_spell_weights[AI_PICK_UNICORNS] *= ai_spell_weights[AI_PICK_UNICORNS];
    ai_spell_weights[AI_PICK_ANGEL] *= ai_spell_weights[AI_PICK_ANGEL];
    ai_spell_weights[AI_PICK_ARCH_ANGEL] *= ai_spell_weights[AI_PICK_ARCH_ANGEL];
    ai_spell_weights[AI_PICK_LIFE_UNUSED] *= ai_spell_weights[AI_PICK_LIFE_UNUSED];
    ai_spell_weights[AI_PICK_SKELETONS] *= ai_spell_weights[AI_PICK_SKELETONS];
    ai_spell_weights[AI_PICK_GHOULS] *= ai_spell_weights[AI_PICK_GHOULS];
    ai_spell_weights[AI_PICK_NIGHT_STALKER] *= ai_spell_weights[AI_PICK_NIGHT_STALKER];
    ai_spell_weights[AI_PICK_WRAITHS] *= ai_spell_weights[AI_PICK_WRAITHS];
    ai_spell_weights[AI_PICK_SHADOW_DEMONS] *= ai_spell_weights[AI_PICK_SHADOW_DEMONS];
    ai_spell_weights[AI_PICK_DEATH_KNIGHTS] *= ai_spell_weights[AI_PICK_DEATH_KNIGHTS];
    ai_spell_weights[AI_PICK_DEMON_LORD] *= ai_spell_weights[AI_PICK_DEMON_LORD];
    /* Resurrection, while a hero is dead and the wizard has room for one */
    if (spell_status[SPELL_RESURRECTION] == SPELL_STATUS_KNOWN && Count_Wizard_Heroes(player) < MAX_HIRED_HEROES
        && Count_Dead_Heroes(player) > 0)
        ai_spell_weights[AI_PICK_RESURRECTION] = 100;
    ai_spell_weights[AI_PICK_GUARDIAN_SPIRIT] = 0;
    ai_spell_weights[AI_PICK_MAGIC_SPIRIT] = 0;
    /* a spirit to meld with nodes: Guardian Spirit, else Magic Spirit */
    if (spell_status[SPELL_GUARDIAN_SPIRIT] == SPELL_STATUS_KNOWN) {
        if (ai_needs_melder == 1)
            ai_spell_weights[AI_PICK_GUARDIAN_SPIRIT] = 200;
        else
            ai_spell_weights[AI_PICK_GUARDIAN_SPIRIT] = 0;
    } else if (spell_status[SPELL_MAGIC_SPIRIT] == SPELL_STATUS_KNOWN) {
        if (ai_needs_melder == 1)
            ai_spell_weights[AI_PICK_MAGIC_SPIRIT] = 100;
        else
            ai_spell_weights[AI_PICK_MAGIC_SPIRIT] = 0;
    }
    if (spell_status[SPELL_ENCHANT_ITEM] == SPELL_STATUS_KNOWN) {
        if (wizard_records[player].artificer != 0)
            ai_spell_weights[AI_PICK_ENCHANT_ITEM] = 30;
        else
            ai_spell_weights[AI_PICK_ENCHANT_ITEM] = 20;
    }
    if (spell_status[SPELL_CREATE_ARTIFACT] == SPELL_STATUS_KNOWN) {
        if (wizard_records[player].artificer != 0)
            ai_spell_weights[AI_PICK_CREATE_ARTIFACT] = 40;
        else
            ai_spell_weights[AI_PICK_CREATE_ARTIFACT] = 30;
    }
    /* BUG: the computer wizards weigh Incarnation only while they own Barbarian Spearmen. The
       units are searched for Barbarian Spearmen, which has nothing to do with
       Incarnation (it summons Torin the Chosen). Fixed in CP 1.60 (IW144). */
    owns_spearmen = 0;
    for (i = 0; i < unit_count; i++)
        if (unit_list[i].owner == player && unit_list[i].unit_type == UNIT_BARBARIAN_SPEARMEN)
            owns_spearmen = 1;
    if (Count_Wizard_Heroes(player) < MAX_HIRED_HEROES) {
        if (spell_status[SPELL_INCARNATION] == SPELL_STATUS_KNOWN && owns_spearmen == 1)
            ai_spell_weights[AI_PICK_INCARNATION] = 500;
        else if (spell_status[SPELL_SUMMON_CHAMPION] == SPELL_STATUS_KNOWN)
            ai_spell_weights[AI_PICK_SUMMON_CHAMPION] = 400;
        else if (spell_status[SPELL_SUMMON_HERO] == SPELL_STATUS_KNOWN)
            ai_spell_weights[AI_PICK_SUMMON_HERO] = 200;
    }
    if (spell_status[SPELL_COCKATRICES] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_COCKATRICES] = spell_data[SPELL_COCKATRICES].cost / 5;
    if (AI_Life_Spells_Opposed() == 1) {
        ai_spell_weights[AI_PICK_UNICORNS] = ai_spell_weights[AI_PICK_UNICORNS] * 2 / 3;
        ai_spell_weights[AI_PICK_ANGEL] = ai_spell_weights[AI_PICK_ANGEL] * 2 / 3;
        ai_spell_weights[AI_PICK_ARCH_ANGEL] = ai_spell_weights[AI_PICK_ARCH_ANGEL] * 2 / 3;
        ai_spell_weights[AI_PICK_LIFE_UNUSED] = ai_spell_weights[AI_PICK_LIFE_UNUSED] * 2 / 3;
        ai_spell_weights[AI_PICK_RESURRECTION] = ai_spell_weights[AI_PICK_RESURRECTION] * 2 / 3;
        ai_spell_weights[AI_PICK_GUARDIAN_SPIRIT] = ai_spell_weights[AI_PICK_GUARDIAN_SPIRIT] * 2 / 3;
        ai_spell_weights[AI_PICK_INCARNATION] = ai_spell_weights[AI_PICK_INCARNATION] * 2 / 3;
    }
    if (AI_Nature_Spells_Opposed() == 1) {
        ai_spell_weights[AI_PICK_WAR_BEARS] = ai_spell_weights[AI_PICK_WAR_BEARS] * 2 / 3;
        ai_spell_weights[AI_PICK_SPRITES] = ai_spell_weights[AI_PICK_SPRITES] * 2 / 3;
        ai_spell_weights[AI_PICK_GIANT_SPIDERS] = ai_spell_weights[AI_PICK_GIANT_SPIDERS] * 2 / 3;
        ai_spell_weights[AI_PICK_BASILISK] = ai_spell_weights[AI_PICK_BASILISK] * 2 / 3;
        ai_spell_weights[AI_PICK_STONE_GIANT] = ai_spell_weights[AI_PICK_STONE_GIANT] * 2 / 3;
        ai_spell_weights[AI_PICK_GORGONS] = ai_spell_weights[AI_PICK_GORGONS] * 2 / 3;
        ai_spell_weights[AI_PICK_BEHEMOTH] = ai_spell_weights[AI_PICK_BEHEMOTH] * 2 / 3;
        ai_spell_weights[AI_PICK_COLOSSUS] = ai_spell_weights[AI_PICK_COLOSSUS] * 2 / 3;
        ai_spell_weights[AI_PICK_GREAT_WYRM] = ai_spell_weights[AI_PICK_GREAT_WYRM] * 2 / 3;
        ai_spell_weights[AI_PICK_FLOATING_ISLAND] = ai_spell_weights[AI_PICK_FLOATING_ISLAND] * 2 / 3;
        ai_spell_weights[AI_PICK_COCKATRICES] = ai_spell_weights[AI_PICK_COCKATRICES] * 2 / 3;
    }
    if (AI_Death_Spells_Opposed() == 1)
        for (i = AI_PICK_SKELETONS; i <= AI_PICK_DEMON_LORD; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] /= 2;
        }
    if (AI_Chaos_Spells_Opposed() == 1)
        for (i = AI_PICK_HELL_HOUNDS; i <= AI_PICK_GREAT_DRAKE; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] /= 2;
        }
    pick = Pick_By_Weight(ai_spell_weights, NUM_AI_PICKS);
    switch (pick) {
    case AI_PICK_WAR_BEARS: return SPELL_WAR_BEARS;
    case AI_PICK_SPRITES: return SPELL_SPRITES;
    case AI_PICK_GIANT_SPIDERS: return SPELL_GIANT_SPIDERS;
    case AI_PICK_BASILISK: return SPELL_BASILISK;
    case AI_PICK_STONE_GIANT: return SPELL_STONE_GIANT;
    case AI_PICK_GORGONS: return SPELL_GORGONS;
    case AI_PICK_BEHEMOTH: return SPELL_BEHEMOTH;
    case AI_PICK_COLOSSUS: return SPELL_COLOSSUS;
    case AI_PICK_GREAT_WYRM: return SPELL_GREAT_WYRM;
    case AI_PICK_FLOATING_ISLAND: return SPELL_FLOATING_ISLAND;
    case AI_PICK_STORM_GIANT: return SPELL_STORM_GIANT;
    case AI_PICK_DJINN: return SPELL_DJINN;
    case AI_PICK_SKY_DRAKE: return SPELL_SKY_DRAKE;
    case AI_PICK_HELL_HOUNDS: return SPELL_HELL_HOUNDS;
    case AI_PICK_GARGOYLES: return SPELL_GARGOYLES;
    case AI_PICK_DOOM_BAT: return SPELL_DOOM_BAT;
    case AI_PICK_CHAOS_SPAWN: return SPELL_CHAOS_SPAWN;
    case AI_PICK_FIRE_GIANT: return SPELL_FIRE_GIANT;
    case AI_PICK_CHIMERAS: return SPELL_CHIMERAS;
    case AI_PICK_EFREET: return SPELL_EFREET;
    case AI_PICK_HYDRA: return SPELL_HYDRA;
    case AI_PICK_GREAT_DRAKE: return SPELL_GREAT_DRAKE;
    case AI_PICK_UNICORNS: return SPELL_UNICORNS;
    case AI_PICK_ANGEL: return SPELL_ANGEL;
    case AI_PICK_ARCH_ANGEL: return SPELL_ARCH_ANGEL;
    case AI_PICK_LIFE_UNUSED:
    case AI_PICK_SKELETONS: return SPELL_SKELETONS;
    case AI_PICK_GHOULS: return SPELL_GHOULS;
    case AI_PICK_NIGHT_STALKER: return SPELL_NIGHT_STALKER;
    case AI_PICK_WRAITHS: return SPELL_WRAITHS;
    case AI_PICK_SHADOW_DEMONS: return SPELL_SHADOW_DEMONS;
    case AI_PICK_DEATH_KNIGHTS: return SPELL_DEATH_KNIGHTS;
    case AI_PICK_DEMON_LORD: return SPELL_DEMON_LORD;
    case AI_PICK_RESURRECTION: return SPELL_RESURRECTION;
    case AI_PICK_GUARDIAN_SPIRIT: return SPELL_GUARDIAN_SPIRIT;
    case AI_PICK_MAGIC_SPIRIT: return SPELL_MAGIC_SPIRIT;
    case AI_PICK_ENCHANT_ITEM: return SPELL_ENCHANT_ITEM;
    case AI_PICK_CREATE_ARTIFACT: return SPELL_CREATE_ARTIFACT;
    case AI_PICK_INCARNATION: return SPELL_INCARNATION;
    case AI_PICK_SUMMON_CHAMPION: return SPELL_SUMMON_CHAMPION;
    case AI_PICK_SUMMON_HERO: return SPELL_SUMMON_HERO;
    case AI_PICK_COCKATRICES: return SPELL_COCKATRICES;
    }
    return SPELL_NONE;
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
    for (i = 0; i < NUM_AI_PICKS; i++)
        ai_spell_weights[i] = 0;
    if (spell_status[SPELL_RESIST_ELEMENTS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_RESIST_ELEMENTS] = 5;
    if (spell_status[SPELL_STONE_SKIN] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_STONE_SKIN] = 15;
    if (spell_status[SPELL_ELEMENTAL_ARMOR] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_ELEMENTAL_ARMOR] = 5;
    if (spell_status[SPELL_IRON_SKIN] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_IRON_SKIN] = 30;
    if (spell_status[SPELL_REGENERATION] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_REGENERATION] = 10;
    if (spell_status[SPELL_RESIST_MAGIC] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_RESIST_MAGIC] = 5;
    if (spell_status[SPELL_BLUR] == SPELL_STATUS_KNOWN)  /* never chosen */
        ai_spell_weights[AI_PICK_BLUR] = 0;
    if (spell_status[SPELL_MAGIC_IMMUNITY] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_MAGIC_IMMUNITY] = 20;
    if (spell_status[SPELL_FLAME_BLADE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_FLAME_BLADE] = 30;
    if (spell_status[SPELL_ELDRITCH_WEAPON] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_ELDRITCH_WEAPON] = 15;
    if (spell_status[SPELL_IMMOLATION] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_IMMOLATION] = 10;
    if (spell_status[SPELL_HOLY_WEAPON] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_HOLY_WEAPON] = 10;
    if (spell_status[SPELL_BLESS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_BLESS] = 5;
    if (spell_status[SPELL_HOLY_ARMOR] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_HOLY_ARMOR] = 10;
    if (spell_status[SPELL_HEROISM] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_HEROISM] = 10;
    if (spell_status[SPELL_TRUE_SIGHT] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_TRUE_SIGHT] = 5;
    if (spell_status[SPELL_INVULNERABILITY] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_INVULNERABILITY] = 20;
    if (spell_status[SPELL_LIONHEART] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_LIONHEART] = 30;
    if (spell_status[SPELL_RIGHTEOUSNESS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_RIGHTEOUSNESS] = 5;
    if (spell_status[SPELL_CLOAK_OF_FEAR] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_CLOAK_OF_FEAR] = 10;
    if (spell_status[SPELL_WRAITH_FORM] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_WRAITH_FORM] = 5;
    if (spell_status[SPELL_WATER_WALKING] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_WATER_WALKING] = 30;
    if (spell_status[SPELL_PATH_FINDING] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_PATH_FINDING] = 5;
    if (spell_status[SPELL_ENTANGLE] == SPELL_STATUS_KNOWN)  /* never chosen */
        ai_spell_weights[AI_PICK_ENTANGLE] = 0;
    if (spell_status[SPELL_FLIGHT] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_FLIGHT] = 25;
    if (spell_status[SPELL_WIND_WALKING] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_WIND_WALKING] = 50;
    if (spell_status[SPELL_ENDURANCE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_ENDURANCE] = 10;
    /* Plane Shift, unless a wizard has Planar Seal. */
    /* BUG: with four opponents the computer may cast Plane Shift under the fourth one's Planar
       Seal, which makes it useless. Only wizards 0 to 3 are tested; wizard 4's seal goes unseen. */
    if (spell_status[SPELL_PLANE_SHIFT] == SPELL_STATUS_KNOWN
        && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_PLANAR_SEAL] == 0
        && wizard_records[1].enchantments[GLOBAL_PLANAR_SEAL] == 0
        && wizard_records[2].enchantments[GLOBAL_PLANAR_SEAL] == 0
        && wizard_records[3].enchantments[GLOBAL_PLANAR_SEAL] == 0)
        ai_spell_weights[AI_PICK_PLANE_SHIFT] = 20;
    if (spell_status[SPELL_PLANAR_TRAVEL] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_PLANAR_TRAVEL] = 5;
    if (spell_status[SPELL_NATURES_CURES] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_NATURES_CURES] = 5;
    if (spell_status[SPELL_ENCHANT_ROAD] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_ENCHANT_ROAD] = 10;
    if (spell_status[SPELL_SPELL_LOCK] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_SPELL_LOCK] = 10;
    if (spell_status[SPELL_INVISIBILITY] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_INVISIBILITY] = 40;
    /* not under its own Doom Mastery */
    if (spell_status[SPELL_CHAOS_CHANNELS] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_DOOM_MASTERY] == 0)
        ai_spell_weights[AI_PICK_CHAOS_CHANNELS] = 25;
    /* not under its own Zombie Mastery */
    if (spell_status[SPELL_LYCANTHROPY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_ZOMBIE_MASTERY] == 0)
        ai_spell_weights[AI_PICK_LYCANTHROPY] = 25;
    if (spell_status[SPELL_BLACK_CHANNELS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_BLACK_CHANNELS] = 25;
    if (spell_status[SPELL_GUARDIAN_WIND] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_GUARDIAN_WIND] = 10;
    if (spell_status[SPELL_GIANT_STRENGTH] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_GIANT_STRENGTH] = 10;
    if (AI_Life_Spells_Opposed() == 1) {
        for (i = AI_PICK_HOLY_WEAPON; i <= AI_PICK_RIGHTEOUSNESS; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
        ai_spell_weights[AI_PICK_ENDURANCE] = ai_spell_weights[AI_PICK_ENDURANCE] * 2 / 3;
        ai_spell_weights[AI_PICK_PLANE_SHIFT] = ai_spell_weights[AI_PICK_PLANE_SHIFT] * 2 / 3;
        ai_spell_weights[AI_PICK_PLANAR_TRAVEL] = ai_spell_weights[AI_PICK_PLANAR_TRAVEL] * 2 / 3;
    }
    if (AI_Nature_Spells_Opposed() == 1) {
        for (i = AI_PICK_RESIST_ELEMENTS; i <= AI_PICK_REGENERATION; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
        ai_spell_weights[AI_PICK_WATER_WALKING] = ai_spell_weights[AI_PICK_WATER_WALKING] * 2 / 3;
        ai_spell_weights[AI_PICK_PATH_FINDING] = ai_spell_weights[AI_PICK_PATH_FINDING] * 2 / 3;
        ai_spell_weights[AI_PICK_ENTANGLE] = ai_spell_weights[AI_PICK_ENTANGLE] * 2 / 3;
        ai_spell_weights[AI_PICK_NATURES_CURES] = ai_spell_weights[AI_PICK_NATURES_CURES] * 2 / 3;
        ai_spell_weights[AI_PICK_GIANT_STRENGTH] /= 2;
    }
    if (AI_Death_Spells_Opposed() == 1) {
        for (i = AI_PICK_CLOAK_OF_FEAR; i <= AI_PICK_WRAITH_FORM; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
        i = AI_PICK_LYCANTHROPY;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] /= 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
        i = AI_PICK_BLACK_CHANNELS;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] /= 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
    }
    if (AI_Chaos_Spells_Opposed() == 1) {
        for (i = AI_PICK_FLAME_BLADE; i <= AI_PICK_IMMOLATION; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
        i = AI_PICK_CHAOS_CHANNELS;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] /= 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
    }
    pick = Pick_By_Weight(ai_spell_weights, NUM_AI_PICKS);
    switch (pick) {
    case AI_PICK_RESIST_ELEMENTS: return SPELL_RESIST_ELEMENTS;
    case AI_PICK_STONE_SKIN: return SPELL_STONE_SKIN;
    case AI_PICK_ELEMENTAL_ARMOR: return SPELL_ELEMENTAL_ARMOR;
    case AI_PICK_IRON_SKIN: return SPELL_IRON_SKIN;
    case AI_PICK_REGENERATION: return SPELL_REGENERATION;
    case AI_PICK_RESIST_MAGIC: return SPELL_RESIST_MAGIC;
    case AI_PICK_BLUR: break;
    case AI_PICK_MAGIC_IMMUNITY: return SPELL_MAGIC_IMMUNITY;
    case AI_PICK_FLAME_BLADE: return SPELL_FLAME_BLADE;
    case AI_PICK_ELDRITCH_WEAPON: return SPELL_ELDRITCH_WEAPON;
    case AI_PICK_IMMOLATION: return SPELL_IMMOLATION;
    case AI_PICK_HOLY_WEAPON: return SPELL_HOLY_WEAPON;
    case AI_PICK_BLESS: return SPELL_BLESS;
    case AI_PICK_HOLY_ARMOR: return SPELL_HOLY_ARMOR;
    case AI_PICK_HEROISM: return SPELL_HEROISM;
    case AI_PICK_TRUE_SIGHT: return SPELL_TRUE_SIGHT;
    case AI_PICK_INVULNERABILITY: return SPELL_INVULNERABILITY;
    case AI_PICK_LIONHEART: return SPELL_LIONHEART;
    case AI_PICK_RIGHTEOUSNESS: return SPELL_RIGHTEOUSNESS;
    case AI_PICK_CLOAK_OF_FEAR: return SPELL_CLOAK_OF_FEAR;
    case AI_PICK_WRAITH_FORM: return SPELL_WRAITH_FORM;
    case AI_PICK_WATER_WALKING: return SPELL_WATER_WALKING;
    case AI_PICK_PATH_FINDING: return SPELL_PATH_FINDING;
    case AI_PICK_ENTANGLE: return SPELL_ENTANGLE;
    case AI_PICK_FLIGHT: return SPELL_FLIGHT;
    case AI_PICK_WIND_WALKING: return SPELL_WIND_WALKING;
    case AI_PICK_ENDURANCE: return SPELL_ENDURANCE;
    case AI_PICK_PLANE_SHIFT: return SPELL_PLANE_SHIFT;
    case AI_PICK_PLANAR_TRAVEL: return SPELL_PLANAR_TRAVEL;
    case AI_PICK_NATURES_CURES: return SPELL_NATURES_CURES;
    case AI_PICK_ENCHANT_ROAD: return SPELL_ENCHANT_ROAD;
    case AI_PICK_SPELL_LOCK: return SPELL_SPELL_LOCK;
    case AI_PICK_INVISIBILITY: return SPELL_INVISIBILITY;
    case AI_PICK_CHAOS_CHANNELS: return SPELL_CHAOS_CHANNELS;
    case AI_PICK_LYCANTHROPY: return SPELL_LYCANTHROPY;
    case AI_PICK_BLACK_CHANNELS: return SPELL_BLACK_CHANNELS;
    case AI_PICK_GUARDIAN_WIND: return SPELL_GUARDIAN_WIND;
    case AI_PICK_GIANT_STRENGTH: return SPELL_GIANT_STRENGTH;
    }
    return SPELL_NONE;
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
    for (i = 0; i < NUM_AI_PICKS; i++)
        ai_spell_weights[i] = 0;
    /* BUG: the computer may cast again a Nature's Wrath, Life Force, Tranquility or Evil Omens it
       already has in effect, spending its mana for nothing. Unlike AI_Pick_Enchantment, none of
       these tests wizard_records[player].enchantments. Fixed in CP 1.60 (W231AI). */
    if (spell_status[SPELL_NATURES_WRATH] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_NATURES_WRATH] = spell_data[SPELL_NATURES_WRATH].cost / 10;
    if (spell_status[SPELL_LIFE_FORCE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_LIFE_FORCE] = spell_data[SPELL_LIFE_FORCE].cost / 10;
    if (spell_status[SPELL_TRANQUILITY] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_TRANQUILITY] = spell_data[SPELL_TRANQUILITY].cost / 10;
    if (spell_status[SPELL_EVIL_OMENS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_EVIL_OMENS] = spell_data[SPELL_EVIL_OMENS].cost / 10;
    if (AI_Life_Spells_Opposed() == 1)
        for (i = AI_PICK_LIFE_FORCE; i <= AI_PICK_TRANQUILITY; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Nature_Spells_Opposed() == 1)
        for (i = AI_PICK_NATURES_WRATH; i <= AI_PICK_NATURES_WRATH; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Death_Spells_Opposed() == 1)
        for (i = AI_PICK_EVIL_OMENS; i <= AI_PICK_EVIL_OMENS; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    pick = Pick_By_Weight(ai_spell_weights, NUM_AI_PICKS);
    switch (pick) {
    case AI_PICK_NATURES_WRATH: return SPELL_NATURES_WRATH;
    case AI_PICK_LIFE_FORCE: return SPELL_LIFE_FORCE;
    case AI_PICK_TRANQUILITY: return SPELL_TRANQUILITY;
    case AI_PICK_EVIL_OMENS: return SPELL_EVIL_OMENS;
    }
    return SPELL_NONE;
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
    for (i = 0; i < NUM_AI_PICKS; i++)
        ai_spell_weights[i] = 0;
    /* each one known and not yet in force weighs a tenth of its casting cost, Planar Seal a twentieth */
    if (spell_status[SPELL_HERB_MASTERY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_HERB_MASTERY] == 0)
        ai_spell_weights[AI_PICK_HERB_MASTERY] = spell_data[SPELL_HERB_MASTERY].cost / 10;
    if (spell_status[SPELL_WIND_MASTERY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_WIND_MASTERY] == 0)
        ai_spell_weights[AI_PICK_WIND_MASTERY] = spell_data[SPELL_WIND_MASTERY].cost / 10;
    if (spell_status[SPELL_AURA_OF_MAJESTY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_AURA_OF_MAJESTY] == 0)
        ai_spell_weights[AI_PICK_AURA_OF_MAJESTY] = spell_data[SPELL_AURA_OF_MAJESTY].cost / 10;
    if (spell_status[SPELL_GREAT_UNSUMMONING] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_GREAT_UNSUMMONING] = spell_data[SPELL_GREAT_UNSUMMONING].cost / 10;
    if (spell_status[SPELL_SUPPRESS_MAGIC] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_SUPPRESS_MAGIC] == 0)
        ai_spell_weights[AI_PICK_SUPPRESS_MAGIC] = spell_data[SPELL_SUPPRESS_MAGIC].cost / 10;
    if (spell_status[SPELL_SPELL_BINDING] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_SPELL_BINDING] = spell_data[SPELL_SPELL_BINDING].cost / 10;
    if (spell_status[SPELL_GREAT_WASTING] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_GREAT_WASTING] == 0)
        ai_spell_weights[AI_PICK_GREAT_WASTING] = spell_data[SPELL_GREAT_WASTING].cost / 10;
    if (spell_status[SPELL_CHAOS_SURGE] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_CHAOS_SURGE] == 0)
        ai_spell_weights[AI_PICK_CHAOS_SURGE] = spell_data[SPELL_CHAOS_SURGE].cost / 10;
    if (spell_status[SPELL_DOOM_MASTERY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_DOOM_MASTERY] == 0)
        ai_spell_weights[AI_PICK_DOOM_MASTERY] = spell_data[SPELL_DOOM_MASTERY].cost / 10;
    if (spell_status[SPELL_METEOR_STORM] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_METEOR_STORM] == 0)
        ai_spell_weights[AI_PICK_METEOR_STORM] = spell_data[SPELL_METEOR_STORM].cost / 10;
    if (spell_status[SPELL_ARMAGEDDON] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_ARMAGEDDON] == 0)
        ai_spell_weights[AI_PICK_ARMAGEDDON] = spell_data[SPELL_ARMAGEDDON].cost / 10;
    if (spell_status[SPELL_JUST_CAUSE] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_JUST_CAUSE] == 0)
        ai_spell_weights[AI_PICK_JUST_CAUSE] = spell_data[SPELL_JUST_CAUSE].cost / 10;
    if (spell_status[SPELL_PLANAR_SEAL] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_PLANAR_SEAL] == 0
        && More_Myrror_Cities_Than_Human(player))
        ai_spell_weights[AI_PICK_PLANAR_SEAL] = spell_data[SPELL_PLANAR_SEAL].cost / 20;
    if (spell_status[SPELL_HOLY_ARMS] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_HOLY_ARMS] == 0)
        ai_spell_weights[AI_PICK_HOLY_ARMS] = spell_data[SPELL_HOLY_ARMS].cost / 10;
    if (spell_status[SPELL_CHARM_OF_LIFE] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_CHARM_OF_LIFE] == 0)
        ai_spell_weights[AI_PICK_CHARM_OF_LIFE] = spell_data[SPELL_CHARM_OF_LIFE].cost / 10;
    if (spell_status[SPELL_CRUSADE] == SPELL_STATUS_KNOWN && wizard_records[player].enchantments[GLOBAL_CRUSADE] == 0)
        ai_spell_weights[AI_PICK_CRUSADE] = spell_data[SPELL_CRUSADE].cost / 10;
    if (spell_status[SPELL_ETERNAL_NIGHT] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_ETERNAL_NIGHT] == 0)
        ai_spell_weights[AI_PICK_ETERNAL_NIGHT] = spell_data[SPELL_ETERNAL_NIGHT].cost / 10;
    if (spell_status[SPELL_DEATH_WISH] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_DEATH_WISH] = spell_data[SPELL_DEATH_WISH].cost / 10;
    if (spell_status[SPELL_ZOMBIE_MASTERY] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_ZOMBIE_MASTERY] == 0)
        ai_spell_weights[AI_PICK_ZOMBIE_MASTERY] = spell_data[SPELL_ZOMBIE_MASTERY].cost / 10;
    if (spell_status[SPELL_AWARENESS] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_AWARENESS] == 0)
        ai_spell_weights[AI_PICK_AWARENESS] = spell_data[SPELL_AWARENESS].cost / 10;
    /* Enchantments in force that hinder a realm's spells lower the weights of that realm */
    if (AI_Life_Spells_Opposed() == 1)
        for (i = AI_PICK_JUST_CAUSE; i <= AI_PICK_CRUSADE; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Nature_Spells_Opposed() == 1)
        for (i = AI_PICK_HERB_MASTERY; i <= AI_PICK_HERB_MASTERY; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Death_Spells_Opposed() == 1)
        for (i = AI_PICK_ETERNAL_NIGHT; i <= AI_PICK_ZOMBIE_MASTERY; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    if (AI_Chaos_Spells_Opposed() == 1)
        for (i = AI_PICK_GREAT_WASTING; i <= AI_PICK_ARMAGEDDON; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    pick = Pick_By_Weight(ai_spell_weights, NUM_AI_PICKS);
    switch (pick) {
    case AI_PICK_HERB_MASTERY: return SPELL_HERB_MASTERY;
    case AI_PICK_WIND_MASTERY: return SPELL_WIND_MASTERY;
    case AI_PICK_AURA_OF_MAJESTY: return SPELL_AURA_OF_MAJESTY;
    case AI_PICK_GREAT_UNSUMMONING: return SPELL_GREAT_UNSUMMONING;
    case AI_PICK_SUPPRESS_MAGIC: return SPELL_SUPPRESS_MAGIC;
    case AI_PICK_SPELL_BINDING: return SPELL_SPELL_BINDING;
    case AI_PICK_GREAT_WASTING: return SPELL_GREAT_WASTING;
    case AI_PICK_CHAOS_SURGE: return SPELL_CHAOS_SURGE;
    case AI_PICK_DOOM_MASTERY: return SPELL_DOOM_MASTERY;
    case AI_PICK_METEOR_STORM: return SPELL_METEOR_STORM;
    case AI_PICK_ARMAGEDDON: return SPELL_ARMAGEDDON;
    case AI_PICK_JUST_CAUSE: return SPELL_JUST_CAUSE;
    case AI_PICK_PLANAR_SEAL: return SPELL_PLANAR_SEAL;
    case AI_PICK_HOLY_ARMS: return SPELL_HOLY_ARMS;
    case AI_PICK_CHARM_OF_LIFE: return SPELL_CHARM_OF_LIFE;
    case AI_PICK_CRUSADE: return SPELL_CRUSADE;
    case AI_PICK_ETERNAL_NIGHT: return SPELL_ETERNAL_NIGHT;
    case AI_PICK_DEATH_WISH: return SPELL_DEATH_WISH;
    case AI_PICK_ZOMBIE_MASTERY: return SPELL_ZOMBIE_MASTERY;
    case AI_PICK_AWARENESS: return SPELL_AWARENESS;
    }
    return SPELL_NONE;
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
    for (i = 0; i < NUM_AI_PICKS; i++)
        ai_spell_weights[i] = 0;
    if (spell_status[SPELL_ICE_STORM] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_ICE_STORM] = spell_data[SPELL_ICE_STORM].cost / 10;
    if (spell_status[SPELL_EARTHQUAKE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_EARTHQUAKE] = spell_data[SPELL_EARTHQUAKE].cost / 10;
    if (spell_status[SPELL_SPELL_BLAST] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_SPELL_BLAST] = spell_data[SPELL_SPELL_BLAST].cost / 2;
    if (spell_status[SPELL_STASIS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_STASIS] = spell_data[SPELL_STASIS].cost / 5;
    if (spell_status[SPELL_TIME_STOP] == SPELL_STATUS_KNOWN && wizard_records[player].mana >= 3000)
        ai_spell_weights[AI_PICK_TIME_STOP] = spell_data[SPELL_TIME_STOP].cost / 10;
    if (spell_status[SPELL_CORRUPTION] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_CORRUPTION] = spell_data[SPELL_CORRUPTION].cost / 5;
    if (spell_status[SPELL_FIRE_STORM] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_FIRE_STORM] = spell_data[SPELL_FIRE_STORM].cost / 10;
    /* not under its own Armageddon */
    if (spell_status[SPELL_RAISE_VOLCANO] == SPELL_STATUS_KNOWN
        && wizard_records[player].enchantments[GLOBAL_ARMAGEDDON] == 0)
        ai_spell_weights[AI_PICK_RAISE_VOLCANO] = spell_data[SPELL_RAISE_VOLCANO].cost / 10;
    if (spell_status[SPELL_CHAOS_RIFT] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_CHAOS_RIFT] = spell_data[SPELL_CHAOS_RIFT].cost / 3;
    if (spell_status[SPELL_CALL_THE_VOID] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_CALL_THE_VOID] = spell_data[SPELL_CALL_THE_VOID].cost / 2;
    if (spell_status[SPELL_FAMINE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_FAMINE] = spell_data[SPELL_FAMINE].cost / 5;
    if (spell_status[SPELL_WARP_NODE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_WARP_NODE] = spell_data[SPELL_WARP_NODE].cost / 3;
    if (spell_status[SPELL_BLACK_WIND] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_BLACK_WIND] = spell_data[SPELL_BLACK_WIND].cost / 10;
    if (spell_status[SPELL_DRAIN_POWER] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_DRAIN_POWER] = spell_data[SPELL_DRAIN_POWER].cost / 5;
    if (spell_status[SPELL_EVIL_PRESENCE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_EVIL_PRESENCE] = spell_data[SPELL_EVIL_PRESENCE].cost / 5;
    if (spell_status[SPELL_SUBVERSION] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_SUBVERSION] = spell_data[SPELL_SUBVERSION].cost / 10;
    if (spell_status[SPELL_PESTILENCE] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_PESTILENCE] = spell_data[SPELL_PESTILENCE].cost / 2;
    if (spell_status[SPELL_CURSED_LANDS] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_CURSED_LANDS] = spell_data[SPELL_CURSED_LANDS].cost / 5;
    if (spell_status[SPELL_CRUEL_UNMINDING] == SPELL_STATUS_KNOWN)
        ai_spell_weights[AI_PICK_CRUEL_UNMINDING] = spell_data[SPELL_CRUEL_UNMINDING].cost / 5;
    if (Wizard_Knows_Any_City(player) == 0) {
        ai_spell_weights[AI_PICK_EVIL_PRESENCE] = 0;
        ai_spell_weights[AI_PICK_CURSED_LANDS] = 0;
        ai_spell_weights[AI_PICK_PESTILENCE] = 0;
        ai_spell_weights[AI_PICK_FAMINE] = 0;
        ai_spell_weights[AI_PICK_EARTHQUAKE] = 0;
        ai_spell_weights[AI_PICK_CHAOS_RIFT] = 0;
        ai_spell_weights[AI_PICK_CORRUPTION] = 0;
        ai_spell_weights[AI_PICK_RAISE_VOLCANO] = 0;
        ai_spell_weights[AI_PICK_CALL_THE_VOID] = 0;
        ai_spell_weights[AI_PICK_WARP_NODE] = 0;
    }
    if (AI_Nature_Spells_Opposed() == 1)
        for (i = AI_PICK_ICE_STORM; i <= AI_PICK_EARTHQUAKE; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Death_Spells_Opposed() == 1)
        for (i = AI_PICK_FAMINE; i <= AI_PICK_CRUEL_UNMINDING; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    /* BUG: under Tranquility or Nature's Wrath the computer picks Corruption as often as ever,
       while every other Chaos spell here is cut. Its place, AI_PICK_CORRUPTION, lies before those
       lowered here. */
    if (AI_Chaos_Spells_Opposed() == 1)
        for (i = AI_PICK_FIRE_STORM; i <= AI_PICK_CALL_THE_VOID; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
    pick = Pick_By_Weight(ai_spell_weights, NUM_AI_PICKS);
    switch (pick) {
    case AI_PICK_ICE_STORM: return SPELL_ICE_STORM;
    case AI_PICK_EARTHQUAKE: return SPELL_EARTHQUAKE;
    case AI_PICK_SPELL_BLAST: return SPELL_SPELL_BLAST;
    case AI_PICK_STASIS: return SPELL_STASIS;
    case AI_PICK_TIME_STOP: return SPELL_TIME_STOP;
    case AI_PICK_CORRUPTION: return SPELL_CORRUPTION;
    case AI_PICK_FIRE_STORM: return SPELL_FIRE_STORM;
    case AI_PICK_RAISE_VOLCANO: return SPELL_RAISE_VOLCANO;
    case AI_PICK_CHAOS_RIFT: return SPELL_CHAOS_RIFT;
    case AI_PICK_CALL_THE_VOID: return SPELL_CALL_THE_VOID;
    case AI_PICK_FAMINE: return SPELL_FAMINE;
    case AI_PICK_WARP_NODE: return SPELL_WARP_NODE;
    case AI_PICK_BLACK_WIND: return SPELL_BLACK_WIND;
    case AI_PICK_DRAIN_POWER: return SPELL_DRAIN_POWER;
    case AI_PICK_EVIL_PRESENCE: return SPELL_EVIL_PRESENCE;
    case AI_PICK_SUBVERSION: return SPELL_SUBVERSION;
    case AI_PICK_PESTILENCE: return SPELL_PESTILENCE;
    case AI_PICK_CURSED_LANDS: return SPELL_CURSED_LANDS;
    case AI_PICK_CRUEL_UNMINDING: return SPELL_CRUEL_UNMINDING;
    }
    return SPELL_NONE;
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
    for (i = 0; i < NUM_AI_PICKS; i++)
        ai_spell_weights[i] = 0;
    if (spell_status[SPELL_WALL_OF_STONE] == SPELL_STATUS_KNOWN && AI_Find_Wall_Of_Stone_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_WALL_OF_STONE] = game_turn / 6;
    if (spell_status[SPELL_TRANSMUTE] == SPELL_STATUS_KNOWN && AI_Find_Transmute_Square(player, &x, &y, &plane) == 1)
        ai_spell_weights[AI_PICK_TRANSMUTE] = 200;
    if (spell_status[SPELL_CHANGE_TERRAIN] == SPELL_STATUS_KNOWN
        && AI_Find_Change_Terrain_Square(player, &x, &y, &plane) == 1)
        ai_spell_weights[AI_PICK_CHANGE_TERRAIN] = 50;
    if (spell_status[SPELL_MOVE_FORTRESS] == SPELL_STATUS_KNOWN && AI_Find_Move_Fortress_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_MOVE_FORTRESS] = game_turn / 15;
    if (spell_status[SPELL_EARTH_GATE] == SPELL_STATUS_KNOWN && AI_Find_Earth_Gate_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_EARTH_GATE] = game_turn / 15;
    if (spell_status[SPELL_GAIAS_BLESSING] == SPELL_STATUS_KNOWN && AI_Find_Gaias_Blessing_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_GAIAS_BLESSING] = 300;
    if (spell_status[SPELL_FLYING_FORTRESS] == SPELL_STATUS_KNOWN && AI_Find_Flying_Fortress_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_FLYING_FORTRESS] = 100;
    if (spell_status[SPELL_WALL_OF_FIRE] == SPELL_STATUS_KNOWN && AI_Find_Wall_Of_Fire_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_WALL_OF_FIRE] = game_turn / 20;
    if (spell_status[SPELL_HEAVENLY_LIGHT] == SPELL_STATUS_KNOWN && AI_Find_Heavenly_Light_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_HEAVENLY_LIGHT] = game_turn / 25;
    if (spell_status[SPELL_STREAM_OF_LIFE] == SPELL_STATUS_KNOWN && AI_Find_Stream_Of_Life_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_STREAM_OF_LIFE] = game_turn / 10;
    if (spell_status[SPELL_INSPIRATIONS] == SPELL_STATUS_KNOWN && AI_Find_Inspirations_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_INSPIRATIONS] = 300;
    if (spell_status[SPELL_PROSPERITY] == SPELL_STATUS_KNOWN && AI_Find_Prosperity_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_PROSPERITY] = 300;
    /* never chosen */
    if (spell_status[SPELL_ASTRAL_GATE] == SPELL_STATUS_KNOWN
        && AI_Pick_Astral_Gate_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_ASTRAL_GATE] = 0;
    if (spell_status[SPELL_DARK_RITUALS] == SPELL_STATUS_KNOWN && AI_Pick_Dark_Rituals_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_DARK_RITUALS] = 100;
    if (spell_status[SPELL_CLOUD_OF_SHADOW] == SPELL_STATUS_KNOWN && AI_Pick_Cloud_Of_Shadow_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_CLOUD_OF_SHADOW] = game_turn / 20;
    if (spell_status[SPELL_SPELL_WARD] == SPELL_STATUS_KNOWN && AI_Pick_Spell_Ward_City(player, &city, &realm) == 1)
        ai_spell_weights[AI_PICK_SPELL_WARD] = 100;
    if (spell_status[SPELL_CONSECRATION] == SPELL_STATUS_KNOWN && AI_Pick_Consecration_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_CONSECRATION] = 100;
    if (spell_status[SPELL_WALL_OF_DARKNESS] == SPELL_STATUS_KNOWN && AI_Find_Wall_Of_Darkness_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_WALL_OF_DARKNESS] = game_turn / 20;
    if (spell_status[SPELL_ALTAR_OF_BATTLE] == SPELL_STATUS_KNOWN && AI_Find_Altar_Of_Battle_City(player, &city) == 1)
        ai_spell_weights[AI_PICK_ALTAR_OF_BATTLE] = 50;
    if (AI_Life_Spells_Opposed() == 1) {
        for (i = AI_PICK_HEAVENLY_LIGHT; i <= AI_PICK_ASTRAL_GATE; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
        ai_spell_weights[AI_PICK_CONSECRATION] = ai_spell_weights[AI_PICK_CONSECRATION] * 2 / 3;
        ai_spell_weights[AI_PICK_ALTAR_OF_BATTLE] = ai_spell_weights[AI_PICK_ALTAR_OF_BATTLE] * 2 / 3;
    }
    if (AI_Nature_Spells_Opposed() == 1)
        for (i = AI_PICK_WALL_OF_STONE; i <= AI_PICK_GAIAS_BLESSING; i++)
            ai_spell_weights[i] = ai_spell_weights[i] * 2 / 3;
    if (AI_Death_Spells_Opposed() == 1) {
        for (i = AI_PICK_DARK_RITUALS; i <= AI_PICK_CLOUD_OF_SHADOW; i++) {
            if (ai_spell_weights[i] < 20)
                ai_spell_weights[i] = 0;
            else if (ai_spell_weights[i] < 50)
                ai_spell_weights[i] /= 3;
            else
                ai_spell_weights[i] = ai_spell_weights[i] / 2;
        }
        i = AI_PICK_WALL_OF_DARKNESS;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] /= 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
    }
    if (AI_Chaos_Spells_Opposed() == 1) {
        i = AI_PICK_WALL_OF_FIRE;
        if (ai_spell_weights[i] < 20)
            ai_spell_weights[i] = 0;
        else if (ai_spell_weights[i] < 50)
            ai_spell_weights[i] /= 3;
        else
            ai_spell_weights[i] = ai_spell_weights[i] / 2;
    }
    pick = Pick_By_Weight(ai_spell_weights, NUM_AI_PICKS);
    switch (pick) {
    case AI_PICK_WALL_OF_STONE: return SPELL_WALL_OF_STONE;
    case AI_PICK_TRANSMUTE: return SPELL_TRANSMUTE;
    case AI_PICK_CHANGE_TERRAIN: return SPELL_CHANGE_TERRAIN;
    case AI_PICK_MOVE_FORTRESS: return SPELL_MOVE_FORTRESS;
    case AI_PICK_EARTH_GATE: return SPELL_EARTH_GATE;
    case AI_PICK_GAIAS_BLESSING: return SPELL_GAIAS_BLESSING;
    case AI_PICK_FLYING_FORTRESS: return SPELL_FLYING_FORTRESS;
    case AI_PICK_WALL_OF_FIRE: return SPELL_WALL_OF_FIRE;
    case AI_PICK_HEAVENLY_LIGHT: return SPELL_HEAVENLY_LIGHT;
    case AI_PICK_STREAM_OF_LIFE: return SPELL_STREAM_OF_LIFE;
    case AI_PICK_INSPIRATIONS: return SPELL_INSPIRATIONS;
    case AI_PICK_PROSPERITY: return SPELL_PROSPERITY;
    case AI_PICK_ASTRAL_GATE: return SPELL_ASTRAL_GATE;
    case AI_PICK_DARK_RITUALS: return SPELL_DARK_RITUALS;
    case AI_PICK_CLOUD_OF_SHADOW: return SPELL_CLOUD_OF_SHADOW;
    case AI_PICK_SPELL_WARD: return SPELL_SPELL_WARD;
    case AI_PICK_CONSECRATION: return SPELL_CONSECRATION;
    case AI_PICK_WALL_OF_DARKNESS: return SPELL_WALL_OF_DARKNESS;
    case AI_PICK_ALTAR_OF_BATTLE: return SPELL_ALTAR_OF_BATTLE;
    }
    return SPELL_NONE;
}

/* Returns 1 if any wizard, the asking one included, has Evil Omens, which hinders Life spells, else 0. */
int far AI_Life_Spells_Opposed(void)
{
    int player;

    for (player = 0; player < num_players; player++)
        if (wizard_records[player].enchantments[GLOBAL_EVIL_OMENS] != 0)
            return 1;
    return 0;
}

/* Returns 1 if any wizard, the asking one included, has Tranquility or Nature's Wrath, which hinder Chaos
   spells, else 0. */
int far AI_Chaos_Spells_Opposed(void)
{
    int player;

    for (player = 0; player < num_players; player++) {
        if (wizard_records[player].enchantments[GLOBAL_TRANQUILITY] != 0)
            return 1;
        if (wizard_records[player].enchantments[GLOBAL_NATURES_WRATH] != 0)
            return 1;
    }
    return 0;
}

/* Returns 1 if any wizard, the asking one included, has Life Force or Nature's Wrath, which hinder Death
   spells, else 0. */
int far AI_Death_Spells_Opposed(void)
{
    int player;

    for (player = 0; player < num_players; player++) {
        if (wizard_records[player].enchantments[GLOBAL_LIFE_FORCE] != 0)
            return 1;
        if (wizard_records[player].enchantments[GLOBAL_NATURES_WRATH] != 0)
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
        if (wizard_records[player].enchantments[GLOBAL_EVIL_OMENS] != 0)
            return 1;
    return 0;
}

/* Returns the Disenchant the player knows, Disenchant True before Disenchant Area, else 0. */
int far AI_Pick_Disenchant(int player)
{
    char *spell_status;  /* by spell number */

    spell_status = wizard_records[player].spell_status[0] - 1;
    if (spell_status[SPELL_DISENCHANT_TRUE] == SPELL_STATUS_KNOWN)
        return SPELL_DISENCHANT_TRUE;
    if (spell_status[SPELL_DISENCHANT_AREA] == SPELL_STATUS_KNOWN)
        return SPELL_DISENCHANT_AREA;
    return SPELL_NONE;
}

/* Returns the Disjunction the player knows, Disjunction True before Disjunction, else 0.
   Changed in CP 1.60 (W234AI): the computer picks Spell Binding first, before Disjunction True and
   Disjunction. */
int far AI_Pick_Disjunction(int player)
{
    char *spell_status;  /* by spell number */

    spell_status = wizard_records[player].spell_status[0] - 1;
    if (spell_status[SPELL_DISJUNCTION_TRUE] == SPELL_STATUS_KNOWN)
        return SPELL_DISJUNCTION_TRUE;
    if (spell_status[SPELL_DISJUNCTION] == SPELL_STATUS_KNOWN)
        return SPELL_DISJUNCTION;
    return SPELL_NONE;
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
        if (city_list[i].owner == player && city_list[i].buildings[BUILDING_CITY_WALLS] == NOT_BUILT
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
            if (y >= MAP_HEIGHT)
                continue;
            for (dx = -2; dx < 3; dx++) {
                x = city_list[i].x + dx;
                if (x < 0)
                    x += MAP_WIDTH;
                if (x >= MAP_WIDTH)
                    x -= MAP_WIDTH;
                /* BUG: the computer may Transmute its Gems into Coal or its Mithril Ore into Silver
                   Ore, or waste the spell on Adamantium Ore or Crysx Crystals, which it leaves as
                   they are. The test is meant for minerals 1 to 3, Iron Ore, Coal and Silver Ore,
                   but its bit tests take any square_terrain_specials with bit 0 or 1 set. */
                if ((square_terrain_specials[plane][y][x] & 2 || square_terrain_specials[plane][y][x] & 1
                    || square_terrain_specials[plane][y][x] & 3)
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
            if (y >= MAP_HEIGHT)
                continue;
            for (dx = -2; dx < 3; dx++) {
                x = city_list[i].x + dx;
                if (x < 0)
                    x += MAP_WIDTH;
                if (x >= MAP_WIDTH)
                    x -= MAP_WIDTH;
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
    /* LATENT BUG: when a computer wizard's fortress city was razed, whether its Spell of Return
       brings it back would depend on an unrelated strength, and it could fail though its cities are
       guarded. No city stands at the old fortress then, so fortress_city is never set; but the word
       it then indexes is no city's entry and holds less than any guard's strength (under 7), so
       the wizard still returns to its strongest guarded city. */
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
    /* BUG: the computer never gives itself a Flying Fortress: it aims the spell only at a fortress
       city that already has it. The test of city_spells[CITY_SPELL_FLYING_FORTRESS] is the wrong way round. Fixed in CP
       1.60 (W235AI). */
    if (city_list[fortress_city].city_spells[CITY_SPELL_FLYING_FORTRESS] == 0)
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
        if (city_list[i].owner == player && city_list[i].city_spells[CITY_SPELL_EARTH_GATE] == 0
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
        if (city_list[i].owner == player && city_list[i].city_spells[CITY_SPELL_GAIAS_BLESSING] == 0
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
        if (city_list[i].owner == player && city_list[i].city_spells[CITY_SPELL_WALL_OF_FIRE] == 0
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
        if (city_list[i].owner == player && city_list[i].city_spells[CITY_SPELL_WALL_OF_DARKNESS] == 0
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
        if (city_list[i].owner == player && city_list[i].city_spells[CITY_SPELL_HEAVENLY_LIGHT] == 0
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
        if (city_list[i].owner == player && city_list[i].city_spells[CITY_SPELL_ALTAR_OF_BATTLE] == 0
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
        if (city_list[i].owner == player && city_list[i].city_spells[CITY_SPELL_STREAM_OF_LIFE] == 0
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
        if (city_list[i].owner == player && city_list[i].city_spells[CITY_SPELL_INSPIRATIONS] == 0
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
        if (city_list[i].owner == player && city_list[i].city_spells[CITY_SPELL_PROSPERITY] == 0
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
        if (city_list[i].owner == owner && city_list[i].city_spells[CITY_SPELL_ASTRAL_GATE] == 0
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
        if (city_list[i].owner == owner && city_list[i].city_spells[CITY_SPELL_DARK_RITUALS] == 0
            && (city_list[i].buildings[BUILDING_TEMPLE] == BUILT || city_list[i].buildings[BUILDING_TEMPLE] == REPLACED)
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
        if (city_list[i].owner == owner && city_list[i].city_spells[CITY_SPELL_CLOUD_OF_SHADOW] == 0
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
 * the human player's first realm, else second, else one time in 10 a random ward.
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
    human_primary = wizard_records[PLAYER_HUMAN].primary_realm;
    human_secondary = wizard_records[PLAYER_HUMAN].secondary_realm;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner != owner)
            continue;
        if (ai_city_own_value[i] <= max_value)
            continue;
        if (human_primary == REALM_NATURE && city_list[i].city_spells[CITY_SPELL_NATURE_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_NATURE;
        } else if (human_primary == REALM_CHAOS && city_list[i].city_spells[CITY_SPELL_CHAOS_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_CHAOS;
        } else if (human_primary == REALM_SORCERY && city_list[i].city_spells[CITY_SPELL_SORCERY_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_SORCERY;
        } else if (human_primary == REALM_DEATH && city_list[i].city_spells[CITY_SPELL_DEATH_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_DEATH;
        } else if (human_primary == REALM_LIFE && city_list[i].city_spells[CITY_SPELL_LIFE_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_LIFE;
        } else if (human_secondary == REALM_NATURE && city_list[i].city_spells[CITY_SPELL_NATURE_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_NATURE;
        } else if (human_secondary == REALM_CHAOS && city_list[i].city_spells[CITY_SPELL_CHAOS_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_CHAOS;
        } else if (human_secondary == REALM_SORCERY && city_list[i].city_spells[CITY_SPELL_SORCERY_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_SORCERY;
        } else if (human_secondary == REALM_DEATH && city_list[i].city_spells[CITY_SPELL_DEATH_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_DEATH;
        } else if (human_secondary == REALM_LIFE && city_list[i].city_spells[CITY_SPELL_LIFE_WARD] == 0) {
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = REALM_LIFE;
        } else if (Roll_Die(10) == 1) {
            /* BUG: the computer may cast Spell Ward for a ward the city already has, wasting the
               spell. The random ward, Roll_Die(5) - 1, is not checked against the city's
               city_spells. */
            best_city = i;
            max_value = ai_city_own_value[i];
            ward = Roll_Die(NUM_BOOK_REALMS) - 1;
        }
    }
    if (best_city == -1)
        return 0;
    *city = best_city;
    *realm = ward;
    return 1;
}

/*
 * The computer wizard's Consecration target: when the human player's first or second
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
    human_primary = wizard_records[PLAYER_HUMAN].primary_realm;
    human_secondary = wizard_records[PLAYER_HUMAN].secondary_realm;
    if (human_primary == REALM_DEATH || human_secondary == REALM_DEATH || human_primary == REALM_CHAOS
        || human_secondary == REALM_CHAOS || Roll_Die(10) == 1)
        for (i = 0; i < city_count; i++)
            if (city_list[i].owner == owner && ai_city_own_value[i] > max_value
                && city_list[i].city_spells[CITY_SPELL_CONSECRATION] == 0) {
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
    /* LATENT BUG: Create Artifact, Summon Champion, Spell of Mastery and Spell of Return would never
       be listed. The loop stops before SPELL_CREATE_ARTIFACT ; nothing calls
       Unused_Debug_List_Known_Spells. */
    for (spell = SPELL_NONE; spell < SPELL_CREATE_ARTIFACT; spell++) {
        if (spell_status[spell] == SPELL_STATUS_KNOWN) {
            Far_String_Copy(near_buffer, 0, spell_data[spell].name);
            Draw_Debug_String(20, row, near_buffer);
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
    Far_String_Copy(near_buffer, 0, spell_data[spell].name);
    strcat(near_buffer, " could not be found for CP.");
    Quit_With_Message(near_buffer);
}

/* Each turn a computer wizard cancels its Enchantments that work against its own realms (Eternal Night
   unless Death, Evil Omens if Life or Nature, Chaos Surge unless Chaos, Tranquility if Chaos, Life Force
   if Death), and all of them once its mana runs out.
   Changed in CP 1.60 (IW145): running out of mana no longer cancels all the computer's
   enchantments, and it cancels Evil Omens when the human player has Life or Nature
   books.
   Changed in CP 1.60 (W237AI): the computer cancels its Time Stop once its mana falls below 1424,
   not only at 0, clearing its caster, and no longer cancels Suppress Magic.
   Changed in CP 1.60 (W294AI): each turn it also has the computer wizard re-equip its heroes from
   their items and vault (AI_Distribute_Hero_Items). */
void far AI_Cancel_Harmful_Enchantments(int player)
{
    /* BUG: a computer wizard can pay for an Enchantment only to cancel it the same turn, again and
       again: a Death and Nature wizard its Evil Omens, a Life and Chaos wizard its Tranquility.
       AI_Pick_Opposing_Enchantment and AI_Pick_Enchantment choose these spells without the tests of
       the wizard's own realms made here. */
    /* Eternal Night */
    if (wizard_records[player].enchantments[GLOBAL_ETERNAL_NIGHT] != 0
        && wizard_records[player].primary_realm != REALM_DEATH
        && wizard_records[player].secondary_realm != REALM_DEATH)
        wizard_records[player].enchantments[GLOBAL_ETERNAL_NIGHT] = 0;
    /* Evil Omens */
    if (wizard_records[player].enchantments[GLOBAL_EVIL_OMENS] != 0 &&
        (wizard_records[player].primary_realm == REALM_LIFE || wizard_records[player].secondary_realm == REALM_LIFE ||
         wizard_records[player].primary_realm == REALM_NATURE
         || wizard_records[player].secondary_realm == REALM_NATURE))
        wizard_records[player].enchantments[GLOBAL_EVIL_OMENS] = 0;
    /* Chaos Surge */
    if (wizard_records[player].enchantments[GLOBAL_CHAOS_SURGE] != 0
        && wizard_records[player].primary_realm != REALM_CHAOS
        && wizard_records[player].secondary_realm != REALM_CHAOS)
        wizard_records[player].enchantments[GLOBAL_CHAOS_SURGE] = 0;
    /* Tranquility */
    if (wizard_records[player].enchantments[GLOBAL_TRANQUILITY] != 0
        && (wizard_records[player].primary_realm == REALM_CHAOS
        || wizard_records[player].secondary_realm == REALM_CHAOS))
        wizard_records[player].enchantments[GLOBAL_TRANQUILITY] = 0;
    /* Life Force */
    if (wizard_records[player].enchantments[GLOBAL_LIFE_FORCE] != 0
        && (wizard_records[player].primary_realm == REALM_DEATH
        || wizard_records[player].secondary_realm == REALM_DEATH))
        wizard_records[player].enchantments[GLOBAL_LIFE_FORCE] = 0;
    if (wizard_records[player].mana == 0) {
        /* BUG: a computer wizard's Time Stop can go on after it is cancelled here, when the wizard
           turns gold into mana next. time_stop_player is not cleared, so time stays stopped until
           that mana runs out too. Fixed in CP 1.60 (W237AI). */
        /* one statement each, not a loop: the code clears the 24 one by one */
        wizard_records[player].enchantments[GLOBAL_ETERNAL_NIGHT] = 0;
        wizard_records[player].enchantments[GLOBAL_EVIL_OMENS] = 0;
        wizard_records[player].enchantments[GLOBAL_ZOMBIE_MASTERY] = 0;
        wizard_records[player].enchantments[GLOBAL_AURA_OF_MAJESTY] = 0;
        wizard_records[player].enchantments[GLOBAL_WIND_MASTERY] = 0;
        wizard_records[player].enchantments[GLOBAL_SUPPRESS_MAGIC] = 0;
        wizard_records[player].enchantments[GLOBAL_TIME_STOP] = 0;
        wizard_records[player].enchantments[GLOBAL_NATURE_AWARENESS] = 0;
        wizard_records[player].enchantments[GLOBAL_NATURES_WRATH] = 0;
        wizard_records[player].enchantments[GLOBAL_HERB_MASTERY] = 0;
        wizard_records[player].enchantments[GLOBAL_CHAOS_SURGE] = 0;
        wizard_records[player].enchantments[GLOBAL_DOOM_MASTERY] = 0;
        wizard_records[player].enchantments[GLOBAL_GREAT_WASTING] = 0;
        wizard_records[player].enchantments[GLOBAL_METEOR_STORM] = 0;
        wizard_records[player].enchantments[GLOBAL_ARMAGEDDON] = 0;
        wizard_records[player].enchantments[GLOBAL_TRANQUILITY] = 0;
        wizard_records[player].enchantments[GLOBAL_LIFE_FORCE] = 0;
        wizard_records[player].enchantments[GLOBAL_CRUSADE] = 0;
        wizard_records[player].enchantments[GLOBAL_JUST_CAUSE] = 0;
        wizard_records[player].enchantments[GLOBAL_HOLY_ARMS] = 0;
        wizard_records[player].enchantments[GLOBAL_PLANAR_SEAL] = 0;
        wizard_records[player].enchantments[GLOBAL_CHARM_OF_LIFE] = 0;
        wizard_records[player].enchantments[GLOBAL_DETECT_MAGIC] = 0;
        wizard_records[player].enchantments[GLOBAL_AWARENESS] = 0;
    }
}

/*
 * The computer player's target city for a city spell: for its own city the
 * spell's own picker; for an enemy city (a curse, Earthquake or Call the Void) the city it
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

    if (target_kind == TARGET_FRIENDLY_CITY) {
        switch (spell) {
        case SPELL_WALL_OF_DARKNESS: return AI_Find_Wall_Of_Darkness_City(player, city);
        case SPELL_WALL_OF_STONE: return AI_Find_Wall_Of_Stone_City(player, city);
        case SPELL_MOVE_FORTRESS: return AI_Find_Move_Fortress_City(player, city);
        case SPELL_EARTH_GATE: return AI_Find_Earth_Gate_City(player, city);
        case SPELL_FLYING_FORTRESS: return AI_Find_Flying_Fortress_City(player, city);
        case SPELL_WALL_OF_FIRE: return AI_Find_Wall_Of_Fire_City(player, city);
        case SPELL_HEAVENLY_LIGHT: return AI_Find_Heavenly_Light_City(player, city);
        case SPELL_ALTAR_OF_BATTLE: return AI_Find_Altar_Of_Battle_City(player, city);
        case SPELL_INSPIRATIONS: return AI_Find_Inspirations_City(player, city);
        case SPELL_STREAM_OF_LIFE: return AI_Find_Stream_Of_Life_City(player, city);
        case SPELL_ASTRAL_GATE: return AI_Pick_Astral_Gate_City(player, city);
        case SPELL_PROSPERITY: return AI_Find_Prosperity_City(player, city);
        case SPELL_CONSECRATION: return AI_Pick_Consecration_City(player, city);
        case SPELL_CLOUD_OF_SHADOW: return AI_Pick_Cloud_Of_Shadow_City(player, city);
        case SPELL_SUMMONING_CIRCLE: return AI_Pick_Summoning_Circle_City(player, city);
        case SPELL_DARK_RITUALS: return AI_Pick_Dark_Rituals_City(player, city);
        case SPELL_GAIAS_BLESSING: return AI_Find_Gaias_Blessing_City(player, city);
        default: AI_Quit_Spell_Not_Found(spell);
        }
    } else if (target_kind == TARGET_ENEMY_CITY) {
        if (spell == SPELL_EARTHQUAKE || spell == SPELL_CHAOS_RIFT || spell == SPELL_CALL_THE_VOID)
            death_curse = 0;
        else if (spell == SPELL_EVIL_PRESENCE || spell == SPELL_CURSED_LANDS || spell == SPELL_PESTILENCE
            || spell == SPELL_FAMINE)
            death_curse = 1;
        else
            AI_Quit_Spell_Not_Found(spell);
        best_city = -1;
        max_value = 0;
        for (i = 0; i < city_count; i++) {
            if (ai_city_enemy_value[i] > max_value && city_list[i].owner != PLAYER_NEUTRAL
                && city_list[i].city_spells[CITY_SPELL_CONSECRATION] == 0
                && ((death_curse == 0 && city_list[i].city_spells[CITY_SPELL_CHAOS_WARD] == 0)
                    || (death_curse == 1 && city_list[i].city_spells[CITY_SPELL_DEATH_WARD] == 0))
                /* BUG: the computer casts Evil Presence only on cities of a wizard with Death
                   spell books, the one owner it does not harm: their Shrines, Temples, Parthenons
                   and Cathedrals still calm unrest, so the curse is wasted. The test of
                   spell_books[REALM_DEATH] is the wrong way round: City_Rebels takes the religious
                   buildings' calm only from an owner without Death books, and the human player's
                   casting refuses an owner with them. Fixed in CP 1.60 (W219FIX). */
                && (spell != SPELL_EVIL_PRESENCE || wizard_records[city_list[i].owner].spell_books[REALM_DEATH] != 0)
                && Far_Test_Bit(player, &city_list[i].known_to_wizards) != 0) {
                has_curse = 0;
                switch (spell) {
                case SPELL_EARTHQUAKE: break;
                case SPELL_CHAOS_RIFT:
                    if (city_list[i].city_spells[CITY_SPELL_CHAOS_RIFT] != 0)
                        has_curse = 1;
                    break;
                case SPELL_CALL_THE_VOID: break;
                case SPELL_EVIL_PRESENCE:
                    if (city_list[i].city_spells[CITY_SPELL_EVIL_PRESENCE] != 0)
                        has_curse = 1;
                    break;
                case SPELL_CURSED_LANDS:
                    if (city_list[i].city_spells[CITY_SPELL_CURSED_LANDS] != 0)
                        has_curse = 1;
                    break;
                case SPELL_PESTILENCE:
                    if (city_list[i].city_spells[CITY_SPELL_PESTILENCE] != 0)
                        has_curse = 1;
                    break;
                case SPELL_FAMINE:
                    if (city_list[i].city_spells[CITY_SPELL_FAMINE] != 0)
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
 * The computer player's target unit for a unit spell: passes the spell's
 * enchantment bit and limits to AI_Pick_Unit_Enchantment_Target, which stores the unit in *unit.
 * Returns 1 if it found one, else 0; Blur is never cast. Chaos Channels and Lycanthropy, whose
 * special routines call it too, pass no bit; Word of Recall, which Cast_Word_Of_Recall passes,
 * is not listed, so for it the routine quits (AI_Quit_Spell_Not_Found) or returns 0.
 */
int far AI_Pick_Unit_Spell_Target(int target_kind, int *unit, int spell, int player)
{
    if (target_kind == TARGET_FRIENDLY_UNIT) {
        switch (spell) {
        case SPELL_RESIST_ELEMENTS:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_RESIST_ELEMENTS, unit, 0, 0, 0, 0,
                0);
        case SPELL_STONE_SKIN:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_STONE_SKIN, unit, 0, 0, 0, 0, 0);
        case SPELL_WATER_WALKING:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_WATER_WALKING, unit, 0, 0, 0, 1, 0);
        case SPELL_PATH_FINDING:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_PATH_FINDING, unit, 0, 0, 0, 0, 0);
        case SPELL_ELEMENTAL_ARMOR:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_ELEMENTAL_ARMOR, unit, 0, 0, 0, 0,
                0);
        case SPELL_IRON_SKIN:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_IRON_SKIN, unit, 0, 0, 0, 0, 0);
        case SPELL_REGENERATION:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_REGENERATION, unit, 0, 0, 0, 0, 0);
        case SPELL_RESIST_MAGIC:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_RESIST_MAGIC, unit, 0, 0, 0, 0, 0);
        case SPELL_BLUR: return 0;
        case SPELL_FLIGHT: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_FLIGHT, unit, 0, 0, 0, 1, 0);
        case SPELL_SPELL_LOCK:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_SPELL_LOCK, unit, 0, 1, 0, 0, 0);
        case SPELL_WIND_WALKING:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_WIND_WALKING, unit, 0, 0, 0, 0, 0);
        case SPELL_MAGIC_IMMUNITY:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_MAGIC_IMMUNITY, unit, 0, 0, 0, 0, 0);
        case SPELL_INVISIBILITY:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_INVISIBILITY, unit, 0, 0, 0, 0, 0);
        case SPELL_CHAOS_CHANNELS: return AI_Pick_Unit_Enchantment_Target(player, 0L, unit, 1, 0, 0, 0, 0);
        case SPELL_ELDRITCH_WEAPON:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_ELDRITCH_WEAPON, unit, 1, 0, 0, 0,
                0);
        case SPELL_IMMOLATION:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_IMMOLATION, unit, 0, 0, 0, 0, 0);
        case SPELL_HOLY_WEAPON:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_HOLY_WEAPON, unit, 1, 0, 0, 0, 0);
        case SPELL_GIANT_STRENGTH:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_GIANT_STRENGTH, unit, 1, 0, 0, 0, 0);
        case SPELL_BLESS: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_BLESS, unit, 0, 0, 0, 0, 0);
        case SPELL_ENDURANCE:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_ENDURANCE, unit, 0, 0, 0, 0, 0);
        case SPELL_HOLY_ARMOR:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_HOLY_ARMOR, unit, 0, 0, 0, 0, 0);
        case SPELL_HEROISM: return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_HEROISM, unit, 0, 0, 0, 0, 0);
        case SPELL_TRUE_SIGHT:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_TRUE_SIGHT, unit, 0, 0, 0, 0, 0);
        case SPELL_INVULNERABILITY:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_INVULNERABILITY, unit, 0, 0, 0, 0,
                0);
        case SPELL_PLANAR_TRAVEL:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_PLANAR_TRAVEL, unit, 0, 0, 0, 1, 0);
        case SPELL_LIONHEART:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_LIONHEART, unit, 0, 0, 0, 0, 0);
        case SPELL_RIGHTEOUSNESS:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_RIGHTEOUSNESS, unit, 0, 0, 0, 0, 0);
        case SPELL_CLOAK_OF_FEAR:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_CLOAK_OF_FEAR, unit, 0, 0, 0, 0, 0);
        case SPELL_LYCANTHROPY: return AI_Pick_Unit_Enchantment_Target(player, 0L, unit, 1, 0, 1, 0, 0);
        /* BUG: a computer wizard may cast Black Channels on a fantastic unit, which the human player's
           casting refuses. no_fantastic is passed as 0. */
        case SPELL_BLACK_CHANNELS:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_BLACK_CHANNELS, unit, 0, 0, 0, 0, 0);
        case SPELL_WRAITH_FORM:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_WRAITH_FORM, unit, 0, 0, 0, 0, 0);
        case SPELL_FLAME_BLADE:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_FLAME_BLADE, unit, 1, 0, 0, 0, 0);
        case SPELL_GUARDIAN_WIND:
            return AI_Pick_Unit_Enchantment_Target(player, ENCHANTMENT_GUARDIAN_WIND, unit, 0, 0, 0, 0, 0);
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
   units, fantastic_only all others, above_swordsmen unit types up to UNIT_BARBARIAN_SWORDSMEN (the heroes,
   the ships, the Catapult and the first two Barbarian units); movement_spell (Water Walking, Flight, Planar Travel)
   admits Floating Island and rates units whose type flies or swims at 0. */
int far AI_Pick_Unit_Enchantment_Target(int player, long enchantment_bit, int *unit, int no_fantastic,
    int fantastic_only, int above_swordsmen, int movement_spell, int unused)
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
            if (ai_own_groups[i].x == (int)wizard_fortresses[player].x
                && ai_own_groups[i].y == (int)wizard_fortresses[player].y
                && ai_own_groups[i].plane == (int)wizard_fortresses[player].plane)
                group = i;
    best = -1;
    max = 0;
    /* BUG: a computer wizard with no group outside its cities and none at its fortress may cast its
       unit spell on any unit, even another wizard's, at a stray square. group is not checked for
       -1, so the square is read from the bytes before ai_own_groups, and the units' owner is not
       checked either. Fixed in CP 1.60 (W303AI). */
    for (i = 0; i < unit_count; i++) {
        if (unit_list[i].x != ai_own_groups[group].x)
            continue;
        if (unit_list[i].y != ai_own_groups[group].y)
            continue;
        if (unit_list[i].plane != ai_own_groups[group].plane)
            continue;
        if (no_fantastic != 0 && unit_list[i].unit_type >= UNIT_MAGIC_SPIRIT)  /* the first fantastic unit */
            continue;
        if (fantastic_only != 0 && unit_list[i].unit_type < UNIT_MAGIC_SPIRIT)
            continue;
        if (unit_types[unit_list[i].unit_type].transport_capacity != 0)
            continue;
        if (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST)
            continue;
        if (unit_types[unit_list[i].unit_type].abilities & ABILITY_MELD_WITH_NODE)
            continue;
        if (above_swordsmen != 0 && unit_list[i].unit_type <= UNIT_BARBARIAN_SWORDSMEN)
            continue;
        if (unit_list[i].enchantments & enchantment_bit)
            continue;
        if (movement_spell != 1 && unit_list[i].unit_type == UNIT_FLOATING_ISLAND)
            continue;
        value = unit_types[unit_list[i].unit_type].upkeep;
        unused_plane = unit_list[i].plane;
        if (movement_spell == 1) {
            /* BUG: the computer never casts Water Walking, Flight or Planar Travel on its Settlers,
               as this weight is meant to make it do. Units that can Create Outpost were passed over
               above, so it never applies. Fixed in CP 1.60 (W303AI). */
            if (unit_types[unit_list[i].unit_type].abilities & ABILITY_CREATE_OUTPOST)
                value *= 20;
            if (unit_types[unit_list[i].unit_type].movement_flags & ABILITY_FLYING
                || unit_types[unit_list[i].unit_type].movement_flags & ABILITY_SWIMMING)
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
 * The computer wizard's Warp Node target: picks the human player one time in 2, else
 * another wizard, stores in *node that wizard's most powerful node that is already warped (see the
 * BUGs below) and returns 1; else returns 0. Returns 0 too for a spell other than Warp Node.
 */
int far AI_Pick_Warp_Node_Target(int *node, int spell)
{
    int target_wizard;
    int max_power;
    int best_node;
    int i;

    if (spell != SPELL_WARP_NODE || ai_num_hostile_wizards == 0)
        return 0;
    if (Roll_Die(2) == 1)
        target_wizard = PLAYER_HUMAN;
    else
        /* BUG: the computer may aim Warp Node at a wizard it is not hostile to, or at its own
           nodes. The roll, 1 to ai_num_hostile_wizards, is taken as a wizard number instead of
           ai_hostile_wizards[roll - 1] (as AI_Pick_Wizard_Spell_Target does). Fixed in CP 1.60
           (W510AI). */
        target_wizard = Roll_Die(ai_num_hostile_wizards);
    best_node = -1;
    max_power = 0;
    for (i = 0; i < NUM_NODES; i++)
        /* BUG: the computer's Warp Node never warps a fresh node, only one already warped, to no
           effect. The test takes only nodes with NODE_WARPED, which Warp Node sets and the human
           player's own casting refuses. Fixed in CP 1.60 (W510AI). */
        if (magic_nodes[i].owner == target_wizard && magic_nodes[i].power > max_power
            && (magic_nodes[i].flags & NODE_WARPED) == 1) {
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
    /* BUG: the computer's Disjunction never ends the Enchantments it rates highest: Suppress
       Magic, and those that work against its realms, as Tranquility against a Chaos wizard.
       weights is signed char, as the code compares it, so the weights of 200 and 250 wrap below 0
       and never win. Fixed in CP 1.60 (W238FIX). */
    char weights[NUM_PLAYERS][NUM_GLOBAL_ENCHANTMENTS + 1];

    for (i = 0; i < NUM_PLAYERS; i++)
        for (j = 0; j < NUM_GLOBAL_ENCHANTMENTS + 1; j++)
            weights[i][j] = 0;
    other = 0;
    if (spell == SPELL_SPELL_BINDING) {
        for (i = 0; i < num_players; i++) {
            if (i == player)
                continue;
            other = i;
            if (wizard_records[other].enchantments[GLOBAL_ETERNAL_NIGHT] != 0) {
                if (wizard_records[player].primary_realm == REALM_DEATH
                    || wizard_records[player].secondary_realm == REALM_DEATH)
                    weights[other][GLOBAL_ETERNAL_NIGHT] = 30;
                else
                    weights[other][GLOBAL_ETERNAL_NIGHT] = 100;
            }
            if (wizard_records[other].enchantments[GLOBAL_EVIL_OMENS] != 0)
                weights[other][GLOBAL_EVIL_OMENS] = 10;
            if (wizard_records[other].enchantments[GLOBAL_ZOMBIE_MASTERY] != 0)
                weights[other][GLOBAL_ZOMBIE_MASTERY] = 50;
            if (wizard_records[other].enchantments[GLOBAL_AURA_OF_MAJESTY] != 0)
                weights[other][GLOBAL_AURA_OF_MAJESTY] = 20;
            if (wizard_records[other].enchantments[GLOBAL_WIND_MASTERY] != 0)
                weights[other][GLOBAL_WIND_MASTERY] = 15;
            if (wizard_records[other].enchantments[GLOBAL_SUPPRESS_MAGIC] != 0)
                weights[other][GLOBAL_SUPPRESS_MAGIC] = 100;
            if (wizard_records[other].enchantments[GLOBAL_TIME_STOP] != 0)
                weights[other][GLOBAL_TIME_STOP] = 10;
            if (wizard_records[other].enchantments[GLOBAL_NATURE_AWARENESS] != 0)
                weights[other][GLOBAL_NATURE_AWARENESS] = 10;
            if (wizard_records[other].enchantments[GLOBAL_NATURES_WRATH] != 0)
                weights[other][GLOBAL_NATURES_WRATH] = 20;
            if (wizard_records[other].enchantments[GLOBAL_HERB_MASTERY] != 0)
                weights[other][GLOBAL_HERB_MASTERY] = 20;
            if (wizard_records[other].enchantments[GLOBAL_CHAOS_SURGE] != 0) {
                if (wizard_records[player].primary_realm == REALM_CHAOS
                    || wizard_records[player].secondary_realm == REALM_CHAOS)
                    weights[other][GLOBAL_CHAOS_SURGE] = 30;
                else
                    weights[other][GLOBAL_CHAOS_SURGE] = 100;
            }
            if (wizard_records[other].enchantments[GLOBAL_DOOM_MASTERY] != 0)
                weights[other][GLOBAL_DOOM_MASTERY] = 50;
            if (wizard_records[other].enchantments[GLOBAL_GREAT_WASTING] != 0)
                weights[other][GLOBAL_GREAT_WASTING] = 20;
            if (wizard_records[other].enchantments[GLOBAL_METEOR_STORM] != 0)
                weights[other][GLOBAL_METEOR_STORM] = 30;
            if (wizard_records[other].enchantments[GLOBAL_ARMAGEDDON] != 0)
                weights[other][GLOBAL_ARMAGEDDON] = 40;
            if (wizard_records[other].enchantments[GLOBAL_TRANQUILITY] != 0)
                weights[other][GLOBAL_TRANQUILITY] = 30;
            if (wizard_records[other].enchantments[GLOBAL_LIFE_FORCE] != 0)
                weights[other][GLOBAL_LIFE_FORCE] = 30;
            if (wizard_records[other].enchantments[GLOBAL_CRUSADE] != 0)
                weights[other][GLOBAL_CRUSADE] = 20;
            if (wizard_records[other].enchantments[GLOBAL_JUST_CAUSE] != 0)
                weights[other][GLOBAL_JUST_CAUSE] = 15;
            if (wizard_records[other].enchantments[GLOBAL_HOLY_ARMS] != 0)
                weights[other][GLOBAL_HOLY_ARMS] = 30;
            if (wizard_records[other].enchantments[GLOBAL_PLANAR_SEAL] != 0)
                weights[other][GLOBAL_PLANAR_SEAL] = 10;
            if (wizard_records[other].enchantments[GLOBAL_CHARM_OF_LIFE] != 0)
                weights[other][GLOBAL_CHARM_OF_LIFE] = 60;
            if (wizard_records[other].enchantments[GLOBAL_DETECT_MAGIC] != 0)
                weights[other][GLOBAL_DETECT_MAGIC] = 1;
            if (wizard_records[other].enchantments[GLOBAL_AWARENESS] != 0)
                weights[other][GLOBAL_AWARENESS] = 1;
        }
        best_enchantment = -1;
        best_wizard = PLAYER_NONE;
        max_weight = 0;
        for (other = 0; other < NUM_PLAYERS; other++)
            for (i = 0; i < NUM_GLOBAL_ENCHANTMENTS + 1; i++)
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
    } else if (spell == SPELL_DISJUNCTION || spell == SPELL_DISJUNCTION_TRUE) {
        for (i = 0; i < num_players; i++) {
            if (i == player)
                continue;
            other = i;
            if (wizard_records[other].enchantments[GLOBAL_ETERNAL_NIGHT] != 0) {
                if (wizard_records[player].primary_realm == REALM_LIFE
                    || wizard_records[player].secondary_realm == REALM_LIFE)
                    weights[other][GLOBAL_ETERNAL_NIGHT] = 200;
                else
                    weights[other][GLOBAL_ETERNAL_NIGHT] = 50;
            }
            if (wizard_records[other].enchantments[GLOBAL_EVIL_OMENS] != 0) {
                if (wizard_records[player].primary_realm == REALM_LIFE
                    || wizard_records[player].secondary_realm == REALM_LIFE
                    || wizard_records[player].primary_realm == REALM_NATURE
                    || wizard_records[player].secondary_realm == REALM_NATURE)
                    weights[other][GLOBAL_EVIL_OMENS] = 200;
                else
                    weights[other][GLOBAL_EVIL_OMENS] = 0;
            }
            if (wizard_records[other].enchantments[GLOBAL_ZOMBIE_MASTERY] != 0)
                weights[other][GLOBAL_ZOMBIE_MASTERY] = 50;
            if (wizard_records[other].enchantments[GLOBAL_AURA_OF_MAJESTY] != 0)
                weights[other][GLOBAL_AURA_OF_MAJESTY] = 20;
            if (wizard_records[other].enchantments[GLOBAL_WIND_MASTERY] != 0)
                weights[other][GLOBAL_WIND_MASTERY] = 15;
            if (wizard_records[other].enchantments[GLOBAL_SUPPRESS_MAGIC] != 0)
                weights[other][GLOBAL_SUPPRESS_MAGIC] = 250;
            if (wizard_records[other].enchantments[GLOBAL_TIME_STOP] != 0)
                weights[other][GLOBAL_TIME_STOP] = 10;
            if (wizard_records[other].enchantments[GLOBAL_NATURE_AWARENESS] != 0)
                weights[other][GLOBAL_NATURE_AWARENESS] = 10;
            if (wizard_records[other].enchantments[GLOBAL_NATURES_WRATH] != 0) {
                if (wizard_records[player].primary_realm == REALM_DEATH
                    || wizard_records[player].secondary_realm == REALM_DEATH
                    || wizard_records[player].primary_realm == REALM_CHAOS
                    || wizard_records[player].secondary_realm == REALM_CHAOS)
                    weights[other][GLOBAL_NATURES_WRATH] = 200;
                else
                    weights[other][GLOBAL_NATURES_WRATH] = 0;
            }
            if (wizard_records[other].enchantments[GLOBAL_HERB_MASTERY] != 0) {
                if (wizard_records[player].primary_realm == REALM_DEATH)
                    weights[other][GLOBAL_HERB_MASTERY] = 0;
                else
                    weights[other][GLOBAL_HERB_MASTERY] = 50;
            }
            if (wizard_records[other].enchantments[GLOBAL_CHAOS_SURGE] != 0) {
                if (wizard_records[player].primary_realm == REALM_CHAOS
                    || wizard_records[player].secondary_realm == REALM_CHAOS)
                    weights[other][GLOBAL_CHAOS_SURGE] = 0;
                else
                    weights[other][GLOBAL_CHAOS_SURGE] = 100;
            }
            if (wizard_records[other].enchantments[GLOBAL_DOOM_MASTERY] != 0)
                weights[other][GLOBAL_DOOM_MASTERY] = 50;
            if (wizard_records[other].enchantments[GLOBAL_GREAT_WASTING] != 0)
                weights[other][GLOBAL_GREAT_WASTING] = 20;
            if (wizard_records[other].enchantments[GLOBAL_METEOR_STORM] != 0)
                weights[other][GLOBAL_METEOR_STORM] = 30;
            if (wizard_records[other].enchantments[GLOBAL_ARMAGEDDON] != 0)
                weights[other][GLOBAL_ARMAGEDDON] = 40;
            if (wizard_records[other].enchantments[GLOBAL_TRANQUILITY] != 0) {
                if (wizard_records[player].primary_realm == REALM_CHAOS
                    || wizard_records[player].secondary_realm == REALM_CHAOS)
                    weights[other][GLOBAL_TRANQUILITY] = 200;
                else
                    weights[other][GLOBAL_TRANQUILITY] = 0;
            }
            /* LATENT BUG: a computer wizard with Death spells would never end another's Life Force by
               Disjunction, though it makes those spells fizzle. The test is of REALM_CHAOS, as for
               Tranquility above, not REALM_DEATH; nothing shows it, as the 200 that either realm would
               give wraps below 0 in the signed char weights (see the BUG above), so no wizard's
               Disjunction ever picks Life Force. */
            if (wizard_records[other].enchantments[GLOBAL_LIFE_FORCE] != 0) {
                if (wizard_records[player].primary_realm == REALM_CHAOS
                    || wizard_records[player].secondary_realm == REALM_CHAOS)
                    weights[other][GLOBAL_LIFE_FORCE] = 200;
                else
                    weights[other][GLOBAL_LIFE_FORCE] = 0;
            }
            if (wizard_records[other].enchantments[GLOBAL_CRUSADE] != 0)
                weights[other][GLOBAL_CRUSADE] = 20;
            if (wizard_records[other].enchantments[GLOBAL_JUST_CAUSE] != 0)
                weights[other][GLOBAL_JUST_CAUSE] = 15;
            if (wizard_records[other].enchantments[GLOBAL_HOLY_ARMS] != 0)
                weights[other][GLOBAL_HOLY_ARMS] = 30;
            if (wizard_records[other].enchantments[GLOBAL_PLANAR_SEAL] != 0)
                weights[other][GLOBAL_PLANAR_SEAL] = 10;
            if (wizard_records[other].enchantments[GLOBAL_CHARM_OF_LIFE] != 0)
                weights[other][GLOBAL_CHARM_OF_LIFE] = 60;
            if (wizard_records[other].enchantments[GLOBAL_DETECT_MAGIC] != 0)
                weights[other][GLOBAL_DETECT_MAGIC] = 1;
            if (wizard_records[other].enchantments[GLOBAL_AWARENESS] != 0)
                weights[other][GLOBAL_AWARENESS] = 1;
        }
        best_enchantment = -1;
        best_wizard = PLAYER_NONE;
        max_weight = 0;
        for (other = 0; other < num_players; other++)
            for (i = 0; i < NUM_GLOBAL_ENCHANTMENTS + 1; i++)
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

    if (spell == SPELL_TRANSMUTE)
        return AI_Find_Transmute_Square(owner, out_x, out_y, out_plane);
    else if (spell == SPELL_CHANGE_TERRAIN)
        return AI_Find_Change_Terrain_Square(owner, out_x, out_y, out_plane);
    else if (spell == SPELL_ICE_STORM || spell == SPELL_FIRE_STORM || spell == SPELL_BLACK_WIND
        || spell == SPELL_STASIS)
        return AI_Pick_Enemy_Group_Square(owner, out_x, out_y, out_plane);
    else if (spell == SPELL_FLOATING_ISLAND)
        return AI_Pick_Floating_Island_Square(owner, out_x, out_y, out_plane);
    else if (spell == SPELL_ENCHANT_ROAD)
        return AI_Pick_Enchant_Road_Square(owner, out_x, out_y, out_plane);
    else if (spell == SPELL_DISENCHANT_TRUE || spell == SPELL_DISENCHANT_AREA)
        return AI_Pick_Disenchant_Square(owner, out_x, out_y, out_plane);
    else if (spell == SPELL_CORRUPTION || spell == SPELL_RAISE_VOLCANO)
        return AI_Pick_Enemy_Land_Square(owner, out_x, out_y, out_plane, spell);
    else if (spell == SPELL_PLANE_SHIFT)
        return AI_Pick_Plane_Shift_Square(owner, out_x, out_y, out_plane);
    else if (spell == SPELL_NATURES_CURES)
        return AI_Pick_Natures_Cures_Square(owner, out_x, out_y, out_plane);
    else
        AI_Quit_Spell_Not_Found(spell);
    unused_kind = target_kind;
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
    int j;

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
                if (city_list[j].buildings[BUILDING_CITY_WALLS] == BUILT)
                    range = 3;
                if (city_list[j].buildings[BUILDING_ORACLE] == BUILT)
                    range = 5;
                /* BUG: the computer aims Ice Storm, Fire Storm, Black Wind and Stasis at enemy groups
                   far from its cities and units and passes over ones near them. The distance is
                   measured from city_list[i], the city with the enemy group's own index (past the
                   last city once i reaches city_count), not city j, and below from unit_list[i],
                   not unit j. Fixed in CP 1.60 (W468FIX). */
                if (Wrapped_Distance(x, y, city_list[i].x, city_list[i].y, MAP_WIDTH) <= range) {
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
                        && Wrapped_Distance(x, y, unit_list[i].x, unit_list[i].y, MAP_WIDTH) <= range) {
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
    int found;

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
    /* BUG: from a city near the map's edge the computer may place its Floating Island off the
       map (x below 0 or above 59, y outside 0-39). x +- r is not wrapped round the map and y +- r
       is not kept within it, so the test reads squares of the row before or after, of the other
       plane, or words beyond either end of square_terrain. */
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
    int best;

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
                    /* BUG: the computer never casts Enchant Road at a city whose own road is
                       enchanted, however many plain roads lie around it. The test reads the city's
                       own square each time, not the square dx, dy from it. */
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
 * city with Flying Fortress, else owner's most powerful warped node, else owner's most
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
    int i;

    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == PLAYER_HUMAN && city_list[i].city_spells[CITY_SPELL_FLYING_FORTRESS] != 0
            && Roll_Die(2) == 1) {
            *out_x = city_list[i].x;
            *out_y = city_list[i].y;
            *out_plane = city_list[i].plane;
            return 1;
        }
    best_node = -1;
    max = 0;
    for (i = 0; i < NUM_NODES; i++)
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
    /* BUG: a computer wizard never disenchants its city for Pestilence alone, and casts the spell at
       something else or wastes it. AI_Pick_Spell_Kind counts Pestilence among the curses that call for
       it, but CITY_SPELL_PESTILENCE is not tested here. */
    for (i = 0; i < city_count; i++)
        if (city_list[i].owner == owner
            && (city_list[i].city_spells[CITY_SPELL_CURSED_LANDS] != 0
                || city_list[i].city_spells[CITY_SPELL_FAMINE] != 0
                || city_list[i].city_spells[CITY_SPELL_CHAOS_RIFT] != 0
                || city_list[i].city_spells[CITY_SPELL_EVIL_PRESENCE] != 0)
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
        if (unit_list[i].owner != PLAYER_HUMAN)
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
        /* BUG: the computer casts its Disenchant at a square that has nothing to do with the
           human player's unit it chose. unit_list is read at best_city, which is -1 here, not at
           best_unit, so the square comes from the bytes before the first unit. */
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
 * Changed in CP 1.60 (W441AI, W472FIX): the computer favors squares with a mineral (+100), takes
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
        if (city_list[i].owner == PLAYER_NEUTRAL)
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
            if (corner == 0 && x > 0 && x < MAP_WIDTH && y > 0 && y < MAP_HEIGHT
                && Square_Is_Land(x, y, plane) == 1 && Square_Is_Volcano(x, y, plane) == 0
                && Square_Has_Corruption(x, y, plane) == 0
                && (spell == SPELL_CORRUPTION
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
        /* BUG: the computer's Corruption or Raise Volcano may land on the other plane from the
           city it chose. *out_plane is set from plane, the plane of the last city tried, not from
           unused_best_plane, so when a later, more valuable city on the other plane gave no
           square, the plane is wrong. Fixed in CP 1.60 (W441AI). */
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
        if (city_list[i].owner == PLAYER_NEUTRAL)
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
            if (corner == 0 && x > 0 && x < MAP_WIDTH && y > 0 && y < MAP_HEIGHT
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
        /* LATENT BUG: a caller would get the square found on the plane of the last city tried,
           not of the city it lies by. *out_plane is set from plane, not unused_best_plane, as in
           AI_Pick_Enemy_Land_Square; nothing calls Unused_AI_Pick_Enemy_Flat_Square. */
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
int far AI_Pick_Plane_Shift_Square(int i, int *out_x, int *out_y, int *out_plane)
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
        if (ai_own_groups[i].plane != PLANE_ARCANUS)
            continue;
        if (strength <= best_strength)
            continue;
        if (ai_own_groups[i].flags & AI_GROUP_TRANSPORT) {
            if (Square_Is_Sailable(ai_own_groups[i].x, ai_own_groups[i].y, PLANE_MYRROR) == 1) {
                best = i;
                best_strength = strength;
            }
        } else if (Wrapped_Square_Is_Ocean_Or_Shore(ai_own_groups[i].x, ai_own_groups[i].y, PLANE_MYRROR) == 0) {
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
    if (spell == SPELL_DRAIN_POWER || spell == SPELL_SUBVERSION || spell == SPELL_CRUEL_UNMINDING
        || spell == SPELL_SPELL_BLAST) {
        *wizard = Roll_Die(2) == 1 ? ai_hostile_wizards[0] : ai_hostile_wizards[Roll_Die(ai_num_hostile_wizards) - 1];
        /* BUG: the computer casts Drain Power, Subversion and Cruel Unminding only at a wizard
           casting an overland spell that player could pay to blast, though they need none.
           Spell Blast's test is made for all four spells. Fixed in CP 1.60 (W239FIX). */
        if (wizard_records[*wizard].casting_spell == SPELL_NONE)
            return 0;
        if (spell_data[wizard_records[*wizard].casting_spell].cost
            - wizard_records[*wizard].casting_cost_left > wizard_records[player].mana - 50)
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

/* Whether owner has more cities on Myrror than the human player: 1 if so, else 0. */
int far More_Myrror_Cities_Than_Human(int owner)
{
    int i;
    int own_myrror;
    int unused_own_arcanus;
    int unused_human_arcanus;
    int human_myrror;

    unused_own_arcanus = 0;
    own_myrror = 0;
    /* BUG: whether a computer wizard weighs Planar Seal goes by whatever the stack held, not by
       the human player's cities on Myrror. unused_human_arcanus and human_myrror are never set to 0, so
       the human's cities are counted on top of it. */
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == PLAYER_HUMAN) {
            if (city_list[i].plane == PLANE_ARCANUS)
                unused_human_arcanus++;
            else
                human_myrror++;
        } else if (city_list[i].owner == owner) {
            if (city_list[i].plane == PLANE_ARCANUS)
                unused_own_arcanus++;
            else
                own_myrror++;
        }
    }
    if (own_myrror > human_myrror)
        return 1;
    return 0;
}

/* Whether square x, y of plane takes a Floating Island: 1 for ocean and shore tiles (square_terrain
   mod NUM_TERRAINS, as Square_Is_Ocean_Or_Shore), save lakes and their river mouths; else 0. */
int far Square_Takes_Floating_Island(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile >= TERRAIN_FIRST_TUNDRA_EDGE)
        return 0;
    if (tile > TERRAIN_LAST_RIVER_3)
        return 1;
    if (tile > TERRAIN_LAST_RIVER_MOUTH_2)
        return 0;
    if (tile > TERRAIN_LAST_DESERT_EDGE)
        return 1;
    if (tile > TERRAIN_LAST_RIVER_MOUTH)
        return 0;
    if (tile > TERRAIN_LAKE_MOUTH_SOUTH)
        return 1;
    if (tile > TERRAIN_LAST_SHORE)
        return 0;
    if (tile == TERRAIN_GRASSLANDS_5)
        return 0;
    if (tile == TERRAIN_LAKE)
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
    int i;

    fortress_city = -1;
    circle_city = -1;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == wizard_fortresses[owner].x && city_list[i].y == wizard_fortresses[owner].y
            && city_list[i].plane == wizard_fortresses[owner].plane)
            fortress_city = i;
        if (city_list[i].x == wizard_records[owner].summoning_circle_x
            && city_list[i].y == wizard_records[owner].summoning_circle_y
            && city_list[i].plane == wizard_records[owner].summoning_circle_plane)
            circle_city = i;
    }
    if (fortress_city == -1)
        return 0;
    if (circle_city == -1 || fortress_city != circle_city) {
        summoning_circle_countdown[owner] = Roll_Die(50) + Roll_Die(50);
        *city = fortress_city;
        return 1;
    } else {
        summoning_circle_countdown[owner] = Roll_Die(30) + 20;
        best = -100;
        best_landmass = -1;
        best_plane = PLANE_ARCANUS;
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
    int i;

    fortress_city = -1;
    circle_city = -1;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].x == wizard_fortresses[owner].x && city_list[i].y == wizard_fortresses[owner].y
            && city_list[i].plane == wizard_fortresses[owner].plane)
            fortress_city = i;
        if (city_list[i].x == wizard_records[owner].summoning_circle_x
            && city_list[i].y == wizard_records[owner].summoning_circle_y
            && city_list[i].plane == wizard_records[owner].summoning_circle_plane)
            circle_city = i;
    }
    if (fortress_city == -1 || circle_city == -1 || circle_city != fortress_city)
        return 0;
    else
        return 1;
}

/*
 * Spells to research and learn: a wizard's research choices and their cost, the spells found in lairs,
 * traded, or taken with a fortress; and what a spell does to the other wizards' relations with its
 * caster.
 */
#include "GLOBALS.H"
/* Fills the wizard's empty research choices with random spells it may research next (marking
   each SPELL_STATUS_RESEARCH_CHOICE), or with Spell of Mastery once none is left; sorts them, and after the first
   turn has the wizard pick a spell to research if it has none. Returns the number of choices,
   not counting a Spell of Mastery added here. */
int far Update_Research_Spells(int wizard)
{
    int num_slots;
    int pick;
    int num_choices;
    int realm;
    int index;
    int has_mastery;   /* Spell of Mastery known or among the choices */
    int *candidates;
    int i;

    num_slots = NUM_RESEARCH_CHOICES;
    scratch_count = 0;
    num_choices = 0;
    has_mastery = 0;
    candidates = Near_Allocate_First(200);
    List_Research_Candidates(wizard, candidates);
    if (wizard_records[wizard].spell_status[REALM_ARCANE][(SPELL_SPELL_OF_MASTERY - 1) % SPELLS_PER_REALM]
        == SPELL_STATUS_KNOWN) {
        has_mastery = 1;
    } else {
        for (i = 0; i < num_slots; i++) {
            if (wizard_records[wizard].research_spells[i] > 0) {
                num_choices++;
                if (wizard_records[wizard].research_spells[i] == SPELL_SPELL_OF_MASTERY) {
                    has_mastery = 1;
                }
            }
        }
    }
    while (num_choices < num_slots && scratch_count > 0) {
        pick = Roll_Die(scratch_count) - 1;
        num_choices++;
        for (i = 0; i < num_slots; i++) {
            if (wizard_records[wizard].research_spells[i] == 0) {
                wizard_records[wizard].research_spells[i] = candidates[pick];
                index = (candidates[pick] - 1) % SPELLS_PER_REALM;
                realm = (candidates[pick] - 1) / SPELLS_PER_REALM;
                wizard_records[wizard].spell_status[realm][index] = SPELL_STATUS_RESEARCH_CHOICE;
                List_Research_Candidates(wizard, candidates);
                break;
            }
        }
    }
    num_choices = 0;
    for (i = 0; i < num_slots; i++) {
        if (wizard_records[wizard].research_spells[i] > 0) {
            num_choices++;
        }
    }
    if (num_choices < num_slots && scratch_count == 0 && has_mastery == 0) {
        for (i = 0; i < num_slots; i++) {
            if (wizard_records[wizard].research_spells[i] == 0) {
                wizard_records[wizard].research_spells[i] = SPELL_SPELL_OF_MASTERY;
                break;
            }
        }
    }
    Sort_Research_Spells(wizard, num_choices);
    if (wizard_records[wizard].researching_spell == 0 && num_choices > 0 && game_turn > 1) {
        if (wizard == PLAYER_HUMAN) {
            Choose_Research_Spell();
        } else {
            AI_Pick_Research_Spell(wizard);
        }
        if (wizard_records[wizard].researching_spell == SPELL_SPELL_OF_MASTERY) {
            wizard_records[wizard].research_left = wizard_records[wizard].spell_of_mastery_research;
        } else {
            wizard_records[wizard].research_left = spell_data[wizard_records[wizard].researching_spell].research_cost;
        }
    }
    return num_choices;
}

/* Lists into list, counting them in scratch_count, the learnable spells the wizard may next
   pick to research: in each color realm those of its lowest rarity that has any, and of the
   Arcane spells before Spell of Mastery those of the first group (0-2, 3-7, 8-11) that has any.
   Changed in CP 1.60 (IW100): Arcane spells are offered for research only while fewer than three
   are among the research choices, unless no spell of the other realms is left to offer. */
void far List_Research_Candidates(int wizard, int *list)
{
    int realm;
    int found;
    int index;
    int rarity;

    scratch_count = 0;
    for (realm = 0; realm <= REALM_DEATH; realm++) {
        found = 0;
        for (index = 0; index < SPELLS_PER_REALM; index++) {
            if (found == 0) {
                rarity = index / SPELLS_PER_RARITY;
            }
            if (index / SPELLS_PER_RARITY > rarity) {
                break;
            }
            if (wizard_records[wizard].spell_status[realm][index] == SPELL_STATUS_LEARNABLE) {
                list[scratch_count] = realm * SPELLS_PER_REALM + index + 1;
                scratch_count++;
                found = 1;
            }
        }
    }
    found = 0;
    for (index = 0; index < SPELL_SPELL_OF_MASTERY - SPELL_MAGIC_SPIRIT; index++) {
        if (found == 1 && (index == 3 || index == 8)) {
            break;
        }
        if (wizard_records[wizard].spell_status[REALM_ARCANE][index] == SPELL_STATUS_LEARNABLE) {
            list[scratch_count] = index + SPELL_MAGIC_SPIRIT;
            scratch_count++;
            found = 1;
        }
    }
}

/* Picks a lair's treasure spell of the rarity (1 Common .. 4 Very Rare) for the player: one not yet
   known, from a random realm of its spell books, trying the next rarities its books allow when
   none is left; returns the spell, or 0 if none is found. */
int far Random_Treasure_Spell(int player, int rarity)
{
    int step;
    int spell;
    int num_realms;
    int roll;
    int found;
    int num_rarities;
    int skip[NUM_REALMS];
    int i;
    int realm;

    num_realms = 0;
    found = 0;
    /* BUG: only a wizard with Alchemy or Warlord can find an Arcane spell as a lair's treasure.
       i == 6 never holds (i == 5, Arcane, was surely meant), so Arcane counts only if
       spell_books[REALM_ARCANE], the bytes past the array (alchemy and warlord), is positive. Fixed in
       CP 1.60 (W507FIX, W329FIX). */
    for (i = 0; i < NUM_REALMS; i++) {
        if (i == 6 || wizard_records[player].spell_books[i] > 0) {
            num_realms++;
            skip[i] = 0;
        } else {
            skip[i] = 1;
        }
    }
    while (num_realms > 0 && found == 0) {
        /* the roll'th realm not skipped */
        roll = Roll_Die(num_realms);
        for (i = 0, realm = 0; roll != i; realm++) {
            if (skip[realm] == 0)
                i++;
        }
        realm--;
        if (realm == REALM_ARCANE)
            num_rarities = 3;
        else if (wizard_records[player].spell_books[realm] == 1)
            num_rarities = 2;
        else if (wizard_records[player].spell_books[realm] == 2)
            num_rarities = 3;
        else
            num_rarities = NUM_RARITIES;
        for (step = 0; step < NUM_RARITIES && found == 0; step++) {
            roll = Roll_Die(SPELLS_PER_RARITY) - 1;
            for (i = 0; i < SPELLS_PER_RARITY && found == 0; i++) {
                if (realm == REALM_ARCANE)
                    spell = Roll_Die(11) - 1;   /* any Arcane spell but Summon Champion and Spell of Mastery */
                else
                    spell = (roll + i) % SPELLS_PER_RARITY + (rarity + step - 1) % num_rarities * SPELLS_PER_RARITY;
                if (wizard_records[player].spell_status[realm][spell] != SPELL_STATUS_KNOWN) {
                    found = 1;
                    spell = realm * SPELLS_PER_REALM + spell + 1;
                }
            }
        }
        /* BUG: a lair can give no treasure spell although a realm of the wizard's books still has
           one to find. skip[realm] is set to 0, not 1: the realm tried stays in the draw while
           num_realms drops, so a later pass may try it again and never reach the last realms. */
        skip[realm] = 0;
        num_realms--;
    }
    if (found == 0)
        spell = 0;
    return spell;
}

/* The research cost of the spell for the wizard: -1 if the wizard's spell books in its realm
   cannot hold it (one book only common and uncommon spells, two up to rare), 0 if already known,
   10% less if it is among the research choices, half again more if unknown.
   Changed in CP 1.60 (IW101, W166DIPL): a spell's worth in trades and as treasure is its place in
   its realm plus 10 and five times its spell value, 5 less if it is among the research choices and
   5 more if it is unknown, at least 1, instead of its research cost. */
int far Wizard_Research_Cost(int wizard, int spell)
{
    int cost = spell_data[spell].research_cost;
    register int realm = spell_data[spell].realm;
    int index = (spell - 1) % SPELLS_PER_REALM;

    if (realm != REALM_ARCANE && wizard_records[wizard].spell_books[realm] == 0)
        return -1;
    if (realm != REALM_ARCANE && wizard_records[wizard].spell_books[realm] == 1 && index > 2 * SPELLS_PER_RARITY - 1)
        return -1;
    if (realm != REALM_ARCANE && wizard_records[wizard].spell_books[realm] == 2 && index > 3 * SPELLS_PER_RARITY - 1)
        return -1;
    if (wizard_records[wizard].spell_status[realm][index] == SPELL_STATUS_KNOWN)
        return 0;
    if (wizard_records[wizard].spell_status[realm][index] == SPELL_STATUS_RESEARCH_CHOICE)
        cost = cost - cost / 10;
    if (wizard_records[wizard].spell_status[realm][index] == SPELL_STATUS_UNKNOWN)
        cost = cost + cost / 2;
    return cost;
}

/* Lists into spells up to ten random spells, of realms both wizards have spell books in, that
   the other wizard knows and the wizard does not, costing the wizard at least min_cost to
   research; the spells to exchange in diplomacy or found in ruins. Returns their count.
   Changed in CP 1.60 (W167FIX): Spell of Mastery is never offered in a spell exchange or found as
   treasure. */
int far List_Exchange_Spells(int wizard, int other_wizard, int min_cost, unsigned char *spells)
{
    int i, cost, count, spell, index, pick;
    unsigned char list[60];
    register int realm;
    int num_listed;

    for (i = 0; i < 10; i++) spells[i] = 0;
    num_listed = 0;
    for (i = SPELL_EARTH_TO_MUD; i < SPELL_SPELL_OF_RETURN; i++) {
        realm = spell_data[i].realm;
        index = (i - 1) % SPELLS_PER_REALM;
        if (realm != REALM_ARCANE && (wizard_records[wizard].spell_books[realm] == 0 ||
            wizard_records[other_wizard].spell_books[realm] == 0)) {
            i += SPELLS_PER_REALM - 1;   /* skip the rest of the realm */
            continue;
        }
        if (wizard_records[other_wizard].spell_status[realm][index] != SPELL_STATUS_KNOWN ||
            wizard_records[wizard].spell_status[realm][index] == SPELL_STATUS_KNOWN)
            continue;
        /* BUG: late in a game, a spell exchange or a fallen wizard's ruins can corrupt the game
           when the other wizard knows more than 60 spells the wizard lacks in Arcane and the realms
           both have books in. Nothing keeps num_listed under 60, so the rest are written past
           list's end, over what else lies on the stack. Fixed in CP 1.60 (W683FIX). */
        list[num_listed++] = i;
    }
    count = 0;
    if (num_listed > 0) {
        /* 100 draws at most; a drawn entry is cleared, so it is not taken twice */
        for (i = 0; i < 100 && count < 10; i++) {
            pick = Roll_Die(num_listed) - 1;
            spell = list[pick];
            list[pick] = 0;
            if (spell == 0) continue;
            cost = Wizard_Research_Cost(wizard, spell);
            if (cost < min_cost) continue;
            realm = spell_data[spell].realm;   /* realm and index go unused here, as in the original */
            index = (spell - 1) % SPELLS_PER_REALM;
            spells[count++] = spell;
        }
    }
    return count;
}

/* After the caster casts a spell on or near a city, lowers the city owner's relations toward the
   caster (MESSAGE_WARNS_OF_CITY_SPELL) if it is a curse (Chaos Rift, Evil Presence, Cursed Lands,
   Pestilence, Famine) or a destructive spell (Earthquake, Call the Void, Corruption, Raise Volcano).
   Changed in CP 1.60 (W168DIPL): Chaos Rift, Evil Presence, Cursed Lands and Famine lower relations
   by 6 instead of 5, Pestilence by 10 instead of 8, Call the Void by 40 instead of 20, Corruption
   by 5 instead of 25 and Raise Volcano by 10 instead of 50. */
void far City_Attack_Spell_Relations(int caster, int spell, int city)
{
    switch (spell) {
    case SPELL_CHAOS_RIFT:
        Change_Relations(-5, caster, city_list[city].owner, MESSAGE_WARNS_OF_CITY_SPELL, city, spell);
        break;
    case SPELL_EVIL_PRESENCE:
        Change_Relations(-5, caster, city_list[city].owner, MESSAGE_WARNS_OF_CITY_SPELL, city, spell);
        break;
    case SPELL_CURSED_LANDS:
        Change_Relations(-5, caster, city_list[city].owner, MESSAGE_WARNS_OF_CITY_SPELL, city, spell);
        break;
    case SPELL_PESTILENCE:
        Change_Relations(-8, caster, city_list[city].owner, MESSAGE_WARNS_OF_CITY_SPELL, city, spell);
        break;
    case SPELL_FAMINE:
        Change_Relations(-5, caster, city_list[city].owner, MESSAGE_WARNS_OF_CITY_SPELL, city, spell);
        break;
    case SPELL_EARTHQUAKE:
        Change_Relations(-9, caster, city_list[city].owner, MESSAGE_WARNS_OF_CITY_SPELL, city, spell);
        break;
    case SPELL_CALL_THE_VOID:
        Change_Relations(-20, caster, city_list[city].owner, MESSAGE_WARNS_OF_CITY_SPELL, city, spell);
        break;
    case SPELL_CORRUPTION:
        Change_Relations(-25, caster, city_list[city].owner, MESSAGE_WARNS_OF_CITY_SPELL, city, spell);
        break;
    case SPELL_RAISE_VOLCANO:
        Change_Relations(-50, caster, city_list[city].owner, MESSAGE_WARNS_OF_CITY_SPELL, city, spell);
        break;
    }
}

/* Changes every other wizard's relations toward the caster for its Enchantment or its Spell of
   Mastery under way, by the spell's amount over divisor: 1 when cast or begun, then 10 a turn (2
   for Spell of Mastery). Amounts under 10 round to 0, so Wind Mastery, Doom Mastery and Holy Arms
   cost nothing in later turns.
   Changed in CP 1.60 (W169DIPL): Zombie Mastery lowers relations by 3 instead of 14, and Doom
   Mastery, Crusade and Holy Arms no longer lower them. */
void far Enchantment_Spell_Relations(int caster, int spell, int divisor)
{
    int i;

    for (i = 0; i < num_players; i++) {
        if (i == caster) {
            continue;
        }
        if (spell == SPELL_SPELL_OF_MASTERY) {
            Change_Relations(-50 / divisor, caster, i, MESSAGE_WARNS_OF_SPELL_OF_MASTERY, 0, spell);
        }
        if (spell == SPELL_ETERNAL_NIGHT) {
            Change_Relations(-12 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        /* Evil Omens, toward wizards with Life or Nature books */
        if (spell == SPELL_EVIL_OMENS && (wizard_records[i].spell_books[REALM_LIFE] > 0 ||
            wizard_records[i].spell_books[REALM_NATURE] > 0)) {
            Change_Relations(-20 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_ZOMBIE_MASTERY) {
            Change_Relations(-14 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_AURA_OF_MAJESTY) {   /* Aura of Majesty: a gain, with no message */
            Change_Relations(10 / divisor, caster, i, MESSAGE_NONE, 0, spell);
        }
        if (spell == SPELL_WIND_MASTERY) {
            Change_Relations(-4 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_SUPPRESS_MAGIC) {
            Change_Relations(-25 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        /* a change of 0, which Change_Relations ignores: these spells leave relations as they are */
        if (spell == SPELL_TIME_STOP) {
            Change_Relations(0 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_NATURE_AWARENESS) {
            Change_Relations(0 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        /* Nature's Wrath, toward wizards with Chaos or Death books */
        if (spell == SPELL_NATURES_WRATH && (wizard_records[i].spell_books[REALM_CHAOS] > 0 ||
            wizard_records[i].spell_books[REALM_DEATH] > 0)) {
            Change_Relations(-20 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_HERB_MASTERY) {
            Change_Relations(0 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        /* Chaos Surge, toward wizards with no Chaos books */
        if (spell == SPELL_CHAOS_SURGE && wizard_records[i].spell_books[REALM_CHAOS] == 0) {
            Change_Relations(-10 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_DOOM_MASTERY) {
            Change_Relations(-8 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_GREAT_WASTING) {
            Change_Relations(-20 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_METEOR_STORM) {
            Change_Relations(-15 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_ARMAGEDDON) {
            Change_Relations(-25 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        /* Tranquility, toward wizards with Chaos books */
        if (spell == SPELL_TRANQUILITY && wizard_records[i].spell_books[REALM_CHAOS] > 0) {
            Change_Relations(-20 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        /* Life Force, toward wizards with Death books */
        if (spell == SPELL_LIFE_FORCE && wizard_records[i].spell_books[REALM_DEATH] > 0) {
            Change_Relations(-20 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_CRUSADE) {
            Change_Relations(-10 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_JUST_CAUSE) {   /* Just Cause: no change */
            Change_Relations(0 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
        if (spell == SPELL_HOLY_ARMS) {
            Change_Relations(-5 / divisor, caster, i, MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT, 0, spell);
        }
    }
}

/* Insertion-sorts the wizard's first count research choices by the turns each takes to learn:
   its research cost over the wizard's research per turn with the realm's bonus (the cost itself
   where that is 0). */
void far Sort_Research_Spells(int player, int count)
{
    int realm;
    int bonus;
    int research;
    int spell;
    int index;
    int prev_turns;
    int turns;
    int realm_research[NUM_REALMS];
    int slot;

    Compute_Wizards_Power();
    /* only the research share is wanted; bonus takes the mana and skill shares */
    Distribute_Power(&bonus, &bonus, &research, player);
    /* BUG: a Conjurer's research choices are sorted out of the order of the turns they take:
       summoning spells of Nature, Sorcery, Chaos and Life rank as if without Conjurer's bonus,
       every Death and Arcane spell as if with it. Each realm's bonus is Spell_Research_Bonus's for
       the realm's first spell (realm * 40 + 1), not each choice's own; of those, only Skeletons and
       Magic Spirit are summonings. Fixed in CP 1.60 (W652FIX). */
    for (realm = 0; realm < NUM_REALMS; realm++) {
        bonus = Spell_Research_Bonus(player, realm * SPELLS_PER_REALM + 1);
        realm_research[realm] = research + (long)research * bonus / 100;
    }
    for (index = 1; index < count; index++) {
        spell = wizard_records[player].research_spells[index];
        slot = index - 1;
        prev_turns = (realm_research[spell_data[wizard_records[player].research_spells[slot]].realm] == 0)
            ? spell_data[wizard_records[player].research_spells[slot]].research_cost
            : spell_data[wizard_records[player].research_spells[slot]].research_cost
                / realm_research[spell_data[wizard_records[player].research_spells[slot]].realm];
        turns = (realm_research[spell_data[spell].realm] == 0)
            ? spell_data[spell].research_cost
            : spell_data[spell].research_cost / realm_research[spell_data[spell].realm];
        while (slot > -1 && prev_turns > turns) {
            wizard_records[player].research_spells[slot + 1] = wizard_records[player].research_spells[slot];
            slot--;
            if (slot > -1) {
                prev_turns = (realm_research[spell_data[wizard_records[player].research_spells[slot]].realm] == 0)
                    ? spell_data[wizard_records[player].research_spells[slot]].research_cost
                    : spell_data[wizard_records[player].research_spells[slot]].research_cost
                        / realm_research[spell_data[wizard_records[player].research_spells[slot]].realm];
            }
        }
        wizard_records[player].research_spells[slot + 1] = spell;
    }
}

/* Gives the wizard one more spell book of the realm: makes random unknown spells of the realm
   learnable, by the books it held before, as many of each rarity as the table below gives;
   then refills its research choices. */
void far Add_Spell_Book(int wizard, int realm)
{
    int index;
    int num_books;
    int pick;
    int new_spells[10][NUM_RARITIES];   /* by books held before, then rarity */
    int unknown[10];
    int rarity;
    int num_unknown;

    new_spells[0][0] = 3; new_spells[0][1] = 1; new_spells[0][2] = 0; new_spells[0][3] = 0;
    new_spells[1][0] = 2; new_spells[1][1] = 1; new_spells[1][2] = 1; new_spells[1][3] = 1;
    new_spells[2][0] = 1; new_spells[2][1] = 1; new_spells[2][2] = 1; new_spells[2][3] = 1;
    new_spells[3][0] = 1; new_spells[3][1] = 1; new_spells[3][2] = 1; new_spells[3][3] = 1;
    new_spells[4][0] = 1; new_spells[4][1] = 1; new_spells[4][2] = 1; new_spells[4][3] = 1;
    new_spells[5][0] = 1; new_spells[5][1] = 1; new_spells[5][2] = 1; new_spells[5][3] = 1;
    new_spells[6][0] = 1; new_spells[6][1] = 2; new_spells[6][2] = 1; new_spells[6][3] = 1;
    new_spells[7][0] = 0; new_spells[7][1] = 2; new_spells[7][2] = 1; new_spells[7][3] = 1;
    new_spells[8][0] = 0; new_spells[8][1] = 0; new_spells[8][2] = 2; new_spells[8][3] = 1;
    new_spells[9][0] = 0; new_spells[9][1] = 0; new_spells[9][2] = 2; new_spells[9][3] = 1;
    num_books = wizard_records[wizard].spell_books[realm];
    /* BUG: a wizard that came to 11 or more books of a realm through lairs gets, with its next
       book of the realm, as many of the realm's unknown spells to learn as a stray stack value
       gives. Only num_books == 10 is skipped; for 11 or more, the row of new_spells read lies
       past the table's end, and the loop counts that stack value down. Ten or more books at
       creation make every spell of the realm learnable, so then nothing is added. Fixed in
       CP 1.60 (W170FIX). */
    if (num_books != 10) {
        for (rarity = 0; rarity < NUM_RARITIES; rarity++) {
            num_unknown = 0;
            for (index = 0; index < SPELLS_PER_RARITY; index++) {
                if (wizard_records[wizard].spell_status[realm][index + rarity * SPELLS_PER_RARITY] ==
                    SPELL_STATUS_UNKNOWN) {
                    unknown[num_unknown] = index + rarity * SPELLS_PER_RARITY;
                    num_unknown++;
                }
            }
            while (num_unknown > 0 && new_spells[num_books][rarity] > 0) {
                pick = Roll_Die(num_unknown) - 1;
                wizard_records[wizard].spell_status[realm][unknown[pick]] = SPELL_STATUS_LEARNABLE;
                Near_Delete_Record(pick, unknown, sizeof(int), num_unknown);
                num_unknown--;
                new_spells[num_books][rarity]--;
            }
        }
    }
    wizard_records[wizard].spell_books[realm]++;
    Update_Research_Spells(wizard);
}

/* The wizard learns the two item-making spells, Enchant Item and Create Artifact,
   without notice. Nothing calls it. */
void far Unused_Learn_Item_Making_Spells(int wizard)
{
    Learn_Spell(wizard, SPELL_ENCHANT_ITEM, 0);
    Learn_Spell(wizard, SPELL_CREATE_ARTIFACT, 0);
}

/*
 * The wizard who took fallen_wizard's fortress learns up to two spells fallen_wizard knew and it
 * did not; the human is told what was found in the ruins. Nothing for the neutral player.
 */
int far Take_Fallen_Wizard_Spells(int wizard, int fallen_wizard)
{
    int num_spells;
    int spell;
    int found_spells[4];
    char spell_name;   /* one char, not a buffer: see the bug noted below */
    int picture;
    int pick;
    unsigned char spells[60];
    int num_found;

    if (wizard == PLAYER_NEUTRAL || fallen_wizard == PLAYER_NEUTRAL) {
        return 0;
    }
    num_spells = List_Exchange_Spells(wizard, fallen_wizard, 0, spells);
    num_found = 0;
    while (num_found < num_spells && num_found < 2) {
        pick = Roll_Die(num_spells) - 1;
        spell = spells[pick];
        if (spell != 0) {
            Learn_Spell(wizard, spell, 0);
            spells[pick] = 0;
            found_spells[num_found] = spell;
            num_found++;
        }
    }
    if (wizard == PLAYER_HUMAN) {
        Reset_Screen_Space();
        Redraw_And_Show_Main_Screen();
        Copy_Shown_Page_To_Back_Page();
        Save_Back_Page_To_Page_2();
        /* BUG: when the player finds spells in a fallen wizard's ruins, each spell's name is written
           over other game data, which can corrupt the game or end it with "Null pointer
           assignment". spell_name is a single uninitialized char, and its value, sign-extended,
           is the near address Far_String_Copy copies the name to and the message reads it back
           from: the first or last 128 bytes of the data segment, where Borland's null-pointer
           check area may lie. Fixed in CP 1.60 (W684FIX). */
        switch (num_found) {
        case 0:
            strcpy(message_buffer, "You find no new spells in the ruins.");
            break;
        case 1:
            strcpy(message_buffer, "You found a ");
            Far_String_Copy(spell_name, 0, spell_data[found_spells[0]].name);
            strcat(message_buffer, spell_name);
            strcat(message_buffer, " spell in the ruins.");
            break;
        case 2:
            strcpy(message_buffer, "You found a ");
            Far_String_Copy(spell_name, 0, spell_data[found_spells[0]].name);
            strcat(message_buffer, spell_name);
            strcat(message_buffer, " spell and a ");
            Far_String_Copy(spell_name, 0, spell_data[found_spells[1]].name);
            strcat(message_buffer, spell_name);
            strcat(message_buffer, " spell in the ruins.");
            break;
        case 3:   /* never: at most two spells are taken */
            strcpy(message_buffer, "You found a ");
            Far_String_Copy(spell_name, 0, spell_data[found_spells[0]].name);
            strcat(message_buffer, spell_name);
            strcat(message_buffer, " spell, a ");
            Far_String_Copy(spell_name, 0, spell_data[found_spells[1]].name);
            strcat(message_buffer, spell_name);
            strcat(message_buffer, " spell and a ");
            Far_String_Copy(spell_name, 0, spell_data[found_spells[2]].name);
            strcat(message_buffer, spell_name);
            strcat(message_buffer, " spell in the ruins.");
            break;
        }
        picture = Append_LBX_Entry_To_Space("Spellscr", 60, screen_space);
        Show_Realm_Notice(0, 40, NOTICE_GREEN, message_buffer, 0, picture, 0, 9, 0, 0, 0, NOTICE_CYCLE_11_COLORS, 0);
    }
    /* falls off the end with no return value; both callers ignore it */
}

#include "MOM.H"
/*
 * Fills player p1's empty f_34 slots (8) with random entries from List_Research_Candidates's list
 * (marking each 3 in f_264), else with 0xD5 when none is left and none was there; sorts them with
 * Sort_Research_Spells, picks f_262 if unset and sets f_25A from it; returns the count of filled
 * slots.
 */
int far FUN_A2C70(int p1)
{
    int n;
    int k;
    int count;
    int row;
    int col;
    int flag;
    int *list;
    int i;

    n = 8;
    g_C926 = 0;
    count = 0;
    flag = 0;
    list = Near_Allocate_First(200);
    List_Research_Candidates(p1, list);
    if (wizard_records[p1].spell_status[5][12] == 2) {
        flag = 1;
    } else {
        for (i = 0; i < n; i++) {
            if (wizard_records[p1].research_spells[i] > 0) {
                count++;
                if (wizard_records[p1].research_spells[i] == 0xD5) {
                    flag = 1;
                }
            }
        }
    }
    while (count < n && g_C926 > 0) {
        k = Roll_Die(g_C926) - 1;
        count++;
        for (i = 0; i < n; i++) {
            if (wizard_records[p1].research_spells[i] == 0) {
                wizard_records[p1].research_spells[i] = list[k];
                col = (list[k] - 1) % 40;
                row = (list[k] - 1) / 40;
                wizard_records[p1].spell_status[row][col] = 3;
                List_Research_Candidates(p1, list);
                break;
            }
        }
    }
    count = 0;
    for (i = 0; i < n; i++) {
        if (wizard_records[p1].research_spells[i] > 0) {
            count++;
        }
    }
    if (count < n && g_C926 == 0 && flag == 0) {
        for (i = 0; i < n; i++) {
            if (wizard_records[p1].research_spells[i] == 0) {
                wizard_records[p1].research_spells[i] = 0xD5;
                break;
            }
        }
    }
    Sort_Research_Spells(p1, count);
    if (wizard_records[p1].researching_spell == 0 && count > 0 && game_turn > 1) {
        if (p1 == 0) {
            Choose_Research_Spell();
        } else {
            AI_Pick_Research_Spell(p1);
        }
        if (wizard_records[p1].researching_spell == 0xD5) {
            wizard_records[p1].research_left = wizard_records[p1].spell_of_mastery_research;
        } else {
            wizard_records[p1].research_left = spell_data[wizard_records[p1].researching_spell].research_cost;
        }
    }
    return count;
}

/* Lists into list, counting them in g_C926, the learnable spells (status 1) the wizard may next
   pick to research: in each colour realm those of its lowest rarity that has any, and of the
   Arcane spells before Spell of Mastery those of the first group (0-2, 3-7, 8-11) that has any. */
void far List_Research_Candidates(int wizard, int *list)
{
    int realm;
    int found;
    int index;
    int rarity;

    g_C926 = 0;
    for (realm = 0; realm <= 4; realm++) {
        found = 0;
        for (index = 0; index < 40; index++) {
            if (found == 0) {
                rarity = index / 10;
            }
            if (index / 10 > rarity) {
                break;
            }
            if (wizard_records[wizard].spell_status[realm][index] == 1) {
                list[g_C926] = realm * 40 + index + 1;
                g_C926++;
                found = 1;
            }
        }
    }
    found = 0;
    for (index = 0; index < 12; index++) {
        if (found == 1 && (index == 3 || index == 8)) {
            break;
        }
        if (wizard_records[wizard].spell_status[5][index] == 1) {
            list[g_C926] = index + 201;
            g_C926++;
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
    int skip[6];
    int i;
    int realm;

    num_realms = 0;
    found = 0;
    /* i == 6 never holds, so Arcane counts only if spell_books[5], the bytes past the array
       (alchemy and warlord), is positive: as in the original */
    for (i = 0; i < 6; i++) {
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
        if (realm == 5)
            num_rarities = 3;
        else if (wizard_records[player].spell_books[realm] == 1)
            num_rarities = 2;
        else if (wizard_records[player].spell_books[realm] == 2)
            num_rarities = 3;
        else
            num_rarities = 4;
        for (step = 0; step < 4 && found == 0; step++) {
            roll = Roll_Die(10) - 1;
            for (i = 0; i < 10 && found == 0; i++) {
                if (realm == 5)
                    spell = Roll_Die(11) - 1;   /* any Arcane spell but Summon Champion and Spell of Mastery */
                else
                    spell = (roll + i) % 10 + (rarity + step - 1) % num_rarities * 10;
                if (wizard_records[player].spell_status[realm][spell] != 2) {
                    found = 1;
                    spell = realm * 40 + spell + 1;
                }
            }
        }
        skip[realm] = 0;   /* not 1: the realm tried stays in the draw, as in the original */
        num_realms--;
    }
    if (found == 0)
        spell = 0;
    return spell;
}

/* The research cost of the spell for the wizard: -1 if the wizard's spell books in its realm
   cannot hold it (one book only common and uncommon spells, two up to rare), 0 if already known,
   10% less if it is among the research choices (status 3), half again more if unknown (status 0). */
int far Wizard_Research_Cost(int wizard, int spell)
{
    register int cost = spell_data[spell].research_cost;
    register int realm = spell_data[spell].realm;
    int index = (spell - 1) % 40;

    if (realm != 5 && wizard_records[wizard].spell_books[realm] == 0)
        return -1;
    if (realm != 5 && wizard_records[wizard].spell_books[realm] == 1 && index > 19)
        return -1;
    if (realm != 5 && wizard_records[wizard].spell_books[realm] == 2 && index > 29)
        return -1;
    if (wizard_records[wizard].spell_status[realm][index] == 2)
        return 0;
    if (wizard_records[wizard].spell_status[realm][index] == 3)
        cost = cost - cost / 10;
    if (wizard_records[wizard].spell_status[realm][index] == 0)
        cost = cost + cost / 2;
    return cost;
}

/* Lists into spells up to ten random spells, of realms both wizards have spell books in, that
   the other wizard knows and the wizard does not, costing the wizard at least min_cost to
   research; the spells to exchange in diplomacy or found in ruins. Returns their count. */
int far List_Exchange_Spells(int wizard, int other_wizard, int min_cost, unsigned char *spells)
{
    int i, cost, count, spell, index, pick;
    unsigned char list[60];
    register int realm;
    register int num_listed;

    for (i = 0; i < 10; i++) spells[i] = 0;
    num_listed = 0;
    for (i = 1; i < 214; i++) {
        realm = spell_data[i].realm;
        index = (i - 1) % 40;
        if (realm != 5 && (wizard_records[wizard].spell_books[realm] == 0 || wizard_records[other_wizard].spell_books[realm] == 0)) {
            i += 39;   /* skip the rest of the realm */
            continue;
        }
        if (wizard_records[other_wizard].spell_status[realm][index] != 2 || wizard_records[wizard].spell_status[realm][index] == 2)
            continue;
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
            index = (spell - 1) % 40;
            spells[count++] = spell;
        }
    }
    return count;
}

/* After the caster casts a spell on or near a city, lowers the city owner's relations toward the
   caster (diplomacy message 13) if it is a curse (Chaos Rift, Evil Presence, Cursed Lands,
   Pestilence, Famine) or a destructive spell (Earthquake, Call the Void, Corruption, Raise Volcano). */
void far City_Attack_Spell_Relations(int caster, register int spell, register int city)
{
    switch (spell) {
    case 0x6e: Change_Relations(-5, caster, city_list[city].owner, 13, city, spell); break;   /* Chaos Rift */
    case 0xb7: Change_Relations(-5, caster, city_list[city].owner, 13, city, spell); break;   /* Evil Presence */
    case 0xbe: Change_Relations(-5, caster, city_list[city].owner, 13, city, spell); break;   /* Cursed Lands */
    case 0xc4: Change_Relations(-8, caster, city_list[city].owner, 13, city, spell); break;   /* Pestilence */
    case 0xbd: Change_Relations(-5, caster, city_list[city].owner, 13, city, spell); break;   /* Famine */
    case 0x1a: Change_Relations(-9, caster, city_list[city].owner, 13, city, spell); break;   /* Earthquake */
    case 0x77: Change_Relations(-20, caster, city_list[city].owner, 13, city, spell); break;  /* Call the Void */
    case 0x55: Change_Relations(-25, caster, city_list[city].owner, 13, city, spell); break;  /* Corruption */
    case 0x62: Change_Relations(-50, caster, city_list[city].owner, 13, city, spell); break;  /* Raise Volcano */
    }
}

/* Changes every other wizard's relations toward the caster for its Enchantment or its Spell of
   Mastery under way, by the spell's amount over divisor: 1 when cast or begun, then 10 a turn (2
   for Spell of Mastery). Amounts under 10 round to 0, so Wind Mastery, Doom Mastery and Holy Arms
   cost nothing in later turns. */
void far Enchantment_Spell_Relations(int caster, int spell, int divisor)
{
    int i;

    for (i = 0; i < num_players; i++) {
        if (i == caster) {
            continue;
        }
        if (spell == 0xD5) {   /* Spell of Mastery */
            Change_Relations(-50 / divisor, caster, i, 10, 0, spell);
        }
        if (spell == 0xC5) {   /* Eternal Night */
            Change_Relations(-12 / divisor, caster, i, 12, 0, spell);
        }
        /* Evil Omens, toward wizards with Life or Nature books */
        if (spell == 0xC6 && (wizard_records[i].spell_books[3] > 0 || wizard_records[i].spell_books[0] > 0)) {
            Change_Relations(-20 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0xBC) {   /* Zombie Mastery */
            Change_Relations(-14 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x3B) {   /* Aura of Majesty: a gain, with no message */
            Change_Relations(10 / divisor, caster, i, 0, 0, spell);
        }
        if (spell == 0x39) {   /* Wind Mastery */
            Change_Relations(-4 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x4F) {   /* Suppress Magic */
            Change_Relations(-25 / divisor, caster, i, 12, 0, spell);
        }
        /* a change of 0, which Change_Relations ignores: these spells leave relations as they are */
        if (spell == 0x50) {   /* Time Stop */
            Change_Relations(0 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x22) {   /* Nature Awareness */
            Change_Relations(0 / divisor, caster, i, 12, 0, spell);
        }
        /* Nature's Wrath, toward wizards with Chaos or Death books */
        if (spell == 0x28 && (wizard_records[i].spell_books[2] > 0 || wizard_records[i].spell_books[4] > 0)) {
            Change_Relations(-20 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x26) {   /* Herb Mastery */
            Change_Relations(0 / divisor, caster, i, 12, 0, spell);
        }
        /* Chaos Surge, toward wizards with no Chaos books */
        if (spell == 0x74 && wizard_records[i].spell_books[2] == 0) {
            Change_Relations(-10 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x75) {   /* Doom Mastery */
            Change_Relations(-8 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x72) {   /* Great Wasting */
            Change_Relations(-20 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x71) {   /* Meteor Storm */
            Change_Relations(-15 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x78) {   /* Armageddon */
            Change_Relations(-25 / divisor, caster, i, 12, 0, spell);
        }
        /* Tranquility, toward wizards with Chaos books */
        if (spell == 0x9D && wizard_records[i].spell_books[2] > 0) {
            Change_Relations(-20 / divisor, caster, i, 12, 0, spell);
        }
        /* Life Force, toward wizards with Death books */
        if (spell == 0x9C && wizard_records[i].spell_books[4] > 0) {
            Change_Relations(-20 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x9E) {   /* Crusade */
            Change_Relations(-10 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x7F) {   /* Just Cause: no change */
            Change_Relations(0 / divisor, caster, i, 12, 0, spell);
        }
        if (spell == 0x9A) {   /* Holy Arms */
            Change_Relations(-5 / divisor, caster, i, 12, 0, spell);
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
    int realm_research[6];
    int slot;

    Compute_Wizards_Power();
    /* only the research share is wanted; bonus takes the mana and skill shares */
    Distribute_Power(&bonus, &bonus, &research, player);
    for (realm = 0; realm < 6; realm++) {
        bonus = Spell_Research_Bonus(player, realm * 40 + 1);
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
        while (slot > -1 && prev_turns > turns) {   /* > -1, not >= 0, for the original's compare */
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

/*
 * Raises player p1's f_5A[p2] (unless it is already 10) after marking random unset f_264[p2]
 * entries 1 in each group of ten, as many per group as a per-level quota gives; then calls
 * FUN_A2C70.
 */
void far FUN_A3B11(int p1, int p2)
{
    int j;
    int level;
    int pick;
    int quota[10][4];
    int list[10];
    int i;
    int n;

    quota[0][0] = 3; quota[0][1] = 1; quota[0][2] = 0; quota[0][3] = 0;
    quota[1][0] = 2; quota[1][1] = 1; quota[1][2] = 1; quota[1][3] = 1;
    quota[2][0] = 1; quota[2][1] = 1; quota[2][2] = 1; quota[2][3] = 1;
    quota[3][0] = 1; quota[3][1] = 1; quota[3][2] = 1; quota[3][3] = 1;
    quota[4][0] = 1; quota[4][1] = 1; quota[4][2] = 1; quota[4][3] = 1;
    quota[5][0] = 1; quota[5][1] = 1; quota[5][2] = 1; quota[5][3] = 1;
    quota[6][0] = 1; quota[6][1] = 2; quota[6][2] = 1; quota[6][3] = 1;
    quota[7][0] = 0; quota[7][1] = 2; quota[7][2] = 1; quota[7][3] = 1;
    quota[8][0] = 0; quota[8][1] = 0; quota[8][2] = 2; quota[8][3] = 1;
    quota[9][0] = 0; quota[9][1] = 0; quota[9][2] = 2; quota[9][3] = 1;
    level = wizard_records[p1].spell_books[p2];
    if (level != 10) {
        for (i = 0; i < 4; i++) {
            n = 0;
            for (j = 0; j < 10; j++) {
                if (wizard_records[p1].spell_status[p2][j + i * 10] == 0) {
                    list[n] = j + i * 10;
                    n++;
                }
            }
            while (n > 0 && quota[level][i] > 0) {
                pick = Roll_Die(n) - 1;
                wizard_records[p1].spell_status[p2][list[pick]] = 1;
                Near_Delete_Record(pick, (char *)list, 2, n);
                n--;
                quota[level][i]--;
            }
        }
    }
    wizard_records[p1].spell_books[p2]++;
    FUN_A2C70(p1);
}

/* Applies FUN_BE765 to player p1's spells 0xCF and 0xD3 with flag 0. */
void far FUN_A3CFC(int p1)
{
    FUN_BE765(p1, 0xCF, 0);
    FUN_BE765(p1, 0xD3, 0);
}

/*
 * Returns 0 if either player is 5; otherwise gives player p1 up to 2 random nonzero spells from
 * List_Exchange_Spells(p1, p2, 0, list) via FUN_BE765 and, for player 0, shows a "You found a ... spell in
 * the ruins." message (or "You find no new spells") with Show_Realm_Notice; spell names go through an
 * uninitialized char local, as in the original.
 */
int far FUN_A3D26(int p1, int p2)
{
    int count;
    int val;
    int found[4];
    char name;
    int msg;
    int k;
    unsigned char list[60];
    int i;

    if (p1 == 5 || p2 == 5) {
        return 0;
    }
    count = List_Exchange_Spells(p1, p2, 0, list);
    i = 0;
    while (i < count && i < 2) {
        k = Roll_Die(count) - 1;
        val = list[k];
        if (val != 0) {
            FUN_BE765(p1, val, 0);
            list[k] = 0;
            found[i] = val;
            i++;
        }
    }
    if (p1 == 0) {
        Reset_Screen_Space();
        Redraw_And_Show_Main_Screen();
        Copy_Shown_Page_To_Back_Page();
        Save_Back_Page_To_Page_2();
        switch (i) {
        case 0:
            strcpy(message_buffer, "You find no new spells in the ruins.");
            break;
        case 1:
            strcpy(message_buffer, "You found a ");
            Far_String_Copy(name, 0, &spell_data[found[0]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell in the ruins.");
            break;
        case 2:
            strcpy(message_buffer, "You found a ");
            Far_String_Copy(name, 0, &spell_data[found[0]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell and a ");
            Far_String_Copy(name, 0, &spell_data[found[1]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell in the ruins.");
            break;
        case 3:
            strcpy(message_buffer, "You found a ");
            Far_String_Copy(name, 0, &spell_data[found[0]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell, a ");
            Far_String_Copy(name, 0, &spell_data[found[1]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell and a ");
            Far_String_Copy(name, 0, &spell_data[found[2]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell in the ruins.");
            break;
        }
        msg = Append_LBX_Entry_To_Space("Spellscr", 0x3C, screen_space);
        Show_Realm_Notice(0, 0x28, 2, message_buffer, 0, msg, 0, 9, 0, 0, 0, 1, 0);
    }
}


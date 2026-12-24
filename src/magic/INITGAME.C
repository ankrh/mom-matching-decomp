#include "GLOBALS.H"
char unused_M354A[2] = {1, 0};
/* Changed in CP 1.60 (M002AI): the chances of each personality are spread more evenly within each
   realm. */
/* [primary realm][personality]: draw weights for a computer wizard */
int personality_weights[6][6] = {
    {0, 1, 1, 1, 5, 2},
    {1, 2, 3, 1, 2, 1},
    {1, 2, 2, 5, 0, 0},
    {0, 1, 2, 0, 2, 5},
    {3, 3, 2, 1, 1, 0},
    {0, 0, 0, 0, 0, 0}
};
/* Changed in CP 1.60 (M002AI): a Pragmatist, never drawn in 1.31, is drawn by weights 1 (Nature), 4
   (Sorcery), 2 (Life) and 1 (Death), and in Chaos a Militarist weighs 2 instead of 3 and a
   Theurgist 3 instead of 2. */
/* [primary realm][objective]: draw weights for a computer wizard */
int objective_weights[6][5] = {
    {0, 2, 2, 4, 2},
    {0, 1, 4, 2, 3},
    {0, 3, 2, 2, 3},
    {0, 2, 3, 4, 1},
    {0, 4, 1, 1, 4},
    {0, 0, 0, 0, 0}
};
struct Hero_Template hero_templates[35] = {
    {/* UNIT_HERO_DWARF */ 0, 0, HERO_CONSTITUTION, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_BARBARIAN */ 0, 0, HERO_MIGHT, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_SAGE */ 0, 1, HERO_SAGE, 2, SPELL_DISPEL_MAGIC_TRUE, SPELL_COUNTER_MAGIC, SPELL_NONE,
     SPELL_NONE},
    {/* UNIT_HERO_DERVISH */ 0, 0, HERO_NOBLE, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_BEASTMASTER */ 0, 0, 0, 1, SPELL_RESIST_ELEMENTS, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_BARD */ 0, 0, HERO_LEADERSHIP | HERO_FEMALE, 1, SPELL_CONFUSION, SPELL_VERTIGO, SPELL_NONE,
     SPELL_NONE},
    {/* UNIT_HERO_ORC_WARRIOR */ 1, 0, 0, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_HEALER */ 1, 1, HERO_FEMALE, 2, SPELL_HEALING, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_HUNTRESS */ 1, 0, HERO_BLADEMASTER | HERO_FEMALE, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE,
     SPELL_NONE},
    {/* UNIT_HERO_THIEF */ 0, 0, HERO_CHARMED | HERO_FEMALE | HERO_AGILITY, 0, SPELL_NONE, SPELL_NONE,
     SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_DRUID */ 0, 0, 0, 2, SPELL_ICE_BOLT, SPELL_PETRIFY, SPELL_WEB, SPELL_NONE},
    {/* UNIT_HERO_WAR_MONK */ 1, 0, HERO_SUPER_AGILITY, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_WARRIOR_MAGE */ 1, 2, 0, 1, SPELL_ELDRITCH_WEAPON, SPELL_SHATTER, SPELL_FLAME_BLADE,
     SPELL_NONE},
    {/* UNIT_HERO_MAGICIAN */ 1, 1, HERO_ARCANE_POWER, 3, SPELL_FIRE_BOLT, SPELL_FIREBALL,
     SPELL_FIRE_ELEMENTAL, SPELL_FLAME_STRIKE},
    {/* UNIT_HERO_ASSASSIN */ 1, 0, HERO_BLADEMASTER, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_WIND_MAGE */ 1, 1, 0, 2, SPELL_WORD_OF_RECALL, SPELL_GUARDIAN_WIND, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_RANGER */ 0, 0, HERO_MIGHT, 1, SPELL_RESIST_ELEMENTS, SPELL_STONE_SKIN, SPELL_NONE,
     SPELL_NONE},
    {/* UNIT_HERO_DRACONIAN */ 2, 0, HERO_MIGHT, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_WITCH */ 2, 1, HERO_CHARMED | HERO_FEMALE, 3, SPELL_DARKNESS, SPELL_MANA_LEAK,
     SPELL_BLACK_PRAYER, SPELL_POSSESSION},
    {/* UNIT_HERO_GOLDEN_ONE */ 2, 2, 0, 1, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_NINJA */ 2, 0, HERO_BLADEMASTER, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_ROGUE */ 1, 0, HERO_LEADERSHIP | HERO_SUPER_LEGENDARY, 0, SPELL_NONE, SPELL_NONE, SPELL_NONE,
     SPELL_NONE},
    {/* UNIT_HERO_AMAZON */ 1, 0, HERO_BLADEMASTER | HERO_MIGHT | HERO_CHARMED | HERO_FEMALE, 0, SPELL_NONE,
     SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_WARLOCK */ 1, 1, 0, 5, SPELL_LIGHTNING_BOLT, SPELL_WARP_LIGHTNING, SPELL_DOOM_BOLT,
     SPELL_NONE},
    {/* UNIT_HERO_UNKNOWN */ 5, 2, 0, 1, SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_ILLUSIONIST */ 2, 1, HERO_FEMALE, 3, SPELL_PSIONIC_BLAST, SPELL_VERTIGO, SPELL_MIND_STORM,
     SPELL_NONE},
    {/* UNIT_HERO_SWORDSMAN */ 1, 0,
     HERO_LEADERSHIP | HERO_LEGENDARY | HERO_ARMSMASTER | HERO_CONSTITUTION | HERO_MIGHT, 0, SPELL_NONE,
     SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_PRIESTESS */ 0, 0,
     HERO_ARCANE_POWER | HERO_SUPER_PRAYERMASTER | HERO_CHARMED | HERO_NOBLE | HERO_FEMALE, 4,
     SPELL_DISPEL_EVIL, SPELL_HEALING, SPELL_PRAYER, SPELL_HOLY_WORD},
    {/* UNIT_HERO_PALADIN */ 1, 0, HERO_LEGENDARY | HERO_SUPER_MIGHT | HERO_PRAYERMASTER, 0, SPELL_NONE,
     SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_BLACK_KNIGHT */ 1, 0, HERO_LEGENDARY | HERO_BLADEMASTER | HERO_CONSTITUTION | HERO_MIGHT, 0,
     SPELL_NONE, SPELL_NONE, SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_ELVEN_ARCHER */ 3, 2, HERO_BLADEMASTER | HERO_FEMALE, 1, SPELL_RESIST_MAGIC, SPELL_FLIGHT,
     SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_KNIGHT */ 1, 0,
     HERO_SUPER_LEADERSHIP | HERO_SUPER_LEGENDARY | HERO_CONSTITUTION | HERO_NOBLE, 0, SPELL_NONE, SPELL_NONE,
     SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_NECROMANCER */ 2, 1, HERO_ARCANE_POWER, 4, SPELL_WEAKNESS, SPELL_BLACK_SLEEP,
     SPELL_ANIMATE_DEAD, SPELL_WRACK},
    {/* UNIT_HERO_CHAOS_WARRIOR */ 3, 2, HERO_CONSTITUTION | HERO_ARCANE_POWER, 3, SPELL_NONE, SPELL_NONE,
     SPELL_NONE, SPELL_NONE},
    {/* UNIT_HERO_CHOSEN */ 2, 2,
     HERO_SUPER_LEADERSHIP | HERO_CONSTITUTION | HERO_SUPER_MIGHT | HERO_PRAYERMASTER, 5, SPELL_TRUE_LIGHT,
     SPELL_HEALING, SPELL_HOLY_ARMOR, SPELL_LIONHEART}
};
/* Makes the computer wizards, gives them the default starting spells, sets every wizard's known
   and learnable spells by its spell books, and clears unused_neutral_banished_wizards and
   unused_neutral_rampaging_counter. */
void far Init_Wizards_And_Spells(void)
{
    register int player, spell;
    Create_Computer_Wizards();
    for (player = 1; player < num_players; player++) {
        /* 13: each realm's 10 common spells and the 3 uncommon and rare ones after them */
        for (spell = 0; spell < 13; spell++) {
            starting_spells[player].nature_common_spells[spell] = default_starting_spells.nature_common_spells[spell];
            starting_spells[player].sorcery_common_spells[spell] = default_starting_spells.sorcery_common_spells[spell];
            starting_spells[player].chaos_common_spells[spell] = default_starting_spells.chaos_common_spells[spell];
            starting_spells[player].life_common_spells[spell] = default_starting_spells.life_common_spells[spell];
            starting_spells[player].death_common_spells[spell] = default_starting_spells.death_common_spells[spell];
        }
    }
    Init_Wizard_Spells();
    unused_neutral_banished_wizards = 0;
    unused_neutral_rampaging_counter = 0;
}

/* Sets up a new game once the worlds are built: items, heroes, each wizard's starting values,
   realms, personality, relations and capital race, and the starting gold by difficulty. */
void far Init_New_Game(void)
{
    register int player;
    Draw_Building_Worlds_Progress(100);
    Clear_Item_List();
    Init_Hero_Stats();
    Init_Wizard_Starting_Values();
    Init_Wizard_AI_State();
    Set_Realms_And_Personalities();
    Set_Summoning_Circle_And_Mastery();
    Clear_End_Of_Turn_Summary();
    for (player = 0; player < num_players; player++)  /* each wizard's capital is the city of its number */
        wizard_records[player].capital_race = city_list[player].race;
    Init_Wizard_Relations();
    wizard_records[0].gold = (5 - game_difficulty) * 25;  /* 125 on Intro down to 25 on Impossible */
    for (player = 1; player < num_players; player++) {
        wizard_records[player].gold = 150;
        summoning_circle_countdown[player] = Roll_Die(40) + 80;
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
            death_books = wizard_records[i].spell_books[REALM_DEATH];
            if (wizard_records[j].spell_books[REALM_DEATH] > death_books)
                death_books = wizard_records[j].spell_books[REALM_DEATH];
            life_books = wizard_records[i].spell_books[REALM_LIFE];
            life_books += wizard_records[j].spell_books[REALM_LIFE];
            chaos_books = wizard_records[i].spell_books[REALM_CHAOS];
            if (wizard_records[j].spell_books[REALM_CHAOS] > chaos_books)
                chaos_books = wizard_records[j].spell_books[REALM_CHAOS];
            relation = 0; /* a second time: the bytes keep both stores */
            if (life_books > 0 && death_books > 0) {
                relation -= (life_books + death_books) * 5;
            } else {
                relation += life_books * 2;
                relation -= death_books * 3;
            }
            relation -= chaos_books * 2;
            shared_books = wizard_records[j].spell_books[REALM_SORCERY];
            own_books = wizard_records[i].spell_books[REALM_SORCERY];
            if (own_books < shared_books) shared_books = own_books;
            relation += shared_books * 2;
            shared_books = wizard_records[j].spell_books[REALM_CHAOS];
            own_books = wizard_records[i].spell_books[REALM_CHAOS];
            if (own_books < shared_books) shared_books = own_books;
            relation += shared_books * 2;
            shared_books = wizard_records[j].spell_books[REALM_NATURE];
            own_books = wizard_records[i].spell_books[REALM_NATURE];
            if (own_books < shared_books) shared_books = own_books;
            relation += shared_books * 2;
            shared_books = wizard_records[j].spell_books[REALM_LIFE];
            own_books = wizard_records[i].spell_books[REALM_LIFE];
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
        wizard_records[i].spell_of_mastery_research = spell_data[SPELL_SPELL_OF_MASTERY].research_cost;
        if (wizard_records[i].spell_books[REALM_NATURE] == 11 || wizard_records[i].spell_books[REALM_SORCERY] == 11 ||
            wizard_records[i].spell_books[REALM_CHAOS] == 11 || wizard_records[i].spell_books[REALM_LIFE] == 11 ||
            wizard_records[i].spell_books[REALM_DEATH] == 11)
            wizard_records[i].spell_of_mastery_research -= 3000;
    }
}

/* Sets each wizard's primary and secondary realm, those it has most spell books of; gives each
   computer wizard a summon of its primary realm, from Hard on an uncommon one to research too,
   and draws its personality and objective, weighted by that realm and its retorts.
   Changed in CP 1.60 (M028AI): a computer wizard's personality and objective weights are its
   primary realm's plus its secondary realm's, not the primary's alone.
   Changed in CP 1.60 (M029AI): Warlord adds Militarist +3 and Expansionist +1 instead of +2 and +3,
   and Sorcery Mastery, Myrran and Conjurer add Pragmatist +1, +1 and +2.
   Changed in CP 1.60 (IM196): an uncommon summon is made learnable from difficulty level 2 on, Hard
   in CP's levels, not 3.
   Changed in CP 1.60 (IM198): the retorts weigh a computer wizard's personality differently:
   Sorcery Mastery adds Aggressive +2; Nature Mastery Perfectionist +1 instead of Theurgist; Divine
   Power Theurgist +3 and Peaceful +3 instead of Peaceful +4; Channeler Expansionist +2 and Ruthless
   +2 instead of Aggressive +2; Alchemy Perfectionist +3 instead of +2; Charismatic Ruthless +1;
   Conjurer Aggressive +2 instead of Militarist +3; Sage Master Theurgist +1 and Lawful +1; Mana
   Focusing Theurgist +1. */
void far Set_Realms_And_Personalities(void)
{
    int most_books;
    int personality;
    int objective;
    int primary;
    int secondary;
    int roll;
    int total_weight;
    int personality_weight[6];
    int objective_weight[6];  /* one more than the 5 objectives: the frame's layout needs it */
    int i;
    int player;

    primary = 0;
    most_books = wizard_records[0].spell_books[REALM_NATURE];
    for (i = 1; i < 5; i++) {
        if (wizard_records[0].spell_books[i] > most_books) {
            primary = i;
            most_books = wizard_records[0].spell_books[i];
        }
    }
    secondary = 0;
    /* BUG: a human wizard with the most spell books in Nature gets Nature as its second realm
       too, whatever other books it has: the computer wizards choose their spells against it as
       if it had no second realm. The search starts from most_books = spell_books[REALM_NATURE], Nature's,
       which no other realm then exceeds, so secondary stays 0. Fixed in CP 1.60. */
    most_books = wizard_records[0].spell_books[REALM_NATURE];
    for (i = 1; i < 5; i++) {
        if (wizard_records[0].spell_books[i] > most_books && primary != i) {
            secondary = i;
            most_books = wizard_records[0].spell_books[i];
        }
    }
    if (wizard_records[0].spell_books[secondary] == 0) secondary = primary;
    wizard_records[0].primary_realm = primary;
    wizard_records[0].secondary_realm = secondary;
    for (player = 1; player < num_players; player++) {
        primary = 0;
        most_books = wizard_records[player].spell_books[REALM_NATURE];
        for (i = 1; i < 5; i++) {
            if (wizard_records[player].spell_books[i] > most_books) {
                primary = i;
                most_books = wizard_records[player].spell_books[i];
            }
        }
        switch (primary) {  /* a common summon of the realm is known */
        case 0: wizard_records[player].spell_status[0][8] = SPELL_STATUS_KNOWN; break;  /* Sprites */
        case 3: wizard_records[player].spell_status[3][8] = SPELL_STATUS_KNOWN; break;  /* Guardian Spirit */
        case 4: wizard_records[player].spell_status[4][5] = SPELL_STATUS_KNOWN; break;  /* Ghouls */
        case 2: wizard_records[player].spell_status[2][3] = SPELL_STATUS_KNOWN; break;  /* Hell Hounds */
        case 1: wizard_records[player].spell_status[1][8] = SPELL_STATUS_KNOWN; break;  /* Nagas */
        }
        if (game_difficulty >= DIFFICULTY_HARD) {  /* from Hard on, an uncommon summon is learnable */
            /* BUG: a computer wizard of any primary realm but Nature is not given its uncommon
               summon to research when it may learn or knows Basilisk (for Life, Path Finding),
               and one that knows the summon from the start, as Phantom Beast or Unicorns, may only
               learn it again. Every case but Nature's tests spell_status[0][19] (for Life
               [0][15]) in place of the summon's own status, and sets the summon to 1 whatever it
               was. Fixed in CP 1.60 (IM197). */
            switch (primary) {
            case 0:  /* Basilisk */
                if (wizard_records[player].spell_status[0][19] == SPELL_STATUS_UNKNOWN)
                    wizard_records[player].spell_status[0][19] = SPELL_STATUS_LEARNABLE;
                break;
            case 3:  /* Unicorns */
                if (wizard_records[player].spell_status[0][15] == SPELL_STATUS_UNKNOWN)
                    wizard_records[player].spell_status[3][15] = SPELL_STATUS_LEARNABLE;
                break;
            case 4:  /* Shadow Demons */
                if (wizard_records[player].spell_status[0][19] == SPELL_STATUS_UNKNOWN)
                    wizard_records[player].spell_status[4][19] = SPELL_STATUS_LEARNABLE;
                break;
            case 2:  /* Chimeras */
                if (wizard_records[player].spell_status[0][19] == SPELL_STATUS_UNKNOWN)
                    wizard_records[player].spell_status[2][19] = SPELL_STATUS_LEARNABLE;
                break;
            case 1:  /* Phantom Beast */
                if (wizard_records[player].spell_status[0][19] == SPELL_STATUS_UNKNOWN)
                    wizard_records[player].spell_status[1][19] = SPELL_STATUS_LEARNABLE;
                break;
            }
        }
        secondary = 0;
        most_books = wizard_records[player].spell_books[REALM_NATURE];  /* BUG: a computer wizard with the most
                                                                spell books in Nature has no second
                                                                realm either, and weighs the
                                                                Enchantments for and against it by
                                                                Nature alone. The search starts from
                                                                Nature's books, as for the human
                                                                wizard above. Fixed in CP 1.60
                                                                (M803FIX). */
        for (i = 1; i < 5; i++) {
            if (wizard_records[player].spell_books[i] > most_books && primary != i) {
                secondary = i;
                most_books = wizard_records[player].spell_books[i];
            }
        }
        if (wizard_records[player].spell_books[secondary] == 0) secondary = primary;
        wizard_records[player].primary_realm = primary;
        wizard_records[player].secondary_realm = secondary;
        for (i = 0; i < 6; i++) personality_weight[i] = personality_weights[primary][i];
        for (i = 0; i < 5; i++) objective_weight[i] = objective_weights[primary][i];
        /* personality: 0 Maniacal, 1 Ruthless, 2 Aggressive, 3 Chaotic, 4 Lawful, 5 Peaceful;
           objective: 0 Pragmatist, 1 Militarist, 2 Theurgist, 3 Perfectionist, 4 Expansionist */
        if (wizard_records[player].warlord == 1) {
            personality_weight[1] += 2;
            personality_weight[2] += 3;
            objective_weight[1] += 2;
            objective_weight[4] += 3;
        }
        if (wizard_records[player].chaos_mastery == 1) {
            personality_weight[3] += 3;
            objective_weight[2]++;
        }
        if (wizard_records[player].nature_mastery == 1) {
            personality_weight[4] += 3;
            objective_weight[2]++;
        }
        if (wizard_records[player].infernal_power == 1) personality_weight[0] += 4;
        if (wizard_records[player].divine_power == 1) personality_weight[5] += 4;
        if (wizard_records[player].channeler == 1) personality_weight[2] += 2;
        if (wizard_records[player].alchemy == 1) objective_weight[3] += 2;
        if (wizard_records[player].archmage == 1) objective_weight[2] += 4;
        if (wizard_records[player].myrran == 1) objective_weight[4] += 4;
        if (wizard_records[player].conjurer == 1) objective_weight[1] += 3;
        if (primary == 3) personality_weight[0] = 0;  /* a Life wizard is never Maniacal */
        if (primary == 4) personality_weight[5] = 0;  /* a Death wizard is never Peaceful */
        total_weight = 0;
        for (i = 0; i < 6; i++) total_weight += personality_weight[i];
        roll = Roll_Die(total_weight);
        personality = 0;
        roll -= personality_weight[0];
        while (roll > 0 && personality < 5) {
            personality++;
            roll -= personality_weight[personality];
        }
        total_weight = 0;
        for (i = 0; i < 5; i++) total_weight += objective_weight[i];
        roll = Roll_Die(total_weight);
        objective = 0;
        roll -= objective_weight[0];
        while (roll > 0 && objective < 4) {
            objective++;
            roll -= objective_weight[objective];
        }
        wizard_records[player].personality = personality;
        wizard_records[player].objective = objective;
    }
}

/* Clears each wizard's AI timers and sets to -1 its peace turns toward every wizard, its
   target_wizard_idx (none) and unused_4B6, unused_4B8 and unused_4BC. */
void far Init_Wizard_AI_State(void)
{
    register int i, j;
    for (i = 0; i < num_players; i++) {
        wizard_records[i].hostility_timer = 0;
        wizard_records[i].ai_mode_timer = 0;
        wizard_records[i].power_distribution_timer = 0;
        for (j = 0; j < num_players; j++)
            wizard_records[i].peace_turns[j] = -1;
        wizard_records[i].unused_4B6 = -1;
        wizard_records[i].unused_4B8 = -1;
        wizard_records[i].target_wizard_idx = -1;
        wizard_records[i].unused_4BC = -1;
    }
}

/* Gives each wizard its starting values: fame (10 if Famous), casting skill twice its spell
   books (plus 5 books with Archmage), no mana, nothing researched or cast, the Spell of Mastery
   a research choice, an even power distribution, tax rate 2 (1 GP), no global enchantments but
   Planar Seal, Charm of Life and Awareness left as they were, no volcanoes, an empty vault and
   no heroes. */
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
        starting_skill = wizard_records[i].spell_books[REALM_NATURE] +
            wizard_records[i].spell_books[REALM_SORCERY] + wizard_records[i].spell_books[REALM_CHAOS] +
            wizard_records[i].spell_books[REALM_LIFE] + wizard_records[i].spell_books[REALM_DEATH];
        if (wizard_records[i].archmage != 0) starting_skill += 5;
        starting_skill += starting_skill;
        wizard_records[i].skill = 0;
        /* BUG: every wizard begins the game with no casting skill left for its first turn: none of
           that turn's skill goes into the spell it is casting at the turn's end. skill is set here
           but not skill_left, which Advance_Spell_Casting spends before refilling it from skill.
           Fixed in CP 1.60 (M802FIX). */
        wizard_records[i].skill_points = 0;
        while (wizard_records[i].skill < starting_skill) {
            wizard_records[i].skill_points++;
            wizard_records[i].skill = Calculate_Skill(i);
        }
        wizard_records[i].researching_spell = SPELL_NONE;
        wizard_records[i].mana = 0;
        wizard_records[i].research_left = 0;
        wizard_records[i].skill_percent = 33;
        wizard_records[i].mana_percent = 33;
        wizard_records[i].research_percent = 34;
        /* Spell of Mastery: learnable, marked as a research choice */
        wizard_records[i].spell_status[5][12] = SPELL_STATUS_RESEARCH_CHOICE;
        wizard_records[i].casting_spell = SPELL_NONE;
        wizard_records[i].casting_cost_left = 0;
        wizard_records[i].enchantments[GLOBAL_ETERNAL_NIGHT] = 0;
        wizard_records[i].enchantments[GLOBAL_EVIL_OMENS] = 0;
        wizard_records[i].enchantments[GLOBAL_ZOMBIE_MASTERY] = 0;
        wizard_records[i].enchantments[GLOBAL_AURA_OF_MAJESTY] = 0;
        wizard_records[i].enchantments[GLOBAL_WIND_MASTERY] = 0;
        wizard_records[i].enchantments[GLOBAL_SUPPRESS_MAGIC] = 0;
        wizard_records[i].enchantments[GLOBAL_TIME_STOP] = 0;
        wizard_records[i].enchantments[GLOBAL_NATURE_AWARENESS] = 0;
        wizard_records[i].enchantments[GLOBAL_NATURES_WRATH] = 0;
        wizard_records[i].enchantments[GLOBAL_HERB_MASTERY] = 0;
        wizard_records[i].enchantments[GLOBAL_CHAOS_SURGE] = 0;
        wizard_records[i].enchantments[GLOBAL_DOOM_MASTERY] = 0;
        wizard_records[i].enchantments[GLOBAL_GREAT_WASTING] = 0;
        wizard_records[i].enchantments[GLOBAL_METEOR_STORM] = 0;
        wizard_records[i].enchantments[GLOBAL_ARMAGEDDON] = 0;
        wizard_records[i].enchantments[GLOBAL_TRANQUILITY] = 0;
        wizard_records[i].enchantments[GLOBAL_LIFE_FORCE] = 0;
        wizard_records[i].enchantments[GLOBAL_CRUSADE] = 0;
        wizard_records[i].enchantments[GLOBAL_JUST_CAUSE] = 0;
        wizard_records[i].enchantments[GLOBAL_HOLY_ARMS] = 0;
        wizard_records[i].volcanoes = 0;
        wizard_records[i].enchantments[GLOBAL_DETECT_MAGIC] = 0;
        wizard_records[i].tax_rate = 2;
        wizard_records[i].vault_items[0] = -1;
        wizard_records[i].vault_items[1] = -1;
        wizard_records[i].vault_items[2] = -1;
        wizard_records[i].vault_items[3] = -1;
        for (j = 0; j < 6; j++)
            wizard_records[i].heroes[j].unit_idx = -1;
    }
}

/* Makes the computer wizards: each a different portrait's wizard with its name, spell books and
   retort, the books gathered into fewer realms now and then from Hard on, some picks taken away
   and then random picks added up to 11 (13 on Hard, 15 on Impossible); from Hard on with three
   or more opponents all is drawn again until one or two are Myrran; last each gets a banner.
   Changed in CP 1.60 (IM199): at difficulty level 3 (Extreme in CP) a computer wizard loses 2 to 8
   picks before its random picks, not 2 to 6.
   Changed in CP 1.60 (M794FEAT): Sss'ra starts with 4 books in each of two random realms, never
   Life with Death, instead of his preset 4 Life and 4 Chaos. */
void far Create_Computer_Wizards(void)
{
    int k;
    int found;
    int portrait;
    int removals;
    int roll;
    int picks;
    int amount;
    int banner;
    int books;
    signed char *retorts;  /* the 18 retort flags from alchemy on, in the game's order */
    int banner_taken[5];
    int pick_limit;
    int myrrans;
    int realm_weights[5];
    int realm;
    int total_weight;
    int player;
    int j;

    for (j = 0; j < 5; j++) banner_taken[j] = 0;
    banner_taken[wizard_records[0].banner] = 1;
restart:
    for (player = 1; player < num_players; player++) {
    draw_portrait:  /* a goto, not a do-while: the bytes need it */
        found = 0;
        portrait = Roll_Die(14) - 1;
        for (k = 0; k < player; k++)
            if (wizard_records[k].portrait == portrait) found = 1;
        if (found == 1) goto draw_portrait;
        wizard_records[player].portrait = portrait;
    }
    for (player = 1; player < num_players; player++)
        strcpy(wizard_records[player].name, preset_wizards[wizard_records[player].portrait].name);
    for (player = 1; player < num_players; player++) {
        /* the preset's books go Life, Sorcery, Nature, Death, Chaos */
        wizard_records[player].spell_books[REALM_LIFE] =
            preset_wizards[wizard_records[player].portrait].spell_books[REALM_NATURE];
        wizard_records[player].spell_books[REALM_DEATH] =
            preset_wizards[wizard_records[player].portrait].spell_books[REALM_LIFE];
        wizard_records[player].spell_books[REALM_CHAOS] =
            preset_wizards[wizard_records[player].portrait].spell_books[REALM_DEATH];
        wizard_records[player].spell_books[REALM_NATURE] =
            preset_wizards[wizard_records[player].portrait].spell_books[REALM_CHAOS];
        wizard_records[player].spell_books[REALM_SORCERY] =
            preset_wizards[wizard_records[player].portrait].spell_books[REALM_SORCERY];
        if (Roll_Die(5) == 1 && game_difficulty > DIFFICULTY_NORMAL) Concentrate_Spell_Books(player);
        retorts = &wizard_records[player].alchemy;
        for (j = 0; j < 18; j++) retorts[j] = 0;
        if (preset_wizards[wizard_records[player].portrait].retort != -1)
            retorts[preset_wizards[wizard_records[player].portrait].retort] = 1;
    }
    for (player = 1; player < num_players; player++) {
        switch (game_difficulty) {
        case DIFFICULTY_INTRO: removals = 0; break;
        case DIFFICULTY_EASY: removals = 0; break;
        case DIFFICULTY_NORMAL: removals = Roll_Die(3); break;
        case DIFFICULTY_HARD: removals = Roll_Die(3) + Roll_Die(3); break;
        case DIFFICULTY_IMPOSSIBLE: removals = Roll_Die(5) + Roll_Die(5); break;
        case 5: removals = Roll_Die(8) + Roll_Die(8); break;
        }
        retorts = &wizard_records[player].alchemy;
        for (j = 0; j < removals; j++) {
            roll = Roll_Die(6);
            switch (roll) {
            case 1:
                if (wizard_records[player].spell_books[REALM_LIFE] > 1)
                    wizard_records[player].spell_books[REALM_LIFE]--;
                break;
            case 2:
                if (wizard_records[player].spell_books[REALM_DEATH] > 1)
                    wizard_records[player].spell_books[REALM_DEATH]--;
                break;
            case 3:
                if (wizard_records[player].spell_books[REALM_CHAOS] > 1)
                    wizard_records[player].spell_books[REALM_CHAOS]--;
                break;
            case 4:
                if (wizard_records[player].spell_books[REALM_NATURE] > 1)
                    wizard_records[player].spell_books[REALM_NATURE]--;
                break;
            case 5:
                if (wizard_records[player].spell_books[REALM_SORCERY] > 1)
                    wizard_records[player].spell_books[REALM_SORCERY]--;
                break;
            case 6:
                retorts = &wizard_records[player].alchemy;
                /* BUG: a computer wizard that rolls the loss of its retort mostly keeps it: it loses
                   it only when the retort's number happens to be the removal's. The loop clears
                   retorts[j], j the removal's number, 18 times, not retorts[k]. Fixed in CP
                   1.60. */
                for (k = 0; k < 18; k++) retorts[j] = 0;
                break;
            }
        }
    }
    for (player = 1; player < num_players; player++) {
        retorts = &wizard_records[player].alchemy;
        /* picks: a book is one, a retort 1 to 3 (Myrran 3; Warlord, Infernal Power, Divine Power,
           Channeler and Famous 2) */
        picks = wizard_records[player].spell_books[REALM_LIFE] +
            wizard_records[player].spell_books[REALM_DEATH] +
            wizard_records[player].spell_books[REALM_NATURE] +
                wizard_records[player].spell_books[REALM_CHAOS] + wizard_records[player].spell_books[REALM_SORCERY];
        books = picks;
        for (j = 0; j < 18; j++) {
            if (retorts[j] != 0) {
                if (j == 9) picks += 3;
                else if (j == 1 || j == 5 || j == 6 || j == 13 || j == 8) picks += 2;
                else picks++;
            }
        }
        pick_limit = 11;
        if (game_difficulty == DIFFICULTY_HARD) pick_limit = 13;
        if (game_difficulty == DIFFICULTY_IMPOSSIBLE) pick_limit = 15;
        while (picks < pick_limit) {
            roll = Roll_Die(8);  /* 1-5 books of a realm, 6-8 a retort */
            amount = Roll_Die(4) + 1;
            if (amount + picks > pick_limit) amount = pick_limit - picks;
            if (amount + books > 12) amount = 12 - books;
            if (amount <= 0) roll = 6;
            if (roll == 6) amount = 1;
            switch (roll) {
            case 1:  /* Life books, never beside Death */
                if (wizard_records[player].spell_books[REALM_LIFE] < 11 &&
                    wizard_records[player].spell_books[REALM_DEATH] == 0)
                    wizard_records[player].spell_books[REALM_LIFE] += amount;
                if (wizard_records[player].spell_books[REALM_LIFE] > 11)
                    wizard_records[player].spell_books[REALM_LIFE] = 11;
                break;
            case 2:  /* Death books, never beside Life */
                if (wizard_records[player].spell_books[REALM_DEATH] < 11 &&
                    wizard_records[player].spell_books[REALM_LIFE] == 0)
                    wizard_records[player].spell_books[REALM_DEATH] += amount;
                if (wizard_records[player].spell_books[REALM_DEATH] > 11)
                    wizard_records[player].spell_books[REALM_DEATH] = 11;
                break;
            case 3:
                if (wizard_records[player].spell_books[REALM_NATURE] < 11)
                    wizard_records[player].spell_books[REALM_NATURE] += amount;
                if (wizard_records[player].spell_books[REALM_NATURE] > 11)
                    wizard_records[player].spell_books[REALM_NATURE] = 11;
                break;
            case 4:
                if (wizard_records[player].spell_books[REALM_SORCERY] < 11)
                    wizard_records[player].spell_books[REALM_SORCERY] += amount;
                if (wizard_records[player].spell_books[REALM_SORCERY] > 11)
                    wizard_records[player].spell_books[REALM_SORCERY] = 11;
                break;
            case 5:
                if (wizard_records[player].spell_books[REALM_CHAOS] < 11)
                    wizard_records[player].spell_books[REALM_CHAOS] += amount;
                if (wizard_records[player].spell_books[REALM_CHAOS] > 11)
                    wizard_records[player].spell_books[REALM_CHAOS] = 11;
                break;
            case 6:
            case 7:
            case 8:
                amount = Roll_Die(18) - 1;  /* now the retort */
                if (amount >= 2 && amount <= 6) {
                    /* a realm's retort (Chaos, Nature or Sorcery Mastery, Infernal or Divine
                       Power), its realm drawn by the wizard's books of it */
                    for (realm = 0; realm <= 4; realm++)
                        realm_weights[realm] = wizard_records[player].spell_books[realm];
                    if (wizard_records[player].chaos_mastery > 0) realm_weights[2] = 0;
                    if (wizard_records[player].nature_mastery > 0) realm_weights[0] = 0;
                    if (wizard_records[player].sorcery_mastery > 0) realm_weights[1] = 0;
                    if (wizard_records[player].divine_power > 0 || pick_limit - 2 < picks) realm_weights[3] = 0;
                    if (wizard_records[player].infernal_power > 0 || pick_limit - 2 < picks) realm_weights[4] = 0;
                    total_weight = 0;
                    for (realm = 0; realm <= 4; realm++) total_weight += realm_weights[realm];
                    if (total_weight > 0) {
                        amount = Pick_By_Weight(realm_weights, 5) + 2;
                        if (amount == 2) amount = 3;
                        else if (amount == 3) amount = 4;
                        else if (amount == 4) amount = 2;
                        else if (amount == 5) amount = 6;
                        else if (amount == 6) amount = 5;
                        retorts[amount] = 1;
                    }
                } else if (amount == 1 || amount == 8 || amount == 13) {
                    if (pick_limit - 1 > picks) retorts[amount] = 1;
                } else if (amount == 9) {
                    if (pick_limit - 2 > picks) retorts[amount] = 1;
                } else {
                    retorts[amount] = 1;
                }
                break;
            }
            picks = wizard_records[player].spell_books[REALM_LIFE] +
                wizard_records[player].spell_books[REALM_DEATH] +
                wizard_records[player].spell_books[REALM_NATURE] +
                    wizard_records[player].spell_books[REALM_CHAOS] + wizard_records[player].spell_books[REALM_SORCERY];
            books = picks;
            for (j = 0; j < 18; j++) {
                if (retorts[j] != 0) {
                    if (j == 9) picks += 3;
                    else if (j == 1 || j == 5 || j == 6 || j == 13 || j == 8) picks += 2;
                    else picks++;
                }
            }
        }
    }
    myrrans = 0;
    for (j = 1; j < num_players; j++)
        if (wizard_records[j].myrran != 0) myrrans++;
    if ((myrrans < 1 || myrrans > 2) && game_difficulty > DIFFICULTY_NORMAL && num_players > 3) {
        goto restart;
        /* never reached: it would take Sss'ra's retort away and give it 7 Chaos books */
        preset_wizards[7].retort = -1;
        preset_wizards[7].spell_books[4] = 7;
    }
    /* banners: 0 blue, 1 green, 2 purple, 3 red, 4 yellow; the colour of a realm the wizard has
       4 or more books of (Nature, Chaos, Sorcery, Death in turn) if it is free, else any free one */
    for (player = 1; player < num_players; player++) {
        if (wizard_records[player].spell_books[REALM_NATURE] > 3 && banner_taken[1] == 0) {
            wizard_records[player].banner = 1;
            banner_taken[1] = 1;
        } else if (wizard_records[player].spell_books[REALM_CHAOS] > 3 && banner_taken[3] == 0) {
            wizard_records[player].banner = 3;
            banner_taken[3] = 1;
        } else if (wizard_records[player].spell_books[REALM_SORCERY] > 3 && banner_taken[0] == 0) {
            wizard_records[player].banner = 0;
            banner_taken[0] = 1;
        } else if (wizard_records[player].spell_books[REALM_DEATH] > 3 && banner_taken[2] == 0) {
            wizard_records[player].banner = 2;
            banner_taken[2] = 1;
        } else {
        draw_banner:  /* a goto, as above */
            banner = Roll_Die(5) - 1;
            if (banner_taken[banner] == 1) goto draw_banner;
            banner_taken[banner] = 1;
            wizard_records[player].banner = banner;
        }
    }
}

/* Sets each wizard's known and learnable spells by its spell books: with 11 books of a realm all
   its spells learnable, its commons and starting picks known; with fewer, its starting commons
   known and random spells of each rarity learnable, more with more books; and Arcane's. */
void far Init_Wizard_Spells(void)
{
    int player;
    int realm;
    int spell;
    int count;
    int pick;
    int common;
    int num_commons;
    int picked[10];
    int i;

    /* a realm's spells by place: 0-9 common, 10-19 uncommon, 20-29 rare, 30-39 very rare */
    for (player = 0; player < num_players; player++) {
        for (realm = 0; realm < 6; realm++)
            for (spell = 0; spell < 40; spell++)
                wizard_records[player].spell_status[realm][spell] = SPELL_STATUS_UNKNOWN;
        for (realm = 0; realm < 6; realm++) {
            if (realm == REALM_ARCANE) {  /* Arcane: Magic Spirit to Summon Champion learnable, Spell of Return known */
                wizard_records[player].spell_status[realm][0] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][1] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][2] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][3] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][4] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][5] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][6] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][7] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][8] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][9] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][10] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][11] = SPELL_STATUS_LEARNABLE;
                wizard_records[player].spell_status[realm][13] = SPELL_STATUS_KNOWN;
            } else if (wizard_records[player].spell_books[realm] != 0) {
                if (wizard_records[player].spell_books[realm] == 11) {
                    /* all learnable; the commons and the 2 uncommon and 1 rare starting picks known */
                    for (i = 0; i < 40; i++)
                        wizard_records[player].spell_status[realm][i] = SPELL_STATUS_LEARNABLE;
                    switch (realm) {
                    case REALM_NATURE:
                        for (common = 0; common < 10; common++)
                            wizard_records[player].spell_status[realm][common] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].nature_uncommon_rare_spells[0] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].nature_uncommon_rare_spells[1] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].nature_uncommon_rare_spells[2] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    case REALM_DEATH:
                        for (common = 0; common < 10; common++)
                            wizard_records[player].spell_status[realm][common] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].death_uncommon_rare_spells[0] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].death_uncommon_rare_spells[1] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].death_uncommon_rare_spells[2] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    case REALM_CHAOS:
                        for (common = 0; common < 10; common++)
                            wizard_records[player].spell_status[realm][common] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].chaos_uncommon_rare_spells[0] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].chaos_uncommon_rare_spells[1] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].chaos_uncommon_rare_spells[2] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    case REALM_LIFE:
                        for (common = 0; common < 10; common++)
                            wizard_records[player].spell_status[realm][common] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].life_uncommon_rare_spells[0] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].life_uncommon_rare_spells[1] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].life_uncommon_rare_spells[2] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    case REALM_SORCERY:
                        for (common = 0; common < 10; common++)
                            wizard_records[player].spell_status[realm][common] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].sorcery_uncommon_rare_spells[0] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].sorcery_uncommon_rare_spells[1] - 1) % 40] = SPELL_STATUS_KNOWN;
                        wizard_records[player].spell_status[realm]
                          [(starting_spells[player].sorcery_uncommon_rare_spells[2] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    }
                } else {
                    for (i = 0; i < 10; i++)
                        picked[i] = 0;
                    switch (wizard_records[player].spell_books[realm]) {
                    case 1: count = 3; break;
                    case 2: count = 5; break;
                    case 3: count = 6; break;
                    case 4: count = 7; break;
                    case 5: count = 8; break;
                    case 6: count = 9; break;
                    case 7: count = 10; break;
                    case 8: count = 10; break;
                    case 9: count = 10; break;
                    case 10: count = 10; break;
                    }
                    switch (realm) {  /* a starting common known for each book after the first */
                    case REALM_NATURE:
                        for (i = 0; i < wizard_records[player].spell_books[realm] - 1; i++)
                            wizard_records[player].spell_status[realm]
                              [(starting_spells[player].nature_common_spells[i] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    case REALM_LIFE:
                        for (i = 0; i < wizard_records[player].spell_books[realm] - 1; i++)
                            wizard_records[player].spell_status[realm]
                              [(starting_spells[player].life_common_spells[i] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    case REALM_DEATH:
                        for (i = 0; i < wizard_records[player].spell_books[realm] - 1; i++)
                            wizard_records[player].spell_status[realm]
                              [(starting_spells[player].death_common_spells[i] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    case REALM_CHAOS:
                        for (i = 0; i < wizard_records[player].spell_books[realm] - 1; i++)
                            wizard_records[player].spell_status[realm]
                              [(starting_spells[player].chaos_common_spells[i] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    case REALM_SORCERY:
                        for (i = 0; i < wizard_records[player].spell_books[realm] - 1; i++)
                            wizard_records[player].spell_status[realm]
                              [(starting_spells[player].sorcery_common_spells[i] - 1) % 40] = SPELL_STATUS_KNOWN;
                        break;
                    }
                    /* commons, known or learnable, up to count */
                    for (num_commons = wizard_records[player].spell_books[realm] - 1; num_commons < count; ) {
                        i = Roll_Die(10) - 1;
                        if (wizard_records[player].spell_status[realm][i] == SPELL_STATUS_UNKNOWN)
                            wizard_records[player].spell_status[realm][i] = SPELL_STATUS_LEARNABLE;
                        num_commons = 0;
                        for (i = 0; i < 10; i++)
                            if (wizard_records[player].spell_status[realm][i] != SPELL_STATUS_UNKNOWN)
                                num_commons++;
                    }
                    /* count different uncommons, rares and very rares learnable, or all of them */
                    if (wizard_records[player].spell_books[realm] > 7) {
                        for (i = 0; i < 10; i++)
                            wizard_records[player].spell_status[realm][i + 10] = SPELL_STATUS_LEARNABLE;
                    } else {
                        for (i = 0; i < 10; i++)
                            picked[i] = 0;
                        switch (wizard_records[player].spell_books[realm]) {
                        case 1: count = 1; break;
                        case 2: count = 2; break;
                        case 3: count = 3; break;
                        case 4: count = 4; break;
                        case 5: count = 5; break;
                        case 6: count = 6; break;
                        case 7: count = 8; break;
                        case 8: count = 10; break;
                        case 9: count = 10; break;
                        case 10: count = 10; break;
                        }
                        for (i = 0; i < count; i++) {
                        draw_uncommon:  /* a goto, not a do-while: the bytes need it, here and below */
                            pick = Roll_Die(10) - 1;
                            if (picked[pick] == 1) goto draw_uncommon;
                            picked[pick] = 1;
                        }
                        for (i = 0; i < 10; i++)
                            if (picked[i] == 1)
                                wizard_records[player].spell_status[realm][i + 10] = SPELL_STATUS_LEARNABLE;
                    }
                    if (wizard_records[player].spell_books[realm] > 9) {
                        for (i = 0; i < 10; i++)
                            wizard_records[player].spell_status[realm][i + 20] = SPELL_STATUS_LEARNABLE;
                    } else {
                        for (i = 0; i < 10; i++)
                            picked[i] = 0;
                        switch (wizard_records[player].spell_books[realm]) {
                        case 1: count = 0; break;
                        case 2: count = 1; break;
                        case 3: count = 2; break;
                        case 4: count = 3; break;
                        case 5: count = 4; break;
                        case 6: count = 5; break;
                        case 7: count = 6; break;
                        case 8: count = 7; break;
                        case 9: count = 9; break;
                        }
                        for (i = 0; i < count; i++) {
                        draw_rare:
                            pick = Roll_Die(10) - 1;
                            if (picked[pick] == 1) goto draw_rare;
                            picked[pick] = 1;
                        }
                        for (i = 0; i < 10; i++)
                            if (picked[i] == 1)
                                wizard_records[player].spell_status[realm][i + 20] = SPELL_STATUS_LEARNABLE;
                    }
                    if (wizard_records[player].spell_books[realm] > 9) {
                        for (i = 0; i < 10; i++)
                            wizard_records[player].spell_status[realm][i + 30] = SPELL_STATUS_LEARNABLE;
                    } else {
                        for (i = 0; i < 10; i++)
                            picked[i] = 0;
                        switch (wizard_records[player].spell_books[realm]) {
                        case 1: count = 0; break;
                        case 2: count = 0; break;
                        case 3: count = 1; break;
                        case 4: count = 2; break;
                        case 5: count = 3; break;
                        case 6: count = 4; break;
                        case 7: count = 5; break;
                        case 8: count = 6; break;
                        case 9: count = 7; break;
                        }
                        for (i = 0; i < count; i++) {
                        draw_very_rare:
                            pick = Roll_Die(10) - 1;
                            if (picked[pick] == 1) goto draw_very_rare;
                            picked[pick] = 1;
                        }
                        for (i = 0; i < 10; i++)
                            if (picked[i] == 1)
                                wizard_records[player].spell_status[realm][i + 30] = SPELL_STATUS_LEARNABLE;
                    }
                }
            }
        }
        wizard_records[player].spell_status[5][0] = SPELL_STATUS_KNOWN;  /* Magic Spirit known */
        if (wizard_records[player].artificer != 0) {  /* Enchant Item and Create Artifact known */
            wizard_records[player].spell_status[5][6] = SPELL_STATUS_KNOWN;
            wizard_records[player].spell_status[5][10] = SPELL_STATUS_KNOWN;
        }
    }
}

/* Starts a new game's random events: none under way, the last event's turn set to 50. */
void far Init_Random_Events(void)
{
    random_events->last_event_turn = 50;
    random_events->meteor_status = EVENT_STATUS_NONE;
    random_events->gift_status = EVENT_STATUS_NONE;
    random_events->disjunction_status = EVENT_STATUS_NONE;
    random_events->marriage_status = EVENT_STATUS_NONE;
    random_events->earthquake_status = EVENT_STATUS_NONE;
    random_events->pirates_status = EVENT_STATUS_NONE;
    random_events->plague_status = EVENT_STATUS_NONE;
    random_events->rebellion_status = EVENT_STATUS_NONE;
    random_events->donation_status = EVENT_STATUS_NONE;
    random_events->depletion_status = EVENT_STATUS_NONE;
    random_events->new_mine_status = EVENT_STATUS_NONE;
    random_events->population_boom_status = EVENT_STATUS_NONE;
    random_events->good_moon_status = EVENT_STATUS_NONE;
    random_events->bad_moon_status = EVENT_STATUS_NONE;
    random_events->red_conjunction_status = EVENT_STATUS_NONE;
    random_events->green_conjunction_status = EVENT_STATUS_NONE;
    random_events->blue_conjunction_status = EVENT_STATUS_NONE;
    random_events->mana_short_status = EVENT_STATUS_NONE;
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
                case 1:
                    if (!(abilities & HERO_SUPER_LEADERSHIP) && fighter_picks > 0) {
                        if (abilities & HERO_LEADERSHIP) {
                            abilities = abilities ^ HERO_LEADERSHIP;
                            abilities = abilities | HERO_SUPER_LEADERSHIP;
                        } else
                            abilities = abilities | HERO_LEADERSHIP;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 2:
                    if (!(abilities & HERO_SUPER_LEGENDARY) && fighter_picks > 0) {
                        if (abilities & HERO_LEGENDARY) {
                            abilities = abilities ^ HERO_LEGENDARY;
                            abilities = abilities | HERO_SUPER_LEGENDARY;
                        } else
                            abilities = abilities | HERO_LEGENDARY;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 3:
                    if (!(abilities & HERO_SUPER_ARMSMASTER) && fighter_picks > 0) {
                        if (abilities & HERO_ARMSMASTER) {
                            abilities = abilities ^ HERO_ARMSMASTER;
                            abilities = abilities | HERO_SUPER_ARMSMASTER;
                        } else
                            abilities = abilities | HERO_ARMSMASTER;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 4:
                    if (!(abilities & HERO_SUPER_BLADEMASTER) && fighter_picks > 0) {
                        if (abilities & HERO_BLADEMASTER) {
                            abilities = abilities ^ HERO_BLADEMASTER;
                            abilities = abilities | HERO_SUPER_BLADEMASTER;
                        } else
                            abilities = abilities | HERO_BLADEMASTER;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 5:
                    if (!(abilities & HERO_SUPER_MIGHT) && fighter_picks > 0) {
                        if (abilities & HERO_MIGHT) {
                            abilities = abilities ^ HERO_MIGHT;
                            abilities = abilities | HERO_SUPER_MIGHT;
                        } else
                            abilities = abilities | HERO_MIGHT;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 6:
                    if (!(abilities & HERO_SUPER_CONSTITUTION) && fighter_picks > 0) {
                        if (abilities & HERO_CONSTITUTION) {
                            abilities = abilities ^ HERO_CONSTITUTION;
                            abilities = abilities | HERO_SUPER_CONSTITUTION;
                        } else
                            abilities = abilities | HERO_CONSTITUTION;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                /* BUG: a hero without a magical ranged attack can be given Arcane Power, which does
                   nothing for it, and once it has it, each further roll of it spends a pick on
                   nothing. Case 7 bars only the Knight (hero_type 31), and tests ranged_attack_type
                   31-38 only for the step up to the super form. Fixed in CP 1.60 (M801FIX). */
                case 7:  /* not for the Knight (31); super only with a magical ranged attack, so a
                            hero without one who has Arcane Power spends the pick for nothing */
                    if (!(abilities & HERO_SUPER_ARCANE_POWER) && mage_picks > 0 && hero_type != 31) {
                        if ((abilities & HERO_ARCANE_POWER)
                            && magic_exe_unit_types[hero_type].ranged_attack_type >= RANGED_FIREBALL
                                && magic_exe_unit_types[hero_type].ranged_attack_type <= RANGED_NATURE) {
                            abilities = abilities ^ HERO_ARCANE_POWER;
                            abilities = abilities | HERO_SUPER_ARCANE_POWER;
                        } else
                            abilities = abilities | HERO_ARCANE_POWER;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 8:
                    if (!(abilities & HERO_SUPER_PRAYERMASTER) && mage_picks > 0) {
                        if (abilities & HERO_PRAYERMASTER) {
                            abilities = abilities ^ HERO_PRAYERMASTER;
                            abilities = abilities | HERO_SUPER_PRAYERMASTER;
                        } else
                            abilities = abilities | HERO_PRAYERMASTER;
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
                case 10:  /* not for the Chosen (34) */
                    if (!(abilities & HERO_NOBLE) && hero_type != 34) {
                        abilities = abilities | HERO_NOBLE;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 11:  /* not for a hero with Magic Immunity */
                    if (!(abilities & HERO_CHARMED) &&
                        !(magic_exe_unit_types[hero_type].immunities & ABILITY_MAGIC_IMMUNITY)) {
                        abilities = abilities | HERO_CHARMED;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 12:
                    if (!(abilities & HERO_LUCKY)) {
                        abilities = abilities | HERO_LUCKY;
                        fighter_picks--;
                        mage_picks--;
                    }
                    /* BUG: a hero that rolls Lucky gets Agility as well if it has a fighter pick
                       left, and one that has Lucky gets Agility twice as often as other abilities.
                       Case 12 has no break and runs on into case 13. */
                case 13:
                    if (!(abilities & HERO_SUPER_AGILITY) && fighter_picks > 0) {
                        if (abilities & HERO_AGILITY) {
                            abilities = abilities ^ HERO_AGILITY;
                            abilities = abilities | HERO_SUPER_AGILITY;
                        } else
                            abilities = abilities | HERO_AGILITY;
                        fighter_picks--;
                        mage_picks--;
                    }
                    break;
                case 14:
                    if (!(abilities & HERO_SUPER_SAGE) && mage_picks > 0) {
                        if (abilities & HERO_SAGE) {
                            abilities = abilities ^ HERO_SAGE;
                            abilities = abilities | HERO_SUPER_SAGE;
                        } else
                            abilities = abilities | HERO_SAGE;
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

/* Empties the End of Turn Summary's logs, ready for the events of a new game or a new turn. */
void far Clear_End_Of_Turn_Summary(void)
{
    unused_num_disbanded_units = 0;
    unused_num_killed_units = 0;
    unused_m_unit_dissipated_count = 0;
    unused_m_city_dissipated_count = 0;
    unused_global_spells_dissipated = 0;
    unused_num_grown_cities = 0;
    unused_magic_exe_num_city_deaths = 0;
    unused_destroyed_buildings_count = 0;
    unused_num_deserted_outposts = 0;
    unused_num_grown_outposts = 0;
}

/* Sets a hero's three item slots (1 sword, 2 bow, 3 sword or stave, 4 stave, 5 armor, 6 misc)
   from its unit type's slot kind: 1 bow, 2 sword or stave, 3 stave and two misc, else sword.
   WIZARDS.EXE's Set_Hero_Item_Slots; nothing in MAGIC.EXE calls it. */
void far Unused_Set_Hero_Item_Slots(int unit_type, int *item_slots)
{
    if (magic_exe_unit_types[unit_type].building_2_or_slots == 2) {
        item_slots[0] = 3;
        item_slots[1] = 5;
        item_slots[2] = 6;
    } else if (magic_exe_unit_types[unit_type].building_2_or_slots == 3) {
        item_slots[0] = 4;
        item_slots[1] = 6;
        item_slots[2] = 6;
    } else if (magic_exe_unit_types[unit_type].building_2_or_slots == 1) {
        item_slots[0] = 2;
        item_slots[1] = 5;
        item_slots[2] = 6;
    } else {
        item_slots[0] = 1;
        item_slots[1] = 5;
        item_slots[2] = 6;
    }
}

/* Gathers a computer wizard's spell books into fewer realms: for each pair of realms in turn
   (Death or Life against Chaos, Nature, Sorcery; Sorcery against Chaos, Nature) that the wizard
   both holds, a coin flip moves all the books of one realm into the other. */
void far Concentrate_Spell_Books(int player)
{
    /* spell_books by realm: 0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death */
    if (wizard_records[player].spell_books[REALM_DEATH] != 0 && wizard_records[player].spell_books[REALM_CHAOS] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[REALM_DEATH] += wizard_records[player].spell_books[REALM_CHAOS];
            wizard_records[player].spell_books[REALM_CHAOS] = 0;
        } else {
            wizard_records[player].spell_books[REALM_CHAOS] += wizard_records[player].spell_books[REALM_DEATH];
            wizard_records[player].spell_books[REALM_DEATH] = 0;
        }
    }
    if (wizard_records[player].spell_books[REALM_DEATH] != 0 && wizard_records[player].spell_books[REALM_NATURE] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[REALM_DEATH] += wizard_records[player].spell_books[REALM_NATURE];
            wizard_records[player].spell_books[REALM_NATURE] = 0;
        } else {
            wizard_records[player].spell_books[REALM_NATURE] += wizard_records[player].spell_books[REALM_DEATH];
            wizard_records[player].spell_books[REALM_DEATH] = 0;
        }
    }
    if (wizard_records[player].spell_books[REALM_DEATH] != 0 &&
        wizard_records[player].spell_books[REALM_SORCERY] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[REALM_DEATH] += wizard_records[player].spell_books[REALM_SORCERY];
            wizard_records[player].spell_books[REALM_SORCERY] = 0;
        } else {
            wizard_records[player].spell_books[REALM_SORCERY] += wizard_records[player].spell_books[REALM_DEATH];
            wizard_records[player].spell_books[REALM_DEATH] = 0;
        }
    }
    if (wizard_records[player].spell_books[REALM_LIFE] != 0 && wizard_records[player].spell_books[REALM_CHAOS] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[REALM_LIFE] += wizard_records[player].spell_books[REALM_CHAOS];
            wizard_records[player].spell_books[REALM_CHAOS] = 0;
        } else {
            wizard_records[player].spell_books[REALM_CHAOS] += wizard_records[player].spell_books[REALM_LIFE];
            wizard_records[player].spell_books[REALM_LIFE] = 0;
        }
    }
    if (wizard_records[player].spell_books[REALM_LIFE] != 0 && wizard_records[player].spell_books[REALM_NATURE] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[REALM_LIFE] += wizard_records[player].spell_books[REALM_NATURE];
            wizard_records[player].spell_books[REALM_NATURE] = 0;
        } else {
            wizard_records[player].spell_books[REALM_NATURE] += wizard_records[player].spell_books[REALM_LIFE];
            wizard_records[player].spell_books[REALM_LIFE] = 0;
        }
    }
    if (wizard_records[player].spell_books[REALM_LIFE] != 0 && wizard_records[player].spell_books[REALM_SORCERY] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[REALM_LIFE] += wizard_records[player].spell_books[REALM_SORCERY];
            wizard_records[player].spell_books[REALM_SORCERY] = 0;
        } else {
            wizard_records[player].spell_books[REALM_SORCERY] += wizard_records[player].spell_books[REALM_LIFE];
            wizard_records[player].spell_books[REALM_LIFE] = 0;
        }
    }
    if (wizard_records[player].spell_books[REALM_SORCERY] != 0 &&
        wizard_records[player].spell_books[REALM_CHAOS] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[REALM_SORCERY] += wizard_records[player].spell_books[REALM_CHAOS];
            wizard_records[player].spell_books[REALM_CHAOS] = 0;
        } else {
            wizard_records[player].spell_books[REALM_CHAOS] += wizard_records[player].spell_books[REALM_SORCERY];
            wizard_records[player].spell_books[REALM_SORCERY] = 0;
        }
    }
    /* BUG: a computer wizard left with spell books in both Chaos and Nature keeps both realms:
       Oberic, who has only those two, and one whose Death or Life books went into Chaos or
       Nature with the other still held. The pairs end here with Sorcery against Nature; none
       tests spell_books[REALM_CHAOS] against spell_books[REALM_NATURE]. Fixed in CP 1.60 (M787FIX). */
    if (wizard_records[player].spell_books[REALM_SORCERY] != 0 &&
        wizard_records[player].spell_books[REALM_NATURE] != 0) {
        if (Roll_Die(2) == 1) {
            wizard_records[player].spell_books[REALM_SORCERY] += wizard_records[player].spell_books[REALM_NATURE];
            wizard_records[player].spell_books[REALM_NATURE] = 0;
        } else {
            wizard_records[player].spell_books[REALM_NATURE] += wizard_records[player].spell_books[REALM_SORCERY];
            wizard_records[player].spell_books[REALM_SORCERY] = 0;
        }
    }
}

/* Returns the casting skill that player's skill points give: each point of skill costs two
   points more than the last (2, 4, 6, ...), and a point of skill only part paid for counts in
   full; Archmage adds 10. */
int far Calculate_Skill(int player)
{
    int step = 0;
    int skill = 0;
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


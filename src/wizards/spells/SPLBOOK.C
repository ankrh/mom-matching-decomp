/*
 * The pages of the spell books: listing the human player's spells for overland and combat, laying them
 * out, and drawing the open book with its leaf turning.
 */
#include "GLOBALS.H"
struct Spell_Book_Page *spell_book_pages;
int anim_frame;             /* frame of the spell book's and combat cursor's animations */
int realm_bar_pictures[NUM_REALMS];          /* by realm: copy of its cost bar segment picture */
int casting_limit;             /* mana the caster may spend per turn: min(skill, mana + income); in combat
                                  what is left to it */
int *research_per_realm;            /* by realm: research points per turn, with the realm's bonus */
int mana_income;             /* mana per turn from power, less upkeep */
int far *spell_list;        /* spell numbers for the book; negative: researchable, not known */
int num_spell_book_pages;
int num_combat_spell_or_sorcery;             /* spells in Combat Spells (ordering 1) or Sorcery */
int num_enchantment_or_life;             /* spells in Enchantment (ordering 1) or Life */
int num_unit_spell_or_nature;             /* spells in Unit Spells (ordering 1) or Nature */
int num_city_spell_or_death;             /* spells in City Spells (ordering 1) or Death */
int num_special_or_chaos;             /* spells in Special Spells (ordering 1) or Chaos */
int num_summoning_or_arcane;             /* spells in Summoning (ordering 1) or Arcane */

/* Appends to list[scratch_count++] the human wizard's spells for a spell book, by mode: SPELLS_OVERLAND the
   known ones that may be cast overland, SPELLS_COMBAT the known ones that may be cast in combat, SPELLS_ALL
   every known one and, negated, every learnable one. */
void far List_Wizard_Spells(int mode, int far *list)
{
    register int realm;
    register int slot;
    int listed;    /* 0 not listed, 1 known, 2 learnable */
    int spell;

    for (realm = 0; realm < NUM_REALMS; realm++) {
        for (slot = 0; slot < SPELLS_PER_REALM; slot++) {
            listed = 0;
            spell = realm * SPELLS_PER_REALM + slot + 1;
            switch (mode) {
            case SPELLS_OVERLAND:
                if (wizard_records[PLAYER_HUMAN].spell_status[realm][slot] == SPELL_STATUS_KNOWN &&
                    spell_data[spell].eligibility > ELIGIBILITY_COMBAT_ONLY &&
                    spell_data[spell].eligibility != ELIGIBILITY_NOT_IN_BOOKS)
                    listed = 1;
                break;
            case SPELLS_COMBAT:
                if (wizard_records[PLAYER_HUMAN].spell_status[realm][slot] == SPELL_STATUS_KNOWN &&
                    spell_data[spell].eligibility != ELIGIBILITY_OVERLAND_ONLY &&
                    spell_data[spell].eligibility != ELIGIBILITY_NOT_IN_BOOKS)
                    listed = 1;
                break;
            case SPELLS_ALL:
                if (wizard_records[PLAYER_HUMAN].spell_status[realm][slot] > SPELL_STATUS_UNKNOWN) {
                    if (wizard_records[PLAYER_HUMAN].spell_status[realm][slot] == SPELL_STATUS_KNOWN)
                        listed = 1;
                    else
                        listed = 2;
                }
                break;
            }
            if (listed > 0) {
                if (listed == 1)
                    list[scratch_count] = spell;
                else
                    list[scratch_count] = -spell;
                scratch_count++;
            }
        }
    }
}

/* Appends to list[scratch_count++] every spell of the realm that may be cast in combat: a casting creature's spells. */
void far List_Realm_Combat_Spells(int far *list, int realm)
{
    register int slot;
    int spell;
    int realm_copy;     /* a copy of realm */
    int unused_listed;

    realm_copy = realm;
    for (slot = 0; slot < SPELLS_PER_REALM; slot++) {
        unused_listed = 0;
        spell = realm_copy * SPELLS_PER_REALM + slot + 1;
        if (spell_data[spell].eligibility != ELIGIBILITY_OVERLAND_ONLY) {
            list[scratch_count] = spell;
            scratch_count++;
        }
    }
}

/* Counts the scratch_count spells of spell_list into num_summoning_or_arcane.. by their section when
   settings.spell_book_ordering is 1, else by their realm. */
void far Count_Spell_Book_Groups(void)
{
    int i;

    if (settings.spell_book_ordering == 1) {
        for (i = 0; i < scratch_count; i++) {
            switch (spell_data[abs(spell_list[i])].section) {
            case SECTION_SUMMONING:
                num_summoning_or_arcane++;
                break;
            case SECTION_SPECIAL:
                num_special_or_chaos++;
                break;
            case SECTION_CITY:
                num_city_spell_or_death++;
                break;
            case SECTION_ENCHANTMENT:
                num_enchantment_or_life++;
                break;
            case SECTION_UNIT:
                num_unit_spell_or_nature++;
                break;
            case SECTION_COMBAT:
                num_combat_spell_or_sorcery++;
                break;
            default:
                break;
            }
        }
    } else {
        for (i = 0; i < scratch_count; i++) {
            switch (spell_data[abs(spell_list[i])].realm) {
            case REALM_ARCANE:
                num_summoning_or_arcane++;
                break;
            case REALM_CHAOS:
                num_special_or_chaos++;
                break;
            case REALM_DEATH:
                num_city_spell_or_death++;
                break;
            case REALM_LIFE:
                num_enchantment_or_life++;
                break;
            case REALM_NATURE:
                num_unit_spell_or_nature++;
                break;
            case REALM_SORCERY:
                num_combat_spell_or_sorcery++;
                break;
            }
        }
    }
}

/* Builds the human wizard's overland spell book: its research per realm, mana income and casting_limit,
   and the pages of the List_Wizard_Spells list of mode, spells_per_page to a page: the casting book
   (SPELLS_OVERLAND, SPELLS_PER_PAGE), or the Apprentice and research book (SPELLS_ALL, SPELLS_PER_RESEARCH_PAGE),
   which ends with the
   "Research" and "Spells" pages of the research candidates. */
void far Build_Overland_Spell_Book(int mode, int spells_per_page)
{
    int i;
    int research;
    int count;      /* also the unused mana and skill shares, and a realm's research bonus */
    int j;          /* also the empty research slots skipped */
    int hero_skill;

    spell_list = Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 0xD));
    research_per_realm = Near_Allocate_First(NUM_REALMS * sizeof(int));
    num_city_spell_or_death = 0;
    num_special_or_chaos = 0;
    num_summoning_or_arcane = 0;
    num_enchantment_or_life = 0;
    num_unit_spell_or_nature = 0;
    num_combat_spell_or_sorcery = 0;
    scratch_count = 0;
    num_spell_book_pages = 0;
    Compute_Wizards_Power();
    Distribute_Power(&count, &count, &research, PLAYER_HUMAN);
    for (i = 0; i < NUM_REALMS; i++) {
        /* BUG: a Conjurer's research book shows the turns to research every Death and Arcane spell
           with the 25% bonus for summonings, and those of the summonings of the other realms without
           it. Each realm's research_per_realm takes Spell_Research_Bonus of its first spell, i * 40 + 1
           (Skeletons and Magic Spirit are summonings; Earth to Mud, Resist Magic, Warp Wood and Bless
           are not), but the summoning bonus goes by the spell's own type, as Mana_Research_Skill_Income
           gives it to the spell being researched. Fixed in CP 1.60 (W652FIX). */
        count = Spell_Research_Bonus(PLAYER_HUMAN, i * SPELLS_PER_REALM + 1);
        research_per_realm[i] = research + (int)((long)research * count / 100L);
    }
    wizard_records[PLAYER_HUMAN].skill = Calculate_Wizard_Skill(PLAYER_HUMAN);
    /* BUG: a wizard whose power times the percent of it going to mana passes 32767 (over 327 power
       with all of it to mana) may be shown too many turns to cast in the spell book.
       wizard_records[PLAYER_HUMAN].mana_percent * power overflows an int, so mana_income, and with it
       casting_limit, comes out too small or negative. Fixed in CP 1.60 (W450FIX). */
    mana_income = wizard_records[PLAYER_HUMAN].mana_percent * wizard_records[PLAYER_HUMAN].power / 100 -
        Total_Mana_Upkeep(PLAYER_HUMAN);
    hero_skill = Hero_Caster_Skill_Bonus(PLAYER_HUMAN);
    if (mana_income + wizard_records[PLAYER_HUMAN].mana > wizard_records[PLAYER_HUMAN].skill + hero_skill)
        casting_limit = wizard_records[PLAYER_HUMAN].skill + hero_skill;
    else if (mana_income + wizard_records[PLAYER_HUMAN].mana > 0)
        casting_limit = mana_income + wizard_records[PLAYER_HUMAN].mana;
    else
        casting_limit = 0;
    List_Wizard_Spells(mode, spell_list);
    Count_Spell_Book_Groups();
    /* pages: each group's, rounded up, and room for three more */
    count = (num_city_spell_or_death + spells_per_page - 1) / spells_per_page;
    count += (num_special_or_chaos + spells_per_page - 1) / spells_per_page;
    count += (num_summoning_or_arcane + spells_per_page - 1) / spells_per_page;
    count += (num_enchantment_or_life + spells_per_page - 1) / spells_per_page;
    count += (num_unit_spell_or_nature + spells_per_page - 1) / spells_per_page;
    count += (num_combat_spell_or_sorcery + spells_per_page - 1) / spells_per_page;
    spell_book_pages = Near_Allocate_Next((count + 3) * sizeof(struct Spell_Book_Page));
    for (i = 0; i < count + 3; i++) {
        spell_book_pages[i].num_spells = 0;
        strcpy(spell_book_pages[i].title, "");
        for (j = 0; j < spells_per_page; j++)
            spell_book_pages[i].spells[j] = SPELL_NONE;
    }
    Build_Spell_Book_Pages(spells_per_page);
    if (spells_per_page == SPELLS_PER_RESEARCH_PAGE) {
        research_spell_book_page = num_spell_book_pages;
        j = 0;
        for (i = 0; i < SPELLS_PER_RESEARCH_PAGE; i++) {
            if (wizard_records[PLAYER_HUMAN].research_spells[i] > SPELL_NONE)
                spell_list[i - j] = wizard_records[PLAYER_HUMAN].research_spells[i];
            else
                j++;
        }
        Add_Spell_Book_Pages(SPELLS_PER_RESEARCH_PAGE - j, SECTION_ANY, "Research", spells_per_page);
        j = 0;
        for (i = 0; i < SPELLS_PER_RESEARCH_PAGE; i++) {
            if (wizard_records[PLAYER_HUMAN].research_spells[i + SPELLS_PER_RESEARCH_PAGE] > SPELL_NONE)
                spell_list[i - j] = wizard_records[PLAYER_HUMAN].research_spells[i + SPELLS_PER_RESEARCH_PAGE];
            else
                j++;
        }
        Add_Spell_Book_Pages(SPELLS_PER_RESEARCH_PAGE - j, SECTION_ANY, "Spells", spells_per_page);
    }
}

/* Returns how many turns the player needs to cast the spell overland: its casting cost over the mana it
   may spend a turn (its skill, but at most its mana plus mana income), rounded down; 999 if it may spend
   none. */
int far Unused_Turns_To_Cast_Spell(int player, int spell)
{
    register int wizard;    /* a copy of player */
    int per_turn;
    int cost;
    int income;

    wizard = player;
    wizard_records[wizard].skill = Calculate_Wizard_Skill(wizard);
    income = wizard_records[wizard].mana_percent * wizard_records[wizard].power / 100 - Total_Mana_Upkeep(wizard);
    if (income + wizard_records[wizard].mana > wizard_records[wizard].skill)
        per_turn = wizard_records[wizard].skill;
    else if (income + wizard_records[wizard].mana > 0)
        per_turn = income + wizard_records[wizard].mana;
    else
        per_turn = 0;
    cost = Calculate_Spell_Cost(wizard, spell, 0);
    if (per_turn == 0)
        return 999;
    else
        return cost / per_turn;
}

/* Builds the combat spell book of caster (a battle unit, or CASTER_WIZARD + the player), 6 spells to a page:
   a creature's realm spells, or the wizard's with a hero's own and its item's; returns 1 if it can cast any now. */
int far Build_Combat_Spell_Book(int caster)
{
    register int i;
    int n;     /* the cost multiplier, then the hero's unit type, its hero slot, the page count */
    int slot;
    int can_cast;
    int k;
    int listed;
    int item_spell;

    Near_Allocate_Mark();
    Mark_Space(screen_space);
    spell_list = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 0xD));
    num_city_spell_or_death = 0;
    num_special_or_chaos = 0;
    num_summoning_or_arcane = 0;
    num_enchantment_or_life = 0;
    num_unit_spell_or_nature = 0;
    num_combat_spell_or_sorcery = 0;
    scratch_count = 0;
    num_spell_book_pages = 0;
    if (caster > CASTER_WIZARD - 1) {
        n = Combat_Cost_Multiplier(PLAYER_HUMAN);
        casting_limit = wizard_records[PLAYER_HUMAN].combat_skill_left;
        if ((int)(wizard_records[PLAYER_HUMAN].mana * 10L / n) < casting_limit)
            casting_limit = (int)(wizard_records[PLAYER_HUMAN].mana * 10L / n);
    } else {
        casting_limit = battle_units[caster].mana;
    }
    if (caster < CASTER_WIZARD) {
        if (battle_units[caster].immunities & (ABILITY_CASTER_20 | ABILITY_CASTER_40)) {
            /* a Caster creature casts its realm's spells */
            List_Realm_Combat_Spells(spell_list, battle_units[caster].race - RACE_NATURE);
        } else {
            List_Wizard_Spells(SPELLS_COMBAT, spell_list);
            n = unit_list[battle_units[caster].unit_idx].unit_type;
            for (i = 0; i < NUM_HERO_SPELLS; i++) {
                listed = 0;
                /* BUG: a hero's own Life spells from True Light on and its Death spells (Prayer, Holy
                   Word, Black Sleep, Wrack and the like) are missing from the human's combat spell
                   book unless the wizard knows them, and so is every spell the hero holds after one.
                   hero_stats[].spells[] is a signed char, so a spell number of 128 or more reads
                   negative, is taken for the end of the list by "<= SPELL_NONE" and stops the loop.
                   Fixed in CP 1.60 (IW074). */
                if (hero_stats[PLAYER_HUMAN][n].spells[i] <= SPELL_NONE) {
                    break;
                } else {
                    for (k = 0; k < scratch_count; k++) {
                        if (hero_stats[PLAYER_HUMAN][n].spells[i] == spell_list[k])
                            listed = 1;
                    }
                    if (listed == 0) {
                        spell_list[scratch_count] = hero_stats[PLAYER_HUMAN][n].spells[i];
                        scratch_count++;
                    }
                }
            }
            if (battle_units[caster].charges > 0) {
                n = unit_list[battle_units[caster].unit_idx].hero_idx;
                item_spell = item_list[wizard_records[battle_units[caster].owner].heroes[n].items[0]].spell;
                if (item_spell > SPELL_NONE) {
                    listed = 0;
                    for (k = 0; k < scratch_count; k++) {
                        if (spell_list[k] == item_spell)
                            listed = 1;
                    }
                    if (listed == 0) {
                        spell_list[scratch_count] = item_spell;
                        scratch_count++;
                    }
                }
            }
        }
    } else {
        List_Wizard_Spells(SPELLS_COMBAT, spell_list);
    }
    /* a spell is castable if affordable and not barred by the terrain, as Draw_Combat_Spell_Book_Page shows */
    can_cast = 0;
    if (caster > CASTER_WIZARD - 1) {
        for (i = 0; i < scratch_count; i++) {
            if (Calculate_Spell_Cost(caster - CASTER_WIZARD, abs(spell_list[i]), 1) <= casting_limit &&
                (spell_data[abs(spell_list[i])].type != SPELL_TYPE_SUMMONING ||
                    combat_terrain != COMBAT_TERRAIN_WATER ||
                    (unit_types[spell_data[abs(spell_list[i])].effect.w].movement_flags & ABILITY_FLYING) != 0 ||
                    (unit_types[spell_data[abs(spell_list[i])].effect.w].abilities & ABILITY_NON_CORPOREAL)) &&
                (spell_list[i] != SPELL_CRACKS_CALL || combat_terrain != COMBAT_TERRAIN_WATER))
                can_cast = 1;
        }
    } else if (battle_units[caster].charges > 0) {
        can_cast = 1;
    } else {
        for (i = 0; i < scratch_count; i++) {
            if (spell_data[abs(spell_list[i])].cost <= casting_limit &&
                (spell_data[abs(spell_list[i])].type != SPELL_TYPE_SUMMONING ||
                    combat_terrain != COMBAT_TERRAIN_WATER ||
                    (unit_types[spell_data[abs(spell_list[i])].effect.w].movement_flags & ABILITY_FLYING) != 0 ||
                    (unit_types[spell_data[abs(spell_list[i])].effect.w].abilities & ABILITY_NON_CORPOREAL)) &&
                (spell_list[i] != SPELL_CRACKS_CALL || combat_terrain != COMBAT_TERRAIN_WATER))
                can_cast = 1;
        }
    }
    Count_Spell_Book_Groups();
    n = (num_city_spell_or_death + SPELLS_PER_PAGE - 1) / SPELLS_PER_PAGE;
    n += (num_special_or_chaos + SPELLS_PER_PAGE - 1) / SPELLS_PER_PAGE;
    n += (num_summoning_or_arcane + SPELLS_PER_PAGE - 1) / SPELLS_PER_PAGE;
    n += (num_enchantment_or_life + SPELLS_PER_PAGE - 1) / SPELLS_PER_PAGE;
    n += (num_unit_spell_or_nature + SPELLS_PER_PAGE - 1) / SPELLS_PER_PAGE;
    n += (num_combat_spell_or_sorcery + SPELLS_PER_PAGE - 1) / SPELLS_PER_PAGE;
    /* the pages reuse the combat path buffer */
    spell_book_pages = (struct Spell_Book_Page *)combat_path_from_cells;
    for (i = 0; i < n + 3; i++) {
        spell_book_pages[i].num_spells = 0;
        strcpy(spell_book_pages[i].title, "");
        for (slot = 0; slot < SPELLS_PER_PAGE; slot++)
            spell_book_pages[i].spells[slot] = SPELL_NONE;
    }
    Build_Spell_Book_Pages(SPELLS_PER_PAGE);
    Undo_Space_To_Mark(screen_space);
    /* BUG: a combat spell book with exactly as many pages as the page the last one was left open at
       (a caster with fewer spells than the last, say) opens at two blank pages past its end.
       combat_spell_book_page is compared with num_spell_book_pages by > where >= was meant. */
    if (combat_spell_book_page > num_spell_book_pages)
        combat_spell_book_page = num_spell_book_pages - 2;
    return can_cast;
}

/* Draws a page of the overland spell book into bitmap: for each of its spells the name, the casting cost
   in MP (left to pay for the spell being cast) and a bar of the turns it takes, "Instant" (or "Special") if
   castable now. */
void far Draw_Overland_Spell_Book_Page(struct Spell_Book_Page page, int bitmap)
{
    register int row;
    int j;
    char colors[5];
    int spell;      /* negative: not yet known */
    int cost;
    int mana_left;  /* mana the wizard may still spend this turn */
    int turns;      /* turns to cast, one bar segment each */
    int width;
    char cost_text[10];
    char name[20];

    Draw_Picture_To_Bitmap(spell_book_page_picture, bitmap);
    for (row = 0; row < SPELLS_PER_PAGE; row++) {
        if (page.num_spells > row) {
            colors[0] = 0xB8;
            for (j = 1; j < 5; j++)
                colors[j] = 0xBB;
            Set_Font_Colors(1, colors);
            spell = page.spells[row];
            cost = abs(spell) == wizard_records[PLAYER_HUMAN].casting_spell ?
                wizard_records[PLAYER_HUMAN].casting_cost_left :
                Calculate_Spell_Cost(PLAYER_HUMAN, abs(spell), 0);
            if (casting_limit == 0)
                turns = 40;
            else
                turns = cost / casting_limit;
            if (turns > 40)
                turns = 40;
            if (turns < 1) {
                turns = 1;
                mana_left = wizard_records[PLAYER_HUMAN].skill_left > wizard_records[PLAYER_HUMAN].mana ?
                    wizard_records[PLAYER_HUMAN].mana :
                    wizard_records[PLAYER_HUMAN].skill_left;
                if (mana_left >= cost) {
                    if (spell_data[abs(spell)].type == SPELL_TYPE_ITEM_CREATION) {
                        width = Get_String_Width("Special");
                        Clear_Bitmap_Rectangle(9, row * 22 + 7, width + 12, row * 22 + 12, bitmap);
                        Draw_String_To_Bitmap(9, row * 22 + 7, "Special", bitmap);
                    } else {
                        width = Get_String_Width("Instant");
                        Clear_Bitmap_Rectangle(9, row * 22 + 7, width + 12, row * 22 + 12, bitmap);
                        Draw_String_To_Bitmap(9, row * 22 + 7, "Instant", bitmap);
                    }
                }
                Clear_Bitmap_Rectangle(0, row * 22 + 7, 8, row * 22 + 12, bitmap);
                Draw_Bitmap_To_Bitmap(1, row * 22 + 7, bitmap, realm_bar_pictures[spell_data[abs(spell)].realm]);
            } else {
                /* twenty segments to a line, on two lines */
                if (turns < 20) {
                    Clear_Bitmap_Rectangle(0, row * 22 + 7, turns * 6 + 3, row * 22 + 12, bitmap);
                } else {
                    Clear_Bitmap_Rectangle(0, row * 22 + 7, 121, row * 22 + 12, bitmap);
                    Clear_Bitmap_Rectangle(0, row * 22 + 13, (turns - 20) * 6 + 3, row * 22 + 19, bitmap);
                }
                for (j = 0; j < turns; j++) {
                    if (j < 20)
                        Draw_Bitmap_To_Bitmap(j * 6 + 1, row * 22 + 7, bitmap,
                            realm_bar_pictures[spell_data[abs(spell)].realm]);
                    else
                        Draw_Bitmap_To_Bitmap(j % 20 * 6 + 1, row * 22 + 13, bitmap,
                            realm_bar_pictures[spell_data[abs(spell)].realm]);
                }
            }
            /* the spell being cast is named in another color */
            if (abs(spell) == wizard_records[PLAYER_HUMAN].casting_spell) {
                for (j = 0; j < 5; j++)
                    colors[j] = 0xC6;
            } else {
                colors[0] = 0xB8;
                for (j = 1; j < 5; j++)
                    colors[j] = 0xBB;
            }
            Set_Font_Colors(1, colors);
            Far_String_Copy(name, 0, spell_data[abs(spell)].name);
            width = Get_String_Width(name);
            Clear_Bitmap_Rectangle(0, row * 22, width + 3, row * 22 + 5, bitmap);
            Draw_String_To_Bitmap(0, row * 22, name, bitmap);
            cost = abs(spell) == wizard_records[PLAYER_HUMAN].casting_spell ?
                wizard_records[PLAYER_HUMAN].casting_cost_left :
                Calculate_Spell_Cost(PLAYER_HUMAN, abs(spell), 0);
            if (cost < 0)
                cost = 0;
            if (cost == 0 && spell_data[abs(spell)].type == SPELL_TYPE_ITEM_CREATION)
                strcpy(cost_text, "?");
            else
                itoa(cost, cost_text, 10);
            strcat(cost_text, " MP");
            width = Get_String_Width(cost_text);
            Clear_Bitmap_Rectangle(118 - width, row * 22, 121, row * 22 + 5, bitmap);
            Draw_String_Right_To_Bitmap(121, row * 22, cost_text, bitmap);
        } else {
            Clear_Bitmap_Rectangle(0, row * 22, 121, row * 22 + 17, bitmap);
        }
    }
}

/* Draws a page of the combat spell book of caster (a battle unit, or CASTER_WIZARD + the player) into bitmap:
   for each spell its name, its cost in MP ("Item" for an item's charges) and a bar of how often it may be cast now,
   none (and a grayed name) where it cannot. */
void far Draw_Combat_Spell_Book_Page(struct Spell_Book_Page page, int bitmap, int caster)
{
    register int row;
    int j;
    char colors[5];
    int spell;      /* negative: not yet known */
    int cost;       /* COST_ITEM_SPELL: cast from the hero's item */
    int casts;      /* casts the mana allows, one bar segment each */
    int width;      /* also the mana a wizard may spend */
    char cost_text[10];
    char name[20];

    Draw_Picture_To_Bitmap(spell_book_page_picture, bitmap);
    for (row = 0; row < SPELLS_PER_PAGE; row++) {
        if (page.num_spells > row) {
            spell = page.spells[row];
            /* LATENT BUG: battle unit 19's spell book would show its spells' costs, and how often it
               may cast them, at the human wizard's cost of them, not their own. caster < CASTER_WIZARD - 1 is tested
               where < CASTER_WIZARD was meant; but the two sides bring at most 18 units, and those summoned in
               battle cast no spells. Fixed in CP 1.60 (W720FIX). */
            cost = caster < CASTER_WIZARD - 1 ? spell_data[abs(spell)].cost :
                Calculate_Spell_Cost(PLAYER_HUMAN, abs(spell), 1);
            if (cost == 0) {
                casts = 40;
            } else {
                if (caster > CASTER_WIZARD - 1) {
                    casts = Combat_Cost_Multiplier(PLAYER_HUMAN);
                    width = wizard_records[PLAYER_HUMAN].combat_skill_left;
                    if ((int)(wizard_records[PLAYER_HUMAN].mana * 10L / casts) < width)
                        width = (int)(wizard_records[PLAYER_HUMAN].mana * 10L / casts);
                    if (cost > width)
                        casts = 0;
                    else
                        casts = width / cost;
                } else {
                    if (cost > casting_limit)
                        casts = 0;
                    else
                        casts = casting_limit / cost;
                    if (battle_units[caster].charges > 0 &&
                        item_list[wizard_records[PLAYER_HUMAN]
                            .heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[0]].spell == spell) {
                        casts = battle_units[caster].charges;
                        cost = COST_ITEM_SPELL;
                    }
                }
                /* spells that cannot be cast in this combat get no bar */
                if ((spell_data[abs(spell)].type == SPELL_TYPE_CITY_ENCHANTMENT
                    || abs(spell) == SPELL_WALL_OF_STONE) &&
                    (combat_attacker == PLAYER_HUMAN || combat_target_type != COMBAT_TARGET_CITY))
                    casts = 0;
                if (spell_data[abs(spell)].type == SPELL_TYPE_SUMMONING && combat_terrain == COMBAT_TERRAIN_WATER &&
                    (unit_types[spell_data[abs(spell)].effect.w].movement_flags & ABILITY_FLYING) == 0 &&
                    !(unit_types[spell_data[abs(spell)].effect.w].abilities & ABILITY_NON_CORPOREAL))
                    casts = 0;
                if (spell == SPELL_CRACKS_CALL && combat_terrain == COMBAT_TERRAIN_WATER)
                    casts = 0;
            }
            if (casts > 40)
                casts = 40;
            if (casts < 1) {
                for (j = 0; j < 5; j++)
                    colors[j] = 0x1A;
            } else {
                /* twenty segments to a line, on two lines */
                if (casts < 20) {
                    Clear_Bitmap_Rectangle(0, row * 22 + 7, casts * 6 + 3, row * 22 + 12, bitmap);
                } else {
                    Clear_Bitmap_Rectangle(0, row * 22 + 7, 121, row * 22 + 12, bitmap);
                    Clear_Bitmap_Rectangle(0, row * 22 + 13, (casts - 20) * 6 + 3, row * 22 + 19, bitmap);
                }
                for (j = 0; j < casts; j++) {
                    if (j < 20)
                        Draw_Bitmap_To_Bitmap(j * 6 + 1, row * 22 + 7, bitmap,
                            realm_bar_pictures[spell_data[abs(spell)].realm]);
                    else
                        Draw_Bitmap_To_Bitmap(j % 20 * 6 + 1, row * 22 + 13, bitmap,
                            realm_bar_pictures[spell_data[abs(spell)].realm]);
                }
                colors[0] = 0xB8;
                for (j = 1; j < 5; j++)
                    colors[j] = 0xBB;
            }
            Set_Font_Colors(1, colors);
            Far_String_Copy(name, 0, spell_data[abs(spell)].name);
            width = Get_String_Width(name);
            Clear_Bitmap_Rectangle(0, row * 22, width + 3, row * 22 + 5, bitmap);
            Draw_String_To_Bitmap(0, row * 22, name, bitmap);
            if (cost == 0) {
                strcpy(cost_text, "?");
            } else if (cost == COST_ITEM_SPELL) {
                strcpy(cost_text, "Item");
            } else {
                itoa(cost, cost_text, 10);
                strcat(cost_text, " MP");
            }
            width = Get_String_Width(cost_text);
            Clear_Bitmap_Rectangle(118 - width, row * 22, 121, row * 22 + 5, bitmap);
            Draw_String_Right_To_Bitmap(120, row * 22, cost_text, bitmap);
        } else {
            Clear_Bitmap_Rectangle(0, row * 22, 121, row * 22 + 17, bitmap);
        }
    }
}

/* Draws at (x, y) the open overland spell book: its page-turn corners and its two current pages, drawn by
   Draw_Overland_Spell_Book_Page in a scratch bitmap, with their titles; the spell being cast's color pulses. */
void far Draw_Overland_Spell_Book(int x, int y)
{
    int i;
    char colors[5];
    int page_bitmap;

    Mark_Space(screen_space);
    page_bitmap = Allocate_Next_Space_Block(screen_space, 0x41A);
    /* the realm bar segments as bitmaps, for Draw_Overland_Spell_Book_Page */
    for (i = 0; i < NUM_REALMS; i++) {
        realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
        Draw_Picture_To_Bitmap(spell_screen_pictures[i], realm_bar_pictures[i]);
    }
    Cycle_Palette_Color(0xC6, 0x29, 0x21, 0x1D, 0x30, 0x2B, 0x2B, 3);
    Draw_Picture(x, y, spell_book_picture);
    if (spell_book_mode == SPELL_BOOK_VIEW) {
        if (cur_spell_book_page != 0)
            Draw_Picture(x + 13, y + 4, spell_screen_pictures[SPELL_SCREEN_BOOK_LEFT]);
        if (cur_spell_book_page != num_spell_book_pages && num_spell_book_pages - 2 > cur_spell_book_page)
            Draw_Picture(x + 258, y + 4, spell_screen_pictures[SPELL_SCREEN_BOOK_RIGHT]);
    }
    Draw_Overland_Spell_Book_Page(spell_book_pages[cur_spell_book_page], page_bitmap);
    Draw_Bitmap(x + 16, y + 21, page_bitmap);
    colors[0] = 0x35;
    for (i = 1; i < 5; i++)
        colors[i] = 0x2E;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(x + 70, y + 6, spell_book_pages[cur_spell_book_page].title);
    Draw_Picture_To_Bitmap(spell_book_page_picture, page_bitmap);
    Draw_Overland_Spell_Book_Page(spell_book_pages[cur_spell_book_page + 1], page_bitmap);
    Draw_Bitmap(x + 148, y + 21, page_bitmap);
    colors[0] = 0x35;
    for (i = 1; i < 5; i++)
        colors[i] = 0x2E;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(x + 208, y + 6, spell_book_pages[cur_spell_book_page + 1].title);
    Undo_Space_To_Mark(screen_space);
}

/* Draws at (x, y) the open combat spell book of caster (a battle unit, or CASTER_WIZARD + the player):
   its page-turn corners and its two current pages, drawn by Draw_Combat_Spell_Book_Page in
   work_picture_buf1, with their titles. */
void far Draw_Combat_Spell_Book(int x, int y, int caster)
{
    int i;
    char colors[5];

    Draw_Picture(x, y, spell_book_picture);
    if (spell_book_mode == SPELL_BOOK_VIEW) {
        if (cur_spell_book_page != 0)
            Draw_Picture(x + 13, y + 4, spell_screen_pictures[SPELL_SCREEN_BOOK_LEFT]);
        if (cur_spell_book_page != num_spell_book_pages && num_spell_book_pages - 2 > cur_spell_book_page)
            Draw_Picture(x + 258, y + 4, spell_screen_pictures[SPELL_SCREEN_BOOK_RIGHT]);
    }
    Draw_Combat_Spell_Book_Page(spell_book_pages[cur_spell_book_page], work_picture_buf1, caster);
    Draw_Bitmap(x + 16, y + 21, work_picture_buf1);
    colors[0] = 0x35;
    for (i = 1; i < 5; i++)
        colors[i] = 0x2E;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(x + 70, y + 6, spell_book_pages[cur_spell_book_page].title);
    Draw_Picture_To_Bitmap(spell_book_page_picture, work_picture_buf1);
    Draw_Combat_Spell_Book_Page(spell_book_pages[cur_spell_book_page + 1], work_picture_buf1, caster);
    Draw_Bitmap(x + 148, y + 21, work_picture_buf1);
    colors[0] = 0x35;
    for (i = 1; i < 5; i++)
        colors[i] = 0x2E;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(x + 208, y + 6, spell_book_pages[cur_spell_book_page + 1].title);
}

/* Animates, in four frames of the "book" animation, the spell book's leaf turning forward (forward 1) or back
   from cur_spell_book_page, the overland book (combat 0) or the combat book of caster. */
void far Animate_Casting_Book_Page_Turn(int forward, int combat, int caster)
{
    register int turning_bitmap;    /* the turning leaf, scaled and sheared */
    int page;
    int page_bitmap;
    int frame;      /* first the realm, copying the realm bar segments */
    int i;
    char colors[5];
    int x;
    int y;
    int width_percent[4];   /* by frame: the turning leaf's width */

    x = 16;
    y = 10;
    width_percent[0] = width_percent[3] = 85;
    width_percent[1] = width_percent[2] = 55;
    Disable_Redraw_Routine();
    Open_EMM_Animation("book", 0);
    if (combat == 0)
        Reset_Screen_Space();
    Mark_Space(screen_space);
    page_bitmap = Allocate_Next_Space_Block(screen_space, 0x410);
    turning_bitmap = Allocate_Next_Space_Block(screen_space, 0x578);
    for (frame = 0; frame < NUM_REALMS; frame++) {
        realm_bar_pictures[frame] = Allocate_Next_Space_Block(screen_space, 4);
        Draw_Picture_To_Bitmap(spell_screen_pictures[frame], realm_bar_pictures[frame]);
    }
    Cycle_Palette_Color(0xC6, 0x27, 0x1F, 0x19, 0x32, 0x2E, 0x2F, 3);
    for (frame = 0; frame < 4; frame++) {
        Set_Draw_To_Back_Page();
        Restore_Back_Page_From_Page_2();
        /* the left-hand page lying under the turning leaf */
        if (forward == 1)
            page = cur_spell_book_page;
        else
            page = cur_spell_book_page - 2;
        if (page != 0 && spell_book_mode == SPELL_BOOK_VIEW)
            Draw_Picture(x + 13, y + 4, spell_screen_pictures[SPELL_SCREEN_BOOK_LEFT]);
        if (combat == 0)
            Draw_Overland_Spell_Book_Page(spell_book_pages[page], page_bitmap);
        else
            Draw_Combat_Spell_Book_Page(spell_book_pages[page], page_bitmap, caster);
        Draw_Bitmap(x + 16, y + 21, page_bitmap);
        colors[0] = 0x35;
        for (i = 1; i < 5; i++)
            colors[i] = 0x2E;
        Set_Font_Colors(4, colors);
        Draw_String_Centered(x + 70, y + 6, spell_book_pages[page].title);
        /* the right-hand page lying under it */
        page = forward == 1 ? cur_spell_book_page + 3 : cur_spell_book_page + 1;
        /* BUG: turning forward onto the book's last two pages shows the next-page corner while the leaf
           turns. page < num_spell_book_pages tests the right-hand page itself, which always exists,
           where a page after it was meant. */
        if (page < num_spell_book_pages && spell_book_mode == SPELL_BOOK_VIEW)
            Draw_Picture(x + 258, y + 4, spell_screen_pictures[SPELL_SCREEN_BOOK_RIGHT]);
        if (combat == 0)
            Draw_Overland_Spell_Book_Page(spell_book_pages[page], page_bitmap);
        else
            Draw_Combat_Spell_Book_Page(spell_book_pages[page], page_bitmap, caster);
        Draw_Bitmap(x + 148, y + 21, page_bitmap);
        colors[0] = 0x35;
        for (i = 1; i < 5; i++)
            colors[i] = 0x2E;
        Set_Font_Colors(4, colors);
        /* BUG: in a book ordered by realm, a right-hand page starting a realm shows no title while the
           leaf turns if its first spell is of the same section as the page before's. The pages' first
           spells are compared by section whatever settings.spell_book_ordering is. Fixed in CP 1.60 (W703FIX). */
        if (spell_data[spell_book_pages[page - 1].spells[0]].section !=
            spell_data[spell_book_pages[page].spells[0]].section)
            Draw_String_Centered(x + 208, y + 6, spell_book_pages[page].title);
        if (forward == 0)
            Set_EMM_Animation_Frame(3 - frame);
        Draw_EMM_Animation();
        /* the turning leaf: the page lifting in the first two frames, its other side in the last two */
        if (frame < 2) {
            if (forward == 1)
                page = cur_spell_book_page + 1;
            else
                page = cur_spell_book_page;
        } else {
            page = forward == 1 ? cur_spell_book_page + 2 : cur_spell_book_page - 1;
        }
        if (combat == 0)
            Draw_Overland_Spell_Book_Page(spell_book_pages[page], page_bitmap);
        else
            Draw_Combat_Spell_Book_Page(spell_book_pages[page], page_bitmap, caster);
        Create_Blank_Bitmap(122, 175, turning_bitmap);
        Draw_Bitmap_To_Bitmap(0, 48, turning_bitmap, page_bitmap);
        colors[0] = 0x35;
        for (i = 1; i < 5; i++)
            colors[i] = 0x2E;
        Set_Font_Colors(4, colors);
        /* BUG: turning back, the lifting left-hand page shows no title in the first two frames if its
           first spell is of the same section as the page before's, and a right-hand page on the leaf
           loses its title as above. Every left-hand page is titled, but only the one turned to going
           forward passes abs(page - cur_spell_book_page) == 2; the others are tested by section.
           Fixed in CP 1.60 (W703FIX). */
        if (abs(page - cur_spell_book_page) == 2 ||
            spell_data[spell_book_pages[page - 1].spells[0]].section !=
            spell_data[spell_book_pages[page].spells[0]].section)
            Draw_String_Centered_To_Bitmap(62, 30, spell_book_pages[page].title, turning_bitmap);
        Scale_Bitmap(turning_bitmap, width_percent[frame], 100);
        /* bend the leaf: the right-hand page lifting, rising, then falling to the left, landing */
        if ((forward == 1 && frame == 0) || (forward == 0 && frame == 3)) {
            Shear_Bitmap_Columns(0, 0, 3, -4, turning_bitmap);
            Shear_Bitmap_Columns(4, -5, 9, -10, turning_bitmap);
            Shear_Bitmap_Columns(10, -11, 21, -16, turning_bitmap);
            Shear_Bitmap_Columns(22, -16, 32, -19, turning_bitmap);
            Shear_Bitmap_Columns(33, -19, 40, -19, turning_bitmap);
            Shear_Bitmap_Columns(41, -18, 62, -13, turning_bitmap);
            Shear_Bitmap_Columns(63, -12, 101, 5, turning_bitmap);
            Draw_Bitmap_Clipped(x + 148, y - 28, turning_bitmap);
        }
        if ((forward == 1 && frame == 1) || (forward == 0 && frame == 2)) {
            Shear_Bitmap_Columns(0, 0, 5, -8, turning_bitmap);
            Shear_Bitmap_Columns(6, -11, 16, -21, turning_bitmap);
            Shear_Bitmap_Columns(17, -22, 26, -27, turning_bitmap);
            Shear_Bitmap_Columns(27, -27, 38, -29, turning_bitmap);
            Shear_Bitmap_Columns(39, -29, 49, -27, turning_bitmap);
            Shear_Bitmap_Columns(50, -26, 61, -21, turning_bitmap);
            Shear_Bitmap_Columns(62, -20, 70, -12, turning_bitmap);
            Draw_Bitmap_Clipped(x + 148, y - 30, turning_bitmap);
        }
        if ((forward == 1 && frame == 2) || (forward == 0 && frame == 1)) {
            Shear_Bitmap_Columns(0, -16, 9, -25, turning_bitmap);
            Shear_Bitmap_Columns(10, -25, 17, -29, turning_bitmap);
            Shear_Bitmap_Columns(18, -29, 29, -32, turning_bitmap);
            Shear_Bitmap_Columns(30, -33, 40, -30, turning_bitmap);
            Shear_Bitmap_Columns(41, -29, 52, -25, turning_bitmap);
            Shear_Bitmap_Columns(53, -24, 63, -14, turning_bitmap);
            Shear_Bitmap_Columns(64, -12, 70, 0, turning_bitmap);
            Draw_Bitmap_Clipped(x + 71, y - 28, turning_bitmap);
        }
        if ((forward == 1 && frame == 3) || (forward == 0 && frame == 0)) {
            Shear_Bitmap_Columns(0, 0, 31, -16, turning_bitmap);
            Shear_Bitmap_Columns(32, -16, 47, -22, turning_bitmap);
            Shear_Bitmap_Columns(48, -22, 68, -27, turning_bitmap);
            Shear_Bitmap_Columns(69, -27, 82, -23, turning_bitmap);
            Shear_Bitmap_Columns(83, -23, 92, -18, turning_bitmap);
            Shear_Bitmap_Columns(93, -18, 101, -10, turning_bitmap);
            Draw_Bitmap_Clipped(x + 35, y - 22, turning_bitmap);
        }
        Show_Back_Page();
    }
    Undo_Space_To_Mark(screen_space);
    if (combat == 0)
        Set_Redraw_Routine(Draw_Overland_Spell_Book_Screen, 2);
    else
        Set_Redraw_Routine(Draw_Combat_Spell_Book_Screen, 2);
}

/* Adds spell book pages holding the count spells of spell_list in group, a section (settings.spell_book_ordering 1)
   or realm, or any (-1), spells_per_page to a page; the first page and each later left-hand page get title.
   Outside the Apprentice and research book (4 to a page) it sets cur_spell_book_page to the slot of the
   spell being cast. */
void far Add_Spell_Book_Pages(int count, int group, char *title, int spells_per_page)
{
    int entry;
    int slot;       /* spells on the current page */
    int in_group;

    slot = 0;
    strcpy(spell_book_pages[num_spell_book_pages].title, title);
    for (entry = 0; count > 0; entry++) {
        in_group = 0;
        if (settings.spell_book_ordering == 1) {
            if (spell_data[abs(spell_list[entry])].section == group || group == SECTION_ANY)
                in_group = 1;
        } else {
            if (spell_data[abs(spell_list[entry])].realm == group || group == SECTION_ANY)
                in_group = 1;
        }
        if (in_group == 1) {
            slot++;
            if (spells_per_page + 1 == slot) {
                /* the page is full: start the next one */
                spell_book_pages[num_spell_book_pages].num_spells = spells_per_page;
                slot = 1;
                num_spell_book_pages++;
                if (num_spell_book_pages % 2 == 1) {
                    /* a right-hand page: titled only if the left-hand page holds another group */
                    if (settings.spell_book_ordering == 1) {
                        if (spell_data[spell_book_pages[num_spell_book_pages - 1].spells[0]].section != group)
                            strcpy(spell_book_pages[num_spell_book_pages].title, title);
                    } else {
                        if (spell_data[spell_book_pages[num_spell_book_pages - 1].spells[0]].realm != group)
                            strcpy(spell_book_pages[num_spell_book_pages].title, title);
                    }
                } else {
                    strcpy(spell_book_pages[num_spell_book_pages].title, title);
                }
            }
            count--;
            /* LATENT BUG: the book would open at the page numbered by the spell being cast's place on
               its page, not at the page holding it. cur_spell_book_page is set to slot where
               num_spell_book_pages was meant; but every caller sets cur_spell_book_page itself afterwards. */
            if (spells_per_page != SPELLS_PER_RESEARCH_PAGE &&
                abs(spell_list[entry]) == wizard_records[PLAYER_HUMAN].casting_spell)
                cur_spell_book_page = slot;
            spell_book_pages[num_spell_book_pages].spells[slot - 1] = spell_list[entry];
        }
    }
    spell_book_pages[num_spell_book_pages].num_spells = slot;
    num_spell_book_pages++;
}

/* Lays spell_list out into spell_book_pages, spells_per_page to a page: the pages of each nonempty section
   (settings.spell_book_ordering 1) or realm in the book's order, then an empty page if needed to make the
   count even. */
void far Build_Spell_Book_Pages(int spells_per_page)
{
    if (settings.spell_book_ordering == 1) {
        if (num_summoning_or_arcane > 0)
            Add_Spell_Book_Pages(num_summoning_or_arcane, SECTION_SUMMONING, "Summoning", spells_per_page);
        if (num_special_or_chaos > 0)
            Add_Spell_Book_Pages(num_special_or_chaos, SECTION_SPECIAL, "Special Spells", spells_per_page);
        if (num_city_spell_or_death > 0)
            Add_Spell_Book_Pages(num_city_spell_or_death, SECTION_CITY, "City Spells", spells_per_page);
        if (num_enchantment_or_life > 0)
            Add_Spell_Book_Pages(num_enchantment_or_life, SECTION_ENCHANTMENT, "Enchantment", spells_per_page);
        if (num_unit_spell_or_nature > 0)
            Add_Spell_Book_Pages(num_unit_spell_or_nature, SECTION_UNIT, "Unit Spells", spells_per_page);
        if (num_combat_spell_or_sorcery > 0)
            Add_Spell_Book_Pages(num_combat_spell_or_sorcery, SECTION_COMBAT, "Combat Spells", spells_per_page);
    } else {
        if (num_summoning_or_arcane > 0)
            Add_Spell_Book_Pages(num_summoning_or_arcane, REALM_ARCANE, "Arcane", spells_per_page);
        if (num_special_or_chaos > 0)
            Add_Spell_Book_Pages(num_special_or_chaos, REALM_CHAOS, "Chaos", spells_per_page);
        if (num_city_spell_or_death > 0)
            Add_Spell_Book_Pages(num_city_spell_or_death, REALM_DEATH, "Death", spells_per_page);
        if (num_enchantment_or_life > 0)
            Add_Spell_Book_Pages(num_enchantment_or_life, REALM_LIFE, "Life", spells_per_page);
        if (num_unit_spell_or_nature > 0)
            Add_Spell_Book_Pages(num_unit_spell_or_nature, REALM_NATURE, "Nature", spells_per_page);
        if (num_combat_spell_or_sorcery > 0)
            Add_Spell_Book_Pages(num_combat_spell_or_sorcery, REALM_SORCERY, "Sorcery", spells_per_page);
    }
    if (num_spell_book_pages % 2 == 1) {
        spell_book_pages[num_spell_book_pages].num_spells = 0;
        num_spell_book_pages++;
    }
}

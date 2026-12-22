#include "MOM.H"
struct Spell_Book_Page *spell_book_pages;
int anim_frame;             /* frame of the spell book's and combat cursor's animations */
int realm_bar_pictures[6];          /* by realm: copy of its cost bar segment picture */
int casting_limit;             /* mana the caster may spend per turn: min(skill, mana + income); in combat what is left to it */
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

/* Appends to list[g_C926++] the human wizard's spells for a spell book, by mode: 0 the known ones that may
   be cast overland, 1 the known ones that may be cast in combat, 2 every known one and, negated, every learnable one. */
void far List_Wizard_Spells(int mode, int far *list)
{
    register int realm;
    register int slot;
    register int listed;    /* 0 not listed, 1 known, 2 learnable */
    int spell;

    for (realm = 0; realm < 6; realm++) {
        for (slot = 0; slot < 40; slot++) {
            listed = 0;
            spell = realm * 40 + slot + 1;
            switch (mode) {
            case 0:
                if (wizard_records[0].spell_status[realm][slot] == 2 && spell_data[spell].eligibility > -1 && spell_data[spell].eligibility != 5)
                    listed = 1;
                break;
            case 1:
                if (wizard_records[0].spell_status[realm][slot] == 2 && spell_data[spell].eligibility != 1 && spell_data[spell].eligibility != 5)
                    listed = 1;
                break;
            case 2:
                if (wizard_records[0].spell_status[realm][slot] > 0) {
                    if (wizard_records[0].spell_status[realm][slot] == 2)
                        listed = 1;
                    else
                        listed = 2;
                }
                break;
            }
            if (listed > 0) {
                if (listed == 1)
                    list[g_C926] = spell;
                else
                    list[g_C926] = -spell;
                g_C926++;
            }
        }
    }
}

/* Appends to list[g_C926++] every spell of the realm that may be cast in combat: a casting creature's spells. */
void far List_Realm_Combat_Spells(int far *list, int realm)
{
    register int slot;
    register int spell;
    int realm_copy;     /* this copy and the unused listed are needed for the bytes */
    int listed;

    realm_copy = realm;
    for (slot = 0; slot < 40; slot++) {
        listed = 0;
        spell = realm_copy * 40 + slot + 1;
        if (spell_data[spell].eligibility != 1) {
            list[g_C926] = spell;
            g_C926++;
        }
    }
}

/* Counts the g_C926 spells of spell_list into num_summoning_or_arcane.. by their section when
   spell_book_ordering is 1, else by their realm. */
void far Count_Spell_Book_Groups(void)
{
    register int i;

    if (spell_book_ordering == 1) {
        for (i = 0; i < g_C926; i++) {
            switch (spell_data[abs(spell_list[i])].section) {
            case 1:
                num_summoning_or_arcane++;
                break;
            case 0:
                num_special_or_chaos++;
                break;
            case 3:
                num_city_spell_or_death++;
                break;
            case 2:
                num_enchantment_or_life++;
                break;
            case 4:
                num_unit_spell_or_nature++;
                break;
            case 5:
                num_combat_spell_or_sorcery++;
                break;
            default:
                break;
            }
        }
    } else {
        for (i = 0; i < g_C926; i++) {
            switch (spell_data[abs(spell_list[i])].realm) {
            case 5:
                num_summoning_or_arcane++;
                break;
            case 2:
                num_special_or_chaos++;
                break;
            case 4:
                num_city_spell_or_death++;
                break;
            case 3:
                num_enchantment_or_life++;
                break;
            case 0:
                num_unit_spell_or_nature++;
                break;
            case 1:
                num_combat_spell_or_sorcery++;
                break;
            }
        }
    }
}

/* Builds the human wizard's overland spell book: its research per realm, mana income and casting_limit,
   and the pages of the List_Wizard_Spells list of mode, spells_per_page to a page; the research book
   (4 to a page) ends with the "Research" and "Spells" pages of the research candidates. */
void far Build_Overland_Spell_Book(int mode, int spells_per_page)
{
    register int i;
    register int per_page;  /* this copy of spells_per_page is needed for the bytes */
    int research;
    int count;      /* also the unused mana and skill shares, and a realm's research bonus */
    int j;          /* also the empty research slots skipped */
    int hero_skill;

    per_page = spells_per_page;
    spell_list = Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 0xD));
    research_per_realm = Near_Allocate_First(0xC);
    num_city_spell_or_death = 0;
    num_special_or_chaos = 0;
    num_summoning_or_arcane = 0;
    num_enchantment_or_life = 0;
    num_unit_spell_or_nature = 0;
    num_combat_spell_or_sorcery = 0;
    g_C926 = 0;
    num_spell_book_pages = 0;
    Compute_Wizards_Power();
    Distribute_Power(&count, &count, &research, 0);
    for (i = 0; i < 6; i++) {
        count = Spell_Research_Bonus(0, i * 40 + 1);
        research_per_realm[i] = research + (int)((long)research * count / 100L);
    }
    wizard_records[0].skill = Calculate_Wizard_Skill(0);
    mana_income = wizard_records[0].mana_percent * wizard_records[0].power / 100 - Total_Mana_Upkeep(0);
    hero_skill = Hero_Caster_Skill_Bonus(0);
    if (mana_income + wizard_records[0].mana > wizard_records[0].skill + hero_skill)
        casting_limit = wizard_records[0].skill + hero_skill;
    else if (mana_income + wizard_records[0].mana > 0)
        casting_limit = mana_income + wizard_records[0].mana;
    else
        casting_limit = 0;
    List_Wizard_Spells(mode, spell_list);
    Count_Spell_Book_Groups();
    /* pages: each group's, rounded up, and room for three more */
    count = (num_city_spell_or_death + per_page - 1) / per_page;
    count += (num_special_or_chaos + per_page - 1) / per_page;
    count += (num_summoning_or_arcane + per_page - 1) / per_page;
    count += (num_enchantment_or_life + per_page - 1) / per_page;
    count += (num_unit_spell_or_nature + per_page - 1) / per_page;
    count += (num_combat_spell_or_sorcery + per_page - 1) / per_page;
    spell_book_pages = Near_Allocate_Next((count + 3) * sizeof(struct Spell_Book_Page));
    for (i = 0; i < count + 3; i++) {
        spell_book_pages[i].num_spells = 0;
        strcpy(spell_book_pages[i].title, "");
        for (j = 0; j < per_page; j++)
            spell_book_pages[i].spells[j] = 0;
    }
    Build_Spell_Book_Pages(per_page);
    if (per_page == 4) {
        research_spell_book_page = num_spell_book_pages;
        j = 0;
        for (i = 0; i < 4; i++) {
            if (wizard_records[0].research_spells[i] > 0)
                spell_list[i - j] = wizard_records[0].research_spells[i];
            else
                j++;
        }
        Add_Spell_Book_Pages(4 - j, -1, "Research", per_page);
        j = 0;
        for (i = 0; i < 4; i++) {
            if (wizard_records[0].research_spells[i + 4] > 0)
                spell_list[i - j] = wizard_records[0].research_spells[i + 4];
            else
                j++;
        }
        Add_Spell_Book_Pages(4 - j, -1, "Spells", per_page);
    }
}

/* Returns how many turns the player needs to cast the spell overland: its casting cost over the mana it
   may spend a turn (its skill, but at most its mana plus mana income); 999 if it may spend none. */
int far Turns_To_Cast_Spell(int player, int spell)
{
    register int wizard;    /* this copy of player is needed for the bytes */
    register int per_turn;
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
    else    /* the else is needed for the bytes: it keeps a jump past the division */
        return cost / per_turn;
}

/* Builds the combat spell book of caster (a battle unit below 20, else player caster - 20), 6 spells to a page:
   a creature's realm spells, or the wizard's with a hero's own and its item's; returns 1 if it can cast any now. */
int far Build_Combat_Spell_Book(int caster)
{
    register int i;
    register int n;     /* the cost multiplier, then the hero's unit type, its hero slot, the page count */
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
    g_C926 = 0;
    num_spell_book_pages = 0;
    if (caster > 19) {
        n = Combat_Cost_Multiplier(0);
        casting_limit = wizard_records[0].combat_skill_left;
        if ((int)(wizard_records[0].mana * 10L / n) < casting_limit)
            casting_limit = (int)(wizard_records[0].mana * 10L / n);
    } else {
        casting_limit = battle_units[caster].mana;
    }
    if (caster < 20) {
        if (battle_units[caster].immunities & 0x6000) {
            /* a Caster creature casts its realm's spells */
            List_Realm_Combat_Spells(spell_list, battle_units[caster].race - 16);
        } else {
            List_Wizard_Spells(1, spell_list);
            n = unit_list[battle_units[caster].unit_idx].unit_type;
            for (i = 0; i < 4; i++) {
                listed = 0;
                if (hero_stats[0][n].spells[i] <= 0) {
                    break;
                } else {    /* the else is needed for the bytes */
                    for (k = 0; k < g_C926; k++) {
                        if (hero_stats[0][n].spells[i] == spell_list[k])
                            listed = 1;
                    }
                    if (listed == 0) {
                        spell_list[g_C926] = hero_stats[0][n].spells[i];
                        g_C926++;
                    }
                }
            }
            if (battle_units[caster].charges > 0) {
                n = unit_list[battle_units[caster].unit_idx].hero_idx;
                item_spell = item_list[wizard_records[battle_units[caster].owner].heroes[n].items[0]].spell;
                if (item_spell > 0) {
                    listed = 0;
                    for (k = 0; k < g_C926; k++) {
                        if (spell_list[k] == item_spell)
                            listed = 1;
                    }
                    if (listed == 0) {
                        spell_list[g_C926] = item_spell;
                        g_C926++;
                    }
                }
            }
        }
    } else {
        List_Wizard_Spells(1, spell_list);
    }
    /* a spell is castable if affordable and not barred by the terrain, as Draw_Combat_Spell_Book_Page shows */
    can_cast = 0;
    if (caster > 19) {
        for (i = 0; i < g_C926; i++) {
            if (Calculate_Spell_Cost(caster - 20, abs(spell_list[i]), 1) <= casting_limit &&
                (spell_data[abs(spell_list[i])].type != 0 || combat_terrain != 6 ||
                 (unit_types[spell_data[abs(spell_list[i])].f_20.w].movement_flags & 8) != 0 ||
                 (unit_types[spell_data[abs(spell_list[i])].f_20.w].abilities & 0x800)) &&
                (spell_list[i] != 11 || combat_terrain != 6))
                can_cast = 1;
        }
    } else if (battle_units[caster].charges > 0) {
        can_cast = 1;
    } else {
        for (i = 0; i < g_C926; i++) {
            if (spell_data[abs(spell_list[i])].cost <= casting_limit &&
                (spell_data[abs(spell_list[i])].type != 0 || combat_terrain != 6 ||
                 (unit_types[spell_data[abs(spell_list[i])].f_20.w].movement_flags & 8) != 0 ||
                 (unit_types[spell_data[abs(spell_list[i])].f_20.w].abilities & 0x800)) &&
                (spell_list[i] != 11 || combat_terrain != 6))
                can_cast = 1;
        }
    }
    Count_Spell_Book_Groups();
    n = (num_city_spell_or_death + 5) / 6;
    n += (num_special_or_chaos + 5) / 6;
    n += (num_summoning_or_arcane + 5) / 6;
    n += (num_enchantment_or_life + 5) / 6;
    n += (num_unit_spell_or_nature + 5) / 6;
    n += (num_combat_spell_or_sorcery + 5) / 6;
    /* the pages reuse the combat path buffer */
    spell_book_pages = (struct Spell_Book_Page *)combat_path_from_cells;
    for (i = 0; i < n + 3; i++) {
        spell_book_pages[i].num_spells = 0;
        strcpy(spell_book_pages[i].title, "");
        for (slot = 0; slot < 6; slot++)
            spell_book_pages[i].spells[slot] = 0;
    }
    Build_Spell_Book_Pages(6);
    Undo_Space_To_Mark(screen_space);
    if (combat_spell_book_page > num_spell_book_pages)
        combat_spell_book_page = num_spell_book_pages - 2;
    return can_cast;
}
/* Draws a page of the overland spell book into bitmap: for each of its spells the name, the casting cost
   in MP (left to pay for the spell being cast) and a bar of the turns it takes, "Instant" (or "Special") if castable now. */
void far Draw_Overland_Spell_Book_Page(struct Spell_Book_Page page, int bitmap)
{
    register int row;
    register int j;
    char colors[5];
    int spell;      /* negative: not yet known */
    int cost;
    int mana_left;  /* mana the wizard may still spend this turn */
    int turns;      /* turns to cast, one bar segment each */
    int width;
    char cost_text[10];
    char name[20];

    Draw_Picture_To_Bitmap(spell_book_page_picture, bitmap);
    for (row = 0; row < 6; row++) {
        if (page.num_spells > row) {
            colors[0] = 0xB8;
            for (j = 1; j < 5; j++)
                colors[j] = 0xBB;
            Set_Font_Colors(1, colors);
            spell = page.spells[row];
            cost = abs(spell) == wizard_records[0].casting_spell ? wizard_records[0].casting_cost_left : Calculate_Spell_Cost(0, abs(spell), 0);
            if (casting_limit == 0)
                turns = 40;
            else
                turns = cost / casting_limit;
            if (turns > 40)
                turns = 40;
            if (turns < 1) {
                turns = 1;
                mana_left = wizard_records[0].skill_left > wizard_records[0].mana ? wizard_records[0].mana : wizard_records[0].skill_left;
                if (mana_left >= cost) {
                    if (spell_data[abs(spell)].type == 11) {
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
                    Clear_Bitmap_Rectangle(0, row * 22 + 7, 0x79, row * 22 + 12, bitmap);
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
            /* the spell being cast is named in another colour */
            if (abs(spell) == wizard_records[0].casting_spell) {
                for (j = 0; j < 5; j++)
                    colors[j] = 0xC6;
            } else {
                colors[0] = 0xB8;
                for (j = 1; j < 5; j++)
                    colors[j] = 0xBB;
            }
            Set_Font_Colors(1, colors);
            Far_String_Copy(name, 0, &spell_data[abs(spell)]);
            width = Get_String_Width(name);
            Clear_Bitmap_Rectangle(0, row * 22, width + 3, row * 22 + 5, bitmap);
            Draw_String_To_Bitmap(0, row * 22, name, bitmap);
            cost = abs(spell) == wizard_records[0].casting_spell ? wizard_records[0].casting_cost_left : Calculate_Spell_Cost(0, abs(spell), 0);
            if (cost < 0)
                cost = 0;
            if (cost == 0 && spell_data[abs(spell)].type == 11)
                strcpy(cost_text, "?");
            else
                itoa(cost, cost_text, 10);
            strcat(cost_text, " MP");
            width = Get_String_Width(cost_text);
            Clear_Bitmap_Rectangle(0x76 - width, row * 22, 0x79, row * 22 + 5, bitmap);
            Draw_String_Right_To_Bitmap(0x79, row * 22, cost_text, bitmap);
        } else {
            Clear_Bitmap_Rectangle(0, row * 22, 0x79, row * 22 + 17, bitmap);
        }
    }
}

/* Draws a page of the combat spell book of caster (a battle unit below 20, else player caster - 20) into bitmap:
   for each spell its name, its cost in MP ("Item" for an item's charges) and a bar of how often it may be cast now,
   none (and a greyed name) where it cannot. */
void far Draw_Combat_Spell_Book_Page(struct Spell_Book_Page page, int bitmap, int caster)
{
    register int row;
    register int j;
    char colors[5];
    int spell;      /* negative: not yet known */
    int cost;       /* 0x56CE: cast from the hero's item */
    int casts;      /* casts the mana allows, one bar segment each */
    int width;      /* also the mana a wizard may spend */
    char cost_text[10];
    char name[20];

    Draw_Picture_To_Bitmap(spell_book_page_picture, bitmap);
    for (row = 0; row < 6; row++) {
        if (page.num_spells > row) {
            spell = page.spells[row];
            /* battle unit 19 is costed as the human wizard: a quirk of the original */
            cost = caster < 0x13 ? spell_data[abs(spell)].cost : Calculate_Spell_Cost(0, abs(spell), 1);
            if (cost == 0) {
                casts = 40;
            } else {
                if (caster > 0x13) {
                    casts = Combat_Cost_Multiplier(0);
                    width = wizard_records[0].combat_skill_left;
                    if ((int)(wizard_records[0].mana * 10L / casts) < width)
                        width = (int)(wizard_records[0].mana * 10L / casts);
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
                        item_list[wizard_records[0].heroes[unit_list[battle_units[caster].unit_idx].hero_idx].items[0]].spell == spell) {
                        casts = battle_units[caster].charges;
                        cost = 0x56CE;
                    }
                }
                /* spells that cannot be cast in this combat get no bar */
                if (spell_data[abs(spell)].type == 2 || abs(spell) == 3) {
                    if (combat_attacker == 0 || combat_target_type != 1)
                        casts = 0;
                }
                if (spell_data[abs(spell)].type == 0 && combat_terrain == 6 &&
                    (unit_types[spell_data[abs(spell)].f_20.w].movement_flags & 8) == 0 &&
                    !(unit_types[spell_data[abs(spell)].f_20.w].abilities & 0x800))
                    casts = 0;
                if (spell == 11 && combat_terrain == 6)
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
                    Clear_Bitmap_Rectangle(0, row * 22 + 7, 0x79, row * 22 + 12, bitmap);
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
            Far_String_Copy(name, 0, &spell_data[abs(spell)]);
            width = Get_String_Width(name);
            Clear_Bitmap_Rectangle(0, row * 22, width + 3, row * 22 + 5, bitmap);
            Draw_String_To_Bitmap(0, row * 22, name, bitmap);
            if (cost == 0) {
                strcpy(cost_text, "?");
            } else if (cost == 0x56CE) {
                strcpy(cost_text, "Item");
            } else {
                itoa(cost, cost_text, 10);
                strcat(cost_text, " MP");
            }
            width = Get_String_Width(cost_text);
            Clear_Bitmap_Rectangle(0x76 - width, row * 22, 0x79, row * 22 + 5, bitmap);
            Draw_String_Right_To_Bitmap(0x78, row * 22, cost_text, bitmap);
        } else {
            Clear_Bitmap_Rectangle(0, row * 22, 0x79, row * 22 + 17, bitmap);
        }
    }
}

/* Draws at (x, y) the open overland spell book: its page-turn corners and its two current pages, drawn by
   Draw_Overland_Spell_Book_Page in a scratch bitmap, with their titles; the spell being cast's colour pulses. */
void far Draw_Overland_Spell_Book(int x, int y)
{
    register int i;
    register int left;  /* this copy of x is needed for the bytes */
    char colors[5];
    int page_bitmap;

    left = x;
    Mark_Space(screen_space);
    page_bitmap = Allocate_Next_Space_Block(screen_space, 0x41A);
    /* the realm bar segments as bitmaps, for Draw_Overland_Spell_Book_Page */
    for (i = 0; i < 6; i++) {
        realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
        Draw_Picture_To_Bitmap(realm_bar_segment_pictures[i], realm_bar_pictures[i]);
    }
    Cycle_Palette_Color(0xC6, 0x29, 0x21, 0x1D, 0x30, 0x2B, 0x2B, 3);
    Draw_Picture(left, y, spell_book_picture);
    if (spell_book_mode == 1) {
        if (cur_spell_book_page != 0)
            Draw_Picture(left + 0xD, y + 4, realm_bar_segment_pictures[11]);
        if (cur_spell_book_page != num_spell_book_pages && num_spell_book_pages - 2 > cur_spell_book_page)
            Draw_Picture(left + 0x102, y + 4, realm_bar_segment_pictures[10]);
    }
    Draw_Overland_Spell_Book_Page(spell_book_pages[cur_spell_book_page], page_bitmap);
    Draw_Bitmap(left + 0x10, y + 0x15, page_bitmap);
    colors[0] = 0x35;
    for (i = 1; i < 5; i++)
        colors[i] = 0x2E;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(left + 0x46, y + 6, spell_book_pages[cur_spell_book_page].title);
    Draw_Picture_To_Bitmap(spell_book_page_picture, page_bitmap);
    Draw_Overland_Spell_Book_Page(spell_book_pages[cur_spell_book_page + 1], page_bitmap);
    Draw_Bitmap(left + 0x94, y + 0x15, page_bitmap);
    colors[0] = 0x35;
    for (i = 1; i < 5; i++)
        colors[i] = 0x2E;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(left + 0xD0, y + 6, spell_book_pages[cur_spell_book_page + 1].title);
    Undo_Space_To_Mark(screen_space);
}

/* Draws at (x, y) the open combat spell book of caster (a battle unit below 20, else player caster - 20):
   its page-turn corners and its two current pages, drawn by Draw_Combat_Spell_Book_Page in work_picture_buf1, with their titles. */
void far Draw_Combat_Spell_Book(register int x, int y, int caster)
{
    register int i;
    char colors[5];

    Draw_Picture(x, y, spell_book_picture);
    if (spell_book_mode == 1) {
        if (cur_spell_book_page != 0)
            Draw_Picture(x + 0xD, y + 4, realm_bar_segment_pictures[11]);
        if (cur_spell_book_page != num_spell_book_pages && num_spell_book_pages - 2 > cur_spell_book_page)
            Draw_Picture(x + 0x102, y + 4, realm_bar_segment_pictures[10]);
    }
    Draw_Combat_Spell_Book_Page(spell_book_pages[cur_spell_book_page], work_picture_buf1, caster);
    Draw_Bitmap(x + 0x10, y + 0x15, work_picture_buf1);
    colors[0] = 0x35;
    for (i = 1; i < 5; i++)
        colors[i] = 0x2E;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(x + 0x46, y + 6, spell_book_pages[cur_spell_book_page].title);
    Draw_Picture_To_Bitmap(spell_book_page_picture, work_picture_buf1);
    Draw_Combat_Spell_Book_Page(spell_book_pages[cur_spell_book_page + 1], work_picture_buf1, caster);
    Draw_Bitmap(x + 0x94, y + 0x15, work_picture_buf1);
    colors[0] = 0x35;
    for (i = 1; i < 5; i++)
        colors[i] = 0x2E;
    Set_Font_Colors(4, colors);
    Draw_String_Centered(x + 0xD0, y + 6, spell_book_pages[cur_spell_book_page + 1].title);
}

/*
 * Animates in four frames the spell_book_pages record pages turning forward (dir 1) or back,
 * drawing records with Draw_Overland_Spell_Book_Page (mode 0) or Draw_Combat_Spell_Book_Page for column p and a page edge.
 */
void far FUN_92548(int dir, int mode, int p)
{
    register int color2;
    register int n;
    int color;
    int k;
    int j;
    char marks[5];
    int x;
    int y;
    int pos[4];

    x = 0x10;
    y = 0xA;
    pos[0] = pos[3] = 0x55;
    pos[1] = pos[2] = 0x37;
    Disable_Redraw_Routine();
    Open_EMM_Animation("book", 0);
    if (mode == 0)
        Reset_Screen_Space();
    Mark_Space(screen_space);
    color = ((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 0x410);
    color2 = ((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 0x578);
    for (k = 0; k < 6; k++) {
        realm_bar_pictures[k] = ((int (far *)(int, int))Allocate_Next_Space_Block)(screen_space, 4);
        Draw_Picture_To_Bitmap(realm_bar_segment_pictures[k], realm_bar_pictures[k]);
    }
    Cycle_Palette_Color(0xC6, 0x27, 0x1F, 0x19, 0x32, 0x2E, 0x2F, 3);
    for (k = 0; k < 4; k++) {
        Set_Draw_To_Back_Page();
        Restore_Back_Page_From_Page_2();
        if (dir == 1)
            n = cur_spell_book_page;
        else
            n = cur_spell_book_page - 2;
        if (n != 0 && spell_book_mode == 1)
            Draw_Picture(x + 0xD, y + 4, realm_bar_segment_pictures[11]);
        if (mode == 0)
            Draw_Overland_Spell_Book_Page(spell_book_pages[n], color);
        else
            Draw_Combat_Spell_Book_Page(spell_book_pages[n], color, p);
        Draw_Bitmap(x + 0x10, y + 0x15, color);
        marks[0] = 0x35;
        for (j = 1; j < 5; j++)
            marks[j] = 0x2E;
        Set_Font_Colors(4, marks);
        Draw_String_Centered(x + 0x46, y + 6, spell_book_pages[n].title);
        n = dir == 1 ? cur_spell_book_page + 3 : cur_spell_book_page + 1;
        if (n < num_spell_book_pages && spell_book_mode == 1)
            Draw_Picture(x + 0x102, y + 4, realm_bar_segment_pictures[10]);
        if (mode == 0)
            Draw_Overland_Spell_Book_Page(spell_book_pages[n], color);
        else
            Draw_Combat_Spell_Book_Page(spell_book_pages[n], color, p);
        Draw_Bitmap(x + 0x94, y + 0x15, color);
        marks[0] = 0x35;
        for (j = 1; j < 5; j++)
            marks[j] = 0x2E;
        Set_Font_Colors(4, marks);
        if (spell_data[spell_book_pages[n - 1].spells[0]].section != spell_data[spell_book_pages[n].spells[0]].section)
            Draw_String_Centered(x + 0xD0, y + 6, spell_book_pages[n].title);
        if (dir == 0)
            Set_EMM_Animation_Frame(3 - k);
        Draw_EMM_Animation();
        if (k < 2) {
            if (dir == 1)
                n = cur_spell_book_page + 1;
            else
                n = cur_spell_book_page;
        } else {
            n = dir == 1 ? cur_spell_book_page + 2 : cur_spell_book_page - 1;
        }
        if (mode == 0)
            Draw_Overland_Spell_Book_Page(spell_book_pages[n], color);
        else
            Draw_Combat_Spell_Book_Page(spell_book_pages[n], color, p);
        Create_Blank_Bitmap(0x7A, 0xAF, color2);
        Draw_Bitmap_To_Bitmap(0, 0x30, color2, color);
        marks[0] = 0x35;
        for (j = 1; j < 5; j++)
            marks[j] = 0x2E;
        Set_Font_Colors(4, marks);
        if (abs(n - cur_spell_book_page) == 2 ||
            spell_data[spell_book_pages[n - 1].spells[0]].section != spell_data[spell_book_pages[n].spells[0]].section)
            Draw_String_Centered_To_Bitmap(0x3E, 0x1E, spell_book_pages[n].title, color2);
        Scale_Bitmap(color2, pos[k], 100);
        if ((dir == 1 && k == 0) || (dir == 0 && k == 3)) {
            Shear_Bitmap_Columns(0, 0, 3, -4, color2);
            Shear_Bitmap_Columns(4, -5, 9, -10, color2);
            Shear_Bitmap_Columns(0xA, -0xB, 0x15, -0x10, color2);
            Shear_Bitmap_Columns(0x16, -0x10, 0x20, -0x13, color2);
            Shear_Bitmap_Columns(0x21, -0x13, 0x28, -0x13, color2);
            Shear_Bitmap_Columns(0x29, -0x12, 0x3E, -0xD, color2);
            Shear_Bitmap_Columns(0x3F, -0xC, 0x65, 5, color2);
            Draw_Bitmap_Clipped(x + 0x94, y - 0x1C, color2);
        }
        if ((dir == 1 && k == 1) || (dir == 0 && k == 2)) {
            Shear_Bitmap_Columns(0, 0, 5, -8, color2);
            Shear_Bitmap_Columns(6, -0xB, 0x10, -0x15, color2);
            Shear_Bitmap_Columns(0x11, -0x16, 0x1A, -0x1B, color2);
            Shear_Bitmap_Columns(0x1B, -0x1B, 0x26, -0x1D, color2);
            Shear_Bitmap_Columns(0x27, -0x1D, 0x31, -0x1B, color2);
            Shear_Bitmap_Columns(0x32, -0x1A, 0x3D, -0x15, color2);
            Shear_Bitmap_Columns(0x3E, -0x14, 0x46, -0xC, color2);
            Draw_Bitmap_Clipped(x + 0x94, y - 0x1E, color2);
        }
        if ((dir == 1 && k == 2) || (dir == 0 && k == 1)) {
            Shear_Bitmap_Columns(0, -0x10, 9, -0x19, color2);
            Shear_Bitmap_Columns(0xA, -0x19, 0x11, -0x1D, color2);
            Shear_Bitmap_Columns(0x12, -0x1D, 0x1D, -0x20, color2);
            Shear_Bitmap_Columns(0x1E, -0x21, 0x28, -0x1E, color2);
            Shear_Bitmap_Columns(0x29, -0x1D, 0x34, -0x19, color2);
            Shear_Bitmap_Columns(0x35, -0x18, 0x3F, -0xE, color2);
            Shear_Bitmap_Columns(0x40, -0xC, 0x46, 0, color2);
            Draw_Bitmap_Clipped(x + 0x47, y - 0x1C, color2);
        }
        if ((dir == 1 && k == 3) || (dir == 0 && k == 0)) {
            Shear_Bitmap_Columns(0, 0, 0x1F, -0x10, color2);
            Shear_Bitmap_Columns(0x20, -0x10, 0x2F, -0x16, color2);
            Shear_Bitmap_Columns(0x30, -0x16, 0x44, -0x1B, color2);
            Shear_Bitmap_Columns(0x45, -0x1B, 0x52, -0x17, color2);
            Shear_Bitmap_Columns(0x53, -0x17, 0x5C, -0x12, color2);
            Shear_Bitmap_Columns(0x5D, -0x12, 0x65, -0xA, color2);
            Draw_Bitmap_Clipped(x + 0x23, y - 0x16, color2);
        }
        Show_Back_Page();
    }
    Undo_Space_To_Mark(screen_space);
    if (mode == 0)
        Set_Redraw_Routine(FUN_B072F, 2);
    else
        Set_Redraw_Routine(Draw_Combat_Spell_Book_Screen, 2);
}

/* Adds spell book pages holding the count spells of spell_list in group, a section (spell_book_ordering 1)
   or realm, or any (-1), spells_per_page to a page; the first page and each later left-hand page get title.
   Outside the research book (4 to a page) it sets cur_spell_book_page to the slot of the spell being cast. */
void far Add_Spell_Book_Pages(int count, int group, char *title, int spells_per_page)
{
    int entry;
    int slot;       /* spells on the current page */
    int in_group;

    slot = 0;
    strcpy(spell_book_pages[num_spell_book_pages].title, title);
    for (entry = 0; count > 0; entry++) {
        in_group = 0;
        if (spell_book_ordering == 1) {
            if (spell_data[abs(spell_list[entry])].section == group || group == -1)
                in_group = 1;
        } else {
            if (spell_data[abs(spell_list[entry])].realm == group || group == -1)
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
                    if (spell_book_ordering == 1) {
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
            if (spells_per_page != 4 && abs(spell_list[entry]) == wizard_records[0].casting_spell)
                cur_spell_book_page = slot;
            spell_book_pages[num_spell_book_pages].spells[slot - 1] = spell_list[entry];
        }
    }
    spell_book_pages[num_spell_book_pages].num_spells = slot;
    num_spell_book_pages++;
}

/* Lays spell_list out into spell_book_pages, spells_per_page to a page: the pages of each nonempty section
   (spell_book_ordering 1) or realm in the book's order, then an empty page if needed to make the count even. */
void far Build_Spell_Book_Pages(register int spells_per_page)
{
    if (spell_book_ordering == 1) {
        if (num_summoning_or_arcane > 0)
            Add_Spell_Book_Pages(num_summoning_or_arcane, 1, "Summoning", spells_per_page);
        if (num_special_or_chaos > 0)
            Add_Spell_Book_Pages(num_special_or_chaos, 0, "Special Spells", spells_per_page);
        if (num_city_spell_or_death > 0)
            Add_Spell_Book_Pages(num_city_spell_or_death, 3, "City Spells", spells_per_page);
        if (num_enchantment_or_life > 0)
            Add_Spell_Book_Pages(num_enchantment_or_life, 2, "Enchantment", spells_per_page);
        if (num_unit_spell_or_nature > 0)
            Add_Spell_Book_Pages(num_unit_spell_or_nature, 4, "Unit Spells", spells_per_page);
        if (num_combat_spell_or_sorcery > 0)
            Add_Spell_Book_Pages(num_combat_spell_or_sorcery, 5, "Combat Spells", spells_per_page);
    } else {
        if (num_summoning_or_arcane > 0)
            Add_Spell_Book_Pages(num_summoning_or_arcane, 5, "Arcane", spells_per_page);
        if (num_special_or_chaos > 0)
            Add_Spell_Book_Pages(num_special_or_chaos, 2, "Chaos", spells_per_page);
        if (num_city_spell_or_death > 0)
            Add_Spell_Book_Pages(num_city_spell_or_death, 4, "Death", spells_per_page);
        if (num_enchantment_or_life > 0)
            Add_Spell_Book_Pages(num_enchantment_or_life, 3, "Life", spells_per_page);
        if (num_unit_spell_or_nature > 0)
            Add_Spell_Book_Pages(num_unit_spell_or_nature, 0, "Nature", spells_per_page);
        if (num_combat_spell_or_sorcery > 0)
            Add_Spell_Book_Pages(num_combat_spell_or_sorcery, 1, "Sorcery", spells_per_page);
    }
    if (num_spell_book_pages % 2 == 1) {
        spell_book_pages[num_spell_book_pages].num_spells = 0;
        num_spell_book_pages++;
    }
}



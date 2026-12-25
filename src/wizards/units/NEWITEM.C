/*
 * Making magic items: the screen of Enchant Item and Create Artifact with its spell charges, an item's
 * name and cost, and the premade and random items that are found or offered.
 */
#include "GLOBALS.H"
int charges_choice_pictures[4];
int charges_label_picture;
unsigned char *known_embeddable_spells;   /* spell_data numbers, one byte each */
int *chosen_item_type_pictures;
int *item_type_pictures;
int *listed_power_chosen;   /* 1 where the power at the same place in listed_item_powers is chosen */
int *listed_item_powers;   /* ITEM_POWER_ numbers by column */
struct Item_Power_Record *itempow_records;   /* ITEMPOW.LBX entry 0 */
int first_shown_spell_entry;   /* first spell shown of known_embeddable_spells, by pages */
char *item_name_field_colors;
int prev_item_picture_button;
int item_name_field;
int *item_power_fields;   /* NO_CONTROL for a gap */
int next_item_picture_button;
int item_screen_done_button;
int *item_type_buttons;
int item_picture_work_buf;   /* segment of a block of screen_space that item pictures are drawn in */
int chosen_spell_list_entry;   /* 0-27 on the spell list's page; -1 none */
int unused_item_spell_embedded;
int new_item_picture;
int item_done_button_picture;
int num_chosen_item_powers;
int chosen_item_powers[MAX_ITEM_POWERS];   /* ITEM_POWER_ numbers */
int power_column_lengths[3];   /* entries in each column, gaps included */
int new_item_cost;   /* mana */
int item_type_bit;   /* 1 << item type */

/*
 * Loads the new-item screen of Enchant Item and Create Artifact: its buffers, the ITEMPOW.LBX item
 * powers, its background (kept on page 2 for redraws) and its SPELLSCR.LBX pictures.
 */
void far Load_New_Item_Screen(void)
{
    int i;
    int background;

    itempow_records = Near_Allocate_First(ITEM_POWER_RECORDS * sizeof(struct Item_Power_Record));
    listed_item_powers = Near_Allocate_Next(LISTED_POWER_ENTRIES * sizeof(int));
    listed_power_chosen = Near_Allocate_Next(LISTED_POWER_ENTRIES * sizeof(int));
    item_type_pictures = Near_Allocate_Next(NUM_ITEM_TYPES * sizeof(int));
    item_type_buttons = Near_Allocate_Next(NUM_ITEM_TYPES * sizeof(int));
    item_name_field_colors = Near_Allocate_Next(16);
    item_power_fields = Near_Allocate_Next(LISTED_POWER_ENTRIES * sizeof(int));
    chosen_item_type_pictures = Near_Allocate_Next(NUM_ITEM_TYPES * sizeof(int));
    known_embeddable_spells = Near_Allocate_Next(120);
    Load_LBX_Records_To_Buffer("ITEMPOW", 0, itempow_records, 0, ITEM_POWER_RECORDS, sizeof(struct Item_Power_Record));
    background = Load_LBX_Entry_Into_Space("SPELLSCR", 13, screen_space);
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, background);
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    /* the background is drawn and saved, so the pictures may load over it */
    item_done_button_picture = Load_LBX_Entry_Into_Space("SPELLSCR", 24, screen_space);
    for (i = 0; i < 16; i++) {
        item_name_field_colors[i] = i % 4 + 0xB1;
    }
    for (i = 0; i < NUM_ITEM_TYPES; i++) {   /* i: item type, Sword .. Plate Mail */
        item_type_pictures[i] = Append_LBX_Entry_To_Space("SPELLSCR", i + 14, screen_space);
    }
    for (i = 0; i < NUM_ITEM_TYPES; i++) {
        chosen_item_type_pictures[i] = Append_LBX_Entry_To_Space("SPELLSCR", i + 25, screen_space);
    }
    spell_screen_picture2 = Append_LBX_Entry_To_Space("SPELLSCR", 35, screen_space);   /* the previous-picture arrow */
    spell_screen_picture3 = Append_LBX_Entry_To_Space("SPELLSCR", 36, screen_space);   /* the next-picture arrow */
    charges_label_picture = Append_LBX_Entry_To_Space("SPELLSCR", 37, screen_space);
    for (i = 0; i < MAX_ITEM_CHARGES; i++) {
        charges_choice_pictures[i] = Append_LBX_Entry_To_Space("SPELLSCR", i + 38, screen_space);
    }
    item_picture_work_buf = Allocate_Next_Space_Block(screen_space, 30);
    unused_item_spell_embedded = 0;
    item_type_bit = 1;
}

char item_text_colors[4] = { 0x11, 0x09, 0x08, 0x08 };

/*
 * Draws the new-item screen of Enchant Item and Create Artifact: the listed item powers in three
 * columns, the chosen ones lit (Spell Charges as the spell and its charges), the cost less the
 * caster's reduction, and the item's picture.
 */
void far Draw_New_Item_Screen(void)
{
    int column;
    int i;   /* also the x after the spell's name */
    int y;
    int x;
    char chosen_colors[4] = { 0x00, 0xB1, 0xB2, 0xB3 };
    char unchosen_colors[4] = { 0x00, 0x1F, 0x1D, 0x1C };
    int reduction;   /* percent */
    int cost;
    register int entry;
    register int first;   /* listed_item_powers index of the column's first entry */

    Restore_Back_Page_From_Page_2();
    for (column = 0; column < 3; column++) {
        first = 0;
        for (i = 0; i < column; i++) {
            first += power_column_lengths[i];
        }
        if (listed_item_powers[first] == POWER_LIST_GAP && column != 2) {
            y = 36;
        } else {
            y = 41;
        }
        x = column * 85 + 10;
        if (column == 2) {
            x += 17;
        }
        /* each entry is drawn twice, its shadow above and then below */
        for (entry = 0; entry < power_column_lengths[column]; entry++) {
            if (listed_item_powers[entry + first] == POWER_LIST_GAP) {
                y += 3;
                continue;
            }
            if (listed_power_chosen[entry + first] == 1) {
                Set_Text_Shadow_Color(0x12);
                Set_Font_Colors(3, chosen_colors);
                Set_Font_Style_Shadow_Up(3, COLOR_SET_CUSTOM, 0, 0);
                if (listed_item_powers[entry + first] == ITEM_POWER_CHARGES) {
                    i = Draw_Far_String(x, y, spell_data[item_list[DESIGNED_ITEM].spell].name);
                    i = Draw_String(i, y, " x");
                    Draw_Number(i, y, item_list[DESIGNED_ITEM].charges);
                } else if (column != 2) {
                    /* a bonus: its name's first three characters right-aligned, the rest after */
                    itempow_records[listed_item_powers[entry + first]].name[3] = '\0';
                    Draw_String_Right(x + 10, y, itempow_records[listed_item_powers[entry + first]].name);
                    Draw_String(x + 14, y, itempow_records[listed_item_powers[entry + first]].name + 4);
                    itempow_records[listed_item_powers[entry + first]].name[3] = ' ';
                } else {
                    Draw_String(x, y, itempow_records[listed_item_powers[entry + first]].name);
                }
                Set_Text_Shadow_Color(0x10);
                Set_Font_Colors(3, chosen_colors);
                Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 0, 0);
                if (listed_item_powers[entry + first] == ITEM_POWER_CHARGES) {
                    i = Draw_Far_String(x, y, spell_data[item_list[DESIGNED_ITEM].spell].name);
                    i = Draw_String(i, y, " x");
                    Draw_Number(i, y, item_list[DESIGNED_ITEM].charges);
                } else if (column != 2) {
                    itempow_records[listed_item_powers[entry + first]].name[3] = '\0';
                    Draw_String_Right(x + 10, y, itempow_records[listed_item_powers[entry + first]].name);
                    Draw_String(x + 14, y, itempow_records[listed_item_powers[entry + first]].name + 4);
                    itempow_records[listed_item_powers[entry + first]].name[3] = ' ';
                } else {
                    Draw_String(x, y, itempow_records[listed_item_powers[entry + first]].name);
                }
            } else {
                Set_Text_Shadow_Color(0x12);
                Set_Font_Colors(3, unchosen_colors);
                Set_Font_Style_Shadow_Up(3, COLOR_SET_CUSTOM, 0, 0);
                if (column != 2) {
                    itempow_records[listed_item_powers[entry + first]].name[3] = '\0';
                    Draw_String_Right(x + 10, y, itempow_records[listed_item_powers[entry + first]].name);
                    Draw_String(x + 14, y, itempow_records[listed_item_powers[entry + first]].name + 4);
                    itempow_records[listed_item_powers[entry + first]].name[3] = ' ';
                } else {
                    Draw_String(x, y, itempow_records[listed_item_powers[entry + first]].name);
                }
                Set_Text_Shadow_Color(0x10);
                Set_Font_Colors(3, unchosen_colors);
                Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 0, 0);
                if (column != 2) {
                    itempow_records[listed_item_powers[entry + first]].name[3] = '\0';
                    Draw_String_Right(x + 10, y, itempow_records[listed_item_powers[entry + first]].name);
                    Draw_String(x + 14, y, itempow_records[listed_item_powers[entry + first]].name + 4);
                    itempow_records[listed_item_powers[entry + first]].name[3] = ' ';
                } else {
                    Draw_String(x, y, itempow_records[listed_item_powers[entry + first]].name);
                }
            }
            y += 11;
        }
    }
    Set_Font_Colors(3, item_text_colors);
    Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 4, 4);
    Set_Text_Shadow_Color(0x11);
    x = Draw_String(198, 185, "Cost: ");
    reduction = Spell_Cost_Reduction(PLAYER_HUMAN, SPELL_ENCHANT_ITEM);
    cost = new_item_cost;
    cost -= (long)cost * reduction / 100;
    x = Draw_Number(x - 1, 185, cost);
    Draw_Glowing_Item(DESIGNED_ITEM, item_picture_work_buf);
    Draw_Bitmap(5, 4, item_picture_work_buf);
    Advance_Item_Glow();
}

/* Returns the name of item_list[item_idx]'s item type; a Misc item's is its kind, which its picture shows. */
char *far Get_Item_Type_Name(int item_idx)
{
    char *type_names[10];
    char *misc_names[6];
    int misc_kind;
    int picture;

    misc_names[0] = "Amulet";
    misc_names[1] = "Ring";
    misc_names[2] = "Cloak";
    misc_names[3] = "Gauntlet";
    misc_names[4] = "Helm";
    misc_names[5] = "Orb";
    type_names[ITEM_SWORD] = "Sword";
    type_names[ITEM_MACE] = "Mace";
    type_names[ITEM_AXE] = "Axe";
    type_names[ITEM_BOW] = "Bow";
    type_names[ITEM_STAFF] = "Staff";
    type_names[ITEM_WAND] = "Wand";
    type_names[ITEM_MISC] = "Misc";
    type_names[ITEM_SHIELD] = "Shield";
    type_names[ITEM_CHAIN_MAIL] = "Chain Mail";
    type_names[ITEM_PLATE_MAIL] = "Plate Mail";
    picture = item_list[item_idx].picture;
    if (item_list[item_idx].type == ITEM_MISC) {
        if (picture <= 77) {
            misc_kind = 0;
        } else if (picture <= 83) {
            misc_kind = 1;
        } else if (picture <= 89) {
            misc_kind = 2;
        } else if (picture <= 93) {
            misc_kind = 3;
        } else if (picture <= 100) {
            misc_kind = 4;
        } else {
            misc_kind = 5;
        }
        return misc_names[misc_kind];
    } else {
        return type_names[item_list[item_idx].type];
    }
}

/* Makes the name of the item being made, item_list[item_idx], from its type and chosen item powers,
   as "+2 Sword of Flight" or "Staff of Fireball x3", and returns it. */
char *far Make_New_Item_Name(int item_idx)
{
    int item_type;
    int highest_power;
    int powers[MAX_ITEM_POWERS];
    int has_bonus;
    char num_text[10];
    char name[30];
    char *group_names[7];
    char spell_name[20];
    register int i;

    group_names[0] = "Strength";
    group_names[1] = "Accuracy";
    group_names[2] = "Defense";
    group_names[3] = "Wizardry";
    group_names[4] = "Power";
    group_names[5] = "Speed";
    group_names[6] = "Protection";
    i = item_type_bit;
    item_type = 0;
    while (i > 1) {
        item_type++;
        i = i >> 1;
    }
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        powers[i] = chosen_item_powers[i];
    }
    has_bonus = 0;
    /* a weapon's Attack bonus (ITEM_POWER_ATTACK) or an armor's Defense bonus (ITEM_POWER_DEFENSE) leads: "+n " */
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (powers[i] > -1 && powers[i] < ITEM_POWER_DEFENSE && item_type < ITEM_MISC) {
            strcpy(name, "+");
            itoa(powers[i] + 1, num_text, 10);
            strcat(name, num_text);
            strcat(name, " ");
            strcat(name, Get_Item_Type_Name(item_idx));
            powers[i] = NO_ITEM_POWER;
            has_bonus = 1;
            break;
        }
    }
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (powers[i] > ITEM_POWER_DEFENSE - 1 && powers[i] < ITEM_POWER_TO_HIT && item_type > ITEM_MISC) {
            strcpy(name, "+");
            itoa(powers[i] - (ITEM_POWER_DEFENSE - 1), num_text, 10);
            strcat(name, num_text);
            strcat(name, " ");
            strcat(name, Get_Item_Type_Name(item_idx));
            powers[i] = NO_ITEM_POWER;
            has_bonus = 1;
            break;
        }
    }
    if (has_bonus != 1) {
        /* an empty test the original compiles; ITEMMAKE.EXE's Make_Item_Name names a Misc item by
           its picture here, which Get_Item_Type_Name does itself */
        if (item_type == ITEM_MISC) {
        } else {
        }
        strcpy(name, Get_Item_Type_Name(item_idx));
    }
    /* the highest other power gives "of ...": a bonus its group's word, ITEM_POWER_CHARGES the embedded spell */
    highest_power = -1;
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (powers[i] > highest_power) {
            highest_power = powers[i];
        }
    }
    if (highest_power > -1) {
        strcat(name, " of ");
        if (highest_power >= ITEM_POWER_SPELLS) {
            if (highest_power == ITEM_POWER_CHARGES) {
                Far_String_Copy(spell_name, 0, spell_data[item_list[item_idx].spell].name);
                strcat(name, spell_name);
                if (strlen(name) < ITEM_NAME_WIDTH) {
                    strcat(name, " x");
                    itoa(item_list[item_idx].charges, num_text, 10);
                    strcat(name, num_text);
                }
            } else {
                strcat(name, itempow_records[highest_power].name);
            }
        } else {
            strcat(name, group_names[itempow_records[highest_power].group]);
        }
    }
    /* too long for the name field: drop the "+n " */
    if (has_bonus == 1 && strlen(name) > ITEM_NAME_WIDTH) {
        for (i = 0; i < 3; i++) {
            Near_Delete_Record(0, name, 1, 30);
        }
    }
    /* LATENT BUG: a caller that kept the returned item name would find it overwritten by its next
       calls. name is an array on Make_New_Item_Name's stack, freed as it returns; every caller
       (Run_New_Item_Screen, Build_Random_Item) passes it straight to strcpy into message_buffer.
       Fixed in CP 1.60. */
    return name;
}

/* Returns the mana cost of the item being made, item_list[item_idx], from the item type and the
   chosen item powers; spell charges (ITEM_POWER_CHARGES) cost 20 times the spell's cost per charge. */
int far Calc_Item_Cost(int item_idx)
{
    int bit;
    int item_type;
    int base_costs[NUM_ITEM_TYPES] = { 100, 100, 100, 100, 300, 200, 50, 100, 100, 300 };
    register int i;
    int cost;

    bit = item_type_bit;
    item_type = 0;
    while (bit > 1) {
        item_type++;
        bit = bit >> 1;
    }
    cost = base_costs[item_type];
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (chosen_item_powers[i] > -1) {
            if (chosen_item_powers[i] == ITEM_POWER_CHARGES) {
                cost += spell_data[item_list[item_idx].spell].cost * item_list[item_idx].charges * 20;
            } else if (item_type == ITEM_MISC && chosen_item_powers[i] < ITEM_POWER_SPELLS) {
                /* a Misc item's bonus costs double */
                cost += itempow_records[chosen_item_powers[i]].cost * 2;
            } else {
                cost += itempow_records[chosen_item_powers[i]].cost;
            }
        }
    }
    return cost;
}

/* Lists into known_embeddable_spells, counting them in scratch_count, the spells the human wizard knows
   that may be embedded in an item as charges: those that can be cast in combat. */
void far List_Known_Embeddable_Spells(void)
{
    int realm_spell;
    int unused;
    unsigned char spell;
    int i;

    scratch_count = 0;
    for (i = 0; i < 92; i++) {   /* only 92 of the 120 entries: see the BUG in Choose_Spell_Charges */
        known_embeddable_spells[i] = SPELL_NONE;
    }
    for (i = 0; i < NUM_REALMS; i++) {   /* i: realm */
        for (realm_spell = 0; realm_spell < SPELLS_PER_REALM; realm_spell++) {
            unused = 0;
            spell = i * SPELLS_PER_REALM + realm_spell + 1;
            if (wizard_records[PLAYER_HUMAN].spell_status[i][realm_spell] == SPELL_STATUS_KNOWN
                && spell_data[spell].eligibility != ELIGIBILITY_OVERLAND_ONLY
                && spell_data[spell].eligibility != ELIGIBILITY_NOT_IN_BOOKS) {
                known_embeddable_spells[scratch_count] = spell;
                scratch_count++;
            }
        }
    }
}

/* Sets up the new-item screen's controls: the name field, the ten item type buttons (the chosen
   type's lit), Done, the picture arrows and a click area per listed item power. */
void far Add_New_Item_Controls(void)
{
    int i;
    int j;
    int first;   /* listed_item_powers index of the column's first entry */
    int x;
    register int column;
    register int y;

    Clear_Controls();
    Set_Font_Colors(1, item_text_colors);
    Set_Font(1, COLOR_SET_CUSTOM, 4, 4);
    Set_Text_Background_Color(0x11);
    /* "" is the tail of "ITEMPOW" */
    item_name_field = Add_Text_Entry(30, 13, 118, message_buffer, ITEM_NAME_WIDTH, 0, 0, 0,
        item_name_field_colors, "", -1);
    for (i = 0; i < NUM_ITEM_TYPES; i++) {
        if ((1 << i) == item_type_bit) {
            item_type_buttons[i] = Add_Button(i % 5 * 33 + 156, i / 5 * 15 + 3, "",
                chosen_item_type_pictures[i], "", -1);
        } else {
            item_type_buttons[i] = Add_Button(i % 5 * 33 + 156, i / 5 * 15 + 3, "", item_type_pictures[i], "", -1);
        }
    }
    item_screen_done_button = Add_Button(281, 180, "", item_done_button_picture, HOTKEY_ESC, -1);   /* hotkey Esc */
    prev_item_picture_button = Add_Button(4, 24, "", spell_screen_picture2, "", -1);
    next_item_picture_button = Add_Button(17, 24, "", spell_screen_picture3, "", -1);
    /* laid out as Draw_New_Item_Screen draws the columns; a gap (-1) gets no click area */
    for (column = 0; column < 3; column++) {
        first = 0;
        for (j = 0; j < column; j++) {
            first += power_column_lengths[j];
        }
        if (listed_item_powers[first] == POWER_LIST_GAP && column != 2) {
            y = 36;
        } else {
            y = 41;
        }
        x = column * 85 + 10;
        if (column == 2) {
            x += 17;
        }
        for (i = 0; i < power_column_lengths[column]; i++) {
            if (listed_item_powers[i + first] == POWER_LIST_GAP) {
                item_power_fields[i + first] = NO_CONTROL;
                y += 3;
                continue;
            }
            if (column != 2) {
                item_power_fields[i + first] = Add_Click_Area(x, y - 2, x + 78, y + 7, "", -1);
            } else {
                item_power_fields[i + first] = Add_Click_Area(x, y - 2, x + 98, y + 7, "", -1);
            }
            y += 11;
        }
    }
}

/* Runs the new-item screen of Enchant Item (artifact 0: powers of at most 200 mana) or Create Artifact (1)
   into item_list[DESIGNED_ITEM], listing the powers player's spell books allow; returns the item's cost less the
   human wizard's reduction, 0 for one without powers. */
int far Run_New_Item_Screen(int player, int artifact)
{
    int max_power_cost;
    int i;
    int group;
    int input;
    int done;
    int name_edited;
    int removed;   /* the clicked power was chosen and is now removed */
    int reduction;   /* percent */
    int j;
    int item_type;
    char text[150];
    /* each item type's first picture and number of pictures */
    int type_pictures[NUM_ITEM_TYPES][2] = { { 0, 9 }, { 9, 11 }, { 20, 9 }, { 29, 9 }, { 38, 9 },
                                 { 107, 9 }, { 72, 35 }, { 62, 10 }, { 47, 8 }, { 55, 7 } };
    register int k;

    Far_Clear(&item_list[DESIGNED_ITEM], sizeof(struct Item_Record));
    if (artifact != 0) {
        max_power_cost = 10000;
    } else {
        max_power_cost = 200;
    }
    new_item_picture = 0;
    item_type = 0;
    item_type_bit = 1;
    name_edited = 0;
    Load_New_Item_Screen();
    List_Available_Item_Powers(player, max_power_cost);
    Set_Redraw_Routine(Draw_New_Item_Screen, 2);
    num_chosen_item_powers = 0;
    for (k = 0; k < MAX_ITEM_POWERS; k++) {
        chosen_item_powers[k] = NO_ITEM_POWER;
    }
    screen_transition = TRANSITION_DISSOLVE;
    done = 0;
    for (j = 0; j < LISTED_POWER_ENTRIES; j++) {
        listed_power_chosen[j] = 0;
    }
    new_item_cost = Calc_Item_Cost(DESIGNED_ITEM);
    strcpy(message_buffer, Make_New_Item_Name(DESIGNED_ITEM), 0);
    Store_New_Item(DESIGNED_ITEM);
    Add_New_Item_Controls();
again:
    while (done == 0) {
        input = Get_Input();
        if (input == item_screen_done_button) {
            done = 1;
        }
        for (i = 0; i < power_column_lengths[0] + power_column_lengths[1] + power_column_lengths[2]; i++) {
            if (item_power_fields[i] != input) {
                continue;
            }
            /* unchoose the other powers of its group; POWER_GROUP_FREE's do not exclude each other */
            if (itempow_records[listed_item_powers[i]].group != POWER_GROUP_FREE) {
                group = itempow_records[listed_item_powers[i]].group;
                /* LATENT BUG: choosing an item power could leave another power of its group chosen
                   with it. A gap's -1 in listed_item_powers reads the group of itempow_records[-1],
                   a byte of near_buffer's message text; were it the clicked power's group, the first
                   search would stop at an earlier gap and the second at the power after it. That
                   byte is 0, the Attack bonuses' group, which is listed first, before any gap, so the
                   search passes the gaps. Fixed in CP 1.60. */
                for (j = 0; itempow_records[listed_item_powers[j]].group != group; j++) {
                }
                for (; itempow_records[listed_item_powers[j]].group == group; j++) {
                    if (i == j) {
                        continue;
                    }
                    if (listed_power_chosen[j] > 0) {
                        num_chosen_item_powers--;
                        for (k = 0; k < MAX_ITEM_POWERS; k++) {
                            if (chosen_item_powers[k] == listed_item_powers[j]) {
                                item_list[DESIGNED_ITEM].powers = item_list[DESIGNED_ITEM].powers
                                    ^ itempow_records[listed_item_powers[j]].power_bit;
                                Near_Delete_Record(k, chosen_item_powers, sizeof(int), MAX_ITEM_POWERS);
                                chosen_item_powers[MAX_ITEM_POWERS - 1] = NO_ITEM_POWER;
                            }
                        }
                    }
                    listed_power_chosen[j] = 0;
                }
            }
            /* a chosen power clicked again is removed */
            for (k = 0; k < MAX_ITEM_POWERS; k++) {
                if (chosen_item_powers[k] == listed_item_powers[i]) {
                    /* BUG: Spell Charges chosen and then clicked off leaves its spell and charges on
                       the item, which is made with them at no cost, and its hero can cast the spell
                       in combat. Removing a power clears only its power_bit and chosen_item_powers
                       entry, not item_list[DESIGNED_ITEM].spell and .charges, which Store_New_Item keeps;
                       Calc_Item_Cost counts charges only while ITEM_POWER_CHARGES is chosen. Fixed in
                       CP 1.60. */
                    item_list[DESIGNED_ITEM].powers = item_list[DESIGNED_ITEM].powers
                        ^ itempow_records[listed_item_powers[i]].power_bit;
                    Near_Delete_Record(k, chosen_item_powers, sizeof(int), MAX_ITEM_POWERS);
                    chosen_item_powers[MAX_ITEM_POWERS - 1] = NO_ITEM_POWER;
                    num_chosen_item_powers--;
                    listed_power_chosen[i] = 1 - listed_power_chosen[i];
                    removed = 1;
                }
            }
            /* BUG: the first item power clicked on the screen may not be chosen. removed is set
               only by a removal above or the clearing after each click, so on the first click
               this test reads whatever the stack held there, and a 1 leaves the power unchosen.
               Fixed in CP 1.60. */
            if (num_chosen_item_powers == MAX_ITEM_POWERS) {
                Clear_Controls();
                /* only four powers */
                Load_LBX_Records_To_Buffer("message", 0, text, TEXT_ITEM_FOUR_POWERS_ONLY, 1,
                    MESSAGE_RECORD_SIZE);
                Show_Warning(text);
            } else if (removed != 1) {
                if (listed_item_powers[i] == ITEM_POWER_CHARGES) {
                    List_Known_Embeddable_Spells();
                    j = Choose_Spell_Charges();
                    if (j > SPELL_NONE) {
                        item_list[DESIGNED_ITEM].spell = j;
                        unused_item_spell_embedded = 1;
                        chosen_item_powers[num_chosen_item_powers] = listed_item_powers[i];
                        num_chosen_item_powers++;
                        listed_power_chosen[i] = 1 - listed_power_chosen[i];
                    } else {
                        item_list[DESIGNED_ITEM].charges = 0;
                        item_list[DESIGNED_ITEM].spell = SPELL_NONE;
                        unused_item_spell_embedded = 0;
                    }
                    Set_Redraw_Routine(Draw_New_Item_Screen, 2);
                } else {
                    chosen_item_powers[num_chosen_item_powers] = listed_item_powers[i];
                    num_chosen_item_powers++;
                    listed_power_chosen[i] = 1 - listed_power_chosen[i];
                }
            }
            removed = 0;
            new_item_cost = Calc_Item_Cost(DESIGNED_ITEM);
        }
        /* a new item type: its first picture, its powers listed, the chosen powers it allows kept */
        for (i = 0; i < NUM_ITEM_TYPES; i++) {
            if (item_type_buttons[i] != input) {
                continue;
            }
            item_type_bit = 1 << i;
            j = item_type_bit;
            item_type = 0;
            while (j > 1) {
                item_type++;
                j = j >> 1;
            }
            new_item_picture = type_pictures[item_type][0];
            item_list[DESIGNED_ITEM].picture = new_item_picture;
            List_Available_Item_Powers(player, max_power_cost);
            /* a chosen power still listed is marked by adding 100 */
            for (j = 0; j < power_column_lengths[0] + power_column_lengths[1] + power_column_lengths[2]; j++) {
                listed_power_chosen[j] = 0;
                for (k = 0; k < MAX_ITEM_POWERS; k++) {
                    if (listed_item_powers[j] == chosen_item_powers[k]) {
                        chosen_item_powers[k] += POWER_STILL_LISTED;
                        listed_power_chosen[j] = 1;
                    }
                }
            }
            for (k = 0; k < MAX_ITEM_POWERS; k++) {
                if (chosen_item_powers[k] < POWER_STILL_LISTED) {
                    if (chosen_item_powers[k] > -1) {
                        if (chosen_item_powers[k] == ITEM_POWER_CHARGES) {
                            item_list[DESIGNED_ITEM].charges = 0;
                            item_list[DESIGNED_ITEM].spell = SPELL_NONE;
                        }
                        item_list[DESIGNED_ITEM].powers = item_list[DESIGNED_ITEM].powers
                            ^ itempow_records[chosen_item_powers[k]].power_bit;
                        Near_Delete_Record(k, chosen_item_powers, sizeof(int), MAX_ITEM_POWERS);
                        k--;
                        chosen_item_powers[MAX_ITEM_POWERS - 1] = NO_ITEM_POWER;
                        num_chosen_item_powers--;
                    }
                } else {
                    chosen_item_powers[k] -= POWER_STILL_LISTED;
                }
            }
            new_item_cost = Calc_Item_Cost(DESIGNED_ITEM);
            break;
        }
        if (input == item_name_field) {
            name_edited = 1;
        }
        /* the picture arrows cycle through the item type's pictures */
        if (input == prev_item_picture_button) {
            new_item_picture--;
            if (type_pictures[item_type][0] > new_item_picture) {
                new_item_picture = new_item_picture + type_pictures[item_type][1];
            }
        }
        if (input == next_item_picture_button) {
            new_item_picture++;
            if (type_pictures[item_type][0] + type_pictures[item_type][1] == new_item_picture) {
                new_item_picture = type_pictures[item_type][0];
            }
        }
        Add_New_Item_Controls();
        Store_New_Item(DESIGNED_ITEM);
        if (name_edited == 0) {
            strcpy(message_buffer, Make_New_Item_Name(DESIGNED_ITEM), 0);
        }
        if (done == 0) {
            Set_Draw_To_Back_Page();
            Draw_New_Item_Screen();
            Draw_Controls();
            Show_Back_Page();
            screen_transition = TRANSITION_NONE;
        }
    }
    reduction = Spell_Cost_Reduction(PLAYER_HUMAN, SPELL_ENCHANT_ITEM);   /* Enchant Item's, for Create Artifact too */
    new_item_cost -= (long)new_item_cost * reduction / 100;
    /* an item without powers is confirmed, and then costs nothing */
    if (num_chosen_item_powers == 0) {
        Load_LBX_Records_To_Buffer("message", 0, text, TEXT_ITEM_HAS_NO_POWERS, 1, MESSAGE_RECORD_SIZE);
        done = Show_Confirm_Box(text);
        new_item_cost = 0;
        if (done == 0) {
            goto again;   /* back to the screen */
        }
    }
    Clear_Controls();
    return new_item_cost;
}

/* Writes the item being made into item_list[item_idx]: its name from message_buffer, picture, type
   and slot, cost, the bonuses and other chosen item powers; its embedded spell and charges are kept. */
void far Store_New_Item(int item_idx)
{
    int item_type;
    int spell;
    int charges;
    int i;

    spell = item_list[item_idx].spell;
    charges = item_list[item_idx].charges;
    Far_Clear(&item_list[item_idx], sizeof(struct Item_Record));
    Far_String_Copy(item_list[item_idx].name, message_buffer, 0);
    item_list[item_idx].spell = spell;
    item_list[item_idx].charges = charges;
    i = item_type_bit;
    item_type = 0;
    while (i > 1) {
        item_type++;
        i = i >> 1;
    }
    item_list[item_idx].picture = new_item_picture;
    item_list[item_idx].type = item_type;
    item_list[item_idx].cost = new_item_cost;
    switch (item_type) {
    case ITEM_SWORD:
    case ITEM_MACE:
    case ITEM_AXE:
        item_list[item_idx].slot = ITEM_SLOT_SWORD;
        break;
    case ITEM_BOW:
        item_list[item_idx].slot = ITEM_SLOT_BOW;
        break;
    case ITEM_STAFF:
    case ITEM_WAND:
        item_list[item_idx].slot = ITEM_SLOT_STAVE;
        break;
    case ITEM_MISC:
        item_list[item_idx].slot = ITEM_SLOT_MISC;
        break;
    case ITEM_SHIELD:
    case ITEM_CHAIN_MAIL:
    case ITEM_PLATE_MAIL:
        item_list[item_idx].slot = ITEM_SLOT_ARMOR;
        break;
    }
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (chosen_item_powers[i] > -1) {
            if (chosen_item_powers[i] < ITEM_POWER_DEFENSE) {
                item_list[item_idx].attack = chosen_item_powers[i] + 1;
            } else if (chosen_item_powers[i] < ITEM_POWER_TO_HIT) {
                item_list[item_idx].defense = chosen_item_powers[i] - (ITEM_POWER_DEFENSE - 1);
            } else if (chosen_item_powers[i] < ITEM_POWER_MOVEMENT) {
                item_list[item_idx].to_hit = chosen_item_powers[i] - (ITEM_POWER_TO_HIT - 1);
            } else if (chosen_item_powers[i] < ITEM_POWER_RESISTANCE) {
                /* in half moves */
                item_list[item_idx].movement = (chosen_item_powers[i] - (ITEM_POWER_MOVEMENT - 1)) * 2;
            } else if (chosen_item_powers[i] < ITEM_POWER_SPELL_SKILL) {
                item_list[item_idx].resistance = chosen_item_powers[i] - (ITEM_POWER_RESISTANCE - 1);
            } else if (chosen_item_powers[i] < ITEM_POWER_SPELL_SAVE) {
                item_list[item_idx].spell_skill = (chosen_item_powers[i] - (ITEM_POWER_SPELL_SKILL - 1)) * 5;
            } else if (chosen_item_powers[i] < ITEM_POWER_SPELLS) {
                item_list[item_idx].spell_save = chosen_item_powers[i] - (ITEM_POWER_SPELL_SAVE - 1);
            } else {
                item_list[item_idx].powers = item_list[item_idx].powers
                    | itempow_records[chosen_item_powers[i]].power_bit;
            }
        }
    }
    /* Chain Mail gives +1 Defense, Plate Mail +2 */
    if (item_type == ITEM_CHAIN_MAIL) {
        item_list[item_idx].defense += 1;
    }
    if (item_type == ITEM_PLATE_MAIL) {
        item_list[item_idx].defense += 2;
    }
}

/* Lists into listed_item_powers, by column, the item powers the item type (item_type_bit) allows that
   cost at most max_power_cost mana: the bonuses in columns 0 and 1, a -1 gap
   between groups and a new column past 16 rows; then in column 2 the other powers for which the
   player has enough spell books of the power's realm. Returns the number of entries, gaps included. */
int far List_Available_Item_Powers(int player, int max_power_cost)
{
    int prev_group;
    int last_gap;   /* entry number of the last gap */
    register int column;
    int num_listed;
    register int power;

    num_listed = 0;
    last_gap = 0;
    column = 0;
    for (power = 0; power < 3; power++) {
        power_column_lengths[power] = 0;
    }
    for (power = ITEM_POWER_ATTACK; power < ITEM_POWER_SPELLS; power++) {
        if ((itempow_records[power].item_types & item_type_bit) > 0
            && itempow_records[power].cost <= max_power_cost) {
            if (num_listed != 0 && itempow_records[power].group != prev_group) {
                listed_item_powers[num_listed] = POWER_LIST_GAP;
                last_gap = num_listed;
                power_column_lengths[column] = power_column_lengths[column] + 1;
                num_listed++;
            }
            prev_group = itempow_records[power].group;
            power_column_lengths[column] = power_column_lengths[column] + 1;
            /* a gap that would start a column is dropped */
            if (power_column_lengths[column] > 17 && listed_item_powers[num_listed - 1] == POWER_LIST_GAP) {
                num_listed--;
                power_column_lengths[column] = power_column_lengths[column] - 1;
            }
            /* past 16 rows, the group after the last gap moves to the next column */
            if (power_column_lengths[column] > 16) {
                power_column_lengths[column + 1] = power_column_lengths[column] - last_gap;
                power_column_lengths[column] = last_gap;
                column++;
            }
            listed_item_powers[num_listed] = power;
            num_listed++;
        }
    }
    column = 2;
    for (power = ITEM_POWER_SPELLS; power < NUM_ITEM_POWERS; power++) {
        if ((itempow_records[power].item_types & item_type_bit) > 0
            && wizard_records[player].spell_books[itempow_records[power].realm] >= itempow_records[power].spell_books
            && itempow_records[power].cost <= max_power_cost) {
            listed_item_powers[num_listed] = power;
            power_column_lengths[column] = power_column_lengths[column] + 1;
            num_listed++;
        }
    }
    return num_listed;
}

/*
 * Draws, over the new-item screen, the spell book of spells to embed as Spell Charges: its title and
 * page arrows, a page of 28 of known_embeddable_spells in two columns, the chosen one lit, and once
 * one is chosen the Charges label in the other column.
 */
void far Draw_Spell_Charges_Screen(void)
{
    int top;
    int column;   /* of the chosen spell */
    int row;      /* where the Charges label goes */
    char colors[5];
    char chosen_colors[5];
    register int i;
    register int left;

    left = 28;
    top = 12;
    Draw_New_Item_Screen();
    Reset_Picture_Frame(item_done_button_picture);
    Draw_Picture(281, 180, item_done_button_picture);
    Draw_Picture(left, top, spell_book_picture);
    colors[0] = 0x13;
    colors[1] = 0xB1;
    colors[2] = 0xB2;
    colors[3] = 0xB3;
    colors[4] = 0xB3;
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(0x13);
    Set_Font_Colors(4, colors);
    Set_Font_Style_Outline(4, COLOR_SET_CUSTOM);
    /* the title */
    Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ITEM_CHOOSE_SPELL, 1,
        MESSAGE_RECORD_SIZE);
    Draw_String_Centered(160, 2, message_buffer);
    for (i = 1; i < 5; i++) {
        colors[i] = 0x27;
    }
    for (i = 1; i < 5; i++) {
        chosen_colors[i] = 0xA6;
    }
    if (first_shown_spell_entry > 0) {
        Draw_Picture(left + 13, top + 4, spell_screen_pictures[SPELL_SCREEN_BOOK_LEFT]);
    }
    if (first_shown_spell_entry + SPELL_LIST_ROWS * 2 < scratch_count) {
        Draw_Picture(left + 258, top + 4, spell_screen_pictures[SPELL_SCREEN_BOOK_RIGHT]);
    }
    for (i = 0; i < SPELL_LIST_ROWS * 2 && i + first_shown_spell_entry < scratch_count; i++) {
        if (chosen_spell_list_entry == i) {
            Set_Text_Shadow_Color(0xBA);
            Set_Font_Colors(3, chosen_colors);
        } else {
            Set_Text_Shadow_Color(0xC0);
            Set_Font_Colors(3, colors);
        }
        Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM);
        Draw_Far_String(left + i / SPELL_LIST_ROWS * 130 + 30, top + i % SPELL_LIST_ROWS * 10 + 7,
            spell_data[known_embeddable_spells[i + first_shown_spell_entry]].name);
    }
    if (chosen_spell_list_entry < 0) {
        return;
    }
    if (chosen_spell_list_entry > SPELL_LIST_ROWS - 1) {
        row = chosen_spell_list_entry - (SPELL_LIST_ROWS - 1);
        column = 1;
    } else {
        row = chosen_spell_list_entry;
        column = 0;
    }
    if (row > 11) {
        row = 11;
    }
    if (chosen_spell_list_entry == 0) {
        row = 1;
    }
    /* the label goes in the other column */
    Draw_Picture(left + 155 - column * 140, top + row * 10 - 4, charges_label_picture);
    Set_Text_Shadow_Color(0xC0);
    Set_Font_Colors(3, colors);
    Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM);
    Draw_String_Centered(left + 204 - column * 140, top + row * 10 + 1, "Charges");
}

/*
 * Runs the Spell Charges spell book of the new-item screen: the player picks a spell to embed, then
 * 1-4 charges into item_list[DESIGNED_ITEM].charges; returns the spell_data number, or 0 if done without one.
 */
unsigned char far Choose_Spell_Charges(void)
{
    int spell;
    int input;
    int done_button;
    int choice;
    int left;
    int top;
    int next_page_button;
    int prev_page_button;
    int fields[SPELL_LIST_ROWS * 2];   /* the page's spell rows, then the four charges buttons */
    char item_name[30];
    register int i;
    register int done;

    strcpy(item_name, message_buffer);
    left = 28;
    top = 12;
    Load_Picture_Base_Palette(spell_book_picture);
    Build_Shade_Remap_Table();
    chosen_spell_list_entry = -1;
    Clear_Controls();
    first_shown_spell_entry = 0;
    Set_Redraw_Routine(Draw_Spell_Charges_Screen, 2);
    done_button = Add_Click_Area(187, 168, 205, 199, (char *)-1, -1);
    next_page_button = Add_Click_Area(left + 259, top + 2, left + 272, top + 15, "F", -1);
    prev_page_button = Add_Click_Area(left + 13, top + 2, left + 26, top + 14, "B", -1);
    Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM);
    for (i = 0; i < SPELL_LIST_ROWS * 2; i++) {
        fields[i] = Add_Click_Area(left + i / SPELL_LIST_ROWS * 130 + 28, top + i % SPELL_LIST_ROWS * 10 + 7,
                                   left + i / SPELL_LIST_ROWS * 130 + 133, top + i % SPELL_LIST_ROWS * 10 + 16, "", -1);
    }
    done = 0;
    while (done == 0) {
        input = Get_Input();
        if (input == done_button) {
            spell = SPELL_NONE;
            done = 1;
        }
        if (input == next_page_button && first_shown_spell_entry + SPELL_LIST_ROWS * 2 < scratch_count) {
            first_shown_spell_entry += SPELL_LIST_ROWS * 2;
        }
        if (input == prev_page_button && first_shown_spell_entry > 0) {
            first_shown_spell_entry -= SPELL_LIST_ROWS * 2;
        }
        for (i = 0; i < SPELL_LIST_ROWS * 2; i++) {
            /* BUG: on the Spell Charges spell book's fourth page (more than 84 embeddable spells
               known), a click on a blank row past the list may embed whatever spell a leftover byte
               names. List_Known_Embeddable_Spells sets only entries 0-91 (92) of the 120 in
               known_embeddable_spells to SPELL_NONE, so this test reads entries 92-111 as the near
               buffer last held them. Fixed in CP 1.60. */
            if (fields[i] == input && known_embeddable_spells[i + first_shown_spell_entry]
                > SPELL_NONE) {
                spell = known_embeddable_spells[i + first_shown_spell_entry];
                chosen_spell_list_entry = i;
                item_list[DESIGNED_ITEM].charges = 0;
                Clear_Controls();
                /* the charges buttons go in the other column, by the spell's row: done serves as the
                   spell's column, i as its row */
                if (i > SPELL_LIST_ROWS - 1) {
                    done = 1;
                    i = i - SPELL_LIST_ROWS;
                    if (i > 10) {
                        i = 10;
                    }
                } else {
                    done = 0;
                    if (i > 11) {
                        i = 11;
                    }
                }
                for (choice = 0; choice < MAX_ITEM_CHARGES; choice++) {
                    fields[choice] = Add_Button(left + 158 - done * 140 + choice * 23,
                                                top + done * 10 + i * 10 + 11, "",
                                                charges_choice_pictures[choice], "", -1);
                }
                i = scratch_count;   /* meant to end the rows' loop, as the break below does */
                while (item_list[DESIGNED_ITEM].charges == 0) {
                    input = Get_Input();
                    for (choice = 0; choice < MAX_ITEM_CHARGES; choice++) {
                        if (fields[choice] == input) {
                            item_list[DESIGNED_ITEM].charges = choice + 1;
                        }
                    }
                    if (item_list[DESIGNED_ITEM].charges == 0) {
                        Set_Draw_To_Back_Page();
                        Draw_Spell_Charges_Screen();
                        Show_Back_Page();
                    }
                }
                done = 1;
                break;
            }
        }
        if (done == 0) {
            Set_Draw_To_Back_Page();
            Draw_Spell_Charges_Screen();
            Show_Back_Page();
        }
    }
    strcpy(message_buffer, item_name);
    return spell;
}

/* Adds to the item list premade item premade_item, marking it given out, or with -1 the item
   Build_Random_Item built in the scratch record item_list[SCRATCH_ITEM]; returns the new item's index, or -1. */
int far Add_Premade_Or_Random_Item(int premade_item)
{
    struct Item_Data record;
    int new_item;

    if (premade_item != -1) {
        premade_items_used[premade_item] = 1;
        Load_LBX_Records_To_Buffer("Itemdata", 0, &record, premade_item, 1, sizeof(struct Item_Data));
        record.movement *= 2;   /* an Item_Record counts half moves */
        Far_Copy(&item_list[SCRATCH_ITEM], (void far *)&record, sizeof(struct Item_Record));
    }
    new_item = Add_New_Item(SCRATCH_ITEM);
    return new_item;
}

/* Copies item item_idx (one of the scratch records past 131) into the first unused item_list record
   of 0-131; returns the new item's index, or -1 if none is free. */
int far Add_New_Item(int item_idx)
{
    register int i;
    int new_item;

    new_item = -1;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (item_list[i].cost <= 0) {
            Far_Copy(&item_list[i], &item_list[item_idx], sizeof(struct Item_Record));
            new_item = i;
            break;
        }
    }
    return new_item;
}

/*
 * Builds a random item in the scratch record item_list[SCRATCH_ITEM]: a random item type and picture, then
 * random bonuses of different groups until it has its most powers, costs over budget mana (0: 800
 * to 1700) or 50 tries have passed. Mode 1 allows only powers of at most 200 mana, two at most.
 */
void far Build_Random_Item(int mode, int budget)
{
    int item_type;
    int max_power_cost;
    int power;
    int more;
    int max_powers;
    int tries;
    /* each item type's first picture and number of pictures, as Run_New_Item_Screen has them */
    int type_pictures[NUM_ITEM_TYPES][2] = { { 0, 9 }, { 9, 11 }, { 20, 9 }, { 29, 9 }, { 38, 9 },
                                 { 107, 9 }, { 72, 35 }, { 62, 10 }, { 47, 8 }, { 55, 7 } };
    register int i;
    register int num_powers;

    num_powers = 0;
    new_item_cost = 0;
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        chosen_item_powers[i] = NO_ITEM_POWER;
    }
    if (budget == 0) {
        budget = Roll_Die(10) * 100 + 700;
    }
    if (mode == NO_ARTIFACT) {
        max_power_cost = 200;
        max_powers = 2;
    } else {
        max_power_cost = 20000;
        /* BUG: whether a random item may have 4 powers or only 3 goes by a stray value, not by its
           item type. item_type is read here before Roll_Die sets it below, so the test sees
           whatever its stack slot held. Fixed in CP 1.60. */
        if (item_type < ITEM_AXE || item_type == ITEM_STAFF || item_type == ITEM_WAND) {
            max_powers = 4;
        } else {
            max_powers = 3;
        }
    }
    item_type = Roll_Die(10) - 1;
    item_type_bit = 1 << item_type;
    new_item_picture = type_pictures[item_type][0] + Roll_Die(type_pictures[item_type][1]) - 1;
    item_list[SCRATCH_ITEM].spell = SPELL_NONE;
    item_list[SCRATCH_ITEM].charges = 0;
    item_list[SCRATCH_ITEM].type = item_type;
    item_list[SCRATCH_ITEM].picture = new_item_picture;
    itempow_records = Near_Allocate_First(ITEM_POWER_RECORDS * sizeof(struct Item_Power_Record));
    Load_LBX_Records_To_Buffer("ITEMPOW", 0, itempow_records, 0, ITEM_POWER_RECORDS, sizeof(struct Item_Power_Record));
    more = 1;
    tries = 0;
    while (more) {
        tries++;
        power = Roll_Die(ITEM_POWER_SPELLS) - 1;   /* a bonus */
        if ((itempow_records[power].item_types & item_type_bit) > 0
            && itempow_records[power].cost <= max_power_cost) {
            for (i = 0; i < num_powers; i++) {
                if (itempow_records[power].group
                    == itempow_records[chosen_item_powers[i]].group) {
                    power = -1;
                    break;
                }
            }
            if (power >= 0) {
                chosen_item_powers[num_powers] = power;
                new_item_cost = Calc_Item_Cost(SCRATCH_ITEM);
                strcpy(message_buffer, Make_New_Item_Name(SCRATCH_ITEM));
                Store_New_Item(SCRATCH_ITEM);
                num_powers++;
            }
        }
        if (num_powers > 0) {
            if (num_powers == max_powers) {
                more = 0;
            }
            if (new_item_cost > budget) {
                more = 0;
            }
            if (tries > 50) {
                more = 0;
            }
        }
    }
}

/*
 * Adds a random item to the item list: a premade one not yet given out, within spell_books (by realm),
 * costing half of budget to budget (0: any), mode NO_ARTIFACT or ONLY_ARTIFACT (as Enchant Item
 * and Create Artifact); else after 50 tries one Build_Random_Item builds. Returns its index, or -1.
 */
int far Create_Random_Item(int mode, int *spell_books, int budget)
{
    struct Item_Data record;
    int tries;
    register int premade_item;
    int realm;

    premade_item = -1;
    tries = 0;
    while (premade_item == -1 && tries < 50) {
        tries++;
        premade_item = Roll_Die(NUM_PREMADE_ITEMS) - 1;
        Load_LBX_Records_To_Buffer("Itemdata", 0, &record, premade_item, 1, sizeof(struct Item_Data));
        if (premade_items_used[premade_item] == 1) {
            premade_item = -1;
        }
        for (realm = 0; realm < REALM_ARCANE; realm++) {
            if (record.required_spell_books[realm] > spell_books[realm]) {
                premade_item = -1;
            }
        }
        if (mode == NO_ARTIFACT && record.artifact > 0) {
            premade_item = -1;
        }
        if (mode == ONLY_ARTIFACT && record.artifact == 0) {
            premade_item = -1;
        }
        if ((record.cost > budget || budget / 2 > record.cost) && budget != 0) {
            premade_item = -1;
        }
    }
    if (premade_item == -1) {
        Build_Random_Item(mode, budget);
    }
    premade_item = Add_Premade_Or_Random_Item(premade_item);   /* now the new item's index */
    return premade_item;
}

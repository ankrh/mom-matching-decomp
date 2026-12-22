/*
 * FUN_8B3D0: allocates this screen's buffers, loads its background into one, and loads the
 *   picture entries of one LBX file into globals.
 * FUN_8B5BD: draws the screen's three columns of entries, each twice (shadow and face) in one of two
 *   color sets, then a total less a percentage, and shows the result.
 * Get_Item_Type_Name: returns the name of an item_list record's item type, for a Misc item the kind its
 *   picture shows (Amulet, Ring, Cloak, Gauntlet, Helm or Orb).
 * Calc_Item_Cost: returns the mana cost of the item being made, item_list record n: a base cost by item type
 *   (item_type_bit), plus each chosen item power's cost (a Misc item's bonuses doubled), or for spell
 *   charges (power 0x41) 20 times the spell's casting cost times the charges.
 * List_Known_Embeddable_Spells: lists into known_embeddable_spells, counting them in g_C926, the spells the human wizard knows
 *   that may be embedded in an item (eligibility neither 1 nor 5).
 * FUN_8C1E5: creates the screen's controls: one from item_name_field_colors, ten picture buttons (chosen_item_type_pictures's
 *   picture for the bit position of item_type_bit, else item_type_pictures's) and three more, then one per used entry
 *   of the three columns into item_power_fields (-1000 for an empty entry); "" is the tail of "ITEMPOW".
 * FUN_8C445: runs the screen that builds item_list[0x89] (kind buttons, level arrows, up to four
 *   entries of distinct groups, entry 0x41 picking a city with FUN_8D364) until done, confirming
 *   an empty choice; returns its total less a percentage.
 * List_Available_Item_Powers: lists into listed_item_powers the item powers allowed for the item type (item_type_bit) and
 *   costing at most the limit: the bonuses (below 0x21) in columns 0-1 (a -1 between groups, a new column
 *   past 16 rows), then the rest whose spell books the player has, in column 2; counts per column in
 *   power_column_lengths; returns how many entries, gaps included.
 * FUN_8D0D2: draws the screen over FUN_8B5BD's: a title, scroll arrows, up to 28 spell_data names from
 *   known_embeddable_spells (from first_shown_spell_entry on) in two columns of 14 with the chosen_spell_list_entry entry highlighted, and a marker and
 *   label beside that entry.
 * FUN_8D364: runs the screen's city list (scroll arrows, 28 entry controls, a done button) until a
 *   city is picked, then four choice buttons beside it into item_list[0x89].f_2C; returns the
 *   spell_data number picked, or 0 if done.
 * FUN_8D69B: unless n is -1, marks premade_items_used[n], loads record n of an LBX file (0x38 bytes), doubles
 *   its f_27 and copies it into item_list[0x88]; then returns Add_New_Item(0x88).
 * FUN_8D76F: builds a random item_list[0x88] record: a random kind (item_type_bit) and f_1E from a ten-entry
 *   range table, then random itempow_records entries of distinct groups into chosen_item_powers until the count limit,
 *   the budget (700-1600 if 0) or 50 tries is passed (it reads the kind before setting it).
 * FUN_8D987: up to 50 times picks a random LBX record (1-250) not marked in premade_items_used, within the
 *   five limits, fitting the mode (1: byte 0x37 not positive, 2: nonzero) and the budget (f_22 from
 *   half to all of it, unless 0); if none, builds one with FUN_8D76F; returns FUN_8D69B's result.
 */
#include "MOM.H"
int charges_choice_pictures[4];
int charges_label_picture;
char *known_embeddable_spells;   /* spell_data numbers, one byte each */
int *chosen_item_type_pictures;
int *item_type_pictures;
int *listed_power_chosen;   /* 1 where the power at the same place in listed_item_powers is chosen */
int *listed_item_powers;   /* item power numbers by column; -1 a gap between groups */
char *itempow_records;   /* ITEMPOW.LBX records, 0x1E bytes each */
int first_shown_spell_entry;   /* first spell shown of known_embeddable_spells, by pages of 28 */
char *item_name_field_colors;
int prev_item_picture_button;
int item_name_field;
int *item_power_fields;   /* -1000 for a gap */
int next_item_picture_button;
int item_screen_done_button;
int *item_type_buttons;
int item_picture_work_buf;   /* segment of a block of screen_space that item pictures are drawn in */
int chosen_spell_list_entry;   /* 0-27 on the spell list's page; -1 none */
int item_spell_embedded;
int new_item_picture;
int item_done_button_picture;
int num_chosen_item_powers;
int chosen_item_powers[4];   /* item power numbers; -2 none */
int power_column_lengths[3];   /* entries in each column, gaps included */
int new_item_cost;   /* mana */
int item_type_bit;   /* 1 << item type */

void far FUN_8B3D0(void)
{
    int i;
    int entry;

    itempow_records = FUN_07AD2(0x7DA);
    listed_item_powers = FUN_07B09(0x6C);
    listed_power_chosen = FUN_07B09(0x6C);
    item_type_pictures = FUN_07B09(0x14);
    item_type_buttons = FUN_07B09(0x14);
    item_name_field_colors = FUN_07B09(0x10);
    item_power_fields = FUN_07B09(0x6C);
    chosen_item_type_pictures = FUN_07B09(0x14);
    known_embeddable_spells = FUN_07B09(0x78);
    FUN_08C3F("ITEMPOW", 0, itempow_records, 0, 0x43, 0x1E);
    entry = FUN_08266("SPELLSCR", 0xD, screen_space);
    Set_Draw_To_Back_Page();
    FUN_13913(0, 0, entry);
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    item_done_button_picture = FUN_08266("SPELLSCR", 0x18, screen_space);
    for (i = 0; i < 0x10; i++) {
        item_name_field_colors[i] = i % 4 + 0xB1;
    }
    for (i = 0; i < 10; i++) {
        item_type_pictures[i] = FUN_08283("SPELLSCR", i + 0xE, screen_space);
    }
    for (i = 0; i < 10; i++) {
        chosen_item_type_pictures[i] = FUN_08283("SPELLSCR", i + 0x19, screen_space);
    }
    g_CA42 = FUN_08283("SPELLSCR", 0x23, screen_space);
    g_CA40 = FUN_08283("SPELLSCR", 0x24, screen_space);
    charges_label_picture = FUN_08283("SPELLSCR", 0x25, screen_space);
    for (i = 0; i < 4; i++) {
        charges_choice_pictures[i] = FUN_08283("SPELLSCR", i + 0x26, screen_space);
    }
    item_picture_work_buf = FUN_07E1C(screen_space, 0x1E);
    item_spell_embedded = 0;
    item_type_bit = 1;
}

char item_text_colors[4] = { 0x11, 0x09, 0x08, 0x08 };
void far FUN_8B5BD(void)
{
    int row;
    int k;
    int y;
    int x;
    char colors_on[4] = { 0x00, 0xB1, 0xB2, 0xB3 };
    char colors_off[4] = { 0x00, 0x1F, 0x1D, 0x1C };
    int percent;
    int total;
    register int j;
    register int base;

    Restore_Back_Page_From_Page_2();
    for (row = 0; row < 3; row++) {
        base = 0;
        for (k = 0; k < row; k++) {
            base += power_column_lengths[k];
        }
        if (listed_item_powers[base] == -1 && row != 2) {
            y = 0x24;
        } else {
            y = 0x29;
        }
        x = row * 0x55 + 10;
        if (row == 2) {
            x += 0x11;
        }
        for (j = 0; j < power_column_lengths[row]; j++) {
            if (listed_item_powers[j + base] == -1) {
                y += 3;
                continue;
            }
            if (listed_power_chosen[j + base] == 1) {
                Set_Text_Shadow_Color(0x12);
                Set_Font_Colors(3, colors_on);
                Set_Font_Style_Shadow_Up(3, 0xF, 0, 0);
                if (listed_item_powers[j + base] == 0x41) {
                    k = Draw_Far_String(x, y, &spell_data[item_list[0x89].spell]);
                    k = Draw_String(k, y, " x");
                    Draw_Number(k, y, item_list[0x89].charges);
                } else if (row != 2) {
                    (itempow_records + listed_item_powers[j + base] * 0x1E)[3] = 0;
                    Draw_String_Right(x + 10, y, itempow_records + listed_item_powers[j + base] * 0x1E);
                    Draw_String(x + 0xE, y, itempow_records + listed_item_powers[j + base] * 0x1E + 4);
                    (itempow_records + listed_item_powers[j + base] * 0x1E)[3] = ' ';
                } else {
                    Draw_String(x, y, itempow_records + listed_item_powers[j + base] * 0x1E);
                }
                Set_Text_Shadow_Color(0x10);
                Set_Font_Colors(3, colors_on);
                Set_Font_Style_Shadow_Down(3, 0xF, 0, 0);
                if (listed_item_powers[j + base] == 0x41) {
                    k = Draw_Far_String(x, y, &spell_data[item_list[0x89].spell]);
                    k = Draw_String(k, y, " x");
                    Draw_Number(k, y, item_list[0x89].charges);
                } else if (row != 2) {
                    (itempow_records + listed_item_powers[j + base] * 0x1E)[3] = 0;
                    Draw_String_Right(x + 10, y, itempow_records + listed_item_powers[j + base] * 0x1E);
                    Draw_String(x + 0xE, y, itempow_records + listed_item_powers[j + base] * 0x1E + 4);
                    (itempow_records + listed_item_powers[j + base] * 0x1E)[3] = ' ';
                } else {
                    Draw_String(x, y, itempow_records + listed_item_powers[j + base] * 0x1E);
                }
            } else {
                Set_Text_Shadow_Color(0x12);
                Set_Font_Colors(3, colors_off);
                Set_Font_Style_Shadow_Up(3, 0xF, 0, 0);
                if (row != 2) {
                    (itempow_records + listed_item_powers[j + base] * 0x1E)[3] = 0;
                    Draw_String_Right(x + 10, y, itempow_records + listed_item_powers[j + base] * 0x1E);
                    Draw_String(x + 0xE, y, itempow_records + listed_item_powers[j + base] * 0x1E + 4);
                    (itempow_records + listed_item_powers[j + base] * 0x1E)[3] = ' ';
                } else {
                    Draw_String(x, y, itempow_records + listed_item_powers[j + base] * 0x1E);
                }
                Set_Text_Shadow_Color(0x10);
                Set_Font_Colors(3, colors_off);
                Set_Font_Style_Shadow_Down(3, 0xF, 0, 0);
                if (row != 2) {
                    (itempow_records + listed_item_powers[j + base] * 0x1E)[3] = 0;
                    Draw_String_Right(x + 10, y, itempow_records + listed_item_powers[j + base] * 0x1E);
                    Draw_String(x + 0xE, y, itempow_records + listed_item_powers[j + base] * 0x1E + 4);
                    (itempow_records + listed_item_powers[j + base] * 0x1E)[3] = ' ';
                } else {
                    Draw_String(x, y, itempow_records + listed_item_powers[j + base] * 0x1E);
                }
            }
            y += 0xB;
        }
    }
    Set_Font_Colors(3, item_text_colors);
    Set_Font_Style_Shadow_Down(3, 0xF, 4, 4);
    Set_Text_Shadow_Color(0x11);
    x = Draw_String(0xC6, 0xB9, "Cost: ");
    percent = Spell_Cost_Reduction(0, 0xCF);
    total = new_item_cost;
    total -= (long)total * percent / 100;
    x = Draw_Number(x - 1, 0xB9, total);
    FUN_61AD4(0x89, item_picture_work_buf);
    FUN_152D2(5, 4, item_picture_work_buf);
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
    type_names[0] = "Sword";
    type_names[1] = "Mace";
    type_names[2] = "Axe";
    type_names[3] = "Bow";
    type_names[4] = "Staff";
    type_names[5] = "Wand";
    type_names[6] = "Misc";
    type_names[7] = "Shield";
    type_names[8] = "Chain Mail";
    type_names[9] = "Plate Mail";
    picture = item_list[item_idx].picture;
    if (item_list[item_idx].type == 6) {
        if (picture <= 0x4D) {
            misc_kind = 0;
        } else if (picture <= 0x53) {
            misc_kind = 1;
        } else if (picture <= 0x59) {
            misc_kind = 2;
        } else if (picture <= 0x5D) {
            misc_kind = 3;
        } else if (picture <= 0x64) {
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
   as "+2 Sword of Flight" or "Staff of Fireball x3". Returns its own stack buffer, which the caller
   copies at once. */
char *far Make_New_Item_Name(int item_idx)
{
    int item_type;
    int highest_power;
    int powers[4];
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
    for (i = 0; i < 4; i++) {
        powers[i] = chosen_item_powers[i];
    }
    has_bonus = 0;
    /* a weapon's Attack bonus (powers 0-5) or an armor's Defense bonus (6-11) leads: "+n " */
    for (i = 0; i < 4; i++) {
        if (powers[i] > -1 && powers[i] < 6 && item_type < 6) {
            strcpy(name, "+");
            itoa(powers[i] + 1, num_text, 10);
            strcat(name, num_text);
            strcat(name, " ");
            strcat(name, Get_Item_Type_Name(item_idx));
            powers[i] = -2;
            has_bonus = 1;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (powers[i] > 5 && powers[i] < 12 && item_type > 6) {
            strcpy(name, "+");
            itoa(powers[i] - 5, num_text, 10);
            strcat(name, num_text);
            strcat(name, " ");
            strcat(name, Get_Item_Type_Name(item_idx));
            powers[i] = -2;
            has_bonus = 1;
            break;
        }
    }
    if (has_bonus != 1) {
        /* an empty test the original compiles; ITEMMAKE.EXE's Make_Item_Name names a Misc item by
           its picture here, which Get_Item_Type_Name does itself */
        if (item_type == 6) {
        } else {
        }
        strcpy(name, Get_Item_Type_Name(item_idx));
    }
    /* the highest other power gives "of ...": a bonus its group's word, 65 the embedded spell */
    highest_power = -1;
    for (i = 0; i < 4; i++) {
        if (powers[i] > highest_power) {
            highest_power = powers[i];
        }
    }
    if (highest_power > -1) {
        strcat(name, " of ");
        if (highest_power >= 33) {
            if (highest_power == 65) {
                Far_String_Copy(spell_name, 0, &spell_data[item_list[item_idx].spell]);
                strcat(name, spell_name);
                if (strlen(name) < 26) {
                    strcat(name, " x");
                    itoa(item_list[item_idx].charges, num_text, 10);
                    strcat(name, num_text);
                }
            } else {
                strcat(name, ((struct Item_Power_Record *)itempow_records)[highest_power].name);
            }
        } else {
            strcat(name, group_names[((struct Item_Power_Record *)itempow_records)[highest_power].group]);
        }
    }
    /* too long for the name field: drop the "+n " */
    if (has_bonus == 1 && strlen(name) > 26) {
        for (i = 0; i < 3; i++) {
            Near_Delete_Record(0, name, 1, 30);
        }
    }
    return name;
}
/* Returns the mana cost of the item being made, item_list[item_idx], from the item type and the
   chosen item powers; spell charges (power 0x41) cost 20 times the spell's cost per charge. */
int far Calc_Item_Cost(int item_idx)
{
    int bit;
    int item_type;
    int base_costs[10] = { 100, 100, 100, 100, 300, 200, 50, 100, 100, 300 };
    register int i;
    register int cost;

    bit = item_type_bit;
    item_type = 0;
    while (bit > 1) {
        item_type++;
        bit = bit >> 1;
    }
    cost = base_costs[item_type];
    for (i = 0; i < 4; i++) {
        if (chosen_item_powers[i] > -1) {
            if (chosen_item_powers[i] == 0x41) {
                cost += spell_data[item_list[item_idx].spell].cost * item_list[item_idx].charges * 20;
            } else if (item_type == 6 && chosen_item_powers[i] < 0x21) {
                /* a Misc item's bonus costs double */
                cost += ((struct Item_Power_Record *)itempow_records)[chosen_item_powers[i]].cost * 2;
            } else {
                cost += ((struct Item_Power_Record *)itempow_records)[chosen_item_powers[i]].cost;
            }
        }
    }
    return cost;
}

/* Lists into known_embeddable_spells, counting them in g_C926, the spells the human wizard knows
   that may be embedded in an item as charges: those whose eligibility is neither 1 nor 5. */
void far List_Known_Embeddable_Spells(void)
{
    int realm_spell;
    int unused;   /* set, never read; its store is in the code */
    unsigned char spell;
    register int i;

    g_C926 = 0;
    for (i = 0; i < 0x5C; i++) {
        known_embeddable_spells[i] = 0;
    }
    for (i = 0; i < 6; i++) {   /* i: realm */
        for (realm_spell = 0; realm_spell < 40; realm_spell++) {
            unused = 0;
            spell = i * 40 + realm_spell + 1;
            if (wizard_records[0].spell_status[i][realm_spell] == 2
                && spell_data[spell].eligibility != 1 && spell_data[spell].eligibility != 5) {
                known_embeddable_spells[g_C926] = spell;
                g_C926++;
            }
        }
    }
}


void far FUN_8C1E5(void)
{
    int i;
    int k;
    int base;
    int x;
    register int row;
    register int y;

    Clear_Controls();
    Set_Font_Colors(1, item_text_colors);
    /* called with four arguments; MOM.H's prototype, which another file uses, has three */
    ((void (far *)(int, int, int, int))Set_Font)(1, 0xF, 4, 4);
    Set_Text_Background_Color(0x11);
    item_name_field = FUN_1D008(0x1E, 0xD, 0x76, message_buffer, 0x1A, 0, 0, 0, item_name_field_colors, "", -1);
    for (i = 0; i < 10; i++) {
        if ((1 << i) == item_type_bit) {
            item_type_buttons[i] = FUN_1DB79(i % 5 * 0x21 + 0x9C, i / 5 * 0xF + 3, "", chosen_item_type_pictures[i], "", -1);
        } else {
            item_type_buttons[i] = FUN_1DB79(i % 5 * 0x21 + 0x9C, i / 5 * 0xF + 3, "", item_type_pictures[i], "", -1);
        }
    }
    item_screen_done_button = FUN_1DB79(0x119, 0xB4, "", item_done_button_picture, "\x1B", -1);
    prev_item_picture_button = FUN_1DB79(4, 0x18, "", g_CA42, "", -1);
    next_item_picture_button = FUN_1DB79(0x11, 0x18, "", g_CA40, "", -1);
    for (row = 0; row < 3; row++) {
        base = 0;
        for (k = 0; k < row; k++) {
            base += power_column_lengths[k];
        }
        if (listed_item_powers[base] == -1 && row != 2) {
            y = 0x24;
        } else {
            y = 0x29;
        }
        x = row * 0x55 + 10;
        if (row == 2) {
            x += 0x11;
        }
        for (i = 0; i < power_column_lengths[row]; i++) {
            if (listed_item_powers[i + base] == -1) {
                item_power_fields[i + base] = -1000;
                y += 3;
                continue;
            }
            if (row != 2) {
                item_power_fields[i + base] = Add_Click_Area(x, y - 2, x + 0x4E, y + 7, "", -1);
            } else {
                item_power_fields[i + base] = Add_Click_Area(x, y - 2, x + 0x62, y + 7, "", -1);
            }
            y += 0xB;
        }
    }
}

int far FUN_8C445(int player, int full)
{
    int limit;
    int i;
    int group;
    int input;
    int done;
    int named;
    int toggled;
    int percent;
    int j;
    int count;
    char text[150];
    int levels[10][2] = { { 0, 9 }, { 9, 0xB }, { 0x14, 9 }, { 0x1D, 9 }, { 0x26, 9 },
                          { 0x6B, 9 }, { 0x48, 0x23 }, { 0x3E, 0xA }, { 0x2F, 8 }, { 0x37, 7 } };
    register int k;

    Far_Clear(&item_list[0x89], 0x32);
    if (full != 0) {
        limit = 10000;
    } else {
        limit = 200;
    }
    new_item_picture = 0;
    count = 0;
    item_type_bit = 1;
    named = 0;
    FUN_8B3D0();
    List_Available_Item_Powers(player, limit);
    Set_Redraw_Routine(FUN_8B5BD, 2);
    num_chosen_item_powers = 0;
    for (k = 0; k < 4; k++) {
        chosen_item_powers[k] = -2;
    }
    screen_transition = 3;
    done = 0;
    for (j = 0; j < 0x36; j++) {
        listed_power_chosen[j] = 0;
    }
    new_item_cost = Calc_Item_Cost(0x89);
    /* called with three arguments; MOM.H's prototype, which Make_New_Item_Name uses, has two */
    ((void (far *)(char *, char *, int))strcpy)(message_buffer, Make_New_Item_Name(0x89), 0);
    Store_New_Item(0x89);
    FUN_8C1E5();
again:
    while (done == 0) {
        input = FUN_1FC38();
        if (input == item_screen_done_button) {
            done = 1;
        }
        for (i = 0; i < power_column_lengths[0] + power_column_lengths[1] + power_column_lengths[2]; i++) {
            if (item_power_fields[i] != input) {
                continue;
            }
            if ((itempow_records + listed_item_powers[i] * 0x1E)[0x16] != 9) {
                group = (itempow_records + listed_item_powers[i] * 0x1E)[0x16];
                for (j = 0; (itempow_records + listed_item_powers[j] * 0x1E)[0x16] != group; j++) {
                }
                for (; (itempow_records + listed_item_powers[j] * 0x1E)[0x16] == group; j++) {
                    if (i == j) {
                        continue;
                    }
                    if (listed_power_chosen[j] > 0) {
                        num_chosen_item_powers--;
                        for (k = 0; k < 4; k++) {
                            if (chosen_item_powers[k] == listed_item_powers[j]) {
                                item_list[0x89].powers = item_list[0x89].powers
                                    ^ *(long *)(itempow_records + listed_item_powers[j] * 0x1E + 0x1A);
                                Near_Delete_Record(k, chosen_item_powers, 2, 4);
                                chosen_item_powers[3] = -2;
                            }
                        }
                    }
                    listed_power_chosen[j] = 0;
                }
            }
            for (k = 0; k < 4; k++) {
                if (chosen_item_powers[k] == listed_item_powers[i]) {
                    item_list[0x89].powers = item_list[0x89].powers
                        ^ *(long *)(itempow_records + listed_item_powers[i] * 0x1E + 0x1A);
                    Near_Delete_Record(k, chosen_item_powers, 2, 4);
                    chosen_item_powers[3] = -2;
                    num_chosen_item_powers--;
                    listed_power_chosen[i] = 1 - listed_power_chosen[i];
                    toggled = 1;
                }
            }
            if (num_chosen_item_powers == 4) {
                Clear_Controls();
                FUN_08C3F("message", 0, text, 0, 1, 0x96);
                FUN_CF636(text);
            } else if (toggled == 1) {
            } else if (listed_item_powers[i] == 0x41) {
                List_Known_Embeddable_Spells();
                j = (unsigned char)FUN_8D364();
                if (j > 0) {
                    item_list[0x89].spell = j;
                    item_spell_embedded = 1;
                    chosen_item_powers[num_chosen_item_powers] = listed_item_powers[i];
                    num_chosen_item_powers++;
                    listed_power_chosen[i] = 1 - listed_power_chosen[i];
                } else {
                    item_list[0x89].charges = 0;
                    item_list[0x89].spell = 0;
                    item_spell_embedded = 0;
                }
                Set_Redraw_Routine(FUN_8B5BD, 2);
            } else {
                chosen_item_powers[num_chosen_item_powers] = listed_item_powers[i];
                num_chosen_item_powers++;
                listed_power_chosen[i] = 1 - listed_power_chosen[i];
            }
            toggled = 0;
            new_item_cost = Calc_Item_Cost(0x89);
        }
        for (i = 0; i < 10; i++) {
            if (item_type_buttons[i] != input) {
                continue;
            }
            item_type_bit = 1 << i;
            j = item_type_bit;
            count = 0;
            while (j > 1) {
                count++;
                j = j >> 1;
            }
            new_item_picture = levels[count][0];
            item_list[0x89].picture = new_item_picture;
            List_Available_Item_Powers(player, limit);
            for (j = 0; j < power_column_lengths[0] + power_column_lengths[1] + power_column_lengths[2]; j++) {
                listed_power_chosen[j] = 0;
                for (k = 0; k < 4; k++) {
                    if (listed_item_powers[j] == chosen_item_powers[k]) {
                        chosen_item_powers[k] += 100;
                        listed_power_chosen[j] = 1;
                    }
                }
            }
            for (k = 0; k < 4; k++) {
                if (chosen_item_powers[k] < 100) {
                    if (chosen_item_powers[k] > -1) {
                        if (chosen_item_powers[k] == 0x41) {
                            item_list[0x89].charges = 0;
                            item_list[0x89].spell = 0;
                        }
                        item_list[0x89].powers = item_list[0x89].powers
                            ^ *(long *)(itempow_records + chosen_item_powers[k] * 0x1E + 0x1A);
                        Near_Delete_Record(k, chosen_item_powers, 2, 4);
                        k--;
                        chosen_item_powers[3] = -2;
                        num_chosen_item_powers--;
                    }
                } else {
                    chosen_item_powers[k] -= 100;
                }
            }
            new_item_cost = Calc_Item_Cost(0x89);
            break;
        }
        if (input == item_name_field) {
            named = 1;
        }
        if (input == prev_item_picture_button) {
            new_item_picture--;
            if (levels[count][0] > new_item_picture) {
                new_item_picture = new_item_picture + levels[count][1];
            }
        }
        if (input == next_item_picture_button) {
            new_item_picture++;
            if (levels[count][0] + levels[count][1] == new_item_picture) {
                new_item_picture = levels[count][0];
            }
        }
        FUN_8C1E5();
        Store_New_Item(0x89);
        if (named == 0) {
            ((void (far *)(char *, char *, int))strcpy)(message_buffer, Make_New_Item_Name(0x89), 0);
        }
        if (done == 0) {
            Set_Draw_To_Back_Page();
            FUN_8B5BD();
            FUN_1FCFF();
            FUN_06DC3();
            screen_transition = 0;
        }
    }
    percent = Spell_Cost_Reduction(0, 0xCF);
    new_item_cost -= (long)new_item_cost * percent / 100;
    if (num_chosen_item_powers == 0) {
        FUN_08C3F("message", 0, text, 1, 1, 0x96);
        done = FUN_CF300(text);
        new_item_cost = 0;
        if (done == 0) {
            goto again;
        }
    }
    Clear_Controls();
    return new_item_cost;
}
/* Writes the item being made into item_list[item_idx]: its name from message_buffer, picture, type
   and slot, cost, the bonuses and other chosen item powers; its embedded spell and charges are kept. */
void far Store_New_Item(register int item_idx)
{
    int item_type;
    int spell;
    int charges;
    int i;

    spell = item_list[item_idx].spell;
    charges = item_list[item_idx].charges;
    Far_Clear(&item_list[item_idx], sizeof(struct Item_Record));
    Far_String_Copy(&item_list[item_idx], message_buffer, 0);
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
    case 0:
    case 1:
    case 2:
        item_list[item_idx].slot = 1;
        break;
    case 3:
        item_list[item_idx].slot = 2;
        break;
    case 4:
    case 5:
        item_list[item_idx].slot = 4;
        break;
    case 6:
        item_list[item_idx].slot = 6;
        break;
    case 7:
    case 8:
    case 9:
        item_list[item_idx].slot = 5;
        break;
    }
    for (i = 0; i < 4; i++) {
        if (chosen_item_powers[i] > -1) {
            if (chosen_item_powers[i] < 6) {
                item_list[item_idx].attack = chosen_item_powers[i] + 1;
            } else if (chosen_item_powers[i] < 12) {
                item_list[item_idx].defense = chosen_item_powers[i] - 5;
            } else if (chosen_item_powers[i] < 15) {
                item_list[item_idx].to_hit = chosen_item_powers[i] - 11;
            } else if (chosen_item_powers[i] < 19) {
                item_list[item_idx].movement = (chosen_item_powers[i] - 14) * 2;   /* in half moves */
            } else if (chosen_item_powers[i] < 25) {
                item_list[item_idx].resistance = chosen_item_powers[i] - 18;
            } else if (chosen_item_powers[i] < 29) {
                item_list[item_idx].spell_skill = (chosen_item_powers[i] - 24) * 5;
            } else if (chosen_item_powers[i] < 33) {
                item_list[item_idx].spell_save = chosen_item_powers[i] - 28;
            } else {
                item_list[item_idx].powers = item_list[item_idx].powers
                    | ((struct Item_Power_Record *)itempow_records)[chosen_item_powers[i]].power_bit;
            }
        }
    }
    /* Chain Mail gives +1 Defense, Plate Mail +2 */
    if (item_type == 8) {
        item_list[item_idx].defense += 1;
    }
    if (item_type == 9) {
        item_list[item_idx].defense += 2;
    }
}

/* Lists into listed_item_powers, by column, the item powers the item type (item_type_bit) allows that
   cost at most limit mana: the bonuses (powers below 0x21) in columns 0 and 1, a -1 gap between
   groups and a new column past 16 rows; then in column 2 the other powers whose spell books the
   player has. Returns the number of entries, gaps included. */
int far List_Available_Item_Powers(int player, int limit)
{
    int prev_group;
    int last_gap;   /* entry number of the last gap */
    register int column;
    register int num_listed;
    register int power;

    num_listed = 0;
    last_gap = 0;
    column = 0;
    for (power = 0; power < 3; power++) {
        power_column_lengths[power] = 0;
    }
    for (power = 0; power < 0x21; power++) {
        if ((((struct Item_Power_Record *)itempow_records)[power].item_types & item_type_bit) > 0
            && ((struct Item_Power_Record *)itempow_records)[power].cost <= limit) {
            if (num_listed != 0 && ((struct Item_Power_Record *)itempow_records)[power].group != prev_group) {
                listed_item_powers[num_listed] = -1;
                last_gap = num_listed;
                power_column_lengths[column] = power_column_lengths[column] + 1;
                num_listed++;
            }
            prev_group = ((struct Item_Power_Record *)itempow_records)[power].group;
            power_column_lengths[column] = power_column_lengths[column] + 1;
            /* a gap that would start a column is dropped */
            if (power_column_lengths[column] > 0x11 && listed_item_powers[num_listed - 1] == -1) {
                num_listed--;
                power_column_lengths[column] = power_column_lengths[column] - 1;
            }
            /* past 16 rows, the group after the last gap moves to the next column */
            if (power_column_lengths[column] > 0x10) {
                power_column_lengths[column + 1] = power_column_lengths[column] - last_gap;
                power_column_lengths[column] = last_gap;
                column++;
            }
            listed_item_powers[num_listed] = power;
            num_listed++;
        }
    }
    column = 2;
    for (power = 0x21; power < 0x42; power++) {
        if ((((struct Item_Power_Record *)itempow_records)[power].item_types & item_type_bit) > 0
            && wizard_records[player].spell_books[((struct Item_Power_Record *)itempow_records)[power].f_17]
                >= ((struct Item_Power_Record *)itempow_records)[power].spell_books
            && ((struct Item_Power_Record *)itempow_records)[power].cost <= limit) {
            listed_item_powers[num_listed] = power;
            power_column_lengths[column] = power_column_lengths[column] + 1;
            num_listed++;
        }
    }
    return num_listed;
}

void far FUN_8D0D2(void)
{
    int top;
    int col;
    int row;
    char colors[5];
    char colors_sel[5];
    register int i;
    register int left;

    left = 0x1C;
    top = 0xC;
    FUN_8B5BD();
    FUN_13D92(item_done_button_picture);
    FUN_13913(0x119, 0xB4, item_done_button_picture);
    FUN_13913(left, top, spell_book_picture);
    colors[0] = 0x13;
    colors[1] = 0xB1;
    colors[2] = 0xB2;
    colors[3] = 0xB3;
    colors[4] = 0xB3;
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(0x13);
    Set_Font_Colors(4, colors);
    /* called with two arguments; MOM.H's prototype, which another file uses, has four */
    ((void (far *)(int, int))Set_Font_Style_Outline)(4, 0xF);
    FUN_08C3F("message", 0, message_buffer, 2, 1, 0x96);
    Draw_String_Centered(0xA0, 2, message_buffer);
    for (i = 1; i < 5; i++) {
        colors[i] = 0x27;
    }
    for (i = 1; i < 5; i++) {
        colors_sel[i] = 0xA6;
    }
    if (first_shown_spell_entry > 0) {
        FUN_13913(left + 0xD, top + 4, spell_book_left_arrow_picture);
    }
    if (first_shown_spell_entry + 0x1C < g_C926) {
        FUN_13913(left + 0x102, top + 4, spell_book_right_arrow_picture);
    }
    for (i = 0; i < 0x1C && i + first_shown_spell_entry < g_C926; i++) {
        if (chosen_spell_list_entry == i) {
            Set_Text_Shadow_Color(0xBA);
            Set_Font_Colors(3, colors_sel);
        } else {
            Set_Text_Shadow_Color(0xC0);
            Set_Font_Colors(3, colors);
        }
        /* called with two arguments; MOM.H's prototype, which FUN_8B5BD uses, has four */
        ((void (far *)(int, int))Set_Font_Style_Shadow_Down)(3, 0xF);
        Draw_Far_String(left + i / 14 * 0x82 + 0x1E, top + i % 14 * 10 + 7,
                  &spell_data[(unsigned char)known_embeddable_spells[i + first_shown_spell_entry]]);
    }
    if (chosen_spell_list_entry < 0) {
        return;
    }
    if (chosen_spell_list_entry > 0xD) {
        row = chosen_spell_list_entry - 0xD;
        col = 1;
    } else {
        row = chosen_spell_list_entry;
        col = 0;
    }
    if (row > 0xB) {
        row = 0xB;
    }
    if (chosen_spell_list_entry == 0) {
        row = 1;
    }
    FUN_13913(left + 0x9B - col * 0x8C, top + row * 10 - 4, charges_label_picture);
    Set_Text_Shadow_Color(0xC0);
    Set_Font_Colors(3, colors);
    ((void (far *)(int, int))Set_Font_Style_Shadow_Down)(3, 0xF);
    Draw_String_Centered(left + 0xCC - col * 0x8C, top + row * 10 + 1, "Charges");
}

char far FUN_8D364(void)
{
    int result;
    int input;
    int ok;
    int k;
    int left;
    int top;
    int up;
    int down;
    int ctrls[0x1C];
    char saved[30];
    register int i;
    register int done;

    strcpy(saved, message_buffer);
    left = 0x1C;
    top = 0xC;
    FUN_138DC(spell_book_picture);
    Build_Shade_Remap_Table();
    chosen_spell_list_entry = -1;
    Clear_Controls();
    first_shown_spell_entry = 0;
    Set_Redraw_Routine(FUN_8D0D2, 2);
    ok = Add_Click_Area(0xBB, 0xA8, 0xCD, 0xC7, (char *)-1, -1);
    up = Add_Click_Area(left + 0x103, top + 2, left + 0x110, top + 0xF, "F", -1);
    down = Add_Click_Area(left + 0xD, top + 2, left + 0x1A, top + 0xE, "B", -1);
    ((void (far *)(int, int))Set_Font_Style_Shadow_Down)(3, 0xF);
    for (i = 0; i < 0x1C; i++) {
        ctrls[i] = Add_Click_Area(left + i / 14 * 0x82 + 0x1C, top + i % 14 * 10 + 7,
                             left + i / 14 * 0x82 + 0x85, top + i % 14 * 10 + 0x10, "", -1);
    }
    done = 0;
    while (done == 0) {
        input = FUN_1FC38();
        if (input == ok) {
            result = 0;
            done = 1;
        }
        if (input == up && first_shown_spell_entry + 0x1C < g_C926) {
            first_shown_spell_entry += 0x1C;
        }
        if (input == down && first_shown_spell_entry > 0) {
            first_shown_spell_entry -= 0x1C;
        }
        for (i = 0; i < 0x1C; i++) {
            if (ctrls[i] == input && (unsigned char)known_embeddable_spells[i + first_shown_spell_entry] > 0) {
                result = (unsigned char)known_embeddable_spells[i + first_shown_spell_entry];
                chosen_spell_list_entry = i;
                item_list[0x89].charges = 0;
                Clear_Controls();
                if (i > 0xD) {
                    done = 1;
                    i = i - 0xE;
                    if (i > 10) {
                        i = 10;
                    }
                } else {
                    done = 0;
                    if (i > 0xB) {
                        i = 0xB;
                    }
                }
                for (k = 0; k < 4; k++) {
                    ctrls[k] = FUN_1DB79(left + 0x9E - done * 0x8C + k * 0x17,
                                         top + done * 10 + i * 10 + 0xB, "", charges_choice_pictures[k], "", -1);
                }
                i = g_C926;
                while (item_list[0x89].charges == 0) {
                    input = FUN_1FC38();
                    for (k = 0; k < 4; k++) {
                        if (ctrls[k] == input) {
                            item_list[0x89].charges = k + 1;
                        }
                    }
                    if (item_list[0x89].charges == 0) {
                        Set_Draw_To_Back_Page();
                        FUN_8D0D2();
                        FUN_06DC3();
                    }
                }
                done = 1;
                break;
            }
        }
        if (done == 0) {
            Set_Draw_To_Back_Page();
            FUN_8D0D2();
            FUN_06DC3();
        }
    }
    strcpy(message_buffer, saved);
    return result;
}

int far FUN_8D69B(int n)
{
    struct Item_Data record;
    int result;

    if (n != -1) {
        premade_items_used[n] = 1;
        FUN_08C3F("Itemdata", 0, (char *)&record, n, 1, 0x38);
        record.movement *= 2;
        Far_Copy(&item_list[0x88], (void far *)&record, 0x32);
    }
    result = Add_New_Item(0x88);
    return result;
}

/* Copies item item_idx (one of the scratch records past 131) into the first unused item_list record
   of 0-131; returns the new item's index, or -1 if none is free. */
int far Add_New_Item(int item_idx)
{
    register int i;
    register int new_item;

    new_item = -1;
    for (i = 0; i < 132; i++) {
        if (item_list[i].cost <= 0) {
            Far_Copy(&item_list[i], &item_list[item_idx], sizeof(struct Item_Record));
            new_item = i;
            break;
        }
    }
    return new_item;
}

void far FUN_8D76F(int mode, int budget)
{
    int kind;
    int maxcost;
    int pick;
    int more;
    int maxcount;
    int tries;
    int ranges[10][2] = { { 0, 9 }, { 9, 0xB }, { 0x14, 9 }, { 0x1D, 9 }, { 0x26, 9 },
                          { 0x6B, 9 }, { 0x48, 0x23 }, { 0x3E, 0xA }, { 0x2F, 8 }, { 0x37, 7 } };
    register int i;
    register int count;

    count = 0;
    new_item_cost = 0;
    for (i = 0; i < 4; i++) {
        chosen_item_powers[i] = -2;
    }
    if (budget == 0) {
        budget = FUN_0FFA8(10) * 100 + 700;
    }
    if (mode == 1) {
        maxcost = 200;
        maxcount = 2;
    } else {
        maxcost = 20000;
        if (kind < 2 || kind == 4 || kind == 5) {
            maxcount = 4;
        } else {
            maxcount = 3;
        }
    }
    kind = FUN_0FFA8(10) - 1;
    item_type_bit = 1 << kind;
    new_item_picture = ranges[kind][0] + FUN_0FFA8(ranges[kind][1]) - 1;
    item_list[0x88].spell = 0;
    item_list[0x88].charges = 0;
    item_list[0x88].type = kind;
    item_list[0x88].picture = new_item_picture;
    itempow_records = FUN_07AD2(0x7DA);
    FUN_08C3F("ITEMPOW", 0, itempow_records, 0, 0x43, 0x1E);
    more = 1;
    tries = 0;
    while (more) {
        tries++;
        pick = FUN_0FFA8(0x21) - 1;
        if ((*(int *)(itempow_records + pick * 0x1E + 0x12) & item_type_bit) > 0
            && *(int *)(itempow_records + pick * 0x1E + 0x14) <= maxcost) {
            for (i = 0; i < count; i++) {
                if ((itempow_records + pick * 0x1E)[0x16] == (itempow_records + chosen_item_powers[i] * 0x1E)[0x16]) {
                    pick = -1;
                    break;
                }
            }
            if (pick >= 0) {
                chosen_item_powers[count] = pick;
                new_item_cost = Calc_Item_Cost(0x88);
                strcpy(message_buffer, Make_New_Item_Name(0x88));
                Store_New_Item(0x88);
                count++;
            }
        }
        if (count > 0) {
            if (count == maxcount) {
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

int far FUN_8D987(int mode, int *limits, int budget)
{
    struct Item_Data record;
    int tries;
    register int pick;
    register int i;

    pick = -1;
    tries = 0;
    while (pick == -1 && tries < 50) {
        tries++;
        pick = FUN_0FFA8(0xFA) - 1;
        FUN_08C3F("Itemdata", 0, (char *)&record, pick, 1, 0x38);
        if (premade_items_used[pick] == 1) {
            pick = -1;
        }
        for (i = 0; i < 5; i++) {
            if (record.required_spell_books[i] > limits[i]) {
                pick = -1;
            }
        }
        if (mode == 1 && record.artifact > 0) {
            pick = -1;
        }
        if (mode == 2 && record.artifact == 0) {
            pick = -1;
        }
        if ((record.cost > budget || budget / 2 > record.cost)
            && budget != 0) {
            pick = -1;
        }
    }
    if (pick == -1) {
        FUN_8D76F(mode, budget);
    }
    pick = FUN_8D69B(pick);
    return pick;
}


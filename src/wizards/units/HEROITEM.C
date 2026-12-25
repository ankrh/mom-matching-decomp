/*
 * The hero item screen: moving magic items among the heroes, the vault and the anvil that breaks
 * them for mana, and placing new ones.
 */
#include "GLOBALS.H"
int hero_items_picture_buf;
int pending_items[MAX_PENDING_ITEMS];      /* item_list indexes */
int has_pending_items;         /* 1 while queued items are left to place */
int next_pending_item;
int pending_item;         /* item_list index, -1 none */
int num_pending_items;
int *hero_portrait_fields;        /* 6, one per hero */
int *hero_item_slot_fields[6];     /* 3 per hero, one per item slot */
int *vault_item_fields;        /* 4, one per vault item */
int full_screen_field;
int unused_hero_items_window_field;
int hero_items_ok_button;
int hero_items_alchemy_button;
int hero_items_y;
int hero_items_x;
int destroy_item_field;
int held_item_source;         /* hero 0-5 or an ITEM_AT_ constant, -1 none */
int held_item;         /* item_list index, -1 none */

/* Runs the hero item screen: moving items among the heroes' slots and the vault (left-click), viewing
   items and heroes (right-click), destroying the held item, Alchemy, and placing any pending new items.
   Changed in CP 1.60 (W292FEAT, W349FIX): the vault has eight slots instead of four. */
void far Run_Hero_Items_Screen(void)
{
    int done, input, unused_hovered, x, y, esc_hotkey, unused_popup_space;
    int x1, y1, x2, y2;
    int i, j;

    Hero_Items_Allocate_And_Load();
    hero_items_x = 17;
    hero_items_y = 2;
    held_item = -1;
    held_item_source = -1;
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Load_Picture_Base_Palette(hero_items_background_picture);
    Apply_Palette();
    Save_Back_Page_To_Page_2();
    Clear_Help_Regions();
    Set_Redraw_Routine(Hero_Items_Redraw, 1);
    Set_Hero_Items_Help();
    done = 0;
    while (done == 0) {
        if (has_pending_items == 1 && held_item == -1) {
            pending_item = pending_items[next_pending_item];
            next_pending_item++;
            if (next_pending_item == num_pending_items) has_pending_items = 0;
            Hero_Items_Redraw();
            Show_Pending_Item_Popup();
            held_item = pending_item;
            held_item_source = ITEM_AT_VAULT;
            if (found_items_at_square == 1) held_item_source = ITEM_AT_FOUND_PLACE;
            Set_Redraw_Routine(Hero_Items_Redraw, 1);
            Hero_Items_Allocate_And_Load();
            continue;
        }
        Mark_Time();
        Clear_Controls();
        Hero_Items_Add_Controls();
        esc_hotkey = Add_Hotkey(HOTKEY_ESC);
        input = Get_Input();   /* a control, negated for a right-click */
        unused_hovered = Get_Hovered_Control();
        /* the screen is left only with no item held */
        if ((input == hero_items_ok_button && held_item == -1) || (input == full_screen_field && held_item == -1) ||
            (input == esc_hotkey && held_item == -1)) {
            Play_Click_Sound();
            done = 1;
        }
        if (input == hero_items_alchemy_button) {
            Play_Click_Sound();
            Run_Alchemy_Panel(hero_items_x + 63, hero_items_y + 58);
            Set_Redraw_Routine(Hero_Items_Redraw, 1);
            Hero_Items_Allocate_And_Load();
            Clear_Help_Regions();
            Set_Hero_Items_Help();
            screen_transition = TRANSITION_DISSOLVE;
        }
        /* right-click on a portrait: the hero's unit view */
        for (i = 0; i < MAX_HIRED_HEROES; i++) {
            if (held_item == -1 && -hero_portrait_fields[i] == input) {
                Play_Click_Sound_2();
                Clear_Help_Regions();
                Hero_Items_Hero_Rect(i, &x1, &y1, &x2, &y2);
                j = wizard_records[human_player].heroes[i].unit_idx;   /* the hero's unit */
                Show_Overland_Unit_View(j, x1, y1, x2, y2);
                if (held_item != -1) Set_Mouse_Regions(1, &standard_mouse_regions[1]);
                Set_Redraw_Routine(Hero_Items_Redraw, 1);
                Hero_Items_Allocate_And_Load();
                Clear_Help_Regions();
                Set_Hero_Items_Help();
            }
        }
        /* right-click on an item: its item view */
        for (i = 0; i < MAX_HIRED_HEROES; i++) {
            for (j = 0; j < NUM_HERO_ITEMS; j++) {
                if (-hero_item_slot_fields[i][j] == input && wizard_records[human_player].heroes[i].items[j] > -1) {
                    Clear_Help_Regions();
                    Play_Click_Sound_2();
                    x = hero_items_x + i % 2 * 136 + j * 29 + 54;
                    y = hero_items_y + i / 2 * 47 + 28;
                    if (held_item != -1) Set_Mouse_Regions(1, standard_mouse_regions);
                    /* restarts screen_space for the popup's pictures */
                    unused_popup_space = Allocate_First_Space_Block(screen_space, 1);
                    Show_Item_Popup(wizard_records[PLAYER_HUMAN].heroes[i].items[j], x + 8, y + 8);
                    if (held_item != -1) Set_Mouse_Regions(1, &standard_mouse_regions[1]);
                    Set_Redraw_Routine(Hero_Items_Redraw, 1);
                    Hero_Items_Allocate_And_Load();
                    Clear_Help_Regions();
                    Set_Hero_Items_Help();
                    break;
                }
            }
        }
        for (i = 0; i < NUM_VAULT_ITEMS; i++) {
            if (-vault_item_fields[i] == input && wizard_records[human_player].vault_items[i] > -1) {
                Play_Click_Sound_2();
                Clear_Help_Regions();
                if (held_item != -1) Set_Mouse_Regions(1, standard_mouse_regions);
                /* restarts screen_space for the popup's pictures */
                unused_popup_space = Allocate_First_Space_Block(screen_space, 1);
                Show_Item_Popup(wizard_records[PLAYER_HUMAN].vault_items[i], hero_items_x + i * 21 + 59,
                    hero_items_y + 179);
                if (held_item != -1) Set_Mouse_Regions(1, &standard_mouse_regions[1]);
                Set_Redraw_Routine(Hero_Items_Redraw, 1);
                Hero_Items_Allocate_And_Load();
                Clear_Help_Regions();
                Set_Hero_Items_Help();
                break;
            }
        }
        /* left-click on a slot: take, place or swap the held item */
        for (i = 0; i < MAX_HIRED_HEROES; i++) {
            for (j = 0; j < NUM_HERO_ITEMS; j++) {
                if (hero_item_slot_fields[i][j] == input) {
                    Play_Click_Sound();
                    Clear_Help_Regions();
                    Hero_Items_Click_Item_Slot(i, j);
                    Set_Redraw_Routine(Hero_Items_Redraw, 1);
                    Clear_Help_Regions();
                    Set_Hero_Items_Help();
                    break;
                }
            }
        }
        for (i = 0; i < NUM_VAULT_ITEMS; i++) {
            if (vault_item_fields[i] == input) {
                Play_Click_Sound();
                Clear_Help_Regions();
                Hero_Items_Click_Item_Slot(ITEM_AT_VAULT, i);
                Set_Redraw_Routine(Hero_Items_Redraw, 1);
                Clear_Help_Regions();
                Set_Hero_Items_Help();
                break;
            }
        }
        if (input == destroy_item_field && held_item > -1) {
            Disable_Redraw_Routine();
            Play_Click_Sound();
            Clear_Help_Regions();
            Hero_Items_Destroy_Held_Item();
            Clear_Help_Regions();
            Set_Hero_Items_Help();
            Set_Redraw_Routine(Hero_Items_Redraw, 1);
        }
        if (done == 0) {
            Hero_Items_Redraw();
            Show_Back_Page();
            if (held_item == -1) Wait_Ticks_After_Mark(1);
        }
    }
    Clear_Controls();
    Clear_Help_Regions();
    Disable_Redraw_Routine();
    cur_screen = SCREEN_ARMY_LIST;
    screen_transition = TRANSITION_DISSOLVE;
}

/* The hero item screen's redraw routine (Set_Redraw_Routine): draws the screen by Hero_Items_Draw. */
void far Hero_Items_Redraw(void)
{
    Hero_Items_Draw();
}

/* Draws the hero item screen: each hero's portrait, name and item slots, with "Same Location" or
   "Item Teleport" while an item is held, the vault, gold and mana, the buttons and the held item.
   Changed in CP 1.60 (W292FEAT, W349FIX): it draws the vault's eight slots instead of four. */
void far Hero_Items_Draw(void)
{
    int x, y, x1, y1, x2, y2;
    struct Wizard_Hero *hero;
    char font_colors[6];
    int unused_unit_type;
    int i, j;

    Set_Mouse_Regions(1, held_item > -1 ? &standard_mouse_regions[1] : standard_mouse_regions);
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    Draw_Picture(hero_items_x, hero_items_y, hero_items_background_picture);
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        hero = &wizard_records[human_player].heroes[i];
        if (hero->unit_idx > -1) {
            unused_unit_type = unit_list[hero->unit_idx].unit_type;
            Hero_Items_Hero_Rect(i, &x1, &y1, &x2, &y2);
            Draw_Picture(x1, y1, hero_items_row_picture);
            Draw_Picture(x1 + 1, y1 + 1, hero_portrait_pictures[i]);
            font_colors[0] = 0xE1; font_colors[1] = 0xB3;
            Set_Font_Colors(1, font_colors);
            Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
            Set_Text_Shadow_Color(0);
            Draw_String(x1 + 37, y1, hero->name);
            for (j = 0; j < NUM_HERO_ITEMS; j++) {
                if (hero->items[j] > -1) {
                    Draw_Glowing_Item(hero->items[j], hero_items_picture_buf);
                    Draw_Bitmap(x1 + j * 29 + 40, y1 + 15, hero_items_picture_buf);
                } else {
                    Draw_Picture(x1 + j * 29 + 41, y1 + 17, item_slot_pictures[hero->item_slots[j] - 1]);
                    help_regions[5 + i * 3 + j].help_entry = hero->item_slots[j] + HELP_ON_FIRST_ITEM_SLOT -
                        ITEM_SLOT_SWORD;
                }
            }
            if (held_item_source > -1) {
                if (Same_Location_As_Item_Source(held_item_source, i) == 1) {
                    font_colors[0] = 0xE1; font_colors[1] = 0x9D;
                    Set_Font_Colors(1, font_colors);
                    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
                    Set_Text_Shadow_Color(0);
                    Draw_String(x1 + 37, y1 + 7, "Same Location");
                } else {
                    Set_Font_Style_Shadow_Down(1, 2, 0, 0);
                    Set_Text_Background_Color(0xE1);
                    Draw_String(x1 + 37, y1 + 7, "Item Teleport");
                }
            }
        }
    }
    for (i = 0; i < NUM_VAULT_ITEMS; i++) {
        if (wizard_records[human_player].vault_items[i] > -1) {
            x = hero_items_x + i * 21 + 52;
            y = hero_items_y + 170;
            Draw_Glowing_Item(wizard_records[human_player].vault_items[i], hero_items_picture_buf);
            Draw_Bitmap(x, y, hero_items_picture_buf);
        }
    }
    if (wizard_records[human_player].gold > 19999 || wizard_records[human_player].mana > 19999)
        Set_Font_Style_Shadow_Down(0, 0, 0, 0);
    else Set_Font_Style_Shadow_Down(1, 0, 0, 0);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(0xE1);
    Draw_Number_Right(hero_items_x + 166, hero_items_y + 164, wizard_records[PLAYER_HUMAN].gold);
    Draw_Number_Right(hero_items_x + 200, hero_items_y + 164, wizard_records[PLAYER_HUMAN].mana);
    Set_Font_Style_Shadow_Down(0, 0, 0, 0);
    Set_Text_Shadow_Color(0);
    Draw_String(hero_items_x + 169, hero_items_y + 164, "GP");
    Draw_String(hero_items_x + 203, hero_items_y + 164, "MP");
    Set_Picture_Frame(hero_alchemy_button_picture, 0);
    Draw_Picture(hero_items_x + 219, hero_items_y + 155, hero_alchemy_button_picture);
    Set_Picture_Frame(hero_items_ok_button_picture, 0);
    Draw_Picture(hero_items_x + 219, hero_items_y + 175, hero_items_ok_button_picture);
    if (held_item > -1) {
        x = Get_Pointer_X() - 5;
        y = Get_Pointer_Y() - 5;
        Hero_Items_Draw_Held_Item(x, y, held_item);
    }
    Advance_Item_Glow();
}

/* Allocates the hero item screen's buffers and control tables anew and loads its pictures: the
   background, hero row, Alchemy and OK buttons (ARMYLIST 5-8) and the living heroes' portraits.
   Changed in CP 1.60 (W292FEAT): it sets up the vault's eight slots instead of four. */
void far Hero_Items_Allocate_And_Load(void)
{
    int i, hero_unit;

    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    vault_item_fields = Near_Allocate_Next(NUM_VAULT_ITEMS * sizeof(int));
    for (i = 0; i < MAX_HIRED_HEROES; i++)
        hero_item_slot_fields[i] = Near_Allocate_Next(NUM_HERO_ITEMS * sizeof(int));
    hero_portrait_fields = Near_Allocate_Next(MAX_HIRED_HEROES * sizeof(int));
    hero_items_picture_buf = Allocate_First_Space_Block(screen_space, 30);
    hero_items_background_picture = Append_LBX_Entry_To_Space("ARMYLIST", 5, screen_space);
    hero_items_row_picture = Append_LBX_Entry_To_Space("ARMYLIST", 6, screen_space);
    hero_alchemy_button_picture = Append_LBX_Entry_To_Space("ARMYLIST", 7, screen_space);
    hero_items_ok_button_picture = Append_LBX_Entry_To_Space("ARMYLIST", 8, screen_space);
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        hero_unit = wizard_records[human_player].heroes[i].unit_idx;
        if (hero_unit > -1 && unit_list[hero_unit].owner != PLAYER_NONE)
            hero_portrait_pictures[i] = Append_LBX_Entry_To_Space("PORTRAIT",
                unit_types[unit_list[hero_unit].unit_type].building_1_or_portrait, screen_space);
    }
}

/* Returns 1 if moving the held item from source to destination (hero 0-5, 6 the vault, 7 the
   square it was found on) needs no Item Teleport: the vault, or a hero on the same square. */
int far Same_Location_As_Item_Source(int source, int destination)
{
    int same;

    if (destination == ITEM_AT_VAULT) return 1;
    if (source == ITEM_AT_VAULT) {
        if (unit_list[wizard_records[PLAYER_HUMAN].heroes[destination].unit_idx].x == wizard_fortresses->x &&
            unit_list[wizard_records[PLAYER_HUMAN].heroes[destination].unit_idx].y == wizard_fortresses->y &&
            unit_list[wizard_records[PLAYER_HUMAN].heroes[destination].unit_idx].plane == wizard_fortresses->plane)
            return 1;
        else return 0;
    }
    if (source == ITEM_AT_FOUND_PLACE) {
        if (unit_list[wizard_records[PLAYER_HUMAN].heroes[destination].unit_idx].x == found_items_x &&
            unit_list[wizard_records[PLAYER_HUMAN].heroes[destination].unit_idx].y == found_items_y &&
            unit_list[wizard_records[PLAYER_HUMAN].heroes[destination].unit_idx].plane == found_items_plane)
            return 1;
        else return 0;
    }
    if (unit_list[wizard_records[PLAYER_HUMAN].heroes[source].unit_idx].x ==
        unit_list[wizard_records[PLAYER_HUMAN].heroes[destination].unit_idx].x &&
        unit_list[wizard_records[PLAYER_HUMAN].heroes[source].unit_idx].y ==
        unit_list[wizard_records[PLAYER_HUMAN].heroes[destination].unit_idx].y &&
        unit_list[wizard_records[PLAYER_HUMAN].heroes[source].unit_idx].plane ==
        unit_list[wizard_records[PLAYER_HUMAN].heroes[destination].unit_idx].plane)
        same = 1;
    else
        same = 0;
    return same;
}

/* Draws the held item (an item_list index) glowing at (x, y) with its name centered below, clipped
   to the screen, since at the mouse pointer it may run off its edge. */
void far Hero_Items_Draw_Held_Item(int x, int y, int item)
{
    Draw_Glowing_Item(item, hero_items_picture_buf);
    Draw_Bitmap_Clipped(x, y, hero_items_picture_buf);
    Far_String_Copy(text_buf, 0, item_list[item].name);
    Draw_Clipped_String_Centered(x + 12, y + 19, text_buf);
}

/* Asks whether to destroy the held item, shown over the destroy-item area, for half its cost in mana
   crystals, and if so destroys it (frees its item_list record) and adds the mana. */
void far Hero_Items_Destroy_Held_Item(void)
{
    int item, x, y;
    int mana;

    Clear_Controls();
    Set_Mouse_Regions(1, standard_mouse_regions);
    item = held_item;   /* the screen is drawn without it at the pointer */
    held_item = -1;
    Hero_Items_Redraw();
    held_item = item;
    x = hero_items_x + 18;
    y = hero_items_y + 160;
    Hero_Items_Draw_Held_Item(x, y, held_item);
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    mana = item_list[held_item].cost / 2;
    strcpy(text_buf, "Do you want to destroy your \002");
    Far_String_Copy(text_part_buf, 0, item_list[held_item].name);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, "\001 and gain ");
    itoa(mana, text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, " mana crystals?");
    Set_Mouse_Regions(1, standard_mouse_regions);
    if (Show_Confirm_Box(text_buf) == 1) {
        Add_Mana(human_player, mana);
        item_list[held_item].cost = -1;   /* the record is free */
        held_item_source = -1;
        held_item = -1;
        Set_Mouse_Regions(1, standard_mouse_regions);
    } else Set_Mouse_Regions(1, &standard_mouse_regions[1]);
}

/* A left-click on a slot of hero (0-5; 6 the vault): picks up its item, or puts down or swaps the held
   one if the slot takes it; never so the hero drowns, and an Item Teleport costs 20 mana crystals.
   Changed in CP 1.60 (W292FEAT, W354FIX): an item can be put into or taken from any of the vault's
   eight slots instead of four. */
void far Hero_Items_Click_Item_Slot(int hero, int slot)
{
    int allowed;   /* the item fits the slot, then also the move goes ahead */
    int *items;    /* the hero's items or the vault's */
    int removable;

    if (hero == ITEM_AT_VAULT) items = wizard_records[human_player].vault_items;
    else items = wizard_records[human_player].heroes[hero].items;
    if (held_item == -1) {
        if (items[slot] > -1) {
            removable = 1;
            if (hero != ITEM_AT_VAULT && Can_Remove_Item_Without_Drowning(hero, items[slot]) == 0) removable = 0;
            if (removable == 1) {
                held_item_source = hero;
                held_item = items[slot];
                items[slot] = -1;
                Set_Mouse_Regions(1, &standard_mouse_regions[1]);
            }
        }
    } else {
        /* A slot takes items of its own type; a sword or stave slot (3) swords and staves, a bow slot
           (2) bows and swords. For the vault the tests read heroes[6], past the heroes into the
           record's other fields; harmless, since any item goes into the vault. */
        allowed = 0;
        if (items[slot] < 0) {
            if (wizard_records[human_player].heroes[hero].item_slots[slot] == ITEM_SLOT_SWORD_OR_STAVE &&
                (item_list[held_item].slot == ITEM_SLOT_SWORD || item_list[held_item].slot == ITEM_SLOT_STAVE))
                allowed = 1;
            if (wizard_records[PLAYER_HUMAN].heroes[hero].item_slots[slot] == ITEM_SLOT_BOW &&
                (item_list[held_item].slot == ITEM_SLOT_SWORD || item_list[held_item].slot == ITEM_SLOT_BOW))
                allowed = 1;
            if (item_list[held_item].slot == wizard_records[PLAYER_HUMAN].heroes[hero].item_slots[slot])
                allowed = 1;
            if (hero == ITEM_AT_VAULT) allowed = 1;
        } else {
            /* a swap: the held item fits where an item of its own slot type is */
            if (hero == ITEM_AT_VAULT) allowed = 1;
            if (item_list[held_item].slot == item_list[items[slot]].slot)
                allowed = 1;
            if (wizard_records[PLAYER_HUMAN].heroes[hero].item_slots[slot] == ITEM_SLOT_SWORD_OR_STAVE &&
                (item_list[held_item].slot == ITEM_SLOT_SWORD || item_list[held_item].slot == ITEM_SLOT_STAVE))
                allowed = 1;
            if (wizard_records[PLAYER_HUMAN].heroes[hero].item_slots[slot] == ITEM_SLOT_BOW &&
                (item_list[held_item].slot == ITEM_SLOT_SWORD || item_list[held_item].slot == ITEM_SLOT_BOW))
                allowed = 1;
        }
        if (allowed != 1) return;
        removable = 1;
        if (hero != ITEM_AT_VAULT && items[slot] > -1 && Can_Remove_Item_Without_Drowning(hero, items[slot]) == 0) {
            removable = 0;
            allowed = 0;
        }
        if (removable == 1) {
            if (Same_Location_As_Item_Source(held_item_source, hero) == 1) {
                allowed = 1;
            } else if (wizard_records[human_player].mana >= ITEM_TELEPORT_MANA) {
                Set_Mouse_Regions(1, standard_mouse_regions);
                Show_Back_Page();
                strcpy(text_buf, "Do you wish to make this transfer at a cost of \002");
                itoa(ITEM_TELEPORT_MANA, text_part_buf, 10);
                strcat(text_buf, text_part_buf);
                strcat(text_buf, " mana crystals\001?");
                allowed = Show_Confirm_Box(text_buf);
                Set_Mouse_Regions(1, &standard_mouse_regions[1]);
                if (allowed == 1)
                    wizard_records[human_player].mana = wizard_records[human_player].mana - ITEM_TELEPORT_MANA;
            } else {
                Set_Mouse_Regions(1, standard_mouse_regions);
                Copy_Shown_Page_To_Back_Page();
                Show_Back_Page();
                Show_Alt_Warning("You do not have enough mana crystals to transfer this item.");
                Set_Mouse_Regions(1, &standard_mouse_regions[1]);
                allowed = 0;
            }
        }
        if (items[slot] < 0) {
            if (allowed == 1) {
                held_item_source = -1;
                items[slot] = held_item;
                held_item = -1;
                Set_Mouse_Regions(1, standard_mouse_regions);
            }
        } else if (allowed == 1) {
            Set_Mouse_Regions(1, &standard_mouse_regions[1]);
            Swap_Ints(&items[slot], &held_item);
            held_item_source = hero;
        }
    }
}

/* Adds the hero item screen's controls: each hero's portrait and item slots, the vault, the Alchemy
   ("A") and OK ("O") buttons while no item is held, the destroy-item area, the window and the screen.
   Changed in CP 1.60 (W292FEAT): it adds click areas for the vault's eight slots instead of
   four. */
void far Hero_Items_Add_Controls(void)
{
    int x, y, x1, y1, x2, y2;
    int i, j;

    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        hero_item_slot_fields[i][0] = NO_CONTROL;
        hero_item_slot_fields[i][1] = NO_CONTROL;
        hero_item_slot_fields[i][2] = NO_CONTROL;
        hero_portrait_fields[i] = NO_CONTROL;
        if (wizard_records[PLAYER_HUMAN].heroes[i].unit_idx > -1) {
            Hero_Items_Hero_Rect(i, &x1, &y1, &x2, &y2);
            hero_portrait_fields[i] = Add_Click_Area(x1, y1, x2, y2, "", -1);
            for (j = 0; j < NUM_HERO_ITEMS; j++)
                hero_item_slot_fields[i][j] = Add_Click_Area(x1 + j * 29 + 40, y1 + 16, x1 + j * 29 + 61,
                    y1 + 33, "", -1);
        }
    }
    for (i = 0; i < NUM_VAULT_ITEMS; i++) {
        x = hero_items_x + i * 21 + 52;
        y = hero_items_y + 172;
        vault_item_fields[i] = Add_Click_Area(x, y, x + 19, y + 15, "", -1);
    }
    hero_items_alchemy_button = NO_CONTROL;
    hero_items_ok_button = NO_CONTROL;
    if (held_item == -1) {
        hero_items_alchemy_button = Add_Button(hero_items_x + 219, hero_items_y + 155, "",
            hero_alchemy_button_picture, "A", -1);
        hero_items_ok_button = Add_Button(hero_items_x + 219, hero_items_y + 175, "",
            hero_items_ok_button_picture, "O", -1);
    }
    destroy_item_field = Add_Click_Area(hero_items_x + 9, hero_items_y + 155, hero_items_x + 48,
        hero_items_y + 189, "", -1);
    unused_hero_items_window_field = Add_Click_Area(hero_items_x, hero_items_y, hero_items_x + 283,
        hero_items_y + 195, "", -1);
    full_screen_field = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
}

/* Runs the hero item screen with new items (item_list indexes, at most six: a lair's treasure, a
   Gift, a merchant's, a newly made item or slain heroes' items) queued to be placed one by one
   among the heroes and the vault. */
void far Hero_Items_Place_New_Items(int num_items, int *items)
{
    int i;

    /* BUG: of the up to 18 items of heroes slain in a combat, by a spell or by an Earthquake, only
       six are offered to place; the rest are lost to the player, their item_list records never freed.
       num_items is cut to MAX_PENDING_ITEMS, the size of pending_items, and the items past it are neither queued nor
       destroyed. Fixed in CP 1.60 (W291FIX). */
    if (num_items > MAX_PENDING_ITEMS) num_items = MAX_PENDING_ITEMS;
    has_pending_items = 1;
    num_pending_items = num_items;
    next_pending_item = 0;
    for (i = 0; i < num_items; i++)
        pending_items[i] = items[i];
    Run_Hero_Items_Screen();
    screen_transition = TRANSITION_NONE;
    pending_item = -1;
    Set_Mouse_Regions(1, standard_mouse_regions);
    has_pending_items = 0;
}

/* Gives the 32 by 32 rectangle of one of the hero item screen's six hero portraits, two to a row. */
void far Hero_Items_Hero_Rect(int hero, int *x1, int *y1, int *x2, int *y2)
{
    *x1 = hero_items_x + (hero % 2) * 135 + 14;
    *y1 = hero_items_y + (hero / 2) * 46 + 12;
    *x2 = *x1 + 32;
    *y2 = *y1 + 32;
}

/* Returns 1 if the item (an item_list index) may be taken from the human player's hero (a hero slot);
   0, after warning "This unit will drown...", if that would leave the hero on water with nothing to carry it. */
int far Can_Remove_Item_Without_Drowning(int hero, int item)
{
    int drowns, num_units, stranded, group_wind_walks, wind_walks, unused;
    unsigned long powers;
    int other_item;
    int units[MAX_STACK_UNITS];
    int unit, i;

    unit = wizard_records[human_player].heroes[hero].unit_idx;
    if (unit == -1) return 1;
    drowns = 0;
    unused = 0;
    stranded = Square_Is_Sailable(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane);
    /* not if another unit of the group can carry it */
    if (stranded == 1) {
        List_Owner_Units_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane, unit_list[unit].owner,
            &num_units, units);
        for (i = 0; i < num_units; i++)
            if (units[i] != unit && unit_types[unit_list[units[i]].unit_type].transport_capacity > 0)
                stranded = 0;
    }
    /* nor if another of its items gives Water Walking or Flight */
    if (stranded == 1) {
        for (i = 0; i < NUM_HERO_ITEMS; i++) {
            other_item = wizard_records[human_player].heroes[hero].items[i];
            if (other_item > -1 && other_item != item) {
                powers = item_list[other_item].powers;
                if ((powers & POWER_WATER_WALKING) || (powers & POWER_FLIGHT))
                    stranded = 0;
            }
        }
    }
    /* nor if the held item, which takes the removed item's place, gives one */
    if (stranded == 1 && held_item > -1) {
        powers = item_list[held_item].powers;
        if ((powers & POWER_WATER_WALKING) || (powers & POWER_FLIGHT))
            stranded = 0;
    }
    if (stranded == 1) {
        List_Owner_Units_At(unit_list[unit].x, unit_list[unit].y, unit_list[unit].plane, unit_list[unit].owner,
            &num_units, units);
        wind_walks = 0;
        if (Unit_Has_Wind_Walking(unit) == 1 || Items_Give_Wind_Walking(unit) == 1)
            wind_walks = 1;
        group_wind_walks = 0;
        for (i = 0; i < num_units; i++)
            if (units[i] != unit && (Unit_Has_Wind_Walking(units[i]) == 1 || Items_Give_Wind_Walking(units[i]) == 1))
                group_wind_walks = 1;
        if (group_wind_walks == 0 && wind_walks == 0) {
            /* losing Flight is safe if it crosses water otherwise, losing Water Walking if it flies;
               wind_walks is 0 here, so its tests below are never true */
            powers = item_list[item].powers;
            drowns = 1;
            /* BUG: an item with both Flight and Water Walking may be taken from a hero on water
               without a warning, leaving it there with neither. Items_Give_Water_Walking and
               Items_Give_Flight count the hero's items with the one being removed still among them. */
            if ((powers & POWER_FLIGHT) &&
                (Unit_Can_Cross_Water(unit) == 1 || Items_Give_Water_Walking(unit) == 1 || wind_walks == 1))
                drowns = 0;
            if ((powers & POWER_WATER_WALKING) &&
                (Unit_Is_Flying(unit) == 1 || Items_Give_Flight(unit) == 1 || wind_walks == 1))
                drowns = 0;
            /* BUG: a hero on water that only Wraith Form carries, by spell or by another of its items,
               may give up no item: "This unit will drown if the item is removed."
               Can_Remove_Item_Without_Drowning never looks for ENCHANTMENT_WRAITH_FORM or
               POWER_WRAITH_FORM, though Wraith Form carries a unit over water. */
            if (Unit_Is_Flying(unit) == 1 || Unit_Can_Cross_Water(unit) == 1)
                drowns = 0;
        }
    }
    if (drowns == 1) {
        Show_Alt_Warning("This unit will drown if the item is removed.");
        return 0;
    }
    return 1;
}

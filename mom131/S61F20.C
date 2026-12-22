/* FUN_62050 finds a matching active record and passes it to FUN_62084, or returns 1 if none exists.
   FUN_62084 enters a lair_sites record for a player: asks the human player (returns 99 on refusal), fights its guardians via Attack_Lair, then on success gathers, shows and awards the loot, places a prisoner, shows found items, learns a spell and deactivates the record.
   Draw_Treasure_Box draws the treasure message box: message_box_text's text sized by Get_Wrapped_Text_Height (at least 70 high), a frame and the text drawn twice as a shadow and once on top, then advances notice_color_cycle_step's 8-frame animation when notice_color_cycle is 1.
   Indefinite_Article returns the article for a name: "an" before a vowel, else "a".
   FUN_62BF2 gathers a lair_sites record's loot for a player: rolls its items via Create_Random_Item, resolves its kind (books/retorts via Random_Treasure_Spell, kinds 5/6 via FUN_6334B, adding an item or 1000 mana), checks for a prisoner slot, and stores the reward count in *p7.
   FUN_6334B grants a player up to count rewards from a lair_sites record: below a 75 roll (or with more than 5 f_64 flags) a realm from Lair_Spell_Book_Realm via Add_Spell_Book (unless f_5A[3]/f_5A[4] bars it), otherwise a random unset f_64 flag (picks 1/8/6/13/5 only as the sole reward of a 2-reward call; 13 adds 10 to f_24), appending each to list and counting them in *n.
   Add_List_Separator counts one more list entry and appends the separator before it ("", ", " or " and ").
   Award_Lair_Gold_And_Mana gives a player the gold and mana of a lair's treasure.
   Find_Lair_At returns the index of the standing lair on a map square of a plane, or -1.
   Clear_Lair marks a lair cleared; a tower also clears its twin on the other plane. */
#include "MOM.H"
char *treasure_text;
int treasure_box_has_buttons;    /* 1 Yes/No buttons, 0 none */
int found_items_plane;
int found_items_y;
int found_items_x;
int found_items_at_square;    /* 1 while placing items found at a map square */
char *lair_site_names[11] = {"tower", "chaos node", "nature node", "sorcery node", "mysterious cave", "dungeon", "ancient temple", "abandoned keep", "monster lair", "ruins", "fallen temple"}; /* by Lair_Site type */
char *lair_site_articles[11] = {"a", "a", "a", "a", "a", "a", "an", "an", "a", "some", "a"}; /* by Lair_Site type */

/* Returns the index of the standing lair on map square x, y of plane, or -1 if there is none. */
int far Find_Lair_At(int x, int y, int plane)
{
    register int lair_idx = -1;
    register int i;
    for (i = 0; i < 102 && lair_idx == -1; i++) {
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1 &&
            lair_sites[i].y == y && lair_sites[i].x == x)
            lair_idx = i;
    }
    return lair_idx;
}

/* Marks lair_sites[lair] cleared; a tower also clears its twin, the standing lair on the same
   square of the other plane. */
void far Clear_Lair(int lair)
{
    register int lair_idx = lair;   /* copied: a register parameter takes another register */
    register int twin_found;
    register int i;
    lair_sites[lair_idx].active = 0;
    if (lair_sites[lair_idx].type == 0) {
        twin_found = -1;
        for (i = 0; i < 102 && twin_found == -1; i++) {
            if (lair_sites[i].active == 1 && lair_sites[i].y == lair_sites[lair_idx].y &&
                lair_sites[i].x == lair_sites[lair_idx].x) {
                lair_sites[i].active = 0;
                twin_found = 0;
            }
        }
    }
}

int far FUN_62050(int p1, int p2, int p3, int p4)
{
    register int idx = Find_Lair_At(p1, p2, p3);
    register int result = 1;
    if (idx != -1)
        result = FUN_62084(idx, p4);
    return result;
}

int far FUN_62084(int p1, int p2)
{
    register int idx = p1;
    register int player = p2;
    int result;
    int delay;
    int items[3];
    int spell;
    int prisoner;
    int slot;
    int total;
    int save;
    int h;
    int count;
    int ids[2];

    Clear_Controls();
    notice_draw_mode = 0;
    result = 1;
    if (player == human_player) {
        if (event_music == 1) {
            h = Load_LBX_Entry_Into_Space("MUSIC", 0x69, music_buf);
            Play_Music_Or_Sound(h);
        }
        result = Ask_Enter_Lair(idx);
        Far_Set_Bit(1, &lair_sites[idx].flags);
        Play_Background_Music();
        if (result == 0)
            return 99;
    }
    delay = 100;
    notice_draw_mode = 0;
    combat_x = lair_sites[combat_target_idx].x;
    combat_y = lair_sites[combat_target_idx].y;
    combat_plane = lair_sites[combat_target_idx].plane;
    if (result == 1 && (lair_sites[idx].guard1_count & 15) > 0) {
        notice_draw_mode = 0;
        result = Attack_Lair(idx, player);
        if (player == human_player)
            Far_Set_Bit(2, &lair_sites[idx].flags);
    }
    if (result == 1 && player == human_player) {
        delay = 60;
        Clear_Controls();
        Reset_Screen_Space();
        Unflag_Palette_Range(0, 0xFF);
        Flag_Palette_Range(0, 0xDF);
        Build_Shade_Remap_Table();
        Set_Draw_To_Back_Page();
        Redraw_Main_Screen();
        Show_Back_Page();
        Copy_Shown_Page_To_Back_Page();
    }
    if (result == 1) {
        count = 0;
        FUN_62BF2(player, idx, items, &spell, &slot, &prisoner, &total, &count, ids);
        if (player == human_player)
            Show_Lair_Treasure(idx, delay, items, spell, prisoner, total, count, ids);
        Award_Lair_Gold_And_Mana(idx, player);
        notice_draw_mode = 0;
        if (prisoner != -1 && player == human_player) {
            Stop_Group_Blink();
            if (Show_Hero_Offer(prisoner, slot, 2) == 1) {
                unit_list[unit_count - 1].x = combat_x;
                unit_list[unit_count - 1].y = combat_y;
                unit_list[unit_count - 1].plane = combat_plane;
            }
            Start_Group_Blink();
        }
        if (lair_sites[idx].num_items > 0 && player == human_player) {
            save = cur_screen;
            Clear_Controls();
            Reset_Screen_Space();
            Unflag_Palette_Range(0, 0xFF);
            Flag_Palette_Range(0, 0xDF);
            Build_Shade_Remap_Table();
            Set_Draw_To_Back_Page();
            Redraw_Main_Screen();
            Show_Back_Page();
            Copy_Shown_Page_To_Back_Page();
            found_items_at_square = 1;
            found_items_x = lair_sites[idx].x;
            found_items_y = lair_sites[idx].y;
            found_items_plane = lair_sites[idx].plane;
            Hero_Items_Place_New_Items(lair_sites[idx].num_items, items);
            found_items_at_square = 0;
            cur_screen = save;
        }
        if (spell > -1)
            FUN_BE765(player, spell, 1);
        Clear_Lair(idx);
    }
    confirm_box_x_offset = 0;
    confirm_box_y_offset = 0;
    notice_draw_mode = 0;
    if (player == human_player)
        Replace_Known_Research_Spell(0);
    return result;
}

/* Asks the human player whether to enter lair_sites[lair]: "You have found ..." beside the lair's
   picture and, when it is guarded, the guardians scouts have spotted, with Yes/No buttons.
   Returns 1 to enter (always for an unguarded lair), 0 to stay out. */
int far Ask_Enter_Lair(int lair)
{
    register int lair_type;
    register int lair_idx = lair;   /* copied: a register parameter takes another register */
    int picture;
    char *unused_text;      /* allocated, but never used */
    int guarded;
    int color_cycle;        /* 1 for a node: its picture's colors cycle */
    int enter;

    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    lair_type = lair_sites[lair_idx].type;
    treasure_text = Near_Allocate_First(500);
    unused_text = Near_Allocate_Next(100);
    strcpy(treasure_text, "You have found ");
    strcat(treasure_text, lair_site_articles[lair_type]);
    strcat(treasure_text, " ");
    strcat(treasure_text, lair_site_names[lair_type]);
    strcat(treasure_text, ".");
    guarded = 0;
    if ((lair_sites[lair_idx].guard1_count & 15) > 0) {
        guarded = 1;
        strcat(treasure_text, "  Scouts have spotted ");
        if (unit_types[lair_sites[lair_idx].guard1_unit_type].figures == 1) {
            strcat(treasure_text, Indefinite_Article((int)unit_types[lair_sites[lair_idx].guard1_unit_type].name));
            strcat(treasure_text, " ");
        }
        strcat(treasure_text, unit_types[lair_sites[lair_idx].guard1_unit_type].name);
        strcat(treasure_text, " within the ");
        strcat(treasure_text, lair_site_names[lair_type]);
        strcat(treasure_text, ".  Do you wish to enter?");
    }
    color_cycle = 0;
    if (lair_type > 0 && lair_type < 4)     /* chaos, nature or sorcery node */
        color_cycle = 1;
    Save_Screen_Space_To_EMM();
    picture = Load_LBX_Entry_Into_Space("RELOAD", lair_type + 9, screen_space);
    confirm_yes_button = Append_LBX_Entry_To_Space("RESOURCE", 3, screen_space);
    confirm_no_button = Append_LBX_Entry_To_Space("RESOURCE", 4, screen_space);
    enter = Show_Treasure_Box(160, 60, treasure_text, picture, 0, 0, guarded, color_cycle);
    Restore_Screen_Space_From_EMM();
    if (guarded == 0)
        enter = 1;
    return enter;
}

/* Shows the human player the treasure of lair_sites[lair], "Inside you find ...", in a notice at top:
   its gold, mana, prisoner, spell, spell books and retorts and items, alike ones counted together.
   prisoner and spell are -1 for none; books_and_retorts holds realms, or 100 + a retort;
   total_entries is the count of entries FUN_62BF2 gives. */
void far Show_Lair_Treasure(int lair, int top, int *items, int spell, int prisoner, int total_entries,
                   int num_books_and_retorts, int *books_and_retorts)
{
    register int i;
    register int total = total_entries;
    char *entry_text;
    char *item_names[3];
    int counts[3];      /* how many alike of each entry; -1 for one counted with an earlier one */
    int picture;
    int num_items;
    int listed;
    char spell_name[30];

    treasure_text = Near_Allocate_First(500);
    entry_text = Near_Allocate_Next(100);
    for (i = 0; i < 3; i++)
        item_names[i] = Near_Allocate_Next(20);
    picture = Load_LBX_Entry_Into_Space("RELOAD", 20, screen_space);
    strcpy(treasure_text, "Inside you find ");
    if (total < 1)
        strcat(treasure_text, "absolutely nothing");
    listed = 0;
    /* BUG: > 1, where FUN_62BF2 counts gold > 0: ruins holding just 1 gold of a city's loot leave
       it out of the list, which then reads "Inside you find ." (the gold is still given) */
    if (lair_sites[lair].gold > 1) {
        Add_List_Separator(&listed, total, treasure_text);
        itoa(lair_sites[lair].gold, entry_text, 10);
        strcat(treasure_text, entry_text);
        strcat(treasure_text, " gold");
    }
    /* LATENT BUG: > 1 as for gold; a lair's mana is a multiple of 10, so 1 mana, which would be
       given but not listed, never comes */
    if (lair_sites[lair].mana > 1) {
        Add_List_Separator(&listed, total, treasure_text);
        itoa(lair_sites[lair].mana, entry_text, 10);
        strcat(treasure_text, entry_text);
        strcat(treasure_text, " mana crystals");
    }
    if (prisoner != -1) {
        Add_List_Separator(&listed, total, treasure_text);
        strcat(treasure_text, "a prisoner");
    }
    if (spell > -1) {
        Add_List_Separator(&listed, total, treasure_text);
        Far_String_Copy(spell_name, 0, &spell_data[spell]);    /* segment 0: DS */
        strcat(treasure_text, Indefinite_Article((int)spell_name));
        strcat(treasure_text, " ");
        strcat(treasure_text, spell_name);
        strcat(treasure_text, " spell");
    }
    if (num_books_and_retorts > 0) {
        counts[0] = 1;
        counts[1] = 1;
        if (num_books_and_retorts > 1 && books_and_retorts[0] == books_and_retorts[1]) {
            counts[0] = 2;          /* two books of one realm */
            counts[1] = -1;
            num_books_and_retorts--;
            total--;
        }
        for (i = 0; i < num_books_and_retorts; i++) {
            Add_List_Separator(&listed, total, treasure_text);
            if (books_and_retorts[i] < 100) {
                itoa(counts[i], entry_text, 10);
                strcat(treasure_text, entry_text);
                strcat(treasure_text, " ");
                strcat(treasure_text, realm_names[books_and_retorts[i]]);
                strcat(treasure_text, " spell book");
                if (counts[i] > 1)
                    strcat(treasure_text, "s");
            } else {
                strcat(treasure_text, "a retort of ");
                strcat(treasure_text, retort_names[books_and_retorts[i] - 100]);
            }
        }
    }
    num_items = lair_sites[lair].num_items;
    if (num_items > 0) {
        counts[0] = -1;
        counts[1] = -1;
        counts[2] = -1;
        for (i = 0; i < num_items; i++) {
            counts[i] = 1;
            strcpy(item_names[i], Get_Item_Type_Name(items[i]));
        }
        if (counts[1] != -1 && stricmp(item_names[0], item_names[1]) == 0) {
            counts[0]++;
            counts[1] = -1;
        }
        if (counts[2] != -1 && stricmp(item_names[0], item_names[2]) == 0) {
            counts[0]++;
            counts[2] = -1;
        }
        if (counts[1] != -1 && counts[2] != -1 && stricmp(item_names[1], item_names[2]) == 0) {
            counts[1]++;
            counts[2] = -1;
        }
        for (i = 0; i < num_items; i++) {
            if (counts[i] == -1)
                total--;
        }
        for (i = 0; i < num_items; i++) {
            if (counts[i] == -1)
                continue;
            Add_List_Separator(&listed, total, treasure_text);
            if (counts[i] > 1) {
                itoa(counts[i], entry_text, 10);
                strcat(treasure_text, entry_text);
                strcat(treasure_text, " ");
                strcat(treasure_text, item_names[i]);
                strcat(treasure_text, "s");
            } else {
                strcpy(entry_text, item_names[i]);
                strcat(treasure_text, Indefinite_Article((int)entry_text));
                strcat(treasure_text, " ");
                strcat(treasure_text, entry_text);
            }
        }
    }
    strcat(treasure_text, ".");
    Show_Notice(190, top, 3, treasure_text, 0, picture, 2, 8, 0, 0, 0, 2, 0);
}

/* Gives player the gold and mana of the treasure of lair_sites[lair]. */
void far Award_Lair_Gold_And_Mana(register int lair, register int player)
{
    Add_Gold(player, lair_sites[lair].gold);
    Add_Mana(player, lair_sites[lair].mana);
}

/* Counts one more entry of a list of total entries into *listed and appends to text the separator
   that goes before it: none before the first, " and " before the last, ", " otherwise. */
void far Add_List_Separator(int *listed_count, int total, char *list_text)
{
    register int *listed = listed_count;
    register char *text = list_text;
    *listed = *listed + 1;
    if (*listed == total) {
        if (*listed > 1)
            strcat(text, " and ");
    } else {
        if (*listed > 1)
            strcat(text, ", ");
    }
}

/* Returns the article for the name at name_address (a string's address, as the callers pass it),
   "an" before a vowel, else "a". */
char *far Indefinite_Article(int name_address)
{
    register char *first = (char *)name_address;
    char *articles[3];  /* the third is never used, but the original's frame has it */
    articles[0] = "an";
    articles[1] = "a";
    if (*first == 'A' || *first == 'a' || *first == 'E' || *first == 'e' ||
        *first == 'I' || *first == 'i' || *first == 'O' || *first == 'o' ||
        *first == 'U' || *first == 'u')
        return articles[0];
    else
        return articles[1];
}

void far FUN_62BF2(int player, int p2, int *items, int *p4, int *p5, int *p6, int *p7, int *p8, int *p9)
{
    register int idx = p2;
    register int total;
    int i;
    int gold;
    int mana;
    int kind;
    int prisoner;
    int n;
    int count;
    int list[9];

    gold = lair_sites[idx].gold;
    mana = lair_sites[idx].mana;
    kind = lair_sites[idx].spell_or_special;
    prisoner = Far_Test_Bit(0, &lair_sites[idx].flags);
    n = lair_sites[idx].num_items;
    for (i = 0; i < n; i++)
        items[i] = Create_Random_Item((&lair_sites[idx].item_value_1)[i], wizard_records[player].spell_books, 0);
    *p8 = 0;
    *p4 = -1;
    if (kind > 0) {
        switch (kind) {
        case 0: case 1: case 2: case 3: case 4:
            *p4 = Random_Treasure_Spell(player, kind);
            if (*p4 < 1) {
                kind = 0;
                *p4 = -1;
            }
            break;
        case 5:
            FUN_6334B(player, idx, 1, p8, p9);
            if (*p8 < 1) {
                if (lair_sites[idx].num_items < 3) {
                    lair_sites[idx].num_items = lair_sites[idx].num_items + 1;
                    n = lair_sites[idx].num_items;
                    items[n - 1] = Create_Random_Item(0, wizard_records[player].spell_books, 1200);
                } else {
                    lair_sites[idx].mana += 1000;
                }
            }
            break;
        case 6:
            FUN_6334B(player, idx, 2, p8, p9);
            if (*p8 < 1) {
                if (lair_sites[idx].num_items < 3) {
                    lair_sites[idx].num_items = lair_sites[idx].num_items + 1;
                    n = lair_sites[idx].num_items;
                    items[n - 1] = Create_Random_Item(0, wizard_records[player].spell_books, 1200);
                } else {
                    lair_sites[idx].mana += 1000;
                }
            }
            break;
        }
    }
    *p5 = -1;
    *p6 = -1;
    if (prisoner > 0) {
        List_Owner_Units_At(combat_x, combat_y, combat_plane, player, &count, list);
        if (count >= 9) {
            prisoner = 0;
            *p6 = -1;
        } else {
            *p5 = Pick_Random_Hero(player, 1, prisoner);
            if (*p5 > -1) {
                *p6 = First_Empty_Hero_Slot(player);
                if (*p6 == -1)
                    prisoner = 0;
            } else {
                prisoner = 0;
            }
        }
    }
    total = 0;
    if (gold > 0) total++;
    if (mana > 0) total++;
    if (kind > 0) total++;
    if (prisoner > 0) total++;
    total += n;
    total = total + *p8;
    *p7 = total;
}

/* Shows text in the treasure box beside picture (with its colors cycling when color_cycle is 1), with
   Yes/No buttons when has_buttons is 1, until a pick. Returns 1 for Yes, 0 for No or a click elsewhere.
   x and y are never used; picture_x and picture_y are stored but Draw_Treasure_Box draws at a fixed place. */
int far Show_Treasure_Box(int x, int y, char *text, int picture, int picture_x, int picture_y, int has_buttons,
                  int color_cycle)
{
    register int bottom_y;
    register int picked;
    int text_height;
    int box_height;
    int done;
    int yes_button;
    int no_button;
    int anywhere;
    int box_area;
    int answer;

    Save_Text_Background_Colors();
    Set_Font_Colors(0, message_text_colors);
    Copy_Shown_Page_To_Back_Page();
    Load_Picture_Base_Palette(picture);
    Apply_Palette();
    message_box_text = text;
    treasure_box_has_buttons = has_buttons;
    notice_picture1 = picture;
    notice_picture1_x = picture_x;
    notice_picture1_y = picture_y;
    notice_color_cycle = color_cycle;
    Set_Font(4, 4, 15);
    Add_Wrap_Box(0, 0, 57, 45);
    text_height = Get_Wrapped_Text_Height(166, message_box_text);
    box_height = text_height + 34;
    message_box_x = 68;
    message_box_y = (200 - box_height) / 2;
    bottom_y = text_height;
    if (bottom_y < 70)   /* a short text gets 75, as in Draw_Treasure_Box */
        bottom_y = 75;
    bottom_y += message_box_y + 6;
    Clear_Controls();
    yes_button = -1000;
    no_button = -1000;
    box_area = -1000;
    if (treasure_box_has_buttons == 1) {
        yes_button = Add_Button(message_box_x + 100, bottom_y + 5, "", confirm_yes_button, "Y", -1);
        no_button = Add_Button(message_box_x + 17, bottom_y + 5, "", confirm_no_button, "N", -1);
        box_area = Add_Click_Area(message_box_x, message_box_y, message_box_x + 184, bottom_y + 28, "", -1);
    }
    anywhere = Add_Click_Area(0, 0, 319, 199, "\033", -1);
    Set_Redraw_Routine(Draw_Treasure_Box, 1);
    answer = 1;
    done = 0;
    while (done == 0) {
        picked = abs(Get_Input());
        /* BUG: abs() turns Get_Input's -1 for Esc or a right-click into 1, which is the Yes button
           when there are buttons, so the test for -1 is never true: Esc enters the lair instead of
           turning back */
        if (picked == -1 || picked == no_button || picked == anywhere) {
            done = 1;
            answer = 0;
        }
        if (picked == yes_button) {
            done = 1;
            answer = 1;
        }
        Draw_Treasure_Box();
        Show_Back_Page();
    }
    Disable_Redraw_Routine();
    Clear_Controls();
    Restore_Text_Background_Colors();
    Reset_Window();
    Clear_Wrap_Boxes();
    return answer;
}

/* Draws the treasure box of Show_Treasure_Box: its frame cut to the text's height, the picture, the
   bottom with or without Yes/No buttons, the shadowed text, and a step of its color cycling. */
void far Draw_Treasure_Box(void)
{
    int text_height;
    int bottom_y;

    Set_Font(4, 4, 15);
    Add_Wrap_Box(0, 0, 0x39, 0x2D);
    text_height = Get_Wrapped_Text_Height(166, message_box_text);
    Clear_Wrap_Boxes();
    Set_Draw_To_Back_Page();
    bottom_y = text_height;
    if (bottom_y < 70)   /* a short text gets 75, as in Show_Treasure_Box */
        bottom_y = 75;
    bottom_y += message_box_y + 6;
    Set_Window(0, 0, 319, bottom_y);
    Draw_Clipped_Picture(message_box_x, message_box_y, treasure_box_top_picture);
    Reset_Window();
    Draw_Picture(message_box_x + 7, message_box_y + 7, notice_picture1);
    if (treasure_box_has_buttons == 0)
        Draw_Picture(message_box_x, bottom_y, treasure_box_bottom_picture);
    else
        Draw_Picture(message_box_x, bottom_y, treasure_box_yes_no_picture);
    Set_Font_Colors(4, message_shadow_colors);
    Set_Font(4, 15, 15);
    Set_Font_Line_Spacing(2);
    Add_Wrap_Box(message_box_x, message_box_y, message_box_x + 0x3A, message_box_y + 0x37);
    Draw_Wrapped_Text(message_box_x + 10, message_box_y + 11, 166, message_box_text, 0);
    Add_Wrap_Box(message_box_x, message_box_y, message_box_x + 0x39, message_box_y + 0x37);
    Draw_Wrapped_Text(message_box_x + 9, message_box_y + 11, 166, message_box_text, 0);
    Set_Text_Background_Color(0x12);
    Set_Font_Colors(4, message_text_colors);
    Set_Font(4, 4, 15);
    Set_Font_Line_Spacing(2);
    Add_Wrap_Box(message_box_x, message_box_y, message_box_x + 0x39, message_box_y + 0x37);
    Draw_Wrapped_Text(message_box_x + 9, message_box_y + 10, 166, message_box_text, 0);
    if (notice_color_cycle == 1) {
        Apply_Rotated_Palette(247, 8, notice_color_cycle_step);
        notice_color_cycle_step = (notice_color_cycle_step + 1) % 8;
    }
}

void far FUN_6334B(int player, int idx, int count, int *count_out, int *list)
{
    register int *n = count_out;
    int r;
    int i;
    signed char *flags;
    int owned;
    int chance;
    int sum;
    int picks[5];
    int done;
    int ok;
    int tries;
    int realm;
    register int j;

    picks[0] = 1;
    picks[1] = 8;
    picks[2] = 6;
    picks[3] = 13;
    picks[4] = 5;
    *n = 0;
    done = 0;
    for (i = 0; i < count && done == 0; i++) {
        owned = 0;
        flags = &wizard_records[player].alchemy;
        for (j = 0; j < 18; j++)
            if (flags[j] == 1) owned++;
        chance = Roll_Die(100);
        sum = 0;
        for (j = 0; j < 5; j++)
            sum += wizard_records[player].spell_books[j];
        if (owned > 5 && sum > 12) done = -1;
        if (done != 0) continue;
        if (owned > 5) chance = 0;
        if (sum > 12) chance = 100;
        if (chance < 75) {
            realm = Lair_Spell_Book_Realm(idx);
            ok = 1;
            if (realm == 3 && wizard_records[player].spell_books[4] > 0) ok = 0;
            if (realm == 4 && wizard_records[player].spell_books[3] > 0) ok = 0;
            if (ok == 1) {
                Add_Spell_Book(player, realm);
                list[*n] = realm;
                *n = *n + 1;
            }
        } else {
            for (tries = 0; tries < 100; tries++) {
                r = Roll_Die(18) - 1;
                if (flags[r] != 0) continue;
                ok = 0;
                for (j = 0; j < 5 && ok == 0; j++)
                    if (picks[j] == r) ok = 1;
                if (r == 9) ok = 0;
                if (ok == 1) {
                    if (i == 0 && count == 2) {
                        flags[r] = 1;
                        tries = 1000;
                        list[*n] = r + 100;
                        *n = 1;
                        done = -1;
                    }
                } else {
                    ok = 1;
                    if (r == 9) ok = 0;
                    if (r == 5 && wizard_records[player].spell_books[3] > 0) ok = 0;
                    if (r == 6 && wizard_records[player].spell_books[4] > 0) ok = 0;
                    if (ok == 1) {
                        flags[r] = 1;
                        list[*n] = r + 100;
                        *n = *n + 1;
                        if (r == 13) wizard_records[player].fame += 10;
                        tries = 1000;
                    }
                }
            }
        }
    }
}

/* Returns the realm of the spell book that lair_sites[lair] yields (0 Nature, 1 Sorcery, 2 Chaos,
   3 Life, 4 Death): a node's own, Life from temples, Death from dungeons, keeps and ancient ruins, else random. */
int far Lair_Spell_Book_Realm(int lair)
{
    int realm;
    switch (lair_sites[lair].type) {
    case 1: realm = 2; break;                       /* chaos node */
    case 2: realm = 0; break;                       /* nature node */
    case 3: realm = 1; break;                       /* sorcery node */
    case 6: case 10: realm = 3; break;              /* ancient and fallen temple */
    case 5: case 7: case 9: realm = 4; break;       /* dungeon, abandoned keep, ancient ruins */
    default: realm = Roll_Die(5) - 1; break;
    }
    return realm;
}

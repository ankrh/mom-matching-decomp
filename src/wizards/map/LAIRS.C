/* Lairs: finding and clearing them, entering one, asking the human player first, and rolling,
   showing and giving its treasure: gold, mana, a prisoner, a spell, spell books, retorts and items. */
#include "GLOBALS.H"
char *treasure_text;
int treasure_box_has_buttons;    /* 1 Yes/No buttons, 0 none */
int found_items_plane;
int found_items_y;
int found_items_x;
int found_items_at_square;    /* 1 while placing items found at a map square */
/* by Lair_Site type */
char *lair_site_names[11] = {"tower", "chaos node", "nature node", "sorcery node", "mysterious cave",
    "dungeon", "ancient temple", "abandoned keep", "monster lair", "ruins", "fallen temple"};
char *lair_site_articles[11] = {"a", "a", "a", "a", "a", "a", "an", "an", "a", "some", "a"}; /* by Lair_Site type */

/* Returns the index of the standing lair on map square x, y of plane, or -1 if there is none. */
int far Find_Lair_At(int x, int y, int plane)
{
    int lair_idx = -1;
    register int i;

    for (i = 0; i < NUM_LAIR_SITES && lair_idx == -1; i++) {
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
    int twin_found;
    register int i;

    lair_sites[lair_idx].active = 0;
    if (lair_sites[lair_idx].type == LAIR_TOWER) {
        twin_found = -1;
        for (i = 0; i < NUM_LAIR_SITES && twin_found == -1; i++) {
            if (lair_sites[i].active == 1 && lair_sites[i].y == lair_sites[lair_idx].y &&
                lair_sites[i].x == lair_sites[lair_idx].x) {
                lair_sites[i].active = 0;
                twin_found = 0;
            }
        }
    }
}

/* Has player enter the standing lair on map square x, y of plane, as Enter_Lair does; returns 1
   when there is none there. Nothing calls it. */
int far Unused_Enter_Lair_At(int x, int y, int plane, int player)
{
    register int lair_idx = Find_Lair_At(x, y, plane);
    int result = 1;

    if (lair_idx != -1)
        result = Enter_Lair(lair_idx, player);
    return result;
}

/* Has player enter lair_sites[lair]: the human player is asked first, the guardians are fought, and
   a win gives the treasure and clears the lair. Returns 1 for a win, 0 for a loss, LAIR_NOT_ENTERED when the human
   player chooses not to enter.
   Changed in CP 1.60 (W264FEAT): a hero found with a full group is pushed out of it as a unit added
   to a full square is (Make_Room_In_Group). */
int far Enter_Lair(int lair, int player)
{
    int result;
    int notice_top;         /* the treasure notice's y */
    int items[3];
    int spell;
    int prisoner_slot;      /* the hero slot the prisoner takes, -1 for no prisoner */
    int prisoner_hero;
    int total_entries;
    int saved_screen;
    int music;
    int num_books_and_retorts;
    int books_and_retorts[2];

    Clear_Controls();
    notice_draw_mode = NOTICE_WAITS;
    result = 1;
    if (player == human_player) {
        if (settings.event_music == 1) {
            music = Load_LBX_Entry_Into_Space("MUSIC", MUSIC_SITE_DISCOVERY, music_buf);
            Play_Music_Or_Sound(music);
        }
        result = Ask_Enter_Lair(lair);
        Far_Set_Bit(LAIR_BIT_GUARD1_SCOUTED, &lair_sites[lair].flags);
        Play_Background_Music();
        if (result == 0)
            return LAIR_NOT_ENTERED;
    }
    notice_top = 100;
    notice_draw_mode = NOTICE_WAITS;
    /* LATENT BUG: a lair entered through Unused_Enter_Lair_At would place its prisoner, and count
       the units for it, on another lair's square. The square is taken from
       lair_sites[combat_target_idx], not lair, and Unused_Enter_Lair_At leaves combat_target_idx
       as it is; but nothing calls it, and Move_Group_Toward passes combat_target_idx as lair. */
    combat_x = lair_sites[combat_target_idx].x;
    combat_y = lair_sites[combat_target_idx].y;
    combat_plane = lair_sites[combat_target_idx].plane;
    if (result == 1 && (lair_sites[lair].guard1_count & 15) > 0) {
        notice_draw_mode = NOTICE_WAITS;
        result = Attack_Lair(lair, player);
        if (player == human_player)
            Far_Set_Bit(LAIR_BIT_GUARD2_SCOUTED, &lair_sites[lair].flags);
    }
    if (result == 1 && player == human_player) {
        notice_top = 60;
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
        num_books_and_retorts = 0;
        Roll_Lair_Treasure(player, lair, items, &spell, &prisoner_hero, &prisoner_slot, &total_entries,
                           &num_books_and_retorts, books_and_retorts);
        if (player == human_player)
            Show_Lair_Treasure(lair, notice_top, items, spell, prisoner_slot, total_entries,
                               num_books_and_retorts, books_and_retorts);
        Award_Lair_Gold_And_Mana(lair, player);
        notice_draw_mode = NOTICE_WAITS;
        if (prisoner_slot != -1 && player == human_player) {
            Stop_Group_Blink();
            if (Show_Hero_Offer(prisoner_slot, prisoner_hero, OFFER_PRISONER) == 1) {
                unit_list[unit_count - 1].x = combat_x;
                unit_list[unit_count - 1].y = combat_y;
                unit_list[unit_count - 1].plane = combat_plane;
            }
            Start_Group_Blink();
        }
        /* BUG: a computer wizard that clears a lair gets none of its items: they go to none of its
           heroes and stay in the item table, held by nobody. Roll_Lair_Treasure creates them for
           any player, but only the human player's are placed (Hero_Items_Place_New_Items). Fixed
           in CP 1.60 (IW040). */
        if (lair_sites[lair].num_items > 0 && player == human_player) {
            saved_screen = cur_screen;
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
            found_items_x = lair_sites[lair].x;
            found_items_y = lair_sites[lair].y;
            found_items_plane = lair_sites[lair].plane;
            Hero_Items_Place_New_Items(lair_sites[lair].num_items, items);
            found_items_at_square = 0;
            cur_screen = saved_screen;
        }
        if (spell > -1)
            Learn_Spell(player, spell, 1);
        Clear_Lair(lair);
    }
    confirm_box_x_offset = 0;
    confirm_box_y_offset = 0;
    notice_draw_mode = NOTICE_WAITS;
    if (player == human_player)
        Replace_Known_Research_Spell(0);
    return result;
}

/* Asks the human player whether to enter lair_sites[lair]: "You have found ..." beside the lair's
   picture and, when it is guarded, the guardians scouts have spotted, with Yes/No buttons.
   Returns 1 to enter (always for an unguarded lair), 0 to stay out.
   Changed in CP 1.60 (IW013): the scouts' report tells how many guardians there are: their number
   for one or two, "a few" for three or four, "many" for five or more.
   Changed in CP 1.60 (W307FEAT): the scouts report 1-2 defenders as spotted, 3-4 as a few and 5 or
   more as many. */
int far Ask_Enter_Lair(int lair)
{
    int lair_type;
    int picture;
    char *unused_text;
    int guarded;
    int color_cycle;        /* 1 for a node: its picture's colors cycle */
    int enter;

    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    lair_type = lair_sites[lair].type;
    treasure_text = Near_Allocate_First(500);
    unused_text = Near_Allocate_Next(100);
    strcpy(treasure_text, "You have found ");
    strcat(treasure_text, lair_site_articles[lair_type]);
    strcat(treasure_text, " ");
    strcat(treasure_text, lair_site_names[lair_type]);
    strcat(treasure_text, ".");
    guarded = 0;
    if ((lair_sites[lair].guard1_count & 15) > 0) {
        guarded = 1;
        strcat(treasure_text, "  Scouts have spotted ");
        if (unit_types[lair_sites[lair].guard1_unit_type].figures == 1) {
            strcat(treasure_text, Indefinite_Article(unit_types[lair_sites[lair].guard1_unit_type].name));
            strcat(treasure_text, " ");
        }
        strcat(treasure_text, unit_types[lair_sites[lair].guard1_unit_type].name);
        strcat(treasure_text, " within the ");
        strcat(treasure_text, lair_site_names[lair_type]);
        strcat(treasure_text, ".  Do you wish to enter?");
    }
    color_cycle = 0;
    if (lair_type > LAIR_TOWER && lair_type < LAIR_MYSTERIOUS_CAVE)     /* chaos, nature or sorcery node */
        color_cycle = 1;
    Save_Screen_Space_To_EMM();
    picture = Load_LBX_Entry_Into_Space("RELOAD", lair_type + 9, screen_space);
    confirm_right_button = Append_LBX_Entry_To_Space("RESOURCE", 3, screen_space);
    confirm_left_button = Append_LBX_Entry_To_Space("RESOURCE", 4, screen_space);
    enter = Show_Treasure_Box(160, 60, treasure_text, picture, 0, 0, guarded, color_cycle);
    Restore_Screen_Space_From_EMM();
    if (guarded == 0)
        enter = 1;
    return enter;
}

/* Shows the human player the treasure of lair_sites[lair], "Inside you find ...", in a notice at top:
   its gold, mana, prisoner, spell, spell books and retorts and items, alike ones counted together.
   prisoner_slot (the prisoner's hero slot) and spell are -1 for none; books_and_retorts holds realms,
   or 100 + a retort; total_entries is the count of entries Roll_Lair_Treasure gives. */
void far Show_Lair_Treasure(int lair, int top, int *items, int spell, int prisoner_slot, int total_entries,
                   int num_books_and_retorts, int *books_and_retorts)
{
    register int i;
    int total = total_entries;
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
    /* BUG: ruins holding just 1 gold of a city's loot leave it out of the treasure notice, which
       then reads "Inside you find ."; the gold is still given. The gold is listed only when > 1,
       where Roll_Lair_Treasure counts it as an entry when > 0. Fixed in CP 1.60 (W379FIX). */
    if (lair_sites[lair].gold > 1) {
        Add_List_Separator(&listed, total, treasure_text);
        itoa(lair_sites[lair].gold, entry_text, 10);
        strcat(treasure_text, entry_text);
        strcat(treasure_text, " gold");
    }
    /* LATENT BUG: a lair holding just 1 mana would give it without listing it. The mana is listed
       only when > 1, as the gold is; but a lair's mana is always a multiple of 10 (Generate_Lair,
       the 1000 of Roll_Lair_Treasure) and ruins' is 0. Fixed in CP 1.60 (W379FIX). */
    if (lair_sites[lair].mana > 1) {
        Add_List_Separator(&listed, total, treasure_text);
        itoa(lair_sites[lair].mana, entry_text, 10);
        strcat(treasure_text, entry_text);
        strcat(treasure_text, " mana crystals");
    }
    if (prisoner_slot != -1) {
        Add_List_Separator(&listed, total, treasure_text);
        strcat(treasure_text, "a prisoner");
    }
    if (spell > -1) {
        Add_List_Separator(&listed, total, treasure_text);
        Far_String_Copy(spell_name, 0, spell_data[spell].name);    /* segment 0: DS */
        strcat(treasure_text, Indefinite_Article(spell_name));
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
            if (books_and_retorts[i] < TREASURE_RETORT) {
                itoa(counts[i], entry_text, 10);
                strcat(treasure_text, entry_text);
                strcat(treasure_text, " ");
                strcat(treasure_text, realm_names[books_and_retorts[i] + 2]);
                strcat(treasure_text, " spell book");
                if (counts[i] > 1)
                    strcat(treasure_text, "s");
            } else {
                strcat(treasure_text, "a retort of ");
                strcat(treasure_text, retort_names[books_and_retorts[i] - TREASURE_RETORT]);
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
                strcat(treasure_text, Indefinite_Article(entry_text));
                strcat(treasure_text, " ");
                strcat(treasure_text, entry_text);
            }
        }
    }
    strcat(treasure_text, ".");
    Show_Notice(190, top, NOTICE_BROWN, treasure_text, 0, picture, 2, 8, 0, 0, 0, NOTICE_CYCLE_8_COLORS, 0);
}

/* Gives player the gold and mana of the treasure of lair_sites[lair]. */
void far Award_Lair_Gold_And_Mana(int lair, int player)
{
    Add_Gold(player, lair_sites[lair].gold);
    Add_Mana(player, lair_sites[lair].mana);
}

/* Counts one more entry of a list of total entries into *listed and appends to text the separator
   that goes before it: none before the first, " and " before the last, ", " otherwise. */
void far Add_List_Separator(int *listed_count, int total, char *list_text)
{
    register int *listed = listed_count;
    char *text = list_text;

    *listed = *listed + 1;
    if (*listed == total) {
        if (*listed > 1)
            strcat(text, " and ");
    } else {
        if (*listed > 1)
            strcat(text, ", ");
    }
}

/* Returns the article for name: "an" before a vowel, else "a". */
char *far Indefinite_Article(char *name)
{
    char *first = name;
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

/* Rolls the treasure of lair_sites[lair] for player, for Show_Lair_Treasure: its items, its spell
   (-1 none), its spell books and retorts, given at once (realms, or 100 + a retort, and their number),
   a prisoner hero (-1 none) and the hero slot it takes (-1 none), and the treasure's number of entries.
   Changed in CP 1.60 (W264FEAT): a prisoner hero is found even when the player's group at the lair
   holds 9 units. */
void far Roll_Lair_Treasure(int player, int lair, int *items, int *spell, int *prisoner_hero, int *prisoner_slot,
                   int *total_entries, int *num_books_and_retorts, int *books_and_retorts)
{
    register int lair_idx = lair;   /* copied: a register parameter takes another register */
    int total;
    int i;
    int gold;
    int mana;
    int special;        /* the lair's spell_or_special */
    int has_prisoner;
    int num_items;
    int num_units;
    int units[MAX_STACK_UNITS];

    gold = lair_sites[lair_idx].gold;
    mana = lair_sites[lair_idx].mana;
    special = lair_sites[lair_idx].spell_or_special;
    has_prisoner = Far_Test_Bit(LAIR_BIT_PRISONER, &lair_sites[lair_idx].flags);
    num_items = lair_sites[lair_idx].num_items;
    /* BUG: a lair's items are of any cost, whatever value the lair holds for them. The item's
       value goes in as Create_Random_Item's mode and 0 as its budget, the two swapped (as the calls
       below show). Fixed in CP 1.60. */
    for (i = 0; i < num_items; i++)
        items[i] = Create_Random_Item((&lair_sites[lair_idx].item_value_1)[i], wizard_records[player].spell_books, 0);
    *num_books_and_retorts = 0;
    *spell = -1;
    if (special > 0) {
        switch (special) {
        case 0: case 1: case 2: case 3: case 4:     /* a spell of that rarity */
            *spell = Random_Treasure_Spell(player, special);
            if (*spell < 1) {
                special = 0;
                *spell = -1;
            }
            break;
        case LAIR_ONE_BOOK_OR_RETORT:     /* else an item worth up to 1200 or 1000 mana */
            Award_Lair_Books_And_Retorts(player, lair_idx, 1, num_books_and_retorts, books_and_retorts);
            if (*num_books_and_retorts < 1) {
                if (lair_sites[lair_idx].num_items < 3) {
                    lair_sites[lair_idx].num_items += 1;
                    num_items = lair_sites[lair_idx].num_items;
                    items[num_items - 1] = Create_Random_Item(ANY_ITEM, wizard_records[player].spell_books, 1200);
                } else {
                    lair_sites[lair_idx].mana += 1000;
                }
            }
            break;
        case LAIR_TWO_BOOKS_OR_RETORTS:
            Award_Lair_Books_And_Retorts(player, lair_idx, 2, num_books_and_retorts, books_and_retorts);
            if (*num_books_and_retorts < 1) {
                if (lair_sites[lair_idx].num_items < 3) {
                    lair_sites[lair_idx].num_items += 1;
                    num_items = lair_sites[lair_idx].num_items;
                    items[num_items - 1] = Create_Random_Item(ANY_ITEM, wizard_records[player].spell_books, 1200);
                } else {
                    lair_sites[lair_idx].mana += 1000;
                }
            }
            break;
        }
    }
    *prisoner_hero = -1;
    *prisoner_slot = -1;
    if (has_prisoner > 0) {
        /* none when the player's group there is full */
        List_Owner_Units_At(combat_x, combat_y, combat_plane, player, &num_units, units);
        if (num_units >= MAX_STACK_UNITS) {
            has_prisoner = 0;
            *prisoner_slot = -1;
        } else {
            *prisoner_hero = Pick_Random_Hero(player, 1, has_prisoner);
            if (*prisoner_hero > -1) {
                *prisoner_slot = First_Empty_Hero_Slot(player);
                if (*prisoner_slot == -1)
                    has_prisoner = 0;
            } else {
                has_prisoner = 0;
            }
        }
    }
    total = 0;
    if (gold > 0) total++;
    if (mana > 0) total++;
    /* BUG: a lair's treasure of spell books or retorts is listed with ", " before its last entry
       instead of " and ", as in "Inside you find 1 Chaos spell book, 1 Death spell book." A special
       of 5 or 6 counts here as an entry as well as in its books and retorts or the item given
       instead, one entry too many. Fixed in CP 1.60. */
    if (special > 0) total++;
    if (has_prisoner > 0) total++;
    total += num_items;
    total = total + *num_books_and_retorts;
    *total_entries = total;
}

/* Shows text in the treasure box beside picture (with its colors cycling when color_cycle is 1), with
   Yes/No buttons when has_buttons is 1, until a pick. Returns 1 for Yes, 0 for No or a click elsewhere.
   x and y are never used; picture_x and picture_y are stored but Draw_Treasure_Box draws at a fixed place. */
int far Show_Treasure_Box(int unused_x, int unused_y, char *text, int picture, int picture_x, int picture_y,
    int has_buttons, int color_cycle)
{
    register int bottom_y;
    int picked;
    int text_height;
    int box_height;
    int done;
    int yes_button;
    int no_button;
    int anywhere;
    int unused_box_area;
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
    Set_Font(4, 4, COLOR_SET_CUSTOM);
    Add_Wrap_Box(0, 0, 57, 45);
    text_height = Get_Wrapped_Text_Height(166, message_box_text);
    box_height = text_height + 34;
    message_box_x = 68;
    message_box_y = (SCREEN_HEIGHT - box_height) / 2;
    bottom_y = text_height;
    if (bottom_y < 70)   /* a short text gets 75, as in Draw_Treasure_Box */
        bottom_y = 75;
    bottom_y += message_box_y + 6;
    Clear_Controls();
    yes_button = NO_CONTROL;
    no_button = NO_CONTROL;
    unused_box_area = NO_CONTROL;
    if (treasure_box_has_buttons == 1) {
        yes_button = Add_Button(message_box_x + 100, bottom_y + 5, "", confirm_right_button, "Y", -1);
        no_button = Add_Button(message_box_x + 17, bottom_y + 5, "", confirm_left_button, "N", -1);
        unused_box_area = Add_Click_Area(message_box_x, message_box_y, message_box_x + 184, bottom_y + 28, "", -1);
    }
    anywhere = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
    Set_Redraw_Routine(Draw_Treasure_Box, 1);
    answer = 1;
    done = 0;
    while (done == 0) {
        picked = abs(Get_Input());
        /* BUG: Esc or a right-click at a guarded lair's question enters the lair instead of turning
           back. abs() turns Get_Input's -1 for them into 1, which is yes_button when there are
           buttons, so the test for -1 is never true. Fixed in CP 1.60. */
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

    Set_Font(4, 4, COLOR_SET_CUSTOM);
    Add_Wrap_Box(0, 0, 57, 45);
    text_height = Get_Wrapped_Text_Height(166, message_box_text);
    Clear_Wrap_Boxes();
    Set_Draw_To_Back_Page();
    bottom_y = text_height;
    if (bottom_y < 70)   /* a short text gets 75, as in Show_Treasure_Box */
        bottom_y = 75;
    bottom_y += message_box_y + 6;
    Set_Window(0, 0, SCREEN_WIDTH - 1, bottom_y);
    Draw_Clipped_Picture(message_box_x, message_box_y, treasure_box_top_picture);
    Reset_Window();
    Draw_Picture(message_box_x + 7, message_box_y + 7, notice_picture1);
    if (treasure_box_has_buttons == 0)
        Draw_Picture(message_box_x, bottom_y, treasure_box_bottom_picture);
    else
        Draw_Picture(message_box_x, bottom_y, treasure_box_yes_no_picture);
    Set_Font_Colors(4, message_shadow_colors);
    Set_Font(4, COLOR_SET_CUSTOM, COLOR_SET_CUSTOM);
    Set_Font_Line_Spacing(2);
    Add_Wrap_Box(message_box_x, message_box_y, message_box_x + 58, message_box_y + 55);
    Draw_Wrapped_Text(message_box_x + 10, message_box_y + 11, 166, message_box_text, ALIGN_LEFT);
    Add_Wrap_Box(message_box_x, message_box_y, message_box_x + 57, message_box_y + 55);
    Draw_Wrapped_Text(message_box_x + 9, message_box_y + 11, 166, message_box_text, ALIGN_LEFT);
    Set_Text_Background_Color(0x12);
    Set_Font_Colors(4, message_text_colors);
    Set_Font(4, 4, COLOR_SET_CUSTOM);
    Set_Font_Line_Spacing(2);
    Add_Wrap_Box(message_box_x, message_box_y, message_box_x + 57, message_box_y + 55);
    Draw_Wrapped_Text(message_box_x + 9, message_box_y + 10, 166, message_box_text, ALIGN_LEFT);
    if (notice_color_cycle == 1) {
        Apply_Rotated_Palette(0xF7, 8, notice_color_cycle_step);
        notice_color_cycle_step = (notice_color_cycle_step + 1) % 8;
    }
}

/* Gives player num_picks (1 or 2) picks of lair_sites[lair]'s treasure, listing them in
   books_and_retorts (realms, or 100 + a retort) and their number in *num_given: a book of the lair's
   realm three times in four, else a retort (a two-pick one only as both picks of two, never Myrran).
   No book once the wizard has 13, no retort once 6; Life and Death books exclude each other. */
void far Award_Lair_Books_And_Retorts(int player, int lair, int num_picks, int *num_given, int *books_and_retorts)
{
    register int *given = num_given;
    int retort;
    int i;
    signed char *retorts;       /* the wizard's 18 retorts, from alchemy on */
    int num_retorts;
    int roll;
    int num_books;
    int two_pick_retorts[NUM_TWO_PICK_RETORTS];
    int done;
    int ok;
    int tries;
    int realm;
    int j;

    two_pick_retorts[0] = RETORT_WARLORD;
    two_pick_retorts[1] = RETORT_CHANNELER;
    two_pick_retorts[2] = RETORT_DIVINE_POWER;
    two_pick_retorts[3] = RETORT_FAMOUS;
    two_pick_retorts[4] = RETORT_INFERNAL_POWER;
    *given = 0;
    done = 0;
    for (i = 0; i < num_picks && done == 0; i++) {
        num_retorts = 0;
        retorts = &wizard_records[player].alchemy;
        for (j = 0; j < NUM_RETORTS; j++)
            if (retorts[j] == 1) num_retorts++;
        roll = Roll_Die(100);
        num_books = 0;
        for (j = 0; j < REALM_ARCANE; j++)
            num_books += wizard_records[player].spell_books[j];
        if (num_retorts > MAX_PICKED_RETORTS - 1 && num_books > 12) done = -1;
        if (done != 0) continue;
        if (num_retorts > MAX_PICKED_RETORTS - 1) roll = 0;
        if (num_books > 12) roll = 100;
        if (roll < 75) {
            realm = Lair_Spell_Book_Realm(lair);
            ok = 1;
            /* Life, not with Death */
            if (realm == REALM_LIFE && wizard_records[player].spell_books[REALM_DEATH] > 0) ok = 0;
            /* Death, not with Life */
            if (realm == REALM_DEATH && wizard_records[player].spell_books[REALM_LIFE] > 0) ok = 0;
            if (ok == 1) {
                Add_Spell_Book(player, realm);
                books_and_retorts[*given] = realm;
                *given = *given + 1;
            }
        } else {
            for (tries = 0; tries < 100; tries++) {
                retort = Roll_Die(NUM_RETORTS) - 1;
                if (retorts[retort] != 0) continue;
                ok = 0;
                for (j = 0; j < NUM_TWO_PICK_RETORTS && ok == 0; j++)
                    if (two_pick_retorts[j] == retort) ok = 1;
                if (retort == RETORT_MYRRAN) ok = 0;
                if (ok == 1) {
                    /* BUG: a wizard with Life spell books can find Infernal Power in a lair, and one
                       with Death books Divine Power. Both are in two_pick_retorts, so they come only
                       here, past the tests below that bar them with those books. Fixed in CP 1.60. */
                    if (i == 0 && num_picks == 2) {
                        retorts[retort] = 1;
                        tries = 1000;
                        books_and_retorts[*given] = retort + TREASURE_RETORT;
                        *given = 1;
                        done = -1;
                    }
                } else {
                    ok = 1;
                    if (retort == RETORT_MYRRAN) ok = 0;
                    if (retort == RETORT_INFERNAL_POWER && wizard_records[player].spell_books[REALM_LIFE] > 0) ok = 0;
                    if (retort == RETORT_DIVINE_POWER && wizard_records[player].spell_books[REALM_DEATH] > 0) ok = 0;
                    if (ok == 1) {
                        retorts[retort] = 1;
                        books_and_retorts[*given] = retort + TREASURE_RETORT;
                        *given = *given + 1;
                        /* BUG: Famous found in a lair brings none of its 10 fame. Famous is in
                           two_pick_retorts, given only above, so this never runs. Fixed in CP 1.60. */
                        if (retort == RETORT_FAMOUS) wizard_records[player].fame += 10;
                        tries = 1000;
                    }
                }
            }
        }
    }
}

/* Returns the realm of the spell book that lair_sites[lair] yields: a node's own, Life from temples, Death
   from dungeons, keeps and ancient ruins, else random. */
int far Lair_Spell_Book_Realm(int lair)
{
    int realm;

    switch (lair_sites[lair].type) {
    case LAIR_CHAOS_NODE: realm = REALM_CHAOS; break;
    case LAIR_NATURE_NODE: realm = REALM_NATURE; break;
    case LAIR_SORCERY_NODE: realm = REALM_SORCERY; break;
    /* ancient and fallen temple */
    case LAIR_ANCIENT_TEMPLE: case LAIR_FALLEN_TEMPLE: realm = REALM_LIFE; break;
    /* dungeon, abandoned keep, ancient ruins */
    case LAIR_DUNGEON: case LAIR_ABANDONED_KEEP: case LAIR_RUINS: realm = REALM_DEATH; break;
    default: realm = Roll_Die(5) - 1; break;
    }
    return realm;
}

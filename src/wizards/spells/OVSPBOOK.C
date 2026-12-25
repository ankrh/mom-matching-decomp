/*
 * The human player's overland spell book, and playing a spell's animation, sound and music on the
 * overland map.
 */
#include "GLOBALS.H"

/* Draws the main screen darkened with the open spell book over it on the back page and saves it in
   page 2, for Draw_Overland_Spell_Book_Screen to restore; loads the spell book's 15 help regions. */
void far Save_Overland_Spell_Book_Screen(void)
{
    Reset_Screen_Space();
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Redraw_Main_Screen();
    Draw_Rectangle_Effect(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, RECTANGLE_DARKEN);   /* darken the whole screen */
    Draw_Picture(16, 10, spell_book_picture);
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    Load_LBX_Records_To_Buffer("hlpentry", HELP_SPELL_BOOK, help_regions, 0, 15, sizeof(struct Help_Region));
}

/* Redraws the overland spell book screen: the background Save_Overland_Spell_Book_Screen saved in page 2,
   under the open spell book at 16,10; the spell book's redraw routine. */
void far Draw_Overland_Spell_Book_Screen(void)
{
    Restore_Back_Page_From_Page_2();
    Draw_Overland_Spell_Book(16, 10);
}

/*
 * Runs the human player's overland spell book (the main screen's Spells), opened at the spell in
 * progress, until the player picks a spell to cast, aborts the one in progress or closes the book;
 * a picked spell, once any warning is confirmed, replaces the spell in progress (Start_Casting_Overland_Spell).
 */
void far Run_Overland_Spell_Book(void)
{
    int i;
    int x;
    int done;
    int input;
    int j;
    int found;
    int cast;
    int y;
    int close_button;
    int answer;
    int spell;
    int slot;              /* the picked spell's place, 0-11 (6-11 the right page) */
    int next_button;
    int prev_button;
    int spell_fields[12];  /* the left page's six rows, then the right page's */
    char spell_name[20];

    cast = 0;
    Stop_Shortage_Flash();
    Load_Picture_Base_Palette(spell_book_picture);
    Flag_Palette_Range(0, 0xDF);
    Unflag_Palette_Range(0xE0, 0xFF);
    Build_Shade_Remap_Table();
    Reset_Color_Cycle();
    Save_Overland_Spell_Book_Screen();
    Build_Overland_Spell_Book(SPELLS_OVERLAND, SPELLS_PER_PAGE);
    spell_book_mode = SPELL_BOOK_VIEW;
    found = 0;
    for (i = 0; i < num_spell_book_pages && found == 0; i++) {
        for (j = 0; j < spell_book_pages[i].num_spells && found == 0; j++) {
            if (abs(spell_book_pages[i].spells[j]) == wizard_records[PLAYER_HUMAN].casting_spell) {
                if (i % 2 == 1)
                    cur_spell_book_page = i - 1;
                else
                    cur_spell_book_page = i;
                found = 1;
            }
        }
    }
    if (found == 0)
        cur_spell_book_page = casting_spell_book_page;
    Set_Redraw_Routine(Draw_Overland_Spell_Book_Screen, 2);
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Shadow_Down(0, 3, 0, 0);
    Clear_Controls();
    Set_Help_Regions(help_regions, 15);
    x = 16;
    y = 12;
    for (i = 0; i < SPELLS_PER_PAGE; i++)
        spell_fields[i] = Add_Click_Area(x + 16, y + i * 22 + 17, x + 137, y + i * 22 + 34, "", -1);
    for (i = 0; i < SPELLS_PER_PAGE; i++)
        spell_fields[i + SPELLS_PER_PAGE] = Add_Click_Area(x + 148, y + i * 22 + 17, x + 268, y + i * 22 + 34, "", -1);
    close_button = Add_Click_Area(x + 159, y + 154, x + 177, y + 183, (char *)-1, -1);
    next_button = Add_Click_Area(x + 259, y + 2, x + 272, y + 15, "F", -1);
    prev_button = Add_Click_Area(x + 13, y + 2, x + 26, y + 14, "B", -1);
    done = 0;
    while (done == 0) {
        input = Get_Input();
        /* each row's help is its spell's HELP.LBX record; Spell of Return has record 657 */
        for (i = 0; i < SPELLS_PER_PAGE; i++) {
            if (spell_book_pages[cur_spell_book_page].num_spells > i) {
                if (abs(spell_book_pages[cur_spell_book_page].spells[i]) == SPELL_SPELL_OF_RETURN)
                    help_regions[i + 3].help_entry = HELP_ON_SPELL_OF_RETURN;
                else
                    help_regions[i + 3].help_entry = abs(spell_book_pages[cur_spell_book_page].spells[i]);
            } else {
                help_regions[i + 3].help_entry = HELP_NONE;
            }
        }
        for (i = 0; i < SPELLS_PER_PAGE; i++) {
            if (spell_book_pages[cur_spell_book_page + 1].num_spells > i) {
                /* LATENT BUG: a right-page spell in the row of a left-page Spell of Return would show Spell of
                   Return's help, and Spell of Return on the right page HELP.LBX record 214's. The test reads
                   spell_book_pages[cur_spell_book_page].spells[i], the left page's, not cur_spell_book_page + 1's;
                   but Spell of Return is never in this book, as List_Wizard_Spells leaves out its
                   ELIGIBILITY_NOT_IN_BOOKS. */
                if (abs(spell_book_pages[cur_spell_book_page].spells[i]) == SPELL_SPELL_OF_RETURN)
                    help_regions[i + 9].help_entry = HELP_ON_SPELL_OF_RETURN;
                else
                    help_regions[i + 9].help_entry = abs(spell_book_pages[cur_spell_book_page + 1].spells[i]);
            } else {
                help_regions[i + 9].help_entry = HELP_NONE;
            }
        }
        if (input == close_button) {
            Play_Click_Sound_2();
            done = 1;
        }
        if (input == next_button && num_spell_book_pages - 2 > cur_spell_book_page) {
            Play_Click_Sound_2();
            Animate_Casting_Book_Page_Turn(1, 0, 0);
            cur_spell_book_page += 2;
        }
        if (input == prev_button && cur_spell_book_page > 1) {
            Play_Click_Sound_2();
            Animate_Casting_Book_Page_Turn(0, 0, 0);
            cur_spell_book_page -= 2;
        }
        for (i = 0; i < SPELLS_PER_PAGE * 2; i++) {
            if (spell_fields[i] != input)
                continue;
            /* picking the spell in progress offers to abort it; spell -1 is no spell to cast */
            if (i < SPELLS_PER_PAGE) {
                if (spell_book_pages[cur_spell_book_page].num_spells > i) {
                    Play_Click_Sound();
                    slot = i;
                    spell = spell_book_pages[cur_spell_book_page].spells[i];
                    if (spell == wizard_records[PLAYER_HUMAN].casting_spell) {
                        spell = -1;
                        strcpy(message_buffer, "Do you wish to abort your ");
                        Far_String_Copy(spell_name, 0, spell_data[wizard_records[PLAYER_HUMAN].casting_spell].name);
                        strcat(message_buffer, spell_name);
                        strcat(message_buffer, " spell?");
                        answer = Show_Confirm_Box(message_buffer);
                        if (answer == 1) {
                            wizard_records[PLAYER_HUMAN].casting_cost_left = 0;
                            wizard_records[PLAYER_HUMAN].casting_cost = 0;
                            wizard_records[PLAYER_HUMAN].casting_spell = SPELL_NONE;
                            spell = -1;
                            done = 1;
                        }
                    }
                } else {
                    spell = -1;
                }
            } else {
                if (spell_book_pages[cur_spell_book_page + 1].num_spells > i - SPELLS_PER_PAGE) {
                    Play_Click_Sound();
                    spell = spell_book_pages[cur_spell_book_page + 1].spells[i - SPELLS_PER_PAGE];
                    slot = i;
                    if (spell == wizard_records[PLAYER_HUMAN].casting_spell) {
                        spell = -1;
                        strcpy(message_buffer, "Do you wish to abort your ");
                        Far_String_Copy(spell_name, 0, spell_data[wizard_records[PLAYER_HUMAN].casting_spell].name);
                        strcat(message_buffer, spell_name);
                        strcat(message_buffer, " spell?");
                        answer = Show_Confirm_Box(message_buffer);
                        if (answer == 1) {
                            wizard_records[PLAYER_HUMAN].casting_cost_left = 0;
                            wizard_records[PLAYER_HUMAN].casting_cost = 0;
                            wizard_records[PLAYER_HUMAN].casting_spell = SPELL_NONE;
                            done = 1;
                        }
                    }
                } else {
                    spell = -1;
                }
            }
            if (spell > -1) {
                /* another spell: the one in progress, and the mana spent on it, is given up first */
                if (wizard_records[PLAYER_HUMAN].casting_spell > SPELL_NONE) {
                    strcpy(message_buffer, "Do you wish to abort your ");
                    Far_String_Copy(spell_name, 0, spell_data[wizard_records[PLAYER_HUMAN].casting_spell].name);
                    strcat(message_buffer, spell_name);
                    strcat(message_buffer, " spell?");
                    answer = Show_Confirm_Box(message_buffer);
                    if (answer == 1) {
                        wizard_records[PLAYER_HUMAN].casting_cost_left = wizard_records[PLAYER_HUMAN].casting_cost_left
                            - wizard_records[PLAYER_HUMAN].casting_cost;
                        wizard_records[PLAYER_HUMAN].casting_cost = 0;
                        wizard_records[PLAYER_HUMAN].casting_spell = SPELL_NONE;
                    } else {
                        spell = -1;
                    }
                } else {
                    answer = 1;
                }
                Confirm_Overland_Spell_Choice(spell, &answer);
                if (answer == 1) {
                    done = 1;
                    cast = 1;
                    wizard_records[PLAYER_HUMAN].casting_spell = spell;
                }
            }
        }
        Set_Redraw_Routine(Draw_Overland_Spell_Book_Screen, 2);
        if (done == 0) {
            Clear_Controls();
            x = 16;
            y = 12;
            for (i = 0; i < SPELLS_PER_PAGE; i++)
                spell_fields[i] = Add_Click_Area(x + 16, y + i * 22 + 17, x + 137, y + i * 22 + 34, "", -1);
            for (i = 0; i < SPELLS_PER_PAGE; i++)
                spell_fields[i + SPELLS_PER_PAGE] = Add_Click_Area(x + 148, y + i * 22 + 17, x + 268,
                    y + i * 22 + 34, "", -1);
            /* now Esc closes it too */
            close_button = Add_Click_Area(x + 159, y + 154, x + 177, y + 183, HOTKEY_ESC, -1);
            next_button = Add_Click_Area(x + 259, y + 2, x + 272, y + 15, "F", -1);
            prev_button = Add_Click_Area(x + 13, y + 2, x + 26, y + 14, "B", -1);
            Set_Draw_To_Back_Page();
            Draw_Overland_Spell_Book_Screen();
            Show_Back_Page();
        }
    }
    Disable_Redraw_Routine();
    cur_screen = SCREEN_MAIN;
    casting_spell_book_page = cur_spell_book_page;
    Clear_Controls();
    Start_Shortage_Flash();
    Clear_Help_Regions();
    if (cast == 1)
        Start_Casting_Overland_Spell(PLAYER_HUMAN, spell, slot);
    else
        Dissolve_To_Main_Screen();
}

/*
 * Makes spell the one player is casting and sets its cost: the Additional Power panel or the item
 * screen for the human player, triple power for a computer wizard's Additional Power spell. When the
 * human player's skill left and mana cover it, it is cast at once and 1 returned, else 0. slot is
 * the spell's place in the spell book (0-11), for the Additional Power panel.
 * Changed in CP 1.60 (W179AI): a computer wizard, like the human, casts at once when its skill left
 * this turn and its mana cover the cost.
 */
int far Start_Casting_Overland_Spell(int player, int spell, int slot)
{
    int castable;          /* what may be spent this turn: the smaller of skill left and mana */
    int cast;
    int item;
    int reduction;         /* never set */

    cast = 0;
    wizard_records[player].casting_spell = spell;
    castable = wizard_records[player].skill_left > wizard_records[player].mana ? wizard_records[player].mana
                                                          : wizard_records[player].skill_left;
    if (spell_data[spell].type >= SPELL_TYPE_VARIABLE && player == PLAYER_HUMAN) {
        wizard_records[player].casting_cost_left = Calculate_Spell_Cost(PLAYER_HUMAN, spell, 0);
        Run_Overland_Additional_Power(spell, slot);
    } else if (spell_data[spell].type == SPELL_TYPE_ITEM_CREATION) {
        /* item creation: the new item waits in a spare item_list record */
        if (spell == SPELL_ENCHANT_ITEM) {
            if (player == PLAYER_HUMAN) {
                wizard_records[player].casting_cost_left = Run_New_Item_Screen(PLAYER_HUMAN, 0);
                /* BUG: a rival's Suppress Magic counters the player's Enchant Item by the cost of the last
                   random or premade item, not the new item's, and always when that is 0. casting_cost is
                   read from item_list[SCRATCH_ITEM], the scratch record of random and premade items, while
                   Run_New_Item_Screen designs the item in item_list[DESIGNED_ITEM]. Fixed in CP 1.60. */
                wizard_records[player].casting_cost = item_list[SCRATCH_ITEM].cost;
                Reset_Screen_Space();
            } else {
                item = Create_Random_Item(NO_ARTIFACT, wizard_records[player].spell_books, 1000);
                wizard_records[player].casting_cost = item_list[item].cost;
                /* BUG: a computer wizard's Enchant Item is dropped at once, so it never makes an item.
                   casting_cost_left is set to its old value, 0 once the last spell is done, less the
                   never-set percent reduction of it, not to the item's cost less the reduction; at 0 the
                   spell is dropped below. Fixed in CP 1.60. */
                wizard_records[player].casting_cost_left = wizard_records[player].casting_cost_left
                    - (int)((long)wizard_records[player].casting_cost_left * reduction / 100);
                Far_Copy(&item_list[SCRATCH_ITEM - player], &item_list[item], sizeof(struct Item_Record));
                Destroy_Item(item);
            }
        }
        if (spell == SPELL_CREATE_ARTIFACT) {
            if (player == PLAYER_HUMAN) {
                wizard_records[player].casting_cost_left = Run_New_Item_Screen(PLAYER_HUMAN, 1);
                /* BUG: a rival's Suppress Magic counters the player's Create Artifact by the cost of the last
                   random or premade item in item_list[SCRATCH_ITEM], as for Enchant Item above. Fixed in CP
                   1.60. */
                wizard_records[player].casting_cost = item_list[SCRATCH_ITEM].cost;
                Reset_Screen_Space();
            } else {
                item = Create_Random_Item(ONLY_ARTIFACT, wizard_records[player].spell_books, 30000);
                wizard_records[player].casting_cost = item_list[item].cost;
                /* BUG: a computer wizard's Create Artifact is dropped at once, so it never makes an
                   artifact: casting_cost_left is its old value less the never-set reduction, as for Enchant
                   Item above. Fixed in CP 1.60. */
                wizard_records[player].casting_cost_left = wizard_records[player].casting_cost_left
                    - (int)((long)wizard_records[player].casting_cost_left * reduction / 100);
                Far_Copy(&item_list[SCRATCH_ITEM - player], &item_list[item], sizeof(struct Item_Record));
                Destroy_Item(item);
            }
        }
        if (wizard_records[player].casting_cost_left == 0) {      /* no item designed: nothing to cast */
            wizard_records[player].casting_cost = 0;
            wizard_records[player].casting_spell = SPELL_NONE;
        }
    } else {
        if (spell == SPELL_SPELL_OF_MASTERY) {          /* Spell of Mastery: every wizard is told */
            Show_Mastery_Started_Screen(player);
            Enchantment_Spell_Relations(player, SPELL_SPELL_OF_MASTERY, 1);
        }
        wizard_records[player].casting_cost = spell_data[spell].cost;
        wizard_records[player].casting_cost_left = Calculate_Spell_Cost(player, spell, 0);
        if (player != PLAYER_HUMAN && spell_data[spell].type >= SPELL_TYPE_VARIABLE) {
            wizard_records[player].casting_cost_left *= 3;
            wizard_records[player].casting_cost *= 3;
        }
        if (wizard_records[player].casting_cost_left > wizard_records[player].casting_cost)
            wizard_records[player].casting_cost = wizard_records[player].casting_cost_left;
    }
    if (wizard_records[player].casting_spell != SPELL_NONE) {
        /* the human player casts at once what this turn can pay */
        if (player == PLAYER_HUMAN) {
            if (wizard_records[player].casting_cost_left < castable)
                castable = wizard_records[player].casting_cost_left;
            if (castable < 0)
                castable = 0;
            if (wizard_records[player].casting_cost_left <= castable) {
                wizard_records[player].skill_left -= castable;
                wizard_records[player].mana -= castable;
                if (player == PLAYER_HUMAN)                        /* always so here */
                    Dissolve_To_Main_Screen();
                cast = 1;
                Cast_Overland_Spell(player);
            }
        }
    } else {
        wizard_records[player].casting_cost = 0;
    }
    if (spell > SPELL_NONE && spell_data[spell].type < SPELL_TYPE_ITEM_CREATION && player == PLAYER_HUMAN)
        Dissolve_To_Main_Screen();
    return cast;
}

/*
 * Warns the human player when the overland spell picked from the spell book would do nothing
 * (MESSAGE.LBX 12-17) and asks whether to cast it anyway; *answer (1 to cast) becomes the reply,
 * or 0 for Holy Weapon under Holy Arms, and stays as it was when there is nothing to warn of.
 */
void far Confirm_Overland_Spell_Choice(int spell, int *answer)
{
    int i;
    int cast;
    int player;
    unsigned char far *enchantments;
    int found;

    cast = *answer;
    if (spell == SPELL_PLANE_SHIFT) {                   /* Plane Shift: any wizard's Planar Seal */
        found = 0;
        for (i = 0; i < num_players; i++) {
            if (wizard_records[i].enchantments[GLOBAL_PLANAR_SEAL] > 0)
                found = 1;
        }
        if (found == 1) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ASK_PLANAR_SEAL, 1, MESSAGE_RECORD_SIZE);
            cast = Show_Confirm_Box(message_buffer);
        }
    }
    if (spell == SPELL_INCARNATION || spell == SPELL_SUMMON_HERO || spell == SPELL_SUMMON_CHAMPION) {
        found = First_Empty_Hero_Slot(PLAYER_HUMAN);
        if (found == -1) {                              /* no room for another hero */
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ASK_NO_HERO_SLOT, 1, MESSAGE_RECORD_SIZE);
            cast = Show_Confirm_Box(message_buffer);
        }
    }
    if (spell == SPELL_DISJUNCTION_TRUE || spell == SPELL_DISJUNCTION || spell == SPELL_SPELL_BINDING) {
        found = 0;                                      /* no other wizard has an enchantment */
        for (player = 1; player < num_players && found == 0; player++) {
            enchantments = (unsigned char far *)wizard_records[player].enchantments;
            for (i = 0; i < NUM_GLOBAL_ENCHANTMENTS && found == 0; i++) {
                if (enchantments[i] > 0)
                    found++;
            }
        }
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ASK_NO_GLOBALS, 1, MESSAGE_RECORD_SIZE);
            cast = Show_Confirm_Box(message_buffer);
        }
    }
    /* BUG: when the player picks another spell but chooses to keep the one in progress, a stray warning
       can come up, and a yes to it replaces the spell in progress with spell -1, which is no spell.
       Run_Overland_Spell_Book still calls this then, with spell -1, and the type tests below read
       spell_data[-1]: the far pointer's offset wraps, so they read whatever lies near 64K past
       spell_data's start. */
    if (spell_data[spell].type == SPELL_TYPE_AGAINST_WIZARD
        || spell_data[spell].type == SPELL_TYPE_VARIABLE_AGAINST_WIZARD) {   /* aimed at another wizard */
        found = 0;                                      /* none met with a fortress standing */
        for (player = 1; player < num_players; player++) {
            if (wizard_records[PLAYER_HUMAN].contacted[player] == 1 && wizard_fortresses[player].active == 1)
                found = 1;
        }
        if (found == 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ASK_NO_CONTACT, 1, MESSAGE_RECORD_SIZE);
            cast = Show_Confirm_Box(message_buffer);
        }
    }
    /* an Enchantment: does the player have it already? */
    if (spell_data[spell].type == SPELL_TYPE_GLOBAL_ENCHANTMENT) {
        enchantments = (unsigned char far *)wizard_records[PLAYER_HUMAN].enchantments;
        if (enchantments[spell_data[spell].effect.w] > 0) {
            Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_ASK_GLOBAL_ALREADY_CAST, 1,
                MESSAGE_RECORD_SIZE);
            cast = Show_Confirm_Box(message_buffer);
        }
    }
    /* Holy Weapon under Holy Arms */
    if (spell == SPELL_HOLY_WEAPON && wizard_records[PLAYER_HUMAN].enchantments[GLOBAL_HOLY_ARMS] > 0) {
        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_HOLY_ARMS_IN_EFFECT, 1, MESSAGE_RECORD_SIZE);
        Show_Warning(message_buffer);
        cast = 0;
    }
    *answer = cast;
}

/* Redraws the overland main screen on the back page and shows it. */
void far Redraw_And_Show_Main_Screen(void)
{
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Redraw_Main_Screen();
    Show_Back_Page();
}

/* Redraws the overland main screen on the back page and dissolves the shown page into it. */
void far Dissolve_To_Main_Screen(void)
{
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Redraw_Main_Screen();
    Dissolve_To_Back_Page();
}

/*
 * Tells the human player, with a picture and music, that counter_player's counter_spell (a Spell
 * Ward, Consecration, Nightshade, Suppress Magic, Spell Blast, Disjunction and the like) made
 * caster's overland spell fizzle; nothing when neither wizard is the human player.
 */
int far Show_Overland_Fizzle_Message(int caster, int counter_player, int spell, char *counter_spell)
{
    int length;
    int fizzle_picture;
    char spell_name[20];

    if (caster != PLAYER_HUMAN && counter_player != PLAYER_HUMAN)
        return 0;
    Reset_Screen_Space();
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Show_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    ai_refresh_needed = 1;
    Fade_Music_And_Stop_Sound();
    Mark_Space(screen_space);
    fizzle_picture = Append_LBX_Entry_To_Space("Specfx", 50, screen_space);
    spell_music = Append_LBX_Entry_To_Space("MUSIC", MUSIC_SPELL_FAILURE, screen_space);
    if (settings.background_music == 1)
        Play_Music_Or_Sound(spell_music);
    if (counter_player == PLAYER_HUMAN) {
        strcpy(message_buffer, "Your ");
    } else {
        strcpy(message_buffer, wizard_records[counter_player].name);
        length = strlen(wizard_records[counter_player].name);
        if (wizard_records[counter_player].name[length - 1] == 's')
            strcat(message_buffer, "' ");
        else
            strcat(message_buffer, "'s ");
    }
    strcat(message_buffer, counter_spell);
    strcat(message_buffer, " spell has caused ");
    if (caster == PLAYER_HUMAN) {
        strcat(message_buffer, "your ");
    } else {
        strcat(message_buffer, wizard_records[caster].name);
        length = strlen(wizard_records[caster].name);
        if (wizard_records[caster].name[length - 1] == 's')
            strcat(message_buffer, "' ");
        else
            strcat(message_buffer, "'s ");
    }
    Far_String_Copy(spell_name, 0, spell_data[spell].name);
    strcat(message_buffer, spell_name);
    strcat(message_buffer, " spell to fizzle.");
    Copy_Shown_Page_To_Back_Page();
    Show_Back_Page();
    Show_Realm_Notice(160, 80, NOTICE_RED, message_buffer, 0, fizzle_picture, -1, 7, 0, 0, 0,
        NOTICE_CYCLE_11_COLORS, 0);
    Reset_Screen_Space();
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Show_Back_Page();
    Fade_Music_And_Stop_Sound();
    Play_Background_Music();
    Undo_Space_To_Mark(screen_space);
    /* LATENT BUG: once the message is shown, a caller reading the result would get an arbitrary
       value. The routine ends without a return value, so it returns whatever AX holds; every caller
       ignores the result. */
}

/*
 * Loads the music of spell's realm from MUSIC.LBX into spell_music. The realms' pieces lie in
 * alphabetical order (Arcane, Chaos, Death, Life, Nature, Sorcery) from first_entry: 0 for most
 * spells, 6 for a city curse.
 */
void far Load_Spell_Music(int spell, int first_entry)
{
    if (spell_data[spell].realm == REALM_LIFE)
        spell_music = Load_LBX_Entry_Into_Space("MUSIC", first_entry + 3, music_buf);
    else if (spell_data[spell].realm == REALM_CHAOS)
        spell_music = Load_LBX_Entry_Into_Space("MUSIC", first_entry + 1, music_buf);
    else if (spell_data[spell].realm == REALM_SORCERY)
        spell_music = Load_LBX_Entry_Into_Space("MUSIC", first_entry + 5, music_buf);
    else if (spell_data[spell].realm == REALM_DEATH)
        spell_music = Load_LBX_Entry_Into_Space("MUSIC", first_entry + 2, music_buf);
    else if (spell_data[spell].realm == REALM_NATURE)
        spell_music = Load_LBX_Entry_Into_Space("MUSIC", first_entry + 4, music_buf);
    else                                        /* Arcane */
        spell_music = Load_LBX_Entry_Into_Space("MUSIC", first_entry, music_buf);
}

/*
 * Sets aside a block of screen_space, then loads spell's animation after it into spell_animation
 * from CMBTFX.LBX or SPECFX.LBX: a set one for many spells, else the summoning one or its realm's.
 * Returns 1 when it is a large animation, drawn further up and left.
 */
int far Load_Spell_Animation(int spell)
{
    int big;

    Allocate_Next_Space_Block(screen_space, 0x3F2);
    big = 0;
    switch (spell) {
    case SPELL_FIREBALL: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 23, screen_space); break;
    case SPELL_MAGIC_VORTEX: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 25, screen_space); break;
    case SPELL_FLAME_STRIKE: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 33, screen_space); break;
    case SPELL_FIRE_BOLT: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 0, screen_space); break;
    case SPELL_DISRUPT: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 1, screen_space); break;
    case SPELL_WARP_WOOD: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 2, screen_space); break;
    case SPELL_WARP_LIGHTNING: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 3, screen_space); break;
    case SPELL_DISINTEGRATE: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 4, screen_space); break;
    case SPELL_DOOM_BOLT: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 5, screen_space); break;
    case SPELL_LIFE_DRAIN: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 6, screen_space); break;
    case SPELL_POSSESSION: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 8, screen_space); break;
    case SPELL_STAR_FIRES: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 9, screen_space); break;
    case SPELL_DISPEL_EVIL: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 10, screen_space); break;
    case SPELL_ICE_BOLT: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 11, screen_space); break;
    case SPELL_PETRIFY: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 12, screen_space); break;
    case SPELL_WEB: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 13, screen_space); break;
    case SPELL_EARTH_TO_MUD: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 14, screen_space); big = 1; break;
    case SPELL_CRACKS_CALL: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 15, screen_space); break;
    case SPELL_PSIONIC_BLAST: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 16, screen_space); break;
    case SPELL_VERTIGO: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 17, screen_space); break;
    case SPELL_BANISH: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 19, screen_space); break;
    case SPELL_CONFUSION: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 20, screen_space); break;
    case SPELL_MIND_STORM: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 21, screen_space); break;
    case SPELL_DISPEL_MAGIC_TRUE:
    case SPELL_DISPEL_MAGIC: spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 26, screen_space); break;
    case SPELL_CHANGE_TERRAIN: spell_animation = Append_LBX_Entry_To_Space("specfx", 8, screen_space); break;
    case SPELL_STASIS: spell_animation = Append_LBX_Entry_To_Space("specfx", 53, screen_space); break;
    case SPELL_DISENCHANT_TRUE: spell_animation = Append_LBX_Entry_To_Space("specfx", 9, screen_space); break;
    case SPELL_SPELL_BLAST: spell_animation = Append_LBX_Entry_To_Space("specfx", 40, screen_space); break;
    case SPELL_DISJUNCTION_TRUE: spell_animation = Append_LBX_Entry_To_Space("specfx", 47, screen_space); break;
    case SPELL_SPELL_BINDING: spell_animation = Append_LBX_Entry_To_Space("specfx", 44, screen_space); break;
    case SPELL_CORRUPTION: spell_animation = Append_LBX_Entry_To_Space("specfx", 7, screen_space); break;
    case SPELL_WARP_NODE: spell_animation = Append_LBX_Entry_To_Space("specfx", 13, screen_space); break;
    case SPELL_RAISE_VOLCANO: spell_animation = Append_LBX_Entry_To_Space("SPECFX", 11, screen_space); break;
    case SPELL_CALL_THE_VOID: spell_animation = Append_LBX_Entry_To_Space("specfx", 12, screen_space); break;
    case SPELL_SUBVERSION: spell_animation = Append_LBX_Entry_To_Space("specfx", 43, screen_space); break;
    case SPELL_BLACK_WIND:
    case SPELL_WORD_OF_DEATH:
    case SPELL_DEATH_SPELL: big = 1; spell_animation = Append_LBX_Entry_To_Space("specfx", 14, screen_space); break;
    case SPELL_DRAIN_POWER: spell_animation = Append_LBX_Entry_To_Space("specfx", 42, screen_space); break;
    case SPELL_CRUEL_UNMINDING: spell_animation = Append_LBX_Entry_To_Space("specfx", 41, screen_space); break;
    case SPELL_DISENCHANT_AREA: spell_animation = Append_LBX_Entry_To_Space("specfx", 9, screen_space); break;
    case SPELL_DISJUNCTION: spell_animation = Append_LBX_Entry_To_Space("specfx", 48, screen_space); break;
    case SPELL_FIRE_STORM: spell_animation = Append_LBX_Entry_To_Space("specfx", 6, screen_space); break;
    case SPELL_ICE_STORM: spell_animation = Append_LBX_Entry_To_Space("specfx", 10, screen_space); break;
    case SPELL_CALL_LIGHTNING: spell_animation = Append_LBX_Entry_To_Space("CMBTFX", 24, screen_space); break;
    default:
        if ((spell_data[spell].type == SPELL_TYPE_SUMMONING && spell != SPELL_FLOATING_ISLAND)
            || spell == SPELL_RAISE_DEAD || spell == SPELL_ANIMATE_DEAD) {
            spell_animation = Append_LBX_Entry_To_Space("cmbtfx", 22, screen_space);
            big = 0;
        } else {
            spell_animation = Append_LBX_Entry_To_Space("specfx", spell_data[spell].realm, screen_space);
            big = 1;
        }
        break;
    }
    return big;
}

/* Loads spell's sound (SOUNDFX, or NEWSOUND for a negative entry) into spell_sound when Sound
   Effects are on, else sets spell_sound to -1 (none); the overland copy of Load_Combat_Spell_Sound. */
void far Load_Spell_Sound(int spell)
{
    if (settings.sound_effects == 1) {
        if (spell_data[spell].sound > -1)
            spell_sound = Append_LBX_Entry_To_Space("SOUNDFX", spell_data[spell].sound, screen_space);
        else
            spell_sound = Append_LBX_Entry_To_Space("NEWSOUND", abs(spell_data[spell].sound), screen_space);
    } else {
        spell_sound = -1;
    }
}

/*
 * Plays the loaded spell_animation over map square x, y on plane with spell_sound: moves the map
 * view there, waits 3 frames, then plays at least 12 frames, and puts the map view back.
 * Changed in CP 1.60 (W615FIX): it no longer puts the map view back where it was after the
 * animation; the view stays on the spell's square.
 */
void far Play_Overland_Spell_Animation(int x, int y, int plane)
{
    int screen_x;
    int screen_y;
    int silence;
    int old_map_view_x;
    int old_map_view_y;
    int old_map_plane;
    int i;
    int frames;

    screen_x = x;
    screen_y = y;
    silence = Append_LBX_Entry_To_Space("soundfx", SOUND_SILENCE, screen_space);
    frames = Get_Picture_Frame_Count(spell_animation);
    if (frames < 12)
        frames = 12;
    old_map_view_x = map_view_x;
    old_map_view_y = map_view_y;
    old_map_plane = map_plane;
    Show_Square_In_Map_View(&map_view_x, &map_view_y, x, y, plane);
    map_plane = plane;
    Square_To_Map_View_Position(map_view_x, map_view_y, &screen_x, &screen_y);
    if (spell_sound != -1)
        Play_Music_Or_Sound(spell_sound);
    for (i = 0; i < frames + 3; i++) {
        Mark_Time();
        Redraw_Main_Screen();
        if (i >= 3)
            /* one square up and left */
            Draw_Clipped_Picture(screen_x - MAP_SQUARE_WIDTH, screen_y - MAP_SQUARE_HEIGHT,
                spell_animation);
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    Mark_Time();
    Wait_Ticks_After_Mark(5);
    Play_Music_Or_Sound(silence);
    map_view_x = old_map_view_x;
    map_view_y = old_map_view_y;
    map_plane = old_map_plane;
}

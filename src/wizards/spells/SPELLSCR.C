/*
 * The screens of overland spells being cast: a summoning, a spell on a city, a global spell, and the
 * choice of a wizard to cast one on.
 */
#include "GLOBALS.H"
int wizard_target_background;
int work_picture_buf1; /* scratch picture buffer, allocated anew by each screen that uses it */
int work_picture_buf2; /* a second scratch picture buffer, as work_picture_buf1 */
int summoned_picture; /* the summoned unit's MONSTER.LBX picture, or the item, hero or champion one */
int summon_front_picture; /* drawn over the summoned picture */
int summon_background_picture; /* drawn once into the background */
int summon_back_picture; /* drawn under the summoned picture */
int spell_screen_picture3; /* the Additional Power slider's bar, or the new-item screen's next-picture arrow */
int spell_screen_picture2; /* the Additional Power slider's knob, or the new-item screen's previous-picture arrow */
int casting_wizard_mood_picture;
char unused_CA46[6];
int leave_screen; /* 1 ends the screen's input or animation loop */
int showing_prompt; /* 1 while the screen asks the player to pick (its prompt caption), 0 once it shows the result */
int spell_screen_subject; /* by screen: the casting or targeted wizard, the city, the spell book slot, or 1
                             if Disjunction or Spell Binding took */
int spell_screen_detail; /* the city view's hidden feature (100-106, 0 none), or 1 once Disjunction's highlight shows */

/*
 * Loads the summoning screen of player summoning unit_type (-1 an enchanted item, -2 or -3 a hero,
 * -20 or -30 a champion): its background drawn to page 2, the realm's palette and the pictures.
 */
void far Load_Summoning_Screen(int unit_type, int player)
{
    /* the summoned unit's realm (race 15-20), Arcane for an item or hero; then its SPELLSCR.LBX palette */
    int palette;
    int picture;

    if (unit_type < 0) {
        palette = RACE_ARCANE;
    } else {
        palette = unit_types[unit_type].race;
    }
    palette = palette + 46;
    Mark_Space(screen_space);
    summon_background_picture = Append_LBX_Entry_To_Space("Spellscr", 9, screen_space);
    picture = Append_LBX_Entry_To_Space("Spellscr", palette, screen_space);
    Load_Picture_Base_Palette(picture);
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Draw_Picture(30, 42, summon_background_picture);
    Save_Back_Page_To_Page_2();
    Undo_Space_To_Mark(screen_space);
    Mark_Space(screen_space);
    summon_back_picture = Append_LBX_Entry_To_Space("Spellscr", 10, screen_space);
    summon_front_picture = Append_LBX_Entry_To_Space("Spellscr", 11, screen_space);
    if (unit_type > 0) {
        /* MONSTER.LBX's pictures begin with Magic Spirit's, the first of them */
        summoned_picture = Append_LBX_Entry_To_Space("Monster",
            unit_type - spell_data[SPELL_MAGIC_SPIRIT].effect.w, screen_space);
    } else {
        if (unit_type == SUMMONED_ITEM) {
            summoned_picture = Append_LBX_Entry_To_Space("Monster", 46, screen_space);
        }
        if (unit_type == SUMMONED_HERO || unit_type == SUMMONED_CHAMPION) {
            summoned_picture = Append_LBX_Entry_To_Space("Monster", 45, screen_space);
        }
        if (unit_type == SUMMONED_HEROINE || unit_type == SUMMONED_FEMALE_CHAMPION) {
            summoned_picture = Append_LBX_Entry_To_Space("Monster", 44, screen_space);
        }
    }
    casting_wizard_picture = Append_LBX_Entry_To_Space("Spellscr", wizard_records[player].portrait + 46, screen_space);
    picture = Append_LBX_Entry_To_Space("Spellscr", palette, screen_space);
    Load_Picture_Base_Palette(picture);
    Apply_Palette();
}

/*
 * Redraws the summoning screen: the casting wizard, the summoned unit (rising for the first 30
 * frames when the player casts it with spell animations on), and the caption "<unit> Summoned",
 * "Item Enchanted", "Hero Summoned" or "Champion Summoned" by hovered_spell_screen_control.
 */
void far Draw_Summoning_Screen(void)
{
    int x;     /* the screen's left edge */
    register int y;     /* and top */

    x = 30;
    y = 42;
    Restore_Back_Page_From_Page_2();
    Set_Window(x + 7, y + 8, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);
    Draw_Clipped_Picture(x + 8, y + 3, casting_wizard_picture);
    Draw_Picture(x + 55, y + 54, summon_back_picture);
    Set_Window(0, 0, SCREEN_WIDTH - 1, y + 105);
    if (animation_frame < 30 && settings.spell_animations == 1 && spell_screen_subject == 0) {
        Draw_Clipped_Picture(x + 76, y + 110 - animation_frame * 3, summoned_picture);
    } else {
        Draw_Clipped_Picture(x + 76, y + 18, summoned_picture);
    }
    Draw_Picture(x + 64, y + 80, summon_front_picture);
    Set_Text_Shadow_Color(0x10);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Text_Background_Color(0xBE);
    if (hovered_spell_screen_control > 0) {
        strcpy(message_buffer,
            unit_types[spell_data[wizard_records[spell_screen_subject].casting_spell].effect.w].name);
        strcat(message_buffer, " Summoned");
    } else if (hovered_spell_screen_control == -1) {
        strcpy(message_buffer, "Item Enchanted");
    } else if (hovered_spell_screen_control > -10) {
        strcpy(message_buffer, "Hero Summoned");
    } else {
        strcpy(message_buffer, "Champion Summoned");
    }
    Draw_String_Centered(x + 90, y + 117, message_buffer);
}

/*
 * Shows player summoning unit_type (as Load_Summoning_Screen) to the music of the spell's rarity
 * (RARITY_VERY_RARE for items and heroes), for 130 frames, 40 with spell animations off, or a click.
 */
void far Run_Summoning_Screen(int unit_type, int rarity, int player)
{
    int done_control;   /* the whole screen's click area */
    int input;
    int num_frames;

    Fade_Music_And_Stop_Sound();
    spell_music = Load_LBX_Entry_Into_Space("Music", rarity + MUSIC_SUMMONING, music_buf);
    if (settings.background_music == 1) {
        Play_Music_Or_Sound(spell_music);
    }
    animation_frame = 0;
    spell_screen_subject = player;
    hovered_spell_screen_control = unit_type;
    Reset_Screen_Space();
    Redraw_And_Show_Main_Screen();
    Load_Summoning_Screen(unit_type, player);
    Set_Redraw_Routine(Draw_Summoning_Screen, 2);
    screen_transition = TRANSITION_DISSOLVE;
    Clear_Controls();
    done_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
    if (settings.spell_animations == 1) {
        num_frames = 130;
    } else {
        num_frames = 40;
    }
    leave_screen = 0;
    for (animation_frame = 0; animation_frame < num_frames && leave_screen == 0; animation_frame++) {
        Mark_Time();
        input = Get_Input();
        if (input == done_control) {
            leave_screen = 1;
        }
        Set_Draw_To_Back_Page();
        Draw_Summoning_Screen();
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
        screen_transition = TRANSITION_NONE;
    }
    Disable_Redraw_Routine();
    Dissolve_To_Main_Screen();
    Fade_Music_And_Stop_Sound();
    Undo_Space_To_Mark(screen_space);
    Play_Background_Music();
    Set_Mouse_Regions(1, player == PLAYER_HUMAN ? &standard_mouse_regions[0] : &standard_mouse_regions[2]);
}

/*
 * Sets up the view of city spell_screen_subject that spell is cast on by player: its frame with "<size> of <city>"
 * and "You cast <spell>" or "<wizard> casts <spell>", saved to page 2, and its area controls' table.
 */
void far Load_City_Spell_View(int spell, int player)
{
    char name[26];  /* the city's name, then the spell's */

    Copy_Shown_Page_To_Back_Page();
    city_spell_view_picture = Load_LBX_Entry_Into_Space("spellscr", 73, screen_space);
    Set_Draw_To_Back_Page();
    Draw_Picture(53, 38, city_spell_view_picture);
    Set_Text_Shadow_Color(0x11);
    Set_Font_Style_Shadow_Down(5, 5, 0, 0);
    strcpy(message_buffer, city_size_names[city_list[spell_screen_subject].size]);
    strcat(message_buffer, " of ");
    Far_String_Copy(name, 0, city_list[spell_screen_subject].name);
    strcat(message_buffer, name);
    Draw_String_Centered(160, 44, message_buffer);
    Set_Text_Shadow_Color(0x11);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Text_Background_Color(0x18);
    if (player == PLAYER_HUMAN) {
        strcpy(message_buffer, "You cast ");
    } else {
        strcpy(message_buffer, wizard_records[player].name);
        strcat(message_buffer, " casts ");
    }
    Far_String_Copy(name, 0, spell_data[spell].name);
    strcat(message_buffer, name);
    Draw_String_Centered(160, 164, message_buffer);
    Save_Back_Page_To_Page_2();
    Near_Allocate_Mark();
    city_view_area_controls = Near_Allocate_First(MAX_CITY_VIEW_AREAS * sizeof(int));
}

/*
 * Redraws the view of a city a spell is cast on: city spell_screen_subject's city view (the feature
 * spell_screen_detail, if any, given its lot but not drawn) and the name of the building or feature pointed at (control
 * hovered_spell_screen_control), "Destroyed" above a building that is gone.
 */
void far Draw_City_Spell_View(void)
{
    int x;      /* the window's left edge */
    int y;      /* and top */
    int area;   /* city_view_areas index */

    x = 53;
    y = 38;
    Restore_Back_Page_From_Page_2();
    Draw_City_View(spell_screen_subject, x + 5, y + 27, spell_screen_detail, spell_screen_detail);
    for (area = 0; area < num_city_view_area_controls; area++) {
        if (city_view_area_controls[area] == hovered_spell_screen_control) {
            Set_Font_Style_Outline(1, 0, 0, 0);
            Set_Text_Background_Color(8);
            if (city_view_areas[area].building >= FEATURE_SUMMONING_CIRCLE) {
                Draw_String_Centered(city_view_areas[area].label_x, city_view_areas[area].label_y,
                    city_size_names[city_view_areas[area].building - (FEATURE_SUMMONING_CIRCLE - NUM_CITY_SIZES)]);
            } else if (city_list[spell_screen_subject].buildings[city_view_areas[area].building] == SOLD) {
                Set_Font_Style_Outline(1, 2, 0, 0);
                Set_Text_Background_Color(0xA6);
                Draw_String_Centered(city_view_areas[area].label_x, city_view_areas[area].label_y, "Destroyed");
                Draw_Far_String_Centered(city_view_areas[area].label_x, city_view_areas[area].label_y + 6,
                    building_data[city_view_areas[area].building].name);
            } else {
                Draw_Far_String_Centered(city_view_areas[area].label_x, city_view_areas[area].label_y,
                    building_data[city_view_areas[area].building].name);
            }
        }
    }
}

/*
 * Opens the view of a city that player casts spell on: plays the spell's music, draws the city
 * without the feature the spell creates, zooms the view out of the city's map square (if spell
 * animations are on) and shakes it for Earthquake; Run_City_Spell_View then shows the result. Returns 0
 * when spell animations are off, else nothing; no caller uses it.
 */
int far Open_City_Spell_View(int city, int spell, int player)
{
    int x;              /* the city's map square, then its position in the map view */
    int y;
    int music_entry;    /* Load_Spell_Music's first realm piece: 6 for a city curse, else 0 */
    int frame; /* for Earthquake the shake's size, falling */

    Fade_Music_And_Stop_Sound();
    if (spell_data[spell].type == SPELL_TYPE_CITY_CURSE) {
        music_entry = MUSIC_CITY_CURSE;
    } else {
        music_entry = MUSIC_SPELL;
    }
    Load_Spell_Music(spell, music_entry);
    if (settings.background_music == 1) {
        Play_Music_Or_Sound(spell_music);
    }
    showing_prompt = 1;
    spell_screen_subject = city;
    hovered_spell_screen_control = NO_CONTROL;
    switch (spell) {    /* the feature the spell creates (100-106): its lot kept, the feature not drawn */
    case SPELL_MOVE_FORTRESS:
    case SPELL_SPELL_OF_RETURN:
        spell_screen_detail = FEATURE_FORTRESS;
        break;
    case SPELL_EARTH_GATE:
        spell_screen_detail = FEATURE_EARTH_GATE;
        break;
    case SPELL_STREAM_OF_LIFE:
        spell_screen_detail = FEATURE_STREAM_OF_LIFE;
        break;
    case SPELL_ASTRAL_GATE:
        spell_screen_detail = FEATURE_ASTRAL_GATE;
        break;
    case SPELL_SUMMONING_CIRCLE:
        spell_screen_detail = FEATURE_SUMMONING_CIRCLE;
        break;
    case SPELL_DARK_RITUALS:
        spell_screen_detail = FEATURE_DARK_RITUALS;
        break;
    case SPELL_ALTAR_OF_BATTLE:
        spell_screen_detail = FEATURE_ALTAR_OF_BATTLE;
        break;
    default:
        spell_screen_detail = 0;
        break;
    }
    Load_City_Spell_View(spell, player);
    Reset_Space(screen_space);
    Set_Redraw_Routine(Draw_City_Spell_View, 2);
    showing_prompt = 0;
    Set_Draw_To_Back_Page();
    Draw_City_Spell_View();
    Save_Back_Page_To_Page_3();
    showing_prompt = 1;
    Set_Draw_To_Back_Page();
    Draw_City_Spell_View();
    showing_prompt = 0;
    if (settings.spell_animations == 0) {
        return 0;
    } else {
        x = city_list[city].x;
        y = city_list[city].y;
        Square_To_Map_View_Position(map_view_x, map_view_y, &x, &y);
        Zoom_Window(53, 38, 268, 162, x, y, x + 20, y + 18, 0);
        Set_Draw_To_Back_Page();
        Restore_Back_Page_From_Page_3();
        Save_Back_Page_To_Page_2();
        Show_Back_Page();
        if (spell == SPELL_EARTHQUAKE) {
            Load_Spell_Sound(spell);
            Set_Draw_To_Back_Page();
            Draw_City_Spell_View();
            Save_Back_Page_To_Page_2();
            if (spell_sound != -1) {
                Play_Music_Or_Sound(spell_sound);
            }
            for (frame = 35; frame > 5; frame--) {
                Draw_Screen_Shake_Frame(Roll_Die(frame) / 5, Roll_Die(frame) / 5);
                Show_Back_Page();
            }
            Set_Draw_To_Back_Page();
            Draw_City_Spell_View();
            Show_Back_Page();
            spell_sound = -1;
        } else {
            for (frame = 0; frame < 8; frame++) {
                Set_Draw_To_Back_Page();
                Draw_City_Spell_View();
                Show_Back_Page();
            }
        }
    }
    Near_Allocate_Undo();
    Clear_Controls();
    Disable_Redraw_Routine();
    Start_Building_Dissolve();
}

/*
 * After Open_City_Spell_View, shows city with the spell's result dissolving in, to the spell's sound
 * (Earthquake's already played), naming the building pointed at, for 250 frames or any input.
 * The casting player goes unused.
 */
void far Run_City_Spell_View(int city, int spell, int unused_player)
{
    int unused_screen_control; /* the whole screen's click area; any input ends the view */
    int x1;
    int x2;
    int y1;
    int y2;
    int i;

    spell_screen_subject = city;
    if (spell != SPELL_EARTHQUAKE) {
        Reset_Space(screen_space);
        Load_Spell_Sound(spell);
    }
    spell_screen_detail = 0;
    screen_transition = TRANSITION_DISSOLVE;
    Set_Draw_To_Back_Page();
    Draw_City_Spell_View();
    Show_Back_Page();
    if (spell != SPELL_EARTHQUAKE && spell_sound > -1) {
        Play_Music_Or_Sound(spell_sound);
    }
    Set_Redraw_Routine(Draw_City_Spell_View, 2);
    Clear_Controls();
    num_city_view_area_controls = 0;
    for (i = 0; i < num_city_view_areas; i++) {
        x1 = city_view_areas[i].x1;
        y1 = city_view_areas[i].y1;
        x2 = city_view_areas[i].x2;
        y2 = city_view_areas[i].y2;
        city_view_area_controls[num_city_view_area_controls] = Add_Click_Area(x1, y1, x2, y2, "", -1);
        num_city_view_area_controls++;
    }
    unused_screen_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
    for (i = 0; i < 250 && Get_Input() == 0; i++) {
        hovered_spell_screen_control = Get_Hovered_Control();
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_City_Spell_View();
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    Near_Allocate_Undo();
    Undo_Space_To_Mark(screen_space);
    Clear_Controls();
    Fade_Music_And_Stop_Sound();
    Play_Background_Music();
    Disable_Redraw_Routine();
    Reset_Screen_Space();
    Dissolve_To_Main_Screen();
}

/*
 * Loads the pictures of the screen of player casting a global spell, for stage spell_strength: the wizard's
 * portrait and frame, the background (stages 0-19) or the spell's picture, and the dissolve mask.
 */
void far Load_Global_Spell_Pictures(int spell, int player)
{
    int animation;     /* the spell's SPECFX.LBX picture, less 15 */

    casting_wizard_mood_picture = Append_LBX_Entry_To_Space("moodwiz", wizard_records[player].portrait, screen_space);
    portrait_frame_picture = Append_LBX_Entry_To_Space("BACKGRND", 18, screen_space);
    if (spell == SPELL_DEATH_WISH) {
        animation = 23;
    } else if (spell == SPELL_GREAT_UNSUMMONING) {
        animation = 24;
    } else if (spell == SPELL_AWARENESS) {
        animation = 41;
    } else {
        animation = spell_data[spell].effect.w;   /* an enchantment's index */
    }
    work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x302);
    work_picture_buf2 = Allocate_Next_Space_Block(screen_space, 0x302);
    if (spell_strength == 20 || settings.spell_animations == 0) {
        spell_animation = Append_LBX_Entry_To_Space("Specfx", animation + 15, screen_space);
        dissolve_mask_picture = Append_LBX_Entry_To_Space("Specfx", 54, screen_space);
        Reset_Picture_Frame(dissolve_mask_picture);
    } else if (spell_strength == 30) {
        spell_animation = Append_LBX_Entry_To_Space("Specfx", animation + 15, screen_space);
        dissolve_mask_picture = Append_LBX_Entry_To_Space("Specfx", 55, screen_space);
        Reset_Picture_Frame(dissolve_mask_picture);
    } else if (spell_strength < 10) {
        background_picture = Append_LBX_Entry_To_Space("Diplomac", 1, screen_space);
        dissolve_mask_picture = Append_LBX_Entry_To_Space("Specfx", 54, screen_space);
    } else if (spell_strength < 20) {
        background_picture = Append_LBX_Entry_To_Space("Diplomac", 1, screen_space);
        dissolve_mask_picture = Append_LBX_Entry_To_Space("Specfx", 55, screen_space);
        Reset_Picture_Frame(dissolve_mask_picture);
    }
}

/*
 * Redraws the screen of wizard spell_screen_subject having cast global spell cur_spell, at stage spell_strength: the
 * portrait over its background (dissolving in to stage 14), dissolving into the spell's picture from
 * stage 20, above "You have completed casting..." or "<wizard> has cast...", from stage 34 the
 * spell's name instead; all at once with spell animations off. Draws nothing once leave_screen is 1.
 */
void far Draw_Global_Spell_Screen(void)
{
    register int x;     /* the portrait frame's left edge */
    int y;     /* and top */

    x = 58;
    y = 28;
    if (leave_screen == 1) {
        return;
    }
    Redraw_Main_Screen();
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Outline(5, 0, 0, 0);
    if (settings.spell_animations == 1) {
        if (spell_strength < 34) {
            if (spell_screen_subject == 0) {
                strcpy(message_buffer, "You have completed casting...");
            } else {
                strcpy(message_buffer, wizard_records[spell_screen_subject].name);
                strcat(message_buffer, " has cast...");
            }
            Draw_String_Centered(x + 62, y + 133, message_buffer);
        }
        if (spell_strength < 14) {
            Reset_Picture_Frame(casting_wizard_mood_picture);
            Draw_Picture(x + 12, y + 12, casting_wizard_mood_picture);
            Draw_Picture_To_Bitmap(dissolve_mask_picture, work_picture_buf1);
            Draw_Picture_To_Bitmap(background_picture, work_picture_buf2);
            Mask_Bitmap(0, 0, work_picture_buf2, work_picture_buf1);
            Draw_Bitmap(x + 12, y + 12, work_picture_buf2);
            Draw_Picture(x, y, portrait_frame_picture);
        } else if (spell_strength < 20) {
            Draw_Picture(x + 12, y + 12, background_picture);
            Reset_Picture_Frame(casting_wizard_mood_picture);
            Draw_Picture(x + 12, y + 12, casting_wizard_mood_picture);
            Draw_Picture(x, y, portrait_frame_picture);
        } else if (spell_strength < 34) {
            Draw_Picture(x + 10, y + 8, spell_animation);
            Draw_Picture_To_Bitmap(dissolve_mask_picture, work_picture_buf1);
            Reset_Picture_Frame(casting_wizard_mood_picture);
            Draw_Picture_To_Bitmap(casting_wizard_mood_picture, work_picture_buf2);
            Mask_Bitmap(0, 0, work_picture_buf2, work_picture_buf1);
            Draw_Bitmap(x + 12, y + 12, work_picture_buf2);
            Draw_Picture(x, y, portrait_frame_picture);
        } else {
            Draw_Picture(x, y, portrait_frame_picture);
            Draw_Picture(x + 10, y + 8, spell_animation);
            Draw_Far_String_Centered(x + 62, y + 133, spell_data[cur_spell].name);
        }
    } else {
        if (spell_screen_subject == 0) {
            strcpy(message_buffer, "You have completed casting...");
        } else {
            strcpy(message_buffer, wizard_records[spell_screen_subject].name);
            strcat(message_buffer, " has cast...");
        }
        Draw_String_Centered(x + 62, y + 133, message_buffer);
        Draw_Picture(x, y, portrait_frame_picture);
        Draw_Picture(x + 10, y + 8, spell_animation);
        Draw_Far_String_Centered(x + 62, y + 153, spell_data[cur_spell].name);
    }
}

/*
 * Shows player having cast global spell (an enchantment, Death Wish or Great Unsummoning) to its
 * music, through 120 stages of Draw_Global_Spell_Screen (pictures reloaded at 10, 20, 30) or a click.
 */
void far Run_Global_Spell_Screen(int player, int spell)
{
    int input;
    int done_control;   /* the whole screen's click area */
    int animation;      /* as Load_Global_Spell_Pictures's: an enchantment's index, else 23 or 24 */

    Fade_Music_And_Stop_Sound();
    if (spell == SPELL_DEATH_WISH) {
        animation = 23;
    } else if (spell == SPELL_GREAT_UNSUMMONING) {
        animation = 24;
    } else {
        animation = spell_data[spell].effect.w;
    }
    if (animation > 21) {
        spell_music = Load_LBX_Entry_Into_Space("Music", MUSIC_NEW_SPELL, music_buf);
    } else {
        spell_music = Load_LBX_Entry_Into_Space("Music", animation + MUSIC_GLOBAL_ENCHANTMENT, music_buf);
    }
    if (settings.background_music == 1) {
        Play_Music_Or_Sound(spell_music);
    }
    spell_strength = 0;
    spell_screen_subject = player;
    cur_spell = spell;
    Reset_Space(screen_space);
    Reset_Screen_Space();
    Mark_Space(screen_space);
    Load_Global_Spell_Pictures(spell, player);
    Clear_Controls();
    done_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
    Set_Redraw_Routine(Draw_Global_Spell_Screen, 2);
    leave_screen = 0;
    for (spell_strength = 0; spell_strength < 120 && leave_screen == 0; spell_strength++) {
        input = abs(Get_Input());
        if (input == done_control) {
            leave_screen = 1;
        }
        if (leave_screen == 1) {
            continue;
        }
        /* the same reload three times over: one test of all three gives other bytes */
        if (spell_strength == 10) {
            Undo_Space_To_Mark(screen_space);
            Mark_Space(screen_space);
            Load_Global_Spell_Pictures(spell, player);
        } else if (spell_strength == 20) {
            Undo_Space_To_Mark(screen_space);
            Mark_Space(screen_space);
            Load_Global_Spell_Pictures(spell, player);
        } else if (spell_strength == 30) {
            Undo_Space_To_Mark(screen_space);
            Mark_Space(screen_space);
            Load_Global_Spell_Pictures(spell, player);
        }
        if (spell_strength == 34) {
            screen_transition = TRANSITION_DISSOLVE;
        }
        Set_Draw_To_Back_Page();
        Draw_Global_Spell_Screen();
        Show_Back_Page();
    }
    Undo_Space_To_Mark(screen_space);
    Fade_Music_And_Stop_Sound();
    Play_Background_Music();
    Dissolve_To_Main_Screen();
}

/*
 * Loads the screen for choosing the wizard that spell targets (Spell Blast's has its own background):
 * draws to page 2 each opponent's portrait if met, a gem if not, a broken gem once its fortress has
 * fallen, and loads the screen's help.
 */
void far Load_Target_Wizard_Screen(int spell)
{
    int x;      /* the panel's left edge */
    int y;      /* and top */
    int slot_x;
    int slot_y;
    register int slot;      /* opponent slot 0-3, for player slot + 1 */
    register int player;

    x = 50;
    y = 20;
    Reset_Screen_Space();
    if (spell != SPELL_SPELL_BLAST) {
        wizard_target_background = Append_LBX_Entry_To_Space("SPELLSCR", 0, screen_space);
    } else {
        wizard_target_background = Append_LBX_Entry_To_Space("SPELLSCR", 72, screen_space);
    }
    cancel_button = Append_LBX_Entry_To_Space("Spellscr", 71, screen_space);
    wizard_gem_picture = Append_LBX_Entry_To_Space("MAGIC", 6, screen_space);
    defeated_wizard_gem_picture = Append_LBX_Entry_To_Space("MAGIC", 51, screen_space);
    for (player = 1; player < num_players; player++) {
        wizard_portrait_pictures[player] = Append_LBX_Entry_To_Space("Lilwiz",
            wizard_records[player].portrait * 5 + wizard_records[player].banner, screen_space);
    }
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Draw_Picture(x - 5, y - 10, wizard_target_background);
    Set_Font(0, 3, 0, 0);
    Set_Text_Background_Color(0xF9);
    for (slot = 0; slot < MAX_OPPONENTS; slot++) {
        slot_x = x + slot % 2 * 77 + 19;
        slot_y = y + slot / 2 * 61 + 27;
        if (wizard_records[PLAYER_HUMAN].contacted[slot + 1] == 1 && wizard_fortresses[slot + 1].active == 1) {
            Draw_Picture(slot_x, slot_y, wizard_portrait_pictures[slot + 1]);
        } else if (wizard_fortresses[slot + 1].active == 1) {
            Draw_Picture(slot_x, slot_y, wizard_gem_picture);
        } else {
            Draw_Picture(slot_x, slot_y - 1, defeated_wizard_gem_picture);
        }
    }
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    Load_LBX_Records_To_Buffer("hlpentry", HELP_TARGET_WIZARD, help_regions, 0, 7, sizeof(struct Help_Region));
}

/*
 * Redraws the screen for choosing the wizard that Spell Blast, Cruel Unminding, Drain Power or
 * Subversion targets: each met wizard's relation (for Spell Blast the spell being cast, and the
 * hovered one's mana cost to blast), then "Choose target for a <spell> spell" or the spell's
 * result on wizard spell_screen_subject (spell_strength the points lost).
 */
void far Draw_Target_Wizard_Screen(void)
{
    register int x;     /* the panel's left edge */
    int y;     /* and top */
    int slot;
    int slot_x;
    int slot_y;
    char font_colors[6];
    char points_text[6];
    int relation;
    char text[20];

    x = 50;
    y = 20;
    font_colors[0] = 0xF9;
    for (slot = 1; slot < NUM_PLAYERS; slot++) {
        font_colors[slot] = slot + 0xB1;
    }
    Restore_Back_Page_From_Page_2();
    Set_Font(0, 3, 0, 0);
    Set_Text_Background_Color(0xF9);
    for (slot = 0; slot < MAX_OPPONENTS; slot++) {
        slot_x = x + slot % 2 * 77 + 19;
        slot_y = y + slot / 2 * 61 + 27;
        if (wizard_records[PLAYER_HUMAN].contacted[slot + 1] == 1 && wizard_fortresses[slot + 1].active == 1) {
            if (cur_spell != SPELL_SPELL_BLAST) {
                relation = (wizard_records[slot + 1].relations[human_player] + 100) / 20;
                Draw_String_Centered(slot_x + 21, slot_y + 49, relation_treaty_names[relation]);
            } else {
                /* Spell Blast: the mana it costs to blast the hovered wizard's spell */
                if (opponent_wizards[slot] == hovered_spell_screen_control) {
                    Set_Text_Shadow_Color(0xFE);
                    Set_Font_Colors(4, font_colors);
                    itoa(wizard_records[slot + 1].casting_cost - wizard_records[slot + 1].casting_cost_left, text, 10);
                    strcat(text, " MP");
                    Draw_String_Centered(x + 39, y + 149, text);
                }
                Set_Font(0, 3, 0, 0);
                Set_Text_Background_Color(0xF9);
                Draw_Far_String_Centered(slot_x + 21, slot_y + 49,
                    spell_data[wizard_records[slot + 1].casting_spell].name);
            }
        }
    }
    Set_Text_Shadow_Color(0x97);
    Set_Font_Colors(4, font_colors);
    Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
    Set_Font_Line_Spacing(1);
    if (showing_prompt == 1) {
        strcpy(message_buffer, "Choose target for a ");
        Far_String_Copy(text, 0, spell_data[cur_spell].name);
        strcat(message_buffer, text);
        strcat(message_buffer, " spell");
    } else {
        strcpy(message_buffer, wizard_records[spell_screen_subject].name);
        switch (spell_data[cur_spell].effect.w) {    /* the spell's effect, as Run_Target_Wizard_Screen applies it */
        case WIZARD_EFFECT_SPELL_BLAST:
            strcat(message_buffer, " has been spell blasted");
            break;
        case WIZARD_EFFECT_CRUEL_UNMINDING:
            strcat(message_buffer, " loses ");
            itoa(spell_strength, points_text, 10);
            strcat(message_buffer, points_text);
            strcat(message_buffer, " points of casting ability");
            break;
        case WIZARD_EFFECT_DRAIN_POWER:
            strcat(message_buffer, " loses ");
            itoa(spell_strength, points_text, 10);
            strcat(message_buffer, points_text);
            strcat(message_buffer, " points of mana");
            break;
        case WIZARD_EFFECT_SUBVERSION:
            /* BUG: the Subversion message reads "<wizard>'s  relations have been subverted", with
               two spaces. The possessive ("' " or "'s ") ends in a space and the text strcat'd
               after it begins with one. */
            strcat(message_buffer, message_buffer[strlen(message_buffer) - 1] == 's' ? "' " : "'s ");
            strcat(message_buffer, " relations have been subverted");
            break;
        }
    }
    Draw_Wrapped_Text(x + 5, y - 1, 144, message_buffer, ALIGN_CENTER);
}

/*
 * Lets the player pick a known wizard to cast spell on (for Spell Blast, only with the mana to blast),
 * right-click showing a wizard's Mirror, then applies the spell with its animation. Returns the target,
 * unset when the player cancels.
 */
int far Run_Target_Wizard_Screen(int spell)
{
    int x;              /* the panel's left edge */
    int y;              /* and top */
    int input;
    int animation_x;    /* where the spell's animation plays over the target's portrait */
    int animation_y;
    int cancel_control; /* the Cancel button, then the whole screen's click area */
    int blast_cost;     /* Spell Blast's cost: the mana the target has put into its spell */
    int cancelled;
    register int slot;  /* opponent slot 0-3, for player slot + 1; then the animation's frame */
    register int target;

    cancelled = 0;
    x = 50;
    y = 20;
    cur_spell = spell;
    showing_prompt = 1;
    Load_Target_Wizard_Screen(spell);
    Set_Redraw_Routine(Draw_Target_Wizard_Screen, 2);
    Clear_Controls();
    for (slot = 0; slot < MAX_OPPONENTS; slot++) {
        opponent_wizards[slot] =
            Add_Click_Area(x + slot % 2 * 77 + 17, y + slot / 2 * 61 + 27, x + slot % 2 * 77 + 62,
                y + slot / 2 * 61 + 72, "", -1);
    }
    if (spell != SPELL_SPELL_BLAST) {
        cancel_control = Add_Button(x + 40, y + 145, "", cancel_button, HOTKEY_ESC, -1);
        help_regions[1].help_entry = HELP_NONE;
        help_regions[2].help_entry = HELP_NONE;
        for (slot = 0; slot < MAX_OPPONENTS; slot++) {
            help_regions[slot + 3].help_entry = HELP_ON_RELATIONS;
        }
    } else {
        /* a wizard's help is the spell it is casting */
        cancel_control = Add_Button(x + 78, y + 145, "", cancel_button, HOTKEY_ESC, -1);
        help_regions[0].help_entry = HELP_NONE;
        for (slot = 0; slot < MAX_OPPONENTS; slot++) {
            if (wizard_records[slot + 1].casting_spell == SPELL_NONE) {
                help_regions[slot + 3].help_entry = HELP_ON_NOT_CASTING;
            } else {
                help_regions[slot + 3].help_entry = wizard_records[slot + 1].casting_spell;
            }
        }
    }
    Set_Help_Regions(help_regions, 7);
    leave_screen = 0;
    while (leave_screen == 0) {
        input = Get_Input();
        hovered_spell_screen_control = Get_Hovered_Control();
        if (input == cancel_control) {
            leave_screen = 1;
            cancelled = 1;
        }
        for (slot = 0; slot < MAX_OPPONENTS; slot++) {
            if (opponent_wizards[slot] == input && wizard_records[PLAYER_HUMAN].contacted[slot + 1] == 1 &&
                wizard_fortresses[slot + 1].active == 1) {
                Play_Click_Sound();
                target = slot + 1;
                if (spell == SPELL_SPELL_BLAST) {
                    /* BUG: the human player's Spell Blast costs more mana than the target has put into its spell
                       when the target's books or retorts make the spell cheaper. casting_cost is the spell's
                       full cost, while casting_cost_left starts at the reduced one, so the target's saving is
                       paid for too. */
                    blast_cost = wizard_records[target].casting_cost - wizard_records[target].casting_cost_left;
                    if (blast_cost > wizard_records[PLAYER_HUMAN].mana) {
                        Load_LBX_Records_To_Buffer("message", 0, message_buffer, TEXT_BLAST_NO_MANA, 1,
                            MESSAGE_RECORD_SIZE);
                        Show_Alt_Warning(message_buffer);
                    } else {
                        leave_screen = 1;
                    }
                } else {
                    leave_screen = 1;
                }
            }
            /* a right click */
            if (-opponent_wizards[slot] == input && wizard_records[PLAYER_HUMAN].contacted[slot + 1] == 1 &&
                wizard_fortresses[slot + 1].active == 1) {
                Play_Click_Sound();
                target = slot + 1;
                Run_Mirror_Screen(target, x + slot % 2 * 77 + 17, y + slot / 2 * 61 + 27, x + slot % 2 * 77 + 62,
                    y + slot / 2 * 61 + 72);
                /* the screen set up again; its loops leave slot at 4, ending this one */
                Load_Target_Wizard_Screen(spell);
                Set_Redraw_Routine(Draw_Target_Wizard_Screen, 2);
                Clear_Controls();
                for (slot = 0; slot < MAX_OPPONENTS; slot++) {
                    opponent_wizards[slot] =
                        Add_Click_Area(x + slot % 2 * 77 + 17, y + slot / 2 * 61 + 27, x + slot % 2 * 77 + 62,
                            y + slot / 2 * 61 + 72, "", -1);
                }
                if (spell != SPELL_SPELL_BLAST) {
                    cancel_control = Add_Button(x + 40, y + 145, "", cancel_button, HOTKEY_ESC, -1);
                    help_regions[1].help_entry = HELP_NONE;
                    help_regions[2].help_entry = HELP_NONE;
                    for (slot = 0; slot < MAX_OPPONENTS; slot++) {
                        help_regions[slot + 3].help_entry = HELP_ON_RELATIONS;
                    }
                } else {
                    cancel_control = Add_Button(x + 78, y + 145, "", cancel_button, HOTKEY_ESC, -1);
                    help_regions[0].help_entry = HELP_NONE;
                    for (slot = 0; slot < MAX_OPPONENTS; slot++) {
                        if (wizard_records[slot + 1].casting_spell == SPELL_NONE) {
                            help_regions[slot + 3].help_entry = HELP_ON_NOT_CASTING;
                        } else {
                            help_regions[slot + 3].help_entry = wizard_records[slot + 1].casting_spell;
                        }
                    }
                }
                Set_Help_Regions(help_regions, 7);
            }
        }
        if (leave_screen == 0) {
            Set_Draw_To_Back_Page();
            Draw_Target_Wizard_Screen();
            Show_Back_Page();
        }
    }
    if (cancelled == 0) {
        spell_screen_subject = target;
        animation_x = x + (target - 1) % 2 * 77 + 10;
        animation_y = y + (target - 1) / 2 * 61 + 21;
        Reset_Space(screen_space);
        Load_Spell_Animation(spell);
        Load_Spell_Sound(spell);
        if (spell_sound != -1) {
            Play_Music_Or_Sound(spell_sound);
        }
        Clear_Controls();
        cancel_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
        switch (spell_data[spell].effect.w) {
        case WIZARD_EFFECT_SPELL_BLAST:
            blast_cost = wizard_records[target].casting_cost - wizard_records[target].casting_cost_left;
            if (blast_cost <= wizard_records[PLAYER_HUMAN].mana) {
                wizard_records[PLAYER_HUMAN].mana -= blast_cost;
                if (wizard_records[target].casting_spell != SPELL_SPELL_OF_RETURN) {
                    wizard_records[target].casting_spell = SPELL_NONE;
                    wizard_records[target].casting_cost_left = 0;
                    wizard_records[target].casting_cost = 0;
                } else {
                    wizard_records[target].casting_cost_left = Calculate_Spell_Cost(target, SPELL_SPELL_OF_RETURN, 0);
                }
            }
            break;
        case WIZARD_EFFECT_CRUEL_UNMINDING:
            spell_strength = Apply_Cruel_Unminding(target);
            break;
        case WIZARD_EFFECT_DRAIN_POWER:
            spell_strength = Apply_Drain_Power(target);
            break;
        case WIZARD_EFFECT_SUBVERSION:
            Apply_Subversion(target);
            break;
        }
        for (slot = 0; slot < 45 && Get_Input() != cancel_control; slot++) {
            Mark_Time();
            Set_Draw_To_Back_Page();
            if (slot == 12) {
                showing_prompt = 0;
            }
            Draw_Target_Wizard_Screen();
            if (slot < 36) {
                if (slot % 6 == 0) {
                    Reset_Picture_Frame(spell_animation);
                }
                Draw_Picture(animation_x, animation_y, spell_animation);
            }
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
    }
    Dissolve_To_Main_Screen();
    /* BUG: leaving the target wizard screen overwrites a word of memory at a stray address, which
       can corrupt whatever lies there. Undo_Space_To_Mark is called without screen_space, so it
       takes the DI register this routine saved on the stack for the space's segment and copies
       its word 14 over its word 10, and the screen's pictures are not freed from screen_space.
       Fixed in CP 1.60. */
    Undo_Space_To_Mark();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    /* LATENT BUG: when the player cancels, the screen would return no target but an unset value,
       or the last wizard clicked. target is set only by clicking a wizard's portrait; the one
       caller, Cast_Overland_Spell, stores the result but never reads it. */
    return target;
}

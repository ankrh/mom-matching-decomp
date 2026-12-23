#include "GLOBALS.H"
int spell_book_mode; /* 0 choosing research, 1 viewing (casting book: with page arrows), 2 browsing with page arrows; while the new spell sparkles, its side (0 left, 1 right) */
int cur_spell_book_page; /* left-hand page of the open pair */
int scratch_count; /* shared by many routines: the length of a spell list being built, the human player's fame won or lost in combat, units disbanded, the new spell's row on its page */
char far *spell_descriptions[16]; /* by row: 0-7 the two open pages, 8-15 the two pages being turned to */
int wizard_picture; /* the player's wizard */
int familiar_picture; /* by the player's primary realm */
int lab_overlay_picture;
int wizlab_picture;
char unused_C970[2];
/*
 * Animates, in four frames of the "book" animation, the spell book's leaf turning from
 * cur_spell_book_page: forward a pair (direction 1), back a pair (0), or on to the research pages
 * at research_spell_book_page (0x29A). Rows 8-15 of spell_descriptions must hold the pair turned to.
 */
void far Animate_Spell_Book_Page_Turn(register int direction)
{
    int page;
    int left_page;  /* whether the turning leaf shows a left-hand page, for its title */
    int frame;
    int width_percent[4];   /* by frame: the turning leaf's width */
    register unsigned bitmap;

    width_percent[0] = 90;
    width_percent[1] = 60;
    width_percent[2] = 60;
    width_percent[3] = 90;
    Disable_Redraw_Routine();
    Open_EMM_Animation("book", 1);
    Mark_Space(screen_space);
    bitmap = Allocate_Next_Space_Block(screen_space, 0x708);
    /* the scroll's left [9] and right [8] page arrows, kept past the end of realm_bar_segment_pictures */
    realm_bar_segment_pictures[9] = Append_LBX_Entry_To_Space("scroll", 7, screen_space);
    realm_bar_segment_pictures[8] = Append_LBX_Entry_To_Space("scroll", 8, screen_space);
    for (frame = 0; frame < 4; frame++) {
        Set_Draw_To_Back_Page();
        Restore_Back_Page_From_Page_2();
        /* the left-hand page lying under the turning leaf */
        if (direction >= 1)
            page = cur_spell_book_page;
        else
            page = cur_spell_book_page - 2;
        Draw_Spell_Book_Page(page, bitmap, 1);
        Draw_Bitmap_Clipped(0x19, -20, bitmap);
        if (page != 0 && spell_book_mode > 1)
            Draw_Picture(0xF, 9, realm_bar_segment_pictures[9]);
        /* the right-hand page lying under it */
        if (direction == 1)
            page = cur_spell_book_page + 3;
        else if (direction == 0)
            page = cur_spell_book_page + 1;
        else
            page = research_spell_book_page + 1;
        Draw_Spell_Book_Page(page, bitmap, 0);
        Draw_Bitmap_Clipped(0xAD, -20, bitmap);
        if (num_spell_book_pages - 2 > page && spell_book_mode > 1)
            Draw_Picture(0x121, 9, realm_bar_segment_pictures[8]);
        if (direction == 0)
            Set_EMM_Animation_Frame(3 - frame);
        Draw_EMM_Animation();
        /* the turning leaf: the page it lifts for two frames, then the page it lands with */
        if (frame < 2) {
            if (direction >= 1) {
                page = cur_spell_book_page + 1;
                left_page = 0;
            } else {
                page = cur_spell_book_page;
                left_page = 1;
            }
        } else if (direction == 1) {
            page = cur_spell_book_page + 2;
            left_page = 1;
        } else if (direction == 0x29A) {
            page = research_spell_book_page;
            left_page = 1;
        } else {
            page = cur_spell_book_page - 1;
            left_page = 0;
        }
        Draw_Spell_Book_Page(page, bitmap, left_page);
        Scale_Bitmap(bitmap, width_percent[frame], 100);
        /* bend the leaf: the right-hand page lifting, rising, then falling to the left, landing */
        if ((direction >= 1 && frame == 0) || (direction == 0 && frame == 3)) {
            Shear_Bitmap_Columns(0, 0, 4, -6, bitmap);
            Shear_Bitmap_Columns(5, -7, 0xC, -0xC, bitmap);
            Shear_Bitmap_Columns(0xD, -0xD, 0x1D, -0x13, bitmap);
            Shear_Bitmap_Columns(0x1E, -0x13, 0x29, -0x13, bitmap);
            Shear_Bitmap_Columns(0x2A, -0x13, 0x43, -0xE, bitmap);
            Shear_Bitmap_Columns(0x44, -0xD, 0x54, -7, bitmap);
            Shear_Bitmap_Columns(0x55, -6, 0x73, 8, bitmap);
            Draw_Bitmap_Clipped(0xA5, -0x18, bitmap);
        }
        if ((direction >= 1 && frame == 1) || (direction == 0 && frame == 2)) {
            Shear_Bitmap_Columns(0, -4, 5, -9, bitmap);
            Shear_Bitmap_Columns(6, -0xA, 0xE, -0x12, bitmap);
            Shear_Bitmap_Columns(0xF, -0x13, 0x20, -0x1A, bitmap);
            Shear_Bitmap_Columns(0x21, -0x1A, 0x2A, -0x1C, bitmap);
            Shear_Bitmap_Columns(0x2B, -0x1C, 0x38, -0x19, bitmap);
            Shear_Bitmap_Columns(0x39, -0x19, 0x45, -0x12, bitmap);
            Shear_Bitmap_Columns(0x46, -0x12, 0x4C, -0xC, bitmap);
            Draw_Bitmap_Clipped(0xA5, -0x1A, bitmap);
        }
        if ((direction >= 1 && frame == 2) || (direction == 0 && frame == 1)) {
            Shear_Bitmap_Columns(0, -0x14, 6, -0x19, bitmap);
            Shear_Bitmap_Columns(7, -0x19, 0x10, -0x1E, bitmap);
            Shear_Bitmap_Columns(0x11, -0x1E, 0x18, -0x20, bitmap);
            Shear_Bitmap_Columns(0x19, -0x20, 0x20, -0x21, bitmap);
            Shear_Bitmap_Columns(0x21, -0x21, 0x2F, -0x1D, bitmap);
            Shear_Bitmap_Columns(0x30, -0x1D, 0x3D, -0x15, bitmap);
            Shear_Bitmap_Columns(0x3E, -0x14, 0x46, -0xC, bitmap);
            Shear_Bitmap_Columns(0x47, -0xB, 0x4B, 0, bitmap);
            Draw_Bitmap_Clipped(0x50, -0x14, bitmap);
        }
        if ((direction >= 1 && frame == 3) || (direction == 0 && frame == 0)) {
            Shear_Bitmap_Columns(0, 0, 0x24, -0x12, bitmap);
            Shear_Bitmap_Columns(0x25, -0x12, 0x40, -0x1A, bitmap);
            Shear_Bitmap_Columns(0x41, -0x1A, 0x49, -0x1B, bitmap);
            Shear_Bitmap_Columns(0x4A, -0x1B, 0x54, -0x1A, bitmap);
            Shear_Bitmap_Columns(0x55, -0x19, 0x5C, -0x17, bitmap);
            Shear_Bitmap_Columns(0x5D, -0x16, 0x66, -0x12, bitmap);
            Shear_Bitmap_Columns(0x67, -0x11, 0x73, -6, bitmap);
            Draw_Bitmap_Clipped(0x27, -0x16, bitmap);
        }
        Show_Back_Page();
    }
    Set_Redraw_Routine(Draw_Spell_Book_Screen, 2);
    Undo_Space_To_Mark(screen_space);
}

/*
 * Draws the spell book screen's open pair of pages from cur_spell_book_page, with the page arrows
 * when browsing (spell_book_mode 2) and "Choose a new spell to research" when choosing research
 * (0), cycling the spell being researched's colour; also the screen's redraw routine.
 */
void far Draw_Spell_Book_Screen(void)
{
    register unsigned bitmap;

    anim_frame = (anim_frame + 1) % 8;
    Cycle_Palette_Color(0xC6, 0x1D, 0x29, 0x3F, 0x2C, 0x38, 0x3F, 2);
    Mark_Space(screen_space);
    bitmap = Allocate_Next_Space_Block(screen_space, 0x708);
    realm_bar_segment_pictures[9] = Append_LBX_Entry_To_Space("scroll", 7, screen_space);
    realm_bar_segment_pictures[8] = Append_LBX_Entry_To_Space("scroll", 8, screen_space);
    Restore_Back_Page_From_Page_2();
    if (spell_book_mode > 1) {
        if (cur_spell_book_page != 0)
            Draw_Picture(0xF, 9, realm_bar_segment_pictures[9]);
        if (cur_spell_book_page != num_spell_book_pages && num_spell_book_pages - 2 > cur_spell_book_page)
            Draw_Picture(0x121, 9, realm_bar_segment_pictures[8]);
    }
    Draw_Spell_Book_Page(cur_spell_book_page, bitmap, 1);
    Draw_Bitmap_Clipped(0x19, -20, bitmap);
    Draw_Spell_Book_Page(cur_spell_book_page + 1, bitmap, 0);
    Draw_Bitmap_Clipped(0xAD, -20, bitmap);
    if (spell_book_mode == 0) {
        Set_Font_Style_Outline_Heavy(5, 9, 0, 0);
        Set_Text_Shadow_Color(1);
        Draw_String(0x2B, 0xB7, "Choose a new spell to research");
    }
    Undo_Space_To_Mark(screen_space);
}

/*
 * Draws one frame of the Wizlab scene that opens a newly learned spell: the lab, Wizlab pictures 20
 * and 21, the wizard's portrait held at its first frame and the animated familiar.
 */
void far Draw_Wizlab_Frame(void)
{
    Restore_Back_Page_From_Page_2();
    Draw_Picture(0x95, 0x85, wizlab_picture);
    Reset_Picture_Frame(wizard_picture);
    Draw_Picture(0x45, 0x4B, wizard_picture);
    Draw_Picture(0xBE, 0xA0, familiar_picture);
    Draw_Clipped_Picture(0x84, -3, lab_overlay_picture);
}

/* Blanks the whole 320x200 screen to black (color 0); the redraw routine while a newly learned spell is announced. */
void far Blank_Screen(void)
{
    VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
}

/*
 * Loads the Wizlab scene of a newly learned spell: takes the palette from the player's wizard's
 * portrait, draws the lab (picture 19) onto page 2, then loads pictures 20 and 21, the familiar of
 * the wizard's primary realm and the portrait for Draw_Wizlab_Frame.
 */
void far Load_Wizlab_Pictures(void)
{
    char realm;  /* a char, as the bytes need */
    realm = wizard_records[0].primary_realm;
    /* the portrait first only for its palette: the next load into screen_space replaces it */
    wizard_picture = Load_LBX_Entry_Into_Space("Wizlab", wizard_records[0].portrait, screen_space);
    Load_Picture_Base_Palette(wizard_picture);
    wizlab_picture = Load_LBX_Entry_Into_Space("Wizlab", 19, screen_space);
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, wizlab_picture);
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    wizlab_picture = Load_LBX_Entry_Into_Space("Wizlab", 20, screen_space);
    familiar_picture = Append_LBX_Entry_To_Space("Wizlab", realm + 14, screen_space);
    lab_overlay_picture = Append_LBX_Entry_To_Space("Wizlab", 21, screen_space);
    wizard_picture = Append_LBX_Entry_To_Space("Wizlab", wizard_records[0].portrait, screen_space);
}

/*
 * Shows the player a newly learned spell: with spell animations on, the Wizlab scene, then the
 * spell appearing with a sparkle on its page of the spell book and, if it was the spell being
 * researched, the pages turned on to the research pages; else the "You have mastered the spell of"
 * notice. Returns 0 when it was researched and no research choice is left; no caller uses the value.
 */
int far Show_Learned_Spell(int spell, int was_researched)
{
    int k;
    int cost;
    int side;           /* the spell's page: 0 left, 1 right */
    int found;
    int unused_click_area;
    char cost_text[10];
    int input;
    int num_choices;
    int notice_picture;
    char spell_name[20];
    char colors[16];
    char description[110];
    register int i, j;

    cur_spell = spell;
    if (spell_animations == 1) {
        if (background_music == 1) {
            Fade_Music_And_Stop_Sound();
            spell_music = Load_LBX_Entry_Into_Space("music", 0x28, music_buf);
            Play_Music_Or_Sound(spell_music);
        }
        Fade_Out_4_Steps();
        Set_Mouse_Regions(1, &standard_mouse_regions[1]);
        Load_Wizlab_Pictures();
        Set_Draw_To_Back_Page();
        Draw_Wizlab_Frame();
        screen_transition = 2;
        Show_Back_Page();
        Clear_Controls();
        i = Add_Click_Area(0, 0, 0x13F, 0xC7, "", -1);  /* any click ends the scene */
        Set_Redraw_Routine(Draw_Wizlab_Frame, 2);
        for (k = 0; k < 60 && Get_Input() == 0; k++) {
            Mark_Time();
            Set_Draw_To_Back_Page();
            Draw_Wizlab_Frame();
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
        Clear_Controls();
        Set_Redraw_Routine(Blank_Screen, 3);
        Fade_Out_4_Steps();
        Set_Draw_To_Back_Page();
        Blank_Screen();
        Show_Back_Page();
        Load_Palette(0, -1);
        Reset_Color_Cycle();
        Flag_Palette_Range(0, 0xFE);
        Build_Remap_Table_Range(10, 11);
        Build_Remap_Table_Range(0, 0);
        Build_Overland_Spell_Book(2, 4);
        spell_book_screen_picture = Load_LBX_Entry_Into_Space("Scroll", 6, screen_space);
        Set_Draw_To_Back_Page();
        Draw_Picture(0, 0, spell_book_screen_picture);
        Save_Back_Page_To_Page_2();
        Set_Draw_To_Shown_Page();
        /* the spell's place among the known and learnable spells' pages (all but the two research
           pages): its pair from cur_spell_book_page, its side and its row scratch_count (j stops one past it) */
        found = 0;
        for (i = 0; i < num_spell_book_pages - 2 && found == 0; i++) {
            for (j = 0; j < spell_book_pages[i].num_spells && found == 0; j++) {
                if (abs(spell_book_pages[i].spells[j]) == spell) {
                    if (i % 2 == 0) {
                        cur_spell_book_page = i;
                        side = 0;
                        spell_book_mode = 0;
                    } else {
                        side = 1;
                        spell_book_mode = 1;
                        cur_spell_book_page = i - 1;
                    }
                    scratch_count = j;
                    found = 1;
                }
            }
        }
        /* not found: list it as learnable and look again, the research page included */
        if (found == 0) {
            /* LATENT BUG: for the first spell of any realm but Nature, this would make the first spell
               of the realm before it learnable (forgotten, if known) instead. The realm is taken as
               (spell - 2) / 40, not (spell - 1) / 40. Learn_Spell, the only caller, has already marked
               the spell known (spell_status 2), so the book always holds it and this never runs. */
            wizard_records[0].spell_status[(spell - 2) / 40][(spell - 1) % 40] = 1;
            Build_Overland_Spell_Book(2, 4);
            for (i = 0; i < num_spell_book_pages - 1 && found == 0; i++) {
                for (j = 0; j < spell_book_pages[i].num_spells && found == 0; j++) {
                    if (abs(spell_book_pages[i].spells[j]) == spell) {
                        if (i % 2 == 0) {
                            cur_spell_book_page = i;
                            side = 0;
                            spell_book_mode = 0;
                        } else {
                            side = 1;
                            spell_book_mode = 1;
                            cur_spell_book_page = i - 1;
                        }
                        scratch_count = j;
                        found = 1;
                    }
                }
            }
        }
        Reset_Space(screen_space);
        for (i = 0; i < 16; i++)
            spell_descriptions[i] = (char far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 12));
        Load_Spell_Descriptions(cur_spell_book_page);
        Mark_Space(screen_space);
        work_picture_buf2 = Allocate_Next_Space_Block(screen_space, 0x708);
        work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x145);
        spell_animation = Append_LBX_Entry_To_Space("SPECFX", 0x31, screen_space);
        /* the spell's entry as it first appears, all in the highlight colour: name, cost, description */
        Far_String_Copy(description, 0, spell_descriptions[side * 4 + j - 1]);
        Create_Blank_Bitmap(0x81, 0x25, work_picture_buf1);
        cost = Calculate_Spell_Cost(0, cur_spell, 0);
        for (k = 0; k < 16; k++)
            colors[k] = 0xC6;
        Set_Font_Colors(7, colors);
        Far_String_Copy(spell_name, 0, &spell_data[cur_spell]);
        Draw_String_To_Bitmap(0, 0, spell_name, work_picture_buf1);
        Set_Font_Colors(6, colors);
        Draw_String_To_Bitmap(0, 0xB, "SP Cost :", work_picture_buf1);
        itoa(cost, cost_text, 10);
        Draw_String_Right_To_Bitmap(0x2A, 0xB, cost_text, work_picture_buf1);
        Set_Font_Line_Spacing(0);
        Set_Font_Char_Spacing(1);
        Draw_Wrapped_Text_To_Bitmap(0, 0x11, 0x80, description, 0, work_picture_buf1);
        Clear_Controls();
        anim_frame = 0;
        unused_click_area = Add_Click_Area(0, 0, 0x13F, 0xC7, (char *)-1, -1);
        input = 0;
        Set_Redraw_Routine(Draw_Learned_Spell_Frame, 2);
        /* 45 frames, or until a click */
        for (anim_frame = 0; anim_frame < 45 && input == 0; anim_frame++) {
            input = Get_Input();
            if (anim_frame < 15)
                Cycle_Palette_Color(0xC6, 0x12, 0xE, 9, 0x26, 0x26, 0x35, 2);
            Set_Draw_To_Back_Page();
            Draw_Learned_Spell_Frame();
            Show_Back_Page();
            if (anim_frame == 0)
                screen_transition = 0;
        }
        Undo_Space_To_Mark(screen_space);
        Disable_Redraw_Routine();
        if (was_researched == 1) {
            /* on to the research pages, for the choice of the next spell to research: one pair
               on, then, if still short of them, straight to the research pages */
            num_choices = 0;
            for (i = 0; i < 8; i++)
                if (wizard_records[0].research_spells[i] > 0)
                    num_choices++;
            if (num_choices == 0) {
                Fade_Music_And_Stop_Sound();
                Play_Background_Music();
                return 0;
            }
            if (cur_spell_book_page < research_spell_book_page) {
                Load_Spell_Descriptions(cur_spell_book_page + 2);
                Animate_Spell_Book_Page_Turn(1);
                cur_spell_book_page += 2;
                for (i = 0; i < 8; i++)
                    Far_String_Copy(spell_descriptions[i], spell_descriptions[i + 8]);
                spell_book_mode = 1;
                Set_Draw_To_Back_Page();
                Draw_Spell_Book_Screen();
                Show_Back_Page();
            }
            if (cur_spell_book_page < research_spell_book_page) {
                Load_Spell_Descriptions(research_spell_book_page);
                Animate_Spell_Book_Page_Turn(0x29A);
                cur_spell_book_page = research_spell_book_page;
                for (i = 0; i < 8; i++)
                    Far_String_Copy(spell_descriptions[i], spell_descriptions[i + 8]);
                spell_book_mode = 1;
                Set_Draw_To_Back_Page();
                Draw_Spell_Book_Screen();
                Show_Back_Page();
            }
            Flag_Palette_Range(0, 0xE0);
            Build_Remap_Table_Range(10, 11);
        }
        spell_book_mode = 1;
        Set_Draw_To_Back_Page();
        Draw_Spell_Book_Screen();
        Set_Mouse_Regions(1, &standard_mouse_regions[0]);
        Show_Back_Page();
    } else {
        Reset_Space(screen_space);
        Reset_Screen_Space();
        notice_picture = Append_LBX_Entry_To_Space("Spellscr", 0x3C, screen_space);
        Set_Redraw_Routine(Blank_Screen, 2);
        Set_Draw_To_Back_Page();
        Redraw_Main_Screen();
        strcpy(message_buffer, "You have mastered the spell of ");
        Far_String_Copy(spell_name, 0, &spell_data[spell]);
        strcat(message_buffer, spell_name);
        Show_Realm_Notice(0, 0x28, 2, message_buffer, 0, notice_picture, 0, 9, 0, 0, 0, 1, 0);
        Disable_Redraw_Routine();
    }
}

/*
 * Draws frame anim_frame of a newly learned spell appearing in the spell book: its entry, drawn in
 * work_picture_buf1, gives way from the middle to the page's own entry (row scratch_count of the page on
 * side spell_book_mode) over frames 22-27, under the SPECFX sparkle of frames 16-28.
 */
void far Draw_Learned_Spell_Frame(void)
{
    int left_x[6] = { 0x35, 0x2D, 0x25, 0x10, 6, 6 };
    int right_x[6] = { 0x40, 0x47, 0x4F, 0x65, 0x6F, 0x6F };

    Restore_Back_Page_From_Page_2();
    if (spell_book_mode == 1) {
        Draw_Spell_Book_Page(cur_spell_book_page, work_picture_buf2, 1);
        Draw_Bitmap_Clipped(0x19, -20, work_picture_buf2);
    } else {
        Draw_Spell_Book_Page(cur_spell_book_page + 1, work_picture_buf2, 0);
        Draw_Bitmap_Clipped(0xAD, -20, work_picture_buf2);
    }
    if (spell_book_mode == 0)
        Draw_Spell_Book_Page(cur_spell_book_page, work_picture_buf2, 1);
    else
        Draw_Spell_Book_Page(cur_spell_book_page + 1, work_picture_buf2, 0);
    if (anim_frame < 22) {
        Clear_Bitmap_Rectangle(0, scratch_count * 37 + 0x30, 0x81, scratch_count * 37 + 0x52, work_picture_buf2);
    } else if (anim_frame < 28) {
        Clear_Bitmap_Rectangle(0, scratch_count * 37 + 0x30, left_x[anim_frame - 22], scratch_count * 37 + 0x52, work_picture_buf2);
        Clear_Bitmap_Rectangle(right_x[anim_frame - 22], scratch_count * 37 + 0x30, 0x81, scratch_count * 37 + 0x52, work_picture_buf2);
        Clear_Bitmap_Rectangle(left_x[anim_frame - 22], 0, right_x[anim_frame - 22], 0x25, work_picture_buf1);
    }
    if (spell_book_mode == 0) {
        Draw_Bitmap_Clipped(0x19, -20, work_picture_buf2);
        if (anim_frame < 27)
            Draw_Bitmap(0x19, scratch_count * 37 + 0x1C, work_picture_buf1);
        if (anim_frame > 15 && anim_frame < 29) {
            Set_Picture_Frame(spell_animation, anim_frame - 16);
            Draw_Picture(0x14, scratch_count * 37 + 0x15, spell_animation);
        }
    } else {
        Draw_Bitmap_Clipped(0xAD, -20, work_picture_buf2);
        if (anim_frame < 27)
            Draw_Bitmap(0xAD, scratch_count * 37 + 0x1C, work_picture_buf1);
        if (anim_frame > 15 && anim_frame < 29) {
            Set_Picture_Frame(spell_animation, anim_frame - 16);
            Draw_Picture(0xA8, scratch_count * 37 + 0x18, spell_animation);
        }
    }
}

/*
 * Loads the spells' descriptions from DESC.LBX into spell_descriptions: rows 0-7 for the open pair
 * of pages, rows 8-15 for the pair starting at turn_to_page; rows without a spell are left empty.
 */
void far Load_Spell_Descriptions(int turn_to_page)
{
    register int page, row;
    char description[110];
    for (page = 0; page < 16; page++) /* page serves as the row index here */
        Far_String_Copy(spell_descriptions[page], "", 0);
    for (page = cur_spell_book_page; page <= cur_spell_book_page + 1; page++) {
        if (page >= 0 && page < num_spell_book_pages) {
            for (row = 0; row < 4; row++) {
                if (row < spell_book_pages[page].num_spells) {
                    Load_LBX_Records_To_Buffer("Desc", 0, description, abs(spell_book_pages[page].spells[row]), 1, 110);
                    Far_String_Copy(spell_descriptions[(page - cur_spell_book_page) * 4 + row], description, 0);
                } else
                    Far_String_Copy(spell_descriptions[(page - cur_spell_book_page) * 4 + row], "", 0);
            }
        } else {
            for (row = 0; row < 4; row++)
                Far_String_Copy(spell_descriptions[(page - cur_spell_book_page) * 4 + row], "", 0);
        }
    }
    for (page = turn_to_page; page <= turn_to_page + 1; page++) {
        if (page >= 0 && page < num_spell_book_pages) {
            for (row = 0; row < 4; row++) {
                if (row < spell_book_pages[page].num_spells) {
                    Load_LBX_Records_To_Buffer("Desc", 0, description, abs(spell_book_pages[page].spells[row]), 1, 110);
                    Far_String_Copy(spell_descriptions[(page - turn_to_page + 2) * 4 + row], description, 0);
                } else
                    Far_String_Copy(spell_descriptions[(page - turn_to_page + 2) * 4 + row], "", 0);
            }
        } else {
            for (row = 0; row < 4; row++)
                Far_String_Copy(spell_descriptions[(page - turn_to_page + 2) * 4 + row], "", 0);
        }
    }
}

/*
 * Runs the Apprentice advisor: the player's whole spell book, known and learnable spells and the
 * research pages, opened at the research pages, its pages turned with the corner arrows until a
 * click below them or Esc; each known spell and research choice shown has its help.
 */
void far Run_Apprentice_Screen(void)
{
    int input;
    int esc;
    int right;
    int left;
    register int i;
    register int done;

    Reset_Color_Cycle();
    Build_Overland_Spell_Book(2, 4);
    cur_spell_book_page = research_spell_book_page;
    spell_book_mode = 2;
    spell_book_screen_picture = Load_LBX_Entry_Into_Space("Scroll", 6, screen_space);
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, spell_book_screen_picture);
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    Load_LBX_Records_To_Buffer("hlpentry", 0x18, (char *)help_regions, 0, 10, 10);
    Reset_Space(screen_space);
    for (i = 0; i < 16; i++)
        spell_descriptions[i] = (char far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 9));
    Load_Spell_Descriptions(cur_spell_book_page);
    Set_Redraw_Routine(Draw_Spell_Book_Screen, 2);
    Clear_Controls();
    left = Add_Click_Area(0xF, 7, 0x1E, 0x16, "", -1);
    right = Add_Click_Area(0x122, 7, 0x131, 0x16, "", -1);
    esc = Add_Click_Area(0, 0x19, 0x13F, 0xC7, "\033", -1);
    done = 0;
    Set_Help_Regions(help_regions, 10);
    while (done == 0) {
        input = Get_Input();
        /* the help of the open pair's spells but the learnable ones: regions 2-5 the left page's,
           6-9 the right page's; Spell of Return (0xD6) has its help at record 0x291 */
        for (i = 0; i < 4; i++) {
            if (spell_book_pages[cur_spell_book_page].num_spells > i && spell_book_pages[cur_spell_book_page].spells[i] > 0) {
                if (abs(spell_book_pages[cur_spell_book_page].spells[i]) == SPELL_SPELL_OF_RETURN)
                    help_regions[i + 2].help_entry = 0x291;
                else
                    help_regions[i + 2].help_entry = abs(spell_book_pages[cur_spell_book_page].spells[i]);
            } else
                help_regions[i + 2].help_entry = -1;
        }
        for (i = 0; i < 4; i++) {
            if (spell_book_pages[cur_spell_book_page + 1].num_spells > i && spell_book_pages[cur_spell_book_page + 1].spells[i] > 0) {
                if (abs(spell_book_pages[cur_spell_book_page + 1].spells[i]) == SPELL_SPELL_OF_RETURN)
                    help_regions[i + 6].help_entry = 0x291;
                else
                    help_regions[i + 6].help_entry = abs(spell_book_pages[cur_spell_book_page + 1].spells[i]);
            } else
                help_regions[i + 6].help_entry = -1;
        }
        if (input == esc)
            done = 1;
        if (input == right && num_spell_book_pages - 2 > cur_spell_book_page) {
            Load_Spell_Descriptions(cur_spell_book_page + 2);
            Animate_Spell_Book_Page_Turn(1);
            cur_spell_book_page += 2;
            for (i = 0; i < 8; i++)
                Far_String_Copy(spell_descriptions[i], spell_descriptions[i + 8]);
            Set_Draw_To_Back_Page();
            Draw_Spell_Book_Screen();
            Show_Back_Page();
        }
        if (input == left && cur_spell_book_page > 1) {
            Load_Spell_Descriptions(cur_spell_book_page - 2);
            Animate_Spell_Book_Page_Turn(0);
            cur_spell_book_page -= 2;
            for (i = 0; i < 8; i++)
                Far_String_Copy(spell_descriptions[i], spell_descriptions[i + 8]);
            Set_Draw_To_Back_Page();
            Draw_Spell_Book_Screen();
            Show_Back_Page();
        }
        if (done == 0) {
            Set_Draw_To_Back_Page();
            Draw_Spell_Book_Screen();
            Show_Back_Page();
        }
    }
    /* kept, though the next building of the book sets it back to the research pages */
    research_spell_book_page = cur_spell_book_page;
    Clear_Help_Regions();
    Disable_Redraw_Routine();
}

/*
 * Draws spell book page `page` into bitmap: each spell's name (highlighted if being researched, in
 * other font styles if only learnable), its casting cost and turns, or on the research pages its
 * research cost and turns, and its description, then the page's title, centred for a left page
 * (left_page 1) or a right one.
 */
void far Draw_Spell_Book_Page(int page, unsigned bitmap, int left_page)
{
    register int i;
    int j;
    int cost;
    int turns;
    long research;
    int desc_page; /* which page of spell_descriptions holds this page's descriptions: 0-1 open, 2-3 turned to */
    char colors[16];
    char text[110];
    char buf[20];

    desc_page = page - cur_spell_book_page;
    if (desc_page < 0)
        desc_page = abs(desc_page) + (desc_page + 2) * 2;
    if (desc_page > 2)
        desc_page = desc_page % 2 + 2;
    colors[0] = 0xB8;
    for (i = 1; i < 16; i++)
        colors[i] = 0xBA;
    Create_Blank_Bitmap(0x81, 0xC8, bitmap);
    for (i = 0; i < spell_book_pages[page].num_spells; i++) {
        if (spell_book_pages[page].spells[i] == wizard_records[0].researching_spell) {
            for (j = 0; j < 16; j++)
                colors[j] = 0xC6;
            Set_Font_Colors(4, colors);
        } else {
            for (j = 0; j < 16; j++)
                colors[j] = 0xBA;
            if (spell_book_pages[page].spells[i] < 0)
                Set_Font_Colors(7, colors);
            else
                Set_Font_Colors(4, colors);
        }
        Far_String_Copy(buf, 0, &spell_data[abs(spell_book_pages[page].spells[i])]);
        Draw_String_To_Bitmap(0, i * 37 + 48, buf, bitmap);
        if (spell_book_pages[page].spells[i] == wizard_records[0].researching_spell) {
            for (j = 0; j < 16; j++)
                colors[j] = 0xC6;
            Set_Font_Colors(0, colors);
        } else {
            colors[0] = 0xB8;
            colors[1] = 0xB9;
            if (spell_book_pages[page].spells[i] < 0)
                Set_Font_Colors(6, colors);
            else
                Set_Font_Colors(0, colors);
        }
        if (page < research_spell_book_page) {
            cost = Calculate_Spell_Cost(0, abs(spell_book_pages[page].spells[i]), 0);
            if (casting_limit == 0)
                turns = 999;
            else
                turns = (cost + casting_limit - 1) / casting_limit;
            strcpy(text, "Casting Cost:");
            itoa(cost, buf, 10);
            strcat(text, buf);
            strcat(text, " (");
            itoa(turns, buf, 10);
            strcat(text, buf);
            if (turns == 1)
                strcat(text, " turn)");
            else
                strcat(text, " turns)");
        } else {
            if (spell_book_pages[page].spells[i] == wizard_records[0].researching_spell)
                research = wizard_records[0].research_left;
            else if (abs(spell_book_pages[page].spells[i]) == SPELL_SPELL_OF_MASTERY)
                research = (unsigned)wizard_records[0].spell_of_mastery_research;
            else
                research = spell_data[abs(spell_book_pages[page].spells[i])].research_cost;
            /* BUG: for a Conjurer, the research pages show a summoning spell of Nature, Sorcery,
               Chaos or Life as taking more turns than it does, and the other Death and Arcane spells
               fewer. The turns divide by research_per_realm[realm], which Build_Overland_Spell_Book
               works out with the Spell_Research_Bonus of the realm's first spell (realm * 40 + 1),
               not this spell's own: Skeletons and Magic Spirit get the summoning bonus, Earth to
               Mud, Resist Magic, Warp Wood and Bless do not. Fixed in CP 1.60 (W652FIX). */
            if (research_per_realm[spell_data[abs(spell_book_pages[page].spells[i])].realm] == 0)
                turns = 999;
            else
                turns = (research + research_per_realm[spell_data[abs(spell_book_pages[page].spells[i])].realm] - 1)
                    / research_per_realm[spell_data[abs(spell_book_pages[page].spells[i])].realm];
            strcpy(text, "Research Cost:");
            ltoa(research, buf, 10);
            strcat(text, buf);
            strcat(text, " (");
            itoa(turns, buf, 10);
            strcat(text, buf);
            strcat(text, turns == 1 ? " turn)" : " turns)");
        }
        Draw_String_To_Bitmap(0, i * 37 + 59, text, bitmap);
        if (abs(spell_book_pages[page].spells[i]) > 0) {
            Set_Font_Line_Spacing(0);
            Set_Font_Char_Spacing(1);
            Far_String_Copy(text, 0, spell_descriptions[desc_page * 4 + i]);
            Draw_Wrapped_Text_To_Bitmap(0, i * 37 + 65, 0x80, text, 0, bitmap);
        }
    }
    if (spell_book_pages[page].num_spells > 0 || page >= research_spell_book_page) {
        /* the title's colours, set in this paired order for the bytes */
        colors[0] = 0xB8;
        colors[8] = 0x2E;
        colors[1] = 0x37;
        colors[9] = 0x2E;
        colors[2] = 0x2F;
        colors[10] = 0x2E;
        colors[3] = 0x27;
        colors[11] = 0x2E;
        colors[4] = 0x2E;
        colors[12] = 0x2E;
        colors[5] = 0x2E;
        colors[13] = 0x2E;
        colors[6] = 0x2E;
        colors[14] = 0x2E;
        colors[7] = 0x2E;
        colors[15] = 0x2E;
        Set_Font_Colors(5, colors);
        /* the left page of the open pair or of the pair being turned to, the first of a section, or a research page */
        if (abs(cur_spell_book_page - page) == 2 || page == cur_spell_book_page
            || spell_data[abs(spell_book_pages[page].spells[0])].section != spell_data[abs(spell_book_pages[page - 1].spells[0])].section
            || page >= research_spell_book_page) {
            if (left_page == 1)
                Draw_String_Centered_To_Bitmap(0x42, 0x1E, spell_book_pages[page].title, bitmap);
            else
                Draw_String_Centered_To_Bitmap(0x3A, 0x1E, spell_book_pages[page].title, bitmap);
        }
    }
}

/*
 * Has the player choose the next spell to research on the spell book's research pages ("Choose a
 * new spell to research"), making it researching_spell. Returns 0 at once when there is no research
 * choice; otherwise returns nothing, and no caller uses the value.
 */
int far Choose_Research_Spell(void)
{
    int input;
    int x;
    int y;
    int choice_areas[8];   /* by research choice: rows 0-3 of the left page, then of the right */
    register int i;
    register int done;     /* first the count of research choices */

    done = 0;
    for (i = 0; i < 8; i++)
        if (wizard_records[0].research_spells[i] > 0)
            done++;
    if (done == 0)
        return 0;
    spell_book_screen_picture = Load_LBX_Entry_Into_Space("Scroll", 6, screen_space);
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, spell_book_screen_picture);
    Save_Back_Page_To_Page_2();
    Build_Overland_Spell_Book(2, 4);
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    spell_book_mode = 0;
    Reset_Space(screen_space);
    for (i = 0; i < 16; i++)
        spell_descriptions[i] = (char far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 9));
    cur_spell_book_page = research_spell_book_page;
    Load_Spell_Descriptions(cur_spell_book_page);
    Set_Redraw_Routine(Draw_Spell_Book_Screen, 2);
    Clear_Controls();
    for (i = 0; i < 8; i++) {
        x = i / 4 * 0x93 + 0x19;
        y = i % 4 * 0x25 + 0x19;
        choice_areas[i] = Add_Click_Area(x, y, x + 0x6E, y + 0x21, "", -1);
    }
    screen_transition = 3;
    Set_Draw_To_Back_Page();
    Draw_Spell_Book_Screen();
    Show_Back_Page();
    done = 0;
    Load_LBX_Records_To_Buffer("hlpentry", 0x18, (char *)help_regions, 0, 10, 10);
    Set_Help_Regions(help_regions, 10);
    /* no page arrows here, so none of their help */
    help_regions[0].help_entry = -1;
    help_regions[1].help_entry = -1;
    while (done == 0) {
        input = Get_Input();
        /* the spells' help, as in Run_Apprentice_Screen */
        for (i = 0; i < 4; i++) {
            if (spell_book_pages[cur_spell_book_page].num_spells > i && spell_book_pages[cur_spell_book_page].spells[i] > 0) {
                if (abs(spell_book_pages[cur_spell_book_page].spells[i]) == SPELL_SPELL_OF_RETURN)
                    help_regions[i + 2].help_entry = 0x291;
                else
                    help_regions[i + 2].help_entry = abs(spell_book_pages[cur_spell_book_page].spells[i]);
            } else
                help_regions[i + 2].help_entry = -1;
        }
        for (i = 0; i < 4; i++) {
            if (spell_book_pages[cur_spell_book_page + 1].num_spells > i && spell_book_pages[cur_spell_book_page + 1].spells[i] > 0) {
                if (abs(spell_book_pages[cur_spell_book_page + 1].spells[i]) == SPELL_SPELL_OF_RETURN)
                    help_regions[i + 6].help_entry = 0x291;
                else
                    help_regions[i + 6].help_entry = abs(spell_book_pages[cur_spell_book_page + 1].spells[i]);
            } else
                help_regions[i + 6].help_entry = -1;
        }
        for (i = 0; i < 8; i++) {
            if (choice_areas[i] == input && wizard_records[0].research_spells[i] > 0) {
                wizard_records[0].researching_spell = wizard_records[0].research_spells[i];
                done = 1;
            }
        }
        if (done == 0) {
            Set_Draw_To_Back_Page();
            Draw_Spell_Book_Screen();
            Show_Back_Page();
        }
    }
    Clear_Help_Regions();
    Disable_Redraw_Routine();
}

/*
 * Has the player choose new research when the spell being researched has become known (as
 * treasure or in diplomacy), and sets its research cost. faded 1: called with the screen faded
 * out, so it first fades in on a black screen and afterwards fades back out to black.
 */
void far Replace_Known_Research_Spell(int faded)
{
    register int fade = faded, spell;   /* the copy, first in a register, is needed for the bytes */
    spell = abs(wizard_records[0].researching_spell);
    /* LATENT BUG: with no spell being researched, the player could be made to choose research with
       nothing left to choose. For researching_spell 0 this reads spell_status[0][-1], the high byte
       of researching_spell itself, which is then 0, never 2 (known). */
    if (wizard_records[0].spell_status[(spell - 1) / 40][(spell - 1) % 40] == 2) {
        if (fade == 1) {
            Set_Draw_To_Back_Page();
            VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
            Draw_Controls_And_Flip();
            Copy_Shown_Page_To_Back_Page();
            Fade_In_4_Steps();
        }
        Choose_Research_Spell();
        wizard_records[0].research_left = wizard_records[0].researching_spell == SPELL_SPELL_OF_MASTERY ? wizard_records[0].spell_of_mastery_research : spell_data[wizard_records[0].researching_spell].research_cost;
        if (fade == 1) {
            Fade_Out_4_Steps();
            Set_Draw_To_Back_Page();
            VGA_Fill_Rectangle(0, 0, 0x13F, 0xC7, 0);
            Draw_Controls_And_Flip();
            Copy_Shown_Page_To_Back_Page();
            Load_Palette(0, -1);
        }
    }
}


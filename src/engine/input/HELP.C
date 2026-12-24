#include "GLOBALS.H"
struct Help_Record *help_record;
char help_title_colors[5] = "\271////";
char help_text_colors[5] = "\2707777";

/*
 * Shows the help of a help region (Show_Help_At_Pointer): record first_record of HELP.LBX entry 2
 * and the records chained after it, each with its picture, title and text, in one box until a key
 * or click. screen_space, the near buffer and the controls are saved and then restored.
 * Changed in CP 1.60 (W658FIX): it draws each help picture from the copy it loaded first instead of
 * loading it again.
 */
void far Show_Help(int first_record)
{
    int top_picture, bottom_picture, text_height, page_frame, i, top_margin, bottom_margin, box_x, box_top,
        box_bottom, record_count;
    int title_x, title_dy, line_height, next_record, max_picture_width, max_picture_height, picture_left,
        picture_dy, font_height, near_buffer_copy, this_record;
    int picture_height, picture_width, old_control_count, picture_top, bitmap;
    int pictures[10];
    register int y;
    register int record;

    Copy_Shown_Page_To_Back_Page();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    /* Saves screen_space to EMM, as Save_Screen_Space_To_EMM does. The bytes need the cast: they
       push the count as a long, where Far_Copy's prototype pushes a word. */
    page_frame = Map_VGA_File_Pages();
    ((void (far *)(void far *, void far *, long))Far_Copy)(
        (void _seg *)page_frame + (void near *)0, (void _seg *)screen_space + (void near *)0, 0x8000L);
    ((void (far *)(void far *, void far *, long))Far_Copy)(
        (void _seg *)(page_frame + 0x800) + (void near *)0,
        (void _seg *)(screen_space + 0x800) + (void near *)0, 0x8000L);
    old_control_count = control_count;
    control_count = 0;
    near_buffer_copy = Allocate_First_Space_Block(screen_space, 0xfc);
    Far_Copy((void _seg *)near_buffer_copy + (void near *)0, (void _seg *)0 + (void near *)near_buffer, 0xfa0);
    bitmap = Allocate_Next_Space_Block(screen_space, 0xfa);
    Near_Allocate_Mark();
    help_record = Near_Allocate_First(sizeof(struct Help_Record));
    /* Counts the chain's records and finds the size of the largest picture. */
    record_count = 0;
    next_record = 1;
    max_picture_width = 0;
    max_picture_height = 0;
    /* LATENT BUG: help that chains more than 10 records would write past pictures on the stack,
       corrupting the help box or crashing the game. Nothing checks record_count against the 10
       entries of pictures; but no chain in HELP.LBX is that long, and 11 records, even without
       text, would make the box taller than the screen. */
    for (record = first_record; next_record != 0; record_count++) {
        Load_LBX_Records_To_Buffer("HELP", 2, (char *)help_record, record, 1, sizeof(struct Help_Record));
        next_record = help_record->next_record;
        if (next_record == -1) record++;
        else record = next_record;
        if (help_record->picture_lbx[0] != 0) {
            pictures[record_count] = Append_LBX_Entry_To_Space(help_record->picture_lbx,
                help_record->picture_entry, screen_space);
            Reset_Picture_Frame(pictures[record_count]);
            Draw_Picture_To_Bitmap(pictures[record_count], bitmap);
            /* Only the width and height are wanted here; picture_dy is set below. */
            Get_Bitmap_Solid_Bounds(bitmap, &picture_left, &picture_dy, &picture_width, &picture_height);
            if (picture_width > max_picture_width) max_picture_width = picture_width;
            if (picture_height > max_picture_height) max_picture_height = picture_height;
        } else {
            pictures[record_count] = 0;
        }
    }
    if (max_picture_width != 0) max_picture_width += 6;
    /* Each title line is as high as the larger of the font and the pictures; the smaller is
       centred in it. */
    font_height = 9;
    if (max_picture_height > font_height) {
        title_dy = (max_picture_height - font_height) / 2;
        picture_dy = 0;
        line_height = max_picture_height + 2;
    } else {
        picture_dy = (font_height - max_picture_height) / 2;
        title_dy = 0;
        line_height = font_height + 2;
    }
    title_x = max_picture_width;
    top_picture = Append_LBX_Entry_To_Space("help", 0, screen_space);
    bottom_picture = Append_LBX_Entry_To_Space("help", 1, screen_space);
    /* Measures the height of all the records' titles and texts. */
    y = 2;
    record = first_record;
    for (i = 0; i < record_count; i++) {
        Set_Font_Colors(1, help_text_colors);
        Load_LBX_Records_To_Buffer("help", 2, (char *)help_record, record, 1, sizeof(struct Help_Record));
        if (help_record->text[0] == 0) y += line_height + 4;
        else y += line_height + Get_Wrapped_Text_Height(180, help_record->text) + 6;
        next_record = help_record->next_record;
        if (next_record == -1) record++;
        else record = next_record;
    }
    y -= 5;
    text_height = y;
    top_margin = 24;
    bottom_margin = 24;
    box_x = 50;
    box_top = 100 - (text_height + top_margin + bottom_margin) / 2;
    box_bottom = box_top + top_margin + text_height - 1;
    /* The box's top picture, cut off at the text's bottom, and its bottom edge below that. */
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, 319, box_bottom);
    Draw_Clipped_Picture(box_x, box_top, top_picture);
    Reset_Window();
    Draw_Clipped_Picture(box_x, box_top + top_margin + text_height, bottom_picture);
    Reset_Window();
    /* Draws each record: its picture, centred left of its title, then its text below. */
    y = box_top + top_margin + 2;
    record = first_record;
    for (i = 0; i < record_count; i++) {
        this_record = record;
        Load_LBX_Records_To_Buffer("help", 2, (char *)help_record, record, 1, sizeof(struct Help_Record));
        next_record = help_record->next_record;
        if (next_record == -1) record++;
        else record = next_record;
        if (pictures[i] != 0) {
            pictures[i] = Append_LBX_Entry_To_Space(help_record->picture_lbx, help_record->picture_entry, screen_space);
            Reset_Picture_Frame(pictures[i]);
            Draw_Picture_To_Bitmap(pictures[i], bitmap);
            Get_Bitmap_Solid_Bounds(bitmap, &picture_left, &picture_top, &picture_width, &picture_height);
            /* The pictures of records below 250 draw their colours E8h and up as remaps of
               the box beneath them. */
            if (this_record < 250) Set_Bitmap_Remap_Flag(bitmap);
            Draw_Bitmap(box_x + (max_picture_width - picture_width - 6) / 2 + 20 - picture_left,
                        y + picture_dy - picture_top, bitmap);
        }
        Set_Font_Colors(4, help_title_colors);
        Draw_String(title_x + box_x + 18, y + title_dy, help_record->title);
        Set_Font_Colors(1, help_text_colors);
        y += line_height;
        Draw_Wrapped_Text(box_x + 20, y, 180, help_record->text, 0);
        if (help_record->text[0] == 0) y += 4;
        else y += Get_Wrapped_Text_Height(180, help_record->text) + 6;
    }
    y -= 5;
    Draw_Controls_And_Flip();
    Copy_Shown_Page_To_Back_Page();
    Save_Redraw_Routine();
    Set_Redraw_Routine(Help_Redraw_Nothing, 1);
    Wait_For_Input();
    Restore_Redraw_Routine();
    Far_Copy((void _seg *)0 + (void near *)near_buffer, (void _seg *)near_buffer_copy + (void near *)0, 0xfa0);
    Near_Allocate_Undo();
    /* Restores screen_space from EMM, as Restore_Screen_Space_From_EMM does; the bytes need the
       cast, as above. */
    page_frame = Map_VGA_File_Pages();
    ((void (far *)(void far *, void far *, long))Far_Copy)(
        (void _seg *)screen_space + (void near *)0, (void _seg *)page_frame + (void near *)0, 0x8000L);
    ((void (far *)(void far *, void far *, long))Far_Copy)(
        (void _seg *)(screen_space + 0x800) + (void near *)0,
        (void _seg *)(page_frame + 0x800) + (void near *)0, 0x8000L);
    control_count = old_control_count;
}

/* The redraw routine Show_Help sets while it waits on the help box: draws nothing, since
   the box was drawn once before the wait and stays on the screen. */
void far Help_Redraw_Nothing(void)
{
}

/* Maps logical pages 1 to 4 of the VGAFILEH EMS handle into the page frame and returns the frame's
   segment: the 64K where Show_Help, Save_Screen_Space_To_EMM and Restore_Screen_Space_From_EMM save
   and restore screen_space. */
int far Map_VGA_File_Pages(void)
{
    EMM_Map_Four_Pages_Multiple(1, vga_file_handle);
    return emm_page_frame;
}

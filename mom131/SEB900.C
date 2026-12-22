#include "MOM.H"
struct Help_Record *help_record;
char help_title_colors[5] = "\271////";
char help_text_colors[5] = "\2707777";

/*
 * Shows the chain of help entries from "HELP"/"help" starting at entry: saves the screen, sizes
 * each entry's picture and text, draws them in a framed box and waits, then restores the screen.
 */
void far FUN_EB900(int entry)
{
    int pic1, pic2, height, seg, i, padT, padB, x, top, bottom, count;
    int textX, textDy, lineH, next, maxW, maxH, ox, picDy, fontH, save, cur;
    int h, w, savedE8A2, oy, pic;
    int pics[10];
    register int y;
    register int e;

    Copy_Shown_Page_To_Back_Page();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    seg = Map_VGA_File_Pages();
    ((void (far *)(void far *, void far *, long))Far_Copy)(
        (void _seg *)seg + (void near *)0, (void _seg *)screen_space + (void near *)0, 0x8000L);
    ((void (far *)(void far *, void far *, long))Far_Copy)(
        (void _seg *)(seg + 0x800) + (void near *)0,
        (void _seg *)(screen_space + 0x800) + (void near *)0, 0x8000L);
    savedE8A2 = control_count;
    control_count = 0;
    save = Allocate_First_Space_Block(screen_space, 0xfc);
    Far_Copy((void _seg *)save + (void near *)0, (void _seg *)0 + (void near *)near_buffer, 0xfa0);
    pic = Allocate_Next_Space_Block(screen_space, 0xfa);
    Near_Allocate_Mark();
    help_record = Near_Allocate_First(0x418);
    count = 0;
    next = 1;
    maxW = 0;
    maxH = 0;
    for (e = entry; next != 0; count++) {
        Load_LBX_Records_To_Buffer("HELP", 2, (char *)help_record, e, 1, 0x418);
        next = help_record->next_record;
        if (next == -1) e++;
        else e = next;
        if (help_record->picture_lbx[0] != 0) {
            pics[count] = Append_LBX_Entry_To_Space(help_record->picture_lbx, help_record->picture_entry, screen_space);
            Reset_Picture_Frame(pics[count]);
            Draw_Picture_To_Bitmap(pics[count], pic);
            Get_Bitmap_Solid_Bounds(pic, &ox, &picDy, &w, &h);
            if (w > maxW) maxW = w;
            if (h > maxH) maxH = h;
        } else {
            pics[count] = 0;
        }
    }
    if (maxW != 0) maxW += 6;
    fontH = 9;
    if (maxH > fontH) {
        textDy = (maxH - fontH) / 2;
        picDy = 0;
        lineH = maxH + 2;
    } else {
        picDy = (fontH - maxH) / 2;
        textDy = 0;
        lineH = fontH + 2;
    }
    textX = maxW;
    pic1 = Append_LBX_Entry_To_Space("help", 0, screen_space);
    pic2 = Append_LBX_Entry_To_Space("help", 1, screen_space);
    y = 2;
    e = entry;
    for (i = 0; i < count; i++) {
        Set_Font_Colors(1, help_text_colors);
        Load_LBX_Records_To_Buffer("help", 2, (char *)help_record, e, 1, 0x418);
        if (help_record->text[0] == 0) y += lineH + 4;
        else y += lineH + Get_Wrapped_Text_Height(0xb4, help_record->text) + 6;
        next = help_record->next_record;
        if (next == -1) e++;
        else e = next;
    }
    y -= 5;
    height = y;
    padT = 0x18;
    padB = 0x18;
    x = 0x32;
    top = 100 - (height + padT + padB) / 2;
    bottom = top + padT + height - 1;
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, 0x13f, bottom);
    Draw_Clipped_Picture(x, top, pic1);
    Reset_Window();
    Draw_Clipped_Picture(x, top + padT + height, pic2);
    Reset_Window();
    y = top + padT + 2;
    e = entry;
    for (i = 0; i < count; i++) {
        cur = e;
        Load_LBX_Records_To_Buffer("help", 2, (char *)help_record, e, 1, 0x418);
        next = help_record->next_record;
        if (next == -1) e++;
        else e = next;
        if (pics[i] != 0) {
            pics[i] = Append_LBX_Entry_To_Space(help_record->picture_lbx, help_record->picture_entry, screen_space);
            Reset_Picture_Frame(pics[i]);
            Draw_Picture_To_Bitmap(pics[i], pic);
            Get_Bitmap_Solid_Bounds(pic, &ox, &oy, &w, &h);
            if (cur < 0xfa) Set_Bitmap_Remap_Flag(pic);
            Draw_Bitmap(x + (maxW - w - 6) / 2 + 20 - ox, y + picDy - oy, pic);
        }
        Set_Font_Colors(4, help_title_colors);
        Draw_String(textX + x + 0x12, y + textDy, (char *)help_record);
        Set_Font_Colors(1, help_text_colors);
        y += lineH;
        Draw_Wrapped_Text(x + 0x14, y, 0xb4, help_record->text, 0);
        if (help_record->text[0] == 0) y += 4;
        else y += Get_Wrapped_Text_Height(0xb4, help_record->text) + 6;
    }
    y -= 5;
    Draw_Controls_And_Flip();
    Copy_Shown_Page_To_Back_Page();
    Save_Redraw_Routine();
    Set_Redraw_Routine(Help_Redraw_Nothing, 1);
    Wait_For_Input();
    Restore_Redraw_Routine();
    Far_Copy((void _seg *)0 + (void near *)near_buffer, (void _seg *)save + (void near *)0, 0xfa0);
    Near_Allocate_Undo();
    seg = Map_VGA_File_Pages();
    ((void (far *)(void far *, void far *, long))Far_Copy)(
        (void _seg *)screen_space + (void near *)0, (void _seg *)seg + (void near *)0, 0x8000L);
    ((void (far *)(void far *, void far *, long))Far_Copy)(
        (void _seg *)(screen_space + 0x800) + (void near *)0,
        (void _seg *)(seg + 0x800) + (void near *)0, 0x8000L);
    control_count = savedE8A2;
}

/* The redraw routine FUN_EB900 sets while it waits on the help box: draws nothing, since
   the box was drawn once before the wait and stays on the screen. */
void far Help_Redraw_Nothing(void)
{
}

/* Maps pages 1 to 4 of the VGAFILEH EMS handle into the page frame and returns the frame's segment:
   the 64K where FUN_EB900, Save_Screen_Space_To_EMM and Restore_Screen_Space_From_EMM save and restore screen_space. */
int far Map_VGA_File_Pages(void)
{
    EMM_Map_Four_Pages_Multiple(1, vga_file_handle);
    return emm_page_frame;
}


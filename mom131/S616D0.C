/*
   FUN_616D0 displays the selected record's panel until the escape key is pressed.
   FUN_6179D draws the selected record's panel, advances its icon and displays it at computed coordinates.
   FUN_617FC draws a item_list record's panel: its image and icon (FUN_61AD4), its name, then up to five
     name/value text rows from List_Item_Popup_Powers, spaced closer when there are five.
   FUN_619C5 initializes and displays the selected record's panel until the escape key is pressed.
   FUN_61A99 draws the selected record's panel at (50, 50) and advances its icon.
   FUN_61AD4 draws a unit image and an icon selected from its flags.
   Advance_Item_Glow advances the item picture's glow one frame every second call, wrapping after frame seven.
 */
#include "MOM.H"
int item_glow_step;	/* 0-7, column of realm_glow_colors */
int item_glow_delay;	/* 0-1; the glow step advances when it wraps to 0 */
int item_popup_y;
int item_popup_x;
int item_popup_item;	/* item_list index */
int item_popup_picture;	/* picture buffer the popup is drawn into */
void far FUN_616D0(int p1, int p2, int p3)
{
    int input, key;
    int done;
    item_popup_item = p1;
    item_popup_x = p2;
    item_popup_y = p3;
    Set_Redraw_Routine(FUN_6179D, 1);
    Save_Back_Page_To_Page_3();
    item_popup_picture = Allocate_Next_Space_Block(screen_space, 0x4B0);
    hero_items_picture_buf = Allocate_Next_Space_Block(screen_space, 0x32);
    Reset_Picture_Grow();
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        key = Add_Click_Area(0, 0, 0x13F, 0xC7, "\033", -1);
        input = FUN_1FC38();
        if (input == key) {
            FUN_071FF();
            done = -1;
        }
        if (!done) {
            FUN_6179D();
            FUN_06DC3();
            Wait_Ticks_After_Mark(1);
        }
    }
    Disable_Redraw_Routine();
    Clear_Controls();
}

void far FUN_6179D(void)
{
    int x, y;
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_3();
    FUN_617FC(item_popup_item, item_popup_picture, hero_items_picture_buf);
    Advance_Item_Glow();
    Step_Picture_Grow(item_popup_x, item_popup_y, item_popup_picture, 5, &x, &y);
    Draw_Bitmap(x, y, item_popup_picture);
}

void far FUN_617FC(int p1, int p2, int p3)
{
    int width;
    int count;
    int step;
    int y0;
    char colors[4];
    char names[5][20];
    char values[5][40];
    int i;

    Draw_Picture_To_Bitmap(item_popup_background_picture, p2);
    FUN_61AD4(p1, p3);
    Draw_Bitmap_To_Bitmap(9, 6, p2, p3);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Text_Background_Color(0x2E);
    Set_Font_Space_Width(1);
    Set_Text_Shadow_Color(0x2F);
    Draw_Far_String_To_Bitmap(0x1F, 0xC, &item_list[p1], p2);
    List_Item_Popup_Powers(p1, names, values, &count);
    Draw_Picture_To_Bitmap(row_marker_picture, p3);
    colors[0] = 0x2E;
    colors[1] = 0xB1;
    if (count == 5) {
        Set_Font_Colors(1, colors);
        Set_Font_Style_Shadow_Down(1, 0xF, 0, 0);
        step = 8;
        y0 = 0x22;
    } else {
        Set_Font_Colors(2, colors);
        Set_Font_Style_Shadow_Down(2, 0xF, 0, 0);
        step = 0xB;
        y0 = 0x21;
    }
    Set_Font_Space_Width(1);
    Set_Text_Shadow_Color(0x2F);
    for (i = 0; i < count; i++) {
        Draw_Bitmap_To_Bitmap(0xB, i * step + 0x22, p2, p3);
        Draw_String_To_Bitmap(0x14, y0 + i * step, names[i], p2);
        width = Get_String_Width(names[i]);
        Draw_String_To_Bitmap(width + 0x15, y0 + i * step, values[i], p2);
    }
}

void far FUN_619C5(void)
{
    int input, key;
    int done;
    Save_Back_Page_To_Page_2();
    Load_Picture_Base_Palette(hero_items_background_picture);
    Build_Shade_Remap_Table();
    item_popup_picture = Allocate_First_Space_Block(screen_space, 0x4B0);
    hero_items_picture_buf = Allocate_Next_Space_Block(screen_space, 0x3C);
    Set_Redraw_Routine(FUN_61A99, 1);
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        key = Add_Click_Area(0, 0, 0x13F, 0xC7, "\033", -1);
        input = FUN_1FC38();
        if (input == key)
            done = -1;
        if (!done) {
            FUN_61A99();
            FUN_06DC3();
            Wait_Ticks_After_Mark(1);
        }
    }
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
}

void far FUN_61A99(void)
{
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    FUN_617FC(pending_item, item_popup_picture, hero_items_picture_buf);
    Draw_Bitmap(0x32, 0x32, item_popup_picture);
    Advance_Item_Glow();
}

void far FUN_61AD4(int p1, int p2)
{
    unsigned long flags;
    int category;
    Draw_Picture_To_Bitmap(((int *)0x913E)[item_list[p1].picture], work_picture_buf);
    Create_Blank_Bitmap(19, 19, p2);
    Draw_Bitmap_To_Bitmap(2, 2, p2, work_picture_buf);
    flags = item_list[p1].powers;
    category = -1;
    if (flags != 0) {
    if (flags & 0x4000UL) category = 4;
    else if (flags & 0x800000UL) category = 4;
    else if (flags & 0x800UL) category = 0;
    else if (flags & 0x400000UL) category = 2;
    else if (flags & 0x4000000UL) category = 2;
    else if (flags & 0x40UL) category = 3;
    else if (flags & 0x8000UL) category = 4;
    else if (flags & 0x20UL) category = 1;
    else if (flags & 0x10000000UL) category = 2;
    else if (flags & 0x80000000UL) category = 2;
    else if (flags & 1UL) category = 0;
    else if (flags & 4UL) category = 0;
    else if (flags & 0x10UL) category = 0;
    else if (flags & 0x1000000UL) category = 1;
    else if (flags & 0x400UL) category = 3;
    else if (flags & 0x80000UL) category = 4;
    else if (flags & 0x40000000UL) category = 2;
    else if (flags & 0x20000000UL) category = 3;
    else if (flags & 0x20000UL) category = 4;
    else if (flags & 0x80UL) category = 3;
    else if (flags & 2UL) category = 4;
    else if (flags & 0x8000000UL) category = 3;
    else if (flags & 0x200000UL) category = 2;
    else if (flags & 0x10000UL) category = 1;
    else if (flags & 0x100000UL) category = 0;
    else if (flags & 8UL) category = 1;
    else if (flags & 0x200UL) category = 3;
    else if (flags & 0x1000UL) category = 3;
    else if (flags & 0x40000UL) category = 4;
    else if (flags & 8UL) category = 1;
    else if (flags & 0x2000000UL) category = 2;
    else if (flags & 0x2000UL) category = 2;
    else if (flags & 0x100UL) category = 3;
    }
    if (category != -1) {
        Outline_Bitmap(p2, 255);
        Replace_Bitmap_Color_Scattered(p2, 255, realm_glow_colors[category][item_glow_step]);
    }
}

/* Advances the item picture's glow, item_glow_step, one frame every second call. */
void far Advance_Item_Glow(void)
{
    /* wraps by compare and reset, not ITEMMAKE's % 2 and % 8: the bytes need it */
    item_glow_delay = item_glow_delay + 1;
    if (item_glow_delay > 1)
        item_glow_delay = 0;
    if (item_glow_delay < 1) {
        item_glow_step = item_glow_step + 1;
        if (item_glow_step > 7)
            item_glow_step = 0;
    }
}


/*
   The item popup: an item's picture glowing in its realm's colors, its name and its powers.
 */
#include "GLOBALS.H"
int item_glow_step;  /* 0-7, column of realm_glow_colors */
int item_glow_delay;  /* 0-1; the glow step advances when it wraps to 0 */
int item_popup_y;
int item_popup_x;
int item_popup_item;  /* item_list index */
int item_popup_picture;  /* picture buffer the popup is drawn into */

/* Shows the popup of item (an item_list index), growing out of the clicked item at (x, y), until a
   click anywhere or Esc closes it; from the hero items screen and the unit view. */
void far Show_Item_Popup(int item, int x, int y)
{
    int input, close_area;
    int done;

    item_popup_item = item;
    item_popup_x = x;
    item_popup_y = y;
    Set_Redraw_Routine(Draw_Growing_Item_Popup, 1);
    Save_Back_Page_To_Page_3();
    item_popup_picture = Allocate_Next_Space_Block(screen_space, 0x4B0);
    hero_items_picture_buf = Allocate_Next_Space_Block(screen_space, 0x32);
    Reset_Bitmap_Growth();
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        close_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == close_area) {
            Play_Click_Sound();
            done = -1;
        }
        if (!done) {
            Draw_Growing_Item_Popup();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Disable_Redraw_Routine();
    Clear_Controls();
}

/* Redraw routine of Show_Item_Popup: draws item_popup_item's popup, advances its glow and draws it at the
   next step of its growth out of (item_popup_x, item_popup_y). */
void far Draw_Growing_Item_Popup(void)
{
    int draw_x, draw_y;

    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_3();
    Draw_Item_Popup(item_popup_item, item_popup_picture, hero_items_picture_buf);
    Advance_Item_Glow();
    Step_Bitmap_Growth(item_popup_x, item_popup_y, item_popup_picture, 5, &draw_x, &draw_y);
    Draw_Bitmap(draw_x, draw_y, item_popup_picture);
}

/* Draws item_list item item's popup into popup_bitmap: its glowing picture (Draw_Glowing_Item, drawn in
   icon_bitmap), its name and up to five powers from List_Item_Popup_Powers, set closer when five. */
void far Draw_Item_Popup(int item, unsigned popup_bitmap, unsigned icon_bitmap)
{
    int name_width;
    int num_powers;
    int row_height;
    int text_y;
    char colors[4];
    char names[5][20];
    char descriptions[5][40];
    int i;

    Draw_Picture_To_Bitmap(item_popup_background_picture, popup_bitmap);
    Draw_Glowing_Item(item, icon_bitmap);
    Draw_Bitmap_To_Bitmap(9, 6, popup_bitmap, icon_bitmap);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Text_Background_Color(0x2E);
    Set_Font_Space_Width(1);
    Set_Text_Shadow_Color(0x2F);
    Draw_Far_String_To_Bitmap(31, 12, item_list[item].name, popup_bitmap);  /* its name begins the record */
    List_Item_Popup_Powers(item, names, descriptions, &num_powers);
    /* icon_bitmap now holds the marker drawn before each power */
    Draw_Picture_To_Bitmap(row_marker_picture, icon_bitmap);
    colors[0] = 0x2E;
    colors[1] = 0xB1;
    if (num_powers == MAX_POPUP_POWERS) {
        Set_Font_Colors(1, colors);
        Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
        row_height = 8;
        text_y = 34;
    } else {
        Set_Font_Colors(2, colors);
        Set_Font_Style_Shadow_Down(2, COLOR_SET_CUSTOM, 0, 0);
        row_height = 11;
        text_y = 33;
    }
    Set_Font_Space_Width(1);
    Set_Text_Shadow_Color(0x2F);
    for (i = 0; i < num_powers; i++) {
        Draw_Bitmap_To_Bitmap(11, i * row_height + 34, popup_bitmap, icon_bitmap);
        Draw_String_To_Bitmap(20, text_y + i * row_height, names[i], popup_bitmap);
        name_width = Get_String_Width(names[i]);
        Draw_String_To_Bitmap(name_width + 21, text_y + i * row_height, descriptions[i], popup_bitmap);
    }
}

/* Shows the popup of pending_item, the new item (treasure, gift, purchase or newly made) about to be
   placed on the hero items screen, at (50, 50) until a click anywhere or Esc closes it; then hides
   the mouse pointer (standard_mouse_regions[1]), as while an item is held. */
void far Show_Pending_Item_Popup(void)
{
    int input, close_area;
    int done;

    Save_Back_Page_To_Page_2();
    Load_Picture_Base_Palette(hero_items_background_picture);
    Build_Shade_Remap_Table();
    item_popup_picture = Allocate_First_Space_Block(screen_space, 0x4B0);
    hero_items_picture_buf = Allocate_Next_Space_Block(screen_space, 0x3C);
    Set_Redraw_Routine(Draw_Pending_Item_Popup, 1);
    Set_Mouse_Regions(1, standard_mouse_regions);
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        close_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        input = Get_Input();
        if (input == close_area)
            done = -1;
        if (!done) {
            Draw_Pending_Item_Popup();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Set_Mouse_Regions(1, &standard_mouse_regions[1]);
}

/* Redraw routine of Show_Pending_Item_Popup: draws the popup of pending_item, the found item waiting to be
   placed, at (50, 50) and advances its glow. */
void far Draw_Pending_Item_Popup(void)
{
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    Draw_Item_Popup(pending_item, item_popup_picture, hero_items_picture_buf);
    Draw_Bitmap(50, 50, item_popup_picture);
    Advance_Item_Glow();
}

/* Draws item_list item item's picture into the 19x19 bitmap and, if it has an item power, outlines
   it in the glow of the realm of the first power found (realm_glow_colors, frame item_glow_step). */
void far Draw_Glowing_Item(int item, unsigned bitmap)
{
    unsigned long powers;
    int realm;   /* a GLOW_ constant */

    Draw_Picture_To_Bitmap(item_pictures[item_list[item].picture], work_picture_buf);
    Create_Blank_Bitmap(19, 19, bitmap);
    Draw_Bitmap_To_Bitmap(2, 2, bitmap, work_picture_buf);
    powers = item_list[item].powers;
    realm = GLOW_NONE;
    if (powers != 0) {
        if (powers & POWER_HASTE) realm = GLOW_SORCERY;
        else if (powers & POWER_PHANTASMAL) realm = GLOW_SORCERY;
        else if (powers & POWER_CHAOS) realm = GLOW_CHAOS;
        else if (powers & POWER_TRUE_SIGHT) realm = GLOW_LIFE;
        else if (powers & POWER_LIONHEART) realm = GLOW_LIFE;
        else if (powers & POWER_REGENERATION) realm = GLOW_NATURE;
        else if (powers & POWER_INVISIBILITY) realm = GLOW_SORCERY;
        else if (powers & POWER_WRAITH_FORM) realm = GLOW_DEATH;
        else if (powers & POWER_PLANAR_TRAVEL) realm = GLOW_LIFE;
        else if (powers & POWER_INVULNERABILITY) realm = GLOW_LIFE;
        else if (powers & POWER_VAMPIRIC) realm = GLOW_CHAOS;
        else if (powers & POWER_LIGHTNING) realm = GLOW_CHAOS;
        else if (powers & POWER_DESTRUCTION) realm = GLOW_CHAOS;
        else if (powers & POWER_POWER_DRAIN) realm = GLOW_DEATH;
        else if (powers & POWER_ELEMENTAL_ARMOR) realm = GLOW_NATURE;
        else if (powers & POWER_MAGIC_IMMUNITY) realm = GLOW_SORCERY;
        else if (powers & POWER_RIGHTEOUSNESS) realm = GLOW_LIFE;
        else if (powers & POWER_MERGING) realm = GLOW_NATURE;
        else if (powers & POWER_FLIGHT) realm = GLOW_SORCERY;
        else if (powers & POWER_PATH_FINDING) realm = GLOW_NATURE;
        else if (powers & POWER_GUARDIAN_WIND) realm = GLOW_SORCERY;
        else if (powers & POWER_GIANT_STRENGTH) realm = GLOW_NATURE;
        else if (powers & POWER_HOLY_AVENGER) realm = GLOW_LIFE;
        else if (powers & POWER_DEATH) realm = GLOW_DEATH;
        else if (powers & POWER_FLAMING) realm = GLOW_CHAOS;
        else if (powers & POWER_CLOAK_OF_FEAR) realm = GLOW_DEATH;
        else if (powers & POWER_RESIST_ELEMENTS) realm = GLOW_NATURE;
        else if (powers & POWER_STONING) realm = GLOW_NATURE;
        else if (powers & POWER_RESIST_MAGIC) realm = GLOW_SORCERY;
        else if (powers & POWER_CLOAK_OF_FEAR) realm = GLOW_DEATH;  /* Cloak of Fear again */
        else if (powers & POWER_BLESS) realm = GLOW_LIFE;
        else if (powers & POWER_ENDURANCE) realm = GLOW_LIFE;
        else if (powers & POWER_WATER_WALKING) realm = GLOW_NATURE;
    }
    if (realm != GLOW_NONE) {
        Outline_Bitmap(bitmap, 255);
        Replace_Bitmap_Color_Scattered(bitmap, 0xFF, realm_glow_colors[realm][item_glow_step]);
    }
}

/* Advances the item picture's glow, item_glow_step, one frame every second call. */
void far Advance_Item_Glow(void)
{
    /* wraps by compare and reset, where ITEMMAKE takes % 2 and % 8 */
    item_glow_delay = item_glow_delay + 1;
    if (item_glow_delay > 1)
        item_glow_delay = 0;
    if (item_glow_delay < 1) {
        item_glow_step = item_glow_step + 1;
        if (item_glow_step > 7)
            item_glow_step = 0;
    }
}

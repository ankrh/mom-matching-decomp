/*
 * Boxes shown over a screen: the Yes/No confirmation, warnings, notices and list boxes to pick from;
 * the Expanding Help zoom that opens a window with a beam; and the setting aside of screen_space while
 * a box uses it.
 */
#include "GLOBALS.H"
int zoom_draw_beam; /* nonzero: draw the beam between zoom_start_left..zoom_start_bottom and each zoom step */
int zoom_start_bottom;
int zoom_start_right;
int zoom_start_top;
int zoom_start_left;
int zoom_end_bottom;
int zoom_end_right;
int zoom_end_top;
int zoom_end_left;
int list_box_row_controls[10];
char *list_box_title;
char **list_box_items;
int list_box_rows;
int list_box_first_item; /* index of the item in the top row */
int list_box_highlighted_row; /* row, from 0 */
char unused_CABE[2];
int list_box_bottom;
int list_box_right;
int list_box_top;
int list_box_left;
int list_box_scrolling; /* 1: with a scroll bar and up and down arrows, 0: without */
int list_box_num_items;
int confirm_left_button;
int confirm_right_button;
int confirm_box_bottom_picture;
int confirm_box_picture;
int notice_picture2_x;
int notice_picture2_y;
int notice_picture1_y;
int notice_picture1_x;
int notice_alt_side; /* 0: side picture from notice_side_pictures, else from notice_alt_side_pictures */
int notice_picture2;
int notice_picture1;
int notice_style; /* NOTICE_ constants */
char unused_CAE4[2];
int notice_alt_side_pictures[4];
int notice_side_pictures[4];
int notice_box_pictures[4];
int notice_color_cycle; /* NOTICE_CYCLE_ constants */
int notice_color_cycle_step;
int warning_alt_bottom_picture;
int warning_alt_box_picture;
int warning_bottom_picture;
int warning_box_picture;
int list_box_down_arrow_picture;
int list_box_up_arrow_picture;
int list_box_scroll_bottom_picture;
int list_box_scroll_top_picture;
int list_box_down_button;
int list_box_up_button;
int list_box_row_right_pictures[9];
int list_box_last_row_right_picture;
int list_box_row_pictures[9];
int list_box_last_row_picture;
int list_box_scroll_bar_picture;
int list_box_bottom_right_picture;
int list_box_right_picture;
int list_box_bottom_picture;
int list_box_top_picture;
int list_box_bottom_left_picture;
int list_box_left_picture;
int notice_realm; /* index into notice_realm_pictures of the realm the human wizard has most spellbooks of */
char *message_box_text;
int message_box_y;
int message_box_x;
int warning_alt_style; /* 1: warning_alt_box_picture, warning_alt_bottom_picture and
                          warning_alt_shadow_colors colors, 0: warning_box_picture, warning_bottom_picture,
                          warning_shadow_colors */
int saved_map_y; /* used by MAPDRAW.C, in WIZARDS.EXE only */
char message_shadow_colors[5] = {0x11, 0x11, 0x11, 0x11, 0x11};
char message_text_colors[5] = {0x06, 0x09, 0x0B, 0x0D, 0x0F};
char list_box_title_colors[5] = {0x14, 0xB2, 0xB3, 0xB4, 0xB4};
char list_box_title_shadow_colors[5] = {0x66, 0xFB, 0xFB, 0xFB, 0xFB};
char warning_shadow_colors[5] = {0xE4, 0xE4, 0xE4, 0xE4, 0xE4};
char warning_alt_shadow_colors[5] = {0x2D, 0x2D, 0x2D, 0x2D, 0x2D};
int confirm_box_x_offset = 0;
int confirm_box_y_offset = 0;
int notice_draw_mode = NOTICE_WAITS;
/* by notice_style */
char notice_shadow_colors[4][5] = {
    {0xF0, 0xF0, 0xF0, 0xF0, 0xF0},
    {0xF0, 0xF0, 0xF0, 0xF0, 0xF0},
    {0xF0, 0xF0, 0xF0, 0xF0, 0xF0},
    {0x14, 0x14, 0x14, 0x14, 0x14}
};
/* by notice_style */
char notice_text_colors[4][5] = {
    {0x19, 0xB2, 0xB3, 0xB4, 0xB4},
    {0x19, 0xB2, 0xB3, 0xB4, 0xB4},
    {0x19, 0xB2, 0xB3, 0xB4, 0xB4},
    {0x19, 0xB2, 0xB3, 0xB4, 0xB4}
};
int notice_realm_picture_x[5] = {-2, 0, -22, 8, 2}; /* by notice_realm, pixels from the box's left */
int notice_realm_picture_y[5] = {2, -20, -4, -12, -3}; /* by notice_realm, pixels from the box's top */
int notice_realm_text_x[5] = {70, 73, 62, 68, 70}; /* by notice_realm, pixels from the box's left */
int bitmap_growth_step = 1; /* the next step, from 1, of Step_Bitmap_Growth's growth */

/*
 * Asks the player the given question in the Yes/No confirmation box until Yes (returns 1) or No
 * (returns 0) is picked; a click elsewhere on the screen does nothing.
 */
int far Show_Confirm_Box(char *question)
{
    int box_height;
    int picked;
    int yes_button;
    int no_button;
    int unused_anywhere;    /* set and never read: takes Esc and clicks outside the box */
    int unused_box_area;    /* set and never read: takes clicks on the box */
    int answer;
    register int text_height;
    register int done;

    Save_Text_Background_Colors();
    Set_Font_Colors(0, message_text_colors);
    Save_Screen_Space_To_EMM();
    confirm_box_picture = Load_LBX_Entry_Into_Space("RESOURCE", 0, screen_space);
    confirm_box_bottom_picture = Append_LBX_Entry_To_Space("RESOURCE", 1, screen_space);
    confirm_right_button = Append_LBX_Entry_To_Space("RESOURCE", 3, screen_space);
    confirm_left_button = Append_LBX_Entry_To_Space("RESOURCE", 4, screen_space);
    Copy_Shown_Page_To_Back_Page();
    message_box_text = question;
    Set_Font(4, 4, COLOR_SET_CUSTOM);
    text_height = Get_Wrapped_Text_Height(166, question);
    box_height = text_height + 34;
    message_box_x = confirm_box_x_offset + 68;
    message_box_y = (SCREEN_HEIGHT - box_height) / 2 + confirm_box_y_offset;
    Clear_Controls();
    yes_button = Add_Button(message_box_x + 101, message_box_y + text_height + 15, "", confirm_right_button, "Y", -1);
    no_button = Add_Button(message_box_x + 18, message_box_y + text_height + 15, "", confirm_left_button, "N", -1);
    unused_box_area = Add_Click_Area(message_box_x, message_box_y, message_box_x + 185, message_box_y + 63, "", -1);
    unused_anywhere = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
    Set_Redraw_Routine(Draw_Confirm_Box, 1);
    done = 0;
    while (!done) {
        picked = abs(Get_Input());
        /* abs() lets a right-click on a button (-its control) count as a click on it. */
        /* BUG: playing without a mouse, Esc in a Yes/No confirmation box answers Yes instead of No
           ("Do you wish to flee?" flees the battle, for one). abs() turns the -1 Get_Input gives
           for Esc into 1, yes_button (the first control added), so the test for -1 is never true.
           Fixed in WIZARDS.EXE in CP 1.60. */
        if (picked == -1 || picked == no_button) {
            done = 1;
            answer = 0;
        }
        if (picked == yes_button) {
            done = 1;
            answer = 1;
        }
        Draw_Confirm_Box();
        Show_Back_Page();
    }
    Disable_Redraw_Routine();
    Clear_Controls();
    Restore_Text_Background_Colors();
    Reset_Window();
    Restore_Screen_Space_From_EMM();
    return answer;
}

/*
 * Draws Show_Confirm_Box's Yes/No confirmation box on the back page: its frame cut to the height of
 * message_box_text, its bottom with the buttons' places, and the text in shadow and face colors.
 */
void far Draw_Confirm_Box(void)
{
    int text_height;

    Set_Font(4, 4, COLOR_SET_CUSTOM);
    text_height = Get_Wrapped_Text_Height(166, message_box_text);
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, SCREEN_WIDTH - 1, message_box_y + text_height + 12);
    Draw_Clipped_Picture(message_box_x, message_box_y, confirm_box_picture);
    Reset_Window();
    Draw_Picture(message_box_x, message_box_y + text_height + 10, confirm_box_bottom_picture);
    Set_Font_Colors(4, message_shadow_colors);
    Set_Font(4, COLOR_SET_CUSTOM, COLOR_SET_CUSTOM);
    Draw_Wrapped_Text(message_box_x + 10, message_box_y + 10, 166, message_box_text, ALIGN_LEFT);
    Draw_Wrapped_Text(message_box_x + 9, message_box_y + 10, 166, message_box_text, ALIGN_LEFT);
    Set_Text_Background_Color(0x12);
    Set_Font_Colors(4, message_text_colors);
    Set_Font(4, 4, COLOR_SET_CUSTOM);
    Draw_Wrapped_Text(message_box_x + 9, message_box_y + 9, 166, message_box_text, ALIGN_LEFT);
}

/* Shows the message in the warning box of the alternate style until a key or click. */
void far Show_Alt_Warning(char *msg)
{
    warning_alt_style = 1;
    Show_Warning_Box(msg);
}

/* Shows the message in the plain warning box until a key or click. */
void far Show_Warning(char *msg)
{
    warning_alt_style = 0;
    Show_Warning_Box(msg);
}

/*
 * Shows the message in the warning box of the style warning_alt_style sets (Draw_Warning_Box), centered
 * on screen, with the warning sound, until a key or click; the screen's pictures are saved and restored.
 */
void far Show_Warning_Box(char *msg)
{
    int text_height;
    int box_height;
    int unused_done;

    Save_Screen_Space_To_EMM();
    warning_box_picture = Load_LBX_Entry_Into_Space("RESOURCE", 38, screen_space);
    warning_bottom_picture = Append_LBX_Entry_To_Space("RESOURCE", 39, screen_space);
    warning_alt_box_picture = Append_LBX_Entry_To_Space("RESOURCE", 49, screen_space);
    warning_alt_bottom_picture = Append_LBX_Entry_To_Space("RESOURCE", 50, screen_space);
    Save_Redraw_Routine();
    Save_Text_Background_Colors();
    Set_Font_Colors(0, message_text_colors);
    Copy_Shown_Page_To_Back_Page();
    message_box_text = msg;
    Set_Font(4, 4, 4);
    text_height = Get_Wrapped_Text_Height(166, msg);
    box_height = text_height + 33;
    message_box_x = 68;
    message_box_y = (SCREEN_HEIGHT - box_height) / 2;
    Set_Redraw_Routine(Draw_Warning_Box, 1);
    unused_done = 0;
    Play_Warning_Sound();
    Wait_For_Input();
    Restore_Text_Background_Colors();
    Reset_Window();
    Restore_Redraw_Routine();
    Restore_Screen_Space_From_EMM();
}

/*
 * Draws Show_Warning_Box's warning box on the back page: its frame cut to the height of message_box_text,
 * the text in shadow and face colors and its bottom, in the alternate style if warning_alt_style is set.
 */
void far Draw_Warning_Box(void)
{
    int text_height;

    Set_Font(4, 4, 4);
    text_height = Get_Wrapped_Text_Height(166, message_box_text);
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, SCREEN_WIDTH - 1, message_box_y + text_height + 12);
    if (warning_alt_style == 0)
        Draw_Clipped_Picture(message_box_x, message_box_y, warning_box_picture);
    else
        Draw_Clipped_Picture(message_box_x, message_box_y, warning_alt_box_picture);
    Reset_Window();
    Set_Font_Colors(4, warning_alt_style == 0 ? warning_shadow_colors : warning_alt_shadow_colors);
    Set_Font(4, COLOR_SET_CUSTOM, COLOR_SET_CUSTOM);
    Draw_Wrapped_Text(message_box_x + 11, message_box_y + 11, 166, message_box_text, ALIGN_CENTER);
    Draw_Wrapped_Text(message_box_x + 10, message_box_y + 11, 166, message_box_text, ALIGN_CENTER);
    Set_Text_Background_Color(0xB8);
    Set_Font(4, 4, 4);
    Draw_Wrapped_Text(message_box_x + 10, message_box_y + 10, 166, message_box_text, ALIGN_CENTER);
    if (warning_alt_style == 0)
        Draw_Picture(message_box_x, message_box_y + text_height + 10, warning_bottom_picture);
    else
        Draw_Picture(message_box_x, message_box_y + text_height + 10, warning_alt_bottom_picture);
}

/*
 * Lets the player pick one of the items (ended by an empty string) in a list box of the given rows
 * and title, with up/down arrows if scrolling is 1; returns the item picked, or -1 for Esc or a
 * click outside the box.
 */
int far Show_List_Box(int rows, char **items, int scrolling, char *title)
{
    int done;
    int up_button;
    int down_button;
    int cancel_area;
    int choice;
    int unused_box_area;    /* set and never read: takes clicks on the box */
    register int i;
    register int picked;

    Save_Text_Background_Colors();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Save_Screen_Space_To_EMM();
    list_box_left_picture = Load_LBX_Entry_Into_Space("RESOURCE", 5, screen_space);
    list_box_bottom_left_picture = Append_LBX_Entry_To_Space("RESOURCE", 6, screen_space);
    list_box_top_picture = Append_LBX_Entry_To_Space("RESOURCE", 7, screen_space);
    list_box_bottom_picture = Append_LBX_Entry_To_Space("RESOURCE", 9, screen_space);
    list_box_right_picture = Append_LBX_Entry_To_Space("RESOURCE", 8, screen_space);
    list_box_bottom_right_picture = Append_LBX_Entry_To_Space("RESOURCE", 10, screen_space);
    list_box_scroll_bar_picture = Append_LBX_Entry_To_Space("RESOURCE", 11, screen_space);
    list_box_up_button = Append_LBX_Entry_To_Space("RESOURCE", 32, screen_space);
    list_box_down_button = Append_LBX_Entry_To_Space("RESOURCE", 33, screen_space);
    list_box_scroll_top_picture = Append_LBX_Entry_To_Space("RESOURCE", 34, screen_space);
    list_box_scroll_bottom_picture = Append_LBX_Entry_To_Space("RESOURCE", 35, screen_space);
    list_box_up_arrow_picture = Append_LBX_Entry_To_Space("RESOURCE", 36, screen_space);
    list_box_down_arrow_picture = Append_LBX_Entry_To_Space("RESOURCE", 37, screen_space);
    for (i = 0; i < 5; i++) {
        list_box_row_pictures[i] = Append_LBX_Entry_To_Space("RESOURCE", i + 12, screen_space);
        list_box_row_right_pictures[i] = Append_LBX_Entry_To_Space("RESOURCE", 22, screen_space);
    }
    /* rows 5 to 9 reuse the five row pictures; entry 9, one past each 9-entry table, is the
       list_box_last_row_picture (list_box_last_row_right_picture) that follows it, which
       Draw_List_Box draws the last row with */
    for (i = 5; i < 10; i++) {
        list_box_row_pictures[i] = list_box_row_pictures[i - 5];
        list_box_row_right_pictures[i] = list_box_row_right_pictures[i - 5];
    }
    list_box_scrolling = scrolling;
    list_box_rows = rows;
    list_box_items = items;
    list_box_title = title;
    list_box_first_item = 0;
    list_box_highlighted_row = 0;
    Center_List_Box(rows, list_box_items, title);
    Set_Redraw_Routine(Draw_List_Box, 1);
    done = 0;
    up_button = NO_CONTROL;
    down_button = NO_CONTROL;
    for (i = 0; i < 10; i++)
        list_box_row_controls[i] = NO_CONTROL;
    cancel_area = NO_CONTROL;
    while (!done) {
        picked = Get_Input();
        /* BUG: playing without a mouse, Esc does not close a list box. Get_Input gives -1 for Esc
           before it looks at cancel_area's Esc hotkey, and -1 is none of the controls tested here.
           Fixed in WIZARDS.EXE in CP 1.60. */
        if (picked == cancel_area) {
            done = 1;
            choice = -1;
        }
        for (i = 0; i < list_box_rows && i < list_box_num_items; i++) {
            if (list_box_row_controls[i] == picked) {
                done = 1;
                choice = i + list_box_first_item;
            }
        }
        if (picked == up_button)
            list_box_first_item--;
        if (picked == down_button)
            list_box_first_item++;
        Set_Draw_To_Back_Page();
        Draw_List_Box();
        Clear_Controls();
        up_button = NO_CONTROL;
        down_button = NO_CONTROL;
        for (i = 0; i < 10; i++)
            list_box_row_controls[i] = NO_CONTROL;
        for (i = 0; i < list_box_rows && i < list_box_num_items; i++) {
            if (list_box_scrolling == 1)
                list_box_row_controls[i] =
                    Add_Click_Area(list_box_left + Get_Bitmap_Width(list_box_left_picture)
                            + Get_Bitmap_Width(list_box_scroll_bar_picture),
                        list_box_top + Get_Bitmap_Height(list_box_top_picture)
                            + Get_Bitmap_Height(list_box_row_pictures[0]) * i,
                        list_box_right - Get_Bitmap_Width(list_box_right_picture),
                        list_box_top + Get_Bitmap_Height(list_box_top_picture)
                            + Get_Bitmap_Height(list_box_row_pictures[0]) * (i + 1) - 1,
                        "", -1);
            else
                list_box_row_controls[i] =
                    Add_Click_Area(list_box_left + Get_Bitmap_Width(list_box_left_picture),
                        list_box_top + Get_Bitmap_Height(list_box_top_picture)
                            + Get_Bitmap_Height(list_box_row_pictures[0]) * i,
                        list_box_right - Get_Bitmap_Width(list_box_right_picture),
                        list_box_top + Get_Bitmap_Height(list_box_top_picture)
                            + Get_Bitmap_Height(list_box_row_pictures[0]) * (i + 1) - 1,
                        "", -1);
        }
        if (list_box_scrolling == 1) {
            if (list_box_first_item > 0)
                up_button =
                    Add_Button(list_box_left + Get_Bitmap_Width(list_box_left_picture) + 4,
                        list_box_top + Get_Bitmap_Height(list_box_top_picture) + 3, "", list_box_up_button, "", -1);
            if (list_box_first_item + rows < list_box_num_items)
                down_button =
                    Add_Button(list_box_left + Get_Bitmap_Width(list_box_left_picture) + 4,
                        list_box_bottom - Get_Bitmap_Height(list_box_bottom_picture) - 2
                            - Get_Bitmap_Height(list_box_down_button),
                        "", list_box_down_button, "", -1);
        }
        unused_box_area = Add_Click_Area(list_box_left, list_box_top, list_box_right, list_box_bottom, "", -1);
        cancel_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        Show_Back_Page();
    }
    Disable_Redraw_Routine();
    Restore_Text_Background_Colors();
    Restore_Screen_Space_From_EMM();
    return choice;
}

/*
 * Draws Show_List_Box's list box over the saved screen: its frame, list_box_rows rows (with a scroll
 * bar if list_box_scrolling), the title, and the items from list_box_first_item on, the hovered row lit.
 */
void far Draw_List_Box(void)
{
    int i;
    int hovered;

    /* The row click areas are the first controls, so control 1 is row 0. */
    hovered = Get_Hovered_Control();
    if (hovered > list_box_num_items || hovered > list_box_rows)
        hovered = 0;
    if (hovered > 0)
        list_box_highlighted_row = hovered - 1;
    Restore_Back_Page_From_Page_2();
    Set_Window(list_box_left, list_box_top, list_box_right, list_box_bottom);
    Draw_Clipped_Picture(list_box_left, list_box_top, list_box_left_picture);
    Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture), list_box_top, list_box_top_picture);
    Set_Window(list_box_left, list_box_top, list_box_right - 5, list_box_bottom);
    /* the rows' backgrounds: the left part and the right edge of each row but the last, then the last row, whose
       pictures differ; with a scroll bar the rows begin to its right */
    if (list_box_scrolling == 0) {
        for (i = 0; i < list_box_rows - 1; i++) {
            if (i == list_box_highlighted_row) {
                Set_Picture_Frame(list_box_row_pictures[i], 1);
                Set_Picture_Frame(list_box_row_right_pictures[i], 1);
            } else {
                Set_Picture_Frame(list_box_row_pictures[i], 0);
                Set_Picture_Frame(list_box_row_right_pictures[i], 0);
            }
            Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture),
                list_box_top + Get_Bitmap_Height(list_box_top_picture)
                    + Get_Bitmap_Height(list_box_row_pictures[0]) * i,
                list_box_row_pictures[i]);
            Draw_Clipped_Picture(list_box_right - Get_Bitmap_Width(list_box_right_picture) + 1,
                list_box_top + Get_Bitmap_Height(list_box_top_picture)
                    + Get_Bitmap_Height(list_box_row_pictures[0]) * i,
                list_box_row_right_pictures[i]);
        }
        if (list_box_rows - 1 == list_box_highlighted_row) {
            Set_Picture_Frame(list_box_last_row_picture, 1);
            Set_Picture_Frame(list_box_last_row_right_picture, 1);
        } else {
            Set_Picture_Frame(list_box_last_row_picture, 0);
            Set_Picture_Frame(list_box_last_row_right_picture, 0);
        }
        Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture),
            list_box_top + Get_Bitmap_Height(list_box_top_picture)
                + Get_Bitmap_Height(list_box_row_pictures[0]) * (list_box_rows - 1),
            list_box_last_row_picture);
        Draw_Clipped_Picture(list_box_right - Get_Bitmap_Width(list_box_right_picture) + 1,
            list_box_top + Get_Bitmap_Height(list_box_top_picture)
                + Get_Bitmap_Height(list_box_row_pictures[0]) * (list_box_rows - 1),
            list_box_last_row_right_picture);
    } else {
        for (i = 0; i < list_box_rows - 1; i++) {
            if (i == list_box_highlighted_row) {
                Set_Picture_Frame(list_box_row_pictures[i], 1);
                Set_Picture_Frame(list_box_row_right_pictures[i], 1);
            } else {
                Set_Picture_Frame(list_box_row_pictures[i], 0);
                Set_Picture_Frame(list_box_row_right_pictures[i], 0);
            }
            Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture)
                    + Get_Bitmap_Width(list_box_scroll_bar_picture),
                list_box_top + Get_Bitmap_Height(list_box_top_picture)
                    + Get_Bitmap_Height(list_box_row_pictures[0]) * i,
                list_box_row_pictures[i]);
            Draw_Clipped_Picture(list_box_right - Get_Bitmap_Width(list_box_right_picture) + 1,
                list_box_top + Get_Bitmap_Height(list_box_top_picture)
                    + Get_Bitmap_Height(list_box_row_pictures[0]) * i,
                list_box_row_right_pictures[i]);
        }
        if (list_box_rows - 1 == list_box_highlighted_row) {
            Set_Picture_Frame(list_box_last_row_picture, 1);
            Set_Picture_Frame(list_box_last_row_right_picture, 1);
        } else {
            Set_Picture_Frame(list_box_last_row_picture, 0);
            Set_Picture_Frame(list_box_last_row_right_picture, 0);
        }
        Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture)
                + Get_Bitmap_Width(list_box_scroll_bar_picture),
            list_box_top + Get_Bitmap_Height(list_box_top_picture)
                + Get_Bitmap_Height(list_box_row_pictures[0]) * (list_box_rows - 1),
            list_box_last_row_picture);
        Draw_Clipped_Picture(list_box_right - Get_Bitmap_Width(list_box_right_picture) + 1,
            list_box_top + Get_Bitmap_Height(list_box_top_picture)
                + Get_Bitmap_Height(list_box_row_pictures[0]) * (list_box_rows - 1),
            list_box_last_row_right_picture);
        Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture),
            list_box_top + Get_Bitmap_Height(list_box_top_picture) + Get_Bitmap_Height(list_box_scroll_top_picture),
            list_box_scroll_bar_picture);
        Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture) + 4,
            list_box_top + Get_Bitmap_Height(list_box_top_picture) + 3, list_box_up_arrow_picture);
        Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture) + 4,
            list_box_bottom - Get_Bitmap_Height(list_box_bottom_picture) - 2
                - Get_Bitmap_Height(list_box_down_arrow_picture),
            list_box_down_arrow_picture);
        Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture),
            list_box_top + Get_Bitmap_Height(list_box_top_picture), list_box_scroll_top_picture);
        Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture),
            list_box_bottom - Get_Bitmap_Height(list_box_bottom_picture), list_box_scroll_bottom_picture);
    }
    Set_Window(list_box_left, list_box_top, list_box_right, list_box_bottom);
    Draw_Clipped_Picture(list_box_left + Get_Bitmap_Width(list_box_left_picture),
        list_box_bottom - Get_Bitmap_Height(list_box_bottom_picture) + 1, list_box_bottom_picture);
    Draw_Clipped_Picture(list_box_left, list_box_bottom - Get_Bitmap_Height(list_box_bottom_left_picture) +
        1, list_box_bottom_left_picture);
    Draw_Clipped_Picture(list_box_right - Get_Bitmap_Width(list_box_right_picture) + 1, list_box_top,
        list_box_right_picture);
    Draw_Clipped_Picture(list_box_right - Get_Bitmap_Width(list_box_bottom_right_picture) + 1,
        list_box_bottom - Get_Bitmap_Height(list_box_bottom_right_picture) + 1,
        list_box_bottom_right_picture);
    /* the title over its shadow */
    Set_Font_Colors(4, list_box_title_shadow_colors);
    Set_Text_Background_Color(0xFB);
    Draw_String_Centered((list_box_left + list_box_right) / 2 + 1, list_box_top + 5, list_box_title);
    Set_Font_Colors(4, list_box_title_colors);
    Set_Text_Background_Color(0x14);
    Draw_String_Centered((list_box_left + list_box_right) / 2, list_box_top + 4, list_box_title);
    Reset_Window();
    Set_Font_Style_Shadow_Down(4, 1);
    /* the items shown */
    for (i = 0; i < list_box_rows && i < list_box_num_items; i++) {
        if (i == list_box_highlighted_row) {
            Set_Text_Shadow_Color(0xB2);
            Set_Text_Background_Color(0xB6);
        } else {
            Set_Text_Shadow_Color(0xB6);
            Set_Text_Background_Color(0x35);
        }
        if (list_box_scrolling == 1)
            Draw_String(list_box_left + Get_Bitmap_Width(list_box_left_picture)
                    + Get_Bitmap_Width(list_box_scroll_bar_picture) + 4,
                list_box_top + Get_Bitmap_Height(list_box_top_picture)
                    + Get_Bitmap_Height(list_box_row_pictures[0]) * i + 2,
                list_box_items[i + list_box_first_item]);
        else
            Draw_String(list_box_left + Get_Bitmap_Width(list_box_left_picture) + 4,
                list_box_top + Get_Bitmap_Height(list_box_top_picture)
                    + Get_Bitmap_Height(list_box_row_pictures[0]) * i + 2,
                list_box_items[i + list_box_first_item]);
    }
}

/*
 * Counts a list box's items (into list_box_num_items; the list ends with an empty string) and
 * centers on screen a box sized to its widest item or title and the given rows (list_box_left..list_box_bottom).
 */
void far Center_List_Box(int rows, char **items, char *title)
{
    int width;
    int height;
    int title_width;
    int inner_width;
    int i;

    for (list_box_num_items = 0; *items[list_box_num_items] != 0; list_box_num_items++)
        ;
    Set_Font(4, 0);
    inner_width = 0;
    for (i = 0; i < list_box_num_items; i++) {
        if (Get_String_Width(items[i]) > inner_width)
            inner_width = Get_String_Width(items[i]);
    }
    if (list_box_scrolling != 0)
        inner_width += Get_Bitmap_Width(list_box_scroll_bar_picture);
    title_width = Get_String_Width(title);
    if (title_width > inner_width)
        inner_width = title_width;
    inner_width += 8;
    width = inner_width + Get_Bitmap_Width(list_box_left_picture) + Get_Bitmap_Width(list_box_right_picture);
    height = Get_Bitmap_Height(list_box_row_pictures[0]) * rows + Get_Bitmap_Height(list_box_top_picture) +
        Get_Bitmap_Height(list_box_bottom_picture);
    list_box_left = (SCREEN_WIDTH - width) / 2;
    list_box_top = (SCREEN_HEIGHT - height) / 2;
    list_box_right = list_box_left + width - 1;
    list_box_bottom = list_box_top + height - 1;
}

/*
 * Saves screen_space and loads into it a notice box's pictures of the given style (box, side, alternate
 * side) and the five realm pictures: from block 1500 on, or from its start if keep_picture, a picture
 * already in screen_space, lies beyond that block.
 */
void far Load_Notice_Pictures(int style, unsigned keep_picture)
{
    int i;

    Save_Screen_Space_To_EMM();
    /* sets the space's used blocks (header word 10), where the loads begin */
    Far_Poke_Word(screen_space, SPACE_HDR_USED, screen_space + 0x5DC < keep_picture ? 1 : 0x5DC);
    switch (style) {
    case NOTICE_BLUE:
        notice_box_pictures[NOTICE_BLUE] = Append_LBX_Entry_To_Space("RESOURCE", 46, screen_space);
        notice_side_pictures[NOTICE_BLUE] = Append_LBX_Entry_To_Space("RESOURCE", 47, screen_space);
        notice_alt_side_pictures[NOTICE_BLUE] = Append_LBX_Entry_To_Space("RESOURCE", 48, screen_space);
        break;
    case NOTICE_RED:
        notice_box_pictures[NOTICE_RED] = Append_LBX_Entry_To_Space("RESOURCE", 43, screen_space);
        notice_side_pictures[NOTICE_RED] = Append_LBX_Entry_To_Space("RESOURCE", 44, screen_space);
        notice_alt_side_pictures[NOTICE_RED] = Append_LBX_Entry_To_Space("RESOURCE", 45, screen_space);
        break;
    case NOTICE_GREEN:
        notice_box_pictures[NOTICE_GREEN] = Append_LBX_Entry_To_Space("RESOURCE", 40, screen_space);
        notice_side_pictures[NOTICE_GREEN] = Append_LBX_Entry_To_Space("RESOURCE", 41, screen_space);
        notice_alt_side_pictures[NOTICE_GREEN] = Append_LBX_Entry_To_Space("RESOURCE", 42, screen_space);
        break;
    case NOTICE_BROWN:
        notice_box_pictures[NOTICE_BROWN] = Append_LBX_Entry_To_Space("RESOURCE", 56, screen_space);
        notice_side_pictures[NOTICE_BROWN] = Append_LBX_Entry_To_Space("RESOURCE", 57, screen_space);
        notice_alt_side_pictures[NOTICE_BROWN] = Append_LBX_Entry_To_Space("RESOURCE", 58, screen_space);
        break;
    }
    for (i = 0; i < NUM_BOOK_REALMS; i++)
        notice_realm_pictures[i] = Append_LBX_Entry_To_Space("RESOURCE", i + 51, screen_space);
}

/*
 * Shows the message in a notice box of the given style (Draw_Notice_Box) centered on center_x at top, with
 * up to two pictures by its side, until a key or click; color_cycle (a NOTICE_CYCLE_ constant) cycles part of the
 * palette, darken 1 darkens the screen behind. NOTICE_GREEN shows the player's main realm's picture.
 */
void far Show_Notice(int center_x, int top, int style, char *msg, int alt_side, int picture1, int picture1_x,
                   int picture1_y, int picture2, int picture2_x, int picture2_y, int color_cycle, int darken)
{
    int text_width;
    int unused_done;

    Load_Notice_Pictures(style, picture1);
    /* the realm the player has most spell books of (a tie goes to the first of Life, Chaos, Death, Nature,
       Sorcery), as an index into notice_realm_pictures: Chaos, Death, Life, Nature, Sorcery */
    notice_realm = REALM_LIFE;
    if (wizard_records[PLAYER_HUMAN].spell_books[notice_realm] < wizard_records[PLAYER_HUMAN].spell_books[REALM_CHAOS])
        notice_realm = REALM_CHAOS;
    if (wizard_records[PLAYER_HUMAN].spell_books[notice_realm] < wizard_records[PLAYER_HUMAN].spell_books[REALM_DEATH])
        notice_realm = REALM_DEATH;
    if (wizard_records[PLAYER_HUMAN].spell_books[notice_realm] < wizard_records[PLAYER_HUMAN].spell_books[REALM_NATURE])
        notice_realm = REALM_NATURE;
    if (wizard_records[PLAYER_HUMAN].spell_books[notice_realm] <
        wizard_records[PLAYER_HUMAN].spell_books[REALM_SORCERY])
        notice_realm = REALM_SORCERY;
    switch (notice_realm) {
    case REALM_CHAOS:
        notice_realm = GLOW_CHAOS;
        break;
    case REALM_DEATH:
        notice_realm = GLOW_DEATH;
        break;
    case REALM_LIFE:
        notice_realm = GLOW_LIFE;
        break;
    case REALM_NATURE:
        notice_realm = GLOW_NATURE;
        break;
    case REALM_SORCERY:
        notice_realm = GLOW_SORCERY;
        break;
    }
    notice_color_cycle = color_cycle;
    notice_color_cycle_step = 0;
    Save_Text_Background_Colors();
    if (notice_draw_mode == NOTICE_DRAWS_OVER_PAGE)
        Copy_Shown_Page_To_Back_Page();
    if (darken == 1) {
        Set_Draw_To_Back_Page();
        Draw_Rectangle_Effect(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, RECTANGLE_DARKEN);
    }
    Save_Back_Page_To_Page_2();
    message_box_text = msg;
    notice_picture1 = picture1;
    notice_picture2 = picture2;
    notice_style = style;
    notice_alt_side = alt_side;
    notice_picture1_x = picture1_x;
    notice_picture1_y = picture1_y;
    notice_picture2_x = picture2_x;
    notice_picture2_y = picture2_y;
    notice_color_cycle_step = 0;
    Set_Font(4, 0);
    text_width = Get_Wrapped_Text_Width(175, msg, ALIGN_LEFT);
    message_box_x = center_x - (text_width + 96) / 2;
    message_box_y = top;
    Set_Redraw_Routine(Draw_Notice_Box, 1);
    Load_Picture_Base_Palette(notice_box_pictures[notice_style]);
    if (picture1 != 0)
        Load_Picture_Base_Palette(picture1);
    Flag_Palette_Range(0xE0, 0xFF);
    Unflag_Palette_Range(0xC6, 0xC6);
    Build_Shade_Remap_Table();
    Apply_Palette();
    unused_done = 0;
    if (notice_draw_mode == NOTICE_DRAWS) {
        Set_Draw_To_Back_Page();
        Draw_Notice_Box();
    } else
        Wait_For_Input();
    Flag_Palette_Range(0, 0xDF);
    Unflag_Palette_Range(0xC6, 0xC6);
    Build_Shade_Remap_Table();
    Disable_Redraw_Routine();
    Restore_Text_Background_Colors();
    Reset_Window();
    Restore_Screen_Space_From_EMM();
}

/*
 * Draws Show_Notice's notice box over the saved screen: the notice_style frame sized to message_box_text,
 * its side with up to two pictures, the shadowed text, and a step of notice_color_cycle before and after.
 */
void far Draw_Notice_Box(void)
{
    int realm_space;
    int text_width;

    /* NOTICE_GREEN has the notice_realm picture at its left, and its text moves right to clear it. */
    if (notice_style == NOTICE_GREEN)
        realm_space = 50;
    else
        realm_space = 0;
    if (notice_color_cycle == NOTICE_CYCLE_11_COLORS) {
        Apply_Rotated_Palette(0xF4, 11, notice_color_cycle_step);
        notice_color_cycle_step = (notice_color_cycle_step + 1) % 11;
    }
    if (notice_color_cycle == NOTICE_CYCLE_8_COLORS) {
        Apply_Rotated_Palette(0xF7, 8, notice_color_cycle_step);
        notice_color_cycle_step = (notice_color_cycle_step + 1) % 8;
    }
    Restore_Back_Page_From_Page_2();
    Set_Font(4, 0);
    text_width = Get_Wrapped_Text_Width(175, message_box_text, ALIGN_LEFT);
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, text_width + message_box_x + realm_space + 12, SCREEN_HEIGHT - 1);
    Draw_Clipped_Picture(message_box_x, message_box_y, notice_box_pictures[notice_style]);
    if (notice_style == NOTICE_GREEN)
        Draw_Picture(message_box_x - 23, message_box_y - 19, notice_realm_pictures[notice_realm]);
    Reset_Window();
    VGA_Fill_Rectangle(message_box_x + text_width + realm_space + 12, message_box_y,
        message_box_x + text_width + realm_space + 62, message_box_y + 55, 0);
    if (notice_alt_side == 0)
        Draw_Picture(message_box_x + text_width + realm_space + 12, message_box_y, notice_side_pictures[notice_style]);
    else
        Draw_Picture(message_box_x + text_width + realm_space + 12, message_box_y,
            notice_alt_side_pictures[notice_style]);
    if (notice_picture1 != 0) {
        Draw_Picture_To_Bitmap(notice_picture1, work_picture_buf);
        Draw_Bitmap(message_box_x + text_width + notice_picture1_x + realm_space + 16,
            message_box_y + notice_picture1_y, work_picture_buf);
    }
    if (notice_picture2 != 0) {
        Draw_Picture_To_Bitmap(notice_picture2, work_picture_buf);
        Draw_Bitmap(message_box_x + text_width + notice_picture2_x + realm_space + 16,
            message_box_y + notice_picture2_y, work_picture_buf);
    }
    if (notice_style == NOTICE_BROWN) {
        Set_Font_Colors(4, message_shadow_colors);
        Set_Font(4, COLOR_SET_CUSTOM, COLOR_SET_CUSTOM);
        Draw_Wrapped_Text(message_box_x + realm_space + 11, message_box_y + 9, text_width + 1,
            message_box_text, ALIGN_LEFT);
        Draw_Wrapped_Text(message_box_x + realm_space + 10, message_box_y + 9, text_width + 1,
            message_box_text, ALIGN_LEFT);
        Set_Font(4, 4, COLOR_SET_CUSTOM);
        Set_Text_Background_Color(0x15);
    } else {
        Set_Font_Colors(4, notice_shadow_colors[notice_style]);
        Set_Font(4, COLOR_SET_CUSTOM, COLOR_SET_CUSTOM);
        Draw_Wrapped_Text(message_box_x + realm_space + 11, message_box_y + 9, text_width + 1,
            message_box_text, ALIGN_LEFT);
        Draw_Wrapped_Text(message_box_x + realm_space + 10, message_box_y + 9, text_width + 1,
            message_box_text, ALIGN_LEFT);
        Set_Font_Colors(4, notice_text_colors[notice_style]);
    }
    Draw_Wrapped_Text(message_box_x + realm_space + 10, message_box_y + 8, text_width + 1, message_box_text,
        ALIGN_LEFT);
    if (notice_color_cycle == NOTICE_CYCLE_11_COLORS) {
        Apply_Rotated_Palette(0xF4, 11, notice_color_cycle_step);
        notice_color_cycle_step = (notice_color_cycle_step + 1) % 11;
    }
    if (notice_color_cycle == NOTICE_CYCLE_8_COLORS) {
        Apply_Rotated_Palette(0xF7, 8, notice_color_cycle_step);
        notice_color_cycle_step = (notice_color_cycle_step + 1) % 8;
    }
}

/*
 * Shows the message as Show_Notice does, in a notice box with the realm picture of the player's main realm
 * at its left (Draw_Realm_Notice_Box), at the screen's left edge whatever unused_x says, and never darkened.
 */
void far Show_Realm_Notice(int unused_x, int top, int style, char *msg, int alt_side, int picture1, int picture1_x,
                   int picture1_y, int picture2, int picture2_x, int picture2_y, int color_cycle, int darken)
{
    int unused_text_width;    /* measured and never used */
    int unused_done;

    Load_Notice_Pictures(style, picture1);
    darken = 0;
    /* the realm the player has most spell books of (a tie goes to the first of Life, Chaos, Death, Nature,
       Sorcery), as an index into notice_realm_pictures: Chaos, Death, Life, Nature, Sorcery */
    notice_realm = REALM_LIFE;
    if (wizard_records[PLAYER_HUMAN].spell_books[notice_realm] < wizard_records[PLAYER_HUMAN].spell_books[REALM_CHAOS])
        notice_realm = REALM_CHAOS;
    if (wizard_records[PLAYER_HUMAN].spell_books[notice_realm] < wizard_records[PLAYER_HUMAN].spell_books[REALM_DEATH])
        notice_realm = REALM_DEATH;
    if (wizard_records[PLAYER_HUMAN].spell_books[notice_realm] < wizard_records[PLAYER_HUMAN].spell_books[REALM_NATURE])
        notice_realm = REALM_NATURE;
    if (wizard_records[PLAYER_HUMAN].spell_books[notice_realm] <
        wizard_records[PLAYER_HUMAN].spell_books[REALM_SORCERY])
        notice_realm = REALM_SORCERY;
    switch (notice_realm) {
    case REALM_CHAOS:
        notice_realm = GLOW_CHAOS;
        break;
    case REALM_DEATH:
        notice_realm = GLOW_DEATH;
        break;
    case REALM_LIFE:
        notice_realm = GLOW_LIFE;
        break;
    case REALM_NATURE:
        notice_realm = GLOW_NATURE;
        break;
    case REALM_SORCERY:
        notice_realm = GLOW_SORCERY;
        break;
    }
    notice_color_cycle = color_cycle;
    notice_color_cycle_step = 0;
    Save_Text_Background_Colors();
    if (notice_draw_mode == NOTICE_DRAWS_OVER_PAGE)
        Copy_Shown_Page_To_Back_Page();
    if (darken == 1) {
        Set_Draw_To_Back_Page();
        Draw_Rectangle_Effect(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, RECTANGLE_DARKEN);
    }
    Save_Back_Page_To_Page_2();
    message_box_text = msg;
    notice_picture1 = picture1;
    notice_picture2 = picture2;
    notice_style = style;
    notice_alt_side = alt_side;
    notice_picture1_x = picture1_x;
    notice_picture1_y = picture1_y;
    notice_picture2_x = picture2_x;
    notice_picture2_y = picture2_y;
    notice_color_cycle_step = 0;
    Set_Font(4, 0);
    unused_text_width = Get_Wrapped_Text_Width(175, msg, ALIGN_LEFT);
    /* far enough right that the realm picture, left of the box, stays on screen */
    if (notice_realm_picture_x[notice_realm] < 0)
        message_box_x = 6 - notice_realm_picture_x[notice_realm];
    else
        message_box_x = 6;
    message_box_y = top;
    Set_Redraw_Routine(Draw_Realm_Notice_Box, 1);
    Load_Picture_Base_Palette(notice_box_pictures[notice_style]);
    if (picture1 != 0)
        Load_Picture_Base_Palette(picture1);
    Apply_Palette();
    Flag_Palette_Range(0, 0xF3);
    Unflag_Palette_Range(0xC6, 0xC6);
    Build_Shade_Remap_Table();
    unused_done = 0;
    if (notice_draw_mode == NOTICE_DRAWS) {
        Set_Draw_To_Back_Page();
        /* LATENT BUG: a realm notice drawn once without waiting would come out as Show_Notice's box,
           its realm picture left out (for NOTICE_GREEN, at Show_Notice's place) and its text and side
           misplaced. With NOTICE_DRAWS it calls Draw_Notice_Box where Draw_Realm_Notice_Box
           belongs; nothing sets notice_draw_mode to it. */
        Draw_Notice_Box();
    } else
        Wait_For_Input();
    Flag_Palette_Range(0, 0xDF);
    Unflag_Palette_Range(0xC6, 0xC6);
    Build_Shade_Remap_Table();
    Disable_Redraw_Routine();
    Restore_Text_Background_Colors();
    Reset_Window();
    Restore_Screen_Space_From_EMM();
}

/*
 * Draws Show_Realm_Notice's notice box over the saved screen, as Draw_Notice_Box does, with the notice_realm picture
 * and the text placed by notice_realm's entries of notice_realm_picture_x, _y and notice_realm_text_x.
 */
void far Draw_Realm_Notice_Box(void)
{
    int text_width;
    int side_x;

    if (notice_color_cycle == NOTICE_CYCLE_11_COLORS) {
        Apply_Rotated_Palette(0xF4, 11, notice_color_cycle_step);
        notice_color_cycle_step = (notice_color_cycle_step + 1) % 11;
    }
    Restore_Back_Page_From_Page_2();
    Set_Font(4, 0);
    text_width = Get_Wrapped_Text_Width(175, message_box_text, ALIGN_LEFT);
    side_x = text_width + message_box_x + notice_realm_text_x[notice_realm];
    Set_Draw_To_Back_Page();
    Set_Window(0, 0, side_x, SCREEN_HEIGHT - 1);
    Draw_Clipped_Picture(message_box_x, message_box_y, notice_box_pictures[notice_style]);
    Draw_Picture(message_box_x + notice_realm_picture_x[notice_realm] - 1,
        message_box_y + notice_realm_picture_y[notice_realm], notice_realm_pictures[notice_realm]);
    Reset_Window();
    VGA_Fill_Rectangle(side_x + 2, message_box_y, side_x + 47, message_box_y + 55, 0);
    if (notice_alt_side == 0)
        Draw_Picture(side_x + 1, message_box_y, notice_side_pictures[notice_style]);
    else
        Draw_Picture(side_x + 1, message_box_y, notice_alt_side_pictures[notice_style]);
    if (notice_picture1 != 0) {
        Draw_Picture_To_Bitmap(notice_picture1, work_picture_buf);
        Draw_Bitmap(side_x + notice_picture1_x + 7, message_box_y + notice_picture1_y, work_picture_buf);
    }
    if (notice_picture2 != 0) {
        Draw_Picture_To_Bitmap(notice_picture2, work_picture_buf);
        Draw_Bitmap(notice_picture2_x + side_x + 7, message_box_y + notice_picture2_y, work_picture_buf);
    }
    Set_Font_Colors(4, notice_shadow_colors[notice_style]);
    Set_Font(4, COLOR_SET_CUSTOM, COLOR_SET_CUSTOM);
    Draw_Wrapped_Text(message_box_x + notice_realm_text_x[notice_realm] + 1, message_box_y + 9,
        text_width + 1, message_box_text, ALIGN_LEFT);
    Draw_Wrapped_Text(message_box_x + notice_realm_text_x[notice_realm], message_box_y + 9, text_width + 1,
        message_box_text, ALIGN_LEFT);
    Set_Font_Colors(4, notice_text_colors[notice_style]);
    Draw_Wrapped_Text(message_box_x + notice_realm_text_x[notice_realm], message_box_y + 8, text_width + 1,
        message_box_text, ALIGN_LEFT);
    if (notice_color_cycle == NOTICE_CYCLE_11_COLORS) {
        Apply_Rotated_Palette(0xF4, 11, notice_color_cycle_step);
        notice_color_cycle_step = (notice_color_cycle_step + 1) % 11;
    }
}

/*
 * Expanding Help: zooms the window just drawn at left..bottom out of the start rectangle it was
 * opened from (as Zoom_Window_To, with the window as the end rectangle too); draw_beam draws the beam
 * between.
 */
void far Zoom_Window(int left, int top, int right, int bottom, int start_left, int start_top,
                   int start_right, int start_bottom, int draw_beam)
{
    Zoom_Window_To(left, top, right, bottom, left, top, right, bottom, start_left, start_top, start_right,
        start_bottom, draw_beam);
}

/*
 * Expanding Help: grabs the window just drawn at left..bottom and zooms it in 5 steps out of the start
 * rectangle, growing toward the window's size and moving toward the end rectangle, with Draw_Zoom_Beam's
 * beam between if draw_beam; returns 0 if the option is off (and nothing useful otherwise).
 */
int far Zoom_Window_To(int end_left, int end_top, int end_right, int end_bottom,
                  int left, int top, int right, int bottom,
                  int start_left, int start_top, int start_right, int start_bottom, int draw_beam)
{
    int height;
    int width;
    int saved_seg;
    int percent_x;
    int percent_y;
    int step_left;
    int step_top;
    int step_right;
    int step_bottom;
    int size;
    unsigned full_width;
    unsigned full_height;
    register int step;
    int bitmap;

    zoom_draw_beam = draw_beam;
    zoom_end_left = end_left;
    zoom_end_top = end_top;
    zoom_end_right = end_right;
    zoom_end_bottom = end_bottom;
    zoom_start_left = start_left;
    zoom_start_top = start_top;
    zoom_start_right = start_right;
    zoom_start_bottom = start_bottom;
    if (settings.expanding_help == 0) {
        Empty_Expanding_Help_Off_Hook();
        return 0;
    }
    Clear_Controls();
    if (left > right)
        Swap_Ints(&left, &right);
    if (top > bottom)
        Swap_Ints(&top, &bottom);
    if (start_left > start_right)
        Swap_Ints(&start_left, &start_right);
    if (start_top > start_bottom)
        Swap_Ints(&start_top, &start_bottom);
    /* the unscaled window is kept in the EMM page frame and copied back before each step */
    EMM_Map_Four_Pages(vga_file_handle, 0);
    saved_seg = emm_page_frame;
    Mark_Space(screen_space);
    bitmap = Allocate_Next_Space_Block(screen_space, 0xC35);
    /* LATENT BUG: a window's last pixels would be lost as it zooms. size is short of the bitmap's
       16 bytes and width * height whenever width + height is over 17. Nothing sets it off: a step
       below full size scales the bitmap down within its first bytes and leaves its end as it was.
       */
    size = (bottom - top) * (right - left) + 32;
    width = right - left + 1;
    height = bottom - top + 1;
    Create_Blank_Bitmap(width, height, bitmap);
    full_width = right - left + 1;
    full_height = bottom - top + 1;
    Set_Draw_To_Back_Page();
    Read_Screen_Rectangle(bitmap + 1, left, top, right, bottom);
    Far_Copy(0, saved_seg, 0, bitmap, size);
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Empty_Window_Zoom_Start_Hook();
    for (step = 0; step < 5; step++) {
        Mark_Time();
        Restore_Back_Page_From_Page_2();
        /* the size: from the start rectangle toward the window's */
        step_left = (left - start_left) * step / 5 + start_left;
        step_top = (top - start_top) * step / 5 + start_top;
        step_right = (right - start_right) * step / 5 + start_right;
        step_bottom = (bottom - start_bottom) * step / 5 + start_bottom;
        if (step_left > step_right)
            Swap_Ints(&step_left, &step_right);
        if (step_top > step_bottom)
            Swap_Ints(&step_top, &step_bottom);
        width = step_right - step_left + 1;
        height = step_bottom - step_top + 1;
        percent_x = width * 100 / full_width;
        percent_y = height * 100 / full_height;
        Scale_Bitmap(bitmap, percent_x, percent_y);
        Set_Draw_To_Back_Page();
        /* the place: from the start rectangle toward the end one */
        step_left = (end_left - start_left) * step / 5 + start_left;
        step_top = (end_top - start_top) * step / 5 + start_top;
        step_right = (end_right - start_right) * step / 5 + start_right;
        step_bottom = (end_bottom - start_bottom) * step / 5 + start_bottom;
        if (step_left > step_right)
            Swap_Ints(&step_left, &step_right);
        if (step_top > step_bottom)
            Swap_Ints(&step_top, &step_bottom);
        width = step_right - step_left + 1;
        height = step_bottom - step_top + 1;
        if (step != 0 && zoom_draw_beam != 0)
            Draw_Zoom_Beam(start_left, start_top, start_right, start_bottom, step_left, step_top, step_right,
                step_bottom, 0xB4, 0xB5, 0xB9, 0xBA, 0xBB, 0xBA);
        Draw_Bitmap(step_left, step_top, bitmap);
        Draw_Controls_And_Flip();
        if (step != 4)
            Far_Copy(0, bitmap, 0, saved_seg, size);
        Wait_Ticks_After_Mark(1);
    }
    Undo_Space_To_Mark(screen_space);
}

/*
 * Redraws the beam of the last Zoom_Window_To zoom, from its start rectangle to its end one, if it
 * asked for one; window redraw routines call it before drawing the window.
 */
int far Redraw_Zoom_Beam(void)
{
    if (zoom_draw_beam == 0)
        return 0;
    Set_Draw_To_Back_Page();
    Draw_Zoom_Beam(zoom_start_left, zoom_start_top, zoom_start_right, zoom_start_bottom, zoom_end_left, zoom_end_top,
        zoom_end_right, zoom_end_bottom, 0xB4, 0xB5, 0xB9, 0xBA, 0xBB, 0xBA);
}

/*
 * Draws the Expanding Help beam joining the start rectangle to the end one, hatched every 2 pixels
 * with speckled patterns of the color pairs; a fixed random seed makes every redraw the same.
 */
void far Draw_Zoom_Beam(int start_left, int start_top, int start_right, int start_bottom,
                   int end_left, int end_top, int end_right, int end_bottom,
                   int color1, int color1_alt, int color2, int color2_alt, int color3, int color3_alt)
{
    int left;
    int top;
    int right;
    int bottom;
    int pattern;
    int pixel;
    int y;
    long seed;
    char patterns[3][4][12];    /* 4 patterns of 12 pixels per pair; the second pair's go unused */
    int x;

    Set_Draw_To_Back_Page();
    seed = Get_Random_Seed();
    Set_Random_Seed(0x188EDL);
    for (pattern = 0; pattern < 4; pattern++) {
        for (pixel = 0; pixel < 12; pixel++) {
            if (Roll_Die(2) == 1) {
                Swap_Ints(&color1_alt, &color1);
                Swap_Ints(&color2_alt, &color2);
                Swap_Ints(&color3_alt, &color3);
            }
            if (Roll_Die(4) == 1)
                patterns[0][pattern][pixel] = color1_alt;
            else
                patterns[0][pattern][pixel] = color1;
            if (Roll_Die(4) == 1)
                patterns[1][pattern][pixel] = color2_alt;
            else
                patterns[1][pattern][pixel] = color2;
            if (Roll_Die(4) == 1)
                patterns[2][pattern][pixel] = color3_alt;
            else
                patterns[2][pattern][pixel] = color3;
        }
    }
    /* every 2 pixels from the start rectangle toward the end one, draws sides of the rectangle between */
    if (start_top < end_top) {
        /* the end lies below */
        if (start_left < end_left) {
            for (x = start_left; x < end_left; x += 2) {
                top = (x - start_left) * (end_top - start_top) / (end_left - start_left) + start_top;
                bottom = (x - start_left) * (end_bottom - start_bottom) / (end_left - start_left) + start_bottom;
                right = (end_right - start_right) * (x - start_left) / (end_left - start_left) + start_right;
                VGA_Draw_Pattern_Line(right, top, right, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, bottom, right, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, top, x, bottom, patterns[0][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, top, right, top, patterns[0][Roll_Die(4) - 1], 12, 0);
            }
        } else if (start_right > end_right) {
            /* BUG: an Expanding Help beam to a window below and left of where it starts has no top
               edge. The third line draws the left side, left, top to left, bottom, again where the
               top side, left, top to x, top, belongs. */
            for (x = start_right - 2; x > end_right; x -= 2) {
                top = (x - start_right) * (end_top - start_top) / (end_right - start_right) + start_top;
                bottom = (x - start_right) * (end_bottom - start_bottom) / (end_right - start_right) + start_bottom;
                left = (end_left - start_left) * (x - start_right) / (end_right - start_right) + start_left;
                VGA_Draw_Pattern_Line(left, top, left, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(left, bottom, x, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(left, top, left, bottom, patterns[0][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, top, x, bottom, patterns[0][Roll_Die(4) - 1], 12, 0);
            }
        } else {
            for (y = start_top; y < end_top; y += 2) {
                left = (y - start_top) * (end_left - start_left) / (end_top - start_top) + start_left;
                right = (y - start_top) * (end_right - start_right) / (end_top - start_top) + start_right;
                bottom = (end_bottom - start_bottom) * (y - start_top) / (end_top - start_top) + start_bottom;
                VGA_Draw_Pattern_Line(left, y, left, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(right, y, right, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(left, y, right, y, patterns[0][Roll_Die(4) - 1], 12, 0);
            }
        }
    } else if (start_bottom > end_bottom) {
        /* the end lies above */
        if (start_left < end_left) {
            for (x = start_left; x < end_left; x += 2) {
                top = (x - start_left) * (end_top - start_top) / (end_left - start_left) + start_top;
                bottom = (x - start_left) * (end_bottom - start_bottom) / (end_left - start_left) + start_bottom;
                right = (end_right - start_right) * (x - start_left) / (end_left - start_left) + start_right;
                VGA_Draw_Pattern_Line(right, top, right, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, top, right, top, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, top, x, bottom, patterns[0][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, bottom, right, bottom, patterns[0][Roll_Die(4) - 1], 12, 0);
            }
        } else if (start_right > end_right) {
            /* LATENT BUG: an Expanding Help beam to a window above and left of where it starts would
               be drawn out of shape, its sides' ends misplaced and its bottom edge missing (or would
               stop the game with a divide error if their left edges lined up). top and bottom go by
               the left edges, x - start_left over end_left - start_left, where the right edges
               belong, and the third line, x, top to x, top, is a dot where the bottom side belongs.
               No window zooms out of a place reaching below and right of it: the unit view's ends at
               248, 190, the Mirror's at 254, 197, and the group list's at 283, right of the map. */
            for (x = start_right - 2; x > end_right; x -= 2) {
                top = (x - start_left) * (end_top - start_top) / (end_left - start_left) + start_top;
                bottom = (x - start_left) * (end_bottom - start_bottom) / (end_left - start_left) + start_bottom;
                left = (end_left - start_left) * (x - start_right) / (end_right - start_right) + start_left;
                VGA_Draw_Pattern_Line(left, top, left, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(left, top, x, top, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, top, x, top, patterns[0][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, top, x, bottom, patterns[0][Roll_Die(4) - 1], 12, 0);
            }
        } else {
            for (y = start_bottom - 2; y > end_bottom; y -= 2) {
                left = (y - start_bottom) * (end_left - start_left) / (end_bottom - start_bottom) + start_left;
                right = (y - start_bottom) * (end_right - start_right) / (end_bottom - start_bottom) + start_right;
                top = (end_top - start_top) * (y - start_bottom) / (end_bottom - start_bottom) + start_top;
                VGA_Draw_Pattern_Line(left, top, left, y, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(right, top, right, y, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(left, y, right, y, patterns[0][Roll_Die(4) - 1], 12, 0);
            }
        }
    } else {
        /* the end spans at least the start's height: it lies to its right or left */
        if (start_left < end_left) {
            for (x = start_left; x < end_left; x += 2) {
                top = (x - start_left) * (end_top - start_top) / (end_left - start_left) + start_top;
                bottom = (x - start_left) * (end_bottom - start_bottom) / (end_left - start_left) + start_bottom;
                right = (end_right - start_right) * (x - start_left) / (end_left - start_left) + start_right;
                VGA_Draw_Pattern_Line(x, top, right, top, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, bottom, right, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, top, x, bottom, patterns[0][Roll_Die(4) - 1], 12, 0);
            }
        } else {
            /* BUG: an Expanding Help beam to a window left of where it starts (a unit view opened
               from the main screen's units, for one) has only its right sides, no top or bottom
               edges. right works out to x itself, from end_right and start_right, where the left
               edge, from end_left and start_left, belongs, so the top and bottom lines are dots. */
            for (x = start_right - 2; x > end_right; x -= 2) {
                top = (x - start_right) * (end_top - start_top) / (end_right - start_right) + start_top;
                bottom = (x - start_right) * (end_bottom - start_bottom) / (end_right - start_right) + start_bottom;
                right = (end_right - start_right) * (x - start_right) / (end_right - start_right) + start_right;
                VGA_Draw_Pattern_Line(x, top, right, top, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(x, bottom, right, bottom, patterns[2][Roll_Die(4) - 1], 12, 0);
                VGA_Draw_Pattern_Line(right, top, right, bottom, patterns[0][Roll_Die(4) - 1], 12, 0);
            }
        }
    }
    Set_Random_Seed(seed);
}

/*
 * Takes a bitmap one step (step bitmap_growth_step of steps) in its growth out of the point x, y, as the
 * item popup grows out of the item clicked: scales it to the step's size and gives in draw_x, draw_y
 * where to draw it, on the way from the point to its full-size place centered above the point and
 * kept 5 pixels inside the screen; from the last step on it is drawn there unscaled.
 */
void far Step_Bitmap_Growth(int x, int y, unsigned bitmap, int steps, int *draw_x, int *draw_y)
{
    int left;
    int height;
    int width;
    int top;
    int right;
    int bottom;
    int percent;

    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    left = x - width / 2;
    top = y - height;
    right = left + width - 1;
    bottom = top + height - 1;
    /* LATENT BUG: a bitmap over 311 pixels wide or tall, held off the screen's left or top edge,
       would not then be held off the right or bottom one. Holding left or top at 5 sets right to
       width / 2 + 4 and bottom to height / 2 + 4, half the bitmap's size from it instead of its
       whole; only the tests against 315 below read them, and the item popups, the only bitmaps
       grown, are far smaller. */
    if (left < 5) {
        left = 5;
        right = width / 2 + 4;
    }
    if (top < 5) {
        top = 5;
        bottom = height / 2 + 4;
    }
    if (right > 315) {
        right = 315;
        left = 315 - width + 1;
    }
    /* LATENT BUG: a bitmap growing out of a point in the screen's bottom 5 lines would end nearer
       than 5 pixels to its bottom edge. The bottom is held to 315, the right edge's limit, where
       the 200-line screen's 195 belongs; the bitmap ends just above its point, and the item
       popups, the only bitmaps grown, grow out of points no lower than line 181. */
    if (bottom > 315) {
        bottom = 315;
        top = 315 - height + 1;
    }
    if (bitmap_growth_step > steps)
        bitmap_growth_step = steps;
    if (bitmap_growth_step == steps) {
        *draw_x = left;
        *draw_y = top;
    } else {
        *draw_x = (long)bitmap_growth_step * (left - x) / steps + x;
        *draw_y = (long)bitmap_growth_step * (top - y) / steps + y;
        percent = bitmap_growth_step * 100 / steps;
        Scale_Bitmap(bitmap, percent, percent);
    }
    bitmap_growth_step++;
}

/* Restarts Step_Bitmap_Growth's growth of a bitmap out of its point: its next call gives step 1. */
void far Reset_Bitmap_Growth(void)
{
    bitmap_growth_step = 1;
}

/*
 * Saves the 64K of screen_space to the VGA file's EMM pages, in two 32K halves, so that a box or a
 * combat spell's animation can load its pictures over it; Restore_Screen_Space_From_EMM puts it back.
 */
void far Save_Screen_Space_To_EMM(void)
{
    int page_frame;

    page_frame = Map_VGA_File_Pages();
    Far_Copy(0, page_frame, 0, screen_space, 32768);
    Far_Copy(0, page_frame + 0x800, 0, screen_space + 0x800, 32768);
}

/* Restores the 64K of screen_space that Save_Screen_Space_To_EMM saved to the VGA file's EMM pages. */
void far Restore_Screen_Space_From_EMM(void)
{
    int page_frame;

    page_frame = Map_VGA_File_Pages();
    Far_Copy(0, screen_space, 0, page_frame, 32768);
    Far_Copy(0, screen_space + 0x800, 0, page_frame + 0x800, 32768);
}

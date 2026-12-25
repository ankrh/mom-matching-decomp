/* The game's credits, which scroll up through a window of the main menu: their lines, and
   the bitmap and scroll state they are drawn with. */
#include "GLOBALS.H"
int credits_bitmap; /* segment of the 280 by 122 bitmap the credits are drawn into */

int credits_top_line = 0; /* index in credits_lines of the topmost line shown */
int credits_scroll_y = 0; /* y of the topmost line in the bitmap, counts down from 95 */
int credits_frame_count = 0; /* frames drawn; the credits start scrolling at 70 */
struct Credits_Line credits_lines[48] = {
    { "Game Designer", "Steve Barcia" },
    { "", "" },
    { "Programmers", "Jim Cowlishaw" },
    { "", "Ken Burd" },
    { "", "Steve Barcia" },
    { "", "Grissel Barcia" },
    { "", "" },
    { "", "" },
    { "Producer", "Doug Caspian-Kaufman" },
    { "", "" },
    { "Art Director", "Jeff Dee" },
    { "Artists", "Shelly Hollen" },
    { "", "Amanda Dee" },
    { "", "Steve Austin" },
    { "", "George Purdy" },
    { "", "Patrick Owens" },
    { "", "Grissel Barcia" },
    { "", "" },
    { "Music Producer", "The Fat Man" },
    { "Composer", "Dave Govett" },
    { "", "" },
    { "QA Lead", "Destin Strader" },
    { "Play Test", "Mike Balogh" },
    { "", "Damon Harris" },
    { "", "Geoff Gessner" },
    { "", "Tammy Talbott" },
    { "", "Mick Uhl" },
    { "", "Jim Hendry" },
    { "", "Frank Brown" },
    { "", "Jim Tricario" },
    { "", "Jen MacLean" },
    { "", "Brian Wilson" },
    { "", "Brian Helleson" },
    { "", "Jeff Dinger" },
    { "", "Chris Bowling" },
    { "", "Charles Brubaker" },
    { "", "Tom Hughes" },
    { "", "" },
    { "Sound Effects", "Midian" },
    { "Speech", "Mark Reis" },
    { "", "Peter Woods" },
    { "", "David Ellis" },
    { "", "" },
    { "Manual", "Petra Schlunk" },
    { "", "" },
    { "", "" },
    { "Special Thanks", "Jenny Cowlishaw" },
    { "", "" }
};

/* Draws one frame of the main menu's scrolling credits, after a 70-frame delay, fading lines
   in at the bottom and out at the top; after the last line, waits the 70 frames again and starts
   over. Returns 0 while waiting, else nothing: the original falls off the end of an int
   routine, and its caller ignores it. */
int far Draw_Credits_Frame(void)
{
    char font_colors[4];
    char fade_top[10];    /* colors of a line leaving at the top, by 10 - y: faintest last */
    char fade_bottom[10]; /* colors of a line entering at the bottom, by 98 - y: faintest first */
    int i;
    int role_width;
    register int line_y;
    int dot_x;

    credits_frame_count++;
    if (credits_frame_count > 30000) credits_frame_count = 70;
    if (credits_frame_count < 70) return 0;
    font_colors[0] = 0x44;
    for (i = 0; i < 10; i++) fade_top[i] = i + 0xE0;
    for (i = 0; i < 10; i++) fade_bottom[i] = 0xE9 - i;
    fade_bottom[0] = 0xE8;
    Create_Blank_Bitmap(280, 122, credits_bitmap);
    Set_Window(0, 40, SCREEN_WIDTH - 1, 137);
    line_y = credits_scroll_y;
    for (i = 0; i < 10; i++) {
        if (line_y < 99 && credits_top_line + i < 48) {
            font_colors[1] = 0xE0;
            if (line_y < 10) font_colors[1] = fade_top[10 - line_y];
            if (line_y > 88) font_colors[1] = fade_bottom[10 - (line_y - 88)];
            Set_Font_Colors(2, font_colors);
            Draw_String_To_Bitmap(0, line_y, credits_lines[credits_top_line + i].role, credits_bitmap);
            role_width = Get_String_Width(credits_lines[credits_top_line + i].role);
            if (role_width > 1) {
                /* a row of dots from the role to the name */
                for (dot_x = role_width + 1; dot_x < 102; dot_x += 4)
                    Draw_String_To_Bitmap(dot_x, line_y, ".", credits_bitmap);
            }
            Draw_String_To_Bitmap(105, line_y, credits_lines[credits_top_line + i].name, credits_bitmap);
            line_y += 10;
        }
    }
    credits_scroll_y--;
    if (credits_scroll_y < 1) {
        credits_top_line++;
        credits_scroll_y += 10;
        if (credits_top_line > 48) {
            credits_frame_count = 0;
            credits_top_line = 0;
            credits_scroll_y = 95;
        }
    }
    Draw_Bitmap_Clipped(85, 35, credits_bitmap);
    Reset_Window();
}

/* Starts the main menu's credits over from their first line and allocates their 280 by 122
   bitmap at the start of the screen space; redone after a screen that reused that space. */
void far Init_Credits(void)
{
    credits_top_line = 0;
    credits_scroll_y = 95;
    credits_bitmap = Allocate_First_Space_Block(screen_space, 0xC35); /* paragraphs */
    Create_Blank_Bitmap(280, 122, credits_bitmap);
}

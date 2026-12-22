/* FUN_M499B0 draws one frame of the scrolling credits, fading the lines in and out at the edges.
   FUN_M49B83 initializes two globals and allocates and clears a 280 by 122 buffer.
 */
#include "MOM.H"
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

int far FUN_M499B0(void)
{
    char colors[4];
    char fade_in[10];
    char fade_out[10];
    int i;
    int w;
    register int y;
    register int x;

    credits_frame_count++;
    if (credits_frame_count > 30000) credits_frame_count = 0x46;
    if (credits_frame_count < 0x46) return 0;
    colors[0] = 0x44;
    for (i = 0; i < 10; i++) fade_in[i] = i + 0xE0;
    for (i = 0; i < 10; i++) fade_out[i] = 0xE9 - i;
    fade_out[0] = 0xE8;
    Create_Blank_Bitmap(0x118, 0x7A, credits_bitmap);
    Set_Window(0, 0x28, 0x13F, 0x89);
    y = credits_scroll_y;
    for (i = 0; i < 10; i++) {
        if (y < 0x63 && credits_top_line + i < 0x30) {
            colors[1] = 0xE0;
            if (y < 10) colors[1] = fade_in[10 - y];
            if (y > 0x58) colors[1] = fade_out[10 - (y - 0x58)];
            Set_Font_Colors(2, colors);
            Draw_String_To_Bitmap(0, y, credits_lines[credits_top_line + i].role, credits_bitmap);
            w = Get_String_Width(credits_lines[credits_top_line + i].role);
            if (w > 1) {
                for (x = w + 1; x < 0x66; x += 4) Draw_String_To_Bitmap(x, y, ".", credits_bitmap);
            }
            Draw_String_To_Bitmap(0x69, y, credits_lines[credits_top_line + i].name, credits_bitmap);
            y += 10;
        }
    }
    credits_scroll_y--;
    if (credits_scroll_y < 1) {
        credits_top_line++;
        credits_scroll_y += 10;
        if (credits_top_line > 0x30) {
            credits_frame_count = 0;
            credits_top_line = 0;
            credits_scroll_y = 0x5F;
        }
    }
    Draw_Bitmap_Clipped(0x55, 0x23, credits_bitmap);
    Reset_Window();
}

void far FUN_M49B83(void)
{
    credits_top_line = 0;
    credits_scroll_y = 95;
    credits_bitmap = FUN_07D1E(screen_space, 0xC35);
    Create_Blank_Bitmap(0x118, 0x7A, credits_bitmap);
}

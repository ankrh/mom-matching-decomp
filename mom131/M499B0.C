/* FUN_M499B0 draws one frame of the scrolling credits, fading the lines in and out at the edges.
   FUN_M49B83 initializes two globals and allocates and clears a 280 by 122 buffer.
 */
#include "MOM.H"
int g_M948C;

int g_M38D8 = 0;
int g_M38DA = 0;
int g_M38DC = 0;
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

    g_M38DC++;
    if (g_M38DC > 30000) g_M38DC = 0x46;
    if (g_M38DC < 0x46) return 0;
    colors[0] = 0x44;
    for (i = 0; i < 10; i++) fade_in[i] = i + 0xE0;
    for (i = 0; i < 10; i++) fade_out[i] = 0xE9 - i;
    fade_out[0] = 0xE8;
    FUN_13176(0x118, 0x7A, g_M948C);
    FUN_0B250(0, 0x28, 0x13F, 0x89);
    y = g_M38DA;
    for (i = 0; i < 10; i++) {
        if (y < 0x63 && g_M38D8 + i < 0x30) {
            colors[1] = 0xE0;
            if (y < 10) colors[1] = fade_in[10 - y];
            if (y > 0x58) colors[1] = fade_out[10 - (y - 0x58)];
            FUN_0C6BD(2, colors);
            FUN_0D8F9(0, y, credits_lines[g_M38D8 + i].role, g_M948C);
            w = FUN_0E26A(credits_lines[g_M38D8 + i].role);
            if (w > 1) {
                for (x = w + 1; x < 0x66; x += 4) FUN_0D8F9(x, y, ".", g_M948C);
            }
            FUN_0D8F9(0x69, y, credits_lines[g_M38D8 + i].name, g_M948C);
            y += 10;
        }
    }
    g_M38DA--;
    if (g_M38DA < 1) {
        g_M38D8++;
        g_M38DA += 10;
        if (g_M38D8 > 0x30) {
            g_M38DC = 0;
            g_M38D8 = 0;
            g_M38DA = 0x5F;
        }
    }
    FUN_1530B(0x55, 0x23, g_M948C);
    FUN_0B2A7();
}

void far FUN_M49B83(void)
{
    g_M38D8 = 0;
    g_M38DA = 95;
    g_M948C = FUN_07D1E(g_998E, 0xC35);
    FUN_13176(0x118, 0x7A, g_M948C);
}

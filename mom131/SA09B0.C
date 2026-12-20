/*
   FUN_A09B0: calls FUN_127E3, then draws g_C9CE at (0x9C, 0x0D) when g_C9DC is negative and
   g_C9CC at (0x9C, 0xAC) when g_C9DC exceeds 0x7F - g_C9DA (FUN_13913).
   FUN_A09F7: calls FUN_4A5D0 and loads three Scroll resources into g_C9D0, g_C9CE and g_C9CC.
   FUN_A1129: draws the month's event report at g_C9D8 + g_C9DC, section by section (random
   events from g_9998, then the g_9B96, g_9BE8, g_9C39, g_9C4E, g_9B44, g_9C63, g_9C78 and
   g_9C8C logs), or "NO EVENTS THIS MONTH" if nothing showed and the argument is 1; then FUN_0B2A7.
 */
#include "MOM.H"
void far FUN_A09B0(void)
{
    FUN_127E3();
    if (g_C9DC < 0) FUN_13913(0x9C, 0x0D, g_C9CE);
    if (-g_C9DA + 0x7F < g_C9DC) FUN_13913(0x9C, 0xAC, g_C9CC);
}

void far FUN_A09F7(void)
{
    FUN_4A5D0();
    g_C9D0 = FUN_08283("Scroll", 5, g_998E);
    g_C9CE = FUN_08283("Scroll", 0, g_998E);
    g_C9CC = FUN_08283("Scroll", 1, g_998E);
}

void far FUN_A0A45(void)
{
    "The outpost of ";
    " has been deserted.";
    " has grown into a hamlet.";
    "scroll";
    "U";
    "D";
    "\033";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

/* FUN_0D400 and FUN_0C8E7 are void but leave the end x in AX, which this routine uses */
#define DRAW_TEXT ((int (far *)(int, int, char *))FUN_0D400)
#define DRAW_UNIT ((int (far *)(int, int, struct s_938C far *))FUN_0C8E7)

void far FUN_A1129(int show_empty)
{
    int x2;
    char hdr[5];
    char txt[5];
    int x;
    int n;
    char name[20];
    int y;
    int i;

    n = 0;
    if (show_empty != 0) {
        if (g_9998->f_24 == 2 && g_9998->f_26 == 0) n++;
        if (g_9998->f_44 == 2 && g_9998->f_48 == 0) n++;
        if (g_9998->f_4C == 2) n++;
        if (g_9998->f_50 == 2) n++;
        if (g_9998->f_54 == 2) n++;
        if (g_9998->f_58 == 2) n++;
        if (g_9998->f_5C == 2) n++;
        if (g_9998->f_60 == 2) n++;
    }
    for (i = 0; i < 5; i++) hdr[i] = 0x2F;
    for (i = 0; i < 5; i++) txt[i] = 0x37;
    txt[0] = 0xF7;
    hdr[0] = 0xF0;
    y = 0;
    if (n > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0xA5, g_C9D8 + g_C9DC + y, "RANDOM EVENTS");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        if (g_9998->f_24 == 2 && g_9998->f_26 == 0) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Plague in ");
            DRAW_UNIT(x, g_C9D8 + g_C9DC + y, (struct s_938C far *)&g_9CBC[g_9998->f_28]);
            y += 7;
        }
        if (g_9998->f_44 == 2 && g_9998->f_48 == 0) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Population Boom in ");
            DRAW_UNIT(x, g_C9D8 + g_C9DC + y, (struct s_938C far *)&g_9CBC[g_9998->f_46]);
            y += 7;
        }
        if (g_9998->f_4C == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Good Moon");
            y += 7;
        }
        if (g_9998->f_50 == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Bad Moon");
            y += 7;
        }
        if (g_9998->f_54 == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Red Conjunction");
            y += 7;
        }
        if (g_9998->f_58 == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Green Conjunction");
            y += 7;
        }
        if (g_9998->f_5C == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Blue Conjunction");
            y += 7;
        }
        if (g_9998->f_60 == 2) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, "Mana Short");
            y += 7;
        }
        y += 2;
    }
    if (g_9B94 > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0xA5, g_C9D8 + g_C9DC + y, "UNITS DISBANDED");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < g_9B94; i++) {
            x = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, g_019C[g_9B96[i].f_00].f_00);
            switch (g_9B96[i].f_02) {
            case 0:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " - deserted: lack of food.");
                break;
            case 1:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " - deserted: lack of gold.");
                break;
            case 2:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " - dispelled: lack of mana.");
                break;
            case 3:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " deserted to make room for new units");
                break;
            case 4:
                FUN_0D400(x, g_C9D8 + g_C9DC + y, " drowned because unit carrying it was destroyed.");
                break;
            }
            y += 7;
        }
        y += 2;
    }
    if (g_9BE6 > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0xA5, g_C9D8 + g_C9DC + y, "UNITS KILLED");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < g_9BE6; i++) {
            if (g_9BE8[i].f_00 <= 0x22)
                FUN_08211(g_C7FC, 0, (struct s_912C far *)&g_9EC6[g_9BE8[i].f_00]);
            else
                FUN_06637(g_C7FC, g_019C[g_9BE8[i].f_00].f_00);
            FUN_065FE(g_C7FC, " killed by ");
            FUN_08211(name, 0, &g_912C[g_9BE8[i].f_03]);
            FUN_065FE(g_C7FC, name);
            if (g_9BE8[i].f_02 >= 0) {
                FUN_065FE(g_C7FC, "Plague in " + 6);
                FUN_08211(name, 0, (struct s_912C far *)&g_9CBC[g_9BE8[i].f_02]);
                FUN_065FE(g_C7FC, name);
            }
            FUN_0D400(0x46, g_C9D8 + g_C9DC + y, g_C7FC);
            y += 7;
        }
        y += 2;
    }
    if (g_9C38 > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "CITY GROWTH");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(1);
        for (i = 0; i < g_9C38; i++) {
            x2 = DRAW_UNIT(0x46, g_C9D8 + g_C9DC + y, (struct s_938C far *)&g_9CBC[g_9C39[i]]);
            x2 = DRAW_TEXT(x2 + 1, g_C9D8 + g_C9DC + y, " has grown to a population of ");
            FUN_0CAF1(x2 + 1, g_C9D8 + g_C9DC + y, g_9CBC[g_9C39[i]].f_14);
            y += 7;
        }
        y += 2;
    }
    if (g_9C4D > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "CITY DEATHS");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < g_9C4D; i++) {
            x2 = DRAW_UNIT(0x46, g_C9D8 + g_C9DC + y, (struct s_938C far *)&g_9CBC[g_9C4E[i]]);
            x2 = DRAW_TEXT(x2 + 1, g_C9D8 + g_C9DC + y, " now has a population of ");
            FUN_0CAF1(x2 + 1, g_C9D8 + g_C9DC + y, g_9CBC[g_9C4E[i]].f_14);
            y += 7;
        }
        y += 2;
    }
    if (g_9B42 > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "Destroyed Buildings");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < g_9B42; i++) {
            x2 = DRAW_UNIT(0x46, g_C9D8 + g_C9DC + y, (struct s_938C far *)&g_9CBC[g_9B44[i].f_00]);
            x2 = DRAW_TEXT(x2 + 1, g_C9D8 + g_C9DC + y, " has lost its ");
            x2 = DRAW_UNIT(x2 + 1, g_C9D8 + g_C9DC + y, &g_938C[g_9B44[i].f_02]);
            y += 7;
        }
        y += 2;
    }
    if (g_9C62 > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "UNIT SPELLS DISSIPATED");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < g_9C62; i++) {
            x2 = DRAW_TEXT(0x46, g_C9D8 + g_C9DC + y, g_019C[g_9C63[i]].f_00);
            y += 7;
        }
        y += 2;
    }
    if (g_9C77 > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "CITY SPELLS DISSIPATED");
        y += 11;
        FUN_0C6BD(1, txt);
        FUN_0C662(2);
        for (i = 0; i < g_9C77; i++) {
            x2 = DRAW_UNIT(0x46, g_C9D8 + g_C9DC + y, (struct s_938C far *)&g_9CBC[g_9C78[i]]);
            y += 7;
        }
        y += 2;
    }
    if (g_9C8C > 0) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "GLOBAL SPELLS DISSIPATED");
        y += 13;
    }
    if (y == 0 && show_empty == 1) {
        FUN_0C6BD(4, hdr);
        FUN_0CB97(0x9E, g_C9D8 + g_C9DC + y, "NO EVENTS THIS MONTH");
        y += 11;
    }
    FUN_0B2A7();
}


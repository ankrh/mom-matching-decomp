/*
   FUN_596A8: builds the seven tax-rate rows ("0 gold, 0% unrest" .. "3 gold, 75% unrest"), marks the player g_BD8C's current rate g_9ECA f_58 (capped at 6) with g_3838, shows them with FUN_CF89D titled " Tax Per Population " and stores the choice in f_58 unless it is -1.
   FUN_5A027: draws a player's history graph between the specified turns, using the player's color and clamping its vertical position to 22.
 */
#include "MOM.H"
void far FUN_59350(int p1)
{
    " (F";
    "Surveyor";
    "\035Q";
    "1)";
    "Cartographer";
    "2)";
    "Apprentice";
    "3)";
    "Historian";
    "4)";
    "Astrologer";
    "5)";
    "Chancellor";
    "6)";
    "Tax Collector";
    "7)";
    "Grand Vizier";
    "*";
    "8)";
    "Mirror";
    "9)";
    "Select An Advisor";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_596A8(void)
{
    int choice;
    char gold[10];
    char unrest[10];
    char *labels[13];
    char buf[13][30];
    register int i;
    register int rate;

    FUN_06637(gold, " gold,");
    FUN_06637(unrest, "% unrest");
    rate = g_9ECA[g_BD8C].f_58;
    FUN_06637(buf[0], "0");
    FUN_065FE(buf[0], gold);
    FUN_065FE(buf[0], "\x1d;");
    FUN_065FE(buf[0], "0");
    FUN_065FE(buf[0], unrest);
    FUN_06637(buf[1], ".5");
    FUN_065FE(buf[1], gold);
    FUN_065FE(buf[1], "\x1d" "6");
    FUN_065FE(buf[1], "10");
    FUN_065FE(buf[1], unrest);
    FUN_06637(buf[2], "1");
    FUN_065FE(buf[2], gold);
    FUN_065FE(buf[2], "\x1d" "4");
    FUN_065FE(buf[2], "20");
    FUN_065FE(buf[2], unrest);
    FUN_06637(buf[3], "1.5");
    FUN_065FE(buf[3], gold);
    FUN_065FE(buf[3], "\x1d" "4");
    FUN_065FE(buf[3], "30");
    FUN_065FE(buf[3], unrest);
    FUN_06637(buf[4], "2");
    FUN_065FE(buf[4], gold);
    FUN_065FE(buf[4], "\x1d" "4");
    FUN_065FE(buf[4], "45");
    FUN_065FE(buf[4], unrest);
    FUN_06637(buf[5], "2.5");
    FUN_065FE(buf[5], gold);
    FUN_065FE(buf[5], "\x1d" "4");
    FUN_065FE(buf[5], "60");
    FUN_065FE(buf[5], unrest);
    FUN_06637(buf[6], "3");
    FUN_065FE(buf[6], gold);
    FUN_065FE(buf[6], "\x1d" "4");
    FUN_065FE(buf[6], "75");
    FUN_065FE(buf[6], unrest);
    if (rate > 6)
        rate = 6;
    for (i = 0; i < 7; i++) {
        if (i == rate)
            FUN_065FE(buf[i], g_3838);
        labels[i] = buf[i];
    }
    FUN_06637(buf[7], g_37C3);
    labels[7] = buf[7];
    FUN_7B64A();
    choice = FUN_CF89D(7, labels, 0, " Tax Per Population ");
    FUN_1A147();
    if (choice != -1)
        g_9ECA[g_BD8C].f_58 = choice;
    FUN_BC4A0();
}

void far FUN_599B1(void)
{
    "RELOAD";
    "\033";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_59AA4(void)
{
    "January";
    "February";
    "March";
    "April";
    "May";
    "June";
    "July";
    "August";
    "September";
    "October";
    "November";
    "December";
    "History Of Wizards Power";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_5A027(int player, int end, int start)
{
    int oldx, x, y, limit, n;
    unsigned char colors[5];
    register int i, oldy;

    colors[0] = 0xac;
    colors[1] = 0xd8;
    colors[2] = 0x7c;
    colors[3] = 0xc9;
    colors[4] = 0xd3;
    limit = end;
    n = 0;
    for (i = start; i < limit; i++) {
        x = n + 16;
        y = 181 - (unsigned char)g_9ECA[player].f_362[i];
        if (y < 22) y = 22;
        if (i > start) {
            FUN_0BB1E(oldx, oldy, x, y, colors[g_9ECA[player].f_16]);
            oldx = x;
            oldy = y;
        } else {
            oldx = 16;
            oldy = 181 - (unsigned char)g_9ECA[player].f_362[0];
            if (oldy < 22) oldy = 22;
        }
        n++;
    }
}

void far FUN_5A0F5(void)
{
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_5A213(void)
{
    "Current Status Of Wizards";
    "Army";
    "Strength";
    "Magic";
    "Spell";
    "Research";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0);
}

void far FUN_5A539(void)
{
    "N";
    "C";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_5A6F0(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0);
}

void far FUN_5A906(void)
{
    "Neutral";
    "Arcanus";
    "Myrror";
    " Plane";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_5B0A0(void)
{
    "Do you wish to allow the Grand Vizier to select what buildings your cities create?";
    __emit__(PAD16, PAD16, 0, 0, 0, 0);
}


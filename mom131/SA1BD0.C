/*
 * FUN_A1BD0 initializes resources for the HIRE screen.
 * FUN_A1C40 draws the merchant's offer: an item for sale and its price in gold.
 */
#include "MOM.H"
void far FUN_A1BD0(void)
{
    FUN_4A5D0();
    FUN_1278A();
    FUN_44927();
    FUN_1291A();
    FUN_12778();
    g_C9E8 = FUN_08283("HIRE", 2, g_998E);
    g_C9E6 = FUN_08283("HIRE", 1, g_998E);
    g_C8DC = FUN_07E1C(g_998E, 1200);
    g_CA36 = FUN_07E1C(g_998E, 30);
}

void far FUN_A1C40(void)
{
    int x;
    int y;
    char buf[30];
    x = 5;
    y = 15;
    FUN_61E5C();
    FUN_617FC(g_C9E0, g_C8DC, g_CA36);
    FUN_1295D();
    FUN_13913(x, y, g_C9E8);
    FUN_06637(g_C7FC, "A merchant arrives and offers a magic ");
    FUN_08211(buf, 0, (struct s_912C far *)&g_9136[g_C9E0]);
    FUN_065FE(g_C7FC, buf);
    FUN_065FE(g_C7FC, " for sale.  The price is only ");
    FUN_05CD0(g_C9EE, buf, 10);
    FUN_065FE(g_C7FC, buf);
    FUN_065FE(g_C7FC, " gold pieces.");
    FUN_0C701(0xA3);
    FUN_0C54E(4, 4, 0, 0);
    FUN_0C62F(0xFD);
    FUN_0E3D1(x + 0x39, y + 9, 0xB6, g_C7FC, 0);
    FUN_152D2(x + 0x0E, y + 0x41, g_C8DC);
}

void far FUN_A1D62(void)
{
    "Buy";
    "Reject";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A1EB4(void)
{
    "NAMES";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_A1F6E(void)
{
    "Hero for Hire: ";
    " gold";
    "Hero Summoned";
    "Champion Summoned";
    "A prisoner asks to join your army";
    "Name Your Hero";
    "Hire";
    "Accept";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

int far FUN_A2144(int p1, int p2, int p3)
{
    "H";
    "A";
    "hlpentry";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A26A2(void)
{
    "Mercenary for Hire: ";
    " Mercenaries for Hire: ";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_A27A1(int p1, int p2, int p3, int p4)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A2A35(int p1, int p2, int p3)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}


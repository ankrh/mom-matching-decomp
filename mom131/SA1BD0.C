/*
 * FUN_A1BD0 initializes resources for the HIRE screen.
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
    "A merchant arrives and offers a magic ";
    " for sale.  The price is only ";
    " gold pieces.";
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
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


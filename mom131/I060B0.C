/*
 * FUN_I06559: loads entries 34, 35, and 36 of special2.LBX into globals.
 * FUN_I06594: allocates buffers and loads item power data and spell screen resources.
 */
#include "MOM.H"
void far FUN_I060BB(void)
{
    "CONFIG.MOM";
    "Run INSTALL to configure MASTER OF MAGIC.\012\012";
    "rb";
    "Initializing Roland Drivers...$";
    "SAVE";
    ".GAM";
    "MAGIC.SET";
    "wb";
    "FONTS.LBX";
    "RESOURCE.LBX";
    "SPEcial2.LBX";
    "SPELLDAT.LBX";
    "ITEMS.LBX";
    "ITEMDATA.LBX";
    "r+";
    "special2.LBX";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I06559(void)
{
    g_I1F88 = ((int (far *)(char *, int))FUN_0824A)("special2.LBX", 34);
    g_I1F84 = ((int (far *)(char *, int))FUN_0824A)("special2.LBX", 35);
    g_I1F82 = ((int (far *)(char *, int))FUN_0824A)("special2.LBX", 36);
}

void far FUN_I06594(void)
{
    int temp;
    register int i;
    g_I1C06 = FUN_07AD2(0x7da);
    g_I1C04 = FUN_I0CFD1(0x88);
    g_I1C02 = FUN_I0CFD1(0x88);
    g_I1C00 = FUN_I0CFD1(0x14);
    g_I1BFE = FUN_I0CFD1(0x14);
    g_I1BFC = FUN_I0CFD1(0x82);
    FUN_08C3F("ITEMPOW.LBX", 0, (char *)g_I1C06, 0, 0x43, 0x1e);
    temp = FUN_08266("SPELLSCR.LBX", 13, g_998E);
    FUN_1278A();
    FUN_13913(0, 0, temp);
    FUN_0F818();
    FUN_1291A();
    FUN_12778();
    g_I1D26 = FUN_08266("SPELLSCR.LBX", 24, g_998E);
    for (i = 0; i < 10; i++)
        g_I1C00[i] = FUN_08283("SPELLSCR.LBX", i + 14, g_998E);
    for (i = 0; i < 10; i++)
        g_I1BFE[i] = FUN_08283("SPELLSCR.LBX", i + 25, g_998E);
    g_I1C70 = FUN_08283("SPELLSCR.LBX", 35, g_998E);
    g_I1C6E = FUN_08283("SPELLSCR.LBX", 36, g_998E);
    g_I1BFA = FUN_08283("SPELLSCR.LBX", 37, g_998E);
    for (i = 0; i < 4; i++)
        g_I1BF2[i] = FUN_08283("SPELLSCR.LBX", i + 38, g_998E);
    g_I1CFE = FUN_08283("SPELLSCR.LBX", 43, g_998E);
    g_I1CFC = FUN_08283("SPELLSCR.LBX", 44, g_998E);
    g_I1D1C = FUN_07E1C(g_998E, 30);
    g_I1D22 = 0;
}

void far FUN_I0676A(void)
{
    " x";
    "Cost: ";
    "Item #";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I06E5D(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I07201(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I072FE(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_I07364(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_I0765C(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I07E0F(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08202(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_I084D9(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08635(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08875(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_I08BCC(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08C29(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08C8D(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08D1D(void)
{
    __emit__(PAD16, 0, 0, 0, 0);
}

void far FUN_I08D36(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08D45(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08D54(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08D63(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_I08DEE(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_I08E26(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_I08E5D(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0);
}

void far FUN_I08E85(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0);
}

void far FUN_I08EAD(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_I09202(void)
{
}

void far FUN_I09207(void)
{
}

void far FUN_I0920C(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0);
}

void far FUN_I09218(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_I0928E(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}


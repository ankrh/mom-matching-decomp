/*
 * FUN_I06559: loads entries 34, 35, and 36 of special2.LBX into globals.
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
    "ITEMPOW.LBX";
    "SPELLSCR.LBX";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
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


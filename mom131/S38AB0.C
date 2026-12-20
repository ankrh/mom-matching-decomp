/*
 * FUN_38BA0 scales each table entry's word into its byte field, using a divisor based on its index.
 * FUN_38BEE loads the terrain graphics and tables (TERRAIN.LBX, TERRSTAT) and the MAPBACK.LBX map-screen pictures into their globals.
 */
#include "MOM.H"
void far FUN_38AB0(void)
{
    "MAIN.LBX";
    "BACKGRND.LBX";
    "UNITS1.LBX";
    "UNITS2.LBX";
    "UNITVIEW.LBX";
    "SPECIAL.LBX";
    "SPECIAL2.LBX";
    "ITEMS.LBX";
    "CHRIVER.LBX";
    "ITEMISC.LBX";
    "CITYSCAP.LBX";
    "MAPBACK.LBX";
    "CMBMAGIC.LBX";
    "CMBTCITY.LBX";
    "CITYWALL.LBX";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_38BA0(void)
{
    register int i;
    for (i = 0; i < g_912C[201].f_20.w; i++) {
        if (i < 35)
            g_019C[i].f_0C = g_019C[i].f_0A / 100;
        else
            g_019C[i].f_0C = g_019C[i].f_0A / 50;
    }
}

/* FUN_0824A is defined void but returns FUN_08361's result in AX (as in S23F10.C) */
#define LBX_LOAD ((int (far *)(char *, int))FUN_0824A)

void far FUN_38BEE(void)
{
    int h;
    register int i;

    g_CC22 = (unsigned char (far *)[2])FUN_07F20(LBX_LOAD("TERRAIN.LBX", 1));
    g_CB60 = FUN_07B8F(70);
    g_9CA8 = (unsigned char far *)FUN_07F20(LBX_LOAD("TERRAIN.LBX", 2));
    g_CC28 = FUN_0992F("TERRAIN.LBX", 1);
    h = FUN_082A0("TERRSTAT", 1, 0, 1, 196);
    g_9CE0[0] = (char far *)FUN_07F20(h);
    for (i = 1; i < 14; i++)
        g_9CE0[i] = g_9CE0[i - 1] + 14;
    for (i = 1; i < 15; i++)
        g_CC02[i] = LBX_LOAD(g_299F, i - 1);
    for (i = 0; i < 6; i++)
        g_CB92[i] = LBX_LOAD("MAPBACK", i + 14);
    g_CBD8 = LBX_LOAD("MAPBACK", 20);
    g_CBDA = LBX_LOAD("MAPBACK", 21);
    g_CBD4 = LBX_LOAD("MAPBACK", 69);
    g_CBD6 = LBX_LOAD("MAPBACK", 70);
    g_CBC4 = LBX_LOAD("MAPBACK", 71);
    g_CBC6 = LBX_LOAD("MAPBACK", 74);
    g_CBC8 = LBX_LOAD("MAPBACK", 72);
    g_CBCA = LBX_LOAD("MAPBACK", 73);
    g_CBCC = LBX_LOAD("MAPBACK", 71);
    g_CBCE = LBX_LOAD("MAPBACK", 74);
    g_CBD0 = LBX_LOAD("MAPBACK", 75);
    for (i = 1; i < 10; i++)
        g_CB6E[i] = LBX_LOAD("MAPBACK", i + 77);
    g_CB6C = LBX_LOAD("MAPBACK", 76);
    g_CB6A = LBX_LOAD("MAPBACK", 77);
    g_CB68 = LBX_LOAD("MAPBACK", 87);
    g_CB8E = LBX_LOAD("MAPBACK", 88);
    g_CBC2 = LBX_LOAD("MAPBACK", 45);
    for (i = 0; i < 8; i++)
        (&g_CBB2)[i] = LBX_LOAD("MAPBACK", i + 46);
    g_CBB0 = LBX_LOAD("MAPBACK", 54);
    for (i = 0; i < 8; i++)
        (&g_CBA0)[i] = LBX_LOAD("MAPBACK", i + 55);
    g_CB90 = FUN_07B8F(24);
    for (i = 0; i < 5; i++)
        g_CB82[i] = LBX_LOAD("MAPBACK", i + 63);
    g_BD80 = LBX_LOAD("MAPBACK", 89);
    g_CB62 = LBX_LOAD("MAPBACK", 90);
    g_CB64 = LBX_LOAD("MAPBACK", 91);
    g_CB66 = LBX_LOAD("MAPBACK", 92);
    g_CB5E = LBX_LOAD("MAPBACK", 93);
}

void far FUN_38F16(void)
{
}

void far FUN_38F1B(void)
{
    "MAIN";
    "BACKGRND";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_392B5(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_3959F(void)
{
}

void far FUN_395A4(void)
{
}

void far FUN_395A9(void)
{
}

void far FUN_395AE(void)
{
}

void far FUN_395B3(void)
{
}

void far FUN_395B8(void)
{
}

void far FUN_395BD(void)
{
    "SOUNDFX";
    __emit__(PAD16, PAD16, 0, 0, 0);
}

void far FUN_395E5(void)
{
}

void far FUN_395EA(void)
{
}

void far FUN_395EF(void)
{
    "SPELLDAT.LBX";
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3961C(void)
{
    "BUILDDAT.LBX";
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_39649(void)
{
}

void far FUN_3964E(void)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_39665(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_39679(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3968D(void)
{
    "UNITS1";
    "UNITS2";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_396EF(void)
{
    "CMBMAGIC";
    "CMBTCITY";
    "CHRIVER";
    "CITYWALL";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(0, 0);
}

void far FUN_39AF6(void)
{
}

void far FUN_39AFB(void)
{
    "CITYSCAP";
    "UNITVIEW";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A11B(void)
{
}

void far FUN_3A120(void)
{
    "SPECIAL";
    "SPECIAL2";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A3D2(void)
{
    "ITEMS";
    "ITEMISC";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A5A6(void)
{
    "special2";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A631(void)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A64E(void)
{
    __emit__(PAD16);
}

void far FUN_3A663(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A674(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_3A681(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}


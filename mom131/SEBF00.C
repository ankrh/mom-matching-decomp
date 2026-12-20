/* FUN_EC474: draws the screen and highlights the selected control.
 * FUN_EC64B: loads help entry 27 of hlpentry.lbx into g_BB7A and shows it.
 * FUN_EC67E: initializes game state and clears per-player and record entries.
 */
#include "MOM.H"
void far FUN_EBF00(void)
{
    "LOAD.LBX";
    "SAVE";
    ".GAM";
    "\033";
    "MAGIC.EXE";
    "JENNY";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_EC474(void)
{
    int x, y;
    char colors[2];
    int selected, i;
    colors[0] = 0x22;
    colors[1] = 0x2b;
    selected = FUN_1A2DA();
    x = 0x2b;
    y = 0xab;
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13f, 0xc7, 0);
    FUN_13913(0, 0, g_C9CA);
    FUN_0B9E0(0x2a, 0xaa, 0xa0, 0xb8, 0);
    FUN_0B9E0(0xab, 0xaa, 0x10f, 0xb8, 0);
    for (i = 0; i < g_C9BE; i++)
        FUN_13913(x, g_C99C[i] * 15 + 0x2f, g_C9C2);
    if (selected == g_C9AE) FUN_13913(0x2c, 0xac, g_C9C8);
    else FUN_13913(0x2b, 0xab, g_C9C8);
    if (selected == g_C980) FUN_13913(0xad, 0xac, g_C9C0);
    else FUN_13913(0xac, 0xab, g_C9C0);
    if (g_C9B2 >= 0) {
        if (selected == g_C9B6) FUN_13913(0x54, 0xac, g_C9C6);
        else FUN_13913(0x53, 0xab, g_C9C6);
    } else FUN_13913(0x53, 0xab, g_C9BA);
    if (g_C9B4 >= 0) {
        if (selected == g_C9AC) FUN_13913(0x7b, 0xac, g_D496);
        else FUN_13913(0x7a, 0xab, g_D496);
    } else FUN_13913(0x7a, 0xab, g_C99A);
    if (selected == g_C9B0) FUN_13913(0xe8, 0xac, g_C9C4);
    else FUN_13913(0xe7, 0xab, g_C9C4);
    FUN_0C6BD(0, colors);
    FUN_0CA11(0xa0, 0xc1, "Copyright  Simtex Software, 1995   V1.31");
}

void far FUN_EC64B(void)
{
    FUN_08C3F("hlpentry.lbx", 27, (char *)g_BB7A, 0, 6, 10);
    FUN_1A130(g_BB7A, 27);
}

void far FUN_EC67E(void)
{
    int i;
    g_BD8C = 0;
    g_9C8E = 0;
    FUN_C2D99();
    FUN_38820();
    FUN_98A30();
    FUN_BFDD7();
    FUN_C1A08();
    FUN_95A5C();
    g_999C = 0;
    FUN_45064();
    FUN_3A631();
    FUN_C56FA();
    FUN_46070();
    FUN_46509();
    FUN_788C0();
    if (g_BD96 == 0) g_BDAE = 0;
    for (i = 0; i < 100; i++)
        ((struct s_9C90 far *)g_9C90)[i].f_00 = -1;
    g_6F76 = -1;
    FUN_CD798();
    FUN_CD965();
    for (i = 0; i < g_BD9C; i++) g_8FAA[i] = 0;
    g_912A = 0;
    for (i = 0; i < g_BD9C; i++)
        if (g_9ECA[i].f_482[6] > 0) g_912A = i + 1;
}


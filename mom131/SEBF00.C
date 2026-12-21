/* FUN_EBF00: runs the load-game screen: lists SAVE1-8.GAM slots, then loads a save, quits to MAGIC.EXE, opens settings or starts a new game.
 * FUN_EC474: draws the screen and highlights the selected control.
 * FUN_EC64B: loads help entry 27 of hlpentry.lbx into help_regions and shows it.
 * FUN_EC67E: initializes game state and clears per-player and record entries.
 */
#include "MOM.H"
int g_D496;
void far FUN_EBF00(void)
{
    int done, j, esc, input, x, drawn, load;
    int fields[8];
    char name[16];
    char num[16];
    char ffblk[20];
    int i, y;
    load = 0;
    g_C9B8 = 1;
    if (g_60E0 != 3) {
        FUN_06E38();
        FUN_0B9E0(0, 0, 0x13f, 0xc7, 0);
        FUN_12778();
        FUN_0B9E0(0, 0, 0x13f, 0xc7, 0);
        FUN_1278A();
        FUN_0F19E(1, -1);
    } else if (g_60E0 != 3) g_60E0 = -1;
    g_C9CA = FUN_08266("LOAD.LBX", 0, g_998E);
    g_C9C8 = FUN_08283("LOAD.LBX", 2, g_998E);
    g_C9C6 = FUN_08283("LOAD.LBX", 1, g_998E);
    g_D496 = FUN_08283("LOAD.LBX", 3, g_998E);
    g_C9C4 = FUN_08283("LOAD.LBX", 4, g_998E);
    g_C9BA = FUN_08283("LOAD.LBX", 6, g_998E);
    g_C99A = FUN_08283("LOAD.LBX", 7, g_998E);
    g_C9C2 = FUN_08283("LOAD.LBX", 9, g_998E);
    g_C9BC = FUN_08283("LOAD.LBX", 10, g_998E);
    g_C9C0 = FUN_08283("LOAD.LBX", 12, g_998E);
    g_C9BE = 0;
    for (i = 1; i < 9; i++) {
        strcpy(name, "SAVE");
        itoa(i, num, 10);
        strcat(name, num);
        strcat(name, ".GAM");
        if (FUN_074B0(name, ffblk) != 0) {
            g_C99C[g_C9BE] = i - 1;
            g_C9BE++;
        } else g_C99C[g_C9BE] = -1;
    }
    done = 0;
    g_C9B2 = -1;
    g_C9B4 = -1;
    drawn = 0;
    x = 0x2b;
    y = 0xab;
    FUN_181FC(1, &load_screen_mouse_region);
    FUN_1E9D3();
    esc = FUN_1DF57("\033");
    g_C9AE = FUN_1DCC9(x, y, x + 0x27, y + 0xd, "", -1);
    g_C9B6 = FUN_1DCC9(x + 0x28, y, x + 0x4e, y + 0xd, "", -1);
    g_C9AC = FUN_1DCC9(0x7a, y, 0x9f, y + 0xd, "", -1);
    g_C9B0 = FUN_1DCC9(0xe7, y, 0x10e, y + 0xd, "", -1);
    g_C980 = FUN_1DCC9(0xac, y, 0xe5, y + 0xd, "", -1);
    FUN_0DE88(3, 1, 3);
    for (i = 0; i < 8; i++)
        fields[i] = FUN_1D1D7(x, i * 15 + 0x2f, 0x104, g_BDDE[i], 0x13, 0, g_C9BC, -1);
    g_C9B2 = -1;
    done = 0;
    FUN_224B9(FUN_EC474, 1);
    FUN_EC64B();
    while (done == 0) {
        input = FUN_1FC38();
        FUN_07246();
        for (i = 0; i < 8; i++) {
            if (fields[i] == input) {
                g_C9B4 = i;
                g_C9B2 = -1;
                for (j = 0; j < g_C9BE; j++)
                    if (g_C99C[j] == i) g_C9B2 = i;
            }
        }
        if (input == g_C9AE) {
            g_60E0 = -1;
            FUN_07241();
            FUN_37F90(8);
            FUN_076FA("MAGIC.EXE", "JENNY", "", "");
            done = 1;
        }
        if (input == g_C9B0 || input == esc) {
            g_60E0 = -1;
            done = 1;
        }
        if (input == g_C9B6 && g_C9B2 >= 0) {
            g_60E0 = -1;
            FUN_1A147();
            FUN_38388(g_C9B2);
            load = 1;
            done = 1;
        }
        if (input == g_C9AC && g_C9B4 >= 0) {
            g_60E0 = -1;
            FUN_37F90(g_C9B4);
            done = 1;
        }
        if (input == g_C980) {
            g_60E0 = 2;
            FUN_9FE90();
            done = 1;
        }
        if (done == 0) {
            FUN_EC474();
            FUN_225C1();
            if (g_C9B8 != 0 && drawn == 0) {
                FUN_127E3();
                if (g_60E0 != 3) FUN_06E70();
                drawn = 1;
            }
            FUN_0726C(1);
        }
    }
    FUN_1E9D3();
    FUN_22515();
    FUN_1A147();
    if (g_60E0 == -1) g_9990 = 5;
    if (g_9990 == 5) {
        g_9C8E = 2;
        FUN_06E38();
        FUN_0B9E0(0, 0, 0x13f, 0xc7, 0);
        FUN_12778();
        FUN_0B9E0(0, 0, 0x13f, 0xc7, 0);
        FUN_1278A();
        FUN_0F19E(0, -1);
        FUN_0F3BB(0, 0xff);
        FUN_0F29D();
        FUN_0F4D3(0xc6, 0x28, 0, 0, 0x3f, 0, 0, 1);
    }
    if (load == 1) FUN_EC67E();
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
    FUN_08C3F("hlpentry.lbx", 27, (char *)help_regions, 0, 6, 10);
    FUN_1A130(help_regions, 27);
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
    if (g_BD96 == 0) random_events_enabled = 0;
    for (i = 0; i < 100; i++)
        path_cache[i].start_x = -1;
    g_6F76 = -1;
    FUN_CD798();
    FUN_CD965();
    for (i = 0; i < num_players; i++) g_8FAA[i] = 0;
    g_912A = 0;
    for (i = 0; i < num_players; i++)
        if (wizard_records[i].enchantments[6] > 0) g_912A = i + 1;
}


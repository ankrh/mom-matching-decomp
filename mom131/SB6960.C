/*
   FUN_B6960: loads a screen's pictures from the g_6C4A/g_6C53 files (background, a picture by
   record a's f_03 or a's special value, one by g_9ECA[b].f_00), draws it and shows it.
   FUN_B6AFF: draws that screen's pictures (g_CA38 raised by g_CA14 while it is below 30) and
   prints a caption by g_CA2C: a unit type's name with g_6C5B, or one of three fixed texts.
   FUN_B6C92: plays item b + 13 of the g_6C94 file, sets that screen up for a and c and redraws
   it for 130 or 40 frames (by g_BDBC) or until the key FUN_1DCC9 set up is pressed.
   FUN_B6DD9: draws picture 73 of the g_6C9A file and two captions: g_0156's text by
   g_9CBC[g_CA50].f_13 with that record's name, and g_9ECA[b]'s name (or g_6CA8) with g_912C[a]'s.
   FUN_B6F75: draws FUN_C60EB's picture for g_CA50, then labels each g_92B0 entry whose g_BF90
   value is g_CA2C: a g_009A text (f_00 >= 100), or g_938C[f_00], with g_6CBA first if
   g_9CBC[g_CA50].f_1F[f_00] is 2.
 */
#include "MOM.H"

void far FUN_B6960(int a, int b)
{
    int pic;
    int handle;

    if (a < 0) {
        pic = 15;
    } else {
        pic = g_01A6[a].f_03;
    }
    pic = pic + 46;
    FUN_07CC2(g_998E);
    g_CA3C = FUN_08283(g_6C4A, 9, g_998E);
    handle = FUN_08283(g_6C4A, pic, g_998E);
    FUN_138DC(handle);
    FUN_1278A();
    FUN_44927();
    FUN_13913(30, 42, g_CA3C);
    FUN_1291A();
    FUN_07CF0(g_998E);
    FUN_07CC2(g_998E);
    g_CA3E = FUN_08283(g_6C4A, 10, g_998E);
    g_CA3A = FUN_08283(g_6C4A, 11, g_998E);
    if (a > 0) {
        g_CA38 = FUN_08283(g_6C53, a - g_912C[201].f_20.w, g_998E);
    } else {
        if (a == -1) {
            g_CA38 = FUN_08283(g_6C53, 46, g_998E);
        }
        if (a == -2 || a == -20) {
            g_CA38 = FUN_08283(g_6C53, 45, g_998E);
        }
        if (a == -3 || a == -30) {
            g_CA38 = FUN_08283(g_6C53, 44, g_998E);
        }
    }
    g_CA54 = FUN_08283(g_6C4A, g_9ECA[b].f_00 + 46, g_998E);
    handle = FUN_08283(g_6C4A, pic, g_998E);
    FUN_138DC(handle);
    FUN_0F818();
}

void far FUN_B6AFF(void)
{
    register int x;
    register int y;

    x = 30;
    y = 42;
    FUN_1295D();
    FUN_0B250(x + 7, y + 8, 319, 199);
    FUN_13A01(x + 8, y + 3, g_CA54);
    FUN_13913(x + 55, y + 54, g_CA3E);
    FUN_0B250(0, 0, 319, y + 105);
    if (g_CA14 < 30 && g_BDBC == 1 && g_CA50 == 0) {
        FUN_13A01(x + 76, y + 110 - g_CA14 * 3, g_CA38);
    } else {
        FUN_13A01(x + 76, y + 18, g_CA38);
    }
    FUN_13913(x + 64, y + 80, g_CA3A);
    FUN_0C62F(16);
    FUN_0C54E(4, 4, 0, 0);
    FUN_0C701(190);
    if (g_CA2C > 0) {
        FUN_06637(g_C7FC, g_019C[g_912C[g_9EF8[g_CA50].f_24].f_20.w].f_00);
        FUN_065FE(g_C7FC, g_6C5B);
    } else if (g_CA2C == -1) {
        FUN_06637(g_C7FC, g_6C65);
    } else if (g_CA2C > -10) {
        FUN_06637(g_C7FC, g_6C74);
    } else {
        FUN_06637(g_C7FC, g_6C82);
    }
    FUN_0CA11(x + 90, y + 117, g_C7FC);
}

void far FUN_B6C92(int a, int b, int c)
{
    int done_key;
    int key;
    int limit;

    FUN_24A57();
    g_9134 = FUN_08266(g_6C94,b + 13, g_9390);
    if (g_BDA0 == 1) {
        FUN_2467B(g_9134);
    }
    g_CA14 = 0;
    g_CA50 = c;
    g_CA2C = a;
    FUN_4A5D0();
    FUN_B16B3();
    FUN_B6960(a, c);
    FUN_224B9(37, 1096, 2);
    g_9C8E = 3;
    FUN_1E9D3();
    done_key = FUN_1DCC9(0, 0, 319, 199, g_6C52, -1);
    if (g_BDBC == 1) {
        limit = 130;
    } else {
        limit = 40;
    }
    g_CA4C = 0;
    for (g_CA14 = 0; g_CA14 < limit && g_CA4C == 0; g_CA14++) {
        FUN_07246();
        key = FUN_1FC38();
        if (key == done_key) {
            g_CA4C = 1;
        }
        FUN_1278A();
        FUN_B6AFF();
        FUN_06DC3();
        FUN_0726C(2);
        g_9C8E = 0;
    }
    FUN_22515();
    FUN_B16CC();
    FUN_24A57();
    FUN_07CF0(g_998E);
    FUN_45064();
    FUN_181FC(1, c == 0 ? 238 : 262);
}

void far FUN_B6DD9(int a, int b)
{
    char name[26];

    FUN_127E3();
    g_946C = FUN_08266(g_6C9A, 73, g_998E);
    FUN_1278A();
    FUN_13913(53, 38, g_946C);
    FUN_0C62F(17);
    FUN_0C54E(5, 5, 0, 0);
    FUN_06637(g_C7FC, g_0156[g_9CBC[g_CA50].f_13]);
    FUN_065FE(g_C7FC, g_6CA3);
    FUN_08211(name, 0, (struct s_912C far *)&g_9CBC[g_CA50]);
    FUN_065FE(g_C7FC, name);
    FUN_0CA11(160, 44, g_C7FC);
    FUN_0C62F(17);
    FUN_0C54E(4, 4, 0, 0);
    FUN_0C701(24);
    if (b == 0) {
        FUN_06637(g_C7FC, g_6CA8);
    } else {
        FUN_06637(g_C7FC, g_9ECA[b].f_01);
        FUN_065FE(g_C7FC, g_6CB2);
    }
    FUN_08211(name, 0, &g_912C[a]);
    FUN_065FE(g_C7FC, name);
    FUN_0CA11(160, 164, g_C7FC);
    FUN_1291A();
    FUN_07AAB();
    g_BF90 = FUN_07AD2(144);
}

void far FUN_B6F75(void)
{
    int x;
    int y;
    int i;

    x = 53;
    y = 38;
    FUN_1295D();
    FUN_C60EB(g_CA50, x + 5, y + 27, g_CA52, g_CA52);
    for (i = 0; i < g_BF8E; i++) {
        if (((int *)g_BF90)[i] == g_CA2C) {
            FUN_0C5D5(1, 0, 0, 0);
            FUN_0C701(8);
            if (g_92B0[i].f_00 >= 100) {
                FUN_0CA11(g_92B0[i].f_0A, g_92B0[i].f_0C, g_009A[g_92B0[i].f_00]);
            } else if (g_9CBC[g_CA50].f_1F[g_92B0[i].f_00] == 2) {
                FUN_0C5D5(1, 2, 0, 0);
                FUN_0C701(166);
                FUN_0CA11(g_92B0[i].f_0A, g_92B0[i].f_0C, g_6CBA);
                FUN_0C88F(g_92B0[i].f_0A, g_92B0[i].f_0C + 6, &g_938C[g_92B0[i].f_00]);
            } else {
                FUN_0C88F(g_92B0[i].f_0A, g_92B0[i].f_0C, &g_938C[g_92B0[i].f_00]);
            }
        }
    }
}

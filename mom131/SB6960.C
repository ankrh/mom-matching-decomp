/*
   FUN_B6960: loads a screen's pictures from the g_6C4A/g_6C53 files (background, a picture by
   record a's f_03 or a's special value, one by g_9ECA[b].f_00), draws it and shows it.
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

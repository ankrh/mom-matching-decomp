/*
   FUN_77093: draws six pictures at fixed screen spots, picked by g_C432, the state of unit g_C582
              and g_C7C6, and calls FUN_13D2C(picture, 0) on some of them first.
   FUN_7724C: prints wizard g_BD8C's f_1E and f_22E with three labels, then FUN_84EAD(g_BD8C)
              in tenths as "N.Nx" (label texts are guesses; only their lengths are known).
 */
#include "MOM.H"

void far FUN_77093(void)
{
    if (g_C432 == 1) {
        FUN_13D2C(g_C57A, 0);
        FUN_13913(0xAA, 0xB2, g_C57A);
        FUN_13913(0x90, 0xA8, g_C42E);
        FUN_13913(0xAA, 0xA8, g_C42C);
        FUN_13913(0xAA, 0xBC, g_C42A);
        FUN_13913(0x90, 0xB2, g_C424);
        FUN_13913(0x90, 0xBC, g_C426);
    } else {
        if ((g_922A[g_C582].f_07 > 0
             && (g_922A[g_C582].f_40 >= 3 || FUN_7458C(g_C582) == 1
                 || g_922A[g_C582].f_41 > 0))
            || g_C438 == 1) {
            FUN_13D2C(g_C580, 0);
            FUN_13913(0x90, 0xA8, g_C580);
        } else {
            FUN_13913(0x90, 0xA8, g_C42E);
        }
        FUN_13D2C(g_C57E, 0);
        FUN_13913(0xAA, 0xA8, g_C57E);
        FUN_13D2C(g_C57C, 0);
        FUN_13913(0xAA, 0xBC, g_C57C);
        if (g_C7C6 > 0) {
            FUN_13D2C(g_C576, 0);
            FUN_13913(0x90, 0xB2, g_C576);
        } else {
            FUN_13913(0x90, 0xB2, g_C424);
        }
        FUN_13D2C(g_C57A, 0);
        FUN_13913(0xAA, 0xB2, g_C57A);
        FUN_13D2C(g_C578, 0);
        FUN_13913(0x90, 0xBC, g_C578);
    }
}

void far FUN_7724C(void)
{
    char num[6];
    char text[6];
    char colors[4];
    int value;

    colors[0] = 0xE3;
    colors[1] = 0xF3;
    FUN_0C6BD(0, colors);
    FUN_0C62F(0xE3);
    FUN_0C54E(0, 0x0F, 0, 0);
    FUN_0CA4C(0xEC, 0xAC, g_9EF8[g_BD8C].f_1E);
    FUN_0CC63(0xC8, 0xAC, "Gold: ");
    FUN_0CA4C(0xEC, 0xB5, g_9EF8[g_BD8C].f_22E);
    FUN_0CC63(0xC8, 0xB5, "Mana:");
    value = FUN_84EAD(g_BD8C);
    FUN_05CD0(value, num, 10);
    FUN_0CC63(0xC8, 0xBE, "Rate:");
    if (value < 10) {
        text[0] = '0';
        text[1] = '.';
        text[2] = num[0];
        text[3] = 'x';
        text[4] = 0;
    } else {
        text[0] = num[0];
        text[1] = 'x';
        text[2] = 0;
        if (num[1] != '0') {
            text[1] = '.';
            text[2] = num[1];
            text[3] = 'x';
            text[4] = 0;
        }
    }
    FUN_0C9DC(0xEC, 0xBE, text);
}

/* FUN_79F7B: for two players (g_C43E, g_BD8C), fills g_C7C8 entries for each of four
   per-player counts that is positive, then sets g_C7C0 to the larger player's entry count.
   FUN_7A10C: clears g_C7C8's 14 entries, fills them from game state, pads to even, count in g_C7C4. */
#include "MOM.H"

void far FUN_79F7B(void)
{
    int pass;
    int first;
    register int slot;
    register int player;

    FUN_7A10C();
    g_C7C6 = 0;
    slot = g_C7C4;
    first = 0;
    player = g_C43E;
    for (pass = 0; pass < 2; pass++) {
        if (player < 5) {
            if (g_9EF8[player].f_465 > 0) {
                g_C7C8[slot]->f_00 = g_C58C;
                g_C7C8[slot]->f_02 = 0x26E;
                FUN_06637(g_C7C8[slot]->f_04, g_5863);
                g_C7C6++;
                slot += 2;
            }
            if (g_9EF8[player].f_467 > 0) {
                g_C7C8[slot]->f_00 = g_C58E;
                g_C7C8[slot]->f_02 = 0x26F;
                FUN_06637(g_C7C8[slot]->f_04, g_586B);
                g_C7C6++;
                slot += 2;
            }
            if (g_9EF8[player].f_469 > 0) {
                g_C7C8[slot]->f_00 = g_C592;
                g_C7C8[slot]->f_02 = 0x270;
                FUN_06637(g_C7C8[slot]->f_04, g_5875);
                g_C7C6++;
                slot += 2;
            }
            if ((signed char)g_9EF8[player].f_454[2] > 0) {
                g_C7C8[slot]->f_00 = g_C59E;
                g_C7C8[slot]->f_02 = 0x271;
                FUN_06637(g_C7C8[slot]->f_04, g_5883);
                g_C7C6++;
                slot += 2;
            }
        }
        player = g_BD8C;
        slot = g_C7C4 + 1;
        if (pass == 0) {
            first = g_C7C6;
        }
    }
    g_C7C0 = (g_C7C6 - first > first) ? g_C7C6 - first : first;
}

void far FUN_7A10C(void)
{
    int n;
    int i;

    for (i = 0; i < 14; i++) {
        g_C7C8[i]->f_00 = -1;
    }
    n = 0;
    switch (g_C7B6) {
    case 9:
        g_C7C8[n]->f_00 = g_C5A4;
        g_C7C8[n]->f_02 = 0x264;
        FUN_06637(g_C7C8[n]->f_04, g_5892);
        n++;
        break;
    case 10:
        g_C7C8[n]->f_00 = g_C596;
        g_C7C8[n]->f_02 = 0x265;
        FUN_06637(g_C7C8[n]->f_04, g_58A7);
        n++;
        break;
    case 11:
        g_C7C8[n]->f_00 = g_C5A0;
        g_C7C8[n]->f_02 = 0x266;
        FUN_06637(g_C7C8[n]->f_04, g_58BA);
        n++;
        break;
    }
    switch (g_C7C2) {
    case 0:
        g_C7C8[n]->f_00 = g_C5A6;
        g_C7C8[n]->f_02 = 0x267;
        FUN_06637(g_C7C8[n]->f_04, g_58CE);
        n++;
        break;
    case 1:
        g_C7C8[n]->f_00 = g_C5A2;
        g_C7C8[n]->f_02 = 0x269;
        FUN_06637(g_C7C8[n]->f_04, g_58E0);
        n++;
        break;
    case 2:
        g_C7C8[n]->f_00 = g_C598;
        g_C7C8[n]->f_02 = 0x268;
        FUN_06637(g_C7C8[n]->f_04, g_58F1);
        n++;
        break;
    }
    if (g_9284 == 1) {
        if (g_C7B5 > 0) {
            g_C7C8[n]->f_00 = g_C59C;
            g_C7C8[n]->f_02 = 0x26A;
            FUN_06637(g_C7C8[n]->f_04, g_5901);
            n++;
        }
        if (g_C7B4 > 0) {
            g_C7C8[n]->f_00 = g_C590;
            g_C7C8[n]->f_02 = 0x26B;
            FUN_06637(g_C7C8[n]->f_04, g_5913);
            n++;
        }
    }
    for (i = 0; i < 6; i++) {
        if (g_9EF8[i].f_45E > 0) {
            g_C7C8[n]->f_00 = g_C594;
            g_C7C8[n]->f_02 = 0x26C;
            FUN_06637(g_C7C8[n]->f_04, g_591E);
            n++;
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        if ((signed char)g_9EF8[i].f_454[0] > 0) {
            g_C7C8[n]->f_00 = g_C59A;
            g_C7C8[n]->f_02 = 0x26D;
            FUN_06637(g_C7C8[n]->f_04, g_592A);
            n++;
            break;
        }
    }
    if (n % 2) {
        g_C7C8[n]->f_00 = -1;
        n++;
    }
    g_C7C4 = n;
}

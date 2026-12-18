/*
   FUN_79F7B: for two players (g_C43E, g_BD8C), fills g_C7C8 entries for each of four
   per-player counts that is positive, then sets g_C7C0 to the larger player's entry count.
 */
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
}

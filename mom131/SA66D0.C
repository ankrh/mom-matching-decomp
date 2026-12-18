/*
   FUN_A66D0: fills three ints for record n of g_019C by its f_0F kind (2: 3,5,6; 3: 4,6,6; 1: 2,5,6; else 1,5,6).
   FUN_A6741: for each city (g_9EC2) not covered by player's 0xC7 checks and not the player's own, clears the owner's three g_9EF8 f_58 slots of its f_06 and reports the cleared ones via FUN_7DAF0.
   FUN_A697D: for each city (g_9EC2) not covered by player's 0x4B checks, with f_1C bit 1 set and no 0x4000 f_18 flag, clears the owner's three g_9EF8 f_58 slots of its f_06, reports any cleared via FUN_7DAF0 and calls FUN_96984.
   FUN_A6BD1: spell 0xBB: picks a location (player 0 via FUN_50200 and the chosen city's g_9EC2 coordinates, else FUN_E25A2), runs FUN_A4AEA on each g_9CBC unit there, and on success shows the effect (if visible) and applies it via FUN_A44A0 and FUN_65F71.
   FUN_A6DBA: rolls ten FUN_0FFA8(20) and subtracts the sum, capped at what is left, from player's g_9EF8 f_22E; returns the amount taken.
   FUN_A6E16: player 0 picks a target via FUN_50200(4); on success runs 22 frames of the 0x6A picture effect, then calls FUN_4E9B0 and FUN_BFDD2 on each tile of the 12x10 view at g_BD8A,g_BD88 (x wrapping at 60, rows past 39 skipped); returns the pick result.
   FUN_A6F8F: spell 0x4C: player 0 goes through FUN_B5DC0; others pick a target player and g_912C item via FUN_E1BB3 and, if FUN_0FFA8(250) <= 250*f_22/(FUN_B207C(...)+f_22), move the item's g_9EF8 f_454 flag from the target to the player.
 */
#include "MOM.H"

void far FUN_A66D0(int n, int *out)
{
    if (g_019C[n].f_0F == 2) {
        out[0] = 3;
        out[1] = 5;
        out[2] = 6;
    } else if (g_019C[n].f_0F == 3) {
        out[0] = 4;
        out[1] = 6;
        out[2] = 6;
    } else if (g_019C[n].f_0F == 1) {
        out[0] = 2;
        out[1] = 5;
        out[2] = 6;
    } else {
        out[0] = 1;
        out[1] = 5;
        out[2] = 6;
    }
}

int far FUN_A6741(int player)
{
    char *flags;
    int count;
    int r;
    int owner;
    int n;
    int found[3];
    int list[9];
    int i;
    int j;

    FUN_B79D0(player, 0xC7);
    flags = FUN_07AD2(g_BD92);
    for (j = 0; j < g_BD92; j++) {
        flags[j] = 1;
    }
    for (i = 0; i < g_BD94; i++) {
        r = FUN_A4AEA(0xC7, i, player, 0);
        if (r == 0) {
            FUN_4533A(i, &count, list);
            for (j = 0; j < count; j++) {
                flags[list[j]] = 0;
            }
        }
    }
    for (i = 0; i < g_BD92; i++) {
        if (flags[i] != 1) continue;
        FUN_8EAB9(i, g_9226);
        if (g_9226->f_35 == player) continue;
        if (g_9226->f_1C & 1) continue;
        n = 0;
        owner = g_9EC2[i].f_03;
        if (FUN_98FCB(*g_9226, 0, 4) <= 0) continue;
        if (g_9EC2[i].f_06 > -1) {
            for (j = 0; j < 3; j++) {
                if ((&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j] > -1) {
                    found[n] = (&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j];
                    n++;
                }
                (&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j] = 0;
            }
        }
        g_C306 = 1;
        g_C304 = g_9EC2[i].f_00;
        g_C302 = g_9EC2[i].f_01;
        g_C300 = g_9EC2[i].f_02;
        FUN_96984(i, 0);
        FUN_7DAF0(owner, n, found);
    }
}

int far FUN_A697D(int player)
{
    char *flags;
    int count;
    int r;
    int n;
    int found[3];
    int owner;
    int list[9];
    int i;
    int j;

    FUN_B79D0(player, 0x4B);
    flags = FUN_07AD2(g_BD92);
    for (j = 0; j < g_BD92; j++) {
        flags[j] = 1;
    }
    for (i = 0; i < g_BD94; i++) {
        r = FUN_A4AEA(0x4B, i, player, 0);
        if (r == 0) {
            FUN_4533A(i, &count, list);
            for (j = 0; j < count; j++) {
                flags[list[j]] = 0;
            }
        }
    }
    for (i = 0; i < g_BD92; i++) {
        if (flags[i] != 1) continue;
        FUN_8EAB9(i, g_9226);
        if (!(g_9226->f_1C & 1)) continue;
        if (g_9EC2[i].f_18 & 0x4000L) continue;
        n = 0;
        owner = g_9EC2[i].f_03;
        if (FUN_98FCB(*g_9226, -3, 1) <= 0) continue;
        if (g_9EC2[i].f_06 > -1) {
            for (j = 0; j < 3; j++) {
                if ((&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j] > -1) {
                    found[n] = (&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j];
                    n++;
                }
                (&g_9EF8[owner].f_58[g_9EC2[i].f_06].f_00)[j] = 0;
            }
            if (n > 0) {
                g_C306 = 1;
                g_C304 = g_9EC2[i].f_00;
                g_C302 = g_9EC2[i].f_01;
                g_C300 = g_9EC2[i].f_02;
                FUN_7DAF0(owner, n, found);
            }
        }
        FUN_96984(i, 0);
    }
}

int far FUN_A6BD1(int player)
{
    int x;
    int y;
    int p;
    int v4;
    int v5;
    int ok;
    int i;

    if (player == 0) {
        ok = FUN_50200(3, &x, &y, &p, &v4, &v5, "");
        y = g_9EC2[x].f_01;
        p = g_9EC2[x].f_02;
        x = g_9EC2[x].f_00;
    } else {
        ok = FUN_E25A2(3, &x, &y, &p, 0xBB, player);
    }
    if (ok == 1) {
        for (i = 0; i < g_BD94; i++) {
            if (g_9CBC[i].f_0F == x && g_9CBC[i].f_10 == y && g_9CBC[i].f_11 == p) {
                ok = FUN_A4AEA(0xBB, i, player, (g_9CBC[i].f_12 == 0 || player == 0) ? 1 : 0);
            }
        }
    }
    if (ok == 1) {
        if (player == 0 || g_9EC2[x].f_03 == 0 || FUN_6D9A2(x, y, p) != 0) {
            g_C9F0 = 1;
            FUN_4A5D0();
            FUN_07CC2(g_998E);
            FUN_B1D29(0xBB);
            FUN_B1A03(0xBB);
            FUN_B1D9F(x, y, p);
            FUN_B16B3();
            FUN_07CF0(g_998E);
        }
        FUN_A44A0(x, y, p, 0xBB);
        FUN_65F71(-3, player, g_9EC2[x].f_03, 8, 0, x);
    }
    return ok;
}

int far FUN_A6DBA(int player)
{
    int amount;
    int i;

    amount = 0;
    for (i = 0; i < 10; i++) {
        amount += FUN_0FFA8(20);
    }
    if (g_9EF8[player].f_22E < amount) {
        amount = g_9EF8[player].f_22E;
    }
    g_9EF8[player].f_22E -= amount;
    return amount;
}

int far FUN_A6E16(int player)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int ok;
    int wx;
    int i;
    int pic;
    int x;
    int y;

    ok = 0;
    if (player == 0) {
        FUN_4A5D0();
        FUN_07CC2(g_998E);
        ok = FUN_50200(4, &v1, &v2, &v3, &v4, &v5, "xxxxxxxxxx");
    }
    pic = FUN_08283("yyyyyyy", 0x6A, g_998E);
    if (ok == 1 && player == 0) {
        FUN_0F31B(1, 4);
        FUN_15BC0("zzzzzzz", 0x2D);
        FUN_B1D29(10);
        if (g_9132 != -1) {
            FUN_2467B(g_9132);
        }
        for (i = 0; i < 22; i++) {
            FUN_07246();
            FUN_1278A();
            FUN_0B9E0(0, 0x14, 0xF0, 0xC7, 0);
            FUN_D24E0();
            FUN_44927();
            FUN_15C35();
            FUN_06DC3();
            FUN_0726C(2);
        }
        for (x = g_BD8A; x <= g_BD8A + 11; x++) {
            if (x >= 60) {
                wx = x - 60;
            } else {
                wx = x;
            }
            for (y = g_BD88; y <= g_BD88 + 9; y++) {
                if (y >= 40) continue;
                FUN_4E9B0(wx, y, v3);
                FUN_BFDD2(wx, y, v3);
            }
        }
    }
    FUN_2467B(pic);
    FUN_B16CC();
    FUN_07CF0(g_998E);
    return ok;
}

int far FUN_A6F8F(int player)
{
    int item;
    int target;
    unsigned char far *flags;
    int ok;
    register int chance;

    if (player == 0) {
        FUN_B5DC0(0x4C, player);
        return;
    }
    ok = FUN_E1BB3(&target, &item, 0x4C, player);
    if (ok != 1) return;
    chance = FUN_B207C(g_912C[item].f_1A, target, g_912C[item].f_17) + g_9EF8[player].f_22;
    chance = (long)g_9EF8[player].f_22 * 250 / chance;
    if (FUN_0FFA8(250) <= chance) {
        flags = g_9EF8[target].f_454;
        flags[g_912C[item].f_20.w] = 0;
        flags = g_9EF8[player].f_454;
        flags[g_912C[item].f_20.w] = player + 1;
    }
}

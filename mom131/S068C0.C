/*
   FUN_06CCF: loops until g_9990 is 4, each pass resetting input (FUN_1E9D3, FUN_181FC(1, 0xEE)) and calling the screen routine g_9990 selects; for 1, after FUN_29225 it resets g_CA56 and g_C974 and, if g_BDA0 changed, calls FUN_26B8E (now 1) or FUN_24AEF.
   FUN_06DC3: calls routines selected by g_9C8E, then resets it to zero.
   FUN_06E38: repeats four timed updates, calling FUN_0F878 with 25, 50, 75 and 100.
   FUN_06E70: repeats four timed updates, calling FUN_0F878 with 75, 50, 25 and 0.
   FUN_06EA7: resets state, calls initialization routines, clears per-player and table entries, and records the last active player.
   FUN_06F96: selects an index by weight, halving the weights until their sum is below 512.
   FUN_0702B: selects an index by long weight, halving the weights until their sum is below 512.
   FUN_070F5: adds random values to nonzero entries and returns the index of the largest unsigned entry.
   FUN_07159: adds random values to nonzero long entries and returns the index of the largest entry.
   FUN_071F5: returns without doing anything.
   FUN_071FA: returns without doing anything.
   FUN_071FF: plays sound g_9414 when g_BD9E is 1.
   FUN_07215: plays sound g_941A when g_BD9E is 1.
   FUN_0722B: plays sound g_9414 when g_BD9E is 1.
   FUN_07241: returns without doing anything.
 */
#include "MOM.H"
void far FUN_068C7(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(0, 0, 0);
}

void far FUN_06CCF(void)
{
    int done;
    int old;

    done = 0;
    while (done == 0) {
        FUN_1E9D3();
        FUN_181FC(1, 0xEE);
        switch (g_9990) {
        case 0:
            FUN_26940();
            break;
        case 1:
            old = g_BDA0;
            FUN_29225();
            g_CA56 = -1;
            g_C974 = 0;
            if (old != g_BDA0) {
                if (g_BDA0 == 1)
                    FUN_26B8E();
                else
                    FUN_24AEF();
            }
            break;
        case 4:
            done = 1;
            break;
        case 5:
            FUN_26B10();
            break;
        case 2:
            FUN_26E90();
            break;
        case 3:
            FUN_26E40();
            break;
        case 6:
            FUN_27160();
            break;
        case 7:
            FUN_26FB0();
            break;
        case 8:
            FUN_26AB0();
            break;
        case 9:
            FUN_271E0();
            break;
        case 10:
            FUN_26C5F();
            break;
        case 12:
            FUN_286BA();
            break;
        case 14:
            FUN_27240(-1);
            break;
        case 15:
            FUN_27480();
            break;
        }
    }
}

void far FUN_06DC3(void)
{
    switch (g_9C8E) {
    case 1:
        FUN_11C93();
        break;
    case 2:
        FUN_225C1();
        FUN_06E70();
        break;
    case 3:
        FUN_0F818();
        FUN_11964();
        break;
    case 5:
        FUN_0F818();
        break;
    case 4:
        FUN_10731(g_9996, g_9994, g_9992, g_998E + 0x190);
        break;
    default:
        FUN_0F818();
        FUN_225C1();
        break;
    }
    g_9C8E = 0;
}

void far FUN_06E38(void)
{
    int i;
    for (i = 25; i < 101; i += 25) {
        FUN_07246();
        FUN_0F3BB(0, 255);
        FUN_0F878(i);
        FUN_0726C(1);
    }
}

void far FUN_06E70(void)
{
    int i;
    for (i = 75; i >= 0; i -= 25) {
        FUN_07246();
        FUN_0F3BB(0, 255);
        FUN_0F878(i);
        FUN_0726C(1);
    }
}

void far FUN_06EA7(void)
{
    int i;
    g_C974 = 0;
    g_BD8C = 0;
    g_9C8E = 0;
    FUN_28A2C();
    FUN_26810();
    FUN_2819C();
    FUN_289B4();
    FUN_289FA();
    FUN_28085();
    g_999C = 0;
    FUN_26B8E();
    FUN_268D1();
    FUN_28AD0();
    FUN_26C50();
    FUN_26C64();
    for (i = 1; i < g_BD9C; i++)
        g_9ECA[i].f_48 = 0;
    FUN_27A80();
    if (g_BD96 == 0)
        g_BDAE = 0;
    for (i = 0; i < 100; i++)
        ((struct s_9C90 far *)g_9C90)[i].f_00 = -1;
    g_6F76 = -1;
    FUN_28BC0();
    FUN_28BC5();
    for (i = 0; i < g_BD9C; i++)
        g_8FAA[i] = 0;
    g_912A = 0;
    for (i = 0; i < g_BD9C; i++)
        if (g_9ECA[i].f_482[6] > 0)
            g_912A = i + 1;
}

int far FUN_06F96(int * p1, int p2)
{
    int i, remaining, choice, j;
    register int *weights = p1;
    register unsigned total;

restart:
    total = 0;
    for (i = 0; i < p2; i++) {
        total += weights[i];
        if (total >= 512) {
            for (j = 0; j < p2; j++)
                weights[j] = (unsigned)weights[j] >> 1;
            goto restart;
        }
    }
    if (total == 0)
        return 0;
    remaining = FUN_0FFA8(total) - weights[0];
    choice = 0;
    while (remaining > 0 && choice < p2 - 1) {
        choice++;
        remaining = remaining - weights[choice];
    }
    return choice;
}

int far FUN_0702B(long * p1, int p2)
{
    long total;
    int i, remaining, choice, j;
    register long *weights = p1;

restart:
    total = 0;
    for (i = 0; i < p2; i++) {
        total += weights[i];
        if (total >= 512) {
            for (j = 0; j < p2; j++)
                weights[j] = weights[j] / 2;
            goto restart;
        }
    }
    if (total == 0)
        return 0;
    remaining = FUN_0FFA8((int)total) - weights[0];
    choice = 0;
    while (remaining > 0 && choice < p2 - 1) {
        choice++;
        remaining -= (int)weights[choice];
    }
    return choice;
}

int far FUN_070F5(unsigned *p1, int count, int amount)
{
    unsigned best;
    int choice;
    register unsigned *values = p1;
    register int i;

    for (i = 0; i < count; i++)
        if (values[i] != 0)
            values[i] += FUN_0FFA8(amount);
    best = values[0];
    choice = 0;
    for (i = 1; i < count; i++)
        if (values[i] > best) {
            choice = i;
            best = values[i];
        }
    return choice;
}

int far FUN_07159(long *values, int count, int amount)
{
    long best;
    int choice;
    register int i;

    for (i = 0; i < count; i++)
        if (values[i] != 0)
            values[i] += FUN_0FFA8(amount);
    best = values[0];
    choice = 0;
    for (i = 1; i < count; i++)
        if (values[i] > best) {
            choice = i;
            best = values[i];
        }
    return choice;
}

void far FUN_071F5(void)
{
}

void far FUN_071FA(void)
{
}

void far FUN_071FF(void)
{
    if (g_BD9E == 1)
        FUN_2467B(g_9414);
}

void far FUN_07215(void)
{
    if (g_BD9E == 1)
        FUN_2467B(g_941A);
}

void far FUN_0722B(void)
{
    if (g_BD9E == 1)
        FUN_2467B(g_9414);
}

void far FUN_07241(void)
{
}


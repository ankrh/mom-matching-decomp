/* FUN_7645F and the routine it near-calls, which share a source file. Only
   FUN_7645F is matched; FUN_76350's body is a placeholder. */
struct s_922A {
    char pad0[2];
    signed char f_02;
    char pad3[0x6E - 3];
};
extern struct s_922A far *g_922A;

int far FUN_76350(int battle_unit_idx, int unused_arg)
{
    return battle_unit_idx + unused_arg;
}

int far FUN_7645F(int attacker_idx, int defender_idx)
{
    int attacker_flying, defender_flying;
    int result = 0;

    attacker_flying = FUN_76350(attacker_idx, 1);
    defender_flying = FUN_76350(defender_idx, 1);
    if (attacker_flying == 1)
        result = 1;
    else if (defender_flying == 1) {
        if (g_922A[attacker_idx].f_02 > 0)
            result = 1;
        else
            result = 0;
    } else
        result = 1;
    return result;
}

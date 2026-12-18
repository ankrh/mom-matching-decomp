/* BU_Can_Reach_Target and the routine it near-calls, which share a source file. Only
   BU_Can_Reach_Target is matched; Battle_Unit_Is_Flying's body is a placeholder. */
struct s_BATTLE_UNIT {
    char pad0[2];
    signed char ranged_type;
    char pad3[0x6E - 3];
};
extern struct s_BATTLE_UNIT far *_battle_units;

int far Battle_Unit_Is_Flying(int battle_unit_idx, int unused_arg)
{
    return battle_unit_idx + unused_arg;
}

int far BU_Can_Reach_Target(int attacker_idx, int defender_idx)
{
    int attacker_flying, defender_flying;
    int result = 0;

    attacker_flying = Battle_Unit_Is_Flying(attacker_idx, 1);
    defender_flying = Battle_Unit_Is_Flying(defender_idx, 1);
    if (attacker_flying == 1)
        result = 1;
    else if (defender_flying == 1) {
        if (_battle_units[attacker_idx].ranged_type > 0)
            result = 1;
        else
            result = 0;
    } else
        result = 1;
    return result;
}

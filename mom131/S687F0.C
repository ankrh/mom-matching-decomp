/*
 * FUN_687F0: for each other player i whose f_188[i] is 0 and f_128[i] is 1, the current player (g_BD8C) sets f_188[i] to 1 and clears f_158 both ways.
 */
#include "MOM.H"
void far FUN_687F0(void)
{
    int i;

    for (i = 1; i < g_BD9C; i++) {
        if (g_9ECA[g_BD8C].f_188[i] == 0 && g_9ECA[g_BD8C].f_128[i] == 1) {
            g_9ECA[g_BD8C].f_188[i] = 1;
            g_9ECA[g_BD8C].f_158[i] = 0;
            g_9ECA[i].f_158[g_BD8C] = 0;
        }
    }
}

void far FUN_6885B(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_68A41(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_68EE4(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_6903C(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_690DF(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6911D(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6942A(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_6948F(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}


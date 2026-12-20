/*
 * FUN_46509 resets movement and status fields for units outside the current player.
 */
#include "MOM.H"
void far FUN_46070(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_4614F(int p1, int p2, int p3, int p4)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_46204(void)
{
}

void far FUN_46209(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_46509(void)
{
    int i;
    for (i = 0; i < g_BD92; i++) {
        if (g_9EC2[i].f_03 != g_BD8C) {
            g_9EC2[i].f_07 = 0;
            if (g_9EC2[i].f_0B == 1 || g_9EC2[i].f_0B == 2 || g_9EC2[i].f_0B == 6)
                g_9EC2[i].f_07 = 1;
            if (g_9EC2[i].f_0B == 5 || g_9EC2[i].f_0B == 4)
                g_9EC2[i].f_0B = 0;
            g_9EC2[i].f_04 = FUN_98494(i);
            g_9EC2[i].f_08 = g_9EC2[i].f_04;
            if (g_9EC2[i].f_17 & 0xC0) {
                g_9EC2[i].f_08 = 0;
                g_9EC2[i].f_07 = 1;
            }
        }
    }
    FUN_46755();
}

void far FUN_4663C(void)
{
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0, 0);
}

void far FUN_46755(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}


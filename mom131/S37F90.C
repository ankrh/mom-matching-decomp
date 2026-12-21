/*
   FUN_37F90: writes a save game and updates the saved-slot settings.
   FUN_38388: loads save game SAVE<n+1>.GAM, reading g_9EC6 only if the file is 123300 bytes.
 */
#include "MOM.H"
struct s_912C far *g_912C;
int g_9130;
int g_9132;
int g_9134;
struct s_9136 far *g_9136;
char far *g_913A;
void far FUN_37F90(int p1)
{
    int fp;
    char name[20];
    char number[20];
    register int handle;
    FUN_05CD0(p1 + 1, number, 10);
    FUN_06637(name, "SAVE");
    FUN_065FE(name, number);
    FUN_065FE(name, ".GAM");
    handle = FUN_093A1(name, "wb");
    FUN_09447(g_9232[0], 12, 35, handle);
    FUN_09447(g_9232[1], 12, 35, handle);
    FUN_09447(g_9232[2], 12, 35, handle);
    FUN_09447(g_9232[3], 12, 35, handle);
    FUN_09447(g_9232[4], 12, 35, handle);
    FUN_09447(g_9232[5], 12, 35, handle);
    FUN_09447(&g_BD9C, 0, 2, 1, handle);
    FUN_09447(&g_BD9A, 0, 2, 1, handle);
    FUN_09447(&g_BD98, 0, 2, 1, handle);
    FUN_09447(&g_BD96, 0, 2, 1, handle);
    FUN_09447(&g_BD94, 0, 2, 1, handle);
    FUN_09447(&g_BD92, 0, 2, 1, handle);
    FUN_09447(&g_BD90, 0, 2, 1, handle);
    FUN_09447(&g_BD8E, 0, 2, 1, handle);
    FUN_09447(g_9ECA, 0, 0x4c8, 6, handle);
    FUN_09447(g_9CDC, 0x12c0, 2, handle);
    FUN_09447(g_9CD8, 0x60, 2, handle);
    FUN_09447(g_9CD4, 0x60, 2, handle);
    FUN_09447(g_9CD0, 0x960, 2, handle);
    FUN_09447(g_9CCC, 0x30, 30, handle);
    FUN_09447(g_9CC8, 4, 6, handle);
    FUN_09447(g_9CC4, 4, 6, handle);
    FUN_09447(g_9CC0, 0x18, 0x66, handle);
    FUN_09447(g_9136, 0x32, 0x8a, handle);
    FUN_09447(g_9CBC, 0x72, 100, handle);
    FUN_09447(g_9EC2, 0x20, 0x3f1, handle);
    FUN_09447(g_9CB8, 0x960, 2, handle);
    FUN_09447(g_9CB0, 0x960, 2, handle);
    FUN_0AD61();
    FUN_09447(g_9CAC, 0x3840, 2, handle);
    FUN_09447(g_9998, 100, 1, handle);
    FUN_09447(g_9CB4, 0x960, 2, handle);
    FUN_09447(&g_9D22, 0, 2, 1, handle);
    FUN_09447(g_913A, 1, 250, handle);
    FUN_09447(g_9EC6, 16, 35, handle);
    FUN_0948C(handle);
    if (p1 < 8) {
        g_BDCE[p1] = 1;
        fp = FUN_05808("MAGIC.SET", "wb");
        FUN_05AD5(&g_BD9E, 0x1d2, 1, fp);
        FUN_0554B(fp);
    }
}

void far FUN_38388(int p1)
{
    char name[20];
    char number[20];
    register int handle;
    register int bad;
    FUN_05CD0(p1 + 1, number, 10);
    FUN_06637(name, "SAVE");
    FUN_065FE(name, number);
    FUN_065FE(name, ".GAM");
    bad = 0;
    if (FUN_07396(name) != 123300L)
        bad = 1;
    handle = FUN_093A1(name, "rb");
    FUN_09418(g_9232[0], 12, 35, handle);
    FUN_09418(g_9232[1], 12, 35, handle);
    FUN_09418(g_9232[2], 12, 35, handle);
    FUN_09418(g_9232[3], 12, 35, handle);
    FUN_09418(g_9232[4], 12, 35, handle);
    FUN_09418(g_9232[5], 12, 35, handle);
    FUN_09418(&g_BD9C, 0, 2, 1, handle);
    FUN_09418(&g_BD9A, 0, 2, 1, handle);
    FUN_09418(&g_BD98, 0, 2, 1, handle);
    FUN_09418(&g_BD96, 0, 2, 1, handle);
    FUN_09418(&g_BD94, 0, 2, 1, handle);
    FUN_09418(&g_BD92, 0, 2, 1, handle);
    FUN_09418(&g_BD90, 0, 2, 1, handle);
    FUN_09418(&g_BD8E, 0, 2, 1, handle);
    FUN_09418(g_9ECA, 0, 0x4c8, 6, handle);
    FUN_09418(g_9CDC, 0x12c0, 2, handle);
    FUN_09418(g_9CD8, 0x60, 2, handle);
    FUN_09418(g_9CD4, 0x60, 2, handle);
    FUN_09418(g_9CD0, 0x960, 2, handle);
    FUN_09418(g_9CCC, 0x30, 30, handle);
    FUN_09418(g_9CC8, 4, 6, handle);
    FUN_09418(g_9CC4, 4, 6, handle);
    FUN_09418(g_9CC0, 0x18, 0x66, handle);
    FUN_09418(g_9136, 0x32, 0x8a, handle);
    FUN_09418(g_9CBC, 0x72, 100, handle);
    FUN_09418(g_9EC2, 0x20, 0x3f1, handle);
    FUN_09418(g_9CB8, 0x960, 2, handle);
    FUN_09418(g_9CB0, 0x960, 2, handle);
    FUN_0AD61();
    FUN_09418(g_9CAC, 0x3840, 2, handle);
    FUN_09418(g_9998, 100, 1, handle);
    FUN_09418(g_9CB4, 0x960, 2, handle);
    FUN_09418(&g_9D22, 0, 2, 1, handle);
    FUN_09418(g_913A, 1, 250, handle);
    if (bad == 0)
        FUN_09418(g_9EC6, 16, 35, handle);
    else
        FUN_10272(g_9EC6, 0x221);
    FUN_0948C(handle);
}


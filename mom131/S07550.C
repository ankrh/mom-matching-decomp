/* FUN_07552: builds a "Data Free / Memory Free / Worst Free / EMM" memory report (FUN_03F08,
   FUN_0795E, g_71EA, g_7628) and exits with it through FUN_07689.
   FUN_07689: calls cleanup routines, switches to text mode, prints a message and exits.
   FUN_076B5: converts an integer to decimal, cleans up, and exits with the resulting text.
   FUN_07795: updates the lowest recorded free memory value.
 */
#include "MOM.H"
int g_71EA = 64000;

void far FUN_07552(void)
{
    int dos_free;
    int worst;
    unsigned free;
    char msg[120];
    char num[20];

    dos_free = FUN_0795E();
    worst = g_71EA;
    free = FUN_03F08();
    FUN_06637(msg, "Data");
    FUN_065FE(msg, " Free: ");
    FUN_05D12((long)free, num, 10);
    FUN_065FE(msg, num);
    FUN_065FE(msg, " bytes   Memory");
    FUN_065FE(msg, " Free: ");
    FUN_05CD0(dos_free, num, 10);
    FUN_065FE(msg, num);
    FUN_065FE(msg, "k   Worst");
    FUN_065FE(msg, " Free: ");
    FUN_05CD0(worst, num, 10);
    FUN_065FE(msg, num);
    FUN_065FE(msg, "k   EMM: ");
    FUN_05CD0(g_7628, num, 10);
    FUN_065FE(msg, num);
    FUN_065FE(msg, " blocks");
    FUN_07689(msg);
}

void far FUN_07689(char * p1)
{
    FUN_24AEF();
    FUN_1839A();
    FUN_24B6C();
    FUN_0A92A();
    FUN_07985();
    FUN_07902();
    FUN_07908(p1);
}

void far FUN_076B5(int value)
{
    char num[10];

    FUN_05CD0(value, num, 10);
    FUN_24AEF();
    FUN_1839A();
    FUN_24B6C();
    FUN_0A92A();
    FUN_07985();
    FUN_07902();
    FUN_07908(num);
}

void far FUN_076FA(void)
{
    "Error- game file ";
    " could not be found";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_07795(void)
{
    unsigned free = FUN_0795E();

    if (free < (unsigned)g_71EA)
        g_71EA = free;
}

void far FUN_077AD(void)
{
    "rb";
    "\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012";
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_078A9(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}


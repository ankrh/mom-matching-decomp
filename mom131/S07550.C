/* FUN_07552: builds a "Data Free / Memory Free / Worst Free / EMM" memory report (FUN_03F08,
   FUN_0795E, g_71EA, g_7628) and exits with it through FUN_07689.
   FUN_07689: calls cleanup routines, switches to text mode, prints a message and exits.
   FUN_076B5: converts an integer to decimal, cleans up, and exits with the resulting text.
   FUN_076FA: cleans up, attempts to run a game program, and reports a missing file on failure.
   FUN_07795: updates the lowest recorded free memory value.
   FUN_077AD: reads text records from a file and displays them with their attributes.
   FUN_078A9: writes a string and its attribute to text-mode video memory.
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

void far FUN_076FA(char *name, char *arg1, char *arg2, char *arg3)
{
    int i;
    char msg[80];

    FUN_24AEF();
    if (!FUN_127A0()) {
        FUN_127E3();
        FUN_225C1();
    }
    FUN_1839A();
    FUN_24B6C();
    FUN_05482();
    for (i = 5; i < 30; i++) {
        /* DOS call */
        asm mov ah, 0x3e
        asm mov bx, i
        asm int 0x21
    }
    FUN_0A960();
    FUN_045B7(name, name, arg1, arg2, arg3, 0);
    FUN_06637(msg, "Error- game file ");
    FUN_065FE(msg, name);
    FUN_065FE(msg, " could not be found");
    FUN_07689(msg);
}

void far FUN_07795(void)
{
    unsigned free = FUN_0795E();

    if (free < (unsigned)g_71EA)
        g_71EA = free;
}

void far FUN_077AD(char *name)
{
    long length;
    int count, x, color, background, file;
    char text[100];
    register int line, i;

    FUN_24AEF();
    FUN_1839A();
    FUN_24B6C();
    FUN_0A92A();
    FUN_07985();
    FUN_07902();
    length = FUN_07396(name);
    count = length / 82L;
    file = FUN_05808(name, "rb");
    line = 0;
    color = 15;
    background = 0;
    for (i = 0; i < count; i++) {
        FUN_058FE(&x, 2, 1, file);
        FUN_058FE(text, 80, 1, file);
        if (text[0] < 16) {
            color = text[0];
            background = text[1];
            line--;
            goto next;
        }
        if (text[0] == 16) {
            line = -1;
            goto next;
        }
        if (text[0] == 17)
            goto next;
        FUN_078A9(x, line, color, background, text, 0);
    next:
        line++;
    }
    FUN_0554B(file);
    FUN_07908("\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012\015\012");
}

void far FUN_078A9(int x, volatile int y, int a, int b, char *text, unsigned segment)
{
    int attr;
    if (!segment) {
        /* DS copy */
        asm mov ax, ds
        asm mov segment, ax
    }
    attr = ((((b << 1) << 1) << 1) << 1) + a;
    _AX = (((y << 1 << 1) + y) << 1) + 0xb800;
    /* ES saved around a far access; DS switched for a string loop. */
    asm mov es, ax
    asm mov di, x
    asm shl di, 1
    asm push ds
    asm mov si, text
    asm mov bx, attr
    asm mov ax, segment
    asm mov ds, ax
loop1:
    asm lodsb
    asm cmp al, 0
    asm je done1
    asm stosb
    asm mov al, bl
    asm stosb
    asm jmp loop1
done1:
    asm pop ds
}


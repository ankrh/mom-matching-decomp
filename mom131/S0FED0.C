/* FUN_0FFA8(faces): nine steps of a 32-bit LFSR, the nine bits taken as a word mod faces, plus 1.
   FUN_10038(s): upper-cases a string in place, ASCII letters only. */
#include "MOM.H"

void far FUN_0FEDE(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0FEEA(void)
{
    __emit__(0, 0, 0, 0);
}

void far FUN_0FEF3(void)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0FF07(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0FF48(long p1)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

long far FUN_0FF59(void)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0FF7D(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

int far FUN_0FFA8(int faces)
{
    int value;
    int bits;
    if (faces == 0)
        FUN_07689("RND no 0's");
    bits = 0;
    /* Assembly: the 32-bit shift register (ASSEMBLY.md). */
    asm push si
    asm push di
    asm mov si, word ptr g_7846
    asm mov di, word ptr g_7846+2
    asm mov cx, 9
next:
    asm mov ax, si
    asm mov bx, si
    asm mov dx, di
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm rcr bx, 1
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm rcr bx, 1
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm xor al, dh
    asm mov dx, ax
    asm shr dx, 1
    asm rcl word ptr bits, 1
    asm shr ax, 1
    asm rcr di, 1
    asm rcr si, 1
    asm loop next
    asm cmp si, 0
    asm jne store
    asm cmp di, 0
    asm jne store
    asm mov si, 0x30BE
store:
    asm mov word ptr g_7846, si
    asm mov word ptr g_7846+2, di
    asm pop di
    asm pop si
    value = bits % faces + 1;
    return value;
}

void far FUN_10038(char *s)
{
    int i;
    for (i = 0; s[i] != 0; i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] += 'A' - 'a';
}
void far FUN_1006E(void)
{
    __emit__(PAD16, PAD16, PAD16, 0);
}

void far FUN_100A4(void * p1, void * p2, int p3)
{
    __emit__(PAD16, PAD16, 0, 0, 0);
}

void far FUN_100CC(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_100FD(void)
{
    __emit__(PAD16, PAD16, 0, 0);
}

void far FUN_10124(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0);
}

void far FUN_1014C(int p1, int * p2, int p3, int p4)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_101C2(int p1, void far * p2, int p3, int p4)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_10223(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_10272(void far * p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_102A9(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_102E1(int * p1, int * p2)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_10303(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_10336(void far * p1, void far * p2, unsigned p3)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_103A4(int p1, char far * p2)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_103D1(int p1, char far * p2)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_103FE(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_10431(void)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_10468(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_10492(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_104BC(void)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_104D9(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_10731(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_108B9(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}


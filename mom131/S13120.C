/*
   FUN_1312F: copies a picture, including its 16-byte header, between segments.
   FUN_13176: initializes a picture header and clears its pixel data.
 */
#include "MOM.H"
void far FUN_1312F(int p1, int p2)
{
    int size;
    size = FUN_07A3D(p2, 0) * FUN_07A3D(p2, 2) + 16;
    FUN_10336((void _seg *)p1 + (void near *)0, (void _seg *)p2 + (void near *)0, size);
}

void far FUN_13176(register int p1, int p2, int p3)
{
    int count;
    FUN_07A7D(p3, 0, p1);
    FUN_07A7D(p3, 2, p2);
    FUN_07A7D(p3, 4, 0xDE0A);
    FUN_07A7D(p3, 6, 0);
    FUN_07A7D(p3, 8, 0);
    count = p1 * p2;
    /* String moves; ES saved around a far access. */
    asm push es
    asm push di
    asm mov ax, p3
    asm mov es, ax
    asm mov di, 16
    asm mov al, 0
    asm mov cx, count
    asm rep stosb
    asm pop di
    asm pop es
}

void far FUN_131FA(int p1, int p2, int p3, int p4, int p5)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_133FD(signed char * p1, int p2)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_1354E(signed char * p1, int p2)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_136B6(int p1, int p2, int p3, int p4)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_1373B(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_137D9(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_1387D(int p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_138DC(int p1)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0);
}

void far FUN_13913(int p1, int p2, int p3)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_13A01(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_13BBB(int p1, int p2)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_13D2C(int p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_13D92(int p1)
{
    __emit__(PAD16, 0, 0);
}

void far FUN_13DA9(void)
{
    __emit__(PAD16);
}

int far FUN_13DBE(int p1)
{
    __emit__(PAD16);
}

int far FUN_13DD3(int p1)
{
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_13DE7(int p1)
{
    __emit__(PAD16);
}

void far FUN_13DFC(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_13E7D(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_14F38(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0);
}

void far FUN_15073(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_152D2(int p1, int p2, int p3)
{
    __emit__(PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_1530B(int p1, int p2, int p3)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_15438(int p1, int p2, int p3, int p4)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_155A0(int p1, int p2, int p3, int p4)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_15708(int p1, int p2, int p3)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_1576E(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0);
}

void far FUN_15896(int p1, int p2, int p3, int p4, int p5)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0);
}

void far FUN_1597C(void)
{
    __emit__(PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_1599C(void)
{
    __emit__(PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_159CF(void)
{
    __emit__(PAD256);
    __emit__(PAD16, 0, 0, 0);
}

void far FUN_15AE7(int p1, int p2, int p3)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_15BC0(char * p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16);
}

void far FUN_15C35(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_15DA3(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_15F16(void)
{
    __emit__(PAD16, 0);
}

void far FUN_15F2C(int p1)
{
    __emit__(PAD16, 0, 0, 0);
}

int far FUN_15F44(int p1)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_15FD4(int p1)
{
    __emit__(PAD16, 0, 0, 0);
}

void far FUN_15FEC(int p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_160C6(int p1, int p2)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_161A8(int p1, int p2, unsigned char * p3)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_16217(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_16368(int p1, int * p2, int * p3, int * p4, int * p5)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}


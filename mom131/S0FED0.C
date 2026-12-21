/* FUN_0FEDE(): sounds the BIOS teletype bell on page 0.
   FUN_0FEEA(): waits for a BIOS keyboard keystroke and returns it.
   FUN_0FEF3(): calls FUN_07246, then FUN_0726C with 30.
   FUN_0FF07(): calls FUN_12778 and FUN_1278A, after each filling the full 320x200 screen with FUN_0B9E0(0, 0, 0x13F, 0xC7, 0).
   FUN_0FF48(seed): sets the random number generator state to seed.
   FUN_0FF59(): returns the random number generator state.
   FUN_0FF7D(): seeds g_7846 from the BIOS timer tick count.
   FUN_0FFA8(faces): nine steps of a 32-bit LFSR, the nine bits taken as a word mod faces, plus 1.
   FUN_10038(s): upper-cases a string in place, ASCII letters only.
   FUN_1006E(s): lower-cases a string in place, ASCII letters only.
   FUN_102E1(a, b): swaps the integers pointed to by a and b.
   FUN_103A4(bit, bits): tests the indexed bit in a far byte array.
   FUN_103D1(bit, bits): sets the indexed bit in a far byte array.
   FUN_103FE(bit, bits): clears the indexed bit in a far byte array.
   FUN_10468(bit, bits): sets the indexed bit in a near byte array.
   FUN_10492(bit, bits): toggles the indexed bit in a near byte array.
   FUN_104BC(a, b, c, d): stores four parameters in g_785A through g_7860.
   FUN_104D9(title, s1, s2, s3, r0, r1, r2, r3): a dialog of up to three buttons under a title; returns r1..r3 for a button, r0 for a click elsewhere or escape.
   FUN_10731(x, y, steps, page): animates a screen image expanding from position (x, y). */
#include "MOM.H"
unsigned long g_7846 = 0x35683568;
int g_784A[8] = {1, 2, 4, 8, 16, 32, 64, 128};
int g_785A = 100;
int g_785C = 50;
int g_785E = 0;
int g_7860 = 0;

void far FUN_0FEDE(void)
{
    /* Assembly: BIOS interrupt and inline assembler's xor encoding (ASSEMBLY.md). */
    asm xor bx, bx
    asm mov ax, 0x0E07
    asm int 0x10
}

int far FUN_0FEEA(void)
{
    /* Assembly: BIOS interrupt (ASSEMBLY.md). */
    asm mov ah, 0
    asm int 0x16
}

void far FUN_0FEF3(void)
{
    FUN_07246();
    FUN_0726C(30);
}

void far FUN_0FF07(void)
{
    FUN_12778();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
}

void far FUN_0FF48(long p1)
{
    ((unsigned *)&g_7846)[0] = ((unsigned *)&p1)[0];
    ((unsigned *)&g_7846)[1] = ((unsigned *)&p1)[1];
}

long far FUN_0FF59(void)
{
    long value;
    value = ((unsigned long)((unsigned *)&g_7846)[1] << 16) + ((unsigned *)&g_7846)[0];
    return value;
}

void far FUN_0FF7D(void)
{
    unsigned low, high;
    /* Assembly: ES saved around a far access (ASSEMBLY.md). */
    asm push es
    asm mov ax, 0
    asm mov es, ax
    asm mov ax, es:[046Ch]
    asm mov low, ax
    asm mov ax, es:[046Eh]
    asm mov high, ax
    asm pop es
    ((unsigned *)&g_7846)[0] = low;
    ((unsigned *)&g_7846)[1] = high;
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
void far FUN_1006E(char *s)
{
    int i;
    for (i = 0; s[i] != 0; i++)
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 'a' - 'A';
}

int far FUN_100A4(void *dst, void *src, int n)
{
    if (n == 0)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    asm mov ax, ds
    asm mov es, ax
    asm mov di, dst
    asm mov si, src
    asm mov cx, n
    asm rep movsb
    asm pop di
    asm pop si
    asm pop es
}

int far FUN_100CC(char *dst, char *src, int n)
{
    if (n == 0)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    asm mov ax, ds
    asm mov es, ax
    asm mov di, dst
    asm mov si, src
    asm mov cx, n
next:
    asm lodsb
    asm cmp es:[di], al
    asm jb keep
    asm stosb
    asm dec di
keep:
    asm inc di
    asm loop next
    asm pop di
    asm pop si
    asm pop es
}

int far FUN_100FD(void *dst, int n)
{
    if (n == 0)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    asm mov ax, ds
    asm mov es, ax
    asm mov di, dst
    asm mov cx, n
    asm mov al, 0
    asm rep stosb
    asm pop di
    asm pop si
    asm pop es
}

int far FUN_10124(void *dst, int n, int value)
{
    if (n == 0)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    asm mov ax, ds
    asm mov es, ax
    asm mov di, dst
    asm mov cx, n
    asm mov ax, value
    asm rep stosb
    asm pop di
    asm pop si
    asm pop es
}

int far FUN_1014C(int row, char *buf, int width, int rows)
{
    int start;
    int n;
    start = width * row;
    n = (rows - row - 1) * width;
    if (n < 0)
        return 0;
    if (n == 0) {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push es
        asm push si
        asm push di
        asm mov ax, ds
        asm mov es, ax
        asm mov ax, rows
        asm dec ax
        asm mov bx, width
        asm mul bx
        asm add ax, buf
        asm mov di, ax
        asm mov cx, width
        asm mov al, 0
        asm rep stosb
        asm pop di
        asm pop si
        asm pop es
    } else {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push es
        asm push si
        asm push di
        asm mov ax, ds
        asm mov es, ax
        asm mov di, start
        asm add di, buf
        asm mov si, di
        asm add si, width
        asm mov cx, n
        asm rep movsb
        asm mov al, 0
        asm mov cx, width
        asm rep stosb
        asm pop di
        asm pop si
        asm pop es
    }
}

int far FUN_101C2(int row, void far *buf, int width, int rows)
{
    int start;
    int n;
    _BX = row;
    if (((unsigned *)&buf)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov word ptr buf+2, ax
    }
    if (_BX + 1 >= rows)
        return 0;
    start = width * _BX;
    n = (rows - _BX - 1) * width;
    if (n != 0) {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push ds
        asm push es
        asm push si
        asm push di
        asm mov di, start
        asm add di, word ptr buf
        asm mov si, di
        asm add si, width
        asm mov cx, n
        asm mov ax, word ptr buf+2
        asm mov es, ax
        asm mov ds, ax
        asm rep movsb
        asm pop di
        asm pop si
        asm pop es
        asm pop ds
    }
}

int far FUN_10223(void far *dst, void far *src, int n)
{
    if (n == 0)
        return 0;
    if (((unsigned *)&dst)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov word ptr dst+2, ax
    }
    if (((unsigned *)&src)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov word ptr src+2, ax
    }
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    asm mov di, word ptr dst
    asm mov si, word ptr src
    asm mov cx, n
    asm mov bx, word ptr src+2
    asm mov ax, word ptr dst+2
    asm mov es, ax
    asm mov ds, bx
next:
    asm lodsb
    asm cmp es:[di], al
    asm jb keep
    asm stosb
    asm dec di
keep:
    asm inc di
    asm loop next
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}

int far FUN_10272(void far *dst, int n)
{
    if (n == 0)
        return 0;
    if (((unsigned *)&dst)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov word ptr dst+2, ax
    }
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    asm mov di, word ptr dst
    asm mov cx, n
    asm mov ax, word ptr dst+2
    asm mov es, ax
    asm mov ds, ax
    asm mov al, 0
    asm rep stosb
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}

int far FUN_102A9(void far *dst, int n, int value)
{
    if (n == 0)
        return 0;
    if (((unsigned *)&dst)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov word ptr dst+2, ax
    }
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    asm mov di, word ptr dst
    asm mov cx, n
    asm mov ax, value
    asm mov bx, word ptr dst+2
    asm mov es, bx
    asm mov ds, bx
    asm rep stosb
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}

void far FUN_102E1(int * p1, int * p2)
{
    register int *a = p1;
    register int *b = p2;
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

int far FUN_10303(char *a, char *b, int n)
{
    if (a == b)
        return 0;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    asm mov ax, ds
    asm mov es, ax
    asm mov si, a
    asm mov di, b
    asm mov cx, n
next:
    asm mov bl, es:[di]
    asm movsb
    asm dec si
    asm mov es:[si], bl
    asm inc si
    asm loop next
    asm pop di
    asm pop si
    asm pop es
}

int far FUN_10336(void far *dst, void far *src, unsigned n)
{
    if (n == 0)
        return 0;
    if (((unsigned *)&dst)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov word ptr dst+2, ax
    }
    if (((unsigned *)&src)[1] == 0)
    {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov word ptr src+2, ax
    }
    if (n & 1) {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push ds
        asm push es
        asm push si
        asm push di
        asm mov ax, word ptr dst+2
        asm mov es, ax
        asm mov di, word ptr dst
        asm mov bx, word ptr src+2
        asm mov si, word ptr src
        asm mov cx, n
        asm mov ds, bx
        asm rep movsb
        asm pop di
        asm pop si
        asm pop es
        asm pop ds
    } else {
        /* Assembly: a string move (ASSEMBLY.md). */
        asm push ds
        asm push es
        asm push si
        asm push di
        asm mov ax, word ptr dst+2
        asm mov es, ax
        asm mov di, word ptr dst
        asm mov bx, word ptr src+2
        asm mov si, word ptr src
        asm mov cx, n
        asm shr cx, 1
        asm mov ds, bx
        asm rep movsw
        asm pop di
        asm pop si
        asm pop es
        asm pop ds
    }
}

int far FUN_103A4(int p1, char far * p2)
{
    if (p2[p1 >> 3] & g_784A[p1 & 7])
        return 1;
    return 0;
}

void far FUN_103D1(int p1, char far * p2)
{
    int index = p1 >> 3;
    p2[index] = p2[index] | g_784A[p1 & 7];
}

void far FUN_103FE(int p1, char far *p2)
{
    register int bit = p1;
    register int index = bit >> 3;
    p2[index] = p2[index] & (255 - g_784A[bit & 7]);
}

int far FUN_10431(int bit, char *bits)
{
    int value;
    /* Assembly: a string move, here a bit read with lodsb (ASSEMBLY.md). */
    asm push si
    asm mov si, bits
    asm mov ax, bit
    asm mov cx, ax
    asm shr ax, 1
    asm shr ax, 1
    asm shr ax, 1
    asm add si, ax
    asm and cx, 7
    asm lodsb
    asm cmp cx, 0
    asm je done
shift:
    asm shr al, 1
    asm loop shift
done:
    asm and ax, 1
    asm mov value, ax
    asm pop si
    return value;
}

void far FUN_10468(unsigned bit, char *bits)
{
    /* Assembly: a string move, here setting a bit with loop (ASSEMBLY.md). */
    asm mov bx, bits
    asm mov ax, bit
    asm mov cx, ax
    asm shr ax, 1
    asm shr ax, 1
    asm shr ax, 1
    asm add bx, ax
    asm and cx, 7
    asm mov al, 1
    asm cmp cx, 0
    asm je done
shift:
    asm shl al, 1
    asm loop shift
done:
    asm mov cl, [bx]
    asm or al, cl
    asm mov [bx], al
}

void far FUN_10492(unsigned bit, unsigned char *bits)
{
    /* Assembly: a string move, here toggling a bit with loop (ASSEMBLY.md). */
    asm mov bx, bits
    asm mov ax, bit
    asm mov cx, ax
    asm shr ax, 1
    asm shr ax, 1
    asm shr ax, 1
    asm add bx, ax
    asm and cx, 7
    asm mov al, 1
    asm cmp cx, 0
    asm je done
shift_bit:
    asm shl al, 1
    asm loop shift_bit
done:
    asm mov cl, byte ptr [bx]
    asm xor al, cl
    asm mov byte ptr [bx], al
}

void far FUN_104BC(int a, int b, int c, int d)
{
    g_7860 = c;
    g_785A = a;
    g_785C = b;
    g_785E = d;
}

int far FUN_104D9(char *title, char *s1, char *s2, char *s3, int r0, int r1, int r2, int r3)
{
    int done;
    int h1;
    int h2;
    int h3;
    int h0;
    int key;

    done = 0;
    h0 = -1000;
    h1 = -1000;
    h2 = -1000;
    h3 = -1000;
    FUN_22515();
    while (done == 0) {
        key = FUN_1FC38();
        if (key == h0 || key == -1) {
            return r0;
        }
        if (key == h1) {
            return r1;
        }
        if (key == h2) {
            return r2;
        }
        if (key == h3) {
            return r3;
        }
        FUN_1278A();
        FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
        FUN_0B7E2(5, 5, 0x13B, 0xC7, g_785A, g_785A, g_785A, g_785A);
        FUN_0B7E2(0x64, 0x5A, 0xDC, 0x6E, g_785A, g_785A, g_785A, g_785A);
        FUN_0DE88(g_7860, g_785E);
        FUN_0CA11(0xA0, 0x62, title);
        FUN_1E9D3();
        if (*s1 != 0) {
            FUN_0B7E2(0x78, 0x82, 0xC8, 0x91, g_785A, g_785A, g_785A, g_785A);
            FUN_0CA11(0xA0, 0x88, s1);
            h1 = FUN_1DCC9(0x78, 0x82, 0xC8, 0x91, "", (int)"NO_HELP");
        }
        if (*s2 != 0) {
            FUN_0B7E2(0x78, 0x96, 0xC8, 0xA5, g_785A, g_785A, g_785A, g_785A);
            FUN_0CA11(0xA0, 0x9C, s2);
            h2 = FUN_1DCC9(0x78, 0x96, 0xC8, 0xA5, "", (int)"NO_HELP");
        }
        if (*s3 != 0) {
            FUN_0B7E2(0x78, 0xAA, 0xC8, 0xB9, g_785A, g_785A, g_785A, g_785A);
            FUN_0CA11(0xA0, 0xB0, s3);
            h3 = FUN_1DCC9(0x78, 0xAA, 0xC8, 0xB9, "", (int)"NO_HELP");
        }
        h0 = FUN_1DCC9(0, 0, 0x13F, 0xC7, "", -1);
        FUN_225C1();
    }
}

void far FUN_10731(int x, int y, int steps, int page)
{
    int a, b, c, d, scale;
    register int seg;
    register int i;
    FUN_1E9D3();
    seg = page + 1;
    FUN_13176(320, 200, seg);
    FUN_1278A();
    FUN_108B9(seg + 1);
    FUN_127E3();
    FUN_0965B(0, seg, 0L, 32000, g_E5F4);
    FUN_0965B(0, seg + 2000, 32000L, 32000, g_E5F4);
    for (i = 0; i < steps; i++) {
        FUN_07246();
        FUN_095DC(0, seg, 0L, 32000, g_E5F4);
        FUN_095DC(0, seg + 2000, 32000L, 32000, g_E5F4);
        a = x - (i + 1) * x / steps;
        b = y - (i + 1) * y / steps;
        scale = (i + 1) * 100 / steps;
        c = scale * 32 / 10 + a;
        d = scale * 2 + b;
        if (c > 320) a = 320 - scale * 32 / 10;
        if (d > 200) b = 200 - scale * 2;
        FUN_15AE7(seg, scale, scale);
        FUN_173E7(seg, 0, 1);
        FUN_1278A();
        FUN_152D2(a, b, seg);
        FUN_225C1();
        FUN_0726C(1);
    }
}

void far FUN_108B9(unsigned dst)
{
    /* Assembly: a string move through the VGA read planes (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    asm mov ax, dst
    asm mov es, ax
    asm mov ax, word ptr g_76EC
    asm mov ds, ax
    asm mov bx, 140h
    asm mov ah, 0
    asm mov si, 0
    asm mov di, 0
column:
    asm push si
    asm mov al, 4
    asm mov dx, 3CEh
    asm out dx, al
    asm inc dx
    asm mov al, ah
    asm out dx, al
    asm mov cx, 200
row:
    asm lodsb
    asm stosb
    asm add si, 79
    asm loop row
    asm pop si
    asm inc ah
    asm cmp ah, 4
    asm js same
    asm mov ah, 0
    asm inc si
same:
    asm dec bx
    asm jne column
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}


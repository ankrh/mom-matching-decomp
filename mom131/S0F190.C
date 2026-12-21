/*
 * FUN_0F19E: loads palette data, marks changed colors, and updates the selected range.
 * FUN_0F280: calls FUN_0FBF9 with entry 0 and values 0, 0, 0, 0x32.
 * FUN_0F29D: calls FUN_0FBF9(0, 0, 0, 0, 0x32), then for i = 1..23 FUN_0FBF9(i, ...) with the four
 *   words FUN_07A29(g_E7E2, 4*i + 0..3).
 * FUN_0F31B: same as FUN_0F29D for entries first..last only (swapped into order, entry 0 set to 0x32).
 * FUN_0F3BB: calls FUN_07A68(g_E7E0, i, 1) for each index from first through last.
 * FUN_0F3DE: calls FUN_07A68(g_E7E0, i, 0) for each index from first through last.
 * FUN_0F400: zeroes the 3-byte palette entries first..last in segment g_E7E8 with rep stosb.
 * FUN_0F435: copies 0x300 bytes from segment g_E7E8 to segment g_E7E6.
 * FUN_0F454: copies 0x300 bytes from segment g_E7E6 to g_E7E8 and updates all palette entries.
 * FUN_0F480: copies palette entries from a data buffer and marks the copied range for update.
 * FUN_0F4C8: sets g_7844 to -1.
 * FUN_0F4D3: sets DAC color to a point g_E85E along the gradient r1,g1,b1..r2,g2,b2 (int 10h), then steps it.
 * FUN_0F69F: moves g_E85E between two bounds, reversing direction at each bound.
 * FUN_0F733: fills a palette range with a linear RGB gradient and marks it for update.
 */
#include "MOM.H"
int g_E85C;
int g_E85E;
int g_7844 = -1;
void far FUN_0F19E(int p, int first, int last)
{
    int count, start;
    g_E7FC = FUN_08266(g_E7EA, p + 2, g_E7FE);
    g_E828 = g_E7FC + 0x30;
    g_E826 = g_E828 + 0x10;
    g_E824 = g_E826 + 0x10;
    g_E7E2 = g_E824 + 0x100;
    if (first == -1) { start = 0; count = 0x100; }
    else { start = first; count = last - first + 1; }
    /* Assembly: DS switched, with string moves (ASSEMBLY.md). */
    asm push si
    asm push di
    asm push es
    asm push ds
    asm mov di, start
    asm mov bx, di
    asm add bx, 300h
    asm mov ax, di
    asm shl di, 1
    asm add di, ax
    asm mov si, di
    asm mov cx, count
    asm mov ax, g_E7FC
    asm mov dx, g_E7E8
    asm mov ds, ax
    asm mov es, dx
copy_loop:
    asm lodsb
    asm cmp al, es:[di]
    asm je same1
    asm mov byte ptr es:[bx], 1
same1:
    asm stosb
    asm lodsb
    asm cmp al, es:[di]
    asm je same2
    asm mov byte ptr es:[bx], 1
same2:
    asm stosb
    asm lodsb
    asm cmp al, es:[di]
    asm je same3
    asm mov byte ptr es:[bx], 1
same3:
    asm stosb
    asm inc bx
    asm loop copy_loop
    asm pop ds
    asm pop es
    asm pop di
    asm pop si
    FUN_0DE88(0, 0);
    if (first == -1) FUN_0F3BB(0, 255);
    else FUN_0F3BB(first, last);
}

void far FUN_0F280(void)
{
    FUN_0FBF9(0, 0, 0, 0, 0x32);
}

void far FUN_0F29D(void)
{
    int i;
    int j;

    FUN_0FBF9(0, 0, 0, 0, 0x32);
    for (i = 1; i < 24; i++) {
        j = i * 4;
        FUN_0FBF9(i, FUN_07A29(g_E7E2, j), FUN_07A29(g_E7E2, j + 1),
                  FUN_07A29(g_E7E2, j + 2), FUN_07A29(g_E7E2, j + 3));
    }
}

void far FUN_0F31B(int first, int last)
{
    int i;
    int j;

    if (last < first) {
        FUN_102E1(&first, &last);
    }
    if (first == 0) {
        FUN_0FBF9(0, 0, 0, 0, 0x32);
        first = 1;
    }
    for (i = first; i <= last; i++) {
        j = i * 4;
        FUN_0FBF9(i, FUN_07A29(g_E7E2, j), FUN_07A29(g_E7E2, j + 1),
                  FUN_07A29(g_E7E2, j + 2), FUN_07A29(g_E7E2, j + 3));
    }
}

void far FUN_0F3BB(int first, int last)
{
    int i;
    for (i = first; i <= last; i++)
        FUN_07A68(g_E7E0, i, 1);
}

void far FUN_0F3DE(int first, int last)
{
    int i;
    for (i = first; i <= last; i++)
        FUN_07A68(g_E7E0, i, 0);
}

void far FUN_0F400(int first, int last)
{
    int count;
    count = last - first + 1;
    /* Assembly: a string move (ASSEMBLY.md). */
    asm push es
    asm push di
    asm mov cx, count
    asm mov ax, cx
    asm shl cx, 1
    asm add cx, ax
    asm mov di, first
    asm mov ax, di
    asm shl di, 1
    asm add di, ax
    asm mov ax, g_E7E8
    asm mov es, ax
    asm mov al, 0
    asm rep stosb
    asm pop di
    asm pop es
}

void far FUN_0F435(void)
{
    FUN_10336((void _seg *)g_E7E6 + (void near *)0,
              (void _seg *)g_E7E8 + (void near *)0, 0x300);
}

void far FUN_0F454(void)
{
    FUN_10336((void _seg *)g_E7E8 + (void near *)0,
              (void _seg *)g_E7E6 + (void near *)0, 0x300);
    FUN_0F3BB(0, 255);
}

void far FUN_0F480(register int first, register int count, void *source)
{
    int data_seg;
    /* Assembly: DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    FUN_10336((void _seg *)g_E7E8 + (void near *)(first * 3),
              (void _seg *)data_seg + (void near *)source, count * 3);
    FUN_0F3BB(first, first + count - 1);
}

void far FUN_0F4C8(void)
{
    g_7844 = -1;
}

void far FUN_0F4D3(int color, int r1, int g1, int b1, int r2, int g2, int b2, int step)
{
    int db;
    int mode;
    int red;
    int blue;
    int green;
    register int dr;
    register int dg;

    dr = r2 - r1;
    dg = g2 - g1;
    db = b2 - b1;
    if (dr < 0) dr = -dr;
    if (dg < 0) dg = -dg;
    if (db < 0) db = -db;
    g_E85C = step;
    mode = 2;
    if (dr >= dg && dr >= db) mode = 0;
    else if (dg >= dr && dg >= db) mode = 1;
    if (g_7844 == -1) {
        g_7844 = 0;
        switch (mode) {
        case 0: g_E85E = r1; break;
        case 1: g_E85E = g1; break;
        case 2: g_E85E = b1; break;
        }
    }
    switch (mode) {
    case 0:
        red = g_E85E;
        green = (g2 - g1) * (g_E85E - r1) / (r2 - r1) + g1;
        blue = (b2 - b1) * (g_E85E - r1) / (r2 - r1) + b1;
        break;
    case 1:
        green = g_E85E;
        red = (r2 - r1) * (g_E85E - g1) / (g2 - g1) + r1;
        blue = (b2 - b1) * (g_E85E - g1) / (g2 - g1) + b1;
        break;
    case 2:
        blue = g_E85E;
        green = (g2 - g1) * (g_E85E - b1) / (b2 - b1) + g1;
        red = (r2 - r1) * (g_E85E - b1) / (b2 - b1) + r1;
        break;
    }
    switch (mode) {
    case 0: FUN_0F69F(&r1, &r2); break;
    case 1: FUN_0F69F(&g1, &g2); break;
    case 2: FUN_0F69F(&b1, &b2); break;
    }
    /* Assembly: BIOS call, int 10h set-DAC with mov dh, dl in the inline assembler's 88 encoding. */
    asm mov dx, red
    asm mov dh, dl
    asm mov ax, green
    asm mov ch, al
    asm mov ax, blue
    asm mov cl, al
    asm mov bx, color
    asm mov ax, 1010h
    asm int 10h
}

void far FUN_0F69F(register int *a, register int *b)
{
    if (g_7844 == 0) {
        if (*b > *a) {
            g_E85E += g_E85C;
            if (*b < g_E85E) {
                g_E85E = *b - 1;
                g_7844 = 1;
            }
        } else {
            g_E85E -= g_E85C;
            if (*a > g_E85E) {
                g_E85E = *a + 1;
                g_7844 = 1;
            }
        }
    } else {
        if (*b > *a) {
            g_E85E -= g_E85C;
            if (*a > g_E85E) {
                g_E85E = *a + 1;
                g_7844 = 0;
            }
        } else {
            g_E85E += g_E85C;
            if (*b < g_E85E) {
                g_E85E = *b - 1;
                g_7844 = 0;
            }
        }
    }
}

void far FUN_0F733(int first, register int count, int r1, int g1, int b1, int r2, int g2, int b2)
{
    int data_seg, red, green, blue, pos;
    register int i;
    /* Assembly: DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    for (i = 0; i < count; i++) {
        red = (r2 - r1) * i / (count - 1) + r1;
        green = (g2 - g1) * i / (count - 1) + g1;
        blue = (b2 - b1) * i / (count - 1) + b1;
        pos = (first + i) * 3;
        FUN_07A68(g_E7E8, pos, red);
        FUN_07A68(g_E7E8, pos + 1, green);
        FUN_07A68(g_E7E8, pos + 2, blue);
    }
    FUN_0F3BB(first, first + count - 1);
}


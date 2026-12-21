/* * FUN_0C54E: passes its four arguments on to FUN_0DE88, then calls FUN_07A68(g_E820, 0x12, 1).
   * FUN_0C57B: passes its four arguments to FUN_0DE88, then calls FUN_07A68(g_E820, 0x12, 2).
   * FUN_0C5A8: passes its four arguments on to FUN_0DE88, then calls FUN_07A68(g_E820, 0x12, 3).
   * FUN_0C5D5: passes its four arguments to FUN_0DE88, then calls FUN_07A68(g_E820, 0x12, 4).
   * FUN_0C602: passes its four words on to FUN_0DE88 (declared with three, hence the cast), then
   *   calls FUN_07A68(g_E820, 0x12, 5).
   * FUN_0C62F: stores its argument in g_783C.
   * FUN_0C63A: adds its argument to FUN_07A3D(g_E820, 0x10) and passes the sum to
   *   FUN_07A7D(g_E820, 0x44, sum).
   * FUN_0C662: calls FUN_07A68(g_E820, 0x4A, value) with its argument.
   * FUN_0C67A: calls FUN_07A7D(g_E820, 0x48, value) with its argument.
   * FUN_0C692: for i = 0..7 calls FUN_07A7D(g_E820, 2*i, values[i]) with its eight signed bytes.
   * FUN_0C6BD: for i = 0..15 calls FUN_07A68(g_E828, 0xF0 + i, values[i]) with its sixteen signed
   *   bytes, then calls FUN_0DE88(a, 0xF) (two words; MOM.H declares three, hence the cast).
   * FUN_0C701: calls FUN_07A68(g_E828, 16*i, value) for i = 0..15, then FUN_07A68(g_E820, n, value)
   *   for n = 0, 0x14, 0x24, 0x34 (an unused local set to 0xF0 keeps the 2-byte frame).
   * FUN_0C778: the reverse of FUN_0C701: stores FUN_07A29(g_E828, 16*i) in g_E800[i] for
   *   i = 0..15, then FUN_07A29(g_E820, n) for n = 0, 0x14, 0x24, 0x34 in g_E810[0..3].
   * FUN_0C7E6: the inverse of FUN_0C778: writes g_E800[i] back with FUN_07A68(g_E828, 16*i, ...)
   *   for i = 0..15, then g_E810[0..3] with FUN_07A68(g_E820, n, ...) for n = 0, 0x14, 0x24, 0x34.
   * FUN_0C863: formats a unit's name into g_D49A with FUN_08211 and draws it at (x, y) with
   *   FUN_0CC63; no return statement, so it returns FUN_0CC63's AX (the end x).
   * FUN_0C88F: the centred FUN_0C863: formats a unit's name into g_D49A with FUN_08211 and draws
   *   it centred on x with FUN_0CA11.
   * FUN_0C8BB: the right-aligned FUN_0C863: formats a unit's name into g_D49A with FUN_08211 and
   *   draws it ending at x with FUN_0C9DC; no return statement, so it returns FUN_0C9DC's AX.
   * FUN_0C8E7: the clipped FUN_0C863: formats a unit's name into g_D49A with FUN_08211 and draws
   *   it at (x, y) with FUN_0D400.
   * FUN_0C913: the clipped FUN_0C88F: formats a unit's name into g_D49A with FUN_08211 and draws
   *   it centred on x with FUN_0CB97.
   * FUN_0C93F: the clipped FUN_0C8BB: formats a unit's name into g_D49A with FUN_08211 and draws
   *   it ending at x with FUN_0CB62.
   * FUN_0C96B: formats a number in decimal with FUN_05CD0 (itoa) and draws it at (x, y) with
   *   FUN_0CC63, returning the end x.
   * FUN_0C9A2: the long version of FUN_0C96B: formats a long in decimal with FUN_05D12 (ltoa) and
   *   draws it at (x, y) with FUN_0CC63, returning the end x.
   * FUN_0C9DC: draws a string right-aligned so it ends at x: starts it at x - (FUN_0E26A(text) - 1)
   *   (the string's width less one) with FUN_0CC63, returning the end x.
   * FUN_0CA11: draws a string centred on x: starts it at x - FUN_0E26A(text) / 2 with FUN_0CC63,
   *   returning the end x.
   * FUN_0CA4C: the right-aligned FUN_0C96B: formats a number in decimal with FUN_05CD0 (itoa) and
   *   draws it ending at x with FUN_0C9DC, returning the end x.
   * FUN_0CA82: formats a number in decimal and draws it centred on x, returning the end x.
   * FUN_0CAB8: the right-aligned FUN_0C9A2: formats a long in decimal with FUN_05D12 (ltoa) and
   *   draws it ending at x with FUN_0C9DC, returning the end x.
   * FUN_0CAF1: the clipped FUN_0C96B: formats a number in decimal with FUN_05CD0 (itoa) and draws
   *   it at (x, y) with FUN_0D400 (void, cast to int: it leaves FUN_0D5BA's end x in AX),
   *   returning the end x.
   * FUN_0CB28: the clipped FUN_0C9A2: formats a long in decimal with FUN_05D12 (ltoa) and draws it
   *   at (x, y) with FUN_0D400 (cast to int, as in FUN_0CAF1), returning the end x.
   * FUN_0CB62: the clipped FUN_0C9DC: draws a string ending at x, starting it at
   *   x - (FUN_0E26A(text) - 1) with FUN_0D400 (cast to int, as in FUN_0CAF1), returning the end x.
   * FUN_0CB97: the clipped FUN_0CA11: draws a string centred on x, starting it at
   *   x - FUN_0E26A(text) / 2 with FUN_0D400 (cast to int, as in FUN_0CAF1), returning the end x.
   * FUN_0CBD2: the clipped FUN_0CA4C: formats a number in decimal with FUN_05CD0 (itoa) and draws
   *   it ending at x with FUN_0CB62, returning the end x.
   * FUN_0CC08: the clipped FUN_0CAB8: formats a long in decimal with FUN_05D12 (ltoa) and draws it
   *   ending at x with FUN_0CB62, returning the end x.
   * FUN_0CC41: clamps a negative width to 0 and passes its arguments on to FUN_0CC7C.
   * FUN_0CC63: draws a string at (x, y) with FUN_0CC7C, width 0; has no return statement, so it
   *   returns whatever FUN_0CC7C leaves in AX (FUN_0CE6D's end x), which some callers use.
   * FUN_0CC7C: draws a string with FUN_0CE6D, first (if style FUN_07A29(g_E820, 0x12) is nonzero)
   *   its shadow/outline copies at offsets chosen by the style in colour g_783C, then the text.
   * FUN_0CE6D: draws a string at (x, y) one character at a time (FUN_0DFCE, or FUN_0E042 when
   *   g_783E is set), handling control codes 1-4 (FUN_0D040/0D04E/0D075 when flag is set), 0x0D and
   *   0x14 (new line), 0x19 and 0x1D (absolute x from the next byte) and 0x15 (stop); a nonzero width
   *   justifies the first line by spreading the leftover pixels over its spaces; returns the end x.
   * FUN_0D035: sets g_783E to 1 (selects FUN_0E042 for FUN_0CE6D's character drawing).
   * FUN_0D040: selects colour block 0 with FUN_0D09C(0) (control code 1 in FUN_0CE6D).
   * FUN_0D04E: toggles between colour blocks 0 and 1: FUN_0D09C(0) if FUN_07A29(g_E820, 0x13) is 1,
   *   else FUN_0D09C(1) (control codes 2 and 4 in FUN_0CE6D).
   * FUN_0D075: toggles between colour blocks 0 and 2: FUN_0D09C(0) if FUN_07A29(g_E820, 0x13) is 2,
   *   else FUN_0D09C(2) (control code 3 in FUN_0CE6D).
   * FUN_0D09C: copies the eight words of g_E820 block n (offset 16*n + 0x14) to offsets 0..0xE,
   *   then stores n at offset 0x13 with FUN_07A68.
   * FUN_0D0F5: unless FUN_1130D() is 1 (then returns 0), draws a label and a number in boxes at
   *   (10x, 10y) with FUN_0D2B8: the text, then the value (FUN_05CD0, decimal) just right of it,
   *   with FUN_0DE88 set to (0, 0) meanwhile and then back to (g_E81A, g_E818) as saved; the
   *   text's length it counts goes unused.
   * FUN_0D192: unless FUN_1130D() is 1 (then returns 0), draws a text in a box at (10x, 10y) with
   *   FUN_0D2B8.
   * FUN_0D1B6: unless FUN_1130D() is 1 (then returns 0), formats a unit's name into g_D49A with
   *   FUN_08211 and draws it in a box at (10x, 10y) with FUN_0D2B8.
   * FUN_0D1F0: unless FUN_1130D() is 1 (then returns 0), formats a number in decimal with
   *   FUN_05CD0 (itoa) and draws it in a box at (10x, 10y) with FUN_0D2B8.
   * FUN_0D22D: the long version of FUN_0D1F0: unless FUN_1130D() is 1 (then returns 0), formats a
   *   long in decimal with FUN_05D12 (ltoa) and draws it in a box at (10x, 10y) with FUN_0D2B8.
   * FUN_0D26D: the unsigned version of FUN_0D1F0: unless FUN_1130D() is 1 (then returns 0), widens
   *   an unsigned number to an unsigned long, formats it in decimal with FUN_05CF8 (ultoa) and
   *   draws it in a box at (10x, 10y) with FUN_0D2B8.
   * FUN_0D2B8: draws a text in a box at (10x, 10y): saves g_76EC and the clip window, opens it to
   *   the full screen and resets FUN_0DE88's state, then (between FUN_12778 and FUN_1278A, and
   *   again after) fills a box sized to the text with FUN_0B2C4 and draws the text with FUN_0D400;
   *   restores what it saved.
   * FUN_0D400: the clipped FUN_0CC7C without width: draws the style's shadow/outline copies with
   *   FUN_0D5BA in colour g_783C (restoring the colour block after), then the text with FUN_0D5BA.
   * FUN_0D5BA: the clipped FUN_0CE6D: returns 0 if the line is off the window's top or bottom
   *   (g_76E0/g_76DC), x or x + width if it lies wholly right or left of it (g_76DE/g_76DA), else
   *   draws characters with FUN_0D6D3 (codes 1-4 as in FUN_0CE6D) until 0, 0x0D, 0x14, 0x15, 0x19
   *   or 0x1D, returning the end x.
   * FUN_0D7F5: returns g_E81A (FUN_0DE88's first setting, as FUN_0D0F5 restores it), copied
   *   through a local.
   * FUN_0D80A: returns g_E818 (FUN_0DE88's second setting, as FUN_0D0F5 restores it), copied
   *   through a local.
   * FUN_0D81F: returns g_E816, copied through a local.
   * FUN_0D834: returns g_E814, copied through a local.
   * FUN_0D849: formats a unit's name with FUN_08211 into g_D49A at the given offset.
   * FUN_0D866: returns FUN_07A29(g_E820, 0x44) - FUN_07A3D(g_E820, 0x10), copied through a local.
   * FUN_0D89A: trims a string in place: shifts it left past its leading spaces with FUN_06637
   *   and cuts off its trailing spaces.
   * FUN_0D8F9: draws text at (x, y) in a colour: FUN_0D915(x, y, text, 0, colour).
   * FUN_0D915: FUN_0CC7C with a colour: draws the style's shadow copies in colour g_783C with FUN_0DB23,
   *   then the text with FUN_0DB23.
   * FUN_0DB23: FUN_0CE6D with a colour: draws each character with FUN_0E0B6(x, y, c, colour);
   *   codes 0x0D/0x14 start a new line, 0x1D (not 0x19) sets x from the next byte, 0x15 stops.
   * FUN_0DCCC: draws text in a colour right-aligned so it ends at x: FUN_0D8F9 at x - (FUN_0E26A(text) - 1),
   *   returning what FUN_0D8F9 leaves in AX.
   * FUN_0DD03: draws text in a colour centred on x: FUN_0D8F9 at x - FUN_0E26A(text) / 2,
   *   returning what FUN_0D8F9 leaves in AX.
   * FUN_0DD40: draws text justified to a width in a colour: FUN_0D915(x, y, text, width, colour), width clamped to >= 0.
   * FUN_0DD64: the coloured FUN_0C863: formats a unit's name into g_D49A with FUN_08211 and draws it
   *   at (x, y) in a colour with FUN_0D8F9.
   * FUN_0DD92: the right-aligned FUN_0DD64: formats a unit's name into g_D49A with FUN_08211 and
   *   draws it in a colour so it ends at x with FUN_0DCCC.
   * FUN_0DDC0: formats a unit's name into g_D49A and draws it centred on x in a colour with FUN_0DD03.
   * FUN_0DDEE: formats a unit's name into g_D49A and draws it justified to a width in a colour.
   * FUN_0D6D3: draws character c (0x20..0x7E) of font g_E820 at (x, y): FUN_0DFCE when the glyph
   *   lies inside the clip window g_76DA..g_76E0, else FUN_0E2BF with the glyph clipped to it;
   *   returns the next x (x unchanged for a character outside the font). */
#include "MOM.H"
char g_E800[16];
char g_E810[4];
int g_E814;
int g_E816;
int g_E818;
int g_E81A;
int g_E81C;
int g_E81E;
int g_E820;
char g_E822[2];
int g_E824;
int g_E826;
int g_E828;
int g_76EC = -0x6000;
char g_76EE[334] = "\000\000\017\016\014\010\001\003\007\017\001\002\004\010\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000)$?\005bmW/S\021Jrr<jl3'\\=\010\015?\032%_\016\035\0078H_3\023NID<\014' \004[~\0129& ]UL}\027vF<\024\016\012\013\035\\/3 \033QoAy7~\023J3w\037~J]-P\025sEAgQlE183<\"#v#\022\036b\014 [1K\032\003:s\036J,\001\177F\032Vj\0003kJMT@hW?\025W\177.]\017g\004pXJb\177j\020aNR\037\036\035\027ssg\036q\005PKx\002Xi:-TLJ\023\0374u\037\015uVT U%Z\1776P3#uMPT\021.HT\020vgZ\036+fAx,y\002\010E\016`Q\001Ub\016?|\006\026\010<4\003 \030q\023[eUO2\006?j\026yGk\005\026t\017Z\0270hiUxKKQXiw";
int g_783C = 0;
int g_783E = 0;

void far FUN_0C54E(int a, int b, int c, int d)
{
    /* the call pushes four words, MOM.H declares three */
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 1);
}
void far FUN_0C57B(int a, int b, int c, int d)
{
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 2);
}
void far FUN_0C5A8(int a, int b, int c, int d)
{
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 3);
}
void far FUN_0C5D5(int a, int b, int c, int d)
{
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 4);
}
void far FUN_0C602(int a, int b, int c, int d)
{
    ((void (far *)(int, int, int, int))FUN_0DE88)(a, b, c, d);
    FUN_07A68(g_E820, 0x12, 5);
}
void far FUN_0C62F(int value)
{
    g_783C = value;
}
void far FUN_0C63A(int value)
{
    FUN_07A7D(g_E820, 0x44, FUN_07A3D(g_E820, 0x10) + value);
}
void far FUN_0C662(int value)
{
    FUN_07A68(g_E820, 0x4A, value);
}
void far FUN_0C67A(int value)
{
    FUN_07A7D(g_E820, 0x48, value);
}
void far FUN_0C692(char *values)
{
    int i;

    for (i = 0; i < 8; i++) {
        FUN_07A7D(g_E820, i + i, values[i]);
    }
}
void far FUN_0C6BD(int a, char *values)
{
    int base;
    int i;

    base = 0xF0;
    for (i = 0; i < 0x10; i++) {
        FUN_07A68(g_E828, base + i, values[i]);
    }
    /* the call pushes two words, MOM.H declares three */
    ((void (far *)(int, int))FUN_0DE88)(a, 0xF);
}
void far FUN_0C701(int value)
{
    int base;
    int i;

    base = 0xF0;
    for (i = 0; i < 0x10; i++) {
        FUN_07A68(g_E828, i * 16, value);
    }
    FUN_07A68(g_E820, 0, value);
    FUN_07A68(g_E820, 0x14, value);
    FUN_07A68(g_E820, 0x24, value);
    FUN_07A68(g_E820, 0x34, value);
}
void far FUN_0C778(void)
{
    int i;

    for (i = 0; i < 0x10; i++) {
        g_E800[i] = FUN_07A29(g_E828, i * 16);
    }
    g_E810[0] = FUN_07A29(g_E820, 0);
    g_E810[1] = FUN_07A29(g_E820, 0x14);
    g_E810[2] = FUN_07A29(g_E820, 0x24);
    g_E810[3] = FUN_07A29(g_E820, 0x34);
}
void far FUN_0C7E6(void)
{
    int i;

    for (i = 0; i < 0x10; i++) {
        FUN_07A68(g_E828, i * 16, g_E800[i]);
    }
    FUN_07A68(g_E820, 0, g_E810[0]);
    FUN_07A68(g_E820, 0x14, g_E810[1]);
    FUN_07A68(g_E820, 0x24, g_E810[2]);
    FUN_07A68(g_E820, 0x34, g_E810[3]);
}
int far FUN_0C863(int x, int y, struct s_938C far *unit)
{
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    /* no return statement: callers take FUN_0CC63's AX (the end x) as the result */
    FUN_0CC63(x, y, g_D49A);
}
void far FUN_0C88F(int x, int y, struct s_938C far *unit)
{
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    FUN_0CA11(x, y, g_D49A);
}
int far FUN_0C8BB(int x, int y, struct s_938C far *unit)
{
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    /* no return statement: callers take FUN_0C9DC's AX (the end x) as the result */
    FUN_0C9DC(x, y, g_D49A);
}
void far FUN_0C8E7(int x, int y, struct s_938C far *unit)
{
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    FUN_0D400(x, y, g_D49A);
}
void far FUN_0C913(int x, int y, struct s_938C far *unit)
{
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    FUN_0CB97(x, y, g_D49A);
}
void far FUN_0C93F(int x, int y, struct s_938C far *unit)
{
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    FUN_0CB62(x, y, g_D49A);
}
int far FUN_0C96B(int x, int y, int value)
{
    char number[10];
    int end;

    FUN_05CD0(value, number, 10);
    end = FUN_0CC63(x, y, number);
    return end;
}
int far FUN_0C9A2(int x, int y, long value)
{
    char number[10];
    int end;

    FUN_05D12(value, number, 10);
    end = FUN_0CC63(x, y, number);
    return end;
}
int far FUN_0C9DC(int x, int y, char *text)
{
    int w;
    int end;

    w = FUN_0E26A(text) - 1;
    end = FUN_0CC63(x - w, y, text);
    return end;
}
int far FUN_0CA11(int x, int y, char *text)
{
    int w;
    int end;

    w = FUN_0E26A(text);
    end = FUN_0CC63(x - w / 2, y, text);
    return end;
}
int far FUN_0CA4C(int x, int y, int value)
{
    char number[10];
    int end;

    FUN_05CD0(value, number, 10);
    end = FUN_0C9DC(x, y, number);
    return end;
}
int far FUN_0CA82(int x, int y, int value)
{
    char number[10];
    int end;

    FUN_05CD0(value, number, 10);
    end = FUN_0CA11(x, y, number);
    return end;
}
int far FUN_0CAB8(int x, int y, long value)
{
    char number[10];
    int end;

    FUN_05D12(value, number, 10);
    end = FUN_0C9DC(x, y, number);
    return end;
}
int far FUN_0CAF1(int x, int y, int value)
{
    char number[10];
    int end;

    FUN_05CD0(value, number, 10);
    /* FUN_0D400 is void but leaves FUN_0D5BA's end x in AX, which this caller uses */
    end = ((int (far *)(int, int, char *))FUN_0D400)(x, y, number);
    return end;
}
int far FUN_0CB28(int x, int y, long value)
{
    char number[10];
    int end;

    FUN_05D12(value, number, 10);
    /* FUN_0D400 is void but leaves FUN_0D5BA's end x in AX, which this caller uses */
    end = ((int (far *)(int, int, char *))FUN_0D400)(x, y, number);
    return end;
}
int far FUN_0CB62(int x, int y, char *text)
{
    int w;
    int end;

    w = FUN_0E26A(text) - 1;
    /* FUN_0D400 is void but leaves FUN_0D5BA's end x in AX, which this caller uses */
    end = ((int (far *)(int, int, char *))FUN_0D400)(x - w, y, text);
    return end;
}
int far FUN_0CB97(int x, int y, char *text)
{
    int w;
    int end;

    w = FUN_0E26A(text);
    /* FUN_0D400 is void but leaves FUN_0D5BA's end x in AX, which this caller uses */
    end = ((int (far *)(int, int, char *))FUN_0D400)(x - w / 2, y, text);
    return end;
}
int far FUN_0CBD2(int x, int y, int value)
{
    char number[10];
    int end;

    FUN_05CD0(value, number, 10);
    end = FUN_0CB62(x, y, number);
    return end;
}
int far FUN_0CC08(int x, int y, long value)
{
    char number[10];
    int end;

    FUN_05D12(value, number, 10);
    end = FUN_0CB62(x, y, number);
    return end;
}
void far FUN_0CC41(int x, int y, char *text, int width)
{
    if (width < 0) {
        width = 0;
    }
    FUN_0CC7C(x, y, text, width);
}
int far FUN_0CC63(int x, int y, char *text)
{
    /* no return statement: callers take FUN_0CC7C's AX (FUN_0CE6D's end x) as the result */
    FUN_0CC7C(x, y, text, 0);
}
void far FUN_0CC7C(int x, int y, char *text, int width)
{
    int style;
    int i;

    style = FUN_07A29(g_E820, 0x12);
    if (style != 0) {
        for (i = 0; i < 0x10; i++) {
            FUN_07A68(g_E820, i, g_783C);
        }
        g_783E = 1;
        if (style != 2) {
            FUN_0CE6D(x + 1, y + 1, text, 0, width);
            FUN_0CE6D(x, y + 1, text, 0, width);
            FUN_0CE6D(x + 1, y, text, 0, width);
        }
        if (style != 1 && style != 3) {
            FUN_0CE6D(x - 1, y, text, 0, width);
            FUN_0CE6D(x - 1, y - 1, text, 0, width);
            FUN_0CE6D(x, y - 1, text, 0, width);
        }
        if (style == 3 || style == 5) {
            FUN_0CE6D(x + 2, y + 2, text, 0, width);
            FUN_0CE6D(x + 1, y + 2, text, 0, width);
            FUN_0CE6D(x + 2, y + 1, text, 0, width);
        }
        if (style > 3) {
            FUN_0CE6D(x + 1, y - 1, text, 0, width);
            FUN_0CE6D(x - 1, y + 1, text, 0, width);
        }
        if (style == 5) {
            FUN_0CE6D(x + 2, y, text, 0, width);
            FUN_0CE6D(x, y + 2, text, 0, width);
        }
        FUN_0D09C(FUN_07A29(g_E820, 0x13));
    }
    g_783E = 0;
    FUN_0CE6D(x, y, text, 1, width);
}
int far FUN_0CE6D(int x, int y, char *text, int flag, int width)
{
    int i;
    int c;
    int spaces;
    int k;
    int rem;
    int extra;
    int j;

    i = 0;
    g_E81E = x;
    g_E81C = y;
    if (width != 0) {
        k = 0;
        rem = 0;
        j = 0;
        spaces = 0;
        for (; text[j] != 0 && text[j] != 0x0D && text[j] != 0x14 && text[j] != 0x19 &&
               text[j] != 0x15 && text[j] != 0x1D; j++) {
            if (text[j] == ' ') {
                spaces++;
            }
        }
        if (spaces == 0) {
            width = 0;
        }
        width -= FUN_0E26A(text);
        if (width <= 0) {
            width = 0;
        } else {
            rem = width % spaces;
            extra = width / spaces;
        }
    }
    for (; (c = text[i]) != 0; i++) {
        switch (c) {
        case 1:
            if (flag) {
                FUN_0D040();
            }
            break;
        case 2:
            if (flag) {
                FUN_0D04E();
            }
            break;
        case 3:
            if (flag) {
                FUN_0D075();
            }
            break;
        case 4:
            if (flag) {
                FUN_0D04E();
            }
            break;
        case 0x0D:
        case 0x14:
            g_E81C += FUN_07A3D(g_E820, 0x44);
            g_E81E = x;
            break;
        case 0x19:
        case 0x1D:
            g_E81E = x + (unsigned char)text[i + 1];
            i++;
            break;
        case 0x15:
            return g_E81E;
        default:
            if (g_783E == 0) {
                g_E81E = FUN_0DFCE(g_E81E, g_E81C, c);
            } else {
                g_E81E = FUN_0E042(g_E81E, g_E81C, c);
            }
            if (width != 0 && c == ' ') {
                g_E81E += extra;
                if (k < rem) {
                    g_E81E++;
                }
                k++;
            }
            break;
        }
    }
    return g_E81E;
}
void far FUN_0D035(void)
{
    g_783E = 1;
}
void far FUN_0D040(void)
{
    FUN_0D09C(0);
}
void far FUN_0D04E(void)
{
    FUN_0D09C(FUN_07A29(g_E820, 0x13) == 1 ? 0 : 1);
}
void far FUN_0D075(void)
{
    FUN_0D09C(FUN_07A29(g_E820, 0x13) == 2 ? 0 : 2);
}
void far FUN_0D09C(int n)
{
    int base;
    int i;

    base = n * 16 + 0x14;
    for (i = 0; i < 0x10; i += 2) {
        FUN_07A7D(g_E820, i, FUN_07A3D(g_E820, i + base));
    }
    FUN_07A68(g_E820, 0x13, n);
}
int far FUN_0D0F5(int x, int y, int value, char *text)
{
    char number[16];
    int w;
    int saved_E818;
    int saved_E81A;
    int i;

    if (FUN_1130D() == 1) {
        return 0;
    }
    for (i = 0; text[i] != 0; i++) {
    }
    saved_E81A = g_E81A;
    saved_E818 = g_E818;
    /* the call pushes two words, MOM.H declares three */
    ((void (far *)(int, int))FUN_0DE88)(0, 0);
    FUN_0D2B8(x, y, text);
    w = (FUN_0E26A(text) + 2) / 10;
    FUN_05CD0(value, number, 10);
    FUN_0D2B8(x + w + 1, y, number);
    ((void (far *)(int, int))FUN_0DE88)(saved_E81A, saved_E818);
}
int far FUN_0D192(int x, int y, char *text)
{
    if (FUN_1130D() == 1) {
        return 0;
    }
    FUN_0D2B8(x, y, text);
}
int far FUN_0D1B6(int x, int y, struct s_938C far *unit)
{
    if (FUN_1130D() == 1) {
        return 0;
    }
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    FUN_0D2B8(x, y, g_D49A);
}
int far FUN_0D1F0(int x, int y, int value)
{
    char number[16];

    if (FUN_1130D() == 1) {
        return 0;
    }
    FUN_05CD0(value, number, 10);
    FUN_0D2B8(x, y, number);
}
int far FUN_0D22D(int x, int y, long value)
{
    char number[16];

    if (FUN_1130D() == 1) {
        return 0;
    }
    FUN_05D12(value, number, 10);
    FUN_0D2B8(x, y, number);
}
int far FUN_0D26D(int x, int y, unsigned value)
{
    unsigned long n;
    char number[16];

    if (FUN_1130D() == 1) {
        return 0;
    }
    n = value;
    FUN_05CF8(n, number, 10);
    FUN_0D2B8(x, y, number);
}
void far FUN_0D2B8(int x, int y, char *text)
{
    int saved_E818;
    int saved_E81A;
    int left;
    int top;
    int right;
    int bottom;
    int saved_76EC;

    saved_76EC = g_76EC;
    x = x * 10;
    y = y * 10;
    left = g_76DA;
    top = g_76DC;
    right = g_76DE;
    bottom = g_76E0;
    FUN_0B250(0, 0, 0x13F, 0xC7);
    saved_E81A = g_E81A;
    saved_E818 = g_E818;
    /* the call pushes two words, MOM.H declares three */
    ((void (far *)(int, int))FUN_0DE88)(0, 0);
    FUN_12778();
    FUN_0B2C4(x - 3, y - 3, x + FUN_0E26A(text) + 4, y + FUN_07A29(g_E820, 0x10) + 5, 0);
    FUN_0D400(x + 1, y + 1, text);
    FUN_1278A();
    FUN_0B2C4(x - 3, y - 3, x + FUN_0E26A(text) + 4, y + FUN_07A29(g_E820, 0x10) + 5, 0);
    FUN_0D400(x + 1, y + 1, text);
    FUN_0B250(left, top, right, bottom);
    ((void (far *)(int, int))FUN_0DE88)(saved_E81A, saved_E818);
    g_76EC = saved_76EC;
}
void far FUN_0D400(int x, int y, char *text)
{
    int style;
    int i;

    style = FUN_07A29(g_E820, 0x12);
    if (style != 0) {
        for (i = 0; i < 0x10; i++) {
            FUN_07A68(g_E820, i, g_783C);
        }
        if (style != 2) {
            FUN_0D5BA(x + 1, y + 1, text, 0);
            FUN_0D5BA(x, y + 1, text, 0);
            FUN_0D5BA(x + 1, y, text, 0);
        }
        if (style != 1 && style != 3) {
            FUN_0D5BA(x - 1, y, text, 0);
            FUN_0D5BA(x - 1, y - 1, text, 0);
            FUN_0D5BA(x, y - 1, text, 0);
        }
        if (style == 3 || style == 5) {
            FUN_0D5BA(x + 2, y + 2, text, 0);
            FUN_0D5BA(x + 1, y + 2, text, 0);
            FUN_0D5BA(x + 2, y + 1, text, 0);
        }
        if (style > 3) {
            FUN_0D5BA(x + 1, y - 1, text, 0);
            FUN_0D5BA(x - 1, y + 1, text, 0);
        }
        if (style == 5) {
            FUN_0D5BA(x + 2, y, text, 0);
            FUN_0D5BA(x, y + 2, text, 0);
        }
        FUN_0D09C(FUN_07A29(g_E820, 0x13));
    }
    FUN_0D5BA(x, y, text, 1);
}
int far FUN_0D5BA(int x, int y, char *text, int flag)
{
    int i;
    int h;
    int w;
    int c;

    i = 0;
    g_E81E = x;
    g_E81C = y;
    h = FUN_07A3D(g_E820, 0x10);
    if (y > g_76E0) {
        return 0;
    }
    if (y + h <= g_76DC) {
        return 0;
    }
    if (x > g_76DE) {
        return x;
    }
    w = FUN_0E26A(text);
    if (x + w < g_76DA) {
        return x + w;
    }
    for (; (c = text[i]) != 0; i++) {
        switch (c) {
        case 1:
            if (flag) {
                FUN_0D040();
            }
            break;
        case 2:
            if (flag) {
                FUN_0D04E();
            }
            break;
        case 3:
            if (flag) {
                FUN_0D075();
            }
            break;
        case 4:
            if (flag) {
                FUN_0D04E();
            }
            break;
        case 0x0D:
        case 0x14:
        case 0x19:
        case 0x1D:
        case 0x15:
            goto done;
        default:
            g_E81E = FUN_0D6D3(g_E81E, g_E81C, c);
            break;
        }
    }
done:
    return g_E81E;
}
/* placeholder: the real routine (cs:0x1193-0x12B5) is even-sized, so this one must be even
   (10 bytes) for FUN_0DB23's word-aligned switch table to keep the executable's parity */
int far FUN_0D6D3(int x, int y, int c)
{
    int adv;
    int skipx;
    int h;
    int w;
    int spacing;
    int glyph;
    int skipy;
    int rows;

    glyph = c - 0x20;
    if (glyph < 0 || glyph > 0x5E) {
        return x;
    }
    /* Assembly: DS switched to the font segment g_E820 (ASSEMBLY.md). */
    asm {
        push ds
        mov ax, g_E820
        mov ds, ax
        mov ax, ds:[0x10]
        mov h, ax
        mov ax, ds:[0x48]
        mov spacing, ax
        mov bx, glyph
        mov al, [bx+0x4A]
        xor ah, ah
        mov w, ax
        pop ds
    }
    if (x >= g_76DA && x + w <= g_76DE && y >= g_76DC && y + h <= g_76E0) {
        adv = FUN_0DFCE(x, y, c);
    } else {
        adv = x + w + spacing;
        if (x < g_76DA) {
            skipx = g_76DA - x;
            if (skipx >= w) {
                goto done;
            }
            x = g_76DA;
            w -= skipx;
        } else {
            skipx = 0;
        }
        if (x + w > g_76DE) {
            w = g_76DE + 1 - x;
            if (w < 1) {
                goto done;
            }
        }
        if (y < g_76DC) {
            skipy = g_76DC - y;
            y = g_76DC;
        } else {
            skipy = 0;
        }
        rows = (y + h > g_76E0) ? g_76E0 + 1 - y : h;
        FUN_0E2BF(x, y, glyph, skipx, w, skipy, rows);
    }
done:
    return adv;
}
int far FUN_0D7F5(void)
{
    int value;

    value = g_E81A;
    return value;
}
int far FUN_0D80A(void)
{
    int value;

    value = g_E818;
    return value;
}
int far FUN_0D81F(void)
{
    int value;

    value = g_E816;
    return value;
}
int far FUN_0D834(void)
{
    int value;

    value = g_E814;
    return value;
}
void far FUN_0D849(int offset, struct s_912C far *unit)
{
    FUN_08211(g_D49A + offset, 0, unit);
}
int far FUN_0D866(void)
{
    int value;

    value = FUN_07A29(g_E820, 0x44) - FUN_07A3D(g_E820, 0x10);
    return value;
}
void far FUN_0D89A(char *s)
{
    int i;
    int last;
    int j;

    for (i = 0; s[i] == ' '; i++)
        ;
    FUN_06637(s, s + i);
    for (j = 0, last = -1; s[j] != 0; j++) {
        if (s[j] == ' ')
            last = j;
        else
            last = -1;
    }
    if (last != -1)
        s[last] = 0;
}
void far FUN_0D8F9(int x, int y, char *text, int colour)
{
    FUN_0D915(x, y, text, 0, colour);
}
void far FUN_0D915(int x, int y, char *text, int width, int colour)
{
    int style;
    int i;

    style = FUN_07A29(g_E820, 0x12);
    if (style != 0) {
        for (i = 0; i < 0x10; i++) {
            FUN_07A68(g_E820, i, g_783C);
        }
        if (style != 2) {
            FUN_0DB23(x + 1, y + 1, text, 0, width, colour);
            FUN_0DB23(x, y + 1, text, 0, width, colour);
            FUN_0DB23(x + 1, y, text, 0, width, colour);
        }
        if (style != 1 && style != 3) {
            FUN_0DB23(x - 1, y, text, 0, width, colour);
            FUN_0DB23(x - 1, y - 1, text, 0, width, colour);
            FUN_0DB23(x, y - 1, text, 0, width, colour);
        }
        if (style == 3 || style == 5) {
            FUN_0DB23(x + 2, y + 2, text, 0, width, colour);
            FUN_0DB23(x + 1, y + 2, text, 0, width, colour);
            FUN_0DB23(x + 2, y + 1, text, 0, width, colour);
        }
        if (style > 3) {
            FUN_0DB23(x + 1, y - 1, text, 0, width, colour);
            FUN_0DB23(x - 1, y + 1, text, 0, width, colour);
        }
        if (style == 5) {
            FUN_0DB23(x + 2, y, text, 0, width, colour);
            FUN_0DB23(x, y + 2, text, 0, width, colour);
        }
        FUN_0D09C(FUN_07A29(g_E820, 0x13));
    }
    FUN_0DB23(x, y, text, 1, width, colour);
}
int far FUN_0DB23(int x, int y, char *text, int flag, int width, int colour)
{
    int i;
    int c;
    int spaces;
    int k;
    int rem;
    int extra;
    int j;

    i = 0;
    g_E81E = x;
    g_E81C = y;
    if (width != 0) {
        k = 0;
        rem = 0;
        j = 0;
        spaces = 0;
        for (; text[j] != 0 && text[j] != 0x0D && text[j] != 0x14 && text[j] != 0x19 &&
               text[j] != 0x15 && text[j] != 0x1D; j++) {
            if (text[j] == ' ') {
                spaces++;
            }
        }
        if (spaces == 0) {
            width = 0;
        }
        width -= FUN_0E26A(text);
        if (width <= 0) {
            width = 0;
        } else {
            rem = width % spaces;
            extra = width / spaces;
        }
    }
    for (; (c = text[i]) != 0; i++) {
        switch (c) {
        case 1:
            if (flag) {
                FUN_0D040();
            }
            break;
        case 2:
            if (flag) {
                FUN_0D04E();
            }
            break;
        case 3:
            if (flag) {
                FUN_0D075();
            }
            break;
        case 4:
            if (flag) {
                FUN_0D04E();
            }
            break;
        case 0x0D:
        case 0x14:
            g_E81C += FUN_07A3D(g_E820, 0x44);
            g_E81E = x;
            break;
        case 0x1D:
            g_E81E = x + (unsigned char)text[i + 1];
            i++;
            break;
        case 0x15:
            return g_E81E;
        default:
            g_E81E = FUN_0E0B6(g_E81E, g_E81C, c, colour);
            if (width != 0 && c == ' ') {
                g_E81E += extra;
                if (k < rem) {
                    g_E81E++;
                }
                k++;
            }
            break;
        }
    }
    return g_E81E;
}
int far FUN_0DCCC(int x, int y, char *text, int colour)
{
    int w;
    int end;

    w = FUN_0E26A(text) - 1;
    /* FUN_0D8F9 is defined void, but this routine returns the AX it leaves */
    end = ((int (far *)(int, int, char *, int))FUN_0D8F9)(x - w, y, text, colour);
    return end;
}
int far FUN_0DD03(int x, int y, char *text, int colour)
{
    int w;
    int end;

    w = FUN_0E26A(text);
    /* FUN_0D8F9 is defined void, but this routine returns the AX it leaves */
    end = ((int (far *)(int, int, char *, int))FUN_0D8F9)(x - w / 2, y, text, colour);
    return end;
}
void far FUN_0DD40(int x, int y, char *text, int width, int colour)
{
    if (width < 0) {
        width = 0;
    }
    FUN_0D915(x, y, text, width, colour);
}
void far FUN_0DD64(int x, int y, struct s_938C far *unit, int colour)
{
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    FUN_0D8F9(x, y, g_D49A, colour);
}
void far FUN_0DD92(int x, int y, struct s_938C far *unit, int colour)
{
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    FUN_0DCCC(x, y, g_D49A, colour);
}
void far FUN_0DDC0(int x, int y, struct s_938C far *unit, int colour)
{
    FUN_08211(g_D49A, 0, (struct s_912C far *)unit);
    FUN_0DD03(x, y, g_D49A, colour);
}

void far FUN_0DDEE(int x, int y, struct s_912C far *unit, int width, int colour)
{
    FUN_08211(g_D49A, 0, unit);
    FUN_0DD40(x, y, g_D49A, width, colour);
}


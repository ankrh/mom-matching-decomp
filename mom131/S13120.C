/*
   FUN_1312F: copies a picture, including its 16-byte header, between segments.
   FUN_13176: initializes a picture header and clears its pixel data.
   FUN_131FA: shears a picture's columns p1..p3 vertically by an offset interpolated from p2 to p4.
   FUN_133FD: shifts each picture column vertically by its corresponding signed offset.
   FUN_1354E: shifts each picture row horizontally by its corresponding signed offset.
   FUN_136B6: initializes a picture header and fills its pixel data with a supplied byte.
   FUN_1373B: adds a byte value to each pixel in a rectangular area of a picture.
   FUN_137D9: replaces a selected pixel value in a rectangular area of a picture.
   FUN_1387D: replaces every nonzero picture pixel with a supplied byte.
   FUN_138DC: reads a picture header and loads its palette when the header indicates one.
   FUN_13913: draws the next picture frame at (p1, p2), advancing its frame and loading its palette if present.
   FUN_13A01: draws a picture's next animation frame at (p1, p2) clipped to g_76DA..g_76E0 (FUN_16452,
     FUN_16687 or FUN_16980), advancing its frame; returns 0 if wholly off-clip.
   FUN_13BBB: advances a picture's animation and decodes its frames into a destination segment.
   FUN_13D2C: masks and wraps a value using picture header bounds, then stores it in the header.
   FUN_13D92: clears the word at offset 4 in a picture header.
   FUN_13DA9: reads the word at offset 4 in a picture header.
   FUN_13DBE: reads the word at offset 6 in a picture header.
   FUN_13DD3: reads the word at offset 0 in a picture header.
   FUN_13DE7: reads the word at offset 2 in a picture header.
   FUN_13DFC: reads picture dimensions, prepares drawing coordinates, and draws the picture.
   FUN_13E7D: draws a picture mapped onto a four-corner quad, sorting the corners by x and
     drawing it in up to three vertical strips with FUN_17E33 or FUN_17FAF; returns 0 if off-clip.
   FUN_14F38: draws a picture along a line between two points using its height to form a quadrilateral.
   FUN_15073: computes the four corners of a p2 x p3 box at (*p4, *p5) rotated by angle p1 about its centre (FUN_17CFB/FUN_17D89).
   FUN_152D2: draws a picture at the given coordinates using its header dimensions.
   FUN_1530B: draws a picture at the given coordinates, clipped to g_76DA..g_76E0.
   FUN_15438: copies nonzero pixels from a picture onto another, clipped to its bounds.
   FUN_155A0: copies zero pixels from a picture onto another, clipped to its bounds.
   FUN_15708: clears picture pixels whose values fall within the supplied inclusive range.
   FUN_1576E: clears picture pixels outside a clipped rectangle, or clears the entire picture if it lies outside.
   FUN_15896: clears picture pixels inside a clipped rectangle, or clears the entire picture if it lies outside.
   FUN_1597C: calls FUN_159CF with a range from zero through p3 - 1.
   FUN_1599C: clamps the range to zero through p3 - 1 and calls FUN_159CF.
   FUN_159CF: gets the picture's 256-entry color values from FUN_1741E, scales each used one into p3 steps between their least and greatest, maps steps p4-p5 through the byte table p2 (others to 0xFF) and remaps the colors with FUN_173E7.
   FUN_15AE7: scales a picture by horizontal and vertical percentages, or clears it if too small.
   FUN_15BC0: stores a name and parameter, initializes data, and updates picture header words.
   FUN_15C35: advances g_E7DE's frame (wrapping to its loop frame), reads the frame's start and end offsets from EMM handle g_E5F4, loads that chunk of g_E860 entry g_E870 into page 1 (error 16 if over 64K) and draws it with FUN_113FE.
   FUN_15DA3: loads entry g_E870 of LBX file g_E860, skipping skip bytes and at most max_size, into
   EMM handle g_E5F4 in 16K pages from first_page, reporting errors through FUN_0919A.
   FUN_15F16: reads the word at offset 4 in the picture referenced by g_E7DE.
   FUN_15F2C: writes the word at offset 4 in the picture referenced by g_E7DE.
   FUN_15F44: reads a word from a picture header or from its associated file.
   FUN_15FD4: calls FUN_07A68 with offset 8 and value 1.
   FUN_15FEC: outlines a picture in colour p2: each transparent (0) pixel next to a solid one along its column, then along its row, is set to p2.
   FUN_160C6: like FUN_15FEC, outlines a picture in colour p2, but treats pixels above 0xDF as transparent too.
   FUN_161A8: replaces every pixel of colour p2 in a picture with a colour from the 8-byte table p3, stepping through the table in a triangular-number pattern.
   FUN_16217: draws the outline of a p4 x p5 rectangle at (p2, p3) in colour p6 into a picture, skipping pixels outside it (rows indexed by p5, not the picture's height).
   FUN_16368: finds the bounding rectangle of nonzero picture pixels.
 */
#include "MOM.H"
char g_E860[16];
int g_E870;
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
    /* Assembly: a string move, with ES saved around a far access (ASSEMBLY.md). */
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
    int width;
    int height;
    int x;
    long step;
    long acc;
    int shift;
    int keep;
    char far *pix;
    register int i;
    register int col;

    width = FUN_07A3D(p5, 0);
    height = FUN_07A3D(p5, 2);
    if (p1 < 0) p1 = 0;
    if (p3 > width) p3 = width;
    if (p1 > p3) {
        FUN_102E1(&p1, &p3);
        FUN_102E1(&p2, &p4);
    }
    acc = (long)p2 * 1000;
    if (p3 == p1) {
        step = 0;
    } else {
        step = (long)(p4 - p2) * 1000 / (p3 - p1);
    }
    pix = (char far *)FUN_07F20(p5 + 1);
    col = height * p1;
    for (x = p1; x <= p3; x++) {
        shift = acc / 1000;
        if (shift != 0) {
        if (shift < 0) {
            keep = height + shift;
            if (keep > 0) {
                for (i = col; i < col + keep; i++) pix[i] = pix[i - shift];
                for (i = keep; i < height; i++) pix[i + col] = 0;
            } else if (keep < 0) {
                for (i = col; i < col + height; i++) pix[i] = 0;
            }
        } else {
            keep = height - shift;
            if (keep > 0) {
                for (i = col + height - 1; i >= col + shift; i--) pix[i] = pix[i - shift];
                for (i = 0; i < shift; i++) pix[i + col] = 0;
            } else if (keep < 0) {
                for (i = col; i < col + height; i++) pix[i] = 0;
            }
        }
        }
        acc += step;
        col += height;
    }
}

void far FUN_133FD(signed char * p1, int p2)
{
    int width;
    int height;
    int x;
    int shift;
    int keep;
    char far *pix;
    register int i;
    register int col;

    width = FUN_07A3D(p2, 0);
    height = FUN_07A3D(p2, 2);
    pix = (char far *)FUN_07F20(p2 + 1);
    col = 0;
    for (x = 0; x < width; x++) {
        shift = p1[x];
        if (shift != 0) {
            if (shift < 0) {
                keep = height + shift;
                if (keep > 0) {
                    for (i = col; i < col + keep; i++) pix[i] = pix[i - shift];
                    for (i = keep; i < height; i++) pix[i + col] = 0;
                } else if (keep < 0) {
                    for (i = col; i < col + height; i++) pix[i] = 0;
                }
            } else {
                keep = height - shift;
                if (keep > 0) {
                    for (i = col + height - 1; i >= col + shift; i--) pix[i] = pix[i - shift];
                    for (i = 0; i < shift; i++) pix[i + col] = 0;
                } else if (keep < 0) {
                    for (i = col; i < col + height; i++) pix[i] = 0;
                }
            }
        }
        col += height;
    }
}

void far FUN_1354E(signed char * p1, int p2)
{
    int width, x, shift, unused, zero, keep, delta;
    char far *pix;
    int total;
    register int i, height;

    width = FUN_07A3D(p2, 0);
    height = FUN_07A3D(p2, 2);
    pix = (char far *)FUN_07F20(p2 + 1);
    zero = 0;
    total = width * height;
    for (x = 0; x < height; x++) {
        shift = p1[x];
        delta = shift * height;
        if (shift != 0) {
            if (shift < 0) {
                keep = width + shift;
                if (keep > 0) {
                    for (i = x; i < total; i += height) pix[i] = pix[i - delta];
                    for (i = x + height * keep; i < total; i += height) pix[i + zero] = 0;
                } else if (keep < 0) {
                    for (i = x; i < total; i += height) pix[i] = 0;
                }
            } else {
                keep = height - shift;
                if (keep > 0) {
                    unused = pix[i];
                    for (i = total - height + x; i >= 0; i -= height) pix[i] = pix[i - delta];
                    for (i = x; i < delta; i += height) pix[i] = 0;
                } else if (keep < 0) {
                    for (i = x; i < total; i += height) pix[i] = 0;
                }
            }
        }
    }
}

void far FUN_136B6(register int p1, int p2, int p3, int p4)
{
    int count;
    FUN_07A7D(p3, 0, p1);
    FUN_07A7D(p3, 2, p2);
    FUN_07A7D(p3, 4, 0xDE0A);
    FUN_07A7D(p3, 6, 0);
    FUN_07A7D(p3, 8, 0);
    count = p1 * p2;
    /* Assembly: a string move, with ES saved around a far access (ASSEMBLY.md). */
    asm push es
    asm push di
    asm mov ax, p3
    asm mov es, ax
    asm mov di, 16
    asm mov ax, p4
    asm mov cx, count
    asm rep stosb
    asm pop di
    asm pop es
}

void far FUN_1373B(int p1, int p2, int p3, int p4, int p5, int p6)
{
    int height, width, start, rows, columns, skip, value;
    width = FUN_07A3D(p5, 0);
    height = FUN_07A3D(p5, 2);
    rows = p4 - p2 + 1;
    start = p1 * height + 16 - height + rows + p2;
    skip = height - rows;
    columns = p3 - p1 + 1;
    value = p6;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push es
    asm push di
    asm mov si, start
    asm mov di, start
    asm mov bx, p6
    asm mov ax, skip
    asm mov bh, al
    asm mov cx, columns
    asm mov dx, rows
    asm mov ax, p5
    asm mov es, ax
    asm mov ds, ax
outer_loop:
    asm mov al, bh
    asm xor ah, ah
    asm add si, ax
    asm add di, ax
    asm mov dh, dl
inner_loop:
    asm lodsb
    asm add al, bl
    asm stosb
    asm dec dh
    asm jne inner_loop
    asm loop outer_loop
    asm pop di
    asm pop es
    asm pop si
    asm pop ds
}

void far FUN_137D9(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int height, width, start, rows, columns, skip;
    width = FUN_07A3D(p5, 0);
    height = FUN_07A3D(p5, 2);
    rows = p4 - p2 + 1;
    start = p1 * height + 16 - height + rows + p2;
    skip = height - rows;
    columns = p3 - p1 + 1;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push es
    asm push di
    asm mov si, start
    asm mov bx, p7
    asm mov ax, skip
    asm mov bh, al
    asm mov cx, columns
    asm mov dx, rows
    asm mov ax, p6
    asm mov ah, al
    asm mov di, p5
    asm mov es, di
    asm mov ds, di
    asm mov di, si
replace_outer:
    asm push ax
    asm mov al, bh
    asm xor ah, ah
    asm add si, ax
    asm add di, ax
    asm mov dh, dl
    asm pop ax
replace_inner:
    asm lodsb
    asm inc di
    asm cmp al, ah
    asm jne replace_next
    asm dec di
    asm mov al, bl
    asm stosb
replace_next:
    asm dec dh
    asm jne replace_inner
    asm loop replace_outer
    asm pop di
    asm pop es
    asm pop si
    asm pop ds
}

void far FUN_1387D(int p1, int p2)
{
    int height, width, count;
    width = FUN_07A3D(p1, 0);
    height = FUN_07A3D(p1, 2);
    count = width * height;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push es
    asm push di
    asm mov ax, p1
    asm mov es, ax
    asm mov di, 16
    asm mov cx, count
    asm mov dx, p2
    asm mov ds, ax
    asm mov si, 16
replace_nonzero:
    asm lodsb
    asm inc di
    asm cmp al, 0
    asm je replace_nonzero_next
    asm dec di
    asm mov al, dl
    asm stosb
replace_nonzero_next:
    asm loop replace_nonzero
    asm pop di
    asm pop es
    asm pop si
    asm pop ds
}

void far FUN_138DC(register int p1)
{
    struct s_138DC header;
    FUN_10336((void _seg *)0 + (void near *)&header, (void _seg *)p1 + (void near *)0, 16);
    if (header.f_0E != 0)
        FUN_0FE29(p1, 0);
}

void far FUN_13913(register int p1, register int p2, int p3)
{
    int flag, frame, bits, pixseg;
    struct s_138DC header;
    FUN_10336((void _seg *)0 + (void near *)&header, (void _seg *)p3 + (void near *)0, 16);
    frame = header.f_04;
    header.f_04++;
    if (header.f_04 >= header.f_06)
        FUN_07A7D(p3, 4, header.f_08);
    else
        FUN_07A7D(p3, 4, header.f_04);
    if (header.f_0E != 0)
        FUN_0FE29(p3, frame);
    if (header.f_0A == 0) {
        /* Assembly: ES saved around a far access (ASSEMBLY.md). */
        asm push es
        asm mov ax, p3
        asm mov es, ax
        asm mov bx, 0x11
        asm mov al, es:[bx]
        asm xor ah, ah
        asm mov flag, ax
        asm inc bx
        asm mov ax, frame
        asm shl ax, 1
        asm shl ax, 1
        asm add bx, ax
        asm mov ax, es:[bx]
        asm mov dx, es:[bx+2]
        asm mov bx, ax
        asm and bx, 0x0f
        asm inc bx
        asm mov bits, bx
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm add ax, p3
        asm mov pixseg, ax
        asm pop es
        if (flag == 0)
            FUN_12A6A(p1, p2, header.f_00, bits, pixseg);
        else
            FUN_12B6A(p1, p2, header.f_00, bits, pixseg);
    } else {
        FUN_12D5C(p1, p2, p3, frame);
    }
}

int far FUN_13A01(int p1, int p2, int p3)
{
    int flag, frame, x2, y2, w, h, skipx, skipy, bits, pixseg;
    struct s_138DC header;
    register int x, y;

    if (p1 > g_76DE) return 0;
    if (p2 > g_76E0) return 0;
    FUN_10336((void _seg *)0 + (void near *)&header, (void _seg *)p3 + (void near *)0, 16);
    x2 = p1 + header.f_00 - 1;
    if (x2 < g_76DA) return 0;
    y2 = p2 + header.f_02 - 1;
    if (y2 < g_76DC) return 0;
    if (p1 >= g_76DA) {
        skipx = 0;
        x = p1;
    } else {
        skipx = g_76DA - p1;
        x = g_76DA;
    }
    if (p2 >= g_76DC) {
        skipy = 0;
        y = p2;
    } else {
        skipy = g_76DC - p2;
        y = g_76DC;
    }
    w = (x2 < g_76DE ? x2 : g_76DE) - x + 1;
    h = (y2 < g_76E0 ? y2 : g_76E0) - y + 1;
    frame = header.f_04;
    header.f_04++;
    if (header.f_04 >= header.f_06)
        FUN_07A7D(p3, 4, header.f_08);
    else
        FUN_07A7D(p3, 4, header.f_04);
    if (header.f_0E != 0)
        FUN_0FE29(p3, frame);
    if (header.f_0A == 0) {
        /* Assembly: ES saved around a far access (ASSEMBLY.md). */
        asm push es
        asm mov ax, p3
        asm mov es, ax
        asm mov bx, 0x11
        asm mov al, es:[bx]
        asm xor ah, ah
        asm mov flag, ax
        asm inc bx
        asm mov ax, frame
        asm shl ax, 1
        asm shl ax, 1
        asm add bx, ax
        asm mov ax, es:[bx]
        asm mov dx, es:[bx+2]
        asm mov bx, ax
        asm and bx, 0x0f
        asm inc bx
        asm mov bits, bx
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm add ax, p3
        asm mov pixseg, ax
        asm pop es
        if (flag == 0)
            FUN_16452(x, y, w, h, skipx, skipy, bits, pixseg);
        else
            FUN_16687(x, y, w, h, skipx, skipy, bits, pixseg);
    } else {
        FUN_16980(x, y, w, h, skipx, skipy, p3, frame);
    }
}

void far FUN_13BBB(int p1, int p2)
{
    int flag, i, value, end, pos, page, handle, bits, pixseg;
    struct s_138DC header;
    register int frame, start;
    FUN_10336((void _seg *)0 + (void near *)&header, (void _seg *)p1 + (void near *)0, 16);
    frame = header.f_04;
    header.f_04++;
    if (header.f_04 >= header.f_06) FUN_07A7D(p1, 4, header.f_08);
    else FUN_07A7D(p1, 4, header.f_04);
    if (header.f_0E != 0) FUN_0FE29(p1, frame);
    FUN_16F96(p1, p2, frame);
    if (header.f_0A == 0) {
        value = FUN_07A29(p1, 16);
        if (value == 0) start = 0; else start = frame;
        end = frame;
        for (i = start; i <= end; i++) {
            /* Assembly: ES saved around a far access (ASSEMBLY.md). */
            asm push es
            asm mov ax, p1
            asm mov es, ax
            asm mov bx, 0x11
            asm mov al, es:[bx]
            asm xor ah, ah
            asm mov flag, ax
            asm inc bx
            asm mov ax, i
            asm shl ax, 1
            asm shl ax, 1
            asm add bx, ax
            asm mov ax, es:[bx]
            asm mov dx, es:[bx+2]
            asm mov bx, ax
            asm and bx, 0x0f
            asm inc bx
            asm mov bits, bx
            asm shr dx, 1
            asm rcr ax, 1
            asm shr dx, 1
            asm rcr ax, 1
            asm shr dx, 1
            asm rcr ax, 1
            asm shr dx, 1
            asm rcr ax, 1
            asm add ax, p1
            asm mov pixseg, ax
            asm pop es
            FUN_16FDA(bits, pixseg, p2);
        }
    } else {
        pos = header.f_0C + 16;
        page = header.f_0B;
        handle = header.f_0A;
        if (pos >= 0x4000) { pos -= 0x4000; page++; }
        /* Assembly: DS switched (ASSEMBLY.md); EMS interrupt. */
        asm push ds
        asm mov bx, page
        asm xor bh, bh
        asm mov dx, handle
        asm xor dh, dh
        asm mov ax, 0x4400
        asm int 0x67
        asm mov bx, pos
        asm mov ax, g_760C
        asm mov ds, ax
        asm mov al, [bx]
        asm xor ah, ah
        asm mov value, ax
        asm pop ds
        if (value == 0) start = 0; else start = frame;
        end = frame;
        for (i = start; i <= end; i++) FUN_17084(p1, i, p2);
    }
}

void far FUN_13D2C(register int p1, register unsigned p2)
{
    unsigned end, start, span;
    p2 = p2 & 0x7fff;
    end = FUN_07A3D(p1, 6);
    start = FUN_07A3D(p1, 8);
    span = end - start;
    if (p2 >= end)
        p2 = start + (p2 - end) % span;
    FUN_07A7D(p1, 4, p2);
}

void far FUN_13D92(int p1)
{
    FUN_07A7D(p1, 4, 0);
}

int far FUN_13DA9(int p1)
{
    return FUN_07A3D(p1, 4);
}

int far FUN_13DBE(int p1)
{
    return FUN_07A3D(p1, 6);
}

int far FUN_13DD3(int p1)
{
    return FUN_07A3D(p1, 0);
}

int far FUN_13DE7(int p1)
{
    return FUN_07A3D(p1, 2);
}

void far FUN_13DFC(int p1, int p2, int p3, int p4)
{
    int a, b, c, d, e, f, width;
    register int picture, height;
    picture = p4;
    width = FUN_07A3D(picture, 0);
    height = FUN_07A3D(picture, 2);
    FUN_15073(p3, width, height, &p1, &p2, &a, &b, &c, &d, &e, &f);
    FUN_13E7D(p1, p2, a, b, c, d, e, f, picture, height, width);
}

int far FUN_13E7D(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9,
                  unsigned p10, unsigned p11)
{
    int i, j;
    unsigned x[4], y[4];
    int k[4];
    int col, row, dstep, dstepi, ymin, ymax, dfrac, drow, u0, ub, u, ua, v0, v, va, w, wb;
    int width;
    int sa, sb, mono, skip;
    unsigned h2, h1;
    int src;
    register unsigned h;
    register int t;

    h = p10;
    mono = FUN_07A29(p9, 8);
    x[0] = p1;
    x[1] = p3;
    x[2] = p5;
    x[3] = p7;
    y[0] = p2;
    y[1] = p4;
    y[2] = p6;
    y[3] = p8;
    k[0] = 1;
    k[1] = 2;
    k[2] = 3;
    k[3] = 4;
    ymax = 10000;
    ymin = 0;
    for (i = 0; i < 4; i++) {
        if (y[i] < ymin) ymin = y[i];
        if (y[i] > ymax) ymax = y[i];
        for (j = 0; j < 3; j++) {
            if (x[j] > x[j + 1]) {
                FUN_102E1(&x[j], &x[j + 1]);
                FUN_102E1(&y[j], &y[j + 1]);
                FUN_102E1(&k[j], &k[j + 1]);
            }
        }
    }
    if (x[0] > g_76DE || x[3] < g_76DA || ymin > g_76E0 || ymax < g_76DC) return 0;
    if (x[0] == x[1]) {
        if (y[0] > y[1]) {
            FUN_102E1(&x[0], &x[1]);
            FUN_102E1(&y[0], &y[1]);
            FUN_102E1(&k[0], &k[1]);
        }
        col = x[0];
        row = y[0];
        h1 = y[1] - y[0] + 1;
        dstep = 0;
        width = x[2] - x[0] + 1;
        dstepi = 0;
        dfrac = 0;
        drow = 0;
        switch (k[0]) {
        case 1:
            src = 0;
            sb = 1;
            sa = h;
            t = 0;
            u = ((long)p11 << 8) / (x[2] - x[0] + 1);
            v = ((long)h << 8) / (y[1] - y[0] + 1);
            w = 0;
            break;
        case 2:
            src = (p11 - 1) * h;
            sb = -h;
            sa = 1;
            u = ((long)h << 8) / (x[2] - x[0] + 1);
            t = 0;
            w = 0;
            v = ((long)p11 << 8) / (y[1] - y[0] + 1);
            break;
        case 3:
            src = p11 * h - 1;
            sb = -1;
            sa = -h;
            u = ((long)p11 << 8) / (x[2] - x[0] + 1);
            t = 0;
            w = 0;
            v = ((long)h << 8) / (y[1] - y[0] + 1);
            break;
        case 4:
            src = h - 1;
            sb = h;
            sa = -1;
            t = 0;
            u = ((long)h << 8) / (x[2] - x[0] + 1);
            v = ((long)p11 << 8) / (y[1] - y[0] + 1);
            w = 0;
            break;
        }
        u0 = 0;
        if (t >= 256) {
            u0 = t / 256 * sb;
            t = t % 256;
        }
        if (u >= 256) {
            u0 += u / 256 * sa;
            u = u % 256;
        }
        v0 = 0;
        if (v >= 256) {
            v0 = v / 256 * sb;
            v = v % 256;
        }
        if (w >= 256) {
            v0 += w / 256 * sa;
            w = w % 256;
        }
        if (x[2] >= g_76DA && x[0] <= g_76DE) {
            skip = g_76DA - x[0] - 1;
            if (g_76DE < x[2]) width = g_76DE - x[0] + 1;
            if (mono == 0)
                FUN_17E33(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, sb,
                          u, sa, v0, v, sb, w, sa, skip, g_76DA * 80, (g_76DE + 1) * 80);
            else
                FUN_17FAF(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, sb,
                          u, sa, v0, v, sb, w, sa, skip, g_76DA * 80, (g_76DE + 1) * 80);
        }
    } else {
        col = x[0];
        row = y[0];
        width = x[1] - x[0] + 1;
        if (y[1] < y[0]) {
            h2 = (y[2] - y[0]) * (x[1] - x[0]) / (x[2] - x[0]) + y[0] - y[1] + 1;
            if (h1 < 1) h1 = 1;
        } else {
            h2 = (y[0] - y[2]) * (x[1] - x[0]) / (x[2] - x[0]) + y[1] - y[0] + 1;
        }
        h1 = 1;
        dstep = ((h2 - h1) << 8) / (width - 1);
        drow = -80;
        if (y[1] < y[2])
            dfrac = ((y[0] - y[1]) << 8) / (x[1] - x[0]);
        else
            dfrac = ((y[0] - y[2]) << 8) / (x[2] - x[0]);
        if (dfrac < 256) {
            dstepi = 0;
        } else {
            dstepi = dfrac / 256 * -80;
            dfrac = dfrac % 256;
        }
        if (k[0] == 1 || k[0] == 3) {
            if (y[1] < y[2]) {
                w = ((long)(p11 - 1) << 8) / (h2 - 1);
                v = (int)(((long)(h - 1) << 8) * (x[1] - x[0]) / (h2 - 1)) / (long)(x[2] - x[0]);
            } else {
                w = (int)(((long)(p11 - 1) << 8) * (x[1] - x[0]) / (h2 - 1)) / (long)(x[2] - x[0]);
                v = ((long)(h - 1) << 8) / (h2 - 1);
            }
        } else {
            if (y[1] < y[2]) {
                w = (int)(((long)(p11 - 1) << 8) * (x[3] - x[2]) / (h2 - 1)) / (long)(x[3] - x[1]);
                v = ((long)(h - 1) << 8) / (h2 - 1);
            } else {
                w = ((long)(p11 - 1) << 8) / (h2 - 1);
                v = (int)(((long)(h - 1) << 8) * (x[1] - x[0]) / (h2 - 1)) / (long)(x[2] - x[0]);
            }
        }
        switch (k[0]) {
        case 1:
            src = 0;
            ub = 1;
            ua = h;
            va = 1;
            wb = -h;
            t = 0;
            if (y[1] < y[2])
                u = ((long)(p11 - 1) << 8) / (x[1] - x[0]);
            else
                u = ((long)(p11 - 1) << 8) / (x[2] - x[0]);
            break;
        case 2:
            src = (p11 - 1) * h;
            ub = 1;
            ua = -h;
            va = -1;
            wb = -h;
            u = 0;
            if (y[1] < y[2])
                t = ((long)(h - 1) << 8) / (x[1] - x[0]);
            else
                t = ((long)(h - 1) << 8) / (x[2] - x[0]);
            break;
        case 3:
            src = p11 * h - 1;
            ub = -1;
            ua = -h;
            va = -1;
            wb = h;
            t = 0;
            if (y[1] < y[2])
                u = ((long)(p11 - 1) << 8) / (x[1] - x[0]);
            else
                u = ((long)(p11 - 1) << 8) / (x[2] - x[0]);
            break;
        case 4:
            src = h - 1;
            ub = -1;
            ua = h;
            va = 1;
            wb = h;
            u = 0;
            if (y[1] < y[2])
                t = ((long)(h - 1) << 8) / (x[1] - x[0]);
            else
                t = ((long)(h - 1) << 8) / (x[2] - x[0]);
            break;
        }
        u0 = 0;
        if (t >= 256) {
            u0 = t / 256 * ub;
            t = t % 256;
        }
        if (u >= 256) {
            u0 += u / 256 * ua;
            u = u % 256;
        }
        v0 = 0;
        if (v >= 256) {
            v0 = v / 256 * va;
            v = v % 256;
        }
        if (w >= 256) {
            v0 += w / 256 * wb;
            w = w % 256;
        }
        if (x[1] >= g_76DA && x[0] <= g_76DE) {
            skip = g_76DA - x[0] - 1;
            if (g_76DE < x[1]) width = g_76DE - x[0] + 1;
            if (mono == 0)
                FUN_17E33(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, g_76DA * 80, (g_76DE + 1) * 80);
            else
                FUN_17FAF(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, g_76DA * 80, (g_76DE + 1) * 80);
        }
        col = x[1];
        width = x[2] - x[1] + 1;
        h1 = h2;
        dstep = 0;
        if (y[1] < y[2]) {
            row = y[1];
            drow = 80;
            dfrac = ((y[3] - y[1]) << 8) / (x[3] - x[1]);
            if (dfrac < 256) {
                dstepi = 0;
            } else {
                dstepi = dfrac / 256 * 80;
                dfrac = dfrac % 256;
            }
        } else {
            row = y[0] - (y[0] - y[2]) * (x[1] - x[0]) / (x[2] - x[0]);
        }
        switch (k[0]) {
        case 1:
            if (y[1] < y[2]) {
                src = (p11 - 1) * h;
                u = 0;
                t = ((h - 1) << 8) / (x[3] - x[1]);
            } else {
                src = (int)((long)(p11 - 1) * (x[1] - x[0]) / (x[2] - x[0])) * h;
            }
            break;
        case 2:
            if (y[1] < y[2]) {
                src = p11 * h - 1;
                u = ((p11 - 1) << 8) / (x[3] - x[1]);
                t = 0;
            } else {
                src = (p11 - 1) * h + (int)((long)(h - 1) * (x[1] - x[0]) / (x[2] - x[0]));
            }
            break;
        case 3:
            if (y[1] < y[2]) {
                src = h - 1;
                u = 0;
                t = ((h - 1) << 8) / (x[3] - x[1]);
            } else {
                src = p11 * h - 1 - (int)((long)(p11 - 1) * (x[1] - x[0]) / (x[2] - x[0])) * h;
            }
            break;
        case 4:
            if (y[1] < y[2]) {
                src = 0;
                u = ((p11 - 1) << 8) / (x[3] - x[1]);
                t = 0;
            } else {
                src = h - 1 - (int)((long)(h - 1) * (x[1] - x[0]) / (x[2] - x[0]));
            }
            break;
        }
        if (y[1] < y[2]) {
            u0 = 0;
            if (t >= 256) {
                u0 = t / 256 * ub;
                t = t % 256;
            }
            if (u >= 256) {
                u0 += u / 256 * ua;
                u = u % 256;
            }
        }
        if (x[2] >= g_76DA && x[1] <= g_76DE) {
            skip = g_76DA - x[1] - 1;
            if (g_76DE < x[2]) width = g_76DE - x[1] + 1;
            if (mono == 0)
                FUN_17E33(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, g_76DA * 80, (g_76DE + 1) * 80);
            else
                FUN_17FAF(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, g_76DA * 80, (g_76DE + 1) * 80);
        }
        col = x[2];
        width = x[3] - x[2] + 1;
        dstep = -(((h2 - 1) << 8) / (width - 1));
        if (y[1] < y[2]) {
            row = y[3] - (y[3] - y[1]) * (x[3] - x[2]) / (x[3] - x[1]);
        } else {
            row = y[2];
            drow = 80;
            dfrac = ((y[3] - y[2]) << 8) / (x[3] - x[2]);
            if (dfrac < 256) {
                dstepi = 0;
            } else {
                dstepi = dfrac / 256 * 80;
                dfrac = dfrac % 256;
            }
        }
        switch (k[0]) {
        case 1:
            if (y[1] < y[2]) {
                src = (int)((long)(h - 1) * (x[2] - x[1]) / (x[3] - x[1])) + (p11 - 1) * h;
            } else {
                src = (p11 - 1) * h;
                u = 0;
                t = ((h - 1) << 8) / (x[3] - x[2]);
            }
            break;
        case 2:
            if (y[1] < y[2]) {
                src = p11 * h - 1 - (int)((long)(p11 - 1) * (x[2] - x[1]) / (x[3] - x[1])) * h;
            } else {
                src = p11 * h - 1;
                u = ((p11 - 1) << 8) / (x[3] - x[2]);
                t = 0;
            }
            break;
        case 3:
            if (y[1] < y[2]) {
                src = h - 1 - (int)((long)(h - 1) * (x[2] - x[1]) / (x[3] - x[1]));
            } else {
                src = h - 1;
                u = 0;
                t = ((h - 1) << 8) / (x[3] - x[2]);
            }
            break;
        case 4:
            if (y[1] < y[2]) {
                src = (int)((long)(p11 - 1) * (x[2] - x[1]) / (x[3] - x[1])) * h;
            } else {
                src = 0;
                u = ((p11 - 1) << 8) / (x[3] - x[2]);
                t = 0;
            }
            break;
        }
        if (y[1] >= y[2]) {
            u0 = 0;
            if (t >= 256) {
                u0 = t / 256 * ub;
                t = t % 256;
            }
            if (u >= 256) {
                u0 += u / 256 * ua;
                u = u % 256;
            }
        }
        if (x[3] >= g_76DA && x[2] <= g_76DE) {
            skip = g_76DA - x[2] - 1;
            if (g_76DE < x[3]) width = g_76DE - x[2] + 1;
            if (mono == 0)
                FUN_17E33(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, g_76DA * 80, (g_76DE + 1) * 80);
            else
                FUN_17FAF(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, g_76DA * 80, (g_76DE + 1) * 80);
        }
    }
}

void far FUN_14F38(register int p1, int p2, int p3, int p4, int p5)
{
    int a, b, c, d, dy, dx, width, angle, flag, turn, ox, oy;
    register int height;
    width = FUN_07A3D(p5, 0);
    height = FUN_07A3D(p5, 2);
    flag = FUN_07A3D(p5, 8);
    dx = p3 - p1;
    dy = p4 - p2;
    angle = FUN_17BF5(dx, dy);
    turn = 90 - angle;
    if (turn < 0) turn += 360;
    ox = FUN_17CFB(turn, height) / 2;
    oy = FUN_17D89(turn, height) / 2;
    p1 += ox;
    p2 -= oy;
    p3 += ox;
    p4 -= oy;
    a = p3 - FUN_17D89(angle, height * 12) / 10;
    b = p4 + FUN_17CFB(angle, height);
    c = p1 - FUN_17D89(angle, height * 12) / 10;
    d = p2 + FUN_17CFB(angle, height);
    FUN_13E7D(p1, p2, p3, p4, a, b, c, d, p5, height, width);
}

void far FUN_15073(int p1, int p2, int p3, int *p4, int *p5, int *p6, int *p7, int *p8, int *p9, int *p10, int *p11)
{
    int cx;
    int cy;
    int t;

    cx = *p4 + p2 / 2;
    cy = *p5 + p3 / 2;
    *p6 = *p4 + p2 - 1;
    *p7 = *p5;
    *p8 = *p4 + p2 - 1;
    *p9 = *p5 + p3 - 1;
    *p10 = *p4;
    *p11 = *p5 + p3 - 1;
    t = *p4;
    *p4 = cx + FUN_17CFB(p1, *p4 - cx) - FUN_17D89(p1, (*p5 - cy) * 12) / 10;
    *p5 = cy + FUN_17CFB(p1, *p5 - cy) + FUN_17D89(p1, (t - cx) * 22) / 25;
    t = *p6;
    *p6 = cx + FUN_17CFB(p1, *p6 - cx) - FUN_17D89(p1, (*p7 - cy) * 12) / 10;
    *p7 = cy + FUN_17CFB(p1, *p7 - cy) + FUN_17D89(p1, (t - cx) * 22) / 25;
    t = *p8;
    *p8 = cx + FUN_17CFB(p1, *p8 - cx) - FUN_17D89(p1, (*p9 - cy) * 12) / 10;
    *p9 = cy + FUN_17CFB(p1, *p9 - cy) + FUN_17D89(p1, (t - cx) * 22) / 25;
    t = *p10;
    *p10 = cx + FUN_17CFB(p1, *p10 - cx) - FUN_17D89(p1, (*p11 - cy) * 12) / 10;
    *p11 = cy + FUN_17CFB(p1, *p11 - cy) + FUN_17D89(p1, (t - cx) * 22) / 25;
}

void far FUN_152D2(int p1, int p2, register int p3)
{
    FUN_171E3(p1, p2, 16, p3, FUN_07A3D(p3, 0), FUN_07A3D(p3, 2), 0);
}

int far FUN_1530B(register int p1, register int p2, int p3)
{
    int x2, y2, skip, width, height, skipx, skipy, x, y, h, w, start;
    if (p1 > g_76DE) return 0;
    if (p2 > g_76E0) return 0;
    width = FUN_07A3D(p3, 0);
    height = FUN_07A3D(p3, 2);
    x2 = p1 + width - 1;
    if (x2 < g_76DA) return 0;
    y2 = p2 + height - 1;
    if (y2 < g_76DC) return 0;
    if (p1 >= g_76DA) { skipx = 0; x = p1; }
    else { skipx = g_76DA - p1; x = g_76DA; }
    if (p2 >= g_76DC) { skipy = 0; y = p2; }
    else { skipy = g_76DC - p2; y = g_76DC; }
    w = (x2 < g_76DE ? x2 : g_76DE) - x + 1;
    if (w > width) w = width;
    h = (y2 < g_76E0 ? y2 : g_76E0) - y + 1;
    if (h > height) h = height;
    start = skipx * height + skipy + 16;
    skip = height - h;
    FUN_171E3(x, y, start, p3, w, h, skip);
}

int far FUN_15438(int p1, int p2, int p3, int p4)
{
    int x2, y2, srcskip, dstskip, width, sx, sy, dx, dy, w, srcoff, dstoff;
    register int height, h;
    width = FUN_07A3D(p3, 0);
    height = FUN_07A3D(p3, 2);
    if (width - 1 < p1) return 0;
    if (height - 1 < p2) return 0;
    x2 = p1 + FUN_07A3D(p4, 0) - 1;
    if (x2 < 0) return 0;
    y2 = p2 + FUN_07A3D(p4, 2) - 1;
    if (y2 < 0) return 0;
    if (p1 >= 0) { sx = 0; dx = p1; }
    else { sx = -p1; dx = 0; }
    if (p2 >= 0) { sy = 0; dy = p2; }
    else { sy = -p2; dy = 0; }
    w = (width - 1 > x2 ? x2 - dx + 1 : width - dx);
    if (w > width) w = width;
    h = (height - 1 > y2 ? y2 : height - 1) - dy + 1;
    if (h > height) h = height;
    dstoff = dx * height + dy + 16;
    dstskip = height - h;
    srcoff = FUN_07A3D(p4, 2) * sx + sy + 16;
    srcskip = FUN_07A3D(p4, 2) - h;
    FUN_1735A(dstoff, p3, srcoff, p4, dstskip, srcskip, w, h);
}

int far FUN_155A0(int p1, int p2, int p3, int p4)
{
    int x2, y2, srcskip, dstskip, width, sx, sy, dx, dy, w, srcoff, dstoff;
    register int height, h;
    width = FUN_07A3D(p3, 0);
    height = FUN_07A3D(p3, 2);
    if (width - 1 < p1) return 0;
    if (height - 1 < p2) return 0;
    x2 = p1 + FUN_07A3D(p4, 0) - 1;
    if (x2 < 0) return 0;
    y2 = p2 + FUN_07A3D(p4, 2) - 1;
    if (y2 < 0) return 0;
    if (p1 >= 0) { sx = 0; dx = p1; }
    else { sx = -p1; dx = 0; }
    if (p2 >= 0) { sy = 0; dy = p2; }
    else { sy = -p2; dy = 0; }
    w = (width - 1 > x2 ? x2 - dx + 1 : width - dx);
    if (w > width) w = width;
    h = (height - 1 > y2 ? y2 : height - 1) - dy + 1;
    if (h > height) h = height;
    dstoff = dx * height + dy + 16;
    dstskip = height - h;
    srcoff = FUN_07A3D(p4, 2) * sx + sy + 16;
    srcskip = FUN_07A3D(p4, 2) - h;
    FUN_17494(dstoff, p3, srcoff, p4, dstskip, srcskip, w, h);
}

void far FUN_15708(int p1, int p2, int p3)
{
    int count, width, height;
    width = FUN_07A3D(p1, 0);
    height = FUN_07A3D(p1, 2);
    count = width * height;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    asm mov si, 16
    asm mov di, 16
    asm mov cx, count
    asm mov bx, p2
    asm mov dx, p3
    asm mov ax, p1
    asm mov es, ax
    asm mov ds, ax
clear_range_loop:
    asm lodsb
    asm cmp al, bl
    asm jb clear_range_next
    asm cmp al, dl
    asm ja clear_range_next
    asm xor al, al
    asm stosb
    asm dec di
clear_range_next:
    asm inc di
    asm loop clear_range_loop
    asm pop di
    asm pop si
    asm pop es
    asm pop ds
}

int far FUN_1576E(int p1, int p2, register int p3, int p4, int p5)
{
    int width, x, remaining;
    register int height;
    width = FUN_07A3D(p5, 0);
    height = FUN_07A3D(p5, 2);
    if (p1 >= width || p2 >= height || p3 < 0 || p4 < 0) {
        FUN_174DF(16, p5, height * width);
        return 0;
    }
    if (p1 < 0) p1 = 0;
    if (p2 < 0) p2 = 0;
    if (p3 > width - 1) p3 = width - 1;
    if (p4 > height - 1) p4 = height - 1;
    if (p1 > 0) FUN_174DF(16, p5, p1 * height);
    remaining = height - 1 - p4;
    for (x = p1; x <= p3; x++) {
        if (p2) FUN_174DF(x * height + 16, p5, p2);
        if (remaining) FUN_174DF(x * height + p4 + 16, p5, remaining);
    }
    if (width - 1 > p3) FUN_174DF(p3 * height + 16, p5, (width - p3) * height);
}

int far FUN_15896(int p1, int p2, int p3, int p4, int p5)
{
    int width, height, skip, start, columns, rows;
    width = FUN_07A3D(p5, 0);
    height = FUN_07A3D(p5, 2);
    if (p1 >= width || p2 >= height || p3 < 0 || p4 < 0) {
        FUN_174DF(16, p5, height * width);
        return 0;
    }
    if (p1 < 0) p1 = 0;
    if (p2 < 0) p2 = 0;
    if (p3 > width - 1) p3 = width - 1;
    if (p4 > height - 1) p4 = height - 1;
    rows = p4 - p2 + 1;
    skip = height - rows;
    start = p1 * height + p2;
    columns = p3 - p1 + 1;
    /* Assembly: ES saved around a far access and string moves (ASSEMBLY.md). */
    asm push di
    asm push es
    asm mov dx, rows
    asm mov bx, columns
    asm mov si, skip
    asm mov di, start
    asm mov ax, p5
    asm inc ax
    asm mov es, ax
    asm xor al, al
clear_rectangle:
    asm mov cx, dx
    asm rep stosb
    asm add di, si
    asm dec bx
    asm jne clear_rectangle
    asm pop es
    asm pop di
}

void far FUN_1597C(int p1, int p2, register int p3)
{
    FUN_159CF(p1, p2, p3, 0, p3 - 1);
}

void far FUN_1599C(int p1, int p2, register int p3, register int p4, int p5)
{
    if (p4 < 0) p4 = 0;
    if (p5 >= p3) p5 = p3 - 1;
    FUN_159CF(p1, p2, p3, p4, p5);
}

int far FUN_159CF(int p1, int p2, int p3, int p4, int p5)
{
    register int i;
    register unsigned char *tbl = (unsigned char *)p2;
    unsigned char lo, hi;
    int range;
    int v;
    unsigned char buf[256];

    if (p3 == 0) return 0;
    FUN_1741E(p1, buf);
    hi = 0;
    lo = 0xFF;
    for (i = 0; i < 0x100; i++) {
        if (buf[i] != 0xFF) {
            if (buf[i] < lo) lo = buf[i];
            if (buf[i] > hi) hi = buf[i];
        }
    }
    range = hi - lo;
    if (range != 0) {
        for (i = 0; i < 0x100; i++) {
            if (buf[i] != 0xFF) {
                v = (buf[i] + range / p3 / 2 - lo) * (p3 - 1) / range;
                if (v >= p4 && v <= p5)
                    buf[i] = tbl[v];
                else
                    buf[i] = 0xFF;
            }
        }
    } else {
        for (i = 0; i < 0x100; i++) {
            if (buf[i] != 0xFF) buf[i] = tbl[0];
        }
    }
    for (i = 0; i < 0x100; i++) {
        if (buf[i] != 0xFF) FUN_173E7(p1, i, buf[i]);
    }
}

void far FUN_15AE7(int p1, register int p2, register int p3)
{
    int a, b, width, height;
    width = FUN_07A3D(p1, 0);
    height = FUN_07A3D(p1, 2);
    if (p2 <= 0 || p3 <= 0 || width * p2 / 100 < 1 || height * p3 / 100 < 1) {
        FUN_13176(width, height, p1);
    } else {
        a = p2;
        b = p3;
        if (p2 < 100 && p3 > 100) p2 = 100;
        if (p2 > 100 && p3 < 100) p3 = 100;
        if (p2 > 100 || p3 > 100) FUN_175AB(p1, p2, p3);
        if (a > 100) a = 100;
        if (b > 100) b = 100;
        if (a < 100 || b < 100) FUN_17501(p1, a, b);
    }
}

void far FUN_15BC0(char * p1, int p2)
{
    strcpy(g_E860, p1);
    g_E870 = p2;
    FUN_15DA3(0L, 0x3facL, 0);
    FUN_095DC(0, g_E7DE, 0L, 16, g_E5F4);
    FUN_07A7D(g_E7DE, 10, g_E5F4);
    FUN_07A7D(g_E7DE, 12, 0);
}

void far FUN_15C35(void)
{
    register int frame;
    register unsigned next;
    long start;
    long page;
    long end;
    long size;

    frame = FUN_07A3D(g_E7DE, 4);
    next = frame + 1;
    if (FUN_07A3D(g_E7DE, 6) <= next)
        FUN_07A7D(g_E7DE, 4, FUN_07A3D(g_E7DE, 8));
    else
        FUN_07A7D(g_E7DE, 4, next);
    if (FUN_07A3D(g_E7DE, 14))
        FUN_0FE29(g_E7DE, frame);
    FUN_095DC(&start, 0, (long)(frame * 4 + 0x12), 4, g_E5F4);
    FUN_095DC(&end, 0, (long)(frame * 4 + 0x16), 4, g_E5F4);
    size = end - start;
    if (size > 0x10000L)
        FUN_0919A(g_E860, 16, g_E870);
    page = 0x4000L;
    FUN_0965B((int)&page, 0, frame * 4 + 0x12, 4, g_E5F4);
    FUN_15DA3(start, size, 1);
    FUN_113FE(0, 0, g_E7DE, frame);
    FUN_0965B((int)&start, 0, frame * 4 + 0x12, 4, g_E5F4);
}

void far FUN_15DA3(long skip, long max_size, int first_page)
{
    register int page;
    int pages;
    int dst;
    int chunk;
    long left;
    long size;
    long offset;
    char name[20];
    register int fh;

    if (g_E5F4 == 0)
        FUN_0919A(g_E860, 12, 0);
    fh = FUN_08F6E(g_E860, g_E870, &offset, &size, 0);
    offset += skip;
    size -= skip;
    if (size <= 0)
        FUN_0919A(name, 2, g_E870);
    if (max_size < size)
        size = max_size;
    if (FUN_0816A(offset, fh) == 0)
        FUN_0919A(name, 2, g_E870);
    pages = size / 0x4000L;
    if (size % 0x4000L)
        pages++;
    dst = FUN_096DA();
    page = first_page;
    left = size;
    chunk = 0x4000;
    while (left >= 0x4000L) {
        left -= 0x4000L;
        FUN_096E5(g_E5F4, page);
        FUN_081BC(dst, chunk, fh);
        page++;
    }
    if (left > 0) {
        chunk = left;
        FUN_096E5(g_E5F4, page);
        FUN_081BC(dst, chunk, fh);
    }
}

int far FUN_15F16(void)
{
    return FUN_07A3D(g_E7DE, 4);
}

void far FUN_15F2C(int p1)
{
    FUN_07A7D(g_E7DE, 4, p1);
}

int far FUN_15F44(int p1)
{
    int result;
    unsigned long position;
    int count;

    count = FUN_07A29(p1, 10);
    result = 0;
    if (!count)
        result = FUN_07A29(p1, 16);
    else {
        position = ((unsigned long)(unsigned)FUN_07A29(p1, 11) << 14) + (unsigned)FUN_07A3D(p1, 12);
        FUN_095DC(&result, 0, position + 16, 1, count);
    }
    return result;
}

void far FUN_15FD4(int p1)
{
    FUN_07A68(p1, 8, 1);
}

void far FUN_15FEC(int p1, int p2)
{
    int height, width, count;
    width = FUN_07A3D(p1, 0);
    height = FUN_07A3D(p1, 2);
    count = width * height;
    /* Assembly: DS switched, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push di
    asm mov cx, count
    asm mov dx, height
    asm mov ax, p2
    asm mov ah, al
    asm mov bx, p1
    asm inc bx
    asm mov ds, bx
    asm mov bx, 0
    asm mov di, 0
    asm mov si, 0
outline_col:
    asm lodsb
    asm cmp al, 0
    asm je outline_col_empty
    asm cmp al, ah
    asm je outline_col_empty
    asm cmp bh, 0
    asm je outline_col_solid
    asm mov [si-2], ah
outline_col_solid:
    asm xor bh, bh
    asm mov bl, 1
    asm jmp outline_col_next
outline_col_empty:
    asm cmp bl, 0
    asm je outline_col_clear
    asm mov [si-1], ah
outline_col_clear:
    asm xor bl, bl
    asm mov bh, 1
outline_col_next:
    asm inc di
    asm cmp di, dx
    asm js outline_col_loop
    asm xor di, di
    asm xor bx, bx
outline_col_loop:
    asm loop outline_col
    asm pop di
    asm pop si
    asm pop ds
    /* Assembly: DS switched, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push di
    asm mov cx, count
    asm mov di, cx
    asm mov dx, height
    asm mov ax, p2
    asm mov ah, al
    asm mov bx, p1
    asm inc bx
    asm mov ds, bx
    asm mov bx, 0
    asm mov si, 0
outline_row:
    asm lodsb
    asm cmp al, 0
    asm je outline_row_empty
    asm cmp al, ah
    asm je outline_row_empty
    asm cmp bh, 0
    asm je outline_row_solid
    asm sub si, dx
    asm mov [si-1], ah
    asm add si, dx
outline_row_solid:
    asm xor bh, bh
    asm mov bl, 1
    asm jmp outline_row_next
outline_row_empty:
    asm cmp bl, 0
    asm je outline_row_clear
    asm mov [si-1], ah
outline_row_clear:
    asm xor bl, bl
    asm mov bh, 1
outline_row_next:
    asm dec si
    asm add si, dx
    asm cmp si, di
    asm js outline_row_loop
    asm sub si, di
    asm inc si
    asm xor bx, bx
outline_row_loop:
    asm loop outline_row
    asm pop di
    asm pop si
    asm pop ds
}

void far FUN_160C6(int p1, int p2)
{
    int height, width, count;
    width = FUN_07A3D(p1, 0);
    height = FUN_07A3D(p1, 2);
    count = width * height;
    /* Assembly: DS switched, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push di
    asm mov cx, count
    asm mov dx, height
    asm mov ax, p2
    asm mov ah, al
    asm mov bx, p1
    asm inc bx
    asm mov ds, bx
    asm mov bx, 0
    asm mov di, 0
    asm mov si, 0
edge_col:
    asm lodsb
    asm cmp al, 0
    asm je edge_col_empty
    asm cmp al, ah
    asm je edge_col_empty
    asm cmp al, 0xdf
    asm ja edge_col_empty
    asm cmp bh, 0
    asm je edge_col_solid
    asm mov [si-2], ah
edge_col_solid:
    asm xor bh, bh
    asm mov bl, 1
    asm jmp edge_col_next
edge_col_empty:
    asm cmp bl, 0
    asm je edge_col_clear
    asm mov [si-1], ah
edge_col_clear:
    asm xor bl, bl
    asm mov bh, 1
edge_col_next:
    asm inc di
    asm cmp di, dx
    asm js edge_col_loop
    asm xor di, di
    asm xor bx, bx
edge_col_loop:
    asm loop edge_col
    asm pop di
    asm pop si
    asm pop ds
    /* Assembly: DS switched, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push di
    asm mov cx, count
    asm mov di, cx
    asm mov dx, height
    asm mov ax, p2
    asm mov ah, al
    asm mov bx, p1
    asm inc bx
    asm mov ds, bx
    asm mov bx, 0
    asm mov si, 0
edge_row:
    asm lodsb
    asm cmp al, 0
    asm je edge_row_empty
    asm cmp al, ah
    asm je edge_row_empty
    asm cmp al, 0xdf
    asm ja edge_row_empty
    asm cmp bh, 0
    asm je edge_row_solid
    asm sub si, dx
    asm mov [si-1], ah
    asm add si, dx
edge_row_solid:
    asm xor bh, bh
    asm mov bl, 1
    asm jmp edge_row_next
edge_row_empty:
    asm cmp bl, 0
    asm je edge_row_clear
    asm mov [si-1], ah
edge_row_clear:
    asm xor bl, bl
    asm mov bh, 1
edge_row_next:
    asm dec si
    asm add si, dx
    asm cmp si, di
    asm js edge_row_loop
    asm sub si, di
    asm inc si
    asm xor bx, bx
edge_row_loop:
    asm loop edge_row
    asm pop di
    asm pop si
    asm pop ds
}

void far FUN_161A8(int p1, int p2, unsigned char * p3)
{
    int width, count, height;
    width = FUN_07A3D(p1, 0);
    height = FUN_07A3D(p1, 2);
    count = width * height;
    /* Assembly: ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    asm mov cx, count
    asm mov ax, p2
    asm mov ah, al
    asm mov si, p3
    asm mov bx, p1
    asm inc bx
    asm mov es, bx
    asm xor bx, bx
    asm xor dx, dx
    asm xor di, di
remap_pixel:
    asm mov al, es:[di]
    asm cmp al, ah
    asm jne remap_next
    asm mov al, [bx+si]
    asm mov es:[di], al
remap_next:
    asm inc di
    asm add bx, dx
    asm and bx, 7
    asm inc dx
    asm and dx, 7
    asm loop remap_pixel
    asm pop di
    asm pop si
    asm pop es
}

void far FUN_16217(int p1, int p2, int p3, int p4, int p5, int p6)
{
    int height, width, size;
    char far *pixels;
    int x, y;

    width = FUN_07A3D(p1, 0);
    height = FUN_07A3D(p1, 2);
    size = height * width;
    pixels = (char far *)FUN_07F20(p1);
    if (p2 < width && p2 > 0) {
        for (y = p3; y < p3 + p5; y++) {
            if (y < height && y > 0)
                pixels[p2 * p5 + y] = p6;
        }
    }
    if (p2 + p4 - 1 < width && p2 + p4 - 1 > 0) {
        for (y = p3; y < p3 + p5; y++) {
            if (y < height && y > 0)
                pixels[(p2 + p4 - 1) * p5 + y] = p6;
        }
    }
    if (p3 < height && p3 > 0) {
        for (x = p2; x < p2 + p4; x++) {
            if (x < width && x > 0)
                pixels[x * p5 + p3] = p6;
        }
    }
    if (p3 + p5 - 1 < height && p3 + p5 - 1 > 0) {
        for (x = p2; x < p2 + p4; x++) {
            if (x < width && x > 0)
                pixels[x * p5 + (p3 + p5 - 1)] = p6;
        }
    }
}

void far FUN_16368(int p1, int * p2, int * p3, int * p4, int * p5)
{
    int height, width, max_y, max_x, size, x, y, pos;
    char far *pixels;

    width = FUN_07A3D(p1, 0);
    height = FUN_07A3D(p1, 2);
    size = height * width;
    pixels = (char far *)FUN_07F20(p1);
    *p2 = 1000;
    *p3 = 1000;
    max_x = 0;
    max_y = 0;
    pos = 16;
    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            if (pixels[pos] != 0) {
                if (*p2 > x) *p2 = x;
                if (*p3 > y) *p3 = y;
                if (max_x < x) max_x = x;
                if (max_y < y) max_y = y;
            }
            pos++;
        }
    }
    *p5 = max_y - *p3 + 1;
    *p4 = max_x - *p2 + 1;
}


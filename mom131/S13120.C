/*
 * Pictures and bitmaps. Both are held at the start of a paragraph and named by their segment.
 * A bitmap (S16F90.ASM) is a 16-byte header (word 0 width, word 2 height, byte 8 nonzero if
 * colours E8h and up are remaps) and then its pixels column by column from offset 10h, each
 * column height bytes from the top: so segment + 1 addresses the first pixel at offset 0.
 * Colour 0 is transparent. A picture (S12A60.ASM) has the same words 0 and 2, then word 4 the
 * frame to draw next, word 6 the number of frames, word 8 the frame to loop back to, byte 0Ah
 * its EMS handle (0 if it is in conventional memory), byte 0Bh and word 0Ch where its data
 * starts in EMS, word 0Eh nonzero if it carries a palette, byte 10h 0 if each frame only draws
 * its changes over the one before, byte 11h nonzero if its frames use remap colours, and from
 * 12h a dword per frame: the frame's offset from the picture's start, its columns starting one
 * byte after it.
 *
 * Of these routines only FUN_13BBB works the hardware itself: it calls the EMS driver to map a
 * picture's page into the EMS page frame (segment emm_page_frame). FUN_15C35 and FUN_15DA3 reach DOS and
 * EMS through other routines' calls. The rest are the game's own logic on pictures in memory;
 * their inline assembly works on bitmaps in conventional memory, with no port or interrupt.
 *
 * The routines are far and take their arguments in C order on the stack: after push bp;
 * mov bp, sp the first is at [bp+6], the next at [bp+8] and so on (a long takes two words).
 * Each returns its value, if any, in AX and may change AX, BX, CX, DX, ES and the flags, as
 * Borland's convention allows; it keeps SI, DI, DS and BP (Borland saves SI and DI where the
 * routine or its inline assembly uses them).
 */
#include "MOM.H"

#include "HARDWARE.H"

char emm_animation_lbx_name[16];
int emm_animation_entry;

/*
 * FUN_1312F: game logic. Copies bitmap p2 ([bp+8], a segment), header and width * height pixels,
 * over bitmap p1 ([bp+6]) with Far_Copy. Returns nothing. Changes AX, BX, CX, DX, ES (C
 * convention).
 */
void far FUN_1312F(int p1, int p2)
{
    int size;
    size = Far_Peek_Word(p2, 0) * Far_Peek_Word(p2, 2) + 16;
    Far_Copy((void _seg *)p1 + (void near *)0, (void _seg *)p2 + (void near *)0, size);
}

/*
 * FUN_13176: game logic. Makes the block at segment p3 ([bp+0Ah]) a blank bitmap of width p1
 * ([bp+6], kept in SI) and height p2 ([bp+8]): writes its header (words 4, 6 and 8 DE0Ah, 0, 0,
 * so no remap flag) and sets its p1 * p2 pixels to 0. Returns nothing. Changes AX, BX, CX, DX
 * (C convention); the assembly saves ES and DI.
 */
void far FUN_13176(register int p1, int p2, int p3)
{
    int count;
    Far_Poke_Word(p3, 0, p1);
    Far_Poke_Word(p3, 2, p2);
    Far_Poke_Word(p3, 4, 0xDE0A);
    Far_Poke_Word(p3, 6, 0);
    Far_Poke_Word(p3, 8, 0);
    count = p1 * p2;
    /* Assembly: a string move, with ES saved around a far access (ASSEMBLY.md). */
    asm push es
    asm push di
    /* Clear the count pixels from p3:10h, after the header, to colour 0. */
    asm mov ax, p3
    asm mov es, ax
    asm mov di, 16
    asm mov al, 0
    asm mov cx, count
    asm rep stosb
    asm pop di
    asm pop es
}

/*
 * FUN_131FA: game logic. Shears bitmap p5 ([bp+0Eh]): moves each column from x1 p1 ([bp+6]) to
 * x2 p3 ([bp+0Ah]) down by an offset stepping in thousandths from p2 ([bp+8]) at x1 to p4
 * ([bp+0Ch]) at x2, filling what it uncovers with 0. Returns nothing. Changes AX, BX, CX, DX, ES
 * (C convention).
 */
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

    width = Far_Peek_Word(p5, 0);
    height = Far_Peek_Word(p5, 2);
    if (p1 < 0) p1 = 0;
    if (p3 > width) p3 = width;
    if (p1 > p3) {
        Swap_Ints(&p1, &p3);
        Swap_Ints(&p2, &p4);
    }
    acc = (long)p2 * 1000;
    if (p3 == p1) {
        step = 0;
    } else {
        step = (long)(p4 - p2) * 1000 / (p3 - p1);
    }
    pix = (char far *)Segment_To_Far_Pointer(p5 + 1);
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

/*
 * FUN_133FD: game logic. Moves each column x of bitmap p2 ([bp+8]) down by the signed byte
 * p1[x] (p1 at [bp+6], near), up if it is negative, filling what it uncovers with 0. Returns
 * nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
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

    width = Far_Peek_Word(p2, 0);
    height = Far_Peek_Word(p2, 2);
    pix = (char far *)Segment_To_Far_Pointer(p2 + 1);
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

/*
 * FUN_1354E: game logic. Moves each row y of bitmap p2 ([bp+8]) right by the signed byte p1[y]
 * (p1 at [bp+6], near), left if it is negative, filling what it uncovers with 0. Returns
 * nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_1354E(signed char * p1, int p2)
{
    int width, x, shift, unused, zero, keep, delta;
    char far *pix;
    int total;
    register int i, height;

    width = Far_Peek_Word(p2, 0);
    height = Far_Peek_Word(p2, 2);
    pix = (char far *)Segment_To_Far_Pointer(p2 + 1);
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

/*
 * FUN_136B6: game logic. As FUN_13176, makes the block at segment p3 ([bp+0Ah]) a bitmap of
 * width p1 ([bp+6], kept in SI) and height p2 ([bp+8]), but sets its pixels to colour p4
 * ([bp+0Ch]). Returns nothing. Changes AX, BX, CX, DX (C convention); the assembly saves ES and
 * DI.
 */
void far FUN_136B6(register int p1, int p2, int p3, int p4)
{
    int count;
    Far_Poke_Word(p3, 0, p1);
    Far_Poke_Word(p3, 2, p2);
    Far_Poke_Word(p3, 4, 0xDE0A);
    Far_Poke_Word(p3, 6, 0);
    Far_Poke_Word(p3, 8, 0);
    count = p1 * p2;
    /* Assembly: a string move, with ES saved around a far access (ASSEMBLY.md). */
    asm push es
    asm push di
    /* Fill the count pixels from p3:10h, after the header, with colour p4 (AL). */
    asm mov ax, p3
    asm mov es, ax
    asm mov di, 16
    asm mov ax, p4
    asm mov cx, count
    asm rep stosb
    asm pop di
    asm pop es
}

/*
 * FUN_1373B: game logic. Adds p6 ([bp+10h]) to each pixel of bitmap p5 ([bp+0Eh]) in the
 * rectangle from column p1 ([bp+6]), row p2 ([bp+8]) to column p3 ([bp+0Ah]), row p4 ([bp+0Ch])
 * inclusive, wrapping at 256. The bitmap's height must be below 256. Returns nothing. Changes
 * AX, BX, CX, DX (C convention); the assembly saves DS, SI, ES and DI.
 */
void far FUN_1373B(int p1, int p2, int p3, int p4, int p5, int p6)
{
    int height, width, start, rows, columns, skip, value;
    width = Far_Peek_Word(p5, 0);
    height = Far_Peek_Word(p5, 2);
    rows = p4 - p2 + 1;
    /* start: one column's skip before the rectangle's first pixel, p1 * height + p2 + 10h. */
    start = p1 * height + 16 - height + rows + p2;
    skip = height - rows;
    columns = p3 - p1 + 1;
    value = p6;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push es
    asm push di
    /* SI = DI = start; BL = the value to add, BH = skip, the bytes between two columns' parts,
       CX = columns, DL = rows. Read the locals before DS leaves DGROUP; ES = DS = bitmap. */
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
    /* For each column: skip down to the rectangle's top row in it. */
outer_loop:
    asm mov al, bh
    asm xor ah, ah
    asm add si, ax
    asm add di, ax
    asm mov dh, dl
    /* Add BL to each of its DL pixels in place. */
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

/*
 * FUN_137D9: game logic. Recolours to p7 ([bp+12h]) each pixel of colour p6 ([bp+10h]) of
 * bitmap p5 ([bp+0Eh]) in the rectangle from column p1 ([bp+6]), row p2 ([bp+8]) to column p3
 * ([bp+0Ah]), row p4 ([bp+0Ch]) inclusive. The bitmap's height must be below 256. Returns
 * nothing. Changes AX, BX, CX, DX (C convention); the assembly saves DS, SI, ES and DI.
 */
void far FUN_137D9(int p1, int p2, int p3, int p4, int p5, int p6, int p7)
{
    int height, width, start, rows, columns, skip;
    width = Far_Peek_Word(p5, 0);
    height = Far_Peek_Word(p5, 2);
    rows = p4 - p2 + 1;
    /* start: one column's skip before the rectangle's first pixel, p1 * height + p2 + 10h. */
    start = p1 * height + 16 - height + rows + p2;
    skip = height - rows;
    columns = p3 - p1 + 1;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push es
    asm push di
    /* SI = DI = start; BL = the new colour, BH = skip, CX = columns, DL = rows, AH = the colour
       to replace. Read the locals before DS leaves DGROUP; ES = DS = bitmap. */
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
    /* For each column: skip down to the rectangle's top row in it, keeping AH. */
replace_outer:
    asm push ax
    asm mov al, bh
    asm xor ah, ah
    asm add si, ax
    asm add di, ax
    asm mov dh, dl
    asm pop ax
    /* For each of its DL pixels: if it is AH, write BL over it; DI follows SI either way. */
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

/*
 * FUN_1387D: game logic. Recolours every solid (nonzero) pixel of bitmap p1 ([bp+6]) to p2
 * ([bp+8]), as a silhouette. Returns nothing. Changes AX, BX, CX, DX (C convention); the
 * assembly saves DS, SI, ES and DI.
 */
void far FUN_1387D(int p1, int p2)
{
    int height, width, count;
    width = Far_Peek_Word(p1, 0);
    height = Far_Peek_Word(p1, 2);
    count = width * height;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push es
    asm push di
    /* DS:SI and ES:DI = the first pixel, p1:10h; CX = count pixels, DL = the colour. */
    asm mov ax, p1
    asm mov es, ax
    asm mov di, 16
    asm mov cx, count
    asm mov dx, p2
    asm mov ds, ax
    asm mov si, 16
    /* For each pixel: if it is not 0, write DL over it; DI follows SI either way. */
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

/*
 * FUN_138DC: game logic. Reads picture p1's ([bp+6], kept in SI) 16-byte header and, if word
 * 0Eh says it carries a palette, loads its palette for frame 0 (Load_Picture_Palette). Returns nothing.
 * Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_138DC(register int p1)
{
    struct Picture_Header header;
    Far_Copy((void _seg *)0 + (void near *)&header, (void _seg *)p1 + (void near *)0, 16);
    if (header.palette_offset != 0)
        Load_Picture_Palette(p1, 0);
}

/*
 * FUN_13913: game logic. Draws picture p3's ([bp+0Ah]) next frame, whole, with its top left
 * corner at screen column p1 ([bp+6], kept in SI), row p2 ([bp+8], kept in DI) of the page at
 * draw_page_seg, and moves word 4 on to the frame after it (back to the loop frame after the last).
 * Loads the frame's palette first if the picture carries one (Load_Picture_Palette). A picture in
 * conventional memory is drawn by Draw_Unclipped_Frame, or Draw_Unclipped_Remap_Frame if it has remap colours; one in EMS
 * by Draw_Unclipped_EMM_Frame. Returns nothing. Changes AX, BX, CX, DX (C convention); the assembly saves ES.
 */
void far FUN_13913(register int p1, register int p2, int p3)
{
    int remap, frame, frame_off, frame_seg;
    struct Picture_Header header;
    Far_Copy((void _seg *)0 + (void near *)&header, (void _seg *)p3 + (void near *)0, 16);
    frame = header.next_frame;
    header.next_frame++;
    if (header.next_frame >= header.num_frames)
        Far_Poke_Word(p3, 4, header.loop_frame);
    else
        Far_Poke_Word(p3, 4, header.next_frame);
    if (header.palette_offset != 0)
        Load_Picture_Palette(p3, frame);
    if (header.emm_handle == 0) {
        /* Assembly: ES saved around a far access (ASSEMBLY.md). */
        asm push es
        /* remap = the header's byte 11h, nonzero if the frames use remap colours. */
        asm mov ax, p3
        asm mov es, ax
        asm mov bx, 0x11
        asm mov al, es:[bx]
        asm xor ah, ah
        asm mov remap, ax
        /* DX:AX = the frame's dword at 12h + frame * 4: its offset from the picture's start. */
        asm inc bx
        asm mov ax, frame
        asm shl ax, 1
        asm shl ax, 1
        asm add bx, ax
        asm mov ax, es:[bx]
        asm mov dx, es:[bx+2]
        /* Make it a far address of the frame's first column, one byte on: offset the low
           nibble + 1, segment p3 + the offset / 16. */
        asm mov bx, ax
        asm and bx, 0x0f
        asm inc bx
        asm mov frame_off, bx
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm add ax, p3
        asm mov frame_seg, ax
        asm pop es
        if (remap == 0)
            Draw_Unclipped_Frame(p1, p2, header.width, frame_off, frame_seg);
        else
            Draw_Unclipped_Remap_Frame(p1, p2, header.width, frame_off, frame_seg);
    } else {
        Draw_Unclipped_EMM_Frame(p1, p2, p3, frame);
    }
}

/*
 * FUN_13A01: game logic. As FUN_13913, draws picture p3's ([bp+0Ah]) next frame at screen
 * column p1 ([bp+6]), row p2 ([bp+8]) and moves word 4 on, but clipped to the window clip_left,
 * clip_top to clip_right, clip_bottom: by Draw_Clipped_Frame, or Draw_Clipped_Remap_Frame if it has remap colours, for a picture in
 * conventional memory, by Draw_Clipped_EMM_Frame for one in EMS. Returns 0, without moving the frame on, if
 * the picture lies wholly outside the window; otherwise AX is what the drawing routine left.
 * Changes AX, BX, CX, DX (C convention); the assembly saves ES.
 */
int far FUN_13A01(int p1, int p2, int p3)
{
    int remap, frame, x2, y2, w, h, skipx, skipy, frame_off, frame_seg;
    struct Picture_Header header;
    register int x, y;

    if (p1 > clip_right) return 0;
    if (p2 > clip_bottom) return 0;
    Far_Copy((void _seg *)0 + (void near *)&header, (void _seg *)p3 + (void near *)0, 16);
    x2 = p1 + header.width - 1;
    if (x2 < clip_left) return 0;
    y2 = p2 + header.height - 1;
    if (y2 < clip_top) return 0;
    if (p1 >= clip_left) {
        skipx = 0;
        x = p1;
    } else {
        skipx = clip_left - p1;
        x = clip_left;
    }
    if (p2 >= clip_top) {
        skipy = 0;
        y = p2;
    } else {
        skipy = clip_top - p2;
        y = clip_top;
    }
    w = (x2 < clip_right ? x2 : clip_right) - x + 1;
    h = (y2 < clip_bottom ? y2 : clip_bottom) - y + 1;
    frame = header.next_frame;
    header.next_frame++;
    if (header.next_frame >= header.num_frames)
        Far_Poke_Word(p3, 4, header.loop_frame);
    else
        Far_Poke_Word(p3, 4, header.next_frame);
    if (header.palette_offset != 0)
        Load_Picture_Palette(p3, frame);
    if (header.emm_handle == 0) {
        /* Assembly: ES saved around a far access (ASSEMBLY.md). */
        asm push es
        /* remap = the header's byte 11h, nonzero if the frames use remap colours. */
        asm mov ax, p3
        asm mov es, ax
        asm mov bx, 0x11
        asm mov al, es:[bx]
        asm xor ah, ah
        asm mov remap, ax
        /* DX:AX = the frame's dword at 12h + frame * 4: its offset from the picture's start. */
        asm inc bx
        asm mov ax, frame
        asm shl ax, 1
        asm shl ax, 1
        asm add bx, ax
        asm mov ax, es:[bx]
        asm mov dx, es:[bx+2]
        /* Make it a far address of the frame's first column, one byte on: offset the low
           nibble + 1, segment p3 + the offset / 16. */
        asm mov bx, ax
        asm and bx, 0x0f
        asm inc bx
        asm mov frame_off, bx
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm shr dx, 1
        asm rcr ax, 1
        asm add ax, p3
        asm mov frame_seg, ax
        asm pop es
        if (remap == 0)
            Draw_Clipped_Frame(x, y, w, h, skipx, skipy, frame_off, frame_seg);
        else
            Draw_Clipped_Remap_Frame(x, y, w, h, skipx, skipy, frame_off, frame_seg);
    } else {
        Draw_Clipped_EMM_Frame(x, y, w, h, skipx, skipy, p3, frame);
    }
}

/*
 * FUN_13BBB: EMS. Decodes picture p1's ([bp+6]) next frame into bitmap p2 ([bp+8], a segment)
 * and moves word 4 on to the frame after it (back to the loop frame after the last); loads the
 * frame's palette first if the picture carries one (Load_Picture_Palette). Prepare_Frame_Bitmap blanks the bitmap;
 * then, if the picture's byte 10h is 0 (each frame drawing only its changes), frames 0 to the
 * frame are decoded in turn, otherwise the frame alone: by Decode_Frame_To_Bitmap for a picture in
 * conventional memory, by Decode_EMM_Frame_To_Bitmap for one in EMS. For a picture in EMS it reads byte 10h
 * itself, calling the EMS driver to map the page that holds it into physical page 0 of the
 * page frame (segment emm_page_frame) and leaving it mapped; it does not check the driver's status.
 * Returns nothing. Changes AX, BX, CX, DX (C convention); the assembly saves ES and DS.
 */
void far FUN_13BBB(int p1, int p2)
{
    int remap, i, value, end, pos, page, handle, frame_off, frame_seg;
    struct Picture_Header header;
    register int frame, start;
    Far_Copy((void _seg *)0 + (void near *)&header, (void _seg *)p1 + (void near *)0, 16);
    frame = header.next_frame;
    header.next_frame++;
    if (header.next_frame >= header.num_frames) Far_Poke_Word(p1, 4, header.loop_frame);
    else Far_Poke_Word(p1, 4, header.next_frame);
    if (header.palette_offset != 0) Load_Picture_Palette(p1, frame);
    Prepare_Frame_Bitmap(p1, p2, frame);
    if (header.emm_handle == 0) {
        value = Far_Peek_Byte(p1, 16);
        if (value == 0) start = 0; else start = frame;
        end = frame;
        for (i = start; i <= end; i++) {
            /* Assembly: ES saved around a far access (ASSEMBLY.md). */
            asm push es
            /* remap = the header's byte 11h (read, but Decode_Frame_To_Bitmap does not take it). */
            asm mov ax, p1
            asm mov es, ax
            asm mov bx, 0x11
            asm mov al, es:[bx]
            asm xor ah, ah
            asm mov remap, ax
            /* DX:AX = frame i's dword at 12h + i * 4: its offset from the picture's start. */
            asm inc bx
            asm mov ax, i
            asm shl ax, 1
            asm shl ax, 1
            asm add bx, ax
            asm mov ax, es:[bx]
            asm mov dx, es:[bx+2]
            /* Make it a far address of the frame's first column, one byte on: offset the low
               nibble + 1, segment p1 + the offset / 16. */
            asm mov bx, ax
            asm and bx, 0x0f
            asm inc bx
            asm mov frame_off, bx
            asm shr dx, 1
            asm rcr ax, 1
            asm shr dx, 1
            asm rcr ax, 1
            asm shr dx, 1
            asm rcr ax, 1
            asm shr dx, 1
            asm rcr ax, 1
            asm add ax, p1
            asm mov frame_seg, ax
            asm pop es
            Decode_Frame_To_Bitmap(frame_off, frame_seg, p2);
        }
    } else {
        /* Byte 10h of the picture's data in EMS: 10h past where the data starts (byte 0Bh,
           the logical page; word 0Ch, the offset in it), in the next 16K page if past its end. */
        pos = header.emm_offset + 16;
        page = header.emm_page;
        handle = header.emm_handle;
        if (pos >= 0x4000) { pos -= 0x4000; page++; }
        /* Assembly: DS switched (ASSEMBLY.md); EMS interrupt. */
        asm push ds
        /* EMS: map logical page BX (a byte) of handle DX (a byte) into physical page 0. */
        asm mov bx, page
        asm xor bh, bh
        asm mov dx, handle
        asm xor dh, dh
        asm mov ax, EMS_MAP_PAGE * 256 + 0
        asm int INT_EMS
        /* value = the byte at pos in physical page 0, read with DS at the page frame (its
           segment read from DGROUP before DS changes). */
        asm mov bx, pos
        asm mov ax, emm_page_frame
        asm mov ds, ax
        asm mov al, [bx]
        asm xor ah, ah
        asm mov value, ax
        asm pop ds
        if (value == 0) start = 0; else start = frame;
        end = frame;
        for (i = start; i <= end; i++) Decode_EMM_Frame_To_Bitmap(p1, i, p2);
    }
}

/*
 * FUN_13D2C: game logic. Sets picture p1's ([bp+6], kept in SI) next frame (word 4) to p2
 * ([bp+8], kept in DI) with bit 15 cleared, wrapped into the loop from word 8 to the frame count
 * (word 6) if it is past the last frame. Returns nothing. Changes AX, BX, CX, DX, ES (C
 * convention).
 */
void far FUN_13D2C(register int p1, register unsigned p2)
{
    unsigned end, start, span;
    p2 = p2 & 0x7fff;
    end = Far_Peek_Word(p1, 6);
    start = Far_Peek_Word(p1, 8);
    span = end - start;
    if (p2 >= end)
        p2 = start + (p2 - end) % span;
    Far_Poke_Word(p1, 4, p2);
}

/*
 * FUN_13D92: game logic. Rewinds picture p1 ([bp+6]) to frame 0 (word 4). Returns nothing.
 * Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_13D92(int p1)
{
    Far_Poke_Word(p1, 4, 0);
}

/*
 * FUN_13DA9: game logic. Returns in AX picture p1's ([bp+6]) next frame (word 4). Changes AX,
 * BX, CX, DX, ES (C convention).
 */
int far FUN_13DA9(int p1)
{
    return Far_Peek_Word(p1, 4);
}

/*
 * FUN_13DBE: game logic. Returns in AX picture p1's ([bp+6]) number of frames (word 6). Changes
 * AX, BX, CX, DX, ES (C convention).
 */
int far FUN_13DBE(int p1)
{
    return Far_Peek_Word(p1, 6);
}

/*
 * FUN_13DD3: game logic. Returns in AX picture or bitmap p1's ([bp+6]) width (word 0). Changes
 * AX, BX, CX, DX, ES (C convention).
 */
int far FUN_13DD3(int p1)
{
    return Far_Peek_Word(p1, 0);
}

/*
 * FUN_13DE7: game logic. Returns in AX picture or bitmap p1's ([bp+6]) height (word 2). Changes
 * AX, BX, CX, DX, ES (C convention).
 */
int far FUN_13DE7(int p1)
{
    return Far_Peek_Word(p1, 2);
}

/*
 * FUN_13DFC: game logic. Draws bitmap p4 ([bp+0Ch], kept in SI) with its top left corner at
 * screen column p1 ([bp+6]), row p2 ([bp+8]), rotated by angle p3 ([bp+0Ah]) about its centre:
 * Rotate_Box_Corners turns the corners, Draw_Bitmap_Quad draws the quadrilateral. Returns nothing. Changes AX,
 * BX, CX, DX, ES (C convention).
 */
void far FUN_13DFC(int p1, int p2, int p3, int p4)
{
    int a, b, c, d, e, f, width;
    register int picture, height;
    picture = p4;
    width = Far_Peek_Word(picture, 0);
    height = Far_Peek_Word(picture, 2);
    Rotate_Box_Corners(p3, width, height, &p1, &p2, &a, &b, &c, &d, &e, &f);
    Draw_Bitmap_Quad(p1, p2, a, b, c, d, e, f, picture, height, width);
}

/*
 * Draw_Bitmap_Quad: draws bitmap mapped onto the four-sided shape with corners (x1, y1) to (x4, y4),
 * clockwise from the bitmap's top left, in up to three vertical strips (Draw_Quad_Strip, or
 * Draw_Quad_Remap_Strip for a remap bitmap), clipped to columns clip_left to clip_right.
 * Returns 0 if the shape lies wholly outside the window; otherwise nothing.
 */
int far Draw_Bitmap_Quad(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, unsigned bitmap,
                  unsigned bitmap_height, unsigned bitmap_width)
{
    int i, j;
    unsigned corner_x[4], corner_y[4];
    int corner[4];  /* which corner of the bitmap, 1 to 4, each sorted corner is */
    int strip_x, strip_y, col_rows_step, col_dst_step, min_y, max_y, col_dst_frac, col_dst_extra,
        col_src_step, col_src_extra1, col_src_frac2, col_src_extra2, row_src_step, row_src_frac1,
        row_src_extra1, row_src_frac2, row_src_extra2;
    int columns;
    int src_extra2, src_extra1, remap, skip_columns;
    unsigned tall_rows, strip_rows;
    int src_off;
    register unsigned height;
    register int col_src_frac1;

    height = bitmap_height;
    remap = Far_Peek_Byte(bitmap, 8);
    corner_x[0] = x1;
    corner_x[1] = x2;
    corner_x[2] = x3;
    corner_x[3] = x4;
    corner_y[0] = y1;
    corner_y[1] = y2;
    corner_y[2] = y3;
    corner_y[3] = y4;
    corner[0] = 1;
    corner[1] = 2;
    corner[2] = 3;
    corner[3] = 4;
    /* A quirk of the original: the bounds start at 10000 and 0, not the other way round, so
       the rows never put the shape outside the window. */
    max_y = 10000;
    min_y = 0;
    /* Sort the corners from left to right. */
    for (i = 0; i < 4; i++) {
        if (corner_y[i] < min_y) min_y = corner_y[i];
        if (corner_y[i] > max_y) max_y = corner_y[i];
        for (j = 0; j < 3; j++) {
            if (corner_x[j] > corner_x[j + 1]) {
                Swap_Ints(&corner_x[j], &corner_x[j + 1]);
                Swap_Ints(&corner_y[j], &corner_y[j + 1]);
                Swap_Ints(&corner[j], &corner[j + 1]);
            }
        }
    }
    if (corner_x[0] > clip_right || corner_x[3] < clip_left || min_y > clip_bottom || max_y < clip_top) return 0;
    if (corner_x[0] == corner_x[1]) {
        /* The left edge is upright: one strip, from it to the third corner. */
        if (corner_y[0] > corner_y[1]) {
            Swap_Ints(&corner_x[0], &corner_x[1]);
            Swap_Ints(&corner_y[0], &corner_y[1]);
            Swap_Ints(&corner[0], &corner[1]);
        }
        strip_x = corner_x[0];
        strip_y = corner_y[0];
        strip_rows = corner_y[1] - corner_y[0] + 1;
        col_rows_step = 0;
        columns = corner_x[2] - corner_x[0] + 1;
        col_dst_step = 0;
        col_dst_frac = 0;
        col_dst_extra = 0;
        switch (corner[0]) {
        case 1:
            src_off = 0;
            src_extra1 = 1;
            src_extra2 = height;
            col_src_frac1 = 0;
            col_src_frac2 = ((long)bitmap_width << 8) / (corner_x[2] - corner_x[0] + 1);
            row_src_frac1 = ((long)height << 8) / (corner_y[1] - corner_y[0] + 1);
            row_src_frac2 = 0;
            break;
        case 2:
            src_off = (bitmap_width - 1) * height;
            src_extra1 = -height;
            src_extra2 = 1;
            col_src_frac2 = ((long)height << 8) / (corner_x[2] - corner_x[0] + 1);
            col_src_frac1 = 0;
            row_src_frac2 = 0;
            row_src_frac1 = ((long)bitmap_width << 8) / (corner_y[1] - corner_y[0] + 1);
            break;
        case 3:
            src_off = bitmap_width * height - 1;
            src_extra1 = -1;
            src_extra2 = -height;
            col_src_frac2 = ((long)bitmap_width << 8) / (corner_x[2] - corner_x[0] + 1);
            col_src_frac1 = 0;
            row_src_frac2 = 0;
            row_src_frac1 = ((long)height << 8) / (corner_y[1] - corner_y[0] + 1);
            break;
        case 4:
            src_off = height - 1;
            src_extra1 = height;
            src_extra2 = -1;
            col_src_frac1 = 0;
            col_src_frac2 = ((long)height << 8) / (corner_x[2] - corner_x[0] + 1);
            row_src_frac1 = ((long)bitmap_width << 8) / (corner_y[1] - corner_y[0] + 1);
            row_src_frac2 = 0;
            break;
        }
        /* A step of a whole pixel or more moves into the step's whole part. */
        col_src_step = 0;
        if (col_src_frac1 >= 256) {
            col_src_step = col_src_frac1 / 256 * src_extra1;
            col_src_frac1 = col_src_frac1 % 256;
        }
        if (col_src_frac2 >= 256) {
            col_src_step += col_src_frac2 / 256 * src_extra2;
            col_src_frac2 = col_src_frac2 % 256;
        }
        row_src_step = 0;
        if (row_src_frac1 >= 256) {
            row_src_step = row_src_frac1 / 256 * src_extra1;
            row_src_frac1 = row_src_frac1 % 256;
        }
        if (row_src_frac2 >= 256) {
            row_src_step += row_src_frac2 / 256 * src_extra2;
            row_src_frac2 = row_src_frac2 % 256;
        }
        if (corner_x[2] >= clip_left && corner_x[0] <= clip_right) {
            skip_columns = clip_left - corner_x[0] - 1;
            if (clip_right < corner_x[2]) columns = clip_right - corner_x[0] + 1;
            if (remap == 0)
                Draw_Quad_Strip(strip_x, strip_y, columns, strip_rows, col_rows_step, col_dst_step,
                          col_dst_frac, col_dst_extra, src_off, bitmap + 1, col_src_step, col_src_frac1,
                          src_extra1, col_src_frac2, src_extra2, row_src_step, row_src_frac1, src_extra1,
                          row_src_frac2, src_extra2, skip_columns, clip_left * 80, (clip_right + 1) * 80);
            else
                Draw_Quad_Remap_Strip(strip_x, strip_y, columns, strip_rows, col_rows_step, col_dst_step,
                          col_dst_frac, col_dst_extra, src_off, bitmap + 1, col_src_step, col_src_frac1,
                          src_extra1, col_src_frac2, src_extra2, row_src_step, row_src_frac1, src_extra1,
                          row_src_frac2, src_extra2, skip_columns, clip_left * 80, (clip_right + 1) * 80);
        }
    } else {
        /* Turned: three strips, from each sorted corner's column to the next. The first widens
           from one row to tall_rows, the second keeps tall_rows, the third narrows again. */
        strip_x = corner_x[0];
        strip_y = corner_y[0];
        columns = corner_x[1] - corner_x[0] + 1;
        if (corner_y[1] < corner_y[0]) {
            tall_rows = (corner_y[2] - corner_y[0]) * (corner_x[1] - corner_x[0]) / (corner_x[2] - corner_x[0])
                        + corner_y[0] - corner_y[1] + 1;
            if (strip_rows < 1) strip_rows = 1;  /* not yet set: a slip of the original */
        } else {
            tall_rows = (corner_y[0] - corner_y[2]) * (corner_x[1] - corner_x[0]) / (corner_x[2] - corner_x[0])
                        + corner_y[1] - corner_y[0] + 1;
        }
        strip_rows = 1;
        col_rows_step = ((tall_rows - strip_rows) << 8) / (columns - 1);
        col_dst_extra = -80;  /* one screen row up */
        if (corner_y[1] < corner_y[2])
            col_dst_frac = ((corner_y[0] - corner_y[1]) << 8) / (corner_x[1] - corner_x[0]);
        else
            col_dst_frac = ((corner_y[0] - corner_y[2]) << 8) / (corner_x[2] - corner_x[0]);
        if (col_dst_frac < 256) {
            col_dst_step = 0;
        } else {
            col_dst_step = col_dst_frac / 256 * -80;
            col_dst_frac = col_dst_frac % 256;
        }
        if (corner[0] == 1 || corner[0] == 3) {
            if (corner_y[1] < corner_y[2]) {
                row_src_frac2 = ((long)(bitmap_width - 1) << 8) / (tall_rows - 1);
                row_src_frac1 = (int)(((long)(height - 1) << 8) * (corner_x[1] - corner_x[0]) / (tall_rows - 1))
                                / (long)(corner_x[2] - corner_x[0]);
            } else {
                row_src_frac2 = (int)(((long)(bitmap_width - 1) << 8) * (corner_x[1] - corner_x[0]) / (tall_rows - 1))
                                / (long)(corner_x[2] - corner_x[0]);
                row_src_frac1 = ((long)(height - 1) << 8) / (tall_rows - 1);
            }
        } else {
            if (corner_y[1] < corner_y[2]) {
                row_src_frac2 = (int)(((long)(bitmap_width - 1) << 8) * (corner_x[3] - corner_x[2]) / (tall_rows - 1))
                                / (long)(corner_x[3] - corner_x[1]);
                row_src_frac1 = ((long)(height - 1) << 8) / (tall_rows - 1);
            } else {
                row_src_frac2 = ((long)(bitmap_width - 1) << 8) / (tall_rows - 1);
                row_src_frac1 = (int)(((long)(height - 1) << 8) * (corner_x[1] - corner_x[0]) / (tall_rows - 1))
                                / (long)(corner_x[2] - corner_x[0]);
            }
        }
        switch (corner[0]) {
        case 1:
            src_off = 0;
            col_src_extra1 = 1;
            col_src_extra2 = height;
            row_src_extra1 = 1;
            row_src_extra2 = -height;
            col_src_frac1 = 0;
            if (corner_y[1] < corner_y[2])
                col_src_frac2 = ((long)(bitmap_width - 1) << 8) / (corner_x[1] - corner_x[0]);
            else
                col_src_frac2 = ((long)(bitmap_width - 1) << 8) / (corner_x[2] - corner_x[0]);
            break;
        case 2:
            src_off = (bitmap_width - 1) * height;
            col_src_extra1 = 1;
            col_src_extra2 = -height;
            row_src_extra1 = -1;
            row_src_extra2 = -height;
            col_src_frac2 = 0;
            if (corner_y[1] < corner_y[2])
                col_src_frac1 = ((long)(height - 1) << 8) / (corner_x[1] - corner_x[0]);
            else
                col_src_frac1 = ((long)(height - 1) << 8) / (corner_x[2] - corner_x[0]);
            break;
        case 3:
            src_off = bitmap_width * height - 1;
            col_src_extra1 = -1;
            col_src_extra2 = -height;
            row_src_extra1 = -1;
            row_src_extra2 = height;
            col_src_frac1 = 0;
            if (corner_y[1] < corner_y[2])
                col_src_frac2 = ((long)(bitmap_width - 1) << 8) / (corner_x[1] - corner_x[0]);
            else
                col_src_frac2 = ((long)(bitmap_width - 1) << 8) / (corner_x[2] - corner_x[0]);
            break;
        case 4:
            src_off = height - 1;
            col_src_extra1 = -1;
            col_src_extra2 = height;
            row_src_extra1 = 1;
            row_src_extra2 = height;
            col_src_frac2 = 0;
            if (corner_y[1] < corner_y[2])
                col_src_frac1 = ((long)(height - 1) << 8) / (corner_x[1] - corner_x[0]);
            else
                col_src_frac1 = ((long)(height - 1) << 8) / (corner_x[2] - corner_x[0]);
            break;
        }
        col_src_step = 0;
        if (col_src_frac1 >= 256) {
            col_src_step = col_src_frac1 / 256 * col_src_extra1;
            col_src_frac1 = col_src_frac1 % 256;
        }
        if (col_src_frac2 >= 256) {
            col_src_step += col_src_frac2 / 256 * col_src_extra2;
            col_src_frac2 = col_src_frac2 % 256;
        }
        row_src_step = 0;
        if (row_src_frac1 >= 256) {
            row_src_step = row_src_frac1 / 256 * row_src_extra1;
            row_src_frac1 = row_src_frac1 % 256;
        }
        if (row_src_frac2 >= 256) {
            row_src_step += row_src_frac2 / 256 * row_src_extra2;
            row_src_frac2 = row_src_frac2 % 256;
        }
        if (corner_x[1] >= clip_left && corner_x[0] <= clip_right) {
            skip_columns = clip_left - corner_x[0] - 1;
            if (clip_right < corner_x[1]) columns = clip_right - corner_x[0] + 1;
            if (remap == 0)
                Draw_Quad_Strip(strip_x, strip_y, columns, strip_rows, col_rows_step, col_dst_step,
                          col_dst_frac, col_dst_extra, src_off, bitmap + 1, col_src_step, col_src_frac1,
                          col_src_extra1, col_src_frac2, col_src_extra2, row_src_step, row_src_frac1,
                          row_src_extra1, row_src_frac2, row_src_extra2, skip_columns, clip_left * 80,
                          (clip_right + 1) * 80);
            else
                Draw_Quad_Remap_Strip(strip_x, strip_y, columns, strip_rows, col_rows_step, col_dst_step,
                          col_dst_frac, col_dst_extra, src_off, bitmap + 1, col_src_step, col_src_frac1,
                          col_src_extra1, col_src_frac2, col_src_extra2, row_src_step, row_src_frac1,
                          row_src_extra1, row_src_frac2, row_src_extra2, skip_columns, clip_left * 80,
                          (clip_right + 1) * 80);
        }
        /* The second strip. */
        strip_x = corner_x[1];
        columns = corner_x[2] - corner_x[1] + 1;
        strip_rows = tall_rows;
        col_rows_step = 0;
        if (corner_y[1] < corner_y[2]) {
            strip_y = corner_y[1];
            col_dst_extra = 80;  /* one screen row down */
            col_dst_frac = ((corner_y[3] - corner_y[1]) << 8) / (corner_x[3] - corner_x[1]);
            if (col_dst_frac < 256) {
                col_dst_step = 0;
            } else {
                col_dst_step = col_dst_frac / 256 * 80;
                col_dst_frac = col_dst_frac % 256;
            }
        } else {
            strip_y = corner_y[0] - (corner_y[0] - corner_y[2]) * (corner_x[1] - corner_x[0])
                      / (corner_x[2] - corner_x[0]);
        }
        switch (corner[0]) {
        case 1:
            if (corner_y[1] < corner_y[2]) {
                src_off = (bitmap_width - 1) * height;
                col_src_frac2 = 0;
                col_src_frac1 = ((height - 1) << 8) / (corner_x[3] - corner_x[1]);
            } else {
                src_off = (int)((long)(bitmap_width - 1) * (corner_x[1] - corner_x[0])
                                / (corner_x[2] - corner_x[0])) * height;
            }
            break;
        case 2:
            if (corner_y[1] < corner_y[2]) {
                src_off = bitmap_width * height - 1;
                col_src_frac2 = ((bitmap_width - 1) << 8) / (corner_x[3] - corner_x[1]);
                col_src_frac1 = 0;
            } else {
                src_off = (bitmap_width - 1) * height + (int)((long)(height - 1) * (corner_x[1] - corner_x[0])
                                                             / (corner_x[2] - corner_x[0]));
            }
            break;
        case 3:
            if (corner_y[1] < corner_y[2]) {
                src_off = height - 1;
                col_src_frac2 = 0;
                col_src_frac1 = ((height - 1) << 8) / (corner_x[3] - corner_x[1]);
            } else {
                src_off = bitmap_width * height - 1 - (int)((long)(bitmap_width - 1) * (corner_x[1] - corner_x[0])
                                                            / (corner_x[2] - corner_x[0])) * height;
            }
            break;
        case 4:
            if (corner_y[1] < corner_y[2]) {
                src_off = 0;
                col_src_frac2 = ((bitmap_width - 1) << 8) / (corner_x[3] - corner_x[1]);
                col_src_frac1 = 0;
            } else {
                src_off = height - 1 - (int)((long)(height - 1) * (corner_x[1] - corner_x[0])
                                             / (corner_x[2] - corner_x[0]));
            }
            break;
        }
        if (corner_y[1] < corner_y[2]) {
            col_src_step = 0;
            if (col_src_frac1 >= 256) {
                col_src_step = col_src_frac1 / 256 * col_src_extra1;
                col_src_frac1 = col_src_frac1 % 256;
            }
            if (col_src_frac2 >= 256) {
                col_src_step += col_src_frac2 / 256 * col_src_extra2;
                col_src_frac2 = col_src_frac2 % 256;
            }
        }
        if (corner_x[2] >= clip_left && corner_x[1] <= clip_right) {
            skip_columns = clip_left - corner_x[1] - 1;
            if (clip_right < corner_x[2]) columns = clip_right - corner_x[1] + 1;
            if (remap == 0)
                Draw_Quad_Strip(strip_x, strip_y, columns, strip_rows, col_rows_step, col_dst_step,
                          col_dst_frac, col_dst_extra, src_off, bitmap + 1, col_src_step, col_src_frac1,
                          col_src_extra1, col_src_frac2, col_src_extra2, row_src_step, row_src_frac1,
                          row_src_extra1, row_src_frac2, row_src_extra2, skip_columns, clip_left * 80,
                          (clip_right + 1) * 80);
            else
                Draw_Quad_Remap_Strip(strip_x, strip_y, columns, strip_rows, col_rows_step, col_dst_step,
                          col_dst_frac, col_dst_extra, src_off, bitmap + 1, col_src_step, col_src_frac1,
                          col_src_extra1, col_src_frac2, col_src_extra2, row_src_step, row_src_frac1,
                          row_src_extra1, row_src_frac2, row_src_extra2, skip_columns, clip_left * 80,
                          (clip_right + 1) * 80);
        }
        /* The third strip. */
        strip_x = corner_x[2];
        columns = corner_x[3] - corner_x[2] + 1;
        col_rows_step = -(((tall_rows - 1) << 8) / (columns - 1));
        if (corner_y[1] < corner_y[2]) {
            strip_y = corner_y[3] - (corner_y[3] - corner_y[1]) * (corner_x[3] - corner_x[2])
                      / (corner_x[3] - corner_x[1]);
        } else {
            strip_y = corner_y[2];
            col_dst_extra = 80;
            col_dst_frac = ((corner_y[3] - corner_y[2]) << 8) / (corner_x[3] - corner_x[2]);
            if (col_dst_frac < 256) {
                col_dst_step = 0;
            } else {
                col_dst_step = col_dst_frac / 256 * 80;
                col_dst_frac = col_dst_frac % 256;
            }
        }
        switch (corner[0]) {
        case 1:
            if (corner_y[1] < corner_y[2]) {
                src_off = (int)((long)(height - 1) * (corner_x[2] - corner_x[1]) / (corner_x[3] - corner_x[1]))
                          + (bitmap_width - 1) * height;
            } else {
                src_off = (bitmap_width - 1) * height;
                col_src_frac2 = 0;
                col_src_frac1 = ((height - 1) << 8) / (corner_x[3] - corner_x[2]);
            }
            break;
        case 2:
            if (corner_y[1] < corner_y[2]) {
                src_off = bitmap_width * height - 1 - (int)((long)(bitmap_width - 1) * (corner_x[2] - corner_x[1])
                                                            / (corner_x[3] - corner_x[1])) * height;
            } else {
                src_off = bitmap_width * height - 1;
                col_src_frac2 = ((bitmap_width - 1) << 8) / (corner_x[3] - corner_x[2]);
                col_src_frac1 = 0;
            }
            break;
        case 3:
            if (corner_y[1] < corner_y[2]) {
                src_off = height - 1 - (int)((long)(height - 1) * (corner_x[2] - corner_x[1])
                                             / (corner_x[3] - corner_x[1]));
            } else {
                src_off = height - 1;
                col_src_frac2 = 0;
                col_src_frac1 = ((height - 1) << 8) / (corner_x[3] - corner_x[2]);
            }
            break;
        case 4:
            if (corner_y[1] < corner_y[2]) {
                src_off = (int)((long)(bitmap_width - 1) * (corner_x[2] - corner_x[1])
                                / (corner_x[3] - corner_x[1])) * height;
            } else {
                src_off = 0;
                col_src_frac2 = ((bitmap_width - 1) << 8) / (corner_x[3] - corner_x[2]);
                col_src_frac1 = 0;
            }
            break;
        }
        if (corner_y[1] >= corner_y[2]) {
            col_src_step = 0;
            if (col_src_frac1 >= 256) {
                col_src_step = col_src_frac1 / 256 * col_src_extra1;
                col_src_frac1 = col_src_frac1 % 256;
            }
            if (col_src_frac2 >= 256) {
                col_src_step += col_src_frac2 / 256 * col_src_extra2;
                col_src_frac2 = col_src_frac2 % 256;
            }
        }
        if (corner_x[3] >= clip_left && corner_x[2] <= clip_right) {
            skip_columns = clip_left - corner_x[2] - 1;
            if (clip_right < corner_x[3]) columns = clip_right - corner_x[2] + 1;
            if (remap == 0)
                Draw_Quad_Strip(strip_x, strip_y, columns, strip_rows, col_rows_step, col_dst_step,
                          col_dst_frac, col_dst_extra, src_off, bitmap + 1, col_src_step, col_src_frac1,
                          col_src_extra1, col_src_frac2, col_src_extra2, row_src_step, row_src_frac1,
                          row_src_extra1, row_src_frac2, row_src_extra2, skip_columns, clip_left * 80,
                          (clip_right + 1) * 80);
            else
                Draw_Quad_Remap_Strip(strip_x, strip_y, columns, strip_rows, col_rows_step, col_dst_step,
                          col_dst_frac, col_dst_extra, src_off, bitmap + 1, col_src_step, col_src_frac1,
                          col_src_extra1, col_src_frac2, col_src_extra2, row_src_step, row_src_frac1,
                          row_src_extra1, row_src_frac2, row_src_extra2, skip_columns, clip_left * 80,
                          (clip_right + 1) * 80);
        }
    }
}

/*
 * Draw_Bitmap_Along_Line: draws bitmap stretched along the line from (x1, y1) to (x2, y2), its height
 * across the line and centred on it (Draw_Bitmap_Quad), x scaled by 12/10 for the screen's aspect.
 */
void far Draw_Bitmap_Along_Line(register int x1, int y1, int x2, int y2, unsigned bitmap)
{
    int x3, y3, x4, y4, dy, dx, width, angle, remap, across, half_x, half_y;
    register int height;
    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    remap = Far_Peek_Word(bitmap, 8);  /* read but never used */
    dx = x2 - x1;
    dy = y2 - y1;
    angle = Vector_Angle(dx, dy);
    across = 90 - angle;
    if (across < 0) across += 360;
    half_x = Scale_By_Cosine(across, height) / 2;
    half_y = Scale_By_Sine(across, height) / 2;
    x1 += half_x;
    y1 -= half_y;
    x2 += half_x;
    y2 -= half_y;
    x3 = x2 - Scale_By_Sine(angle, height * 12) / 10;
    y3 = y2 + Scale_By_Cosine(angle, height);
    x4 = x1 - Scale_By_Sine(angle, height * 12) / 10;
    y4 = y1 + Scale_By_Cosine(angle, height);
    Draw_Bitmap_Quad(x1, y1, x2, y2, x3, y3, x4, y4, bitmap, height, width);
}

/*
 * Rotate_Box_Corners: turns the corners of a width by height box, its top left at (*x1, *y1), by angle
 * degrees about its centre, x scaled by 12/10 and y by 22/25 for the screen's aspect; returns
 * the corners clockwise from the top left in *x1, *y1 to *x4, *y4.
 */
void far Rotate_Box_Corners(int angle, int width, int height, int *x1, int *y1, int *x2, int *y2, int *x3, int *y3,
                   int *x4, int *y4)
{
    int center_x;
    int center_y;
    int old_x;

    center_x = *x1 + width / 2;
    center_y = *y1 + height / 2;
    *x2 = *x1 + width - 1;
    *y2 = *y1;
    *x3 = *x1 + width - 1;
    *y3 = *y1 + height - 1;
    *x4 = *x1;
    *y4 = *y1 + height - 1;
    old_x = *x1;
    *x1 = center_x + Scale_By_Cosine(angle, *x1 - center_x) - Scale_By_Sine(angle, (*y1 - center_y) * 12) / 10;
    *y1 = center_y + Scale_By_Cosine(angle, *y1 - center_y) + Scale_By_Sine(angle, (old_x - center_x) * 22) / 25;
    old_x = *x2;
    *x2 = center_x + Scale_By_Cosine(angle, *x2 - center_x) - Scale_By_Sine(angle, (*y2 - center_y) * 12) / 10;
    *y2 = center_y + Scale_By_Cosine(angle, *y2 - center_y) + Scale_By_Sine(angle, (old_x - center_x) * 22) / 25;
    old_x = *x3;
    *x3 = center_x + Scale_By_Cosine(angle, *x3 - center_x) - Scale_By_Sine(angle, (*y3 - center_y) * 12) / 10;
    *y3 = center_y + Scale_By_Cosine(angle, *y3 - center_y) + Scale_By_Sine(angle, (old_x - center_x) * 22) / 25;
    old_x = *x4;
    *x4 = center_x + Scale_By_Cosine(angle, *x4 - center_x) - Scale_By_Sine(angle, (*y4 - center_y) * 12) / 10;
    *y4 = center_y + Scale_By_Cosine(angle, *y4 - center_y) + Scale_By_Sine(angle, (old_x - center_x) * 22) / 25;
}

/*
 * Draw_Bitmap: draws bitmap whole, unclipped, with its top left at screen column x, row y of the
 * page at draw_page_seg (Draw_Bitmap_Part).
 */
void far Draw_Bitmap(int x, int y, register unsigned bitmap)
{
    Draw_Bitmap_Part(x, y, 16, bitmap, Far_Peek_Word(bitmap, 0), Far_Peek_Word(bitmap, 2), 0);
}

/*
 * Draw_Bitmap_Clipped: draws bitmap with its top left at screen column x, row y of the page at
 * draw_page_seg, clipped to the window clip_left, clip_top to clip_right, clip_bottom
 * (Draw_Bitmap_Part). Returns 0 if it lies wholly outside the window; otherwise nothing.
 */
int far Draw_Bitmap_Clipped(register int x, register int y, unsigned bitmap)
{
    int right, bottom, skip_rows, width, height, first_column, first_row, draw_x, draw_y, rows, columns,
        start;
    if (x > clip_right) return 0;
    if (y > clip_bottom) return 0;
    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    right = x + width - 1;
    if (right < clip_left) return 0;
    bottom = y + height - 1;
    if (bottom < clip_top) return 0;
    if (x >= clip_left) { first_column = 0; draw_x = x; }
    else { first_column = clip_left - x; draw_x = clip_left; }
    if (y >= clip_top) { first_row = 0; draw_y = y; }
    else { first_row = clip_top - y; draw_y = clip_top; }
    columns = (right < clip_right ? right : clip_right) - draw_x + 1;
    if (columns > width) columns = width;
    rows = (bottom < clip_bottom ? bottom : clip_bottom) - draw_y + 1;
    if (rows > height) rows = height;
    start = first_column * height + first_row + 16;
    skip_rows = height - rows;  /* the rows each column skips below the part drawn and above the next */
    Draw_Bitmap_Part(draw_x, draw_y, start, bitmap, columns, rows, skip_rows);
}

/*
 * Draw_Bitmap_To_Bitmap: draws bitmap src onto bitmap dst, colour 0 transparent, with src's top left at
 * column x, row y of dst, clipped to dst (Copy_Bitmap_Part). Returns 0 if they do not
 * overlap; otherwise nothing.
 */
int far Draw_Bitmap_To_Bitmap(int x, int y, unsigned dst, unsigned src)
{
    int right, bottom, src_skip, dst_skip, width, src_x, src_y, dst_x, dst_y, columns, src_off, dst_off;
    register int height, rows;
    width = Far_Peek_Word(dst, 0);
    height = Far_Peek_Word(dst, 2);
    if (width - 1 < x) return 0;
    if (height - 1 < y) return 0;
    right = x + Far_Peek_Word(src, 0) - 1;
    if (right < 0) return 0;
    bottom = y + Far_Peek_Word(src, 2) - 1;
    if (bottom < 0) return 0;
    if (x >= 0) { src_x = 0; dst_x = x; }
    else { src_x = -x; dst_x = 0; }
    if (y >= 0) { src_y = 0; dst_y = y; }
    else { src_y = -y; dst_y = 0; }
    columns = (width - 1 > right ? right - dst_x + 1 : width - dst_x);
    if (columns > width) columns = width;
    rows = (height - 1 > bottom ? bottom : height - 1) - dst_y + 1;
    if (rows > height) rows = height;
    dst_off = dst_x * height + dst_y + 16;
    dst_skip = height - rows;
    src_off = Far_Peek_Word(src, 2) * src_x + src_y + 16;
    src_skip = Far_Peek_Word(src, 2) - rows;
    Copy_Bitmap_Part(dst_off, dst, src_off, src, dst_skip, src_skip, columns, rows);
}

/*
 * Mask_Bitmap: masks bitmap dst by bitmap mask placed at column x, row y of dst, clipped as
 * Draw_Bitmap_To_Bitmap clips: clears (to 0) each pixel of dst under a transparent pixel of mask
 * (Mask_Bitmap_Columns). Returns 0 if they do not overlap; otherwise nothing.
 */
int far Mask_Bitmap(int x, int y, unsigned dst, unsigned mask)
{
    int right, bottom, mask_skip, dst_skip, width, mask_x, mask_y, dst_x, dst_y, columns, mask_off, dst_off;
    register int height, rows;
    width = Far_Peek_Word(dst, 0);
    height = Far_Peek_Word(dst, 2);
    if (width - 1 < x) return 0;
    if (height - 1 < y) return 0;
    right = x + Far_Peek_Word(mask, 0) - 1;
    if (right < 0) return 0;
    bottom = y + Far_Peek_Word(mask, 2) - 1;
    if (bottom < 0) return 0;
    if (x >= 0) { mask_x = 0; dst_x = x; }
    else { mask_x = -x; dst_x = 0; }
    if (y >= 0) { mask_y = 0; dst_y = y; }
    else { mask_y = -y; dst_y = 0; }
    columns = (width - 1 > right ? right - dst_x + 1 : width - dst_x);
    if (columns > width) columns = width;
    rows = (height - 1 > bottom ? bottom : height - 1) - dst_y + 1;
    if (rows > height) rows = height;
    dst_off = dst_x * height + dst_y + 16;
    dst_skip = height - rows;
    mask_off = Far_Peek_Word(mask, 2) * mask_x + mask_y + 16;
    mask_skip = Far_Peek_Word(mask, 2) - rows;
    Mask_Bitmap_Columns(dst_off, dst, mask_off, mask, dst_skip, mask_skip, columns, rows);
}

/*
 * Clear_Bitmap_Color_Range: makes transparent (0) every pixel of bitmap whose colour lies in first_color to
 * last_color inclusive. The assembly saves DS, ES, SI and DI.
 */
void far Clear_Bitmap_Color_Range(unsigned bitmap, int first_color, int last_color)
{
    int count, width, height;
    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    count = width * height;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    /* DS:SI and ES:DI = the first pixel, bitmap:10h; CX = count pixels, BL = first_color,
       DL = last_color. */
    asm mov si, 16
    asm mov di, 16
    asm mov cx, count
    asm mov bx, first_color
    asm mov dx, last_color
    asm mov ax, bitmap
    asm mov es, ax
    asm mov ds, ax
    /* For each pixel: if BL <= it <= DL (unsigned), write 0 over it; DI follows SI. */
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

/*
 * Clear_Bitmap_Outside_Rectangle: clears (to 0) every pixel of bitmap outside the rectangle from (left, top) to
 * (right, bottom) inclusive, clipped to the bitmap; the last clear starts at column right
 * itself, so that column is cleared too. Clears the whole bitmap and returns 0 if the
 * rectangle lies outside it; otherwise nothing.
 */
int far Clear_Bitmap_Outside_Rectangle(int left, int top, register int right, int bottom, unsigned bitmap)
{
    int width, x, rows_below;
    register int height;
    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    if (left >= width || top >= height || right < 0 || bottom < 0) {
        Far_Zero_Bytes(16, bitmap, height * width);
        return 0;
    }
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (right > width - 1) right = width - 1;
    if (bottom > height - 1) bottom = height - 1;
    if (left > 0) Far_Zero_Bytes(16, bitmap, left * height);
    rows_below = height - 1 - bottom;
    for (x = left; x <= right; x++) {
        if (top) Far_Zero_Bytes(x * height + 16, bitmap, top);
        /* a quirk of the original: starts at row bottom, not below it, so it clears row bottom
           and leaves the last row */
        if (rows_below) Far_Zero_Bytes(x * height + bottom + 16, bitmap, rows_below);
    }
    if (width - 1 > right) Far_Zero_Bytes(right * height + 16, bitmap, (width - right) * height);
}

/*
 * Clear_Bitmap_Rectangle: clears (to 0) the pixels of bitmap inside the rectangle from (left, top) to
 * (right, bottom) inclusive, clipped to the bitmap. Clears the whole bitmap and returns 0 if
 * the rectangle lies outside it; otherwise nothing. The assembly saves DI and ES, and Borland
 * saves SI, which it uses.
 */
int far Clear_Bitmap_Rectangle(int left, int top, int right, int bottom, unsigned bitmap)
{
    int width, height, skip, start, columns, rows;
    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    if (left >= width || top >= height || right < 0 || bottom < 0) {
        Far_Zero_Bytes(16, bitmap, height * width);
        return 0;
    }
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (right > width - 1) right = width - 1;
    if (bottom > height - 1) bottom = height - 1;
    rows = bottom - top + 1;
    skip = height - rows;
    start = left * height + top;
    columns = right - left + 1;
    /* Assembly: ES saved around a far access and string moves (ASSEMBLY.md). */
    asm push di
    asm push es
    /* DX = rows, BX = columns, SI = skip, the bytes between two columns' parts; ES:DI = the
       rectangle's first pixel, start bytes into the pixels at segment bitmap + 1; AL = 0. */
    asm mov dx, rows
    asm mov bx, columns
    asm mov si, skip
    asm mov di, start
    asm mov ax, bitmap
    asm inc ax
    asm mov es, ax
    asm xor al, al
    /* For each column: clear its DX pixels, then skip to the next column's part. */
clear_rectangle:
    asm mov cx, dx
    asm rep stosb
    asm add di, si
    asm dec bx
    asm jne clear_rectangle
    asm pop es
    asm pop di
}

/*
 * Recolor_Bitmap_By_Brightness: recolours bitmap by brightness into all num_steps colours of the table colors,
 * darkest to brightest (Recolor_Bitmap_Brightness_Steps with every step).
 */
void far Recolor_Bitmap_By_Brightness(unsigned bitmap, unsigned char *colors, register int num_steps)
{
    Recolor_Bitmap_Brightness_Steps(bitmap, colors, num_steps, 0, num_steps - 1);
}

/*
 * Recolor_Bitmap_Brightness_Range: as Recolor_Bitmap_By_Brightness, but recolours only the colours in brightness steps first_step to
 * last_step, clamped to 0 to num_steps - 1.
 */
void far Recolor_Bitmap_Brightness_Range(unsigned bitmap, unsigned char *colors, register int num_steps,
                   register int first_step, int last_step)
{
    if (first_step < 0) first_step = 0;
    if (last_step >= num_steps) last_step = num_steps - 1;
    Recolor_Bitmap_Brightness_Steps(bitmap, colors, num_steps, first_step, last_step);
}

/*
 * Recolor_Bitmap_Brightness_Steps: divides the brightness of the colours bitmap uses (Get_Bitmap_Color_Brightness),
 * from the least to the greatest, into num_steps steps and recolours (Replace_Bitmap_Color) each
 * colour in steps first_step to last_step to colors[its step]; all to colors[0] if they are equally
 * bright. Returns 0 if num_steps is 0, otherwise nothing (the int is for that return's bytes).
 */
int far Recolor_Bitmap_Brightness_Steps(unsigned bitmap, unsigned char *colors, int num_steps, int first_step, int last_step)
{
    register int color;
    register unsigned char *table = colors;  /* the register copy the bytes need */
    unsigned char darkest, brightest;
    int range;
    int step;
    unsigned char brightness[256];

    if (num_steps == 0) return 0;
    Get_Bitmap_Color_Brightness(bitmap, brightness);
    brightest = 0;
    darkest = 0xFF;
    for (color = 0; color < 256; color++) {
        if (brightness[color] != 0xFF) {  /* FFh: a colour the bitmap does not use */
            if (brightness[color] < darkest) darkest = brightness[color];
            if (brightness[color] > brightest) brightest = brightness[color];
        }
    }
    range = brightest - darkest;
    if (range != 0) {
        for (color = 0; color < 256; color++) {
            if (brightness[color] != 0xFF) {
                step = (brightness[color] + range / num_steps / 2 - darkest) * (num_steps - 1) / range;
                if (step >= first_step && step <= last_step)
                    brightness[color] = table[step];
                else
                    brightness[color] = 0xFF;
            }
        }
    } else {
        for (color = 0; color < 256; color++) {
            if (brightness[color] != 0xFF) brightness[color] = table[0];
        }
    }
    /* brightness[] now holds each colour's new colour, FFh to leave it. */
    for (color = 0; color < 256; color++) {
        if (brightness[color] != 0xFF) Replace_Bitmap_Color(bitmap, color, brightness[color]);
    }
}

/*
 * Scale_Bitmap: scales bitmap in place to x_percent of its width and y_percent of its height,
 * enlarging (Enlarge_Bitmap) and then shrinking (Shrink_Bitmap) as each needs; blanks it instead
 * (FUN_13176) if either would come to less than one pixel.
 */
void far Scale_Bitmap(unsigned bitmap, register int x_percent, register int y_percent)
{
    int shrink_x, shrink_y, width, height;
    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    if (x_percent <= 0 || y_percent <= 0 || width * x_percent / 100 < 1 || height * y_percent / 100 < 1) {
        FUN_13176(width, height, bitmap);
    } else {
        shrink_x = x_percent;
        shrink_y = y_percent;
        if (x_percent < 100 && y_percent > 100) x_percent = 100;
        if (x_percent > 100 && y_percent < 100) y_percent = 100;
        if (x_percent > 100 || y_percent > 100) Enlarge_Bitmap(bitmap, x_percent, y_percent);
        if (shrink_x > 100) shrink_x = 100;
        if (shrink_y > 100) shrink_y = 100;
        if (shrink_x < 100 || shrink_y < 100) Shrink_Bitmap(bitmap, shrink_x, shrink_y);
    }
}

/*
 * FUN_15BC0: game logic. Opens an animation held in EMS: keeps the LBX file name p1 ([bp+6],
 * near) in emm_animation_lbx_name and the entry p2 ([bp+8]) in emm_animation_entry, loads the entry's first 3FACh bytes into
 * EMS handle vga_file_handle from page 0 (FUN_15DA3), copies their 16-byte header to the picture header
 * at segment emm_animation_seg (EMM_Read), and points that header at the data: handle vga_file_handle at 0Ah,
 * offset 0 at 0Ch. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_15BC0(char * p1, int p2)
{
    strcpy(emm_animation_lbx_name, p1);
    emm_animation_entry = p2;
    FUN_15DA3(0L, 0x3facL, 0);
    EMM_Read(0, emm_animation_seg, 0L, 16, vga_file_handle);
    Far_Poke_Word(emm_animation_seg, 10, vga_file_handle);
    Far_Poke_Word(emm_animation_seg, 12, 0);
}

/*
 * FUN_15C35: game logic, through EMS and file routines. Draws the next frame of the animation
 * FUN_15BC0 opened and moves emm_animation_seg's frame (word 4) on, back to the loop frame after the last;
 * loads the frame's palette first if it carries one. Reads the frame's start and end offsets
 * from the frame table in EMS handle vga_file_handle (EMM_Read), loads the frame's bytes from the LBX
 * entry into EMS from page 1 (FUN_15DA3; error 16 through FUN_0919A if over 64K), points the
 * frame's table entry at 4000h, the start of page 1, while Draw_EMM_Animation_Frame draws it at (0, 0), and
 * then restores the entry (EMM_Write). No arguments. Returns nothing. Changes AX, BX, CX, DX,
 * ES (C convention).
 */
void far FUN_15C35(void)
{
    register int frame;
    register unsigned next;
    long start;
    long page;
    long end;
    long size;

    frame = Far_Peek_Word(emm_animation_seg, 4);
    next = frame + 1;
    if (Far_Peek_Word(emm_animation_seg, 6) <= next)
        Far_Poke_Word(emm_animation_seg, 4, Far_Peek_Word(emm_animation_seg, 8));
    else
        Far_Poke_Word(emm_animation_seg, 4, next);
    if (Far_Peek_Word(emm_animation_seg, 14))
        Load_Picture_Palette(emm_animation_seg, frame);
    EMM_Read(&start, 0, (long)(frame * 4 + 0x12), 4, vga_file_handle);
    EMM_Read(&end, 0, (long)(frame * 4 + 0x16), 4, vga_file_handle);
    size = end - start;
    if (size > 0x10000L)
        FUN_0919A(emm_animation_lbx_name, 16, emm_animation_entry);
    page = 0x4000L;
    EMM_Write((int)&page, 0, frame * 4 + 0x12, 4, vga_file_handle);
    FUN_15DA3(start, size, 1);
    Draw_EMM_Animation_Frame(0, 0, emm_animation_seg, frame);
    EMM_Write((int)&start, 0, frame * 4 + 0x12, 4, vga_file_handle);
}

/*
 * FUN_15DA3: game logic, through EMS and file routines. Loads entry emm_animation_entry of the LBX file
 * emm_animation_lbx_name into EMS handle vga_file_handle: skips skip ([bp+6], a long) bytes of it, reads at most
 * max_size ([bp+0Ah], a long) bytes and puts them in 16K logical pages from first_page
 * ([bp+0Eh]) on, mapping each into the page frame (EMM_Get_Page_Frame, EMM_Map_Four_Pages) and reading the file
 * into it (FUN_08F6E opens, LBX_Seek seeks, LBX_Read_Segment reads). Reports
 * error 12 through FUN_0919A if there is no EMS handle and error 2 if nothing is left after the
 * skip or the seek fails; those reports name the local name, which is never filled in, not
 * emm_animation_lbx_name. Leaves the last page mapped. Returns nothing. Changes AX, BX, CX, DX, ES (C
 * convention).
 */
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

    if (vga_file_handle == 0)
        FUN_0919A(emm_animation_lbx_name, 12, 0);
    fh = FUN_08F6E(emm_animation_lbx_name, emm_animation_entry, &offset, &size, 0);
    offset += skip;
    size -= skip;
    if (size <= 0)
        FUN_0919A(name, 2, emm_animation_entry);
    if (max_size < size)
        size = max_size;
    if (LBX_Seek(offset, fh) == 0)
        FUN_0919A(name, 2, emm_animation_entry);
    pages = size / 0x4000L;
    if (size % 0x4000L)
        pages++;
    dst = EMM_Get_Page_Frame();
    page = first_page;
    left = size;
    chunk = 0x4000;
    while (left >= 0x4000L) {
        left -= 0x4000L;
        EMM_Map_Four_Pages(vga_file_handle, page);
        LBX_Read_Segment(dst, chunk, fh);
        page++;
    }
    if (left > 0) {
        chunk = left;
        EMM_Map_Four_Pages(vga_file_handle, page);
        LBX_Read_Segment(dst, chunk, fh);
    }
}

/*
 * Get_EMM_Animation_Frame: returns the frame the EMS animation that FUN_15BC0 opened draws next (word 4 of
 * its header at emm_animation_seg).
 */
int far Get_EMM_Animation_Frame(void)
{
    return Far_Peek_Word(emm_animation_seg, 4);
}

/*
 * Set_EMM_Animation_Frame: sets the frame the EMS animation that FUN_15BC0 opened draws next (word 4 of its
 * header at emm_animation_seg).
 */
void far Set_EMM_Animation_Frame(int frame)
{
    Far_Poke_Word(emm_animation_seg, 4, frame);
}

/*
 * Get_Picture_Full_Frames_Flag: returns picture's byte 10h: nonzero if each frame is drawn whole, 0 if it only
 * draws its changes over the one before. Reads it from the header, or, if byte 0Ah names an
 * EMS handle, from the picture's data in EMS (EMM_Read), at byte 0Bh's 16K page, word 0Ch's offset.
 */
int far Get_Picture_Full_Frames_Flag(unsigned picture)
{
    int full_frames;
    unsigned long emm_offset;
    int emm_handle;

    emm_handle = Far_Peek_Byte(picture, 10);
    full_frames = 0;
    if (!emm_handle)
        full_frames = Far_Peek_Byte(picture, 16);
    else {
        emm_offset = ((unsigned long)(unsigned)Far_Peek_Byte(picture, 11) << 14) + (unsigned)Far_Peek_Word(picture, 12);
        EMM_Read(&full_frames, 0, emm_offset + 16, 1, emm_handle);
    }
    return full_frames;
}

/*
 * Set_Bitmap_Remap_Flag: sets bitmap's remap flag (byte 8), so that its colours E8h and up draw as remaps
 * of the pixels beneath.
 */
void far Set_Bitmap_Remap_Flag(unsigned bitmap)
{
    Far_Poke_Byte(bitmap, 8, 1);
}

/*
 * Outline_Bitmap: outlines bitmap in color: every transparent (0) pixel next to a solid one, above or
 * below it in its column and then left or right of it in its row, becomes color. Pixels already
 * color count as transparent, so the outline does not grow.
 */
void far Outline_Bitmap(unsigned bitmap, int color)
{
    int height, width, count;
    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    count = width * height;
    /* Assembly: DS switched, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push di
    /* Down the columns. CX = count pixels, DX = height, AH = the outline colour; DS:SI = the
       first pixel, at segment bitmap + 1; DI = the row in the column; BL = 1 after a solid
       pixel, BH = 1 after a transparent one (both 0 at a column's top). */
    asm mov cx, count
    asm mov dx, height
    asm mov ax, color
    asm mov ah, al
    asm mov bx, bitmap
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
    /* Solid: outline the transparent pixel above it, if there was one. */
    asm cmp bh, 0
    asm je outline_col_solid
    asm mov [si-2], ah
outline_col_solid:
    asm xor bh, bh
    asm mov bl, 1
    asm jmp outline_col_next
    /* Transparent: outline it if the pixel above was solid. */
outline_col_empty:
    asm cmp bl, 0
    asm je outline_col_clear
    asm mov [si-1], ah
outline_col_clear:
    asm xor bl, bl
    asm mov bh, 1
    /* Next row; at the column's end start the next column with no pixel above. */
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
    /* Along the rows, as above: SI steps height bytes to the next column; DI = count, the end
       of the pixels, where a row ends. BL and BH as above, for the pixel to the left. */
    asm mov cx, count
    asm mov di, cx
    asm mov dx, height
    asm mov ax, color
    asm mov ah, al
    asm mov bx, bitmap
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
    /* Solid: outline the transparent pixel to its left, if there was one. */
    asm cmp bh, 0
    asm je outline_row_solid
    asm sub si, dx
    asm mov [si-1], ah
    asm add si, dx
outline_row_solid:
    asm xor bh, bh
    asm mov bl, 1
    asm jmp outline_row_next
    /* Transparent: outline it if the pixel to the left was solid. */
outline_row_empty:
    asm cmp bl, 0
    asm je outline_row_clear
    asm mov [si-1], ah
outline_row_clear:
    asm xor bl, bl
    asm mov bh, 1
    /* Next column; past the last, the next row's first pixel, with no pixel to its left. */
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

/*
 * Outline_Bitmap_Skip_Remaps: as Outline_Bitmap, outlines bitmap in color, but pixels above DFh (repeat codes and
 * remap colours) also count as transparent: they make no outline, and one next to a solid
 * pixel becomes color. The realm glow of enchanted units starts with it.
 */
void far Outline_Bitmap_Skip_Remaps(unsigned bitmap, int color)
{
    int height, width, count;
    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    count = width * height;
    /* Assembly: DS switched, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push di
    /* Down the columns. CX = count pixels, DX = height, AH = the outline colour; DS:SI = the
       first pixel, at segment bitmap + 1; DI = the row in the column; BL = 1 after a solid
       pixel, BH = 1 after a transparent one (both 0 at a column's top). */
    asm mov cx, count
    asm mov dx, height
    asm mov ax, color
    asm mov ah, al
    asm mov bx, bitmap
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
    /* Solid: outline the transparent pixel above it, if there was one. */
    asm cmp bh, 0
    asm je edge_col_solid
    asm mov [si-2], ah
edge_col_solid:
    asm xor bh, bh
    asm mov bl, 1
    asm jmp edge_col_next
    /* Transparent: outline it if the pixel above was solid. */
edge_col_empty:
    asm cmp bl, 0
    asm je edge_col_clear
    asm mov [si-1], ah
edge_col_clear:
    asm xor bl, bl
    asm mov bh, 1
    /* Next row; at the column's end start the next column with no pixel above. */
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
    /* Along the rows, as above: SI steps height bytes to the next column; DI = count, the end
       of the pixels, where a row ends. BL and BH as above, for the pixel to the left. */
    asm mov cx, count
    asm mov di, cx
    asm mov dx, height
    asm mov ax, color
    asm mov ah, al
    asm mov bx, bitmap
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
    /* Solid: outline the transparent pixel to its left, if there was one. */
    asm cmp bh, 0
    asm je edge_row_solid
    asm sub si, dx
    asm mov [si-1], ah
    asm add si, dx
edge_row_solid:
    asm xor bh, bh
    asm mov bl, 1
    asm jmp edge_row_next
    /* Transparent: outline it if the pixel to the left was solid. */
edge_row_empty:
    asm cmp bl, 0
    asm je edge_row_clear
    asm mov [si-1], ah
edge_row_clear:
    asm xor bl, bl
    asm mov bh, 1
    /* Next column; past the last, the next row's first pixel, with no pixel to its left. */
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

/*
 * Replace_Bitmap_Color_Scattered: recolours every pixel of color in bitmap with a colour of the 8-byte table colors,
 * the index moving on by 0, 1, 2, ... 7, 0, ... (mod 8) at each pixel, so that the colours
 * scatter: the shimmer of the realm glow on an outline Outline_Bitmap_Skip_Remaps or Outline_Bitmap drew.
 */
void far Replace_Bitmap_Color_Scattered(unsigned bitmap, int color, unsigned char *colors)
{
    int width, count, height;
    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    count = width * height;
    /* Assembly: ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push es
    asm push si
    asm push di
    /* CX = count pixels, AH = the colour to replace, DS:SI = the table; ES:DI = the first
       pixel, at segment bitmap + 1; BX = the table index, DX = its step. */
    asm mov cx, count
    asm mov ax, color
    asm mov ah, al
    asm mov si, colors
    asm mov bx, bitmap
    asm inc bx
    asm mov es, bx
    asm xor bx, bx
    asm xor dx, dx
    asm xor di, di
    /* For each pixel: if it is AH, write table byte BX over it. */
remap_pixel:
    asm mov al, es:[di]
    asm cmp al, ah
    asm jne remap_next
    asm mov al, [bx+si]
    asm mov es:[di], al
    /* Next pixel; index += step, step += 1, both mod 8. */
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

/*
 * Draw_Rectangle_To_Bitmap: draws the outline of a box_width by box_height rectangle with its top left at
 * (left, top) in color into bitmap, skipping pixels outside it and on its row 0 and column 0.
 * A quirk of the original: it indexes the pixels from the header's start, and steps a column
 * by box_height rather than the bitmap's height.
 */
void far Draw_Rectangle_To_Bitmap(unsigned bitmap, int left, int top, int box_width, int box_height, int color)
{
    int height, width, size;  /* size is never used */
    char far *pixels;
    int x, y;

    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    size = height * width;
    pixels = (char far *)Segment_To_Far_Pointer(bitmap);
    if (left < width && left > 0) {
        for (y = top; y < top + box_height; y++) {
            if (y < height && y > 0)
                pixels[left * box_height + y] = color;
        }
    }
    if (left + box_width - 1 < width && left + box_width - 1 > 0) {
        for (y = top; y < top + box_height; y++) {
            if (y < height && y > 0)
                pixels[(left + box_width - 1) * box_height + y] = color;
        }
    }
    if (top < height && top > 0) {
        for (x = left; x < left + box_width; x++) {
            if (x < width && x > 0)
                pixels[x * box_height + top] = color;
        }
    }
    if (top + box_height - 1 < height && top + box_height - 1 > 0) {
        for (x = left; x < left + box_width; x++) {
            if (x < width && x > 0)
                pixels[x * box_height + (top + box_height - 1)] = color;
        }
    }
}

/*
 * Get_Bitmap_Solid_Bounds: finds the smallest rectangle holding every solid (nonzero) pixel of bitmap, its
 * left column, top row, width and height; callers centre the figure, building or portrait by it.
 */
void far Get_Bitmap_Solid_Bounds(unsigned bitmap, int *left, int *top, int *box_width, int *box_height)
{
    int height, width, max_y, max_x, size, x, y, pos;  /* size is never used */
    char far *pixels;

    width = Far_Peek_Word(bitmap, 0);
    height = Far_Peek_Word(bitmap, 2);
    size = height * width;
    pixels = (char far *)Segment_To_Far_Pointer(bitmap);
    *left = 1000;
    *top = 1000;
    max_x = 0;
    max_y = 0;
    pos = 16;  /* the first pixel, past the header */
    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            if (pixels[pos] != 0) {
                if (*left > x) *left = x;
                if (*top > y) *top = y;
                if (max_x < x) max_x = x;
                if (max_y < y) max_y = y;
            }
            pos++;
        }
    }
    *box_height = max_y - *top + 1;
    *box_width = max_x - *left + 1;
}


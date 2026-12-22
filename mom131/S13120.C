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
   FUN_13A01: draws a picture's next animation frame at (p1, p2) clipped to clip_left..clip_bottom (Draw_Clipped_Frame,
     Draw_Clipped_Remap_Frame or Draw_Clipped_EMM_Frame), advancing its frame; returns 0 if wholly off-clip.
   FUN_13BBB: advances a picture's animation and decodes its frames into a destination segment.
   FUN_13D2C: masks and wraps a value using picture header bounds, then stores it in the header.
   FUN_13D92: clears the word at offset 4 in a picture header.
   FUN_13DA9: reads the word at offset 4 in a picture header.
   FUN_13DBE: reads the word at offset 6 in a picture header.
   FUN_13DD3: reads the word at offset 0 in a picture header.
   FUN_13DE7: reads the word at offset 2 in a picture header.
   FUN_13DFC: reads picture dimensions, prepares drawing coordinates, and draws the picture.
   FUN_13E7D: draws a picture mapped onto a four-corner quad, sorting the corners by x and
     drawing it in up to three vertical strips with Draw_Quad_Strip or Draw_Quad_Remap_Strip; returns 0 if off-clip.
   FUN_14F38: draws a picture along a line between two points using its height to form a quadrilateral.
   FUN_15073: computes the four corners of a p2 x p3 box at (*p4, *p5) rotated by angle p1 about its centre (Scale_By_Cosine/Scale_By_Sine).
   FUN_152D2: draws a picture at the given coordinates using its header dimensions.
   FUN_1530B: draws a picture at the given coordinates, clipped to clip_left..clip_bottom.
   FUN_15438: copies nonzero pixels from a picture onto another, clipped to its bounds.
   FUN_155A0: copies zero pixels from a picture onto another, clipped to its bounds.
   FUN_15708: clears picture pixels whose values fall within the supplied inclusive range.
   FUN_1576E: clears picture pixels outside a clipped rectangle, or clears the entire picture if it lies outside.
   FUN_15896: clears picture pixels inside a clipped rectangle, or clears the entire picture if it lies outside.
   Recolor_Bitmap_By_Brightness: recolours a bitmap by brightness into all num_steps colours of a table (Recolor_Bitmap_Brightness_Steps).
   Recolor_Bitmap_Brightness_Range: as Recolor_Bitmap_By_Brightness, but only the brightness steps first_step to last_step, clamped to the table.
   Recolor_Bitmap_Brightness_Steps: divides the brightness of the colours a bitmap uses (Get_Bitmap_Color_Brightness) into num_steps steps
     and recolours (Replace_Bitmap_Color) those in steps first_step to last_step with the table's colour for their step.
   Scale_Bitmap: scales a bitmap in place to percentages of its width and height, or blanks it if too small.
   FUN_15BC0: stores a name and parameter, initializes data, and updates picture header words.
   FUN_15C35: advances emm_animation_seg's frame (wrapping to its loop frame), reads the frame's start and end offsets from EMM handle vga_file_handle, loads that chunk of emm_animation_lbx_name entry emm_animation_entry into page 1 (error 16 if over 64K) and draws it with Draw_EMM_Animation_Frame.
   FUN_15DA3: loads entry emm_animation_entry of LBX file emm_animation_lbx_name, skipping skip bytes and at most max_size, into
   EMM handle vga_file_handle in 16K pages from first_page, reporting errors through FUN_0919A.
   Get_EMM_Animation_Frame: returns the next frame of the EMS animation (emm_animation_seg's word 4).
   Set_EMM_Animation_Frame: sets the next frame of the EMS animation (emm_animation_seg's word 4).
   Get_Picture_Full_Frames_Flag: returns a picture's byte 10h, nonzero if each frame is drawn whole, from its header or from EMS.
   Set_Bitmap_Remap_Flag: sets a bitmap's remap flag (byte 8), so that colours E8h and up draw as remaps.
   Outline_Bitmap: outlines a bitmap in a colour: each transparent (0) pixel next to a solid one along its column, then along its row.
   Outline_Bitmap_Skip_Remaps: as Outline_Bitmap, but pixels above DFh (repeat codes and remap colours) count as transparent too.
   Replace_Bitmap_Color_Scattered: replaces every pixel of one colour in a bitmap with a colour from an 8-byte table, stepping through the table in a triangular-number pattern.
   Draw_Rectangle_To_Bitmap: draws the outline of a rectangle into a bitmap, skipping pixels outside it (columns indexed by the rectangle's height, not the bitmap's).
   Get_Bitmap_Solid_Bounds: finds the smallest rectangle holding a bitmap's solid (nonzero) pixels.

   Pictures and bitmaps. Both are held at the start of a paragraph and named by their segment.
   A bitmap (S16F90.ASM) is a 16-byte header (word 0 width, word 2 height, byte 8 nonzero if
   colours E8h and up are remaps) and then its pixels column by column from offset 10h, each
   column height bytes from the top: so segment + 1 addresses the first pixel at offset 0.
   Colour 0 is transparent. A picture (S12A60.ASM) has the same words 0 and 2, then word 4 the
   frame to draw next, word 6 the number of frames, word 8 the frame to loop back to, byte 0Ah
   its EMS handle (0 if it is in conventional memory), byte 0Bh and word 0Ch where its data
   starts in EMS, word 0Eh nonzero if it carries a palette, byte 10h 0 if each frame only draws
   its changes over the one before, byte 11h nonzero if its frames use remap colours, and from
   12h a dword per frame: the frame's offset from the picture's start, its columns starting one
   byte after it.

   Of these routines only FUN_13BBB works the hardware itself: it calls the EMS driver to map a
   picture's page into the EMS page frame (segment emm_page_frame). FUN_15C35 and FUN_15DA3 reach DOS and
   EMS through other routines' calls. The rest are the game's own logic on pictures in memory;
   their inline assembly works on bitmaps in conventional memory, with no port or interrupt.

   The routines are far and take their arguments in C order on the stack: after push bp;
   mov bp, sp the first is at [bp+6], the next at [bp+8] and so on (a long takes two words).
   Each returns its value, if any, in AX and may change AX, BX, CX, DX, ES and the flags, as
   Borland's convention allows; it keeps SI, DI, DS and BP (Borland saves SI and DI where the
   routine or its inline assembly uses them).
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
 * FUN_15073 turns the corners, FUN_13E7D draws the quadrilateral. Returns nothing. Changes AX,
 * BX, CX, DX, ES (C convention).
 */
void far FUN_13DFC(int p1, int p2, int p3, int p4)
{
    int a, b, c, d, e, f, width;
    register int picture, height;
    picture = p4;
    width = Far_Peek_Word(picture, 0);
    height = Far_Peek_Word(picture, 2);
    FUN_15073(p3, width, height, &p1, &p2, &a, &b, &c, &d, &e, &f);
    FUN_13E7D(p1, p2, a, b, c, d, e, f, picture, height, width);
}

/*
 * FUN_13E7D: game logic. Draws bitmap p9 ([bp+16h]), of height p10 ([bp+18h]) and
 * width p11 ([bp+1Ah]), mapped onto the quadrilateral with corners (p1, p2), (p3, p4), (p5, p6),
 * (p7, p8) ([bp+6] to [bp+14h]; corner 1 takes the bitmap's top left, then clockwise): sorts the
 * corners by x and draws up to three vertical strips between them in 8.8 fixed-point steps,
 * clipped to columns clip_left to clip_right, with Draw_Quad_Strip, or Draw_Quad_Remap_Strip if the bitmap has the remap
 * flag (byte 8). Returns 0 if the quadrilateral lies wholly outside the window clip_left, clip_top to
 * clip_right, clip_bottom; otherwise AX is left from the last strip. Changes AX, BX, CX, DX, ES (C
 * convention).
 */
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
    mono = Far_Peek_Byte(p9, 8);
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
                Swap_Ints(&x[j], &x[j + 1]);
                Swap_Ints(&y[j], &y[j + 1]);
                Swap_Ints(&k[j], &k[j + 1]);
            }
        }
    }
    if (x[0] > clip_right || x[3] < clip_left || ymin > clip_bottom || ymax < clip_top) return 0;
    if (x[0] == x[1]) {
        if (y[0] > y[1]) {
            Swap_Ints(&x[0], &x[1]);
            Swap_Ints(&y[0], &y[1]);
            Swap_Ints(&k[0], &k[1]);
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
        if (x[2] >= clip_left && x[0] <= clip_right) {
            skip = clip_left - x[0] - 1;
            if (clip_right < x[2]) width = clip_right - x[0] + 1;
            if (mono == 0)
                Draw_Quad_Strip(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, sb,
                          u, sa, v0, v, sb, w, sa, skip, clip_left * 80, (clip_right + 1) * 80);
            else
                Draw_Quad_Remap_Strip(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, sb,
                          u, sa, v0, v, sb, w, sa, skip, clip_left * 80, (clip_right + 1) * 80);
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
        if (x[1] >= clip_left && x[0] <= clip_right) {
            skip = clip_left - x[0] - 1;
            if (clip_right < x[1]) width = clip_right - x[0] + 1;
            if (mono == 0)
                Draw_Quad_Strip(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, clip_left * 80, (clip_right + 1) * 80);
            else
                Draw_Quad_Remap_Strip(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, clip_left * 80, (clip_right + 1) * 80);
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
        if (x[2] >= clip_left && x[1] <= clip_right) {
            skip = clip_left - x[1] - 1;
            if (clip_right < x[2]) width = clip_right - x[1] + 1;
            if (mono == 0)
                Draw_Quad_Strip(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, clip_left * 80, (clip_right + 1) * 80);
            else
                Draw_Quad_Remap_Strip(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, clip_left * 80, (clip_right + 1) * 80);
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
        if (x[3] >= clip_left && x[2] <= clip_right) {
            skip = clip_left - x[2] - 1;
            if (clip_right < x[3]) width = clip_right - x[2] + 1;
            if (mono == 0)
                Draw_Quad_Strip(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, clip_left * 80, (clip_right + 1) * 80);
            else
                Draw_Quad_Remap_Strip(col, row, width, h1, dstep, dstepi, dfrac, drow, src, p9 + 1, u0, t, ub,
                          u, ua, v0, v, va, w, wb, skip, clip_left * 80, (clip_right + 1) * 80);
        }
    }
}

/*
 * FUN_14F38: game logic. Draws bitmap p5 ([bp+0Eh]) stretched along the line from (p1, p2)
 * ([bp+6], kept in SI; [bp+8]) to (p3, p4) ([bp+0Ah], [bp+0Ch]), its height across the line and
 * centred on it, through FUN_13E7D. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_14F38(register int p1, int p2, int p3, int p4, int p5)
{
    int a, b, c, d, dy, dx, width, angle, flag, turn, ox, oy;
    register int height;
    width = Far_Peek_Word(p5, 0);
    height = Far_Peek_Word(p5, 2);
    flag = Far_Peek_Word(p5, 8);
    dx = p3 - p1;
    dy = p4 - p2;
    angle = Vector_Angle(dx, dy);
    turn = 90 - angle;
    if (turn < 0) turn += 360;
    ox = Scale_By_Cosine(turn, height) / 2;
    oy = Scale_By_Sine(turn, height) / 2;
    p1 += ox;
    p2 -= oy;
    p3 += ox;
    p4 -= oy;
    a = p3 - Scale_By_Sine(angle, height * 12) / 10;
    b = p4 + Scale_By_Cosine(angle, height);
    c = p1 - Scale_By_Sine(angle, height * 12) / 10;
    d = p2 + Scale_By_Cosine(angle, height);
    FUN_13E7D(p1, p2, p3, p4, a, b, c, d, p5, height, width);
}

/*
 * FUN_15073: game logic. Turns the four corners of a p2 ([bp+8]) by p3 ([bp+0Ah]) box with its
 * top left at (*p4, *p5) by angle p1 ([bp+6]) about the box's centre (Scale_By_Cosine and Scale_By_Sine,
 * with x scaled by 12/10 and y by 22/25 for the screen's aspect). The near pointers p4 to p11
 * ([bp+0Ch] to [bp+1Ah]) receive the corners: top left, top right, bottom right, bottom left, x
 * then y. Returns nothing. Changes AX, BX, CX, DX, ES (C convention).
 */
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
    *p4 = cx + Scale_By_Cosine(p1, *p4 - cx) - Scale_By_Sine(p1, (*p5 - cy) * 12) / 10;
    *p5 = cy + Scale_By_Cosine(p1, *p5 - cy) + Scale_By_Sine(p1, (t - cx) * 22) / 25;
    t = *p6;
    *p6 = cx + Scale_By_Cosine(p1, *p6 - cx) - Scale_By_Sine(p1, (*p7 - cy) * 12) / 10;
    *p7 = cy + Scale_By_Cosine(p1, *p7 - cy) + Scale_By_Sine(p1, (t - cx) * 22) / 25;
    t = *p8;
    *p8 = cx + Scale_By_Cosine(p1, *p8 - cx) - Scale_By_Sine(p1, (*p9 - cy) * 12) / 10;
    *p9 = cy + Scale_By_Cosine(p1, *p9 - cy) + Scale_By_Sine(p1, (t - cx) * 22) / 25;
    t = *p10;
    *p10 = cx + Scale_By_Cosine(p1, *p10 - cx) - Scale_By_Sine(p1, (*p11 - cy) * 12) / 10;
    *p11 = cy + Scale_By_Cosine(p1, *p11 - cy) + Scale_By_Sine(p1, (t - cx) * 22) / 25;
}

/*
 * FUN_152D2: game logic. Draws bitmap p3 ([bp+0Ah], kept in SI) whole, unclipped, at screen
 * column p1 ([bp+6]), row p2 ([bp+8]) of the page at draw_page_seg (Draw_Bitmap_Part). Returns nothing.
 * Changes AX, BX, CX, DX, ES (C convention).
 */
void far FUN_152D2(int p1, int p2, register int p3)
{
    Draw_Bitmap_Part(p1, p2, 16, p3, Far_Peek_Word(p3, 0), Far_Peek_Word(p3, 2), 0);
}

/*
 * FUN_1530B: game logic. Draws bitmap p3 ([bp+0Ah]) at screen column p1 ([bp+6], kept in SI),
 * row p2 ([bp+8], kept in DI) of the page at draw_page_seg, clipped to the window clip_left, clip_top to
 * clip_right, clip_bottom (Draw_Bitmap_Part). Returns 0 if it lies wholly outside the window; otherwise AX is
 * left from Draw_Bitmap_Part. Changes AX, BX, CX, DX, ES (C convention).
 */
int far FUN_1530B(register int p1, register int p2, int p3)
{
    int x2, y2, skip, width, height, skipx, skipy, x, y, h, w, start;
    if (p1 > clip_right) return 0;
    if (p2 > clip_bottom) return 0;
    width = Far_Peek_Word(p3, 0);
    height = Far_Peek_Word(p3, 2);
    x2 = p1 + width - 1;
    if (x2 < clip_left) return 0;
    y2 = p2 + height - 1;
    if (y2 < clip_top) return 0;
    if (p1 >= clip_left) { skipx = 0; x = p1; }
    else { skipx = clip_left - p1; x = clip_left; }
    if (p2 >= clip_top) { skipy = 0; y = p2; }
    else { skipy = clip_top - p2; y = clip_top; }
    w = (x2 < clip_right ? x2 : clip_right) - x + 1;
    if (w > width) w = width;
    h = (y2 < clip_bottom ? y2 : clip_bottom) - y + 1;
    if (h > height) h = height;
    start = skipx * height + skipy + 16;
    skip = height - h;
    Draw_Bitmap_Part(x, y, start, p3, w, h, skip);
}

/*
 * FUN_15438: game logic. Copies the solid (nonzero) pixels of bitmap p4 ([bp+0Ch]) onto bitmap
 * p3 ([bp+0Ah]) with p4's top left at column p1 ([bp+6]), row p2 ([bp+8]) of p3, clipped to p3
 * (Copy_Bitmap_Part). Returns 0 if they do not overlap; otherwise AX is left from Copy_Bitmap_Part. Changes
 * AX, BX, CX, DX, ES (C convention).
 */
int far FUN_15438(int p1, int p2, int p3, int p4)
{
    int x2, y2, srcskip, dstskip, width, sx, sy, dx, dy, w, srcoff, dstoff;
    register int height, h;
    width = Far_Peek_Word(p3, 0);
    height = Far_Peek_Word(p3, 2);
    if (width - 1 < p1) return 0;
    if (height - 1 < p2) return 0;
    x2 = p1 + Far_Peek_Word(p4, 0) - 1;
    if (x2 < 0) return 0;
    y2 = p2 + Far_Peek_Word(p4, 2) - 1;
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
    srcoff = Far_Peek_Word(p4, 2) * sx + sy + 16;
    srcskip = Far_Peek_Word(p4, 2) - h;
    Copy_Bitmap_Part(dstoff, p3, srcoff, p4, dstskip, srcskip, w, h);
}

/*
 * FUN_155A0: game logic. Masks bitmap p3 ([bp+0Ah]) by bitmap p4 ([bp+0Ch]) placed at column p1
 * ([bp+6]), row p2 ([bp+8]) of p3, clipped as FUN_15438 clips: Mask_Bitmap_Columns sets to 0 each pixel of
 * p3 under a transparent (0) pixel of p4. Returns 0 if they do not overlap; otherwise AX is
 * left from Mask_Bitmap_Columns. Changes AX, BX, CX, DX, ES (C convention).
 */
int far FUN_155A0(int p1, int p2, int p3, int p4)
{
    int x2, y2, srcskip, dstskip, width, sx, sy, dx, dy, w, srcoff, dstoff;
    register int height, h;
    width = Far_Peek_Word(p3, 0);
    height = Far_Peek_Word(p3, 2);
    if (width - 1 < p1) return 0;
    if (height - 1 < p2) return 0;
    x2 = p1 + Far_Peek_Word(p4, 0) - 1;
    if (x2 < 0) return 0;
    y2 = p2 + Far_Peek_Word(p4, 2) - 1;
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
    srcoff = Far_Peek_Word(p4, 2) * sx + sy + 16;
    srcskip = Far_Peek_Word(p4, 2) - h;
    Mask_Bitmap_Columns(dstoff, p3, srcoff, p4, dstskip, srcskip, w, h);
}

/*
 * FUN_15708: game logic. Makes transparent (0) every pixel of bitmap p1 ([bp+6]) whose colour
 * lies in p2 ([bp+8]) to p3 ([bp+0Ah]) inclusive. Returns nothing. Changes AX, BX, CX, DX (C
 * convention); the assembly saves DS, ES, SI and DI.
 */
void far FUN_15708(int p1, int p2, int p3)
{
    int count, width, height;
    width = Far_Peek_Word(p1, 0);
    height = Far_Peek_Word(p1, 2);
    count = width * height;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push es
    asm push si
    asm push di
    /* DS:SI and ES:DI = the first pixel, p1:10h; CX = count pixels, BL = the lowest colour,
       DL = the highest. */
    asm mov si, 16
    asm mov di, 16
    asm mov cx, count
    asm mov bx, p2
    asm mov dx, p3
    asm mov ax, p1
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
 * FUN_1576E: game logic. Clears (to 0) every pixel of bitmap p5 ([bp+0Eh]) outside the
 * rectangle from column p1 ([bp+6]), row p2 ([bp+8]) to column p3 ([bp+0Ah], kept in SI), row
 * p4 ([bp+0Ch]) inclusive, clipped to the bitmap, with Far_Zero_Bytes; the last clear starts at
 * column p3 itself, so that column is cleared too. Clears the whole bitmap and returns 0 if
 * the rectangle lies outside it; otherwise AX is left from Far_Zero_Bytes. Changes AX, BX, CX, DX,
 * ES (C convention).
 */
int far FUN_1576E(int p1, int p2, register int p3, int p4, int p5)
{
    int width, x, remaining;
    register int height;
    width = Far_Peek_Word(p5, 0);
    height = Far_Peek_Word(p5, 2);
    if (p1 >= width || p2 >= height || p3 < 0 || p4 < 0) {
        Far_Zero_Bytes(16, p5, height * width);
        return 0;
    }
    if (p1 < 0) p1 = 0;
    if (p2 < 0) p2 = 0;
    if (p3 > width - 1) p3 = width - 1;
    if (p4 > height - 1) p4 = height - 1;
    if (p1 > 0) Far_Zero_Bytes(16, p5, p1 * height);
    remaining = height - 1 - p4;
    for (x = p1; x <= p3; x++) {
        if (p2) Far_Zero_Bytes(x * height + 16, p5, p2);
        if (remaining) Far_Zero_Bytes(x * height + p4 + 16, p5, remaining);
    }
    if (width - 1 > p3) Far_Zero_Bytes(p3 * height + 16, p5, (width - p3) * height);
}

/*
 * FUN_15896: game logic. Clears (to 0) the pixels of bitmap p5 ([bp+0Eh]) inside the rectangle
 * from column p1 ([bp+6]), row p2 ([bp+8]) to column p3 ([bp+0Ah]), row p4 ([bp+0Ch])
 * inclusive, clipped to the bitmap. Clears the whole bitmap and returns 0 if the rectangle lies
 * outside it; otherwise returns nothing useful. Changes AX, BX, CX, DX (C convention); the
 * assembly saves DI and ES, and Borland saves SI, which it uses.
 */
int far FUN_15896(int p1, int p2, int p3, int p4, int p5)
{
    int width, height, skip, start, columns, rows;
    width = Far_Peek_Word(p5, 0);
    height = Far_Peek_Word(p5, 2);
    if (p1 >= width || p2 >= height || p3 < 0 || p4 < 0) {
        Far_Zero_Bytes(16, p5, height * width);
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
    /* DX = rows, BX = columns, SI = skip, the bytes between two columns' parts; ES:DI = the
       rectangle's first pixel, start bytes into the pixels at segment p5 + 1; AL = 0. */
    asm mov dx, rows
    asm mov bx, columns
    asm mov si, skip
    asm mov di, start
    asm mov ax, p5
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


/*
 * Pictures and bitmaps. Both are held at the start of a paragraph and named by their segment.
 * A bitmap (BITMAP.ASM) is a 16-byte header (word 0 width, word 2 height, byte 8 nonzero if
 * colours E8h and up are remaps) and then its pixels column by column from offset 10h, each
 * column height bytes from the top: so segment + 1 addresses the first pixel at offset 0.
 * Colour 0 is transparent. A picture (FRAME.ASM) has the same words 0 and 2, then word 4 the
 * frame to draw next, word 6 the number of frames, word 8 the frame to loop back to, byte 0Ah
 * its EMS handle (0 if it is in conventional memory), byte 0Bh and word 0Ch where its data
 * starts in EMS, word 0Eh nonzero if it carries a palette, byte 10h 0 if each frame only draws
 * its changes over the one before, byte 11h nonzero if its frames use remap colours, and from
 * 12h a dword per frame: the frame's offset from the picture's start, its columns starting one
 * byte after it.
 *
 * Of these routines only Draw_Picture_To_Bitmap works the hardware itself: it calls the EMS driver to map a
 * picture's page into the EMS page frame (segment emm_page_frame). Draw_EMM_Animation and
 * Load_EMM_Animation_Data reach DOS and EMS through other routines' calls. The rest are the game's own
 * logic on pictures in memory; their inline assembly works on bitmaps in conventional memory, with no port
 * or interrupt.
 *
 * The routines are far and take their arguments in C order on the stack: after push bp;
 * mov bp, sp the first is at [bp+6], the next at [bp+8] and so on (a long takes two words).
 * Each returns its value, if any, in AX and may change AX, BX, CX, DX, ES and the flags, as
 * Borland's convention allows; it keeps SI, DI, DS and BP (Borland saves SI and DI where the
 * routine or its inline assembly uses them).
 */
#include "GLOBALS.H"

#include "HARDWARE.H"

char emm_animation_lbx_name[16];
int emm_animation_entry;

/*
 * Copy_Bitmap: copies bitmap source, its header and all its pixels, over bitmap dest.
 */
void far Copy_Bitmap(unsigned dest, unsigned source)
{
    int size;
    size = Far_Peek_Word(source, BMP_WIDTH) * Far_Peek_Word(source, BMP_HEIGHT) + 16;
    Far_Copy(0, dest, 0, source, size);
}

/*
 * Create_Blank_Bitmap: makes the space at segment bitmap a blank bitmap of width by height, all colour 0
 * (header words 4, 6 and 8 DE0Ah, 0, 0, so no remap flag).
 */
void far Create_Blank_Bitmap(int width, int height, unsigned bitmap)
{
    int count;
    Far_Poke_Word(bitmap, BMP_WIDTH, width);
    Far_Poke_Word(bitmap, BMP_HEIGHT, height);
    Far_Poke_Word(bitmap, BMP_MARK, BMP_MARK_VALUE);
    Far_Poke_Word(bitmap, BMP_FRAME, 0);
    Far_Poke_Word(bitmap, BMP_REMAP_FLAG, 0);
    count = width * height;
    /* Assembly: a string move, with ES saved around a far access (ASSEMBLY.md). */
    asm push es
    asm push di
    /* Clear the count pixels from bitmap:10h, after the header, to colour 0. */
    asm mov ax, bitmap
    asm mov es, ax
    asm mov di, 16
    asm mov al, 0
    asm mov cx, count
    asm rep stosb
    asm pop di
    asm pop es
}

/*
 * Shear_Bitmap_Columns: moves each column of bitmap from x1 to x2 down by an offset stepped evenly from y1
 * at x1 to y2 at x2 (up where it is negative), filling what it uncovers with colour 0.
 */
void far Shear_Bitmap_Columns(int x1, int y1, int x2, int y2, unsigned bitmap)
{
    int width;
    int height;
    int x;
    long step;
    long offset_1000;  /* the column's offset, in thousandths of a pixel */
    int offset;
    int kept;          /* pixels of the column that stay in it */
    char far *pixels;
    register int i;
    int column;

    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    if (x1 < 0) x1 = 0;
    /* LATENT BUG: a shear reaching the bitmap's right edge would also shift the memory just past
       its last column. x2 is held to width, one past the last column, and the loop runs to x2
       inclusive, so it shifts the height bytes after the bitmap's pixels; the spell book's turning
       leaf, narrowed to 55%, does, but those bytes are the unused rest of the leaf's own block. */
    if (x2 > width) x2 = width;
    if (x1 > x2) {
        Swap_Ints(&x1, &x2);
        Swap_Ints(&y1, &y2);
    }
    offset_1000 = (long)y1 * 1000;
    if (x2 == x1) {
        step = 0;
    } else {
        step = (long)(y2 - y1) * 1000 / (x2 - x1);
    }
    pixels = Segment_To_Far_Pointer(bitmap + 1);
    column = height * x1;
    for (x = x1; x <= x2; x++) {
        offset = offset_1000 / 1000;
        /* LATENT BUG: a column moved by exactly the bitmap's height would be left as it was, not
           cleared. kept is then 0, which neither the kept > 0 nor the kept < 0 branch takes; the
           spell book's turning leaf and the Spell of Mastery loss shear by less. */
        if (offset != 0) {
            if (offset < 0) {
                kept = height + offset;
                if (kept > 0) {
                    for (i = column; i < column + kept; i++) pixels[i] = pixels[i - offset];
                    for (i = kept; i < height; i++) pixels[i + column] = 0;
                } else if (kept < 0) {
                    for (i = column; i < column + height; i++) pixels[i] = 0;
                }
            } else {
                kept = height - offset;
                if (kept > 0) {
                    for (i = column + height - 1; i >= column + offset; i--) pixels[i] = pixels[i - offset];
                    for (i = 0; i < offset; i++) pixels[i + column] = 0;
                } else if (kept < 0) {
                    for (i = column; i < column + height; i++) pixels[i] = 0;
                }
            }
        }
        offset_1000 += step;
        column += height;
    }
}

/*
 * Shift_Bitmap_Columns: moves each column x of bitmap down by offsets[x] pixels (up where it is
 * negative), filling what it uncovers with colour 0.
 */
void far Shift_Bitmap_Columns(signed char *offsets, unsigned bitmap)
{
    int width;
    int height;
    int x;
    int offset;
    int kept;          /* pixels of the column that stay in it */
    char far *pixels;
    register int i;
    int column;

    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    pixels = Segment_To_Far_Pointer(bitmap + 1);
    column = 0;
    for (x = 0; x < width; x++) {
        offset = offsets[x];
        /* LATENT BUG: a column moved by exactly the bitmap's height would be left as it was, not
           cleared. kept is then 0, which neither the kept > 0 nor the kept < 0 branch takes; the
           warped node, the only user, moves columns by 1 at most. */
        if (offset != 0) {
            if (offset < 0) {
                kept = height + offset;
                if (kept > 0) {
                    for (i = column; i < column + kept; i++) pixels[i] = pixels[i - offset];
                    for (i = kept; i < height; i++) pixels[i + column] = 0;
                } else if (kept < 0) {
                    for (i = column; i < column + height; i++) pixels[i] = 0;
                }
            } else {
                kept = height - offset;
                if (kept > 0) {
                    for (i = column + height - 1; i >= column + offset; i--) pixels[i] = pixels[i - offset];
                    for (i = 0; i < offset; i++) pixels[i + column] = 0;
                } else if (kept < 0) {
                    for (i = column; i < column + height; i++) pixels[i] = 0;
                }
            }
        }
        column += height;
    }
}

/*
 * Shift_Bitmap_Rows: moves each row y of bitmap right by offsets[y] pixels (left where it is
 * negative), filling what it uncovers with colour 0.
 */
void far Shift_Bitmap_Rows(signed char *offsets, unsigned bitmap)
{
    int width, y, offset, unused, zero, kept, offset_bytes;
    char far *pixels;
    int size;
    int i, height;

    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    pixels = Segment_To_Far_Pointer(bitmap + 1);
    zero = 0;  /* added to an index below */
    size = width * height;
    for (y = 0; y < height; y++) {
        offset = offsets[y];
        offset_bytes = offset * height;  /* columns are height bytes apart */
        if (offset != 0) {
            if (offset < 0) {
                kept = width + offset;
                if (kept > 0) {
                    for (i = y; i < size; i += height) pixels[i] = pixels[i - offset_bytes];
                    for (i = y + height * kept; i < size; i += height) pixels[i + zero] = 0;
                } else if (kept < 0) {
                    for (i = y; i < size; i += height) pixels[i] = 0;
                }
            } else {
                /* LATENT BUG: a row moved right by more than the height but less than the width would
                   be cleared instead of moved, by exactly the height left as it was, and by the
                   width or more but less than the height would have zeros written past the bitmap's
                   end; a row moved left by exactly the width would be left as it was too. kept takes
                   height here, not width, and a kept of 0, here or above, takes neither branch; the
                   warped node, the only user, moves rows by 1 at most. Fixed in CP 1.60. */
                /* Slips with no effect: the read below uses i before it is set, and the copy reads before
                   the first column, which the loop after it clears. */
                kept = height - offset;
                if (kept > 0) {
                    unused = pixels[i];
                    for (i = size - height + y; i >= 0; i -= height) pixels[i] = pixels[i - offset_bytes];
                    for (i = y; i < offset_bytes; i += height) pixels[i] = 0;
                } else if (kept < 0) {
                    for (i = y; i < size; i += height) pixels[i] = 0;
                }
            }
        }
    }
}

/*
 * Create_Filled_Bitmap: as Create_Blank_Bitmap, makes the space at segment bitmap a bitmap of width by height, but
 * fills its pixels with color instead of 0.
 */
void far Create_Filled_Bitmap(int width, int height, unsigned bitmap, int color)
{
    int count;
    Far_Poke_Word(bitmap, BMP_WIDTH, width);
    Far_Poke_Word(bitmap, BMP_HEIGHT, height);
    Far_Poke_Word(bitmap, BMP_MARK, BMP_MARK_VALUE);
    Far_Poke_Word(bitmap, BMP_FRAME, 0);
    Far_Poke_Word(bitmap, BMP_REMAP_FLAG, 0);
    count = width * height;
    /* Assembly: a string move, with ES saved around a far access (ASSEMBLY.md). */
    asm push es
    asm push di
    /* Fill the count pixels from bitmap:10h, after the header, with color (AL). */
    asm mov ax, bitmap
    asm mov es, ax
    asm mov di, 16
    asm mov ax, color
    asm mov cx, count
    asm rep stosb
    asm pop di
    asm pop es
}

/*
 * Unused_Add_Bitmap_Rect_Color: adds amount to the colour of each pixel of bitmap in the rectangle from (left, top)
 * to (right, bottom) inclusive, wrapping at 256. The bitmap's height must be below 256.
 */
void far Unused_Add_Bitmap_Rect_Color(int left, int top, int right, int bottom, unsigned bitmap, int amount)
{
    int height, unused_width, start, rows, columns, skip, unused_value;
    unused_width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    rows = bottom - top + 1;
    /* start: one column's skip before the rectangle's first pixel, left * height + top + 10h. */
    start = left * height + 16 - height + rows + top;
    skip = height - rows;
    columns = right - left + 1;
    unused_value = amount;  /* unused: the assembly reads amount itself */
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push es
    asm push di
    /* SI = DI = start; BL = the value to add, BH = skip, the bytes between two columns' parts,
       CX = columns, DL = rows. Read the locals before DS leaves DGROUP; ES = DS = bitmap. */
    asm mov si, start
    asm mov di, start
    asm mov bx, amount
    asm mov ax, skip
    asm mov bh, al
    asm mov cx, columns
    asm mov dx, rows
    asm mov ax, bitmap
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
 * Unused_Replace_Bitmap_Rect_Color: recolours to new_color each pixel of old_color of bitmap in the rectangle from
 * (left, top) to (right, bottom) inclusive. The bitmap's height must be below 256.
 */
void far Unused_Replace_Bitmap_Rect_Color(int left, int top, int right, int bottom, unsigned bitmap, int old_color,
                   int new_color)
{
    int height, unused_width, start, rows, columns, skip;
    unused_width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    rows = bottom - top + 1;
    /* start: one column's skip before the rectangle's first pixel, left * height + top + 10h. */
    start = left * height + 16 - height + rows + top;
    skip = height - rows;
    columns = right - left + 1;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push es
    asm push di
    /* SI = DI = start; BL = the new colour, BH = skip, CX = columns, DL = rows, AH = the colour
       to replace. Read the locals before DS leaves DGROUP; ES = DS = bitmap. */
    asm mov si, start
    asm mov bx, new_color
    asm mov ax, skip
    asm mov bh, al
    asm mov cx, columns
    asm mov dx, rows
    asm mov ax, old_color
    asm mov ah, al
    asm mov di, bitmap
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
 * Silhouette_Bitmap: recolours every solid (nonzero) pixel of bitmap to color, leaving its silhouette;
 * the callers pass remap colour E9h, which recolours what lies under it, to show an invisible unit's
 * figure as a see-through shape.
 */
void far Silhouette_Bitmap(unsigned bitmap, int color)
{
    int height, width, count;
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    count = width * height;
    /* Assembly: DS switched, ES saved around a far access, and string moves (ASSEMBLY.md). */
    asm push ds
    asm push si
    asm push es
    asm push di
    /* DS:SI and ES:DI = the first pixel, bitmap:10h; CX = count pixels, DL = the colour. */
    asm mov ax, bitmap
    asm mov es, ax
    asm mov di, 16
    asm mov cx, count
    asm mov dx, color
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
 * Load_Picture_Base_Palette: loads picture's own palette, the colours of its frame 0, if it carries one.
 */
void far Load_Picture_Base_Palette(unsigned picture)
{
    struct Picture_Header header;
    Far_Copy(&header, 0, 0, picture, 16);
    if (header.palette_offset != 0)
        Load_Picture_Palette(picture, 0);
}

/*
 * Draw_Picture: draws picture's next frame, unclipped, with its top left corner at screen (x, y)
 * of the draw page, loading its palette first if it carries one, and moves the picture on a frame.
 */
void far Draw_Picture(int x, int y, unsigned picture)
{
    int remap, frame, frame_off, frame_seg;
    struct Picture_Header header;
    Far_Copy(&header, 0, 0, picture, 16);
    frame = header.next_frame;
    header.next_frame++;
    if (header.next_frame >= header.num_frames)
        Far_Poke_Word(picture, PIC_NEXT_FRAME, header.loop_frame);
    else
        Far_Poke_Word(picture, PIC_NEXT_FRAME, header.next_frame);
    if (header.palette_offset != 0)
        Load_Picture_Palette(picture, frame);
    if (header.emm_handle == 0) {
        /* Assembly: ES saved around a far access (ASSEMBLY.md). */
        asm push es
        /* remap = the header's byte 11h, nonzero if the frames use remap colours. */
        asm mov ax, picture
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
           nibble + 1, segment picture + the offset / 16. */
        asm mov bx, ax
        asm and bx, 0x0F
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
        asm add ax, picture
        asm mov frame_seg, ax
        asm pop es
        if (remap == 0)
            Draw_Unclipped_Frame(x, y, header.width, frame_off, frame_seg);
        else
            Draw_Unclipped_Remap_Frame(x, y, header.width, frame_off, frame_seg);
    } else {
        Draw_Unclipped_EMM_Frame(x, y, picture, frame);
    }
}

/*
 * Draw_Clipped_Picture: as Draw_Picture, draws picture's next frame at screen (x, y), but clipped to the
 * window clip_left, clip_top to clip_right, clip_bottom; returns 0, drawing nothing and not
 * moving the frame on, when the picture lies wholly outside it (no value otherwise).
 */
int far Draw_Clipped_Picture(int x, int y, unsigned picture)
{
    int remap, frame, right, bottom, width, height, skip_columns, skip_rows, frame_off, frame_seg;
    struct Picture_Header header;
    register int left, top;  /* the drawn part's top left corner on screen */

    if (x > clip_right) return 0;
    if (y > clip_bottom) return 0;
    Far_Copy(&header, 0, 0, picture, 16);
    right = x + header.width - 1;
    if (right < clip_left) return 0;
    bottom = y + header.height - 1;
    if (bottom < clip_top) return 0;
    if (x >= clip_left) {
        skip_columns = 0;
        left = x;
    } else {
        skip_columns = clip_left - x;
        left = clip_left;
    }
    if (y >= clip_top) {
        skip_rows = 0;
        top = y;
    } else {
        skip_rows = clip_top - y;
        top = clip_top;
    }
    width = (right < clip_right ? right : clip_right) - left + 1;
    height = (bottom < clip_bottom ? bottom : clip_bottom) - top + 1;
    frame = header.next_frame;
    header.next_frame++;
    if (header.next_frame >= header.num_frames)
        Far_Poke_Word(picture, PIC_NEXT_FRAME, header.loop_frame);
    else
        Far_Poke_Word(picture, PIC_NEXT_FRAME, header.next_frame);
    if (header.palette_offset != 0)
        Load_Picture_Palette(picture, frame);
    if (header.emm_handle == 0) {
        /* Assembly: ES saved around a far access (ASSEMBLY.md). */
        asm push es
        /* remap = the header's byte 11h, nonzero if the frames use remap colours. */
        asm mov ax, picture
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
           nibble + 1, segment picture + the offset / 16. */
        asm mov bx, ax
        asm and bx, 0x0F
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
        asm add ax, picture
        asm mov frame_seg, ax
        asm pop es
        if (remap == 0)
            Draw_Clipped_Frame(left, top, width, height, skip_columns, skip_rows, frame_off, frame_seg);
        else
            Draw_Clipped_Remap_Frame(left, top, width, height, skip_columns, skip_rows, frame_off, frame_seg);
    } else {
        Draw_Clipped_EMM_Frame(left, top, width, height, skip_columns, skip_rows, picture, frame);
    }
}

/*
 * Draw_Picture_To_Bitmap: draws picture's next frame into bitmap instead of onto the screen, decoding the
 * frames before it too when each only draws its changes, and moves the picture on a frame.
 * For a picture in EMS it maps the page holding byte 10h into physical page 0 and leaves it mapped.
 */
void far Draw_Picture_To_Bitmap(unsigned picture, unsigned bitmap)
{
    int remap, i, full_frames, last, pos, page, handle, frame_off, frame_seg;
    struct Picture_Header header;
    int frame, first;
    Far_Copy(&header, 0, 0, picture, 16);
    frame = header.next_frame;
    header.next_frame++;
    if (header.next_frame >= header.num_frames) Far_Poke_Word(picture, PIC_NEXT_FRAME, header.loop_frame);
    else Far_Poke_Word(picture, PIC_NEXT_FRAME, header.next_frame);
    if (header.palette_offset != 0) Load_Picture_Palette(picture, frame);
    Prepare_Frame_Bitmap(picture, bitmap, frame);
    if (header.emm_handle == 0) {
        full_frames = Far_Peek_Byte(picture, PIC_FULL_FRAMES);
        if (full_frames == 0) first = 0; else first = frame;
        last = frame;
        for (i = first; i <= last; i++) {
            /* Assembly: ES saved around a far access (ASSEMBLY.md). */
            asm push es
            /* remap = the header's byte 11h (read, but Decode_Frame_To_Bitmap does not take it). */
            asm mov ax, picture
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
               nibble + 1, segment picture + the offset / 16. */
            asm mov bx, ax
            asm and bx, 0x0F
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
            asm add ax, picture
            asm mov frame_seg, ax
            asm pop es
            Decode_Frame_To_Bitmap(frame_off, frame_seg, bitmap);
        }
    } else {
        /* Byte 10h of the picture's data in EMS: 10h past where the data starts (byte 0Bh,
           the logical page; word 0Ch, the offset in it), in the next 16K page if past its end.
           The EMS call's status goes unchecked. */
        pos = header.emm_offset + 16;
        page = header.emm_page;
        handle = header.emm_handle;
        if (pos >= EMM_PAGE_SIZE) { pos -= EMM_PAGE_SIZE; page++; }
        /* Assembly: DS switched (ASSEMBLY.md); EMS interrupt. */
        asm push ds
        /* EMS: map logical page BX (a byte) of handle DX (a byte) into physical page 0. */
        asm mov bx, page
        asm xor bh, bh
        asm mov dx, handle
        asm xor dh, dh
        asm mov ax, EMS_MAP_PAGE * 256 + 0
        asm int INT_EMS
        /* full_frames = the byte at pos in physical page 0, read with DS at the page frame (its
           segment read from DGROUP before DS changes). */
        asm mov bx, pos
        asm mov ax, emm_page_frame
        asm mov ds, ax
        asm mov al, [bx]
        asm xor ah, ah
        asm mov full_frames, ax
        asm pop ds
        if (full_frames == 0) first = 0; else first = frame;
        last = frame;
        for (i = first; i <= last; i++) Decode_EMM_Frame_To_Bitmap(picture, i, bitmap);
    }
}

/*
 * Set_Picture_Frame: sets the frame picture draws next (bit 15 of frame ignored); a frame past the last
 * wraps round into the loop from the loop frame to the last.
 */
void far Set_Picture_Frame(unsigned picture, unsigned frame)
{
    unsigned num_frames, loop_frame, loop_length;
    frame = frame & 0x7FFF;
    num_frames = Far_Peek_Word(picture, PIC_NUM_FRAMES);
    loop_frame = Far_Peek_Word(picture, PIC_LOOP_FRAME);
    loop_length = num_frames - loop_frame;
    if (frame >= num_frames)
        frame = loop_frame + (frame - num_frames) % loop_length;
    Far_Poke_Word(picture, PIC_NEXT_FRAME, frame);
}

/*
 * Reset_Picture_Frame: rewinds picture to draw its frame 0 next.
 */
void far Reset_Picture_Frame(unsigned picture)
{
    Far_Poke_Word(picture, PIC_NEXT_FRAME, 0);
}

/*
 * Get_Picture_Frame: returns the frame picture draws next, from 0.
 */
int far Get_Picture_Frame(unsigned picture)
{
    return Far_Peek_Word(picture, PIC_NEXT_FRAME);
}

/*
 * Get_Picture_Frame_Count: returns picture's number of frames.
 */
int far Get_Picture_Frame_Count(unsigned picture)
{
    return Far_Peek_Word(picture, PIC_NUM_FRAMES);
}

/*
 * Get_Bitmap_Width: returns the width of bitmap, or of a picture's frames.
 */
int far Get_Bitmap_Width(unsigned bitmap)
{
    return Far_Peek_Word(bitmap, BMP_WIDTH);
}

/*
 * Get_Bitmap_Height: returns the height of bitmap, or of a picture's frames.
 */
int far Get_Bitmap_Height(unsigned bitmap)
{
    return Far_Peek_Word(bitmap, BMP_HEIGHT);
}

/*
 * Draw_Rotated_Bitmap: draws bitmap turned by angle degrees about its centre, its unturned top left
 * corner at screen (x, y); the defeat scene spins the losing wizard's portrait with it.
 */
void far Draw_Rotated_Bitmap(int x, int y, int angle, unsigned bitmap)
{
    int x2, y2, x3, y3, x4, y4, width;
    register unsigned seg, height;
    seg = bitmap;
    width = Far_Peek_Word(seg, BMP_WIDTH);
    height = Far_Peek_Word(seg, BMP_HEIGHT);
    /* Turned, the top left corner (x, y) and the others, clockwise from it. */
    Rotate_Box_Corners(angle, width, height, &x, &y, &x2, &y2, &x3, &y3, &x4, &y4);
    Draw_Bitmap_Quad(x, y, x2, y2, x3, y3, x4, y4, seg, height, width);
}

/*
 * Draw_Bitmap_Quad: draws bitmap mapped onto the four-sided shape with corners (x1, y1) to (x4, y4),
 * clockwise from the bitmap's top left, in up to three vertical strips (Draw_Quad_Strip, or
 * Draw_Quad_Remap_Strip for a remap bitmap), clipped to columns clip_left to clip_right but not
 * to rows. Draw_Rotated_Bitmap draws the defeat scene's spinning portrait with it. Returns 0 if
 * the shape lies wholly left or right of the window, or has a corner above the screen's top;
 * otherwise nothing.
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
    remap = Far_Peek_Byte(bitmap, BMP_REMAP_FLAG);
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
    /* BUG: the defeat scene's spinning portrait vanishes in the frames that take a corner of it
       above the top of the screen. max_y and min_y start the wrong way round, at 10000 and 0, and
       corner_y is unsigned, so a row above the top compares as past 10000 and leaves max_y
       negative: the test below skips any shape with a corner above the top, and, min_y staying 0,
       never finds one wholly below the window. */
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
            Swap_Ints(corner_x, &corner_x[1]);
            Swap_Ints(corner_y, &corner_y[1]);
            Swap_Ints(corner, &corner[1]);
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
 * Unused_Draw_Bitmap_Along_Line: draws bitmap stretched along the line from (x1, y1) to (x2, y2), its height
 * across the line and centred on it (Draw_Bitmap_Quad), x scaled by 12/10 for the screen's aspect.
 * Nothing calls it.
 */
void far Unused_Draw_Bitmap_Along_Line(int x1, int y1, int x2, int y2, unsigned bitmap)
{
    int x3, y3, x4, y4, dy, dx, width, angle, unused_remap, across, half_x, half_y;
    int height;
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    unused_remap = Far_Peek_Word(bitmap, BMP_REMAP_FLAG);  /* read but never used */
    dx = x2 - x1;
    dy = y2 - y1;
    angle = Vector_Angle(dx, dy);
    across = 90 - angle;
    if (across < 0) across += 360;
    /* LATENT BUG: a bitmap drawn along a steep line would sit off centre across it, by up to a
       tenth of its height. The shift to centre it, half_x, leaves out the 12/10 that x3 and x4
       get below; nothing calls Unused_Draw_Bitmap_Along_Line. */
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
void far Draw_Bitmap(int x, int y, unsigned bitmap)
{
    Draw_Bitmap_Part(x, y, 16, bitmap, Far_Peek_Word(bitmap, BMP_WIDTH), Far_Peek_Word(bitmap, BMP_HEIGHT), 0);
}

/*
 * Draw_Bitmap_Clipped: draws bitmap with its top left at screen column x, row y of the page at
 * draw_page_seg, clipped to the window clip_left, clip_top to clip_right, clip_bottom
 * (Draw_Bitmap_Part). Returns 0 if it lies wholly outside the window; otherwise nothing.
 */
int far Draw_Bitmap_Clipped(int x, int y, unsigned bitmap)
{
    int right, bottom, skip_rows, width, height, first_column, first_row, draw_x, draw_y, rows, columns,
        start;
    if (x > clip_right) return 0;
    if (y > clip_bottom) return 0;
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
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
    width = Far_Peek_Word(dst, BMP_WIDTH);
    height = Far_Peek_Word(dst, BMP_HEIGHT);
    if (width - 1 < x) return 0;
    if (height - 1 < y) return 0;
    right = x + Far_Peek_Word(src, BMP_WIDTH) - 1;
    if (right < 0) return 0;
    bottom = y + Far_Peek_Word(src, BMP_HEIGHT) - 1;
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
    src_off = Far_Peek_Word(src, BMP_HEIGHT) * src_x + src_y + 16;
    src_skip = Far_Peek_Word(src, BMP_HEIGHT) - rows;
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
    width = Far_Peek_Word(dst, BMP_WIDTH);
    height = Far_Peek_Word(dst, BMP_HEIGHT);
    if (width - 1 < x) return 0;
    if (height - 1 < y) return 0;
    right = x + Far_Peek_Word(mask, BMP_WIDTH) - 1;
    if (right < 0) return 0;
    bottom = y + Far_Peek_Word(mask, BMP_HEIGHT) - 1;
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
    mask_off = Far_Peek_Word(mask, BMP_HEIGHT) * mask_x + mask_y + 16;
    mask_skip = Far_Peek_Word(mask, BMP_HEIGHT) - rows;
    Mask_Bitmap_Columns(dst_off, dst, mask_off, mask, dst_skip, mask_skip, columns, rows);
}

/*
 * Clear_Bitmap_Color_Range: makes transparent (0) every pixel of bitmap whose colour lies in first_color to
 * last_color inclusive. The assembly saves DS, ES, SI and DI.
 */
void far Clear_Bitmap_Color_Range(unsigned bitmap, int first_color, int last_color)
{
    int count, width, height;
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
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
 * Unused_Clear_Bitmap_Outside_Rect: clears (to 0) every pixel of bitmap outside the rectangle from (left, top) to
 * (right, bottom) inclusive, clipped to the bitmap. Clears the whole bitmap and returns 0 if
 * the rectangle lies outside it; otherwise nothing. Nothing calls it.
 */
int far Unused_Clear_Bitmap_Outside_Rect(int left, int top, int right, int bottom, unsigned bitmap)
{
    int width, x, rows_below;
    int height;
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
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
        /* LATENT BUG: the rectangle's bottom row would be cleared and the bitmap's last row kept.
           The clear starts at row bottom, not bottom + 1; nothing calls
           Unused_Clear_Bitmap_Outside_Rect. */
        if (rows_below) Far_Zero_Bytes(x * height + bottom + 16, bitmap, rows_below);
    }
    /* LATENT BUG: the rectangle's last column would be cleared too. The clear starts at column
       right, not right + 1; nothing calls Unused_Clear_Bitmap_Outside_Rect. */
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
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    /* LATENT BUG: a rectangle wholly outside the bitmap would clear the whole bitmap instead of
       nothing. The test and clear are those of Unused_Clear_Bitmap_Outside_Rect, where clearing
       everything is right; its users, the spell book's pages and the newly learned spell's entry
       in the spell book, never give one. */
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
 * Unused_Recolor_Bmp_By_Brightness: recolours bitmap by brightness into all num_steps colours of the table colors,
 * darkest to brightest (Recolor_Bitmap_Brightness_Steps with every step). Nothing calls it.
 */
void far Unused_Recolor_Bmp_By_Brightness(unsigned bitmap, unsigned char *colors, int num_steps)
{
    Recolor_Bitmap_Brightness_Steps(bitmap, colors, num_steps, 0, num_steps - 1);
}

/*
 * Unused_Recolor_Bmp_Bright_Range: as Unused_Recolor_Bmp_By_Brightness, but recolours only the colours in
 * brightness steps first_step to last_step, clamped to 0 to num_steps - 1. Nothing calls it.
 */
void far Unused_Recolor_Bmp_Bright_Range(unsigned bitmap, unsigned char *colors, int num_steps,
                   int first_step, int last_step)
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
 * Only Unused_Recolor_Bmp_By_Brightness and Unused_Recolor_Bmp_Bright_Range call it, and nothing
 * calls them.
 */
int far Recolor_Bitmap_Brightness_Steps(unsigned bitmap, unsigned char *colors, int num_steps, int first_step,
                  int last_step)
{
    int color;
    unsigned char darkest, brightest;
    int range;
    int step;
    unsigned char brightness[256];

    if (num_steps == 0) return 0;
    Get_Bitmap_Color_Brightness(bitmap, brightness);
    brightest = 0;
    darkest = 0xFF;
    for (color = 0; color < NUM_COLORS; color++) {
        if (brightness[color] != BRIGHT_UNUSED) {
            if (brightness[color] < darkest) darkest = brightness[color];
            if (brightness[color] > brightest) brightest = brightness[color];
        }
    }
    range = brightest - darkest;
    if (range != 0) {
        for (color = 0; color < NUM_COLORS; color++) {
            if (brightness[color] != BRIGHT_UNUSED) {
                step = (brightness[color] + range / num_steps / 2 - darkest) * (num_steps - 1) / range;
                if (step >= first_step && step <= last_step)
                    brightness[color] = colors[step];
                else
                    brightness[color] = BRIGHT_UNUSED;
            }
        }
    } else {
        for (color = 0; color < NUM_COLORS; color++) {
            if (brightness[color] != BRIGHT_UNUSED) brightness[color] = colors[0];
        }
    }
    /* brightness[] now holds each colour's new colour, FFh to leave it. */
    /* LATENT BUG: pixels given a new colour that the bitmap also uses, and that this loop reaches
       later, would be recoloured again, to that colour's new colour. Replace_Bitmap_Color
       recolours the whole bitmap one colour at a time; nothing calls the routines that call this
       one. */
    for (color = 0; color < NUM_COLORS; color++) {
        if (brightness[color] != BRIGHT_UNUSED) Replace_Bitmap_Color(bitmap, color, brightness[color]);
    }
}

/*
 * Scale_Bitmap: scales bitmap in place to x_percent of its width and y_percent of its height,
 * enlarging (Enlarge_Bitmap) and then shrinking (Shrink_Bitmap) as each needs; blanks it instead
 * (Create_Blank_Bitmap) if either would come to less than one pixel.
 */
void far Scale_Bitmap(unsigned bitmap, int x_percent, int y_percent)
{
    int shrink_x, shrink_y, width, height;
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    if (x_percent <= 0 || y_percent <= 0 || width * x_percent / 100 < 1 || height * y_percent / 100 < 1) {
        Create_Blank_Bitmap(width, height, bitmap);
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
 * Open_EMM_Animation: opens the animation in entry entry of LBX file lbx_name to play from EMS: loads its
 * header and frame table (its first 3FACh bytes) into EMS handle vga_file_handle from page 0, and
 * copies its header to emm_animation_seg, pointed at that EMS data.
 */
void far Open_EMM_Animation(char *lbx_name, int entry)
{
    strcpy(emm_animation_lbx_name, lbx_name);
    emm_animation_entry = entry;
    Load_EMM_Animation_Data(0L, 0x3FACL, 0);
    EMM_Read(0, emm_animation_seg, 0L, 16, vga_file_handle);
    Far_Poke_Word(emm_animation_seg, PIC_EMM_HANDLE, vga_file_handle);  /* its high byte clears PIC_EMM_PAGE */
    Far_Poke_Word(emm_animation_seg, PIC_EMM_OFFSET, 0);
}

/*
 * Draw_EMM_Animation: draws the next frame of the animation Open_EMM_Animation opened at (0, 0), loading its palette
 * first if it carries one, and moves the animation on a frame. Only that frame is read from the LBX
 * file, into EMS page 1, with its frame table entry pointed there while it is drawn.
 */
void far Draw_EMM_Animation(void)
{
    register int frame;
    unsigned next_frame;
    long frame_start;
    long frame_in_page_1;  /* 4000h: the start of EMS page 1 */
    long frame_end;
    long frame_size;

    frame = Far_Peek_Word(emm_animation_seg, PIC_NEXT_FRAME);
    next_frame = frame + 1;
    /* Words 4, 6, 8 and 0Eh of the header: next_frame, num_frames, loop_frame, palette_offset. */
    if (Far_Peek_Word(emm_animation_seg, PIC_NUM_FRAMES) <= next_frame)
        Far_Poke_Word(emm_animation_seg, PIC_NEXT_FRAME, Far_Peek_Word(emm_animation_seg, PIC_LOOP_FRAME));
    else
        Far_Poke_Word(emm_animation_seg, PIC_NEXT_FRAME, next_frame);
    if (Far_Peek_Word(emm_animation_seg, PIC_HAS_PALETTE))
        Load_Picture_Palette(emm_animation_seg, frame);
    /* The frame table, a dword offset per frame, follows the 12h-byte header. */
    EMM_Read(&frame_start, 0, (long)(frame * 4 + 0x12), 4, vga_file_handle);
    EMM_Read(&frame_end, 0, (long)(frame * 4 + 0x16), 4, vga_file_handle);
    frame_size = frame_end - frame_start;
    if (frame_size > 0x10000L)
        Quit_With_LBX_Error(emm_animation_lbx_name, LBX_ERROR_FRAME_TOO_LARGE, emm_animation_entry);
    frame_in_page_1 = EMM_PAGE_SIZE;
    EMM_Write((unsigned)&frame_in_page_1, 0, frame * 4 + 0x12, 4, vga_file_handle);
    Load_EMM_Animation_Data(frame_start, frame_size, 1);
    Draw_EMM_Animation_Frame(0, 0, emm_animation_seg, frame);
    EMM_Write((unsigned)&frame_start, 0, frame * 4 + 0x12, 4, vga_file_handle);
}

/*
 * Load_EMM_Animation_Data: reads up to max_size bytes, from offset skip on, of the animation Open_EMM_Animation opened
 * into EMS handle vga_file_handle, 16K page by page from first_page.
 */
void far Load_EMM_Animation_Data(long skip, long max_size, int first_page)
{
    register int page;
    int num_pages;  /* counted but never used */
    unsigned page_frame;
    int read_size;
    long bytes_left;
    long size;
    long offset;
    char lbx_name[20];
    register int lbx_handle;

    if (vga_file_handle == 0)
        Quit_With_LBX_Error(emm_animation_lbx_name, LBX_ERROR_LOW_EMM, 0);
    lbx_handle = Open_LBX_Entry(emm_animation_lbx_name, emm_animation_entry, &offset, &size, 0);
    offset += skip;
    size -= skip;
    /* LATENT BUG: an animation entry too short or unreadable would quit with a garbled file name
       in its error message. These two errors name lbx_name, a local never filled in, not
       emm_animation_lbx_name; the game's animation files are neither. */
    if (size <= 0)
        Quit_With_LBX_Error(lbx_name, LBX_ERROR_CORRUPTED, emm_animation_entry);
    if (max_size < size)
        size = max_size;
    if (LBX_Seek(offset, lbx_handle) == 0)
        Quit_With_LBX_Error(lbx_name, LBX_ERROR_CORRUPTED, emm_animation_entry);
    num_pages = size / EMM_PAGE_SIZE;
    if (size % EMM_PAGE_SIZE)
        num_pages++;
    page_frame = EMM_Get_Page_Frame();
    page = first_page;
    bytes_left = size;
    read_size = EMM_PAGE_SIZE;
    while (bytes_left >= EMM_PAGE_SIZE) {
        bytes_left -= EMM_PAGE_SIZE;
        EMM_Map_Four_Pages(vga_file_handle, page);
        LBX_Read_Segment(page_frame, read_size, lbx_handle);
        page++;
    }
    if (bytes_left > 0) {
        read_size = bytes_left;
        EMM_Map_Four_Pages(vga_file_handle, page);
        LBX_Read_Segment(page_frame, read_size, lbx_handle);
    }
}

/*
 * Get_EMM_Animation_Frame: returns the frame the EMS animation that Open_EMM_Animation opened draws next (word 4 of
 * its header at emm_animation_seg).
 */
int far Get_EMM_Animation_Frame(void)
{
    return Far_Peek_Word(emm_animation_seg, PIC_NEXT_FRAME);
}

/*
 * Set_EMM_Animation_Frame: sets the frame the EMS animation that Open_EMM_Animation opened draws next (word 4 of its
 * header at emm_animation_seg).
 */
void far Set_EMM_Animation_Frame(int frame)
{
    Far_Poke_Word(emm_animation_seg, PIC_NEXT_FRAME, frame);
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

    emm_handle = Far_Peek_Byte(picture, PIC_EMM_HANDLE);
    full_frames = 0;
    if (!emm_handle)
        full_frames = Far_Peek_Byte(picture, PIC_FULL_FRAMES);
    else {
        emm_offset = ((unsigned long)(unsigned)Far_Peek_Byte(picture, PIC_EMM_PAGE) << 14) +
            (unsigned)Far_Peek_Word(picture, PIC_EMM_OFFSET);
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
    Far_Poke_Byte(bitmap, BMP_REMAP_FLAG, 1);
}

/*
 * Outline_Bitmap: outlines bitmap in color: every transparent (0) pixel next to a solid one, above or
 * below it in its column and then left or right of it in its row, becomes color. Pixels already
 * color count as transparent, so the outline does not grow.
 */
void far Outline_Bitmap(unsigned bitmap, int color)
{
    int height, width, count;
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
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
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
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
    asm cmp al, 0xDF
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
    asm cmp al, 0xDF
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
    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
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
 * Unused_Draw_Rectangle_To_Bitmap: draws the outline of a box_width by box_height rectangle with its top left at
 * (left, top) in color into bitmap, skipping pixels outside it and on its row 0 and column 0.
 */
void far Unused_Draw_Rectangle_To_Bitmap(unsigned bitmap, int left, int top, int box_width, int box_height, int color)
{
    int height, width, unused_size;  /* size is never used */
    char far *pixels;
    int x, y;

    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    unused_size = height * width;
    /* LATENT BUG: the rectangle would land in the wrong place and could overwrite the bitmap's
       header, and none of it would be drawn on the bitmap's row 0 or column 0. The pixels are
       indexed from the header's start, not 16 bytes on, a column is stepped by box_height, not
       height, and the tests are > 0, not >= 0; nothing calls Unused_Draw_Rectangle_To_Bitmap.
       Fixed in CP 1.60. */
    pixels = Segment_To_Far_Pointer(bitmap);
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
 * left column, top row, width and height; callers place a picture drawn into a bitmap by it (a new
 * building, a battle unit's figure, a help entry's picture, the wizard losing to Spell of Mastery).
 */
void far Get_Bitmap_Solid_Bounds(unsigned bitmap, int *left, int *top, int *box_width, int *box_height)
{
    int height, width, max_y, max_x, unused_size, x, y, pos;  /* size is never used */
    char far *pixels;

    width = Far_Peek_Word(bitmap, BMP_WIDTH);
    height = Far_Peek_Word(bitmap, BMP_HEIGHT);
    unused_size = height * width;
    pixels = Segment_To_Far_Pointer(bitmap);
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


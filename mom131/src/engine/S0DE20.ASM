; Segment at file offset 0xDE20, written in assembly (ASSEMBLY.md: TASM segments).
; Text: picks the font and its colours, measures strings, and draws one character, to the
; screen in unchained 320x200 mode or to a bitmap in memory.
;
; The fonts are FONTS.LBX entry 0, loaded at segment fonts_seg. Its first paragraphs hold the
; current font, which Set_Font fills in from the tables of all eight fonts after it:
;   00h-0Fh  the current colours: the DAC entry drawn for each of a glyph's 16 colour indices
;   10h      height in pixels
;   12h      style (shadow or outline, byte), 13h the colour block in use (byte)
;   14h-43h  colour blocks 0, 1 and 2, 16 bytes each, copied to 00h by the text's colour codes
;   44h      line advance (height + line gap), 46h line gap, 48h gap between characters
;   4Ah-A9h  widths of characters 20h-7Fh, a byte each
;   AAh-169h offsets of their glyphs in the segment, a word each
;   16Ah, 17Ah, 18Ah  height, gap between characters and line gap of fonts 0-7, a word each
;   19Ah, 49Ah        widths (96 bytes) and glyph offsets (96 words) of fonts 0-7
; A glyph is its columns from left to right, each a run of bytes from top to bottom:
;   00h-7Fh  (byte >> 4) pixels of colour index (byte & 0Fh)
;   81h-FFh  (byte & 7Fh) pixels left as they are
;   80h      end of the column
; color_sets_seg is the segment of the palette's 16 colour sets of 16 DAC entries each.
;
; The screen routines address video memory a row at a time: row y of the page that draw_page_seg
; points at starts at segment draw_page_seg + y * 5 (VGA_ROW_BYTES / 16 paragraphs per row), and
; pixel x of it is at byte x / 4 in plane x mod 4.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _draw_page_seg:WORD                    ; segment the drawing routines write to
        EXTRN   _font_color_set_2:WORD                    ; Set_Font's colour set 2
        EXTRN   _font_color_set_1:WORD                    ; Set_Font's colour set 1
        EXTRN   _font_color_set_0:WORD                    ; Set_Font's colour set 0
        EXTRN   _cur_font:WORD                    ; Set_Font's font
        EXTRN   _fonts_seg:WORD                    ; segment of the fonts (FONTS.LBX entry 0)
        EXTRN   _color_sets_seg:WORD                    ; segment of the palette's 16 colour sets
_DATA   ENDS

S0DE20_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S0DE20_TEXT, DS:DGROUP
        PUBLIC  _Set_Font, _Draw_Char, _Draw_Char_Transparent, _Draw_Char_To_Bitmap, _VGA_Write_Glyph
        PUBLIC  _VGA_Write_Glyph_Transparent, _Get_String_Width, _Draw_Clipped_Glyph, _VGA_Write_Clipped_Glyph

; Variables in the code segment, reached through CS while DS and ES point elsewhere
L0DE20 LABEL BYTE                               ; Set_Font: colour set 1
        db      0, 0
L0DE22 LABEL BYTE                               ; Set_Font: colour set 2
        db      0, 0
L0DE24 LABEL BYTE                               ; Set_Font: font, 0-7
        db      0, 0
L0DE26 LABEL BYTE                               ; x of the character being drawn
        db      0, 0
L0DE28 LABEL BYTE                               ; Draw_Char_To_Bitmap: the bitmap's height, bytes per column
        db      0, 0
L0DE2A LABEL BYTE                               ; x after the character, the return value
        db      0, 0
L0DE2C LABEL BYTE                               ; Draw_Char_To_Bitmap: offset of the column being drawn
        db      0, 0
L0DE2E LABEL BYTE                               ; glyph writers: columns left to draw
        db      0, 0
L0DE30 LABEL BYTE                               ; VGA_Write_Clipped_Glyph: first glyph row drawn
        db      0, 0
L0DE32 LABEL BYTE                               ; VGA_Write_Clipped_Glyph: glyph row to stop before
        db      0, 0
L0DE34 LABEL BYTE                               ; VGA_Write_Clipped_Glyph: rows drawn per column
        db      0, 0
L0DE36 LABEL BYTE                               ; VGA_Write_Clipped_Glyph: segment of the first row drawn
        db      0, 0
L0DE38 LABEL BYTE                               ; VGA_Write_Clipped_Glyph: a column unpacked, 80 bytes,
        db      0, 0, 0, 0, 0, 0                ; FFh where it is transparent
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0, 0, 0, 0, 0, 0, 0
        db      0, 0

; Stack slots of Set_Font (far call: [bp+2] return offset, [bp+4] return segment)
sf_font         EQU     <word ptr [bp+6]>       ; the font, 0-7
sf_color_set_0  EQU     <word ptr [bp+8]>       ; colour set of the current colours and block 0
sf_color_set_1  EQU     <word ptr [bp+0Ah]>     ; colour set of colour block 1
sf_color_set_2  EQU     <word ptr [bp+0Ch]>     ; colour set of colour block 2
sf_set_0        EQU     <word ptr [bp-6]>       ; sf_color_set_0, 0 if out of range
sf_set_1        EQU     <word ptr [bp-8]>       ; sf_color_set_1, 0 if out of range
sf_set_2        EQU     <word ptr [bp-0Ah]>     ; sf_color_set_2, 0 if out of range

; void far Set_Font(int font, int color_set_0, int color_set_1, int color_set_2)
;
; Makes font (0-7) the current one, with its colour blocks 0-2 from colour sets color_set_0-2
; (0-15; any other value, or a missing argument's garbage, becomes 0). MOM.H declares it without
; parameters, since callers pass two, three or four words. Records the font and sets in cur_font
; and font_color_set_0-2, and set 1, set 2 and the font also in L0DE20, L0DE22 and L0DE24. Into
; the current font at fonts_seg it copies colour set color_set_0 of color_sets_seg to the current
; colours and colour block 0, color_set_1 to block 1 and color_set_2 to block 2, the font's
; height, gaps, widths and glyph offsets from its tables, and clears the style and the colour
; block in use. [bp-2] and [bp-4] are reserved but never used.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS, SI
; and DI.
_Set_Font PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 0Ah
        push    es
        push    ds
        push    si
        push    di

        ; Colour sets 10h and up become 0
        mov     ax, sf_color_set_0
        cmp     ax, 10h
        jb      L0DE9D
        mov     ax, 0
L0DE9D:
        mov     sf_set_0, ax
        mov     ax, sf_color_set_1
        cmp     ax, 10h
        jb      L0DEAB
        mov     ax, 0
L0DEAB:
        mov     sf_set_1, ax
        mov     ax, sf_color_set_2
        cmp     ax, 10h
        jb      L0DEB9
        mov     ax, 0
L0DEB9:
        mov     sf_set_2, ax

        ; Keep sets 1 and 2 and the font in the code segment, for when DS no longer is DGROUP
        mov     ax, sf_set_1
        mov     bx, sf_set_2
        mov     cx, sf_font
        mov     word ptr cs:L0DE20, ax
        mov     word ptr cs:L0DE22, bx
        mov     word ptr cs:L0DE24, cx
        mov     ax, sf_font
        mov     word ptr _cur_font, ax
        mov     ax, sf_set_0
        mov     word ptr _font_color_set_0, ax
        mov     ax, sf_set_1
        mov     word ptr _font_color_set_1, ax
        mov     ax, sf_set_2
        mov     word ptr _font_color_set_2, ax

        ; Colour set 0 to the current colours (00h) and colour block 0 (14h), sets 1 and 2 to
        ; blocks 1 and 2 after it; set n is the 16 bytes at n * 16 in color_sets_seg
        mov     ax, word ptr _fonts_seg
        mov     es, ax
        mov     di, 0
        mov     si, sf_set_0
        mov     ax, word ptr _color_sets_seg
        mov     ds, ax
        and     si, 0Fh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        mov     dx, si
        mov     cx, 8
        rep movsw
        mov     di, 14h
        mov     si, dx
        mov     cx, 8
        rep movsw
        mov     si, word ptr cs:L0DE20
        and     si, 0Fh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        mov     cx, 8
        rep movsw
        mov     si, word ptr cs:L0DE22
        and     si, 0Fh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        mov     cx, 8
        rep movsw

        ; From the font's tables (DS = ES = fonts_seg): height (10h), line gap (46h), line
        ; advance (44h), gap between characters (48h); style (12h) 0 and colour block 0 in use
        mov     ax, es
        mov     ds, ax
        mov     di, 10h
        mov     si, word ptr cs:L0DE24
        shl     si, 1
        add     si, 16Ah
        movsw
        mov     di, 46h
        mov     si, word ptr cs:L0DE24
        shl     si, 1
        add     si, 18Ah
        lodsw
        stosw
        mov     di, 44h
        add     ax, word ptr ds:[10h]
        stosw
        mov     di, 48h
        mov     si, word ptr cs:L0DE24
        shl     si, 1
        add     si, 17Ah
        movsw
        mov     di, 12h
        mov     ax, 0
        stosw

        ; Its 96 widths (19Ah + font * 96) and 96 glyph offsets (49Ah + font * 192)
        mov     di, 4Ah
        mov     si, word ptr cs:L0DE24
        mov     ax, si
        shl     si, 1
        add     si, ax
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, 19Ah
        mov     cx, 30h
        rep movsw
        mov     di, 0AAh
        mov     si, word ptr cs:L0DE24
        mov     ax, si
        shl     si, 1
        add     si, ax
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, 49Ah
        mov     cx, 60h
        rep movsw
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Set_Font ENDP

; Stack slots of Draw_Char and Draw_Char_Transparent (far call: [bp+2] return offset, [bp+4] return segment)
dc_x            EQU     <word ptr [bp+6]>       ; x of the character's left edge
dc_y            EQU     <word ptr [bp+8]>       ; y of its top row
dc_char         EQU     <word ptr [bp+0Ah]>     ; the character, its low byte

; int far Draw_Char(int x, int y, int c)
;
; Draws character c of the current font on the page that draw_page_seg points at, its top left at
; (x, y), opaque: the glyph's colour index 0 is drawn too, in current colour 0.
; Draws only characters 20h-7Dh, through VGA_Write_Glyph; the glyph must lie on the screen.
;
; Returns in AX the x of the next character: x + the character's width + the font's gap
; between characters, or x itself for a character it does not draw. Assumes the direction flag
; clear. Changes BX, CX and DX; saves ES, DS, SI and DI. Leaves the sequencer's index at
; SC_MAP_MASK. The word at [bp-2] is reserved but never used.
_Draw_Char PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di
        mov     ax, dc_x
        mov     word ptr cs:L0DE26, ax

        ; Characters outside 20h-7Dh are not drawn
        mov     bx, dc_char
        xor     bh, bh
        cmp     bx, 20h
        js      L0E036
        cmp     bx, 7Eh
        jns     L0E036

        ; ES = segment of screen row y: draw_page_seg + y * 5 paragraphs
        mov     ax, dc_y
        mov     cx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, cx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; From the font (DS): DX = the glyph's width, the next character's x
        mov     ax, word ptr _fonts_seg
        mov     ds, ax
        sub     bx, 20h
        mov     dl, byte ptr [bx+4Ah]
        xor     dh, dh
        mov     ax, word ptr ds:[48h]
        add     ax, dx
        add     ax, word ptr cs:L0DE26
        mov     word ptr cs:L0DE2A, ax

        ; Write the glyph (DS:SI) at x (BX) into the planes
        shl     bx, 1
        mov     si, word ptr [bx+0AAh]
        mov     bx, word ptr cs:L0DE26
        call    far ptr _VGA_Write_Glyph

        mov     ax, word ptr cs:L0DE2A
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L0E036:
        ; Not drawn: x stays
        mov     ax, word ptr cs:L0DE26
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Draw_Char ENDP

; int far Draw_Char_Transparent(int x, int y, int c)
;
; Draw_Char with a transparent background: draws character c of the current font on the page
; that draw_page_seg points at, its top left at (x, y), through VGA_Write_Glyph_Transparent, which leaves
; the pixels of the glyph's colour index 0 as they are. Draws only characters 20h-7Dh; the
; glyph must lie on the screen.
;
; Returns in AX the x of the next character: x + the character's width + the font's gap
; between characters, or x itself for a character it does not draw. Assumes the direction flag
; clear. Changes BX, CX and DX; saves ES, DS, SI and DI. Leaves the sequencer's index at
; SC_MAP_MASK. The word at [bp-2] is reserved but never used.
_Draw_Char_Transparent PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 2
        push    es
        push    ds
        push    si
        push    di
        mov     ax, dc_x
        mov     word ptr cs:L0DE26, ax

        ; Characters outside 20h-7Dh are not drawn
        mov     bx, dc_char
        xor     bh, bh
        cmp     bx, 20h
        js      L0E0AA
        cmp     bx, 7Eh
        jns     L0E0AA

        ; ES = segment of screen row y: draw_page_seg + y * 5 paragraphs
        mov     ax, dc_y
        mov     cx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, cx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; From the font (DS): DX = the glyph's width, the next character's x
        mov     ax, word ptr _fonts_seg
        mov     ds, ax
        sub     bx, 20h
        mov     dl, byte ptr [bx+4Ah]
        xor     dh, dh
        mov     ax, word ptr ds:[48h]
        add     ax, dx
        add     ax, word ptr cs:L0DE26
        mov     word ptr cs:L0DE2A, ax

        ; Write the glyph (DS:SI) at x (BX) into the planes, colour index 0 left out
        shl     bx, 1
        mov     si, word ptr [bx+0AAh]
        mov     bx, word ptr cs:L0DE26
        call    far ptr _VGA_Write_Glyph_Transparent

        mov     ax, word ptr cs:L0DE2A
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
L0E0AA:
        ; Not drawn: x stays
        mov     ax, word ptr cs:L0DE26
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Draw_Char_Transparent ENDP

; Stack slots of Draw_Char_To_Bitmap (far call: [bp+2] return offset, [bp+4] return segment)
cb_x            EQU     <word ptr [bp+6]>       ; x of the character's left edge in the bitmap
cb_y            EQU     <word ptr [bp+8]>       ; y of its top row
cb_char         EQU     <word ptr [bp+0Ah]>     ; the character, its low byte
cb_bitmap_seg   EQU     <word ptr [bp+0Ch]>     ; segment of the bitmap's header paragraph

; int far Draw_Char_To_Bitmap(int x, int y, int c, unsigned bitmap_seg)
;
; Draws character c of the current font into a bitmap in memory, not on the screen, its top
; left at (x, y). The bitmap is at segment bitmap_seg (its C callers name the argument a
; colour): a header paragraph whose word 2 is its height, then its pixels column by column from
; the next paragraph. Colour index 0 is drawn too, in current colour 0. Draws only characters
; 20h-7Dh, without clipping. The words at [bp-2] to [bp-6] are reserved but never used.
;
; Returns in AX the x of the next character: x + the character's width + the font's gap
; between characters, or x itself for a character it does not draw. Assumes the direction flag
; clear. Changes BX, CX and DX; saves ES, DS, SI and DI.
_Draw_Char_To_Bitmap PROC FAR
        push    bp
        mov     bp, sp
        sub     sp, 6
        push    es
        push    ds
        push    si
        push    di
        mov     ax, cb_x
        mov     word ptr cs:L0DE2A, ax

        ; The bitmap's height, from its header
        mov     ax, cb_bitmap_seg
        mov     es, ax
        mov     ax, word ptr es:[2]
        mov     word ptr cs:L0DE28, ax

        ; Characters outside 20h-7Dh are not drawn
        mov     bx, cb_char
        xor     bh, bh
        cmp     bx, 20h
        js      L0E159
        cmp     bx, 7Eh
        jns     L0E159

        ; ES:DI = pixel (x, y): x * height + y past the header
        mov     ax, cb_x
        mov     cx, word ptr cs:L0DE28
        mul     cx
        add     ax, cb_y
        mov     di, ax
        mov     ax, cb_bitmap_seg
        inc     ax
        mov     es, ax

        ; From the font (DS): DX = the glyph's width, the next character's x
        mov     ax, cb_x
        mov     word ptr cs:L0DE26, ax
        mov     ax, word ptr _fonts_seg
        mov     ds, ax
        sub     bx, 20h
        mov     dl, byte ptr [bx+4Ah]
        xor     dh, dh
        mov     ax, word ptr ds:[48h]
        add     ax, dx
        add     ax, word ptr cs:L0DE26
        mov     word ptr cs:L0DE2A, ax
        shl     bx, 1
        mov     si, word ptr [bx+0AAh]
L0E120:
        ; A column: keep its top
        mov     word ptr cs:L0DE2C, di
L0E125:
        ; Next byte of the column: 80h ends it, 81h-FFh skips byte & 7Fh pixels
        lodsb
        cmp     al, 0
        jns     L0E135
        cmp     al, 80h
        je      L0E14C
        and     ax, 7Fh
        add     di, ax
        jmp     short L0E125
L0E135:
        ; A run: byte >> 4 pixels in the current colour of index byte & 0Fh
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, 0Fh
        mov     al, byte ptr [bx]
        rep stosb
        jmp     short L0E125
L0E14C:
        ; Next column: a height on from this one's top; until every column is drawn
        mov     di, word ptr cs:L0DE2C
        add     di, word ptr cs:L0DE28
        dec     dx
        jne     L0E120
L0E159:
        mov     ax, word ptr cs:L0DE2A
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Draw_Char_To_Bitmap ENDP

; VGA_Write_Glyph (far, called from Draw_Char with its inputs in registers)
;
; Writes a glyph to video memory in unchained mode, opaque: the pixels of colour index 0 are
; drawn in current colour 0 like the others. It goes column by column, each column into one
; plane, stepping a row (VGA_ROW_BYTES) down for each pixel.
;
; Takes DS:SI = the glyph's columns, DS = the font's segment (current colours at DS:0),
; ES = segment of the screen row of the glyph's top, BX = x of its left column, DX = its number
; of columns. Assumes the direction flag clear. Returns nothing, with SI past the glyph.
; Changes AX, BX, CX, DX and DI. Leaves the sequencer's index at SC_MAP_MASK and the map mask
; at the plane after the last column's.
_VGA_Write_Glyph PROC FAR
        mov     word ptr cs:L0DE2E, dx

        ; The sequencer's data port will set the planes written
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; x's byte in the row (DI) and plane bit (AH = 1 << (x mod 4))
        mov     di, bx
        shr     di, 1
        shr     di, 1
        mov     ah, SC_MAP_PLANE0
        and     bx, VGA_PLANES - 1
        je      L0E183
        mov     cx, bx
L0E17F:
        shl     ah, 1
        loop    L0E17F
L0E183:
        ; Write only to x's plane; DX keeps the column's top
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di
L0E18B:
        ; Next byte of the column: a skip or the column's end if bit 7 is set
        lodsb
        cmp     al, 0
        js      L0E1AB

        ; A run: CX = byte >> 4 pixels in the current colour of index byte & 0Fh
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, 0Fh
        mov     al, byte ptr [bx]
L0E1A3:
        ; Draw the run down the column, one row apart
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L0E1A3
        jmp     short L0E18B
L0E1AB:
        ; A skip: move byte & 7Fh rows down (DI += n * VGA_ROW_BYTES); 80h ends the column
        and     al, 7Fh
        je      L0E1C7
        mov     bl, al
        xor     bh, bh
        mov     cx, bx
        shl     bx, 1
        shl     bx, 1
        add     bx, cx
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        add     di, bx
        jmp     short L0E18B
L0E1C7:
        ; Next column: back to the top, next plane; after plane 3, plane 0 of the next byte
        mov     di, dx
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L0E1D3
        mov     ah, SC_MAP_PLANE0
        inc     di
L0E1D3:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Until every column is drawn
        dec     word ptr cs:L0DE2E
        jne     L0E18B
        ret
_VGA_Write_Glyph ENDP

; VGA_Write_Glyph_Transparent (far, called from Draw_Char_Transparent with its inputs in registers)
;
; VGA_Write_Glyph with a transparent background: writes a glyph to video memory in unchained mode,
; leaving the pixels of colour index 0 as they are. Only a run's first pixel is skipped,
; though: the rest of a run of index 0 longer than one pixel is written in colour (run << 4),
; the run's own byte, so the fonts can mark transparent stretches with skips only.
;
; Takes DS:SI = the glyph's columns, DS = the font's segment (current colours at DS:0),
; ES = segment of the screen row of the glyph's top, BX = x of its left column, DX = its number
; of columns. Assumes the direction flag clear. Returns nothing, with SI past the glyph.
; Changes AX, BX, CX, DX and DI. Leaves the sequencer's index at SC_MAP_MASK and the map mask
; at the plane after the last column's.
_VGA_Write_Glyph_Transparent PROC FAR
        mov     word ptr cs:L0DE2E, dx

        ; The sequencer's data port will set the planes written
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; x's byte in the row (DI) and plane bit (AH = 1 << (x mod 4))
        mov     di, bx
        shr     di, 1
        shr     di, 1
        mov     ah, SC_MAP_PLANE0
        and     bx, VGA_PLANES - 1
        je      L0E201
        mov     cx, bx
L0E1FD:
        shl     ah, 1
        loop    L0E1FD
L0E201:
        ; Write only to x's plane; DX keeps the column's top
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di
L0E209:
        ; Next byte of the column: a skip or the column's end if bit 7 is set
        lodsb
        cmp     al, 0
        js      L0E232

        ; A run: CX = byte >> 4 pixels in the current colour of index byte & 0Fh
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, 0Fh
        je      L0E22B
        mov     al, byte ptr [bx]
L0E223:
        ; Draw the run down the column, one row apart
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    L0E223
        jmp     short L0E209
L0E22B:
        ; Index 0: pass over a pixel; the run's other pixels fall into the loop above
        add     di, VGA_ROW_BYTES
        loop    L0E223
        jmp     short L0E209
L0E232:
        ; A skip: move byte & 7Fh rows down (DI += n * VGA_ROW_BYTES); 80h ends the column
        and     al, 7Fh
        je      L0E24E
        mov     bl, al
        xor     bh, bh
        mov     cx, bx
        shl     bx, 1
        shl     bx, 1
        add     bx, cx
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        add     di, bx
        jmp     short L0E209
L0E24E:
        ; Next column: back to the top, next plane; after plane 3, plane 0 of the next byte
        mov     di, dx
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L0E25A
        mov     ah, SC_MAP_PLANE0
        inc     di
L0E25A:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Until every column is drawn
        dec     word ptr cs:L0DE2E
        jne     L0E209
        ret
_VGA_Write_Glyph_Transparent ENDP

; Stack slot of Get_String_Width (far call: [bp+2] return offset, [bp+4] return segment)
sw_text         EQU     <word ptr [bp+6]>       ; the string, near in DS

; int far Get_String_Width(char *text)
;
; Returns in AX the width in pixels of text in the current font: the widths of its characters
; 20h-7Dh plus the font's gap between each two. It stops at 0 and at the codes 0Dh, 14h, 15h,
; 19h and 1Dh (line break, end, x position) and passes over every other character. An empty
; string gives minus the gap.
;
; Changes BX, CX and DX; saves ES, DS, SI and DI.
_Get_String_Width PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     si, sw_text

        ; CX = the gap between characters, DX = the width so far
        mov     ax, word ptr _fonts_seg
        mov     es, ax
        mov     bx, 48h
        mov     cx, word ptr es:[bx]
        mov     dx, 0
        mov     bh, 0
        mov     ah, 0
L0E286:
        ; Characters 20h-7Dh add their width and a gap; 7Eh and up are passed over
        lodsb
        sub     al, 20h
        js      L0E29B
        cmp     al, 5Eh
        jns     L0E286
        mov     bl, al
        mov     al, byte ptr es:[bx+4Ah]
        add     dx, ax
        add     dx, cx
        jmp     short L0E286
L0E29B:
        ; Below 20h: stop at 0 and the codes that end the line, pass over the others
        add     al, 20h
        je      L0E2B5
        cmp     al, 0Dh
        je      L0E2B5
        cmp     al, 14h
        je      L0E2B5
        cmp     al, 15h
        je      L0E2B5
        cmp     al, 19h
        je      L0E2B5
        cmp     al, 1Dh
        je      L0E2B5
        jmp     short L0E286
L0E2B5:
        ; Less the gap after the last character
        mov     ax, dx
        sub     ax, cx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Get_String_Width ENDP

; Stack slots of Draw_Clipped_Glyph (far call: [bp+2] return offset, [bp+4] return segment)
cg_x            EQU     <word ptr [bp+6]>       ; x of the first column drawn
cg_y            EQU     <word ptr [bp+8]>       ; y of the first row drawn
cg_glyph        EQU     <word ptr [bp+0Ah]>     ; the character less 20h
cg_skip_cols    EQU     <word ptr [bp+0Ch]>     ; glyph columns left of the window
cg_cols         EQU     <word ptr [bp+0Eh]>     ; columns drawn
cg_first_row    EQU     <word ptr [bp+10h]>     ; first glyph row drawn
cg_end_row      EQU     <word ptr [bp+12h]>     ; glyph row to stop before

; void far Draw_Clipped_Glyph(int x, int y, int glyph, int skip_cols, int cols, int first_row, int end_row)
;
; Draws part of a glyph of the current font on the page that draw_page_seg points at, for a character
; that the clip window cuts: of glyph [bp+0Ah] (the character less 20h), columns [bp+0Ch] to
; [bp+0Ch] + [bp+0Eh] - 1 and rows [bp+10h] to [bp+12h] - 1, with the first of them at
; (x [bp+6], y [bp+8]). Through VGA_Write_Clipped_Glyph, so colour index 0 is drawn, in current colour 0.
;
; Returns nothing. Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS,
; SI and DI. Leaves the sequencer's index at SC_MAP_MASK.
_Draw_Clipped_Glyph PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        push    ds

        ; ES = segment of screen row y: draw_page_seg + y * 5 paragraphs
        mov     ax, cg_y
        mov     cx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, cx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DS:SI = the glyph in the font
        mov     bx, cg_glyph
        mov     cx, cg_skip_cols
        mov     ax, word ptr _fonts_seg
        mov     ds, ax
        shl     bx, 1
        mov     si, word ptr [bx+0AAh]

        ; Pass over the columns left of the window, each up to its end byte 80h
        cmp     cx, 0
        je      L0E2F5
L0E2EE:
        lodsb
        cmp     al, 80h
        jne     L0E2EE
        loop    L0E2EE
L0E2F5:
        ; Back to DGROUP for fonts_seg; draw the columns and rows asked for
        pop     ds
        mov     dx, cg_cols
        mov     bx, cg_x
        mov     ax, cg_first_row
        mov     cx, cg_end_row
        mov     di, word ptr _fonts_seg
        mov     ds, di
        call    far ptr _VGA_Write_Clipped_Glyph

        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Draw_Clipped_Glyph ENDP

; VGA_Write_Clipped_Glyph (far, called from Draw_Clipped_Glyph with its inputs in registers)
;
; Writes part of a glyph to video memory in unchained mode: its next DX columns, and of each
; only rows AX to CX - 1. Each column is first unpacked into L0DE38, which starts as FFh for
; transparent, and then its rows from AX on go down one plane, the FFh bytes left out. Colour
; index 0 is drawn, in current colour 0; a DAC entry of FFh cannot be drawn.
;
; Takes DS:SI = the glyph's first column drawn, DS = the font's segment (current colours at
; DS:0), ES = segment of the screen row of the first row drawn, BX = x of the first column,
; DX = columns, AX = first glyph row drawn, CX = glyph row to stop before. Assumes the direction
; flag clear. Returns nothing, with SI past the last column drawn. Changes AX, BX, CX, DX and
; DI; ES ends as it was given. Leaves the sequencer's index at SC_MAP_MASK and the map mask at
; the plane after the last column's.
_VGA_Write_Clipped_Glyph PROC FAR
        ; Keep the rows, the column count and the destination in the code segment
        mov     word ptr cs:L0DE30, ax
        mov     word ptr cs:L0DE32, cx
        sub     cx, ax
        mov     word ptr cs:L0DE34, cx
        mov     word ptr cs:L0DE2E, dx
        mov     ax, es
        mov     word ptr cs:L0DE36, ax

        ; The sequencer's data port will set the planes written
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; x's byte in the row (DI) and plane bit (AH = 1 << (x mod 4))
        mov     di, bx
        shr     di, 1
        shr     di, 1
        mov     ah, SC_MAP_PLANE0
        and     bx, VGA_PLANES - 1
        je      L0E347
        mov     cx, bx
L0E343:
        shl     ah, 1
        loop    L0E343
L0E347:
        ; Write only to x's plane; DX keeps the column's top
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di
L0E34F:
        ; Clear the column buffer (CS:L0DE38) to transparent, down to the last row drawn
        mov     bx, cs
        mov     es, bx
        mov     di, offset L0DE38
        mov     cx, word ptr cs:L0DE32
        mov     al, 0FFh
        rep stosb
        mov     di, offset L0DE38
L0E362:
        ; Unpack the column: next byte, a skip or the column's end if bit 7 is set
        lodsb
        cmp     al, 0
        js      L0E3C5

        ; A run: byte >> 4 pixels in the current colour of index byte & 0Fh
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, 0Fh
        mov     al, byte ptr [bx]
        rep stosb
        jmp     short L0E362
L0E37E:
        ; Column unpacked: copy its rows from the first drawn into the plane, from its top
        push    ds
        push    si
        mov     bx, word ptr cs:L0DE36
        mov     es, bx
        mov     di, dx
        mov     bx, cs
        mov     ds, bx
        mov     si, offset L0DE38
        add     si, word ptr cs:L0DE30
        mov     cx, word ptr cs:L0DE34
L0E39A:
        ; Write the pixel unless it is FFh; either way go a row down
        lodsb
        inc     di
        cmp     al, 0FFh
        je      L0E3A2
        dec     di
        stosb
L0E3A2:
        add     di, VGA_ROW_BYTES - 1
        loop    L0E39A

        ; Next column: back to the top, next plane; after plane 3, plane 0 of the next byte
        mov     di, dx
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L0E3B3
        mov     ah, SC_MAP_PLANE0
        inc     di
L0E3B3:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Back to the font; until every column is drawn
        pop     si
        pop     ds
        dec     word ptr cs:L0DE2E
        jne     L0E34F
        ret
L0E3C5:
        ; A skip leaves byte & 7Fh rows transparent; 80h ends the column
        and     al, 7Fh
        je      L0E37E
        mov     cx, ax
        xor     ch, ch
        add     di, cx
        jmp     short L0E362
_VGA_Write_Clipped_Glyph ENDP

S0DE20_TEXT ENDS
        END

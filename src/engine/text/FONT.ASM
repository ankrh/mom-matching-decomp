; Segment at file offset 0xDE20, written in assembly (ASSEMBLY.md: files written in assembly).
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

; The current font, at offset 0 of fonts_seg (TYPES.H does not describe it)
FONT_COLORS     EQU     00h     ; 16 bytes: the current colours, the DAC entry of each colour index
FONT_HEIGHT     EQU     10h     ; word: height in pixels
FONT_STYLE      EQU     12h     ; byte: style (0 none, else a shadow or outline); 13h, the
                                ; colour block in use, is the word's high byte
FONT_COLOR_BLOCKS EQU   14h     ; 3 * 16 bytes: colour blocks 0, 1 and 2
FONT_LINE_ADVANCE EQU   44h     ; word: height + line gap
FONT_LINE_GAP   EQU     46h     ; word: rows between lines
FONT_CHAR_GAP   EQU     48h     ; word: pixels between characters
FONT_WIDTHS     EQU     4Ah     ; FONT_CHARS bytes: width of each character from FONT_FIRST_CHAR
FONT_GLYPHS     EQU     0AAh    ; FONT_CHARS words: offset of each character's glyph in fonts_seg

; The tables of fonts 0-7 after it, which Set_Font copies from
FONTS_HEIGHTS   EQU     16Ah    ; 8 words: each font's height
FONTS_CHAR_GAPS EQU     17Ah    ; 8 words: each font's gap between characters
FONTS_LINE_GAPS EQU     18Ah    ; 8 words: each font's line gap
FONTS_WIDTHS    EQU     19Ah    ; 8 * FONT_CHARS bytes: each font's widths
FONTS_GLYPHS    EQU     49Ah    ; 8 * FONT_CHARS words: each font's glyph offsets

FONT_FIRST_CHAR EQU     20h     ; the first character a font holds (space)
FONT_END_CHAR   EQU     7Eh     ; the first character the routines do not draw or measure
FONT_CHARS      EQU     60h     ; characters of a font's tables, 20h-7Fh

; A glyph's bytes
GLYPH_SKIP      EQU     80h     ; bit 7: a skip of (byte & GLYPH_SKIP_ROWS) rows, or the end
GLYPH_SKIP_ROWS EQU     7Fh     ; a skip's rows
GLYPH_END       EQU     80h     ; the end of a column
GLYPH_INDEX     EQU     0Fh     ; a run's colour index; its pixels are byte >> 4

; The palette's colour sets, at color_sets_seg
COLOR_SETS      EQU     10h     ; colour sets 0-15
COLOR_SET_BYTES EQU     10h     ; a set's 16 DAC entries, a colour block's worth

; A bitmap's header paragraph (BITMAP.ASM gives the whole layout); its pixels follow it
BMP_HEIGHT      EQU     02h     ; word: height, the bytes of each column

; The text codes that end Get_String_Width's measure (TEXT.C gives them all)
TEXT_NEW_LINE   EQU     0Dh     ; new line
TEXT_NEW_LINE_2 EQU     14h     ; new line too
TEXT_END        EQU     15h     ; end of the text
TEXT_TAB        EQU     19h     ; x to the line's start plus the next byte
TEXT_TAB_2      EQU     1Dh     ; the same

CLIP_TRANSPARENT EQU    0FFh    ; VGA_Write_Clipped_Glyph: a pixel of cs_column that is not drawn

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

FONT_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:FONT_TEXT, DS:DGROUP
        PUBLIC  _Set_Font, _Draw_Char, _Draw_Char_Transparent, _Draw_Char_To_Bitmap, _VGA_Write_Glyph
        PUBLIC  _VGA_Write_Glyph_Transparent, _Get_String_Width, _Draw_Clipped_Glyph, _VGA_Write_Clipped_Glyph

; Variables in the code segment, reached through CS while DS and ES point elsewhere
cs_color_set_1 LABEL WORD                       ; Set_Font: colour set 1
        db      0, 0
cs_color_set_2 LABEL WORD                       ; Set_Font: colour set 2
        db      0, 0
cs_font LABEL WORD                              ; Set_Font: font, 0-7
        db      0, 0
cs_x LABEL WORD                                 ; x of the character being drawn
        db      0, 0
cs_bitmap_height LABEL WORD                     ; Draw_Char_To_Bitmap: the bitmap's height, bytes per column
        db      0, 0
cs_next_x LABEL WORD                            ; x after the character, the return value
        db      0, 0
cs_column_top LABEL WORD                        ; Draw_Char_To_Bitmap: offset of the column being drawn
        db      0, 0
cs_columns_left LABEL WORD                      ; glyph writers: columns left to draw
        db      0, 0
cs_first_row LABEL WORD                         ; VGA_Write_Clipped_Glyph: first glyph row drawn
        db      0, 0
cs_end_row LABEL WORD                           ; VGA_Write_Clipped_Glyph: glyph row to stop before
        db      0, 0
cs_rows LABEL WORD                              ; VGA_Write_Clipped_Glyph: rows drawn per column
        db      0, 0
cs_row_seg LABEL WORD                           ; VGA_Write_Clipped_Glyph: segment of the first row drawn
        db      0, 0
cs_column LABEL BYTE                            ; VGA_Write_Clipped_Glyph: a column unpacked, 80 bytes,
        db      0, 0, 0, 0, 0, 0                ; CLIP_TRANSPARENT where it is transparent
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

; void far Set_Font(int font, int color_set_0, int color_set_1, int color_set_2)
;
; Makes font (0-7) the current font, with its colour blocks 0-2 from colour sets color_set_0-2.
;
; GLOBALS.H declares it without parameters, since callers pass two, three or four words; a
; missing argument is whatever word lies there on the caller's stack. A colour set of 16 or more
; becomes 0. Records the font and sets in cur_font and font_color_set_0-2, and set 1, set 2 and the
; font also in cs_color_set_1, cs_color_set_2 and cs_font. Into the current font at fonts_seg it
; copies colour set color_set_0 of color_sets_seg to the current colours and colour block 0,
; color_set_1 to block 1 and color_set_2 to block 2, the font's height, gaps, widths and glyph
; offsets from its tables, and clears the style and the colour block in use. The locals
; unused_slot_1 and unused_slot_2 are reserved but never used.
;
; Takes font, color_set_0, color_set_1 and color_set_2 on the stack. Returns nothing. Assumes the
; direction flag clear. Changes AX, BX, CX and DX; saves ES, DS, SI and DI.
_Set_Font PROC FAR
        ARG     font:WORD, color_set_0:WORD, color_set_1:WORD, color_set_2:WORD
        LOCAL   unused_slot_1:WORD, unused_slot_2:WORD, \
                valid_set_0:WORD, valid_set_1:WORD, valid_set_2:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di

        ; Colour sets 16 and up become 0
        mov     ax, color_set_0
        cmp     ax, COLOR_SETS
        jb      set_0_valid
        mov     ax, 0
set_0_valid:
        mov     valid_set_0, ax
        mov     ax, color_set_1
        cmp     ax, COLOR_SETS
        jb      set_1_valid
        mov     ax, 0
set_1_valid:
        mov     valid_set_1, ax
        mov     ax, color_set_2
        cmp     ax, COLOR_SETS
        jb      set_2_valid
        mov     ax, 0
set_2_valid:
        mov     valid_set_2, ax

        ; Keep sets 1 and 2 and the font in the code segment, for when DS no longer is DGROUP
        mov     ax, valid_set_1
        mov     bx, valid_set_2
        mov     cx, font
        mov     word ptr cs:cs_color_set_1, ax
        mov     word ptr cs:cs_color_set_2, bx
        mov     word ptr cs:cs_font, cx

        ; and the font and all three sets in DGROUP, for the C code
        mov     ax, font
        mov     word ptr _cur_font, ax
        mov     ax, valid_set_0
        mov     word ptr _font_color_set_0, ax
        mov     ax, valid_set_1
        mov     word ptr _font_color_set_1, ax
        mov     ax, valid_set_2
        mov     word ptr _font_color_set_2, ax

        ; Colour set 0 to the current colours: from color_sets_seg (DS), set n being the
        ; COLOR_SET_BYTES at n * 16, to the font (ES); DX keeps the set's offset
        mov     ax, word ptr _fonts_seg
        mov     es, ax
        mov     di, FONT_COLORS
        mov     si, valid_set_0
        mov     ax, word ptr _color_sets_seg
        mov     ds, ax
        and     si, COLOR_SETS - 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        mov     dx, si
        mov     cx, COLOR_SET_BYTES / 2
        rep movsw

        ; and to colour block 0
        mov     di, FONT_COLOR_BLOCKS
        mov     si, dx
        mov     cx, COLOR_SET_BYTES / 2
        rep movsw

        ; Colour set 1 to block 1, straight after it
        mov     si, word ptr cs:cs_color_set_1
        and     si, COLOR_SETS - 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        mov     cx, COLOR_SET_BYTES / 2
        rep movsw

        ; Colour set 2 to block 2, after that
        mov     si, word ptr cs:cs_color_set_2
        and     si, COLOR_SETS - 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        mov     cx, COLOR_SET_BYTES / 2
        rep movsw

        ; Now within the fonts (DS = ES = fonts_seg): the font's height, from word font of
        ; its table
        mov     ax, es
        mov     ds, ax
        mov     di, FONT_HEIGHT
        mov     si, word ptr cs:cs_font
        shl     si, 1
        add     si, FONTS_HEIGHTS
        movsw

        ; its line gap, and the line advance, height + line gap
        mov     di, FONT_LINE_GAP
        mov     si, word ptr cs:cs_font
        shl     si, 1
        add     si, FONTS_LINE_GAPS
        lodsw
        stosw
        mov     di, FONT_LINE_ADVANCE
        add     ax, word ptr ds:[FONT_HEIGHT]
        stosw

        ; its gap between characters
        mov     di, FONT_CHAR_GAP
        mov     si, word ptr cs:cs_font
        shl     si, 1
        add     si, FONTS_CHAR_GAPS
        movsw

        ; no style, and colour block 0 in use (the word's high byte)
        mov     di, FONT_STYLE
        mov     ax, 0
        stosw

        ; Its FONT_CHARS widths, from FONTS_WIDTHS + font * 96 (font * 3 * 32)
        mov     di, FONT_WIDTHS
        mov     si, word ptr cs:cs_font
        mov     ax, si
        shl     si, 1
        add     si, ax
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, FONTS_WIDTHS
        mov     cx, FONT_CHARS / 2
        rep movsw

        ; and its FONT_CHARS glyph offsets, from FONTS_GLYPHS + font * 192 (font * 3 * 64)
        mov     di, FONT_GLYPHS
        mov     si, word ptr cs:cs_font
        mov     ax, si
        shl     si, 1
        add     si, ax
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, FONTS_GLYPHS
        mov     cx, FONT_CHARS
        rep movsw
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Set_Font ENDP

; int far Draw_Char(int x, int y, int character)
;
; Draws a character of the current font on the drawing page, its top left at (x, y), with colour
; index 0 drawn in current colour 0.
;
; Draws on the page that draw_page_seg points at, only characters 20h-7Dh (character's low byte),
; through VGA_Write_Glyph; the glyph must lie on the screen. The local unused_slot is reserved
; but never used.
;
; Takes x, y and character on the stack. Returns in AX the x of the next character: x + the
; character's width + the font's gap between characters, or x itself for a character it does not
; draw. Assumes the direction flag clear. Changes BX, CX, DX, cs_x and cs_next_x; saves ES, DS,
; SI and DI. Leaves the sequencer's index at SC_MAP_MASK.
_Draw_Char PROC FAR
        ARG     x:WORD, y:WORD, character:WORD
        LOCAL   unused_slot:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di
        mov     ax, x
        mov     word ptr cs:cs_x, ax

        ; Characters outside 20h-7Dh are not drawn
        mov     bx, character
        xor     bh, bh
        cmp     bx, FONT_FIRST_CHAR
        js      dc_not_drawn
        cmp     bx, FONT_END_CHAR
        jns     dc_not_drawn

        ; ES = segment of screen row y: draw_page_seg + y * 5 paragraphs
        mov     ax, y
        mov     cx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, cx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; From the font (DS): DX = the glyph's width, its columns; the next character's x
        mov     ax, word ptr _fonts_seg
        mov     ds, ax
        sub     bx, FONT_FIRST_CHAR
        mov     dl, byte ptr [bx+FONT_WIDTHS]
        xor     dh, dh
        mov     ax, word ptr ds:[FONT_CHAR_GAP]
        add     ax, dx
        add     ax, word ptr cs:cs_x
        mov     word ptr cs:cs_next_x, ax

        ; Write the glyph (DS:SI) at x (BX) into the planes
        shl     bx, 1
        mov     si, word ptr [bx+FONT_GLYPHS]
        mov     bx, word ptr cs:cs_x
        call    far ptr _VGA_Write_Glyph

        mov     ax, word ptr cs:cs_next_x
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
dc_not_drawn:
        ; Not drawn: x stays
        mov     ax, word ptr cs:cs_x
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Draw_Char ENDP

; int far Draw_Char_Transparent(int x, int y, int character)
;
; Draws a character of the current font on the drawing page, its top left at (x, y), leaving the
; pixels of its colour index 0 as they are.
;
; Draw_Char with a transparent background: draws on the page that draw_page_seg points at, only
; characters 20h-7Dh (character's low byte), through VGA_Write_Glyph_Transparent; the glyph must
; lie on the screen. Draw_Styled_String draws the style's shadow and outline copies with it. The
; local unused_slot is reserved but never used.
;
; Takes x, y and character on the stack. Returns in AX the x of the next character: x + the
; character's width + the font's gap between characters, or x itself for a character it does not
; draw. Assumes the direction flag clear. Changes BX, CX, DX, cs_x and cs_next_x; saves ES, DS,
; SI and DI. Leaves the sequencer's index at SC_MAP_MASK.
_Draw_Char_Transparent PROC FAR
        ARG     x:WORD, y:WORD, character:WORD
        LOCAL   unused_slot:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di
        mov     ax, x
        mov     word ptr cs:cs_x, ax

        ; Characters outside 20h-7Dh are not drawn
        mov     bx, character
        xor     bh, bh
        cmp     bx, FONT_FIRST_CHAR
        js      dct_not_drawn
        cmp     bx, FONT_END_CHAR
        jns     dct_not_drawn

        ; ES = segment of screen row y: draw_page_seg + y * 5 paragraphs
        mov     ax, y
        mov     cx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, cx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; From the font (DS): DX = the glyph's width, its columns; the next character's x
        mov     ax, word ptr _fonts_seg
        mov     ds, ax
        sub     bx, FONT_FIRST_CHAR
        mov     dl, byte ptr [bx+FONT_WIDTHS]
        xor     dh, dh
        mov     ax, word ptr ds:[FONT_CHAR_GAP]
        add     ax, dx
        add     ax, word ptr cs:cs_x
        mov     word ptr cs:cs_next_x, ax

        ; Write the glyph (DS:SI) at x (BX) into the planes, colour index 0 left out
        shl     bx, 1
        mov     si, word ptr [bx+FONT_GLYPHS]
        mov     bx, word ptr cs:cs_x
        call    far ptr _VGA_Write_Glyph_Transparent

        mov     ax, word ptr cs:cs_next_x
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
dct_not_drawn:
        ; Not drawn: x stays
        mov     ax, word ptr cs:cs_x
        pop     di
        pop     si
        pop     ds
        pop     es
        mov     sp, bp
        pop     bp
        ret
_Draw_Char_Transparent ENDP

; int far Draw_Char_To_Bitmap(int x, int y, int character, unsigned bitmap_seg)
;
; Draws a character of the current font into a bitmap in memory, its top left at (x, y), with
; colour index 0 drawn in current colour 0.
;
; The bitmap is at segment bitmap_seg: a header paragraph whose word BMP_HEIGHT is its height,
; then its pixels column by column from the next paragraph. Draws only characters 20h-7Dh
; (character's low byte), without clipping. The locals unused_slot_1 to unused_slot_3 are
; reserved but never used.
;
; Takes x, y, character and bitmap_seg on the stack. Returns in AX the x of the next character:
; x + the character's width + the font's gap between characters, or x itself for a character it
; does not draw. Assumes the direction flag clear. Changes BX, CX, DX, cs_x, cs_next_x,
; cs_bitmap_height and cs_column_top; saves ES, DS, SI and DI.
_Draw_Char_To_Bitmap PROC FAR
        ARG     x:WORD, y:WORD, character:WORD, bitmap_seg:WORD
        LOCAL   unused_slot_1:WORD, unused_slot_2:WORD, unused_slot_3:WORD = LOCAL_SIZE
        push    bp
        mov     bp, sp
        sub     sp, LOCAL_SIZE
        push    es
        push    ds
        push    si
        push    di

        ; x is the return value unless the character is drawn
        mov     ax, x
        mov     word ptr cs:cs_next_x, ax

        ; The bitmap's height, from its header
        mov     ax, bitmap_seg
        mov     es, ax
        mov     ax, word ptr es:[BMP_HEIGHT]
        mov     word ptr cs:cs_bitmap_height, ax

        ; Characters outside 20h-7Dh are not drawn
        mov     bx, character
        xor     bh, bh
        cmp     bx, FONT_FIRST_CHAR
        js      cb_done
        cmp     bx, FONT_END_CHAR
        jns     cb_done

        ; ES:DI = pixel (x, y): x * height + y, in the paragraphs after the header
        mov     ax, x
        mov     cx, word ptr cs:cs_bitmap_height
        mul     cx
        add     ax, y
        mov     di, ax
        mov     ax, bitmap_seg
        inc     ax
        mov     es, ax

        ; From the font (DS): DX = the glyph's width, its columns; the next character's x
        mov     ax, x
        mov     word ptr cs:cs_x, ax
        mov     ax, word ptr _fonts_seg
        mov     ds, ax
        sub     bx, FONT_FIRST_CHAR
        mov     dl, byte ptr [bx+FONT_WIDTHS]
        xor     dh, dh
        mov     ax, word ptr ds:[FONT_CHAR_GAP]
        add     ax, dx
        add     ax, word ptr cs:cs_x
        mov     word ptr cs:cs_next_x, ax

        ; DS:SI = the glyph
        shl     bx, 1
        mov     si, word ptr [bx+FONT_GLYPHS]
cb_column:
        ; A column: keep its top
        mov     word ptr cs:cs_column_top, di
cb_next_byte:
        ; Next byte of the column: 80h ends it, 81h-FFh skips byte & 7Fh pixels
        lodsb
        cmp     al, 0
        jns     cb_run
        cmp     al, GLYPH_END
        je      cb_column_done
        and     ax, GLYPH_SKIP_ROWS
        add     di, ax
        jmp     short cb_next_byte
cb_run:
        ; A run: byte >> 4 pixels in the current colour of index byte & 0Fh, down the column
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, GLYPH_INDEX
        mov     al, byte ptr [bx+FONT_COLORS]
        rep stosb
        jmp     short cb_next_byte
cb_column_done:
        ; Next column: a height on from this one's top; until every column is drawn
        mov     di, word ptr cs:cs_column_top
        add     di, word ptr cs:cs_bitmap_height
        dec     dx
        jne     cb_column
cb_done:
        mov     ax, word ptr cs:cs_next_x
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
; drawn in current colour 0 like the others.
;
; It goes column by column, each column into one plane, stepping a row (VGA_ROW_BYTES) down for
; each pixel.
;
; Takes DS:SI = the glyph's columns, DS = the font's segment (current colours at DS:0),
; ES = segment of the screen row of the glyph's top, BX = x of its left column, DX = its number
; of columns. Assumes the direction flag clear. Returns nothing, with SI past the glyph.
; Changes AX, BX, CX, DX, DI and cs_columns_left. Leaves the sequencer's index at SC_MAP_MASK
; and the map mask at the plane after the last column's.
_VGA_Write_Glyph PROC FAR
        mov     word ptr cs:cs_columns_left, dx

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
        je      wg_plane_set
        mov     cx, bx
wg_shift_plane:
        shl     ah, 1
        loop    wg_shift_plane
wg_plane_set:
        ; Write only to x's plane; DX keeps the column's top
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di
wg_next_byte:
        ; Next byte of the column: a skip or the column's end if bit 7 is set
        lodsb
        cmp     al, 0
        js      wg_skip

        ; A run: CX = byte >> 4 pixels in the current colour of index byte & 0Fh
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, GLYPH_INDEX
        mov     al, byte ptr [bx+FONT_COLORS]
wg_run_pixel:
        ; Draw the run down the column, one row apart
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    wg_run_pixel
        jmp     short wg_next_byte
wg_skip:
        ; A skip: move byte & 7Fh rows down (DI += n * VGA_ROW_BYTES); 80h ends the column
        and     al, GLYPH_SKIP_ROWS
        je      wg_column_done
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
        jmp     short wg_next_byte
wg_column_done:
        ; Next column: back to the top, next plane; after plane 3, plane 0 of the next byte
        mov     di, dx
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      wg_next_plane_set
        mov     ah, SC_MAP_PLANE0
        inc     di
wg_next_plane_set:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Until every column is drawn
        dec     word ptr cs:cs_columns_left
        jne     wg_next_byte
        ret
_VGA_Write_Glyph ENDP

; VGA_Write_Glyph_Transparent (far, called from Draw_Char_Transparent with its inputs in registers)
;
; Writes a glyph to video memory in unchained mode, leaving the pixels of colour index 0 as they
; are.
;
; VGA_Write_Glyph with a transparent background. Only a run's first pixel of index 0 is passed
; over, though: the rest of such a run is written in colour (run << 4), the run's own byte (the
; LATENT BUG below).
;
; Takes DS:SI = the glyph's columns, DS = the font's segment (current colours at DS:0),
; ES = segment of the screen row of the glyph's top, BX = x of its left column, DX = its number
; of columns. Assumes the direction flag clear. Returns nothing, with SI past the glyph.
; Changes AX, BX, CX, DX, DI and cs_columns_left. Leaves the sequencer's index at SC_MAP_MASK
; and the map mask at the plane after the last column's.
_VGA_Write_Glyph_Transparent PROC FAR
        mov     word ptr cs:cs_columns_left, dx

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
        je      wgt_plane_set
        mov     cx, bx
wgt_shift_plane:
        shl     ah, 1
        loop    wgt_shift_plane
wgt_plane_set:
        ; Write only to x's plane; DX keeps the column's top
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di
wgt_next_byte:
        ; Next byte of the column: a skip or the column's end if bit 7 is set
        lodsb
        cmp     al, 0
        js      wgt_skip

        ; A run: CX = byte >> 4 pixels in the current colour of index byte & 0Fh; index 0
        ; is transparent
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, GLYPH_INDEX
        je      wgt_transparent
        mov     al, byte ptr [bx+FONT_COLORS]
wgt_run_pixel:
        ; Draw the run down the column, one row apart
        stosb
        add     di, VGA_ROW_BYTES - 1
        loop    wgt_run_pixel
        jmp     short wgt_next_byte
wgt_transparent:
        ; Index 0: pass over a pixel, a row down
        add     di, VGA_ROW_BYTES
        loop    wgt_run_pixel                   ; LATENT BUG: a run of colour index 0 longer than a
                                                ; pixel would streak the shadow or outline of styled
                                                ; text in DAC entry (length << 4) below its first
                                                ; pixel. This loop goes back to wgt_run_pixel, not
                                                ; to wgt_transparent, so after one pixel it stores
                                                ; AL, still the run's own byte, for the rest; the
                                                ; fonts mark their glyphs' transparent stretches
                                                ; with skips, so no such run reaches it
        jmp     short wgt_next_byte
wgt_skip:
        ; A skip: move byte & 7Fh rows down (DI += n * VGA_ROW_BYTES); 80h ends the column
        and     al, GLYPH_SKIP_ROWS
        je      wgt_column_done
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
        jmp     short wgt_next_byte
wgt_column_done:
        ; Next column: back to the top, next plane; after plane 3, plane 0 of the next byte
        mov     di, dx
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      wgt_next_plane_set
        mov     ah, SC_MAP_PLANE0
        inc     di
wgt_next_plane_set:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Until every column is drawn
        dec     word ptr cs:cs_columns_left
        jne     wgt_next_byte
        ret
_VGA_Write_Glyph_Transparent ENDP

; int far Get_String_Width(char *text)
;
; Returns the width in pixels of text in the current font: the widths of its characters 20h-7Dh
; plus the font's gap between each two.
;
; text is near, in DS. It stops at 0 and at the text codes 0Dh, 14h, 15h, 19h and 1Dh (new line,
; end, tab) and passes over every other character, with no width. Since it adds a gap after each
; character and takes one back at the end, an empty string gives minus the gap.
;
; Takes text on the stack. Returns the width in AX. Changes BX, CX and DX; saves ES, DS, SI and
; DI.
_Get_String_Width PROC FAR
        ARG     text:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     si, text

        ; CX = the gap between characters, DX = the width so far; BH and AH stay 0 so that
        ; BX and AX hold a byte
        mov     ax, word ptr _fonts_seg
        mov     es, ax
        mov     bx, FONT_CHAR_GAP
        mov     cx, word ptr es:[bx]
        mov     dx, 0
        mov     bh, 0
        mov     ah, 0
sw_next_char:
        ; Characters 20h-7Dh add their width and a gap; 7Eh and up are passed over
        lodsb
        sub     al, FONT_FIRST_CHAR
        js      sw_control
        cmp     al, FONT_END_CHAR - FONT_FIRST_CHAR
        jns     sw_next_char
        mov     bl, al
        mov     al, byte ptr es:[bx+FONT_WIDTHS]
        add     dx, ax
        add     dx, cx
        jmp     short sw_next_char
sw_control:
        ; Below 20h (and 0A0h and up): stop at 0 and the codes that end the line or the
        ; text, pass over the others
        add     al, FONT_FIRST_CHAR
        je      sw_done
        cmp     al, TEXT_NEW_LINE
        je      sw_done
        cmp     al, TEXT_NEW_LINE_2
        je      sw_done
        cmp     al, TEXT_END
        je      sw_done
        cmp     al, TEXT_TAB
        je      sw_done
        cmp     al, TEXT_TAB_2
        je      sw_done
        jmp     short sw_next_char
sw_done:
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

; void far Draw_Clipped_Glyph(int x, int y, int glyph, int skip_cols, int cols, int first_row, int end_row)
;
; Draws the part of a character of the current font that lies inside the clip window, for
; Draw_Clipped_Char, with colour index 0 drawn in current colour 0.
;
; Of glyph (the character less 20h) it draws columns skip_cols to skip_cols + cols - 1 and rows
; first_row to end_row - 1 on the page that draw_page_seg points at, the first of them at (x, y),
; through VGA_Write_Clipped_Glyph.
;
; Takes x, y, glyph, skip_cols, cols, first_row and end_row on the stack. Returns nothing.
; Assumes the direction flag clear. Changes AX, BX, CX and DX; saves ES, DS, SI and DI. Leaves
; the sequencer's index at SC_MAP_MASK.
_Draw_Clipped_Glyph PROC FAR
        ARG     x:WORD, y:WORD, glyph:WORD, skip_cols:WORD, cols:WORD, first_row:WORD, end_row:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        push    ds                              ; DGROUP, again, for after the font

        ; ES = segment of screen row y: draw_page_seg + y * 5 paragraphs
        mov     ax, y
        mov     cx, ax
        shl     ax, 1
        shl     ax, 1
        add     ax, cx
        add     ax, word ptr _draw_page_seg
        mov     es, ax

        ; DS:SI = the glyph in the font
        mov     bx, glyph
        mov     cx, skip_cols
        mov     ax, word ptr _fonts_seg
        mov     ds, ax
        shl     bx, 1
        mov     si, word ptr [bx+FONT_GLYPHS]

        ; Pass over the columns left of the window, each up to its end byte 80h
        cmp     cx, 0
        je      cg_draw
cg_pass_byte:
        lodsb
        cmp     al, GLYPH_END
        jne     cg_pass_byte
        loop    cg_pass_byte
cg_draw:
        ; Back to DGROUP for fonts_seg; draw the columns and rows asked for
        pop     ds
        mov     dx, cols
        mov     bx, x
        mov     ax, first_row
        mov     cx, end_row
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
; Writes part of a glyph to video memory in unchained mode: its next DX columns, and of each only
; rows AX to CX - 1.
;
; Each column is first unpacked into cs_column, which starts as CLIP_TRANSPARENT (FFh) down to
; row CX, and then its rows from AX on go down one plane, the FFh bytes left out. Colour index 0
; is drawn, in current colour 0; a current colour of DAC entry FFh cannot be drawn. A column must
; be no taller than cs_column's 80 bytes.
;
; Takes DS:SI = the glyph's first column drawn, DS = the font's segment (current colours at
; DS:0), ES = segment of the screen row of the first row drawn, BX = x of the first column,
; DX = columns, AX = first glyph row drawn, CX = glyph row to stop before. Assumes the direction
; flag clear. Returns nothing, with SI past the last column drawn. Changes AX, BX, CX, DX, DI,
; cs_first_row, cs_end_row, cs_rows, cs_columns_left, cs_row_seg and cs_column; ES ends as it was
; given. Leaves the sequencer's index at SC_MAP_MASK and the map mask at the plane after the last
; column's.
_VGA_Write_Clipped_Glyph PROC FAR
        ; Keep the rows, the column count and the destination in the code segment
        mov     word ptr cs:cs_first_row, ax
        mov     word ptr cs:cs_end_row, cx
        sub     cx, ax
        mov     word ptr cs:cs_rows, cx
        mov     word ptr cs:cs_columns_left, dx
        mov     ax, es
        mov     word ptr cs:cs_row_seg, ax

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
        je      wcg_plane_set
        mov     cx, bx
wcg_shift_plane:
        shl     ah, 1
        loop    wcg_shift_plane
wcg_plane_set:
        ; Write only to x's plane; DX keeps the column's top
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di
wcg_column:
        ; Clear the column buffer (CS:cs_column) to transparent, down to the last row drawn
        mov     bx, cs
        mov     es, bx
        mov     di, offset cs_column
        mov     cx, word ptr cs:cs_end_row
        mov     al, CLIP_TRANSPARENT
        rep stosb
        mov     di, offset cs_column
wcg_next_byte:
        ; Unpack the column: next byte, a skip or the column's end if bit 7 is set
        lodsb
        cmp     al, 0
        js      wcg_skip

        ; A run: byte >> 4 pixels in the current colour of index byte & 0Fh
        mov     cl, al
        xor     ch, ch
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        shr     cx, 1
        mov     bl, al
        and     bx, GLYPH_INDEX
        mov     al, byte ptr [bx+FONT_COLORS]
        rep stosb
        jmp     short wcg_next_byte
wcg_column_unpacked:
        ; Column unpacked: copy its rows from the first drawn (DS:SI) into the plane, from the
        ; column's top on screen (ES:DI); the font's place is kept on the stack
        push    ds
        push    si
        mov     bx, word ptr cs:cs_row_seg
        mov     es, bx
        mov     di, dx
        mov     bx, cs
        mov     ds, bx
        mov     si, offset cs_column
        add     si, word ptr cs:cs_first_row
        mov     cx, word ptr cs:cs_rows
wcg_copy_pixel:
        ; Write the pixel unless it is transparent; either way go a row down
        lodsb
        inc     di
        cmp     al, CLIP_TRANSPARENT
        je      wcg_pixel_done
        dec     di
        stosb
wcg_pixel_done:
        add     di, VGA_ROW_BYTES - 1
        loop    wcg_copy_pixel

        ; Next column: back to the top, next plane; after plane 3, plane 0 of the next byte
        mov     di, dx
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      wcg_next_plane_set
        mov     ah, SC_MAP_PLANE0
        inc     di
wcg_next_plane_set:
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al
        mov     dx, di

        ; Back to the font; until every column is drawn
        pop     si
        pop     ds
        dec     word ptr cs:cs_columns_left
        jne     wcg_column
        ret
wcg_skip:
        ; A skip leaves byte & 7Fh rows transparent; 80h ends the column
        and     al, GLYPH_SKIP_ROWS
        je      wcg_column_unpacked
        mov     cx, ax
        xor     ch, ch
        add     di, cx
        jmp     short wcg_next_byte
_VGA_Write_Clipped_Glyph ENDP

FONT_TEXT ENDS
        END

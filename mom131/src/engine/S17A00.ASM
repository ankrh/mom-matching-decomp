; Segment at file offset 0x17A00, written in assembly (ASSEMBLY.md: TASM segments).
; Whole-degree trigonometry by table (Vector_Angle the angle of a vector, Scale_By_Cosine and Scale_By_Sine
; a length times its cosine and sine), and the drawing of a bitmap mapped onto a four-sided shape
; on the off-screen page of the unchained 256-colour screen (Draw_Quad_Strip, and Draw_Quad_Remap_Strip, which
; also draws colours E8h-FFh as remaps of the pixels beneath, for remap pictures), for Draw_Bitmap_Quad.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _draw_page_seg:WORD                    ; segment of the page drawn to
        PUBLIC  _quad_plane_masks
        db      0, 0                            ; unused
_quad_plane_masks db      SC_MAP_PLANE0, SC_MAP_PLANE1, SC_MAP_PLANE2, SC_MAP_PLANE3 ; planes 0 to 3
        EXTRN   _remap_tables_seg:WORD                    ; segment of the 24 colour-remap tables, 256 bytes each
_DATA   ENDS

S17A00_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:S17A00_TEXT, DS:DGROUP
        PUBLIC  _Vector_Angle, _Arctangent_Degrees, _Scale_By_Cosine, _Scale_By_Sine, _Draw_Quad_Strip
        PUBLIC  _Draw_Quad_Remap_Strip

; Tables of the angle routines, which read them with DS = CS
L17A06 LABEL BYTE                               ; tan 0-21 degrees * 256, bytes
        db      0, 4, 8, 0Dh, 11h, 16h, 1Ah
        db      1Fh, 23h, 28h, 2Dh, 31h, 36h, 3Bh, 3Fh
        db      44h, 49h, 4Eh, 53h, 58h, 5Dh, 62h
L17A1C LABEL BYTE                               ; tan 22-44 degrees * 256, bytes
        db      67h
        db      6Ch, 71h, 77h, 7Ch, 82h, 88h, 8Dh, 93h
        db      99h, 9Fh, 0A6h, 0ACh, 0B3h, 0B9h, 0C0h, 0C8h
        db      0CFh, 0D6h, 0DEh, 0E6h, 0EEh, 0F7h
L17A33 LABEL BYTE                               ; sin 0-89 degrees * 65536, words
        db      0, 0, 77h, 4, 0EFh, 8, 65h, 0Dh
        db      0DBh, 11h, 4Fh, 16h, 0C2h, 1Ah, 32h, 1Fh
        db      0A0h, 23h, 0Ch, 28h, 74h, 2Ch, 0D8h, 30h
        db      39h, 35h, 96h, 39h, 0EEh, 3Dh, 42h, 42h
        db      90h, 46h, 0D8h, 4Ah, 1Bh, 4Fh, 58h, 53h
        db      8Eh, 57h, 0BEh, 5Bh, 0E6h, 5Fh, 7, 64h
        db      1Fh, 68h, 30h, 6Ch, 39h, 70h, 38h, 74h
        db      2Fh, 78h, 1Ch, 7Ch, 0, 80h, 0D9h, 83h
        db      0A8h, 87h, 6Dh, 8Bh, 27h, 8Fh, 0D5h, 92h
        db      79h, 96h, 10h, 9Ah, 9Ch, 9Dh, 1Bh, 0A1h
        db      8Dh, 0A4h, 0F3h, 0A7h, 4Ch, 0ABh, 97h, 0AEh
        db      0D5h, 0B1h, 5, 0B5h, 26h, 0B8h, 3Ah, 0BBh
        db      3Eh, 0BEh, 34h, 0C1h, 1Bh, 0C4h, 0F3h, 0C6h
        db      0BBh, 0C9h, 73h, 0CCh, 1Bh, 0CFh, 0B4h, 0D1h
        db      3Bh, 0D4h, 0B3h, 0D6h, 19h, 0D9h, 6Fh, 0DBh
        db      0B3h, 0DDh, 0E7h, 0DFh, 8, 0E2h, 19h, 0E4h
        db      17h, 0E6h, 3, 0E8h, 0DEh, 0E9h, 0A6h, 0EBh
        db      5Bh, 0EDh, 0FFh, 0EEh, 8Fh, 0F0h, 0Dh, 0F2h
        db      78h, 0F3h, 0D0h, 0F4h, 15h, 0F6h, 46h, 0F7h
        db      65h, 0F8h, 70h, 0F9h, 67h, 0FAh, 4Bh, 0FBh
        db      1Ch, 0FCh, 0D9h, 0FCh, 82h, 0FDh, 17h, 0FEh
        db      99h, 0FEh, 6, 0FFh, 60h, 0FFh, 0A6h, 0FFh
        db      0D8h, 0FFh, 0F6h, 0FFh
L17AE7 LABEL BYTE                               ; tan 45-66 degrees * 256, words
        db      0, 1, 9, 1
        db      12h, 1, 1Ch, 1, 26h, 1, 31h, 1
        db      3Ch, 1, 47h, 1, 53h, 1, 60h, 1
        db      6Dh, 1, 7Bh, 1, 8Ah, 1, 99h, 1
        db      0AAh, 1, 0BBh, 1, 0CDh, 1, 0E1h, 1
        db      0F6h, 1, 0Ch, 2, 24h, 2, 3Eh, 2
L17B13 LABEL BYTE                               ; tan 67-89 degrees * 256, words
        db      5Bh, 2, 79h, 2, 9Ah, 2, 0BFh, 2
        db      0E7h, 2, 13h, 3, 45h, 3, 7Ch, 3
        db      0BBh, 3, 2, 4, 54h, 4, 0B4h, 4
        db      25h, 5, 0ABh, 5, 50h, 6, 1Dh, 7
        db      25h, 8, 83h, 9, 6Eh, 0Bh, 4Dh, 0Eh
        db      15h, 13h, 0A3h, 1Ch, 4Dh, 39h
L17B41 LABEL BYTE                               ; cos 1-90 degrees * 65536, words
        db      0F6h, 0FFh
        db      0D8h, 0FFh, 0A6h, 0FFh, 60h, 0FFh, 6, 0FFh
        db      98h, 0FEh, 17h, 0FEh, 82h, 0FDh, 0D9h, 0FCh
        db      1Ch, 0FCh, 4Bh, 0FBh, 67h, 0FAh, 70h, 0F9h
        db      65h, 0F8h, 46h, 0F7h, 15h, 0F6h, 0D0h, 0F4h
        db      78h, 0F3h, 0Dh, 0F2h, 8Fh, 0F0h, 0FFh, 0EEh
        db      5Bh, 0EDh, 0A6h, 0EBh, 0DEh, 0E9h, 3, 0E8h
        db      17h, 0E6h, 18h, 0E4h, 8, 0E2h, 0E7h, 0DFh
        db      0B3h, 0DDh, 6Fh, 0DBh, 19h, 0D9h, 0B3h, 0D6h
        db      3Bh, 0D4h, 0B3h, 0D1h, 1Bh, 0CFh, 73h, 0CCh
        db      0BBh, 0C9h, 0F2h, 0C6h, 1Bh, 0C4h, 34h, 0C1h
        db      3Eh, 0BEh, 39h, 0BBh, 26h, 0B8h, 4, 0B5h
        db      0D5h, 0B1h, 97h, 0AEh, 4Ch, 0ABh, 0F3h, 0A7h
        db      8Dh, 0A4h, 1Bh, 0A1h, 9Bh, 9Dh, 10h, 9Ah
        db      78h, 96h, 0D5h, 92h, 27h, 8Fh, 6Dh, 8Bh
        db      0A8h, 87h, 0D9h, 83h, 0FFh, 7Fh, 1Ch, 7Ch
        db      2Fh, 78h, 38h, 74h, 38h, 70h, 30h, 6Ch
        db      1Fh, 68h, 6, 64h, 0E6h, 5Fh, 0BDh, 5Bh
        db      8Eh, 57h, 58h, 53h, 1Bh, 4Fh, 0D8h, 4Ah
        db      8Fh, 46h, 41h, 42h, 0EEh, 3Dh, 96h, 39h
        db      39h, 35h, 0D8h, 30h, 73h, 2Ch, 0Bh, 28h
        db      0A0h, 23h, 32h, 1Fh, 0C2h, 1Ah, 4Fh, 16h
        db      0DBh, 11h, 65h, 0Dh, 0EEh, 8, 77h, 4
        db      0, 0

; int far Vector_Angle(int dx, int dy)
;
; Game logic: the angle of the vector (dx [bp+6], dy [bp+8]) in whole degrees, 0 along +x and
; 90 along +y, by Arctangent_Degrees on |dy| / |dx| and the quadrant's signs. Returns AX = 0-359, or 360
; for a slightly negative dy (an angle that rounds down to 0 below the axis). |dy| must be below
; 256 * |dx| unless dx is 0, or Arctangent_Degrees's divide overflows (callers halve large deltas).
; Changes BX, CX, DX and the flags; saves SI, DI, ES and DS.
_Vector_Angle PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     bx, word ptr [bp+6]
        mov     ax, word ptr [bp+8]
        cmp     bx, 0
        js      L17C27
        cmp     ax, 0
        jns     L17C1E
        neg     ax
        call    _Arctangent_Degrees
        mov     bx, 168h
        sub     bx, ax
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17C1E:
        call    _Arctangent_Degrees
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17C27:
        cmp     ax, 0
        jns     L17C3C
        neg     ax
        neg     bx
        call    _Arctangent_Degrees
        add     ax, 0B4h
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17C3C:
        neg     bx
        call    _Arctangent_Degrees
        mov     bx, 0B4h
        sub     bx, ax
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Vector_Angle ENDP

; Arctangent_Degrees (near; AX = y, BX = x, both unsigned)
;
; Game logic: the arctangent of y / x in whole degrees, for Vector_Angle. Divides y * 256 by x for
; the tangent in 8.8 fixed point and returns AX = the largest angle 0-90 whose tangent in the
; tables above does not exceed it; x = 0 gives 90. A tangent of F7h-FFh gives 43 rather than 44. y must be below
; 256 * x, or the divide overflows (INT 0). Changes BX, CX, DX and the flags; saves SI, DI, ES
; and DS (it points DS at the code segment, ES at the caller's DS, while it searches).
_Arctangent_Degrees PROC NEAR
        push    es
        push    ds
        push    si
        push    di
        xor     dh, dh
        mov     dl, ah
        mov     ah, al
        xor     al, al
        cmp     bx, 0
        je      L17CC4
        div     bx
        mov     bx, ax
        mov     ax, ds
        mov     es, ax
        mov     ax, cs
        mov     ds, ax
        cmp     bh, 0
        jne     L17CAD
        cmp     bl, 67h
        jb      L17C91
        mov     si, offset L17A1C
        mov     cx, 17h
        mov     di, 16h
L17C7E:
        lodsb
        cmp     bl, al
        jb      L17C89
        inc     di
        loop    L17C7E
        mov     di, 2Ch
L17C89:
        dec     di
        mov     ax, di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17C91:
        mov     si, offset L17A06
        mov     cx, 16h
        mov     di, 0
L17C9A:
        lodsb
        cmp     bl, al
        jb      L17CA5
        inc     di
        loop    L17C9A
        mov     di, 16h
L17CA5:
        dec     di
        mov     ax, di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17CAD:
        cmp     bx, 25Bh
        jb      L17CD7
        mov     si, offset L17B13
        mov     cx, 17h
        mov     di, 0
L17CBC:
        lodsw
        cmp     bx, ax
        jb      L17CCC
        inc     di
        loop    L17CBC
L17CC4:
        mov     ax, 5Ah
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17CCC:
        dec     di
        mov     ax, di
        add     ax, 43h
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17CD7:
        mov     si, offset L17AE7
        mov     cx, 16h
        mov     di, 0
L17CE0:
        lodsw
        cmp     bx, ax
        jb      L17CF0
        inc     di
        loop    L17CE0
        mov     ax, 42h
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
L17CF0:
        dec     di
        mov     ax, di
        add     ax, 2Dh
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_Arctangent_Degrees ENDP

; int far Scale_By_Cosine(int angle, int length)
;
; Game logic: length ([bp+8], signed) times the cosine of angle ([bp+6], degrees 0-360). Folds
; the angle into 0-90 and the sign of its quadrant, multiplies |length| by the cosine table's
; 0.16 fixed-point entry and keeps the high word, so the result rounds toward 0; angle 0 gives
; length itself. Returns AX. Changes BX, CX, DX and the flags; saves SI, DI, ES and DS.
_Scale_By_Cosine PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     bx, word ptr [bp+8]
        mov     dx, 0
        mov     ax, word ptr [bp+6]
        cmp     ax, 5Bh
        js      L17D3A
        cmp     ax, 0B5h
        js      L17D2D
        cmp     ax, 10Fh
        js      L17D24
        mov     cx, 168h
        sub     cx, ax
        mov     ax, cx
        jmp     short L17D3A
        db      90h
L17D24:
        sub     ax, 0B4h
        mov     dx, 1
        jmp     short L17D3A
        db      90h
L17D2D:
        mov     cx, 0B4h
        sub     cx, ax
        mov     ax, cx
        mov     dx, 1
        jmp     short L17D3A
        db      90h
L17D3A:
        mov     cx, dx
        mov     si, ax
        cmp     si, 0
        je      L17D7A
        dec     si
        shl     si, 1
        mov     ax, cs
        mov     ds, ax
        add     si, offset L17B41
        lodsw
        cmp     bx, 0
        js      L17D65
        mul     bx
        mov     ax, dx
        cmp     cx, 0
        je      L17D5F
        neg     ax
L17D5F:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17D65:
        neg     bx
        mul     bx
        mov     ax, dx
        neg     ax
        cmp     cx, 0
        je      L17D5F
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17D7A:
        mov     ax, bx
        cmp     cx, 0
        je      L17D5F
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Scale_By_Cosine ENDP

; int far Scale_By_Sine(int angle, int length)
;
; Game logic: length ([bp+8], signed) times the sine of angle ([bp+6], degrees 0-360), as
; Scale_By_Cosine does for the cosine, from the sine table; a folded angle of 90 gives length itself.
; Returns AX. Changes BX, CX, DX and the flags; saves SI, DI, ES and DS. The variables of
; Draw_Quad_Strip and Draw_Quad_Remap_Strip follow its code.
_Scale_By_Sine PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di
        mov     bx, word ptr [bp+8]
        mov     dx, 0
        mov     ax, word ptr [bp+6]
        cmp     ax, 5Bh
        js      L17DC8
        cmp     ax, 0B5h
        js      L17DBE
        cmp     ax, 10Fh
        js      L17DB5
        mov     cx, 168h
        sub     cx, ax
        mov     ax, cx
        mov     dx, 1
        jmp     short L17DC8
        db      90h
L17DB5:
        sub     ax, 0B4h
        mov     dx, 1
        jmp     short L17DC8
        db      90h
L17DBE:
        mov     cx, 0B4h
        sub     cx, ax
        mov     ax, cx
        jmp     short L17DC8
        db      90h
L17DC8:
        mov     cx, dx
        mov     si, ax
        cmp     si, 5Ah
        je      L17E07
        shl     si, 1
        mov     ax, cs
        mov     ds, ax
        add     si, offset L17A33
        lodsw
        cmp     bx, 0
        js      L17DF2
        mul     bx
        mov     ax, dx
        cmp     cx, 0
        je      L17DEC
        neg     ax
L17DEC:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17DF2:
        neg     bx
        mul     bx
        mov     ax, dx
        neg     ax
        cmp     cx, 0
        je      L17DEC
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
L17E07:
        mov     ax, word ptr [bp+8]
        cmp     cx, 0
        je      L17DEC
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

; Variables in the code segment, which Draw_Quad_Strip and Draw_Quad_Remap_Strip use while DS points at the
; bitmap. The fractions are in 1/256: a step adds its fraction to a byte and, when the byte
; carries, its whole amount
L17E17 LABEL BYTE
        db      0, 0                            ; page offset fraction, per column
L17E19 LABEL BYTE
        db      0, 0                            ; column height in rows, 8.8 fixed point
L17E1B LABEL BYTE
        db      0, 0                            ; bitmap fraction 2, per column
L17E1D LABEL BYTE
        db      0, 0, 0, 0, 0, 0                ; bitmap fraction 1, per column (low word used)
L17E23 LABEL BYTE
        db      0, 0                            ; row_src_frac1
L17E25 LABEL BYTE
        db      0, 0                            ; row_src_extra1
L17E27 LABEL BYTE
        db      0, 0                            ; row_src_frac2
L17E29 LABEL BYTE
        db      0, 0                            ; row_src_extra2
L17E2B LABEL BYTE
        db      0, 0                            ; row_src_step
L17E2D LABEL BYTE
        db      0, 0                            ; columns still to skip, counted below 0
L17E2F LABEL BYTE
        db      0, 0                            ; clip_lo
L17E31 LABEL BYTE
        db      0, 0                            ; clip_hi
_Scale_By_Sine ENDP

cs_dst_frac     EQU     <word ptr cs:L17E17>
cs_rows         EQU     <word ptr cs:L17E19>
cs_src_frac2    EQU     <word ptr cs:L17E1B>
cs_src_frac1    EQU     <word ptr cs:L17E1D>
cs_row_frac1    EQU     <word ptr cs:L17E23>
cs_row_extra1   EQU     <word ptr cs:L17E25>
cs_row_frac2    EQU     <word ptr cs:L17E27>
cs_row_extra2   EQU     <word ptr cs:L17E29>
cs_row_step     EQU     <word ptr cs:L17E2B>
cs_skip         EQU     <word ptr cs:L17E2D>
cs_clip_lo      EQU     <word ptr cs:L17E2F>
cs_clip_hi      EQU     <word ptr cs:L17E31>

; Stack slots of Draw_Quad_Strip and Draw_Quad_Remap_Strip, after their push bp; mov bp, sp
; (far call: [bp+2] return offset, [bp+4] return segment)
dst_x           EQU     <word ptr [bp+6]>       ; screen column of the first column
dst_y           EQU     <word ptr [bp+8]>       ; screen row of the first column's top
dst_columns     EQU     <word ptr [bp+0Ah]>     ; columns to step through, counted down here
dst_rows        EQU     <word ptr [bp+0Ch]>     ; first column's height in rows (low byte)
col_rows_step   EQU     <word ptr [bp+0Eh]>     ; height change per column, in 1/256 rows
col_dst_step    EQU     <word ptr [bp+10h]>     ; page offset step of a column's top, per column
col_dst_frac    EQU     <word ptr [bp+12h]>     ; ... its fraction, which adds col_dst_extra
col_dst_extra   EQU     <word ptr [bp+14h]>
src_off         EQU     <word ptr [bp+16h]>     ; the bitmap's first pixel: offset
src_seg         EQU     <word ptr [bp+18h]>     ; the bitmap's first pixel: segment
col_src_step    EQU     <word ptr [bp+1Ah]>     ; bitmap step of a column's start, per column
col_src_frac1   EQU     <word ptr [bp+1Ch]>     ; ... a fraction, which adds col_src_extra1
col_src_extra1  EQU     <word ptr [bp+1Eh]>
col_src_frac2   EQU     <word ptr [bp+20h]>     ; ... a fraction, which adds col_src_extra2
col_src_extra2  EQU     <word ptr [bp+22h]>
row_src_step    EQU     <word ptr [bp+24h]>     ; bitmap step per row down
row_src_frac1   EQU     <word ptr [bp+26h]>     ; ... a fraction, which adds row_src_extra1
row_src_extra1  EQU     <word ptr [bp+28h]>
row_src_frac2   EQU     <word ptr [bp+2Ah]>     ; ... a fraction, which adds row_src_extra2
row_src_extra2  EQU     <word ptr [bp+2Ch]>
skip_columns    EQU     <word ptr [bp+2Eh]>     ; columns stepped through but not drawn
clip_lo         EQU     <word ptr [bp+30h]>     ; page offset bounds, see Draw_Quad_Strip
clip_hi         EQU     <word ptr [bp+32h]>

; void far Draw_Quad_Strip(int x, int y, int columns, int rows, int col_rows_step, int col_dst_step,
;                    int col_dst_frac, int col_dst_extra, unsigned src_off, unsigned src_seg,
;                    int col_src_step, int col_src_frac1, int col_src_extra1,
;                    int col_src_frac2, int col_src_extra2, int row_src_step,
;                    int row_src_frac1, int row_src_extra1, int row_src_frac2,
;                    int row_src_extra2, int skip_columns, unsigned clip_lo, unsigned clip_hi)
;
; Draws one strip of a picture mapped onto a four-sided shape (scaled, sheared or turned) on the
; page at segment draw_page_seg, one screen column at a time from column x ([bp+6]) rightwards,
; for columns ([bp+0Ah]) columns. The first column's top is at row y ([bp+8]) and it is rows
; ([bp+0Ch]) rows high. Each row down reads the bitmap at src_seg:SI ([bp+18h], from src_off
; [bp+16h]) and moves SI by the row steps ([bp+24h]-[bp+2Ch]); each column right moves the
; column's top on the page and its start in the bitmap by the column steps ([bp+10h]-[bp+14h],
; [bp+1Ah]-[bp+22h]) and its height by col_rows_step / 256 ([bp+0Eh]). A step's fraction is in 1/256 and
; adds its extra amount each time it carries; the column fractions start at one half. Colour 0
; is transparent. A pixel is written only where clip_lo ([bp+30h]) <= its page offset + 1 <
; clip_hi ([bp+32h]). The first skip_columns ([bp+2Eh]) columns are stepped through but not
; drawn. A column less than 1 row high draws 65536.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and columns ([bp+0Ah], to 0); saves SI,
; DI, ES and DS. Expects the direction flag clear. Leaves the sequencer's index at SC_MAP_MASK
; and the map mask at the last drawn column's plane.
_Draw_Quad_Strip PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; Keep the skip, clip and row steps in the code segment, which the column loop reads
        ; while DS points at the bitmap
        mov     ax, skip_columns
        mov     cs_skip, ax
        mov     ax, clip_lo
        mov     cs_clip_lo, ax
        mov     ax, clip_hi
        mov     cs_clip_hi, ax
        mov     ax, row_src_frac1
        mov     cs_row_frac1, ax
        mov     ax, row_src_extra1
        mov     cs_row_extra1, ax
        mov     ax, row_src_frac2
        mov     cs_row_frac2, ax
        mov     ax, row_src_extra2
        mov     cs_row_extra2, ax
        mov     ax, row_src_step
        mov     cs_row_step, ax

        ; Point the sequencer at the map mask; each column writes its plane to SC_DATA
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; ES:DI = pixel (x, y) of the page: draw_page_seg:(y * 80 + x / 4)
        mov     ax, word ptr _draw_page_seg
        mov     es, ax
        mov     cx, dst_y
        mov     ax, cx
        shl     cx, 1
        shl     cx, 1
        add     cx, ax                          ; y * 5
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1                           ; y * 80
        mov     ax, dst_x
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        add     bx, cx
        mov     di, bx

        ; AH = the map mask bit of plane x mod 4
        and     ax, VGA_PLANES - 1
        mov     si, offset DGROUP:_quad_plane_masks
        add     si, ax
        lodsb
        mov     ah, al

        ; SI = the bitmap's first pixel; the fractions start at one half, to round, and the
        ; height becomes 8.8 fixed point
        mov     si, src_off
        mov     cs_dst_frac, 80h
        mov     cs_src_frac2, 80h
        mov     cs_src_frac1, 80h
        mov     cx, dst_rows
        mov     ch, cl
        xor     cl, cl
        mov     cs_rows, cx

        ; Next column: keep its top on the page and its start in the bitmap
L17ECC:
        push    di
        push    si

        ; Draw it only once skip_columns columns have gone by
        cmp     cs_skip, 0
        jns     L17F33

        ; CX = the column's rows, the height's whole part
        mov     cx, cs_rows
        mov     cl, ch
        xor     ch, ch

        ; Write to this column's plane only
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; DS = the bitmap; DX and BX gather the row steps' fractions
        mov     dx, src_seg
        mov     ds, dx
        mov     dx, 0
        mov     bx, 0

        ; Copy the bitmap's pixel unless it is colour 0 or outside the clip, which is compared
        ; with the page offset + 1
L17EF0:
        lodsb
        dec     si                              ; read only: the row steps move SI
        inc     di
        cmp     al, 0
        je      L17F07
        cmp     di, cs_clip_lo
        jb      L17F07
        cmp     di, cs_clip_hi
        jae     L17F07
        dec     di
        stosb

        ; Down a row: DI (one past the pixel) to the next screen row, SI by the row step and
        ; each fraction's carry
L17F07:
        add     di, VGA_ROW_BYTES - 1
        add     si, cs_row_step
        add     dx, cs_row_frac2
        cmp     dh, 0
        je      L17F20
        xor     dh, dh
        add     si, cs_row_extra2
L17F20:
        add     bx, cs_row_frac1
        cmp     bh, 0
        je      L17F31
        xor     bh, bh
        add     si, cs_row_extra1
L17F31:
        loop    L17EF0

        ; Column done: back to its top and start, and DS to the data
L17F33:
        dec     cs_skip
        pop     si
        pop     di
        mov     cx, DGROUP
        mov     ds, cx

        ; Count the columns down, in the argument itself; return after the last
        dec     dst_columns
        je      L17FA9

        ; Move the next column's top on the page by its step and the fraction's carry
        add     di, col_dst_step
        mov     cx, cs_dst_frac
        add     cx, col_dst_frac
        cmp     ch, 0
        je      L17F59
        xor     ch, ch
        add     di, col_dst_extra
L17F59:
        mov     cs_dst_frac, cx

        ; Change its height
        mov     cx, cs_rows
        add     cx, col_rows_step
        mov     cs_rows, cx

        ; Move its start in the bitmap by the step and each fraction's carry
        add     si, col_src_step
        mov     cx, cs_src_frac2
        add     cx, col_src_frac2
        cmp     ch, 0
        je      L17F80
        xor     ch, ch
        add     si, col_src_extra2
L17F80:
        mov     cs_src_frac2, cx
        mov     cx, cs_src_frac1
        add     cx, col_src_frac1
        cmp     ch, 0
        je      L17F97
        xor     ch, ch
        add     si, col_src_extra1
L17F97:
        mov     cs_src_frac1, cx

        ; One screen column right: the next plane, after plane 3 plane 0 of the next byte
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L17FA6
        mov     ah, SC_MAP_PLANE0
        inc     di
L17FA6:
        jmp     near ptr L17ECC

L17FA9:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Draw_Quad_Strip ENDP

; void far Draw_Quad_Remap_Strip(int x, int y, int columns, int rows, int col_rows_step, int col_dst_step,
;                    int col_dst_frac, int col_dst_extra, unsigned src_off, unsigned src_seg,
;                    int col_src_step, int col_src_frac1, int col_src_extra1,
;                    int col_src_frac2, int col_src_extra2, int row_src_step,
;                    int row_src_frac1, int row_src_extra1, int row_src_frac2,
;                    int row_src_extra2, int skip_columns, unsigned clip_lo, unsigned clip_hi)
;
; Draws one strip of a picture mapped onto a four-sided shape as Draw_Quad_Strip does, its arguments at
; the same stack slots, but a colour E8h-FFh remaps the pixel beneath by colour-remap table
; (colour - E8h) at remap_tables_seg (shadows, tints), so each column also selects its plane for
; reading.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and columns ([bp+0Ah], to 0); saves SI,
; DI, ES and DS. Expects the direction flag clear. Leaves the graphics controller's index at
; GC_READ_MAP, the sequencer's at SC_MAP_MASK, and both at the last drawn column's plane.
_Draw_Quad_Remap_Strip PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; Keep the skip, clip and row steps in the code segment, which the column loop reads
        ; while DS points at the bitmap
        mov     ax, skip_columns
        mov     cs_skip, ax
        mov     ax, clip_lo
        mov     cs_clip_lo, ax
        mov     ax, clip_hi
        mov     cs_clip_hi, ax
        mov     ax, row_src_frac1
        mov     cs_row_frac1, ax
        mov     ax, row_src_extra1
        mov     cs_row_extra1, ax
        mov     ax, row_src_frac2
        mov     cs_row_frac2, ax
        mov     ax, row_src_extra2
        mov     cs_row_extra2, ax
        mov     ax, row_src_step
        mov     cs_row_step, ax

        ; ES:DI = pixel (x, y) of the page: draw_page_seg:(y * 80 + x / 4)
        mov     ax, word ptr _draw_page_seg
        mov     es, ax
        mov     cx, dst_y
        mov     ax, cx
        shl     cx, 1
        shl     cx, 1
        add     cx, ax                          ; y * 5
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1                           ; y * 80
        mov     ax, dst_x
        mov     bx, ax
        shr     bx, 1
        shr     bx, 1
        add     bx, cx
        mov     di, bx

        ; AH = plane x mod 4: its number in the high nibble, its map mask bit in the low
        and     ax, VGA_PLANES - 1
        mov     bl, al
        shl     bl, 1
        shl     bl, 1
        shl     bl, 1
        shl     bl, 1
        mov     si, offset DGROUP:_quad_plane_masks
        add     si, ax
        lodsb
        mov     ah, al
        or      ah, bl

        ; SI = the bitmap's first pixel; the fractions start at one half, to round, and the
        ; height becomes 8.8 fixed point
        mov     si, src_off
        mov     cs_dst_frac, 80h
        mov     cs_src_frac2, 80h
        mov     cs_src_frac1, 80h
        mov     cx, dst_rows
        mov     ch, cl
        xor     cl, cl
        mov     cs_rows, cx

        ; Next column: keep its top on the page and its start in the bitmap
L1804E:
        push    di
        push    si

        ; Draw it only once skip_columns columns have gone by
        cmp     cs_skip, 0
        js      L1805B
        jmp     near ptr L18109

        ; Read from this column's plane, for the pixels that remap colours change
L1805B:
        mov     dx, GC_INDEX
        mov     al, GC_READ_MAP
        out     dx, al
        inc     dx                              ; GC_DATA
        mov     al, ah
        shr     al, 1
        shr     al, 1
        shr     al, 1
        shr     al, 1
        out     dx, al

        ; and write to it only
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al
        inc     dx                              ; SC_DATA
        mov     al, ah
        and     al, SC_MAP_ALL
        out     dx, al

        ; CX = the column's rows, the height's whole part
        mov     cx, cs_rows
        mov     cl, ch
        xor     ch, ch

        ; The map mask again, as in Draw_Quad_Strip, now with the plane number in its unused bits 4-7
        mov     dx, SC_DATA
        mov     al, ah
        out     dx, al

        ; DS = the bitmap; DX and BX gather the row steps' fractions
        mov     dx, src_seg
        mov     ds, dx
        mov     dx, 0
        mov     bx, 0

        ; Copy the bitmap's pixel unless it is colour 0 or outside the clip, which is compared
        ; with the page offset + 1; remap colours go to L180DD
L18093:
        lodsb
        dec     si                              ; read only: the row steps move SI
        inc     di
        cmp     al, 0
        je      L180AE
        cmp     di, cs_clip_lo
        jb      L180AE
        cmp     di, cs_clip_hi
        jae     L180AE
        dec     di
        cmp     al, 0E8h                        ; the first remap colour
        jae     L180DD
        stosb

        ; Down a row: DI (one past the pixel) to the next screen row, SI by the row step and
        ; each fraction's carry
L180AE:
        add     di, VGA_ROW_BYTES - 1
        add     si, cs_row_step
        add     dx, cs_row_frac2
        cmp     dh, 0
        je      L180C7
        xor     dh, dh
        add     si, cs_row_extra2
L180C7:
        add     bx, cs_row_frac1
        cmp     bh, 0
        je      L180D8
        xor     bh, bh
        add     si, cs_row_extra1
L180D8:
        loop    L18093
        jmp     short L18109
        db      90h                             ; TASM's pad after a short forward jump

        ; Remap colour: DS = its table, remap_tables_seg + (colour - E8h) * 16 paragraphs (256 bytes);
        ; replace the pixel beneath by its entry in the table
L180DD:
        sub     al, 0E8h
        push    si
        push    ds
        mov     si, DGROUP
        mov     ds, si
        mov     si, ax
        and     si, 0FFh
        shl     si, 1
        shl     si, 1
        shl     si, 1
        shl     si, 1
        add     si, word ptr _remap_tables_seg
        mov     ds, si
        mov     al, byte ptr es:[di]            ; the pixel beneath, from the read plane
        mov     si, ax
        and     si, 0FFh
        lodsb
        pop     ds
        pop     si
        stosb
        jmp     short L180AE

        ; Column done: back to its top and start, and DS to the data
L18109:
        dec     cs_skip
        pop     si
        pop     di
        mov     cx, DGROUP
        mov     ds, cx

        ; Count the columns down, in the argument itself; return after the last
        dec     dst_columns
        je      L1818E

        ; Move the next column's top on the page by its step and the fraction's carry
        add     di, col_dst_step
        mov     cx, cs_dst_frac
        add     cx, col_dst_frac
        cmp     ch, 0
        je      L1812F
        xor     ch, ch
        add     di, col_dst_extra
L1812F:
        mov     cs_dst_frac, cx

        ; Change its height
        mov     cx, cs_rows
        add     cx, col_rows_step
        mov     cs_rows, cx

        ; Move its start in the bitmap by the step and each fraction's carry
        add     si, col_src_step
        mov     cx, cs_src_frac2
        add     cx, col_src_frac2
        cmp     ch, 0
        je      L18156
        xor     ch, ch
        add     si, col_src_extra2
L18156:
        mov     cs_src_frac2, cx
        mov     cx, cs_src_frac1
        add     cx, col_src_frac1
        cmp     ch, 0
        je      L1816D
        xor     ch, ch
        add     si, col_src_extra1
L1816D:
        mov     cs_src_frac1, cx

        ; One screen column right: the next plane (number + 1, mask bit shifted), after plane 3
        ; plane 0 of the next byte
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, SC_MAP_ALL
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      L18189
        mov     cl, 0
        mov     ah, SC_MAP_PLANE0
        inc     di
L18189:
        or      ah, cl
        jmp     near ptr L1804E

L1818E:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Draw_Quad_Remap_Strip ENDP

S17A00_TEXT ENDS
        END

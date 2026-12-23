; Segment at file offset 0x17A00, written in assembly (ASSEMBLY.md: files written in assembly).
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

TRIG_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:TRIG_TEXT, DS:DGROUP
        PUBLIC  _Vector_Angle, _Arctangent_Degrees, _Scale_By_Cosine, _Scale_By_Sine, _Draw_Quad_Strip
        PUBLIC  _Draw_Quad_Remap_Strip

; Tables of the angle routines, which read them with DS = CS
tan_0_21 LABEL BYTE                             ; tan 0-21 degrees * 256, bytes
        db      0, 4, 8, 0Dh, 11h, 16h, 1Ah
        db      1Fh, 23h, 28h, 2Dh, 31h, 36h, 3Bh, 3Fh
        db      44h, 49h, 4Eh, 53h, 58h, 5Dh, 62h
tan_22_44 LABEL BYTE                            ; tan 22-44 degrees * 256, bytes
        db      67h
        db      6Ch, 71h, 77h, 7Ch, 82h, 88h, 8Dh, 93h
        db      99h, 9Fh, 0A6h, 0ACh, 0B3h, 0B9h, 0C0h, 0C8h
        db      0CFh, 0D6h, 0DEh, 0E6h, 0EEh, 0F7h
sin_0_89 LABEL BYTE                             ; sin 0-89 degrees * 65536, words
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
tan_45_66 LABEL BYTE                            ; tan 45-66 degrees * 256, words
        db      0, 1, 9, 1
        db      12h, 1, 1Ch, 1, 26h, 1, 31h, 1
        db      3Ch, 1, 47h, 1, 53h, 1, 60h, 1
        db      6Dh, 1, 7Bh, 1, 8Ah, 1, 99h, 1
        db      0AAh, 1, 0BBh, 1, 0CDh, 1, 0E1h, 1
        db      0F6h, 1, 0Ch, 2, 24h, 2, 3Eh, 2
tan_67_89 LABEL BYTE                            ; tan 67-89 degrees * 256, words
        db      5Bh, 2, 79h, 2, 9Ah, 2, 0BFh, 2
        db      0E7h, 2, 13h, 3, 45h, 3, 7Ch, 3
        db      0BBh, 3, 2, 4, 54h, 4, 0B4h, 4
        db      25h, 5, 0ABh, 5, 50h, 6, 1Dh, 7
        db      25h, 8, 83h, 9, 6Eh, 0Bh, 4Dh, 0Eh
        db      15h, 13h, 0A3h, 1Ch, 4Dh, 39h
cos_1_90 LABEL BYTE                             ; cos 1-90 degrees * 65536, words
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

; int far Vector_Angle(int delta_x, int delta_y)
;
; Gives the direction of the vector (delta_x, delta_y) in whole degrees, 0 along +x and 90
; along +y (down the screen), as the combat missiles' facing needs.
;
; Takes the arctangent of |delta_y| / |delta_x| (Arctangent_Degrees, 0-90) and places it in the
; quadrant the two signs give: a, 180 - a, 180 + a or 360 - a. A slightly negative delta_y, whose
; arctangent rounds down to 0, gives 360 rather than 0; delta_x = 0 gives 90 or 270, and so does
; the zero vector (90). |delta_y| must be below 256 * |delta_x| unless delta_x is 0, or
; Arctangent_Degrees's divide overflows (Unused_Move_Point_Toward halves large deltas for this).
;
; Returns AX = 0-360. Changes BX, CX, DX and the flags; saves SI, DI, ES and DS.
_Vector_Angle PROC FAR
        ARG     delta_x:WORD, delta_y:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; BX = delta_x, AX = delta_y; the quadrant by their signs
        mov     bx, delta_x
        mov     ax, delta_y
        cmp     bx, 0
        js      va_left
        cmp     ax, 0
        jns     va_right_below

        ; delta_x >= 0, delta_y < 0: 360 - the arctangent, so 360 where it is 0
        neg     ax
        call    _Arctangent_Degrees
        mov     bx, 360
        sub     bx, ax
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

        ; delta_x >= 0, delta_y >= 0: the arctangent itself
va_right_below:
        call    _Arctangent_Degrees
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

va_left:
        cmp     ax, 0
        jns     va_left_below

        ; delta_x < 0, delta_y < 0: 180 + the arctangent of their magnitudes
        neg     ax
        neg     bx
        call    _Arctangent_Degrees
        add     ax, 180
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

        ; delta_x < 0, delta_y >= 0: 180 - the arctangent
va_left_below:
        neg     bx
        call    _Arctangent_Degrees
        mov     bx, 180
        sub     bx, ax
        mov     ax, bx
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Vector_Angle ENDP

; int near Arctangent_Degrees(void), with AX = y and BX = x, both unsigned
;
; Gives the angle in whole degrees, 0-90, whose tangent is y / x, for Vector_Angle.
;
; AX = y, BX = x. Divides y * 256 by x for the tangent in 8.8 fixed point and returns the
; largest angle 0-89 whose tangent in the tables above does not exceed it, searching the table
; of the tangent's range; a tangent of tan 89 degrees or more gives 90, as x = 0 does, and one of
; F7h-FFh gives 43 (LATENT BUG below). y must be below 256 * x unless x is 0, or the divide
; overflows (INT 0).
;
; Returns AX = 0-90. Changes BX, CX, DX and the flags; saves SI, DI, ES and DS (it points DS at
; the code segment, for the tables, and ES at the caller's DS, which it does not use).
_Arctangent_Degrees PROC NEAR
        push    es
        push    ds
        push    si
        push    di

        ; DX:AX = y * 256; x = 0 is straight along y
        xor     dh, dh
        mov     dl, ah
        mov     ah, al
        xor     al, al
        cmp     bx, 0
        je      atan_90

        ; BX = the tangent y / x in 8.8 fixed point
        div     bx
        mov     bx, ax

        ; DS = the code segment, which holds the tables
        mov     ax, ds
        mov     es, ax
        mov     ax, cs
        mov     ds, ax

        ; Below 1 (45 degrees) the tangents are bytes: 0-21 degrees, or 22-44 from tan 22
        cmp     bh, 0
        jne     atan_45_up
        cmp     bl, 67h                         ; tan 22 degrees, tan_22_44's first entry
        jb      atan_0_21

        ; 22-44 degrees: DI counts up from 22 past each entry that does not exceed the tangent
        mov     si, offset tan_22_44
        mov     cx, 23                          ; entries, 22-44 degrees
        mov     di, 22
atan_22_44_next:
        lodsb
        cmp     bl, al
        jb      atan_22_44_found
        inc     di
        loop    atan_22_44_next
        ; LATENT BUG: a direction from 44 up to 45 degrees off the horizontal would come out as
        ; 43 degrees. Past tan_22_44's last entry (tan 44 degrees, F7h) DI is set to 44, not the
        ; 45 the loop leaves, so the dec below returns 43; the one use in the game,
        ; Start_Ranged_Attack_Missiles, gives a missile the same facing for 43 as for 44.
        mov     di, 44

        ; The angle is the one before the first entry above the tangent
atan_22_44_found:
        dec     di
        mov     ax, di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret

        ; 0-21 degrees: DI counts up from 0 past each entry that does not exceed the tangent;
        ; past the last, 22 gives 21
atan_0_21:
        mov     si, offset tan_0_21
        mov     cx, 22                          ; entries, 0-21 degrees
        mov     di, 0
atan_0_21_next:
        lodsb
        cmp     bl, al
        jb      atan_0_21_found
        inc     di
        loop    atan_0_21_next
        mov     di, 22
atan_0_21_found:
        dec     di
        mov     ax, di
        pop     di
        pop     si
        pop     ds
        pop     es
        ret

        ; From 1 (45 degrees) the tangents are words: 45-66 degrees, or 67-89 from tan 67
atan_45_up:
        cmp     bx, 25Bh                        ; tan 67 degrees, tan_67_89's first entry
        jb      atan_45_66

        ; 67-89 degrees: DI counts the entries that do not exceed the tangent
        mov     si, offset tan_67_89
        mov     cx, 23                          ; entries, 67-89 degrees
        mov     di, 0
atan_67_89_next:
        lodsw
        cmp     bx, ax
        jb      atan_67_89_found
        inc     di
        loop    atan_67_89_next

        ; Past tan 89 degrees, or x = 0: 90
atan_90:
        mov     ax, 90
        pop     di
        pop     si
        pop     ds
        pop     es
        ret

        ; The angle is the one before the first entry above the tangent
atan_67_89_found:
        dec     di
        mov     ax, di
        add     ax, 67
        pop     di
        pop     si
        pop     ds
        pop     es
        ret

        ; 45-66 degrees: DI counts the entries that do not exceed the tangent; past the last, 66
atan_45_66:
        mov     si, offset tan_45_66
        mov     cx, 22                          ; entries, 45-66 degrees
        mov     di, 0
atan_45_66_next:
        lodsw
        cmp     bx, ax
        jb      atan_45_66_found
        inc     di
        loop    atan_45_66_next
        mov     ax, 66
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
atan_45_66_found:
        dec     di
        mov     ax, di
        add     ax, 45
        pop     di
        pop     si
        pop     ds
        pop     es
        ret
_Arctangent_Degrees ENDP

; int far Scale_By_Cosine(int angle, int len)
;
; Gives len times the cosine of angle, the x share of a distance len in direction angle.
;
; angle is in degrees, 0-360; len is signed. Folds the angle into 0-90 and the sign of its
; quadrant, multiplies |len| by the cosine table's 0.16 fixed-point entry and keeps the high
; word, so the result rounds toward 0; a folded angle of 0 gives len itself, with its sign.
;
; Returns AX. Changes BX, CX, DX and the flags; saves SI, DI, ES and DS.
_Scale_By_Cosine PROC FAR
        ARG     angle:WORD, len:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; BX = len; fold the angle into 0-90, DX = 1 where its cosine is negative
        mov     bx, len
        mov     dx, 0
        mov     ax, angle
        cmp     ax, 91
        js      cos_folded                      ; 0-90 as it is
        cmp     ax, 181
        js      cos_90_180
        cmp     ax, 271
        js      cos_180_270

        ; 271-360: 360 - angle, positive
        mov     cx, 360
        sub     cx, ax
        mov     ax, cx
        jmp     short cos_folded
        db      90h                             ; TASM's pad after a short forward jump

        ; 181-270: angle - 180, negative
cos_180_270:
        sub     ax, 180
        mov     dx, 1
        jmp     short cos_folded
        db      90h                             ; TASM's pad after a short forward jump

        ; 91-180: 180 - angle, negative
cos_90_180:
        mov     cx, 180
        sub     cx, ax
        mov     ax, cx
        mov     dx, 1
        jmp     short cos_folded
        db      90h                             ; TASM's pad after a short forward jump

        ; CX = the negative flag; a folded 0 has cosine 1
cos_folded:
        mov     cx, dx
        mov     si, ax
        cmp     si, 0
        je      cos_whole

        ; AX = the cosine * 65536, from the table at 1 degree
        dec     si
        shl     si, 1
        mov     ax, cs
        mov     ds, ax
        add     si, offset cos_1_90
        lodsw
        cmp     bx, 0
        js      cos_negative_len

        ; AX = len * the cosine, the product's high word, negated for its quadrant
        mul     bx
        mov     ax, dx
        cmp     cx, 0
        je      cos_return
        neg     ax
cos_return:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

        ; A negative len: the same for |len|, negated, then negated again for its quadrant
cos_negative_len:
        neg     bx
        mul     bx
        mov     ax, dx
        neg     ax
        cmp     cx, 0
        je      cos_return
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

        ; Angle 0, 180 or 360: len, negated for 180
cos_whole:
        mov     ax, bx
        cmp     cx, 0
        je      cos_return
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Scale_By_Cosine ENDP

; int far Scale_By_Sine(int angle, int len)
;
; Gives len times the sine of angle, the y share of a distance len in direction angle.
;
; angle is in degrees, 0-360; len is signed. As Scale_By_Cosine, from the sine table: folds the
; angle into 0-90 and the sign of its quadrant, multiplies |len| by the table's 0.16 fixed-point
; entry and keeps the high word, so the result rounds toward 0; a folded angle of 90 gives len
; itself, with its sign.
;
; Returns AX. Changes BX, CX, DX and the flags; saves SI, DI, ES and DS.
_Scale_By_Sine PROC FAR
        ARG     angle:WORD, len:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; BX = len; fold the angle into 0-90, DX = 1 where its sine is negative
        mov     bx, len
        mov     dx, 0
        mov     ax, angle
        cmp     ax, 91
        js      sin_folded                      ; 0-90 as it is
        cmp     ax, 181
        js      sin_90_180
        cmp     ax, 271
        js      sin_180_270

        ; 271-360: 360 - angle, negative
        mov     cx, 360
        sub     cx, ax
        mov     ax, cx
        mov     dx, 1
        jmp     short sin_folded
        db      90h                             ; TASM's pad after a short forward jump

        ; 181-270: angle - 180, negative
sin_180_270:
        sub     ax, 180
        mov     dx, 1
        jmp     short sin_folded
        db      90h                             ; TASM's pad after a short forward jump

        ; 91-180: 180 - angle, positive
sin_90_180:
        mov     cx, 180
        sub     cx, ax
        mov     ax, cx
        jmp     short sin_folded
        db      90h                             ; TASM's pad after a short forward jump

        ; CX = the negative flag; a folded 90 has sine 1
sin_folded:
        mov     cx, dx
        mov     si, ax
        cmp     si, 90
        je      sin_whole

        ; AX = the sine * 65536, from the table at 0 degrees
        shl     si, 1
        mov     ax, cs
        mov     ds, ax
        add     si, offset sin_0_89
        lodsw
        cmp     bx, 0
        js      sin_negative_len

        ; AX = len * the sine, the product's high word, negated for its quadrant
        mul     bx
        mov     ax, dx
        cmp     cx, 0
        je      sin_return
        neg     ax
sin_return:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

        ; A negative len: the same for |len|, negated, then negated again for its quadrant
sin_negative_len:
        neg     bx
        mul     bx
        mov     ax, dx
        neg     ax
        cmp     cx, 0
        je      sin_return
        neg     ax
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret

        ; Angle 90 or 270: len, negated for 270
sin_whole:
        mov     ax, len
        cmp     cx, 0
        je      sin_return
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
cs_dst_frac LABEL WORD
        db      0, 0                            ; page offset fraction, per column
cs_rows LABEL WORD
        db      0, 0                            ; column height in rows, 8.8 fixed point
cs_src_frac2 LABEL WORD
        db      0, 0                            ; bitmap fraction 2, per column
cs_src_frac1 LABEL WORD
        db      0, 0, 0, 0, 0, 0                ; bitmap fraction 1, per column (low word used)
cs_row_frac1 LABEL WORD
        db      0, 0                            ; row_src_frac1
cs_row_extra1 LABEL WORD
        db      0, 0                            ; row_src_extra1
cs_row_frac2 LABEL WORD
        db      0, 0                            ; row_src_frac2
cs_row_extra2 LABEL WORD
        db      0, 0                            ; row_src_extra2
cs_row_step LABEL WORD
        db      0, 0                            ; row_src_step
cs_skip LABEL WORD
        db      0, 0                            ; skip_columns, counted down: draw below 0
cs_clip_lo LABEL WORD
        db      0, 0                            ; clip_lo
cs_clip_hi LABEL WORD
        db      0, 0                            ; clip_hi
_Scale_By_Sine ENDP

; A bitmap's colour from which its pixels are remaps of the pixel beneath
PIC_REMAP       EQU     0E8h                    ; colour-remap table (colour - PIC_REMAP)

; void far Draw_Quad_Strip(int x, int y, int columns, int rows, int col_rows_step, int col_dst_step,
;                    int col_dst_frac, int col_dst_extra, unsigned src_off, unsigned src_seg,
;                    int col_src_step, int col_src_frac1, int col_src_extra1,
;                    int col_src_frac2, int col_src_extra2, int row_src_step,
;                    int row_src_frac1, int row_src_extra1, int row_src_frac2,
;                    int row_src_extra2, int skip_columns, unsigned clip_lo, unsigned clip_hi)
;
; Draws one strip of a picture mapped onto a four-sided shape (scaled, sheared or turned) on the
; page at segment draw_page_seg, for Draw_Bitmap_Quad.
;
; Draws one screen column at a time from column x rightwards, for columns columns. The first
; column's top is at row y and it is rows rows high (the low byte of rows). Each row down reads
; the bitmap at src_seg:SI, from src_off, and moves SI by row_src_step and the row fractions;
; each column right moves the column's top on the page by col_dst_step and its fraction, its
; start in the bitmap by col_src_step and its fractions, and its height by col_rows_step / 256.
; A step's fraction is in 1/256 and adds its extra amount (col_dst_extra, col_src_extra1 and so
; on) each time it carries; the column fractions start at one half. Colour 0 is transparent. A
; pixel is written only where clip_lo <= its page offset + 1 < clip_hi. A column is drawn only
; once skip_columns, counted down by one a column, is below 0: the first skip_columns + 1 columns
; are stepped through but not drawn, none for a negative skip_columns. A column less than 1 row
; high draws 65536.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and columns (to 0); saves SI, DI, ES and
; DS. Expects the direction flag clear. Leaves the sequencer's index at SC_MAP_MASK and the map
; mask at the last drawn column's plane.
_Draw_Quad_Strip PROC FAR
        ARG     x:WORD, y:WORD, columns:WORD, rows:WORD, col_rows_step:WORD, col_dst_step:WORD, \
                col_dst_frac:WORD, col_dst_extra:WORD, src_off:WORD, src_seg:WORD, \
                col_src_step:WORD, col_src_frac1:WORD, col_src_extra1:WORD, col_src_frac2:WORD, \
                col_src_extra2:WORD, row_src_step:WORD, row_src_frac1:WORD, row_src_extra1:WORD, \
                row_src_frac2:WORD, row_src_extra2:WORD, skip_columns:WORD, clip_lo:WORD, clip_hi:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; Keep the skip, clip and row steps in the code segment, which the column loop reads
        ; while DS points at the bitmap
        mov     ax, skip_columns
        mov     cs:cs_skip, ax
        mov     ax, clip_lo
        mov     cs:cs_clip_lo, ax
        mov     ax, clip_hi
        mov     cs:cs_clip_hi, ax
        mov     ax, row_src_frac1
        mov     cs:cs_row_frac1, ax
        mov     ax, row_src_extra1
        mov     cs:cs_row_extra1, ax
        mov     ax, row_src_frac2
        mov     cs:cs_row_frac2, ax
        mov     ax, row_src_extra2
        mov     cs:cs_row_extra2, ax
        mov     ax, row_src_step
        mov     cs:cs_row_step, ax

        ; Point the sequencer at the map mask; each column writes its plane to SC_DATA
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        ; ES:DI = pixel (x, y) of the page: draw_page_seg:(y * 80 + x / 4)
        mov     ax, word ptr _draw_page_seg
        mov     es, ax
        mov     cx, y
        mov     ax, cx
        shl     cx, 1
        shl     cx, 1
        add     cx, ax                          ; y * 5
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1                           ; y * 80
        mov     ax, x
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
        mov     cs:cs_dst_frac, 80h
        mov     cs:cs_src_frac2, 80h
        mov     cs:cs_src_frac1, 80h
        mov     cx, rows
        mov     ch, cl
        xor     cl, cl
        mov     cs:cs_rows, cx

        ; Next column: keep its top on the page and its start in the bitmap
dq_column:
        push    di
        push    si

        ; Draw it only once the skip count is below 0
        cmp     cs:cs_skip, 0
        jns     dq_column_done

        ; CX = the column's rows, the height's whole part
        mov     cx, cs:cs_rows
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
dq_row:
        lodsb
        dec     si                              ; read only: the row steps move SI
        inc     di
        cmp     al, 0
        je      dq_next_row
        cmp     di, cs:cs_clip_lo
        jb      dq_next_row
        cmp     di, cs:cs_clip_hi
        jae     dq_next_row
        dec     di
        stosb

        ; Down a row: DI (one past the pixel) to the next screen row, SI by the row step and
        ; each fraction's carry
dq_next_row:
        add     di, VGA_ROW_BYTES - 1
        add     si, cs:cs_row_step
        add     dx, cs:cs_row_frac2
        cmp     dh, 0
        je      dq_row_frac1
        xor     dh, dh
        add     si, cs:cs_row_extra2
dq_row_frac1:
        add     bx, cs:cs_row_frac1
        cmp     bh, 0
        je      dq_row_stepped
        xor     bh, bh
        add     si, cs:cs_row_extra1
dq_row_stepped:
        loop    dq_row

        ; Column done: back to its top and start, and DS to the data
dq_column_done:
        dec     cs:cs_skip
        pop     si
        pop     di
        mov     cx, DGROUP
        mov     ds, cx

        ; Count the columns down, in the argument itself; return after the last
        dec     columns
        je      dq_return

        ; Move the next column's top on the page by its step and the fraction's carry
        add     di, col_dst_step
        mov     cx, cs:cs_dst_frac
        add     cx, col_dst_frac
        cmp     ch, 0
        je      dq_dst_stepped
        xor     ch, ch
        add     di, col_dst_extra
dq_dst_stepped:
        mov     cs:cs_dst_frac, cx

        ; Change its height
        mov     cx, cs:cs_rows
        add     cx, col_rows_step
        mov     cs:cs_rows, cx

        ; Move its start in the bitmap by the step and each fraction's carry
        add     si, col_src_step
        mov     cx, cs:cs_src_frac2
        add     cx, col_src_frac2
        cmp     ch, 0
        je      dq_src_frac2_done
        xor     ch, ch
        add     si, col_src_extra2
dq_src_frac2_done:
        mov     cs:cs_src_frac2, cx
        mov     cx, cs:cs_src_frac1
        add     cx, col_src_frac1
        cmp     ch, 0
        je      dq_src_frac1_done
        xor     ch, ch
        add     si, col_src_extra1
dq_src_frac1_done:
        mov     cs:cs_src_frac1, cx

        ; One screen column right: the next plane, after plane 3 plane 0 of the next byte
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      dq_next_column
        mov     ah, SC_MAP_PLANE0
        inc     di
dq_next_column:
        jmp     near ptr dq_column

dq_return:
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
; Draws one strip of a remap picture mapped onto a four-sided shape on the page at segment
; draw_page_seg, for Draw_Bitmap_Quad: as Draw_Quad_Strip, but its remap colours shade the
; pixels beneath.
;
; Takes the same arguments as Draw_Quad_Strip and draws the same way, but a colour PIC_REMAP-FFh
; replaces the pixel beneath by its entry in colour-remap table (colour - PIC_REMAP) at
; remap_tables_seg (shadows, tints), so each column also selects its plane for reading.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and columns (to 0); saves SI, DI, ES and
; DS. Expects the direction flag clear. Leaves the graphics controller's index at GC_READ_MAP,
; the sequencer's at SC_MAP_MASK, and both at the last drawn column's plane.
_Draw_Quad_Remap_Strip PROC FAR
        ARG     x:WORD, y:WORD, columns:WORD, rows:WORD, col_rows_step:WORD, col_dst_step:WORD, \
                col_dst_frac:WORD, col_dst_extra:WORD, src_off:WORD, src_seg:WORD, \
                col_src_step:WORD, col_src_frac1:WORD, col_src_extra1:WORD, col_src_frac2:WORD, \
                col_src_extra2:WORD, row_src_step:WORD, row_src_frac1:WORD, row_src_extra1:WORD, \
                row_src_frac2:WORD, row_src_extra2:WORD, skip_columns:WORD, clip_lo:WORD, clip_hi:WORD
        push    bp
        mov     bp, sp
        push    es
        push    ds
        push    si
        push    di

        ; Keep the skip, clip and row steps in the code segment, which the column loop reads
        ; while DS points at the bitmap
        mov     ax, skip_columns
        mov     cs:cs_skip, ax
        mov     ax, clip_lo
        mov     cs:cs_clip_lo, ax
        mov     ax, clip_hi
        mov     cs:cs_clip_hi, ax
        mov     ax, row_src_frac1
        mov     cs:cs_row_frac1, ax
        mov     ax, row_src_extra1
        mov     cs:cs_row_extra1, ax
        mov     ax, row_src_frac2
        mov     cs:cs_row_frac2, ax
        mov     ax, row_src_extra2
        mov     cs:cs_row_extra2, ax
        mov     ax, row_src_step
        mov     cs:cs_row_step, ax

        ; ES:DI = pixel (x, y) of the page: draw_page_seg:(y * 80 + x / 4)
        mov     ax, word ptr _draw_page_seg
        mov     es, ax
        mov     cx, y
        mov     ax, cx
        shl     cx, 1
        shl     cx, 1
        add     cx, ax                          ; y * 5
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1
        shl     cx, 1                           ; y * 80
        mov     ax, x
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
        mov     cs:cs_dst_frac, 80h
        mov     cs:cs_src_frac2, 80h
        mov     cs:cs_src_frac1, 80h
        mov     cx, rows
        mov     ch, cl
        xor     cl, cl
        mov     cs:cs_rows, cx

        ; Next column: keep its top on the page and its start in the bitmap
dqr_column:
        push    di
        push    si

        ; Draw it only once the skip count is below 0
        cmp     cs:cs_skip, 0
        js      dqr_draw_column
        jmp     near ptr dqr_column_done

        ; Read from this column's plane, for the pixels that remap colours change
dqr_draw_column:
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
        mov     cx, cs:cs_rows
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
        ; with the page offset + 1; remap colours go to dqr_remap
dqr_row:
        lodsb
        dec     si                              ; read only: the row steps move SI
        inc     di
        cmp     al, 0
        je      dqr_next_row
        cmp     di, cs:cs_clip_lo
        jb      dqr_next_row
        cmp     di, cs:cs_clip_hi
        jae     dqr_next_row
        dec     di
        cmp     al, PIC_REMAP
        jae     dqr_remap
        stosb

        ; Down a row: DI (one past the pixel) to the next screen row, SI by the row step and
        ; each fraction's carry
dqr_next_row:
        add     di, VGA_ROW_BYTES - 1
        add     si, cs:cs_row_step
        add     dx, cs:cs_row_frac2
        cmp     dh, 0
        je      dqr_row_frac1
        xor     dh, dh
        add     si, cs:cs_row_extra2
dqr_row_frac1:
        add     bx, cs:cs_row_frac1
        cmp     bh, 0
        je      dqr_row_stepped
        xor     bh, bh
        add     si, cs:cs_row_extra1
dqr_row_stepped:
        loop    dqr_row
        jmp     short dqr_column_done
        db      90h                             ; TASM's pad after a short forward jump

        ; Remap colour: DS = its table, remap_tables_seg + (colour - PIC_REMAP) * 16 paragraphs
        ; (256 bytes); replace the pixel beneath by its entry in the table
dqr_remap:
        sub     al, PIC_REMAP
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
        jmp     short dqr_next_row

        ; Column done: back to its top and start, and DS to the data
dqr_column_done:
        dec     cs:cs_skip
        pop     si
        pop     di
        mov     cx, DGROUP
        mov     ds, cx

        ; Count the columns down, in the argument itself; return after the last
        dec     columns
        je      dqr_return

        ; Move the next column's top on the page by its step and the fraction's carry
        add     di, col_dst_step
        mov     cx, cs:cs_dst_frac
        add     cx, col_dst_frac
        cmp     ch, 0
        je      dqr_dst_stepped
        xor     ch, ch
        add     di, col_dst_extra
dqr_dst_stepped:
        mov     cs:cs_dst_frac, cx

        ; Change its height
        mov     cx, cs:cs_rows
        add     cx, col_rows_step
        mov     cs:cs_rows, cx

        ; Move its start in the bitmap by the step and each fraction's carry
        add     si, col_src_step
        mov     cx, cs:cs_src_frac2
        add     cx, col_src_frac2
        cmp     ch, 0
        je      dqr_src_frac2_done
        xor     ch, ch
        add     si, col_src_extra2
dqr_src_frac2_done:
        mov     cs:cs_src_frac2, cx
        mov     cx, cs:cs_src_frac1
        add     cx, col_src_frac1
        cmp     ch, 0
        je      dqr_src_frac1_done
        xor     ch, ch
        add     si, col_src_extra1
dqr_src_frac1_done:
        mov     cs:cs_src_frac1, cx

        ; One screen column right: the next plane (number + 1, mask bit shifted), after plane 3
        ; plane 0 of the next byte
        mov     cl, ah
        and     cl, 0F0h
        add     cl, 10h
        and     ah, SC_MAP_ALL
        shl     ah, 1
        cmp     ah, SC_MAP_PLANE3 + 1
        js      dqr_next_column
        mov     cl, 0
        mov     ah, SC_MAP_PLANE0
        inc     di
dqr_next_column:
        or      ah, cl
        jmp     near ptr dqr_column

dqr_return:
        pop     di
        pop     si
        pop     ds
        pop     es
        pop     bp
        ret
_Draw_Quad_Remap_Strip ENDP

TRIG_TEXT ENDS
        END

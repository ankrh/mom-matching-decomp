; Segment at file offset 0xF7E0, written in assembly (ASSEMBLY.md: TASM segments).
; The VGA palette: loading the shadow palette into the DAC, whole or faded toward black or a
; colour, colour cycling straight to the DAC, the colour-remap tables, and a picture's palette.
;
; The shadow palette (PALETTE.C) lives in segment palette_seg: DAC_BYTES bytes of red, green, blue
; (0-63 each) for the 256 DAC entries, then at PAL_FLAGS one flag byte per entry, nonzero where
; the entry has changed since the DAC was last loaded. The routines that write the DAC write only
; the flagged entries (the cycling ones a range) and then clear every flag.

        INCLUDE HARDWARE.INC

; The shadow palette's segment (palette_seg)
PAL_FLAGS       EQU     DAC_BYTES       ; offset of the flag bytes, one per DAC entry
PAL_RETRACE_ENTRIES EQU 80h             ; DAC entries written in one vertical retrace
PAL_PERCENT_MAX EQU     100             ; a fade's percent: 0 the palette as it is, 100 all target

; A picture's header (EMMANIM.ASM), at its segment's offset 0, or in the EMS page frame
PIC_EMM_HANDLE  EQU     0Ah             ; byte: EMS handle holding the picture, 0 if in memory
PIC_EMM_PAGE    EQU     0Bh             ; byte: logical page where the picture starts
PIC_EMM_OFFSET  EQU     0Ch             ; word: the picture's offset in that page
PIC_PALETTE     EQU     0Eh             ; word: offset of the palette record from the header

; A picture's palette record (offsets are from the header)
PALR_COLOURS    EQU     00h             ; word: offset of the colours, 3 bytes each
PALR_FIRST      EQU     02h             ; word: first DAC entry they replace
PALR_COUNT      EQU     04h             ; word: number of entries
PALR_PER_FRAME  EQU     06h             ; byte: nonzero if frames 1 on have their own colours
PALR_FRAMES     EQU     08h             ; frame n's record (n from 1) at 4 * (n - 1) from here:
                                        ; word: offset of its colours, byte: first, byte: count

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _remap_tables_seg:WORD                    ; segment of the 24 colour-remap tables, 256 bytes each
        EXTRN   _palette_seg:WORD                    ; segment of the shadow palette
        EXTRN   _emm_page_frame:WORD                    ; segment of the EMS page frame
_DATA   ENDS

VGAPAL_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:VGAPAL_TEXT, DS:DGROUP
        PUBLIC  _Apply_Palette, _Apply_Faded_Palette, _Apply_Tinted_Palette, _Apply_Rotated_Palette, _Unused_Apply_Bounced_Palette
        PUBLIC  _Build_Remap_Table, _Load_Picture_Palette

; Variables in the code segment, which the routines use while DS points at the shadow palette
L0F7EC LABEL BYTE
        db      0, 0                            ; Apply_Tinted_Palette: tint red; Build_Remap_Table: target red
L0F7EE LABEL BYTE
        db      0, 0                            ; Apply_Tinted_Palette: tint blue; Build_Remap_Table: target blue
L0F7F0 LABEL BYTE
        db      0, 0                            ; Apply_Tinted_Palette: tint green; Build_Remap_Table: target green
L0F7F2 LABEL BYTE
        db      0, 0                            ; Apply_Rotated_Palette: first DAC entry of the upper part
L0F7F4 LABEL BYTE
        db      0, 0                            ; Apply_Rotated_Palette: entries in the upper part
L0F7F6 LABEL BYTE
        db      0, 0                            ; Apply_Rotated_Palette: its first colour in the shadow
L0F7F8 LABEL BYTE
        db      0, 0                            ; Apply_Rotated_Palette: first DAC entry of the lower part
L0F7FA LABEL BYTE
        db      0, 0                            ; Apply_Rotated_Palette: entries in the lower part
L0F7FC LABEL BYTE
        db      0, 0                            ; Apply_Rotated_Palette: its first colour in the shadow
L0F7FE LABEL BYTE
        db      0, 0                            ; Unused_Apply_Bounced_Palette: first entry of the range
L0F800 LABEL BYTE
        db      0, 0                            ; Unused_Apply_Bounced_Palette: entries in the range
L0F802 LABEL BYTE
        db      0, 0                            ; Unused_Apply_Bounced_Palette: step, modulo twice the entries
L0F804 LABEL BYTE
        db      0, 0                            ; Build_Remap_Table: nearest entry found so far
L0F806 LABEL BYTE
        db      0, 0                            ; Build_Remap_Table: its squared distance
L0F808 LABEL BYTE
        db      0, 0                            ; Build_Remap_Table: blended colour's red
L0F80A LABEL BYTE
        db      0, 0                            ; Build_Remap_Table: blended colour's green
L0F80C LABEL BYTE
        db      0, 0                            ; Build_Remap_Table: blended colour's blue
L0F80E LABEL BYTE
        db      0, 0                            ; share of the palette's own colour, of 256
L0F810 LABEL BYTE
        db      0, 0                            ; Build_Remap_Table: colour being remapped
L0F812 LABEL BYTE
        db      0, 0                            ; Build_Remap_Table: red of the target's share
L0F814 LABEL BYTE
        db      0, 0                            ; Build_Remap_Table: green of the target's share
L0F816 LABEL BYTE
        db      0, 0                            ; Build_Remap_Table: blue of the target's share
cs_tint_red     EQU     <cs:L0F7EC>
cs_tint_blue    EQU     <cs:L0F7EE>
cs_tint_green   EQU     <cs:L0F7F0>
cs_upper_dest   EQU     <cs:L0F7F2>
cs_upper_count  EQU     <cs:L0F7F4>
cs_upper_src    EQU     <cs:L0F7F6>
cs_lower_dest   EQU     <cs:L0F7F8>
cs_lower_count  EQU     <cs:L0F7FA>
cs_lower_src    EQU     <cs:L0F7FC>
cs_range_first  EQU     <cs:L0F7FE>
cs_range_count  EQU     <cs:L0F800>
cs_range_shift  EQU     <cs:L0F802>
cs_keep         EQU     <cs:L0F80E>
cs_nearest      EQU     <cs:L0F804>
cs_nearest_dist EQU     <cs:L0F806>
cs_blend_red    EQU     <cs:L0F808>
cs_blend_green  EQU     <cs:L0F80A>
cs_blend_blue   EQU     <cs:L0F80C>
cs_color        EQU     <cs:L0F810>
cs_tint_red_share EQU   <cs:L0F812>
cs_tint_green_share EQU <cs:L0F814>
cs_tint_blue_share EQU  <cs:L0F816>

; Stack slots, after push bp; mov bp, sp (far call: [bp+2] return offset, [bp+4] segment)
fade_percent    EQU     <word ptr [bp+6]>       ; Apply_Faded_Palette, Apply_Tinted_Palette: how far to fade, 0-100
tint_red        EQU     <word ptr [bp+8]>       ; Apply_Tinted_Palette: colour faded toward, 0-63 each
tint_green      EQU     <word ptr [bp+0Ah]>
tint_blue       EQU     <word ptr [bp+0Ch]>
cycle_first     EQU     <word ptr [bp+6]>       ; Apply_Rotated_Palette, Unused_Apply_Bounced_Palette: first entry cycled
cycle_count     EQU     <word ptr [bp+8]>       ; entries cycled
cycle_step      EQU     <word ptr [bp+0Ah]>     ; how far the cycle has moved
remap_table     EQU     <[bp+6]>                ; Build_Remap_Table, word: the colour-remap table built, 0-23
remap_red       EQU     <[bp+8]>                ; word each: colour the table fades toward, 0-63 each
remap_green     EQU     <[bp+0Ah]>
remap_blue      EQU     <[bp+0Ch]>
remap_percent   EQU     <[bp+0Eh]>              ; word: how far toward it, 0-100
pal_pic         EQU     <word ptr [bp+6]>       ; Load_Picture_Palette: segment of the picture's header
pal_frame       EQU     <word ptr [bp+8]>       ; Load_Picture_Palette: frame being drawn, from 0

; void far Apply_Palette(void)
;
; Loads the shadow palette (palette_seg) into the DAC: writes each entry whose flag is set, at most
; PAL_RETRACE_ENTRIES of them after each start of a vertical retrace so that the change does not
; show as snow, then clears all 256 flags.
;
; No arguments. Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS.
; Turns interrupts off for each entry's four writes. Expects the direction flag clear.
_Apply_Palette PROC FAR
        push    si
        push    di
        push    es
        push    ds

        ; DS:SI = the colours, DS:DI = the flags, BX = the entry, CX = writes left before a wait
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     si, 0
        mov     bx, 0
        mov     di, PAL_FLAGS
        mov     cx, 0

        ; Batch used up: wait for the end of any retrace, then for the next to begin
L0F82D:
        cmp     cx, 0
        jne     L0F842
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
L0F838:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     L0F838
L0F83D:
        in      al, dx
        and     al, IS1_VRETRACE
        je      L0F83D

        ; Step SI past the entry; if it is flagged, step back and write its red, green, blue
L0F842:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0F85D
        mov     dx, DAC_WRITE_INDEX
        sub     si, 3
        cli
        mov     al, bl
        out     dx, al
        inc     dx                              ; DAC_DATA
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        dec     cx
        sti

        ; Next entry, until all 256 are done
L0F85D:
        inc     di
        inc     bx
        cmp     bh, 0
        je      L0F82D

        ; Clear the flags
        mov     ax, ds
        mov     es, ax
        mov     di, PAL_FLAGS
        mov     cx, DAC_ENTRIES / 2
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Apply_Palette ENDP

; void far Apply_Faded_Palette(int percent)
;
; Fades the DAC toward black: writes each flagged entry of the shadow palette (palette_seg) as its
; colour times (100 - percent) / 100, 128 entries per vertical retrace, and clears all the flags.
; The shadow palette keeps its colours. percent ([bp+6]) 0 or less loads the palette as it is
; (Apply_Palette); 100 or more (unsigned, so a negative percent too) writes the entries black.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Turns
; interrupts off for each entry's four writes. Expects the direction flag clear.
_Apply_Faded_Palette PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; AX = 100 - percent: black at 100 or more, the palette as it is at 0
        mov     ax, PAL_PERCENT_MAX
        sub     ax, fade_percent
        jbe     L0F900
        cmp     ax, PAL_PERCENT_MAX
        jns     L0F8F6

        ; AL = the share of each colour kept, of 256
        mov     bx, 100h
        mul     bx
        mov     bx, PAL_PERCENT_MAX
        div     bx

        ; DS:SI = the colours, DS:DI = the flags, BL = the share, BH = the entry,
        ; CX = writes left before a wait
        mov     dx, word ptr _palette_seg
        mov     ds, dx
        mov     si, 0
        mov     bl, al
        mov     bh, 0
        mov     di, PAL_FLAGS
        mov     cx, 0

        ; Batch used up: wait for the end of any retrace, then for the next to begin
L0F8A9:
        cmp     cx, 0
        jne     L0F8BE
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
L0F8B4:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     L0F8B4
L0F8B9:
        in      al, dx
        and     al, IS1_VRETRACE
        je      L0F8B9

        ; Step SI past the entry; if it is flagged, step back and write its red, green, blue,
        ; each times the share / 256
L0F8BE:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0F8E5
        mov     dx, DAC_WRITE_INDEX
        sub     si, 3
        cli
        mov     al, bh
        out     dx, al
        inc     dx                              ; DAC_DATA
        lodsb
        mul     bl
        mov     al, ah
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        out     dx, al
        sti
        dec     cx

        ; Next entry, until all 256 are done
L0F8E5:
        inc     di
        inc     bh
        cmp     bh, 0
        jne     L0F8A9
        jmp     short L0F947
        ; TASM's pad after the short jump, then an epilogue that is never reached:
        ; pop ds, es, di, si, bp; retf
        db      90h, 1Fh, 7, 5Fh, 5Eh, 5Dh, 0CBh

        ; No fade: load the shadow palette as it is
L0F8F6:
        call    _Apply_Palette
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Full fade: DS:DI = the flags, BX = the entry, CX = writes left before a wait
L0F900:
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     si, 0
        mov     bx, 0
        mov     di, PAL_FLAGS
        mov     cx, 0

        ; Batch used up: wait for the end of any retrace, then for the next to begin
L0F911:
        cmp     cx, 0
        jne     L0F926
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
L0F91C:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     L0F91C
L0F921:
        in      al, dx
        and     al, IS1_VRETRACE
        je      L0F921

        ; A flagged entry becomes black
L0F926:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0F940
        mov     dx, DAC_WRITE_INDEX
        sub     si, 3
        cli
        mov     al, bl
        out     dx, al
        inc     dx                              ; DAC_DATA
        xor     al, al
        out     dx, al
        out     dx, al
        out     dx, al
        sti
        dec     cx

        ; Next entry, until all 256 are done
L0F940:
        inc     di
        inc     bx
        cmp     bh, 0
        je      L0F911

        ; Clear the flags
L0F947:
        mov     ax, ds
        mov     es, ax
        mov     di, PAL_FLAGS
        mov     cx, DAC_ENTRIES / 2
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Apply_Faded_Palette ENDP

; void far Apply_Tinted_Palette(int percent, int red, int green, int blue)
;
; Fades the DAC toward a colour: writes entries 1 to 255 of the shadow palette (palette_seg) as their
; colour times (100 - percent) / 100 plus red, green, blue times percent / 100, 128 entries per
; vertical retrace, and clears all the flags. The shadow palette keeps its colours. Entry n is
; written if entry n + 2's flag is set (n = 254 and 255 test the two bytes after the flags).
; percent at [bp+6], red at [bp+8], green at [bp+0Ah], blue at [bp+0Ch], each 0-63.
; percent 0 or less loads the palette as it is (Apply_Palette). At 100 or more (unsigned) it writes
; every flagged entry, entry 0 too, as the tint kept in the code segment by the last call that
; blended, not as red, green, blue, which it never reads then.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the words at L0F7EC to L0F7F0 and
; L0F80E; saves SI, DI, ES and DS. Turns interrupts off for each entry's four writes. Expects the
; direction flag clear.
_Apply_Tinted_Palette PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; AX = 100 - percent: all tint at 100 or more, the palette as it is at 0
        mov     ax, PAL_PERCENT_MAX
        sub     ax, fade_percent
        ja      L0F96E
        jmp     near ptr L0FA2F
L0F96E:
        cmp     ax, PAL_PERCENT_MAX
        js      L0F976
        jmp     near ptr L0FA25

        ; Keep the share of each colour kept, of 256
L0F976:
        mov     bx, 100h
        mul     bx
        mov     bx, PAL_PERCENT_MAX
        div     bx
        mov     word ptr cs_keep, ax

        ; BL = the tint's share, of 256; keep red, green, blue times it / 256
        mov     ax, fade_percent
        mov     bx, 100h
        mul     bx
        mov     bx, PAL_PERCENT_MAX
        div     bx
        mov     bx, ax
        mov     ax, tint_red
        mul     bl
        mov     al, ah
        xor     ah, ah
        mov     word ptr cs_tint_red, ax
        mov     ax, tint_green
        mul     bl
        mov     al, ah
        xor     ah, ah
        mov     word ptr cs_tint_green, ax
        mov     ax, tint_blue
        mul     bl
        mov     al, ah
        xor     ah, ah
        mov     word ptr cs_tint_blue, ax

        ; DS:SI = the colours from entry 1, BL = the share kept, BH = the entry, CX = writes
        ; left before a wait, DS:DI = the flags
        ; BUG: DI starts 3 bytes on (as for the colours) rather than 1, so each entry is tested
        ; by the flag of the entry two after it: in the flash of a combat spell's realm colour,
        ; the only use, every flag is set, but colours 254 and 255 are tinted only if the two
        ; bytes after the flags happen to be nonzero
        mov     si, 3
        mov     bx, word ptr cs_keep
        mov     bh, 1
        mov     di, PAL_FLAGS + 3
        mov     cx, 0
        mov     ax, word ptr _palette_seg
        mov     ds, ax

        ; Batch used up: wait for the end of any retrace, then for the next to begin
L0F9CF:
        cmp     cx, 0
        jne     L0F9E4
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
L0F9DA:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     L0F9DA
L0F9DF:
        in      al, dx
        and     al, IS1_VRETRACE
        je      L0F9DF

        ; Step SI past the entry; if it is flagged, step back and write its red, green, blue,
        ; each times the share kept / 256, plus the tint's
L0F9E4:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0FA1A
        mov     dx, DAC_WRITE_INDEX
        sub     si, 3
        cli
        mov     al, bh
        out     dx, al
        inc     dx                              ; DAC_DATA
        lodsb
        mul     bl
        mov     al, ah
        add     al, byte ptr cs_tint_red
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        add     al, byte ptr cs_tint_green
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        add     al, byte ptr cs_tint_blue
        out     dx, al
        sti
        dec     cx

        ; Next entry, until entry 255 is done
L0FA1A:
        inc     di
        inc     bh
        cmp     bh, 0
        jne     L0F9CF
        jmp     short L0FA7D
        db      90h                             ; TASM's pad after a short forward jump

        ; No fade: load the shadow palette as it is
L0FA25:
        call    _Apply_Palette
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Full fade: DS:DI = the flags, BX = the entry, CX = writes left before a wait
L0FA2F:
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     bx, 0
        mov     di, PAL_FLAGS
        mov     cx, 0

        ; Batch used up: wait for the end of any retrace, then for the next to begin
L0FA3D:
        cmp     cx, 0
        jne     L0FA52
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
L0FA48:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     L0FA48
L0FA4D:
        in      al, dx
        and     al, IS1_VRETRACE
        je      L0FA4D

        ; A flagged entry becomes the kept tint
L0FA52:
        add     si, 3
        cmp     byte ptr [di], 0
        je      L0FA76
        mov     dx, DAC_WRITE_INDEX
        sub     si, 3
        cli
        mov     al, bl
        out     dx, al
        inc     dx                              ; DAC_DATA
        mov     al, byte ptr cs_tint_red
        out     dx, al
        mov     al, byte ptr cs_tint_green
        out     dx, al
        mov     al, byte ptr cs_tint_blue
        out     dx, al
        sti
        dec     cx

        ; Next entry, until all 256 are done
L0FA76:
        inc     di
        inc     bx
        cmp     bh, 0
        je      L0FA3D

        ; Clear the flags
L0FA7D:
        mov     ax, ds
        mov     es, ax
        mov     di, PAL_FLAGS
        mov     cx, DAC_ENTRIES / 2
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Apply_Tinted_Palette ENDP

; void far Apply_Rotated_Palette(int first, unsigned count, unsigned step)
;
; Colour cycling: writes the shadow palette's (palette_seg) entries first to first + count - 1 to the
; DAC rotated up by step: the colour of entry first + i goes to DAC entry
; first + (i + step) mod count. The shadow palette keeps its colours, so each call gives the
; cycle's position anew. Writes the part that moves up after one start of a vertical retrace and
; the part that wraps round after the next, then clears all 256 flags, those outside the range
; too. first at [bp+6], count at [bp+8], step at [bp+0Ah] (unsigned); count 0 divides by zero.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, step's stack slot (to step mod count) and
; the words at L0F7F2 to L0F7FC; saves SI, DI, ES and DS. Turns interrupts off for each entry's
; four writes. Expects the direction flag clear.
_Apply_Rotated_Palette PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; step = step mod count
        mov     dx, 0
        mov     ax, cycle_step
        mov     bx, cycle_count
        div     bx
        mov     cycle_step, dx

        ; Upper part: colours first.. (count - step of them) to entries first + step..
        add     dx, cycle_first
        mov     word ptr cs_upper_dest, dx
        mov     ax, cycle_count
        sub     ax, cycle_step
        mov     word ptr cs_upper_count, ax
        mov     ax, cycle_first
        mov     word ptr cs_upper_src, ax

        ; Lower part: colours first + count - step.. (step of them) to entries first..
        mov     ax, cycle_first
        mov     word ptr cs_lower_dest, ax
        mov     ax, cycle_step
        mov     word ptr cs_lower_count, ax
        mov     ax, cycle_count
        sub     ax, cycle_step
        add     ax, cycle_first
        mov     word ptr cs_lower_src, ax

        ; DS:SI = the upper part's colours (3 bytes each), BX = its first entry, CX = its count
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     si, word ptr cs_upper_src
        mov     ax, si
        shl     si, 1
        add     si, ax
        mov     bx, word ptr cs_upper_dest
        mov     cx, word ptr cs_upper_count

        ; Wait for the end of any retrace, then for the next to begin
        mov     dx, INPUT_STATUS_1
L0FAF8:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     L0FAF8
L0FAFD:
        in      al, dx
        and     al, IS1_VRETRACE
        je      L0FAFD

        ; Write the upper part's red, green, blue
        mov     dx, DAC_WRITE_INDEX
L0FB05:
        cli
        mov     al, bl
        out     dx, al
        inc     dx                              ; DAC_DATA
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        sti
        dec     dx                              ; DAC_WRITE_INDEX
        inc     bx
        loop    L0FB05

        ; DS:SI = the lower part's colours, BX = its first entry, CX = its count (none if step
        ; is 0)
        mov     si, word ptr cs_lower_src
        mov     ax, si
        shl     si, 1
        add     si, ax
        mov     bx, word ptr cs_lower_dest
        mov     cx, word ptr cs_lower_count
        cmp     cx, 0
        je      L0FB4F

        ; Wait for the end of any retrace, then for the next to begin
        mov     dx, INPUT_STATUS_1
L0FB32:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     L0FB32
L0FB37:
        in      al, dx
        and     al, IS1_VRETRACE
        je      L0FB37

        ; Write the lower part's red, green, blue
        mov     dx, DAC_WRITE_INDEX
L0FB3F:
        cli
        mov     al, bl
        out     dx, al
        inc     dx                              ; DAC_DATA
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        sti
        dec     dx                              ; DAC_WRITE_INDEX
        inc     bx
        loop    L0FB3F

        ; Clear the flags
L0FB4F:
        mov     ax, ds
        mov     es, ax
        mov     di, PAL_FLAGS
        mov     cx, DAC_ENTRIES / 2
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Apply_Rotated_Palette ENDP

; void far Unused_Apply_Bounced_Palette(int first, unsigned count, unsigned step)
;
; Colour cycling back and forth, as Apply_Rotated_Palette cycles round (none of the three
; executables calls it): writes the shadow palette's (palette_seg) entries first to
; first + count - 1 to the DAC as a window step entries along the range played forward, then
; backward, then forward again: with k = i + step mod (2 * count), DAC entry first + i gets the
; colour of entry first + k for k < count, first + 2 * count - 1 - k for k < 2 * count, else
; first + k - 2 * count. So the colours run up the range and back with a period of 2 * count
; steps. The shadow palette keeps its colours. Writes the whole range after one start of a
; vertical retrace, then clears all 256 flags. first at [bp+6], count at [bp+8], step at
; [bp+0Ah] (unsigned); count 0 divides by zero.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, step's stack slot (to step mod 2 * count)
; and the words at L0F7FE to L0F802; saves SI, DI, ES and DS. Turns interrupts off for each
; entry's four writes. Expects the direction flag clear.
_Unused_Apply_Bounced_Palette PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; step = step mod (2 * count); keep it, first and count while DS is the palette
        mov     dx, 0
        mov     ax, cycle_step
        mov     bx, cycle_count
        shl     bx, 1
        div     bx
        mov     cycle_step, dx
        mov     word ptr cs_range_shift, dx
        mov     bx, cycle_first
        mov     word ptr cs_range_first, bx
        mov     cx, cycle_count
        mov     word ptr cs_range_count, cx

        ; DI = i, BX = DAC entry first + i, CX = entries left, DS = the shadow palette
        mov     di, 0
        mov     ax, word ptr _palette_seg
        mov     ds, ax

        ; Wait for the end of any retrace, then for the next to begin
        mov     dx, INPUT_STATUS_1
L0FB9B:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     L0FB9B
L0FBA0:
        in      al, dx
        and     al, IS1_VRETRACE
        je      L0FBA0
        mov     dx, DAC_WRITE_INDEX

        ; AX = k = i + step, folded into the range: as is, mirrored, or wrapped
L0FBA8:
        mov     si, word ptr cs_range_count
        mov     ax, di
        add     ax, word ptr cs_range_shift
        cmp     ax, si
        js      L0FBC8
        sub     ax, si
        cmp     ax, si
        js      L0FBC3
        sub     ax, si
        jmp     short L0FBC8
        db      90h                             ; TASM's pad after a short forward jump
L0FBC3:
        sub     si, ax
        dec     si
        mov     ax, si

        ; DS:SI = colour first + AX, 3 bytes each; write its red, green, blue to entry BX
L0FBC8:
        add     ax, word ptr cs_range_first
        mov     si, ax
        shl     si, 1
        add     si, ax
        cli
        mov     al, bl
        out     dx, al
        inc     dx                              ; DAC_DATA
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        lodsb
        out     dx, al
        sti
        dec     dx                              ; DAC_WRITE_INDEX
        inc     di
        inc     bx
        loop    L0FBA8

        ; Clear the flags
        mov     ax, ds
        mov     es, ax
        mov     di, PAL_FLAGS
        mov     cx, DAC_ENTRIES / 2
        mov     ax, 0
        rep stosw
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Unused_Apply_Bounced_Palette ENDP

; void far Build_Remap_Table(int table, int red, int green, int blue, int percent)
;
; Builds colour-remap table `table` (0-23), the 256 bytes at segment remap_tables_seg + 16 * table,
; which maps each colour to the shadow palette's (palette_seg) entry nearest that colour faded
; percent of the way toward red, green, blue (0-63 each). The remap frames draw through it to shade
; or tint what lies under them. Nearest is the least squared distance among the entries within 20
; of the colour in each of red, green and blue, the lowest of equals; entry 0 where none is.
; With percent 1 to 99 only the colours flagged in the shadow palette get a new byte, and only
; flagged entries are candidates. With percent 0 the table becomes the identity; with 100 or more
; (unsigned, so a negative percent too) every byte becomes the entry nearest red, green, blue
; themselves, from all 256. table at [bp+6], red at [bp+8], green at [bp+0Ah], blue at [bp+0Ch],
; percent at [bp+0Eh].
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and the words at L0F7EC to L0F816; saves SI,
; DI, ES and DS. Expects the direction flag clear.
_Build_Remap_Table PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Keep the target colour while DS is the palette
        mov     ax, word ptr remap_red
        mov     bx, word ptr remap_green
        mov     cx, word ptr remap_blue
        mov     word ptr cs_tint_red, ax
        mov     word ptr cs_tint_green, bx
        mov     word ptr cs_tint_blue, cx

        ; AX = 100 - percent: all target at 100 or more, the identity at 0
        mov     ax, PAL_PERCENT_MAX
        sub     ax, word ptr remap_percent
        ja      L0FC22
        jmp     near ptr L0FD8F
L0FC22:
        cmp     ax, PAL_PERCENT_MAX
        js      L0FC2A
        jmp     near ptr L0FD6B

        ; Keep the share of each colour kept, of 256
L0FC2A:
        mov     bx, 100h
        mul     bx
        mov     bx, PAL_PERCENT_MAX
        div     bx
        mov     word ptr cs_keep, ax

        ; BL = the target's share, of 256; keep red, green, blue times it / 256
        mov     ax, word ptr remap_percent
        mov     bx, 100h
        mul     bx
        mov     bx, PAL_PERCENT_MAX
        div     bx
        mov     bx, ax
        mov     al, byte ptr remap_red
        mul     bl
        mov     byte ptr cs_tint_red_share, ah
        mov     al, byte ptr remap_green
        mul     bl
        mov     byte ptr cs_tint_green_share, ah
        mov     al, byte ptr remap_blue
        mul     bl
        mov     byte ptr cs_tint_blue_share, ah

        ; ES = the table (16 paragraphs each), DS = the shadow palette; from colour 0
        mov     bx, word ptr remap_table
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        mov     ax, word ptr _remap_tables_seg
        add     ax, bx
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     word ptr cs_color, 0

        ; A colour not flagged keeps its byte
L0FC83:
        mov     si, word ptr cs_color
        add     si, PAL_FLAGS
        lodsb
        or      al, al
        jne     L0FC94
        jmp     near ptr L0FD54

        ; Blend it: its red, green, blue times the share kept / 256, plus the target's share
L0FC94:
        mov     si, word ptr cs_color
        mov     ax, si
        shl     si, 1
        add     si, ax
        mov     bl, byte ptr cs_keep
        lodsb
        mul     bl
        add     ah, byte ptr cs_tint_red_share
        mov     byte ptr cs_blend_red, ah
        lodsb
        mul     bl
        add     ah, byte ptr cs_tint_green_share
        mov     byte ptr cs_blend_green, ah
        lodsb
        mul     bl
        add     ah, byte ptr cs_tint_blue_share
        mov     byte ptr cs_blend_blue, ah

        ; Nearest so far entry 0, at a distance more than any; DS:SI = the colours, DI = the
        ; entry, CX = entries left
        mov     word ptr cs_nearest, 0
        mov     word ptr cs_nearest_dist, 10000
        mov     cx, DAC_ENTRIES
        mov     si, 0
        mov     di, 0

        ; Step SI past the entry; if it is flagged, step back and take its distance in red,
        ; green, blue (BL, BH, AL), skipping it as soon as one is more than 20
L0FCE2:
        mov     al, byte ptr [di+PAL_FLAGS]
        add     si, 3
        or      al, al
        je      L0FD47
        sub     si, 3
        lodsb
        sub     al, byte ptr cs_blend_red
        jns     L0FCFA
        neg     al
L0FCFA:
        add     si, 2
        cmp     al, 21
        jns     L0FD47
        sub     si, 2
        mov     bl, al
        lodsb
        sub     al, byte ptr cs_blend_green
        jns     L0FD10
        neg     al
L0FD10:
        inc     si
        cmp     al, 21
        jns     L0FD47
        dec     si
        mov     bh, al
        lodsb
        sub     al, byte ptr cs_blend_blue
        jns     L0FD22
        neg     al
L0FD22:
        cmp     al, 21
        jns     L0FD47

        ; DX = the squared distance; keep the entry if it is nearer than the nearest so far
        mul     al
        mov     dx, ax
        mov     al, bl
        mul     al
        add     dx, ax
        mov     al, bh
        mul     al
        add     dx, ax
        cmp     dx, word ptr cs_nearest_dist
        jae     L0FD47
        mov     word ptr cs_nearest_dist, dx
        mov     word ptr cs_nearest, di

        ; Next entry, until all 256 are done; then the colour's byte is the nearest
L0FD47:
        inc     di
        loop    L0FCE2
        mov     di, word ptr cs_color
        mov     al, byte ptr cs_nearest
        stosb

        ; Next colour, until all 256 are done
L0FD54:
        mov     ax, word ptr cs_color
        inc     ax
        mov     word ptr cs_color, ax
        cmp     ah, 0
        jne     L0FD65
        jmp     near ptr L0FC83
L0FD65:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; No fade: the identity, each colour its own byte
L0FD6B:
        mov     ax, word ptr remap_table
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        shl     ax, 1
        add     ax, word ptr _remap_tables_seg
        mov     es, ax
        mov     di, 0
        mov     al, 0
        mov     cx, DAC_ENTRIES
L0FD84:
        stosb
        inc     al
        loop    L0FD84
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Full fade: ES = the table, DS:SI = the colours, DI = the entry, CX = entries left;
        ; nearest so far entry 0, at a distance more than any
L0FD8F:
        mov     bx, word ptr remap_table
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        shl     bx, 1
        mov     ax, word ptr _remap_tables_seg
        add     ax, bx
        mov     es, ax
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     word ptr cs_nearest, 0
        mov     word ptr cs_nearest_dist, 10000
        mov     cx, DAC_ENTRIES
        mov     si, 0
        mov     di, 0

        ; The entry's distance from the target in red, green, blue (BL, BH, AL), skipping it as
        ; soon as one is more than 20; flags are not looked at
L0FDBD:
        lodsb
        sub     al, byte ptr cs_tint_red
        jns     L0FDC7
        neg     al
L0FDC7:
        add     si, 2
        cmp     al, 21
        jns     L0FE14
        sub     si, 2
        mov     bl, al
        lodsb
        sub     al, byte ptr cs_tint_green
        jns     L0FDDD
        neg     al
L0FDDD:
        inc     si
        cmp     al, 21
        jns     L0FE14
        dec     si
        mov     bh, al
        lodsb
        sub     al, byte ptr cs_tint_blue
        jns     L0FDEF
        neg     al
L0FDEF:
        cmp     al, 21
        jns     L0FE14

        ; DX = the squared distance; keep the entry if it is nearer than the nearest so far
        mul     al
        mov     dx, ax
        mov     al, bl
        mul     al
        add     dx, ax
        mov     al, bh
        mul     al
        add     dx, ax
        cmp     dx, word ptr cs_nearest_dist
        jns     L0FE14
        mov     word ptr cs_nearest_dist, dx
        mov     word ptr cs_nearest, di

        ; Next entry, until all 256 are done; then every byte of the table is the nearest
L0FE14:
        inc     di
        loop    L0FDBD
        mov     di, 0
        mov     al, byte ptr cs_nearest
        mov     cx, DAC_ENTRIES
        rep stosb
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Build_Remap_Table ENDP

; void far Load_Picture_Palette(unsigned pic, int frame)
;
; Copies a picture's palette into the shadow palette (palette_seg) and flags the entries it sets, for
; Apply_Palette to load. Called for pictures whose header has a palette record (PIC_PALETTE nonzero).
; pic ([bp+6]) is the segment of the picture's header; frame ([bp+8]), from 0, picks the colours:
; frame 0, or any frame of a picture without per-frame colours, takes the record's own colours,
; and frame n of one with them takes frame record n, which may change no colours at all.
; A picture held in expanded memory (PIC_EMM_HANDLE nonzero) is read through the EMS page frame
; (emm_page_frame), its first logical page mapped into physical pages 0 and 1 both.
; LATENT BUG: page 1 should get the next logical page, as Draw_EMM_Animation_Frame maps it, so a
; palette past the first 16K would read the wrong bytes; the game's pictures in expanded memory
; keep their palettes within it
;
; Returns nothing; EMS errors are ignored, and the mapping is left in place. Changes AX, BX, CX,
; DX and the flags; saves SI, DI, ES and DS. Does not check that the entries fit in the 256.
; Expects the direction flag clear.
_Load_Picture_Palette PROC FAR
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS = the picture's header, ES = the shadow palette, CX = frame
        mov     cx, pal_frame
        mov     ax, pal_pic
        mov     dx, word ptr _palette_seg
        mov     ds, ax
        mov     es, dx

        ; In expanded memory: map it in first; else DS:DI = the header at pic:0
        mov     bl, byte ptr ds:[PIC_EMM_HANDLE]
        cmp     bl, 0
        jne     L0FE99
        mov     di, 0

        ; DS:SI = DS:BX = the palette record (offset from the header)
L0FE4A:
        mov     si, PIC_PALETTE
        add     si, di
        lodsw
        add     ax, di
        mov     si, ax
        mov     bx, ax

        ; Frame 0, or no per-frame colours: take the record's own colours
        cmp     cx, 0
        je      L0FE89
        cmp     byte ptr [bx+PALR_PER_FRAME], 0
        je      L0FE89

        ; Frame n: DS:SI = frame record n (4 bytes each, from n = 1)
        dec     cx
        shl     cx, 1
        shl     cx, 1
        add     si, cx
        add     si, PALR_FRAMES

        ; DX = its colours' offset, AL = the first entry, AH = the count (0: nothing changes)
        lodsw
        mov     dx, ax
        add     dx, di
        lodsw
        cmp     ah, 0
        je      L0FE83

        ; CX = count, DI = first entry, SI = the colours
        mov     cl, ah
        xor     ch, ch
        xor     ah, ah
        mov     di, ax
        mov     si, dx
        jmp     short L0FEC5
        db      90h                             ; TASM's pad after a short forward jump
L0FE83:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; The record's own colours: SI = colours' offset, DI = first entry, CX = count
L0FE89:
        lodsw
        mov     dx, ax
        add     dx, di
        lodsw
        mov     di, ax
        lodsw
        mov     cx, ax
        mov     si, dx
        jmp     short L0FEC5
        db      90h                             ; TASM's pad after a short forward jump

        ; Expanded memory: DI = the header's offset in its page, DX = the handle
L0FE99:
        mov     di, word ptr ds:[PIC_EMM_OFFSET]
        xor     bh, bh
        mov     dx, bx

        ; EMS: map the picture's first logical page into physical page 0, then page 1 as well
        push    dx
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     bl, byte ptr ds:[PIC_EMM_PAGE]
        xor     bh, bh
        int     INT_EMS
        pop     dx
        mov     bl, byte ptr ds:[PIC_EMM_PAGE]
        xor     bh, bh
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        int     INT_EMS

        ; DS:DI = the header in the page frame (emm_page_frame, read from DGROUP)
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _emm_page_frame
        mov     ds, ax
        jmp     short L0FE4A

        ; Copy CX colours from DS:SI to entries DI.. of the shadow palette, flagging each
L0FEC5:
        mov     bx, di
        shl     di, 1
        add     di, bx
        add     bx, PAL_FLAGS
L0FECF:
        movsw
        movsb
        mov     byte ptr es:[bx], 1
        inc     bx
        loop    L0FECF
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Load_Picture_Palette ENDP

VGAPAL_TEXT ENDS
        END

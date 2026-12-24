; Segment at file offset 0xF7E0, written in assembly (ASSEMBLY.md: files written in assembly).
; The VGA palette: loading the shadow palette into the DAC, whole or faded toward black or a
; colour, colour cycling straight to the DAC, the colour-remap tables, and a picture's palette.
;
; The shadow palette (PALETTE.C) lives in segment palette_seg: DAC_BYTES bytes of red, green, blue
; (0-63 each) for the 256 DAC entries, then at PAL_FLAGS one flag byte per entry, nonzero where
; the entry has changed since the DAC was last loaded. The routines that write the DAC write only
; the flagged entries (the cycling ones a range) and then clear every flag.

        INCLUDE HARDWARE.INC
        INCLUDE TYPES.INC

; The shadow palette's segment (palette_seg)
PAL_FLAGS       EQU     DAC_BYTES       ; offset of the flag bytes, one per DAC entry
PAL_RETRACE_ENTRIES EQU 80h             ; DAC entries written in one vertical retrace
PAL_PERCENT_MAX EQU     100             ; a fade's percent: 0 the palette as it is, 100 all target
PAL_SHARE_ONE   EQU     100h            ; a share of a colour, in 256ths: 100h is all of it

; Build_Remap_Table's search for the nearest entry
REMAP_NEAR      EQU     21              ; an entry is a candidate only if each of its red, green
                                        ; and blue is less than this from the colour's
REMAP_FAR       EQU     10000           ; a squared distance more than any candidate's (3 * 20 * 20)

; A picture's palette record (offsets are from the picture's header, Picture_Header, whose
; palette_offset gives the record's)
PALR_COLOURS    EQU     00h             ; word: offset of the colours, 3 bytes each
PALR_FIRST      EQU     02h             ; word: first DAC entry they replace
PALR_COUNT      EQU     04h             ; word: number of entries
PALR_PER_FRAME  EQU     06h             ; byte: nonzero if frames 1 on have their own colours
PALR_FRAMES     EQU     08h             ; frame n's record (n from 1) at 4 * (n - 1) from here:
PALR_FRAME_SIZE EQU     4               ; word: offset of its colours, byte: first, byte: count

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
        EXTRN   _remap_tables_seg:WORD                    ; segment of the 24 colour-remap tables, 256 bytes each
        EXTRN   _palette_seg:WORD                    ; segment of the shadow palette
        EXTRN   _emm_page_frame:WORD                    ; segment of the EMS page frame
_DATA   ENDS

VGAPAL_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:VGAPAL_TEXT, DS:DGROUP
        PUBLIC  _Apply_Palette, _Apply_Faded_Palette, _Apply_Tinted_Palette, _Apply_Rotated_Palette
        PUBLIC  _Unused_Apply_Bounced_Palette
        PUBLIC  _Build_Remap_Table, _Load_Picture_Palette

; Variables in the code segment, which the routines use while DS points at the shadow palette
cs_tint_red LABEL WORD
        db      0, 0                            ; Apply_Tinted_Palette: the tint's share of red;
                                                ; Build_Remap_Table: target red
cs_tint_blue LABEL WORD
        db      0, 0                            ; Apply_Tinted_Palette: the tint's share of blue;
                                                ; Build_Remap_Table: target blue
cs_tint_green LABEL WORD
        db      0, 0                            ; Apply_Tinted_Palette: the tint's share of green;
                                                ; Build_Remap_Table: target green
cs_upper_dest LABEL WORD
        db      0, 0                            ; Apply_Rotated_Palette: first DAC entry of the upper part
cs_upper_count LABEL WORD
        db      0, 0                            ; Apply_Rotated_Palette: entries in the upper part
cs_upper_src LABEL WORD
        db      0, 0                            ; Apply_Rotated_Palette: its first colour in the shadow
cs_lower_dest LABEL WORD
        db      0, 0                            ; Apply_Rotated_Palette: first DAC entry of the lower part
cs_lower_count LABEL WORD
        db      0, 0                            ; Apply_Rotated_Palette: entries in the lower part
cs_lower_src LABEL WORD
        db      0, 0                            ; Apply_Rotated_Palette: its first colour in the shadow
cs_range_first LABEL WORD
        db      0, 0                            ; Unused_Apply_Bounced_Palette: first entry of the range
cs_range_count LABEL WORD
        db      0, 0                            ; Unused_Apply_Bounced_Palette: entries in the range
cs_range_shift LABEL WORD
        db      0, 0                            ; Unused_Apply_Bounced_Palette: step, modulo twice the entries
cs_nearest LABEL WORD
        db      0, 0                            ; Build_Remap_Table: nearest entry found so far
cs_nearest_dist LABEL WORD
        db      0, 0                            ; Build_Remap_Table: its squared distance
cs_blend_red LABEL WORD
        db      0, 0                            ; Build_Remap_Table: blended colour's red
cs_blend_green LABEL WORD
        db      0, 0                            ; Build_Remap_Table: blended colour's green
cs_blend_blue LABEL WORD
        db      0, 0                            ; Build_Remap_Table: blended colour's blue
cs_keep LABEL WORD
        db      0, 0                            ; share of the palette's own colour, of 256
cs_color LABEL WORD
        db      0, 0                            ; Build_Remap_Table: colour being remapped
cs_tint_red_share LABEL WORD
        db      0, 0                            ; Build_Remap_Table: red of the target's share
cs_tint_green_share LABEL WORD
        db      0, 0                            ; Build_Remap_Table: green of the target's share
cs_tint_blue_share LABEL WORD
        db      0, 0                            ; Build_Remap_Table: blue of the target's share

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
pal_entry:
        cmp     cx, 0
        jne     pal_test_flag
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
pal_wait_end:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     pal_wait_end
pal_wait_start:
        in      al, dx
        and     al, IS1_VRETRACE
        je      pal_wait_start

        ; Step SI past the entry; if it is flagged, step back and write its red, green, blue
pal_test_flag:
        add     si, 3
        cmp     byte ptr [di], 0
        je      pal_next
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
pal_next:
        inc     di
        inc     bx
        cmp     bh, 0
        je      pal_entry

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
; The shadow palette keeps its colours.
;
; percent (stack): how far to fade, 0-100. 0 or less loads the palette as it is (Apply_Palette);
; 100 or more (unsigned, so a negative percent too) writes the entries black.
;
; Returns nothing. Changes AX, BX, CX, DX and the flags; saves SI, DI, ES and DS. Turns
; interrupts off for each entry's four writes. Expects the direction flag clear.
_Apply_Faded_Palette PROC FAR
        ARG     percent:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; AX = 100 - percent: black at 100 or more, the palette as it is at 0
        mov     ax, PAL_PERCENT_MAX
        sub     ax, percent
        jbe     fade_black
        cmp     ax, PAL_PERCENT_MAX
        jns     fade_none

        ; AL = the share of each colour kept, of 256
        mov     bx, PAL_SHARE_ONE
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
fade_entry:
        cmp     cx, 0
        jne     fade_test_flag
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
fade_wait_end:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     fade_wait_end
fade_wait_start:
        in      al, dx
        and     al, IS1_VRETRACE
        je      fade_wait_start

        ; Step SI past the entry; if it is flagged, step back and write its red, green, blue,
        ; each times the share / 256
fade_test_flag:
        add     si, 3
        cmp     byte ptr [di], 0
        je      fade_next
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
fade_next:
        inc     di
        inc     bh
        cmp     bh, 0
        jne     fade_entry
        jmp     short fade_clear_flags
        ; TASM's pad after the short jump, then an epilogue that is never reached:
        ; pop ds, es, di, si, bp; retf
        db      90h, 1Fh, 7, 5Fh, 5Eh, 5Dh, 0CBh

        ; No fade: load the shadow palette as it is
fade_none:
        call    _Apply_Palette
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Full fade: DS:DI = the flags, BX = the entry, CX = writes left before a wait
fade_black:
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     si, 0
        mov     bx, 0
        mov     di, PAL_FLAGS
        mov     cx, 0

        ; Batch used up: wait for the end of any retrace, then for the next to begin
black_entry:
        cmp     cx, 0
        jne     black_test_flag
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
black_wait_end:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     black_wait_end
black_wait_start:
        in      al, dx
        and     al, IS1_VRETRACE
        je      black_wait_start

        ; A flagged entry becomes black
black_test_flag:
        add     si, 3
        cmp     byte ptr [di], 0
        je      black_next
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
black_next:
        inc     di
        inc     bx
        cmp     bh, 0
        je      black_entry

        ; Clear the flags
fade_clear_flags:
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
; A combat spell's flash of its realm's colour calls it.
;
; percent (stack): how far toward the colour, 0-100; 0 or less loads the palette as it is
; (Apply_Palette). red, green, blue (stack): the colour, 0-63 each. At percent 100 or more
; (unsigned) it writes every flagged entry, entry 0 too, as the tint left in cs_tint_red to
; cs_tint_green by the last call that blended or by Build_Remap_Table, not as red, green, blue.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, cs_tint_red to cs_tint_green and cs_keep;
; saves SI, DI, ES and DS. Turns interrupts off for each entry's four writes. Expects the
; direction flag clear.
_Apply_Tinted_Palette PROC FAR
        ARG     percent:WORD, red:WORD, green:WORD, blue:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; AX = 100 - percent: all tint at 100 or more, the palette as it is at 0
        mov     ax, PAL_PERCENT_MAX
        sub     ax, percent
        ja      tint_not_full
        jmp     near ptr tint_full
tint_not_full:
        cmp     ax, PAL_PERCENT_MAX
        js      tint_blend
        jmp     near ptr tint_none

        ; Keep the share of each colour kept, of 256
tint_blend:
        mov     bx, PAL_SHARE_ONE
        mul     bx
        mov     bx, PAL_PERCENT_MAX
        div     bx
        mov     word ptr cs:cs_keep, ax

        ; BL = the tint's share, of 256; keep red, green, blue times it / 256
        mov     ax, percent
        mov     bx, PAL_SHARE_ONE
        mul     bx
        mov     bx, PAL_PERCENT_MAX
        div     bx
        mov     bx, ax
        mov     ax, red
        mul     bl
        mov     al, ah
        xor     ah, ah
        mov     word ptr cs:cs_tint_red, ax
        mov     ax, green
        mul     bl
        mov     al, ah
        xor     ah, ah
        mov     word ptr cs:cs_tint_green, ax
        mov     ax, blue
        mul     bl
        mov     al, ah
        xor     ah, ah
        mov     word ptr cs:cs_tint_blue, ax

        ; DS:SI = the colours from entry 1, BL = the share kept, BH = the entry, CX = writes
        ; left before a wait, DS:DI = the flags
        mov     si, 3
        mov     bx, word ptr cs:cs_keep
        mov     bh, 1
        mov     di, PAL_FLAGS + 3               ; BUG: in the flash of a combat spell's realm colour, colours
                                                ; 254 and 255 stay untinted unless the two bytes after the
                                                ; flags, which nothing writes, happen to be nonzero. DI starts
                                                ; 3 bytes on, as SI does for the colours, rather than 1, so
                                                ; entry n is tested by entry n + 2's flag; the flash, the only
                                                ; caller, flags every entry first.
        mov     cx, 0
        mov     ax, word ptr _palette_seg
        mov     ds, ax

        ; Batch used up: wait for the end of any retrace, then for the next to begin
tint_entry:
        cmp     cx, 0
        jne     tint_test_flag
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
tint_wait_end:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     tint_wait_end
tint_wait_start:
        in      al, dx
        and     al, IS1_VRETRACE
        je      tint_wait_start

        ; Step SI past the entry; if it is flagged, step back and write its red, green, blue,
        ; each times the share kept / 256, plus the tint's
tint_test_flag:
        add     si, 3
        cmp     byte ptr [di], 0
        je      tint_next
        mov     dx, DAC_WRITE_INDEX
        sub     si, 3
        cli
        mov     al, bh
        out     dx, al
        inc     dx                              ; DAC_DATA
        lodsb
        mul     bl
        mov     al, ah
        add     al, byte ptr cs:cs_tint_red
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        add     al, byte ptr cs:cs_tint_green
        out     dx, al
        lodsb
        mul     bl
        mov     al, ah
        add     al, byte ptr cs:cs_tint_blue
        out     dx, al
        sti
        dec     cx

        ; Next entry, until entry 255 is done
tint_next:
        inc     di
        inc     bh
        cmp     bh, 0
        jne     tint_entry
        jmp     short tint_clear_flags
        db      90h                             ; TASM's pad after a short forward jump

        ; No fade: load the shadow palette as it is
tint_none:
        call    _Apply_Palette
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Full fade: DS:DI = the flags, BX = the entry, CX = writes left before a wait
tint_full:
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     bx, 0
        mov     di, PAL_FLAGS
        mov     cx, 0

        ; Batch used up: wait for the end of any retrace, then for the next to begin
full_entry:
        cmp     cx, 0
        jne     full_test_flag
        mov     dx, INPUT_STATUS_1
        mov     cx, PAL_RETRACE_ENTRIES
full_wait_end:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     full_wait_end
full_wait_start:
        in      al, dx
        and     al, IS1_VRETRACE
        je      full_wait_start

        ; A flagged entry becomes the kept tint (SI, the caller's, is stepped but never read)
full_test_flag:
        add     si, 3
        cmp     byte ptr [di], 0
        je      full_next
        mov     dx, DAC_WRITE_INDEX
        sub     si, 3
        cli
        mov     al, bl
        out     dx, al
        inc     dx                              ; DAC_DATA
        mov     al, byte ptr cs:cs_tint_red     ; LATENT BUG: at 100 percent or more the flagged entries
                                                ; would take the tint left by the last call that blended, or the
                                                ; colour Build_Remap_Table last aimed at, not red, green, blue.
                                                ; tint_full writes cs_tint_red, cs_tint_green and cs_tint_blue
                                                ; and never reads the arguments; the flash of a combat spell's
                                                ; realm colour, the only caller, goes no further than 40 percent.
        out     dx, al
        mov     al, byte ptr cs:cs_tint_green
        out     dx, al
        mov     al, byte ptr cs:cs_tint_blue
        out     dx, al
        sti
        dec     cx

        ; Next entry, until all 256 are done
full_next:
        inc     di
        inc     bx
        cmp     bh, 0
        je      full_entry

        ; Clear the flags
tint_clear_flags:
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
; too. The notices' cycling colours use it.
;
; first, count, step (stack): the first entry cycled, how many, and how far the cycle has moved
; (unsigned); count 0 divides by zero.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, step's stack slot (to step mod count) and
; cs_upper_dest to cs_lower_src; saves SI, DI, ES and DS. Turns interrupts off for each entry's
; four writes. Expects the direction flag clear.
_Apply_Rotated_Palette PROC FAR
        ARG     first:WORD, count:WORD, step:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; step = step mod count
        mov     dx, 0
        mov     ax, step
        mov     bx, count
        div     bx
        mov     step, dx

        ; Upper part: colours first.. (count - step of them) to entries first + step..
        add     dx, first
        mov     word ptr cs:cs_upper_dest, dx
        mov     ax, count
        sub     ax, step
        mov     word ptr cs:cs_upper_count, ax
        mov     ax, first
        mov     word ptr cs:cs_upper_src, ax

        ; Lower part: colours first + count - step.. (step of them) to entries first..
        mov     ax, first
        mov     word ptr cs:cs_lower_dest, ax
        mov     ax, step
        mov     word ptr cs:cs_lower_count, ax
        mov     ax, count
        sub     ax, step
        add     ax, first
        mov     word ptr cs:cs_lower_src, ax

        ; DS:SI = the upper part's colours (3 bytes each), BX = its first entry, CX = its count
        mov     ax, word ptr _palette_seg
        mov     ds, ax
        mov     si, word ptr cs:cs_upper_src
        mov     ax, si
        shl     si, 1
        add     si, ax
        mov     bx, word ptr cs:cs_upper_dest
        mov     cx, word ptr cs:cs_upper_count

        ; Wait for the end of any retrace, then for the next to begin
        mov     dx, INPUT_STATUS_1
rot_upper_wait_end:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     rot_upper_wait_end
rot_upper_wait_start:
        in      al, dx
        and     al, IS1_VRETRACE
        je      rot_upper_wait_start

        ; Write the upper part's red, green, blue
        mov     dx, DAC_WRITE_INDEX
rot_upper_entry:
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
        loop    rot_upper_entry

        ; DS:SI = the lower part's colours, BX = its first entry, CX = its count (none if step
        ; is 0)
        mov     si, word ptr cs:cs_lower_src
        mov     ax, si
        shl     si, 1
        add     si, ax
        mov     bx, word ptr cs:cs_lower_dest
        mov     cx, word ptr cs:cs_lower_count
        cmp     cx, 0
        je      rot_clear_flags

        ; Wait for the end of any retrace, then for the next to begin
        mov     dx, INPUT_STATUS_1
rot_lower_wait_end:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     rot_lower_wait_end
rot_lower_wait_start:
        in      al, dx
        and     al, IS1_VRETRACE
        je      rot_lower_wait_start

        ; Write the lower part's red, green, blue
        mov     dx, DAC_WRITE_INDEX
rot_lower_entry:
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
        loop    rot_lower_entry

        ; Clear the flags
rot_clear_flags:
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
; vertical retrace, then clears all 256 flags.
;
; first, count, step (stack): the first entry cycled, how many, and how far the cycle has moved
; (unsigned); count 0 divides by zero.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags, step's stack slot (to step mod 2 * count)
; and cs_range_first to cs_range_shift; saves SI, DI, ES and DS. Turns interrupts off for each
; entry's four writes. Expects the direction flag clear.
_Unused_Apply_Bounced_Palette PROC FAR
        ARG     first:WORD, count:WORD, step:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; step = step mod (2 * count); keep it, first and count while DS is the palette
        mov     dx, 0
        mov     ax, step
        mov     bx, count
        shl     bx, 1
        div     bx
        mov     step, dx
        mov     word ptr cs:cs_range_shift, dx
        mov     bx, first
        mov     word ptr cs:cs_range_first, bx
        mov     cx, count
        mov     word ptr cs:cs_range_count, cx

        ; DI = i, BX = DAC entry first + i, CX = entries left, DS = the shadow palette
        mov     di, 0
        mov     ax, word ptr _palette_seg
        mov     ds, ax

        ; Wait for the end of any retrace, then for the next to begin
        mov     dx, INPUT_STATUS_1
bounce_wait_end:
        in      al, dx
        and     al, IS1_VRETRACE
        jne     bounce_wait_end
bounce_wait_start:
        in      al, dx
        and     al, IS1_VRETRACE
        je      bounce_wait_start
        mov     dx, DAC_WRITE_INDEX

        ; AX = k = i + step, folded into the range: as is below count, mirrored below
        ; 2 * count, else wrapped
bounce_entry:
        mov     si, word ptr cs:cs_range_count
        mov     ax, di
        add     ax, word ptr cs:cs_range_shift
        cmp     ax, si
        js      bounce_write
        sub     ax, si
        cmp     ax, si
        js      bounce_mirror
        sub     ax, si
        jmp     short bounce_write
        db      90h                             ; TASM's pad after a short forward jump
bounce_mirror:
        sub     si, ax                          ; count - 1 - (k - count)
        dec     si
        mov     ax, si

        ; DS:SI = colour first + AX, 3 bytes each; write its red, green, blue to entry BX
bounce_write:
        add     ax, word ptr cs:cs_range_first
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
        loop    bounce_entry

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
; themselves, from all 256.
;
; table (stack, named remap_table, since TABLE is a TASM directive): the table built, 0-23.
; red, green, blue (stack): the colour it fades toward, 0-63 each. percent (stack): how far
; toward it, 0-100.
;
; Returns nothing. Changes AX, BX, CX, DX, the flags and cs_tint_red to cs_tint_blue_share;
; saves SI, DI, ES and DS. Expects the direction flag clear.
_Build_Remap_Table PROC FAR
        ARG     remap_table:WORD, red:WORD, green:WORD, blue:WORD, percent:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; Keep the target colour while DS is the palette
        mov     ax, word ptr red
        mov     bx, word ptr green
        mov     cx, word ptr blue
        mov     word ptr cs:cs_tint_red, ax
        mov     word ptr cs:cs_tint_green, bx
        mov     word ptr cs:cs_tint_blue, cx

        ; AX = 100 - percent: all target at 100 or more, the identity at 0
        mov     ax, PAL_PERCENT_MAX
        sub     ax, word ptr percent
        ja      remap_not_full
        jmp     near ptr remap_full
remap_not_full:
        cmp     ax, PAL_PERCENT_MAX
        js      remap_blend_shares
        jmp     near ptr remap_identity

        ; Keep the share of each colour kept, of 256
remap_blend_shares:
        mov     bx, PAL_SHARE_ONE
        mul     bx
        mov     bx, PAL_PERCENT_MAX
        div     bx
        mov     word ptr cs:cs_keep, ax

        ; BL = the target's share, of 256; keep red, green, blue times it / 256
        mov     ax, word ptr percent
        mov     bx, PAL_SHARE_ONE
        mul     bx
        mov     bx, PAL_PERCENT_MAX
        div     bx
        mov     bx, ax
        mov     al, byte ptr red
        mul     bl
        mov     byte ptr cs:cs_tint_red_share, ah
        mov     al, byte ptr green
        mul     bl
        mov     byte ptr cs:cs_tint_green_share, ah
        mov     al, byte ptr blue
        mul     bl
        mov     byte ptr cs:cs_tint_blue_share, ah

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
        mov     word ptr cs:cs_color, 0

        ; A colour not flagged keeps its byte
remap_color:
        mov     si, word ptr cs:cs_color
        add     si, PAL_FLAGS
        lodsb
        or      al, al
        jne     remap_blend
        jmp     near ptr remap_next_color

        ; Blend it: its red, green, blue times the share kept / 256, plus the target's share
remap_blend:
        mov     si, word ptr cs:cs_color
        mov     ax, si
        shl     si, 1
        add     si, ax
        mov     bl, byte ptr cs:cs_keep
        lodsb
        mul     bl
        add     ah, byte ptr cs:cs_tint_red_share
        mov     byte ptr cs:cs_blend_red, ah
        lodsb
        mul     bl
        add     ah, byte ptr cs:cs_tint_green_share
        mov     byte ptr cs:cs_blend_green, ah
        lodsb
        mul     bl
        add     ah, byte ptr cs:cs_tint_blue_share
        mov     byte ptr cs:cs_blend_blue, ah

        ; Nearest so far entry 0, at a distance more than any; DS:SI = the colours, DI = the
        ; entry, CX = entries left
        mov     word ptr cs:cs_nearest, 0
        mov     word ptr cs:cs_nearest_dist, REMAP_FAR
        mov     cx, DAC_ENTRIES
        mov     si, 0
        mov     di, 0

        ; Step SI past the entry; if it is flagged, step back and take its distance in red,
        ; green, blue (BL, BH, AL), skipping it as soon as one is more than 20 (SI stepped
        ; past the entry first)
remap_candidate:
        mov     al, byte ptr [di+PAL_FLAGS]
        add     si, 3
        or      al, al
        je      remap_next_candidate
        sub     si, 3
        lodsb
        sub     al, byte ptr cs:cs_blend_red
        jns     remap_red_diff
        neg     al
remap_red_diff:
        add     si, 2
        cmp     al, REMAP_NEAR
        jns     remap_next_candidate
        sub     si, 2
        mov     bl, al
        lodsb
        sub     al, byte ptr cs:cs_blend_green
        jns     remap_green_diff
        neg     al
remap_green_diff:
        inc     si
        cmp     al, REMAP_NEAR
        jns     remap_next_candidate
        dec     si
        mov     bh, al
        lodsb
        sub     al, byte ptr cs:cs_blend_blue
        jns     remap_blue_diff
        neg     al
remap_blue_diff:
        cmp     al, REMAP_NEAR
        jns     remap_next_candidate

        ; DX = the squared distance; keep the entry if it is nearer than the nearest so far
        mul     al
        mov     dx, ax
        mov     al, bl
        mul     al
        add     dx, ax
        mov     al, bh
        mul     al
        add     dx, ax
        cmp     dx, word ptr cs:cs_nearest_dist
        jae     remap_next_candidate
        mov     word ptr cs:cs_nearest_dist, dx
        mov     word ptr cs:cs_nearest, di

        ; Next entry, until all 256 are done; then the colour's byte is the nearest
remap_next_candidate:
        inc     di
        loop    remap_candidate
        mov     di, word ptr cs:cs_color
        mov     al, byte ptr cs:cs_nearest
        stosb

        ; Next colour, until all 256 are done
remap_next_color:
        mov     ax, word ptr cs:cs_color
        inc     ax
        mov     word ptr cs:cs_color, ax
        cmp     ah, 0
        jne     remap_done
        jmp     near ptr remap_color
remap_done:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; No fade: the identity, each colour its own byte
remap_identity:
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
remap_identity_entry:
        stosb
        inc     al
        loop    remap_identity_entry
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; Full fade: ES = the table, DS:SI = the colours, DI = the entry, CX = entries left;
        ; nearest so far entry 0, at a distance more than any
remap_full:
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
        mov     word ptr cs:cs_nearest, 0
        mov     word ptr cs:cs_nearest_dist, REMAP_FAR
        mov     cx, DAC_ENTRIES
        mov     si, 0
        mov     di, 0

        ; The entry's distance from the target in red, green, blue (BL, BH, AL), skipping it as
        ; soon as one is more than 20 (SI stepped past the entry first); flags are not looked at
remap_full_candidate:
        lodsb
        sub     al, byte ptr cs:cs_tint_red
        jns     remap_full_red_diff
        neg     al
remap_full_red_diff:
        add     si, 2
        cmp     al, REMAP_NEAR
        jns     remap_full_next
        sub     si, 2
        mov     bl, al
        lodsb
        sub     al, byte ptr cs:cs_tint_green
        jns     remap_full_green_diff
        neg     al
remap_full_green_diff:
        inc     si
        cmp     al, REMAP_NEAR
        jns     remap_full_next
        dec     si
        mov     bh, al
        lodsb
        sub     al, byte ptr cs:cs_tint_blue
        jns     remap_full_blue_diff
        neg     al
remap_full_blue_diff:
        cmp     al, REMAP_NEAR
        jns     remap_full_next

        ; DX = the squared distance; keep the entry if it is nearer than the nearest so far
        ; (a signed test, but every distance is far below 8000h)
        mul     al
        mov     dx, ax
        mov     al, bl
        mul     al
        add     dx, ax
        mov     al, bh
        mul     al
        add     dx, ax
        cmp     dx, word ptr cs:cs_nearest_dist
        jns     remap_full_next
        mov     word ptr cs:cs_nearest_dist, dx
        mov     word ptr cs:cs_nearest, di

        ; Next entry, until all 256 are done; then every byte of the table is the nearest
remap_full_next:
        inc     di
        loop    remap_full_candidate
        mov     di, 0
        mov     al, byte ptr cs:cs_nearest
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
; Apply_Palette to load. Called for pictures whose header has a palette record (palette_offset
; nonzero). Frame 0, or any frame of a picture without per-frame colours, takes the record's own
; colours, and frame n of one with them takes frame record n, which may change no colours at all.
; A picture held in expanded memory (emm_handle nonzero) is read through the EMS page frame
; (emm_page_frame), its first logical page mapped into physical pages 0 and 1 both.
;
; pic (stack): the segment of the picture's header. frame (stack): the frame being drawn, from 0.
;
; Returns nothing; EMS errors are ignored, and the mapping is left in place. Changes AX, BX, CX,
; DX and the flags; saves SI, DI, ES and DS. Does not check that the entries fit in the 256.
; Expects the direction flag clear.
_Load_Picture_Palette PROC FAR
        ARG     pic:WORD, frame:WORD
        push    bp
        mov     bp, sp
        push    si
        push    di
        push    es
        push    ds

        ; DS = the picture's header, ES = the shadow palette, CX = frame
        mov     cx, frame
        mov     ax, pic
        mov     dx, word ptr _palette_seg
        mov     ds, ax
        mov     es, dx

        ; In expanded memory: map it in first; else DS:DI = the header at pic:0
        mov     bl, byte ptr ds:[Picture_Header_emm_handle]
        cmp     bl, 0
        jne     ppal_emm
        mov     di, 0

        ; DS:SI = DS:BX = the palette record (offset from the header)
ppal_record:
        mov     si, Picture_Header_palette_offset
        add     si, di
        lodsw
        add     ax, di
        mov     si, ax
        mov     bx, ax

        ; Frame 0, or no per-frame colours: take the record's own colours
        cmp     cx, 0
        je      ppal_own_colours
        cmp     byte ptr [bx+PALR_PER_FRAME], 0
        je      ppal_own_colours

        ; Frame n: DS:SI = frame record n (PALR_FRAME_SIZE bytes each, from n = 1)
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
        je      ppal_no_colours

        ; CX = count, DI = first entry, SI = the colours
        mov     cl, ah
        xor     ch, ch
        xor     ah, ah
        mov     di, ax
        mov     si, dx
        jmp     short ppal_copy
        db      90h                             ; TASM's pad after a short forward jump
ppal_no_colours:
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret

        ; The record's own colours: SI = the colours (PALR_COLOURS), DI = first entry
        ; (PALR_FIRST), CX = count (PALR_COUNT)
ppal_own_colours:
        lodsw
        mov     dx, ax
        add     dx, di
        lodsw
        mov     di, ax
        lodsw
        mov     cx, ax
        mov     si, dx
        jmp     short ppal_copy
        db      90h                             ; TASM's pad after a short forward jump

        ; Expanded memory: DI = the header's offset in its page, DX = the handle
ppal_emm:
        mov     di, word ptr ds:[Picture_Header_emm_offset]
        xor     bh, bh
        mov     dx, bx

        ; EMS: map the picture's first logical page into physical page 0, then page 1 as well
        push    dx
        mov     ax, EMS_MAP_PAGE SHL 8 OR 0
        mov     bl, byte ptr ds:[Picture_Header_emm_page]
        xor     bh, bh
        int     INT_EMS
        pop     dx
        mov     bl, byte ptr ds:[Picture_Header_emm_page] ; LATENT BUG: a picture in expanded memory
                                                ; whose palette ran past the end of its first 16K page would get
                                                ; wrong colours, read from that page's start. Physical page 1
                                                ; gets the same logical page as page 0, not the next as
                                                ; Draw_EMM_Animation_Frame maps it; the game's pictures in
                                                ; expanded memory keep their palettes within their first page.
        xor     bh, bh
        mov     ax, EMS_MAP_PAGE SHL 8 OR 1
        int     INT_EMS

        ; DS:DI = the header in the page frame (emm_page_frame, read from DGROUP)
        mov     ax, DGROUP
        mov     ds, ax
        mov     ax, word ptr _emm_page_frame
        mov     ds, ax
        jmp     short ppal_record

        ; Copy CX colours from DS:SI to entries DI.. of the shadow palette, flagging each
ppal_copy:
        mov     bx, di
        shl     di, 1
        add     di, bx
        add     bx, PAL_FLAGS
ppal_copy_entry:
        movsw
        movsb
        mov     byte ptr es:[bx], 1
        inc     bx
        loop    ppal_copy_entry
        pop     ds
        pop     es
        pop     di
        pop     si
        pop     bp
        ret
_Load_Picture_Palette ENDP

VGAPAL_TEXT ENDS
        END

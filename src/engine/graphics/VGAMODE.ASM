; Segment at file offset 0xB980, written in assembly (ASSEMBLY.md: files written in assembly).
; Switches the VGA into the game's unchained 320x200, 256-colour mode.

        INCLUDE HARDWARE.INC

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

VGAMODE_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:VGAMODE_TEXT, DS:DGROUP
        PUBLIC  _Set_Graphics_Mode

; void far Set_Graphics_Mode(void)
;
; Sets BIOS mode 13h and then unchains it: the 256 KB of video memory become four planes of
; 64 KB, each byte of segment A000h addressing one byte in every plane (planar, "mode X"
; addressing), so the game can draw to an off-screen page and write up to four pixels at once.
; Clears all four planes to colour 0.
;
; Takes no arguments, returns nothing. Changes AX, CX, DX and the direction flag (cleared);
; saves SI, DI, ES and DS. Leaves the sequencer's index at its map mask register, so that a
; later write to SC_DATA picks the planes to draw to.
_Set_Graphics_Mode PROC FAR
        push    si
        push    di
        push    es
        push    ds

        ; BIOS: set 320x200x256 mode (it also loads the default palette)
        mov     ax, VIDEO_SET_MODE SHL 8 OR VIDEO_MODE_13H
        int     INT_VIDEO

        ; Sequencer memory mode: chain 4 off, odd/even off, so CPU addresses
        ; reach each plane sequentially instead of being spread across them
        mov     dx, SC_INDEX
        mov     al, SC_MEMORY_MODE
        out     dx, al
        inc     dx                              ; SC_DATA
        in      al, dx
        and     al, (NOT SC_MM_CHAIN4) AND 0FFh
        or      al, SC_MM_NO_ODD_EVEN
        out     dx, al

        ; Clear 64 KB at A000h; the map mask is still all planes after the
        ; mode set, so this zeroes all four planes, the whole 256 KB
        mov     ax, VGA_SEGMENT
        mov     es, ax
        sub     di, di
        mov     ax, di
        mov     cx, 8000h                       ; 32768 words
        cld
        rep stosw

        ; CRT controller: scan out with byte addressing, to match the unchained
        ; memory: doubleword mode off in the underline location register...
        mov     dx, CRTC_INDEX
        mov     al, CRTC_UNDERLINE
        out     dx, al
        inc     dx                              ; CRTC_DATA
        in      al, dx
        and     al, (NOT CRTC_UL_DWORD) AND 0FFh
        out     dx, al
        ; ...and byte mode on in the mode control register
        dec     dx                              ; CRTC_INDEX
        mov     al, CRTC_MODE_CTRL
        out     dx, al
        inc     dx                              ; CRTC_DATA
        in      al, dx
        or      al, CRTC_MC_BYTE
        out     dx, al

        ; Leave the sequencer pointing at the map mask for the drawing routines
        mov     dx, SC_INDEX
        mov     al, SC_MAP_MASK
        out     dx, al

        pop     ds
        pop     es
        pop     di
        pop     si
        ret
_Set_Graphics_Mode ENDP

VGAMODE_TEXT ENDS
        END

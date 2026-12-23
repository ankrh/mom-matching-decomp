; Segment at file offset 0xCDC60, written in assembly (ASSEMBLY.md: TASM segments).


DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

PATHGRID_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:PATHGRID_TEXT, DS:DGROUP
        PUBLIC  _Find_Cheapest_Paths

; Find_Cheapest_Paths: game logic, no hardware or DOS. Finds the cheapest path from one square to every
; square of a path_map (60 x 40, wrapping from east to west), for the movement code of
; TERRAIN.C and PATHCACH.C, which then follow prev_square back from the destination.
;
; Called far, C convention (the caller pops the arguments):
;   [bp+6]    x of the start square (0-59)
;   [bp+8]    y of the start square (0-39)
;   [bp+0Ah]  offset of the map (struct Path_Map far *): not read, so the map must start at offset 0
;   [bp+0Ch]  segment of the map
; The map holds three arrays of 60 * 40 = 2400 squares, indexed y * 60 + x:
;   0000h  move_cost    bytes: cost of entering each square, FFh where it cannot be entered
;                       (filled by the caller)
;   0960h  pad960       bytes: the total cost, the cheapest from the start to each square; set
;                       here to FFh, and 0 at the start
;   12C0h  prev_square  words: index of the square before each one on its cheapest path; set here
;                       to the square's own index, which it keeps when no path reaches it
; Returns nothing in a register: the results are the total costs and prev_square. Changes AX, BX,
; CX, DX and the flags; saves ES, DS, SI and DI, and expects the direction flag clear. DS and ES
; point at the map while it runs, so it keeps its two variables in the code segment:
;   LCDC60  byte: 1 when the current pass has lowered some square's total cost
;   LCDC62  word: y * 60, the index of the start row's first square
;
; Method: relaxes each enterable square against its eight neighbours, taking
; total[neighbour] + move_cost[square] when it is below total[square] (a sum past 255 is never
; taken) and recording the neighbour in prev_square. A pass sweeps the rows from the start row
; down to row 38, then from the start row up to row 1, each row from west to east; a sweep stops
; early after a row with no enterable square. Passes repeat until one changes nothing. Rows 0
; and 39 are swept only when the start is on them. Each row's first and last squares have their
; own copy of the code, so that west of column 0 is column 59 and east of column 59 is column 0;
; the middle 58 squares are done two per loop step. SI walks move_cost, one square ahead after
; its LODSB (so SI + n - 1 is the index of the neighbour at +n), BX the total costs and DI
; prev_square; CH counts the row's enterable squares and DL holds the current square's cost.
;
; Changed in CP 1.60 (W816OPT): the cheapest paths are found by Dijkstra's shortest-path search
; instead of sweeps repeated until no square's cost falls, far faster.
LCDC60 LABEL BYTE
        db      1, 0
LCDC62 LABEL BYTE
        db      0, 0
_Find_Cheapest_Paths PROC FAR
        push    bp
        mov     bp, sp
        push    es
        push    di
        push    si
        push    ds
        mov     ax, word ptr [bp+8]
        mov     bx, 3Ch
        mul     bx
        mov     word ptr cs:LCDC62, ax
        add     ax, word ptr [bp+6]
        mov     dx, ax
        mov     ax, word ptr [bp+0Ch]
        mov     ds, ax
        mov     es, ax
        mov     di, 960h
        mov     cx, 4B0h
        mov     ax, 0FFFFh
        rep stosw
        mov     di, 12C0h
        mov     cx, 960h
        mov     ax, 0
LCDC97:
        stosw
        inc     ax
        loop    LCDC97
        mov     di, dx
        add     di, 960h
        mov     ax, 0
        stosb
LCDCA5:                                 ; a pass: first sweep the start row and those below it
        mov     byte ptr cs:LCDC60, 0
        mov     si, 0
        mov     bx, 960h
        mov     di, 12C0h
        add     si, word ptr cs:LCDC62
        add     bx, word ptr cs:LCDC62
        add     di, word ptr cs:LCDC62
        add     di, word ptr cs:LCDC62
LCDCC8:
        mov     ch, 0
        lodsb
        cmp     al, 0FFh
        jne     LCDCD2
        jmp     near ptr LCDDAE
LCDCD2:
        inc     ch
        mov     dl, al
        mov     al, byte ptr [bx-1]
        add     al, dl
        jb      LCDCF1
        cmp     al, byte ptr [bx]
        jae     LCDCF1
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFFEh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDCF1:
        mov     al, byte ptr [bx-3Ch]
        add     al, dl
        jb      LCDD0C
        cmp     al, byte ptr [bx]
        jae     LCDD0C
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC3h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDD0C:
        mov     al, byte ptr [bx-3Bh]
        add     al, dl
        jb      LCDD27
        cmp     al, byte ptr [bx]
        jae     LCDD27
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC4h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDD27:
        mov     al, byte ptr [bx+3Bh]
        add     al, dl
        jb      LCDD42
        cmp     al, byte ptr [bx]
        jae     LCDD42
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ah
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDD42:
        mov     al, byte ptr [bx+1]
        add     al, dl
        jb      LCDD5D
        cmp     al, byte ptr [bx]
        jae     LCDD5D
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDD5D:
        mov     al, byte ptr [bx+77h]
        add     al, dl
        jb      LCDD78
        cmp     al, byte ptr [bx]
        jae     LCDD78
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 76h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDD78:
        mov     al, byte ptr [bx+3Ch]
        add     al, dl
        jb      LCDD93
        cmp     al, byte ptr [bx]
        jae     LCDD93
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Bh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDD93:
        mov     al, byte ptr [bx+3Dh]
        add     al, dl
        jb      LCDDAE
        cmp     al, byte ptr [bx]
        jae     LCDDAE
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ch
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDDAE:
        inc     bx
        inc     di
        inc     di
        mov     cl, 1Dh
LCDDB3:
        lodsb
        cmp     al, 0FFh
        jne     LCDDBB
        jmp     near ptr LCDE97
LCDDBB:
        inc     ch
        mov     dl, al
        mov     al, byte ptr [bx-3Dh]
        add     al, dl
        jb      LCDDDA
        cmp     al, byte ptr [bx]
        jae     LCDDDA
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC2h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDDDA:
        mov     al, byte ptr [bx-3Ch]
        add     al, dl
        jb      LCDDF5
        cmp     al, byte ptr [bx]
        jae     LCDDF5
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC3h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDDF5:
        mov     al, byte ptr [bx-3Bh]
        add     al, dl
        jb      LCDE10
        cmp     al, byte ptr [bx]
        jae     LCDE10
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC4h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDE10:
        mov     al, byte ptr [bx-1]
        add     al, dl
        jb      LCDE2B
        cmp     al, byte ptr [bx]
        jae     LCDE2B
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFFEh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDE2B:
        mov     al, byte ptr [bx+1]
        add     al, dl
        jb      LCDE46
        cmp     al, byte ptr [bx]
        jae     LCDE46
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDE46:
        mov     al, byte ptr [bx+3Bh]
        add     al, dl
        jb      LCDE61
        cmp     al, byte ptr [bx]
        jae     LCDE61
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ah
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDE61:
        mov     al, byte ptr [bx+3Ch]
        add     al, dl
        jb      LCDE7C
        cmp     al, byte ptr [bx]
        jae     LCDE7C
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Bh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDE7C:
        mov     al, byte ptr [bx+3Dh]
        add     al, dl
        jb      LCDE97
        cmp     al, byte ptr [bx]
        jae     LCDE97
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ch
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDE97:
        inc     bx
        inc     di
        inc     di
        lodsb
        cmp     al, 0FFh
        jne     LCDEA2
        jmp     near ptr LCDF7E
LCDEA2:
        inc     ch
        mov     dl, al
        mov     al, byte ptr [bx-3Dh]
        add     al, dl
        jb      LCDEC1
        cmp     al, byte ptr [bx]
        jae     LCDEC1
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC2h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDEC1:
        mov     al, byte ptr [bx-3Ch]
        add     al, dl
        jb      LCDEDC
        cmp     al, byte ptr [bx]
        jae     LCDEDC
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC3h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDEDC:
        mov     al, byte ptr [bx-3Bh]
        add     al, dl
        jb      LCDEF7
        cmp     al, byte ptr [bx]
        jae     LCDEF7
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC4h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDEF7:
        mov     al, byte ptr [bx-1]
        add     al, dl
        jb      LCDF12
        cmp     al, byte ptr [bx]
        jae     LCDF12
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFFEh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDF12:
        mov     al, byte ptr [bx+1]
        add     al, dl
        jb      LCDF2D
        cmp     al, byte ptr [bx]
        jae     LCDF2D
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDF2D:
        mov     al, byte ptr [bx+3Bh]
        add     al, dl
        jb      LCDF48
        cmp     al, byte ptr [bx]
        jae     LCDF48
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ah
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDF48:
        mov     al, byte ptr [bx+3Ch]
        add     al, dl
        jb      LCDF63
        cmp     al, byte ptr [bx]
        jae     LCDF63
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Bh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDF63:
        mov     al, byte ptr [bx+3Dh]
        add     al, dl
        jb      LCDF7E
        cmp     al, byte ptr [bx]
        jae     LCDF7E
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ch
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDF7E:
        inc     bx
        inc     di
        inc     di
        dec     cl
        je      LCDF88
        jmp     near ptr LCDDB3
LCDF88:
        lodsb
        cmp     al, 0FFh
        jne     LCDF90
        jmp     near ptr LCE06C
LCDF90:
        inc     ch
        mov     dl, al
        mov     al, byte ptr [bx-3Dh]
        add     al, dl
        jb      LCDFAF
        cmp     al, byte ptr [bx]
        jae     LCDFAF
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC2h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDFAF:
        mov     al, byte ptr [bx-3Ch]
        add     al, dl
        jb      LCDFCA
        cmp     al, byte ptr [bx]
        jae     LCDFCA
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC3h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDFCA:
        mov     al, byte ptr [bx-77h]
        add     al, dl
        jb      LCDFE5
        cmp     al, byte ptr [bx]
        jae     LCDFE5
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FF88h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCDFE5:
        mov     al, byte ptr [bx-1]
        add     al, dl
        jb      LCE000
        cmp     al, byte ptr [bx]
        jae     LCE000
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFFEh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE000:
        mov     al, byte ptr [bx-3Bh]
        add     al, dl
        jb      LCE01B
        cmp     al, byte ptr [bx]
        jae     LCE01B
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC4h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE01B:
        mov     al, byte ptr [bx+3Bh]
        add     al, dl
        jb      LCE036
        cmp     al, byte ptr [bx]
        jae     LCE036
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ah
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE036:
        mov     al, byte ptr [bx+3Ch]
        add     al, dl
        jb      LCE051
        cmp     al, byte ptr [bx]
        jae     LCE051
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Bh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE051:
        mov     al, byte ptr [bx+1]
        add     al, dl
        jb      LCE06C
        cmp     al, byte ptr [bx]
        jae     LCE06C
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE06C:
        inc     bx
        inc     di
        inc     di
        cmp     ch, 0
        je      LCE07D
        cmp     si, 910h
        jns     LCE07D
        jmp     near ptr LCDCC8
LCE07D:                                 ; then sweep the start row and those above it
        mov     si, 0
        mov     bx, 960h
        mov     di, 12C0h
        add     si, word ptr cs:LCDC62
        add     bx, word ptr cs:LCDC62
        add     di, word ptr cs:LCDC62
        add     di, word ptr cs:LCDC62
LCE09A:
        mov     ch, 0
        lodsb
        cmp     al, 0FFh
        jne     LCE0A4
        jmp     near ptr LCE180
LCE0A4:
        inc     ch
        mov     dl, al
        mov     al, byte ptr [bx-1]
        add     al, dl
        jb      LCE0C3
        cmp     al, byte ptr [bx]
        jae     LCE0C3
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFFEh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE0C3:
        mov     al, byte ptr [bx-3Ch]
        add     al, dl
        jb      LCE0DE
        cmp     al, byte ptr [bx]
        jae     LCE0DE
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC3h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE0DE:
        mov     al, byte ptr [bx-3Bh]
        add     al, dl
        jb      LCE0F9
        cmp     al, byte ptr [bx]
        jae     LCE0F9
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC4h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE0F9:
        mov     al, byte ptr [bx+3Bh]
        add     al, dl
        jb      LCE114
        cmp     al, byte ptr [bx]
        jae     LCE114
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ah
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE114:
        mov     al, byte ptr [bx+1]
        add     al, dl
        jb      LCE12F
        cmp     al, byte ptr [bx]
        jae     LCE12F
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE12F:
        mov     al, byte ptr [bx+77h]
        add     al, dl
        jb      LCE14A
        cmp     al, byte ptr [bx]
        jae     LCE14A
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 76h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE14A:
        mov     al, byte ptr [bx+3Ch]
        add     al, dl
        jb      LCE165
        cmp     al, byte ptr [bx]
        jae     LCE165
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Bh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE165:
        mov     al, byte ptr [bx+3Dh]
        add     al, dl
        jb      LCE180
        cmp     al, byte ptr [bx]
        jae     LCE180
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ch
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE180:
        inc     bx
        inc     di
        inc     di
        mov     cl, 1Dh
LCE185:
        lodsb
        cmp     al, 0FFh
        jne     LCE18D
        jmp     near ptr LCE269
LCE18D:
        inc     ch
        mov     dl, al
        mov     al, byte ptr [bx-3Dh]
        add     al, dl
        jb      LCE1AC
        cmp     al, byte ptr [bx]
        jae     LCE1AC
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC2h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE1AC:
        mov     al, byte ptr [bx-3Ch]
        add     al, dl
        jb      LCE1C7
        cmp     al, byte ptr [bx]
        jae     LCE1C7
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC3h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE1C7:
        mov     al, byte ptr [bx-3Bh]
        add     al, dl
        jb      LCE1E2
        cmp     al, byte ptr [bx]
        jae     LCE1E2
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC4h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE1E2:
        mov     al, byte ptr [bx-1]
        add     al, dl
        jb      LCE1FD
        cmp     al, byte ptr [bx]
        jae     LCE1FD
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFFEh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE1FD:
        mov     al, byte ptr [bx+1]
        add     al, dl
        jb      LCE218
        cmp     al, byte ptr [bx]
        jae     LCE218
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE218:
        mov     al, byte ptr [bx+3Bh]
        add     al, dl
        jb      LCE233
        cmp     al, byte ptr [bx]
        jae     LCE233
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ah
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE233:
        mov     al, byte ptr [bx+3Ch]
        add     al, dl
        jb      LCE24E
        cmp     al, byte ptr [bx]
        jae     LCE24E
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Bh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE24E:
        mov     al, byte ptr [bx+3Dh]
        add     al, dl
        jb      LCE269
        cmp     al, byte ptr [bx]
        jae     LCE269
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ch
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE269:
        inc     bx
        inc     di
        inc     di
        lodsb
        cmp     al, 0FFh
        jne     LCE274
        jmp     near ptr LCE350
LCE274:
        inc     ch
        mov     dl, al
        mov     al, byte ptr [bx-3Dh]
        add     al, dl
        jb      LCE293
        cmp     al, byte ptr [bx]
        jae     LCE293
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC2h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE293:
        mov     al, byte ptr [bx-3Ch]
        add     al, dl
        jb      LCE2AE
        cmp     al, byte ptr [bx]
        jae     LCE2AE
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC3h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE2AE:
        mov     al, byte ptr [bx-3Bh]
        add     al, dl
        jb      LCE2C9
        cmp     al, byte ptr [bx]
        jae     LCE2C9
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC4h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE2C9:
        mov     al, byte ptr [bx-1]
        add     al, dl
        jb      LCE2E4
        cmp     al, byte ptr [bx]
        jae     LCE2E4
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFFEh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE2E4:
        mov     al, byte ptr [bx+1]
        add     al, dl
        jb      LCE2FF
        cmp     al, byte ptr [bx]
        jae     LCE2FF
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE2FF:
        mov     al, byte ptr [bx+3Bh]
        add     al, dl
        jb      LCE31A
        cmp     al, byte ptr [bx]
        jae     LCE31A
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ah
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE31A:
        mov     al, byte ptr [bx+3Ch]
        add     al, dl
        jb      LCE335
        cmp     al, byte ptr [bx]
        jae     LCE335
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Bh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE335:
        mov     al, byte ptr [bx+3Dh]
        add     al, dl
        jb      LCE350
        cmp     al, byte ptr [bx]
        jae     LCE350
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ch
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE350:
        inc     bx
        inc     di
        inc     di
        dec     cl
        je      LCE35A
        jmp     near ptr LCE185
LCE35A:
        lodsb
        cmp     al, 0FFh
        jne     LCE362
        jmp     near ptr LCE43E
LCE362:
        inc     ch
        mov     dl, al
        mov     al, byte ptr [bx-3Dh]
        add     al, dl
        jb      LCE381
        cmp     al, byte ptr [bx]
        jae     LCE381
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC2h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE381:
        mov     al, byte ptr [bx-3Ch]
        add     al, dl
        jb      LCE39C
        cmp     al, byte ptr [bx]
        jae     LCE39C
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC3h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE39C:
        mov     al, byte ptr [bx-77h]
        add     al, dl
        jb      LCE3B7
        cmp     al, byte ptr [bx]
        jae     LCE3B7
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FF88h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE3B7:
        mov     al, byte ptr [bx-1]
        add     al, dl
        jb      LCE3D2
        cmp     al, byte ptr [bx]
        jae     LCE3D2
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFFEh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE3D2:
        mov     al, byte ptr [bx-3Bh]
        add     al, dl
        jb      LCE3ED
        cmp     al, byte ptr [bx]
        jae     LCE3ED
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0FFC4h
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE3ED:
        mov     al, byte ptr [bx+3Bh]
        add     al, dl
        jb      LCE408
        cmp     al, byte ptr [bx]
        jae     LCE408
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Ah
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE408:
        mov     al, byte ptr [bx+3Ch]
        add     al, dl
        jb      LCE423
        cmp     al, byte ptr [bx]
        jae     LCE423
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 3Bh
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE423:
        mov     al, byte ptr [bx+1]
        add     al, dl
        jb      LCE43E
        cmp     al, byte ptr [bx]
        jae     LCE43E
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, 0
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:LCDC60, 1
LCE43E:
        inc     bx
        inc     di
        inc     di
        sub     si, 78h
        sub     bx, 78h
        sub     di, 0F0h
        cmp     ch, 0
        je      LCE458
        cmp     si, 3Ch
        js      LCE458
        jmp     near ptr LCE09A
LCE458:                                 ; another pass while this one lowered a cost
        cmp     byte ptr cs:LCDC60, 1
        jne     LCE463
        jmp     near ptr LCDCA5
LCE463:
        pop     ds
        pop     si
        pop     di
        pop     es
        pop     bp
        ret
_Find_Cheapest_Paths ENDP

PATHGRID_TEXT ENDS
        END

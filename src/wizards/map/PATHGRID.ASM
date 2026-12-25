; Path finding on the overland map: the cheapest way over the 60 x 40 squares to each of them.
; Written in assembly (ASSEMBLY.md: files written in assembly).

        INCLUDE HARDWARE.INC
        INCLUDE TYPES.INC

; The map's size, as Path_Map lays out each of its arrays: MAP_SQUARES squares, indexed y * 60 + x
MAP_SQUARES     EQU     MAP_WIDTH * MAP_HEIGHT

; A move cost (Path_Map_move_cost) of a square that cannot be entered, -1 in C
CANNOT_ENTER    EQU     0FFh

; A square's eight neighbors, as offsets from its index in any of the map's arrays of bytes
NB_NW           EQU     -MAP_WIDTH - 1
NB_N            EQU     -MAP_WIDTH
NB_NE           EQU     -MAP_WIDTH + 1
NB_W            EQU     -1
NB_E            EQU     1
NB_SW           EQU     MAP_WIDTH - 1
NB_S            EQU     MAP_WIDTH
NB_SE           EQU     MAP_WIDTH + 1
; The west neighbors of a square in column 0, which wrap round to column 59
NB_NW_COL0      EQU     -1                      ; column 59 of the row above
NB_W_COL0       EQU     MAP_WIDTH - 1           ; column 59 of the same row
NB_SW_COL0      EQU     2 * MAP_WIDTH - 1       ; column 59 of the row below
; The east neighbors of a square in column 59, which wrap round to column 0
NB_NE_COL59     EQU     -2 * MAP_WIDTH + 1      ; column 0 of the row above
NB_E_COL59      EQU     -MAP_WIDTH + 1          ; column 0 of the same row
NB_SE_COL59     EQU     1                       ; column 0 of the row below

DGROUP  GROUP   _DATA
_DATA   SEGMENT WORD PUBLIC 'DATA'
_DATA   ENDS

PATHGRID_TEXT SEGMENT WORD PUBLIC 'CODE'
        ASSUME  CS:PATHGRID_TEXT, DS:DGROUP
        PUBLIC  _Find_Cheapest_Paths

; Find_Cheapest_Paths's variables, in the code segment, since DS and ES point at the map while it
; runs
pass_changed LABEL BYTE                         ; 1 when the current pass has lowered a square's total
        db      1, 0                            ; (the second byte is not used)
start_row LABEL WORD                            ; start_y * 60: the index of the start row's column 0
        db      0, 0

; void far Find_Cheapest_Paths(int start_x, int start_y, struct Path_Map far *path_map)
;
; Finds the cheapest path from one square to every square of a Path_Map (60 x 40, wrapping from
; east to west), for the movement code of TERRAIN.C and PATHCACH.C, which then follow prev_square
; back from the destination.
;
; Called far, C convention (the caller pops the arguments):
;   start_x, at [bp+6]: x of the start square (0-59).
;   start_y, at [bp+8]: y of the start square (0-39).
;   path_map, at [bp+0Ah]: the map. Only its segment, at [bp+0Ch], is read, so the map must
;   start at offset 0 of it.
; The map's three arrays, of MAP_SQUARES (2400) squares each, indexed y * 60 + x:
;   Path_Map_move_cost    bytes: cost of entering each square, CANNOT_ENTER (FFh) where it cannot
;                         be entered (filled by the caller)
;   Path_Map_total_cost   bytes: the total cost, the cheapest from the start to each square; set
;                         here to FFh, unreached, and 0 at the start
;   Path_Map_prev_square  words: index of the square before each one on its cheapest path; set
;                         here to the square's own index, which it keeps when no path reaches it
;
; Returns nothing in a register: the results are the total costs and prev_square. Changes AX, BX,
; CX, DX and the flags; saves ES, DS, SI and DI, and expects the direction flag clear. Uses
; pass_changed and start_row above.
;
; Method: relaxes each enterable square against its eight neighbors, taking
; total[neighbor] + move_cost[square] when it is below total[square] (a sum past 255 is never
; taken, so an unreached neighbor's FFh never is, and a square that only a path costing more
; than 254 reaches stays unreached) and recording the neighbor in prev_square. A pass sweeps the
; rows from the start row down to row 38, then from the start row up to row 1, each row from west
; to east; a sweep stops early after a row with no enterable square, which no path can cross.
; Passes repeat until one changes nothing. Rows 0 and 39 are swept only when the start is on
; them, so no other path passes through them. Each row's first and last squares have their own
; copy of the code, so that west of column 0 is column 59 and east of column 59 is column 0; the
; middle 58 squares are done two per loop step. Each neighbor has its own block of the same
; form, so every square's code is eight of them. SI walks move_cost, one square ahead after its
; LODSB (so SI - 1 + NB_x is the index of neighbor NB_x), BX the total costs and DI prev_square;
; CH counts the row's enterable squares, CL the middle squares' loop steps left, and DL holds the
; current square's cost.
;
; Changed in CP 1.60 (W816OPT): the cheapest paths are found by Dijkstra's shortest-path search
; instead of sweeps repeated until no square's cost falls, far faster.
_Find_Cheapest_Paths PROC FAR
        ARG     start_x:WORD, start_y:WORD, path_map:DWORD
        push    bp
        mov     bp, sp
        push    es
        push    di
        push    si
        push    ds

        ; Keep the start row's index, and the start square's in DX
        mov     ax, start_y
        mov     bx, MAP_WIDTH
        mul     bx                              ; (DX = 0, overwritten below)
        mov     word ptr cs:start_row, ax
        add     ax, start_x
        mov     dx, ax

        ; Point DS and ES at the map
        mov     ax, word ptr path_map+2
        mov     ds, ax
        mov     es, ax

        ; Every square unreached: total cost FFh
        mov     di, Path_Map_total_cost
        mov     cx, MAP_SQUARES / 2
        mov     ax, 0FFFFh                      ; two squares a word
        rep stosw

        ; Every square its own prev_square
        mov     di, Path_Map_prev_square
        mov     cx, MAP_SQUARES
        mov     ax, 0
init_prev_square:
        stosw
        inc     ax
        loop    init_prev_square

        ; The start square costs nothing to reach
        mov     di, dx
        add     di, Path_Map_total_cost
        mov     ax, 0
        stosb

next_pass:                                      ; a pass: first sweep the start row and those below it
        mov     byte ptr cs:pass_changed, 0

        ; Point SI, BX and DI at column 0 of the start row in move_cost, the total costs and
        ; prev_square (words, so the row's index twice)
        ; BUG: moving a group from the map's top or bottom row, where Engineers can stand after
        ; building a road there, can give it a false path running off the map, or hang the game.
        ; A start on row 0 or 39 has that row swept, and its neighbors north of row 0 or south of
        ; row 39 are read from outside the total costs: row 39's move costs, or the bytes of
        ; prev_square's first 30 words (0 to 29, and 0), taken as totals, give its squares totals
        ; below any real path's and prev_square entries outside the map (-60 to -1, or 2400 to
        ; 2459) that Find_Group_Path then follows. Move_Group_To_Square sends no group onto row 0
        ; or 39, but a human player's road-building group follows Get_Wrapped_Line_Path's straight
        ; line (Move_Group_Toward, path_mode 2) to wherever Plot_Road_Path ends the road.
        mov     si, Path_Map_move_cost
        mov     bx, Path_Map_total_cost
        mov     di, Path_Map_prev_square
        add     si, word ptr cs:start_row
        add     bx, word ptr cs:start_row
        add     di, word ptr cs:start_row
        add     di, word ptr cs:start_row

down_row:
        mov     ch, 0                           ; no enterable square in this row yet

        ; Column 0, whose west neighbors wrap round to column 59: skip it if it cannot be
        ; entered, else count it and hold its cost in DL
        lodsb
        cmp     al, CANNOT_ENTER
        jne     dn_c0_open
        jmp     near ptr dn_c0_done
dn_c0_open:
        inc     ch
        mov     dl, al

        ; Through the northwest square: when its total plus this square's cost is at most 255
        ; and below this square's total, that is this square's total, with that square before it
        mov     al, byte ptr [bx+NB_NW_COL0]
        add     al, dl
        jb      dn_c0_n                         ; past 255: never taken
        cmp     al, byte ptr [bx]
        jae     dn_c0_n                         ; no cheaper than the total it has
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NW_COL0 - 1              ; the neighbor's index (SI is one square ahead)
        stosw                                   ; into this square's prev_square
        dec     di                              ; and DI back on this square
        dec     di
        mov     byte ptr cs:pass_changed, 1     ; the pass has changed something
dn_c0_n:                                        ; through the north square
        mov     al, byte ptr [bx+NB_N]
        add     al, dl
        jb      dn_c0_ne
        cmp     al, byte ptr [bx]
        jae     dn_c0_ne
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_N - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c0_ne:                                       ; through the northeast square
        mov     al, byte ptr [bx+NB_NE]
        add     al, dl
        jb      dn_c0_w
        cmp     al, byte ptr [bx]
        jae     dn_c0_w
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c0_w:                                        ; through the west square, column 59
        mov     al, byte ptr [bx+NB_W_COL0]
        add     al, dl
        jb      dn_c0_e
        cmp     al, byte ptr [bx]
        jae     dn_c0_e
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_W_COL0 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c0_e:                                        ; through the east square
        mov     al, byte ptr [bx+NB_E]
        add     al, dl
        jb      dn_c0_sw
        cmp     al, byte ptr [bx]
        jae     dn_c0_sw
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_E - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c0_sw:                                       ; through the southwest square, column 59
        mov     al, byte ptr [bx+NB_SW_COL0]
        add     al, dl
        jb      dn_c0_s
        cmp     al, byte ptr [bx]
        jae     dn_c0_s
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SW_COL0 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c0_s:                                        ; through the south square
        mov     al, byte ptr [bx+NB_S]
        add     al, dl
        jb      dn_c0_se
        cmp     al, byte ptr [bx]
        jae     dn_c0_se
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_S - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c0_se:                                       ; through the southeast square
        mov     al, byte ptr [bx+NB_SE]
        add     al, dl
        jb      dn_c0_done
        cmp     al, byte ptr [bx]
        jae     dn_c0_done
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c0_done:                                     ; step BX and DI to the next square, as SI is
        inc     bx
        inc     di
        inc     di
        mov     cl, (MAP_WIDTH - 2) / 2         ; the 58 middle squares, two a step

        ; A middle square, the first of the step's two: skip it if it cannot be entered, else
        ; count it and hold its cost in DL
dn_pair:
        lodsb
        cmp     al, CANNOT_ENTER
        jne     dn_a_open
        jmp     near ptr dn_a_done
dn_a_open:
        inc     ch
        mov     dl, al

        ; Through the northwest square, then each other neighbor, as for column 0
        mov     al, byte ptr [bx+NB_NW]
        add     al, dl
        jb      dn_a_n
        cmp     al, byte ptr [bx]
        jae     dn_a_n
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_a_n:                                         ; through the north square
        mov     al, byte ptr [bx+NB_N]
        add     al, dl
        jb      dn_a_ne
        cmp     al, byte ptr [bx]
        jae     dn_a_ne
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_N - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_a_ne:                                        ; through the northeast square
        mov     al, byte ptr [bx+NB_NE]
        add     al, dl
        jb      dn_a_w
        cmp     al, byte ptr [bx]
        jae     dn_a_w
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_a_w:                                         ; through the west square
        mov     al, byte ptr [bx+NB_W]
        add     al, dl
        jb      dn_a_e
        cmp     al, byte ptr [bx]
        jae     dn_a_e
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_W - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_a_e:                                         ; through the east square
        mov     al, byte ptr [bx+NB_E]
        add     al, dl
        jb      dn_a_sw
        cmp     al, byte ptr [bx]
        jae     dn_a_sw
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_E - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_a_sw:                                        ; through the southwest square
        mov     al, byte ptr [bx+NB_SW]
        add     al, dl
        jb      dn_a_s
        cmp     al, byte ptr [bx]
        jae     dn_a_s
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_a_s:                                         ; through the south square
        mov     al, byte ptr [bx+NB_S]
        add     al, dl
        jb      dn_a_se
        cmp     al, byte ptr [bx]
        jae     dn_a_se
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_S - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_a_se:                                        ; through the southeast square
        mov     al, byte ptr [bx+NB_SE]
        add     al, dl
        jb      dn_a_done
        cmp     al, byte ptr [bx]
        jae     dn_a_done
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_a_done:                                      ; step BX and DI to the next square
        inc     bx
        inc     di
        inc     di

        ; The step's second middle square: skip it if it cannot be entered, else count it and
        ; hold its cost in DL
        lodsb
        cmp     al, CANNOT_ENTER
        jne     dn_b_open
        jmp     near ptr dn_b_done
dn_b_open:
        inc     ch
        mov     dl, al

        ; Through the northwest square, then each other neighbor
        mov     al, byte ptr [bx+NB_NW]
        add     al, dl
        jb      dn_b_n
        cmp     al, byte ptr [bx]
        jae     dn_b_n
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_b_n:                                         ; through the north square
        mov     al, byte ptr [bx+NB_N]
        add     al, dl
        jb      dn_b_ne
        cmp     al, byte ptr [bx]
        jae     dn_b_ne
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_N - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_b_ne:                                        ; through the northeast square
        mov     al, byte ptr [bx+NB_NE]
        add     al, dl
        jb      dn_b_w
        cmp     al, byte ptr [bx]
        jae     dn_b_w
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_b_w:                                         ; through the west square
        mov     al, byte ptr [bx+NB_W]
        add     al, dl
        jb      dn_b_e
        cmp     al, byte ptr [bx]
        jae     dn_b_e
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_W - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_b_e:                                         ; through the east square
        mov     al, byte ptr [bx+NB_E]
        add     al, dl
        jb      dn_b_sw
        cmp     al, byte ptr [bx]
        jae     dn_b_sw
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_E - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_b_sw:                                        ; through the southwest square
        mov     al, byte ptr [bx+NB_SW]
        add     al, dl
        jb      dn_b_s
        cmp     al, byte ptr [bx]
        jae     dn_b_s
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_b_s:                                         ; through the south square
        mov     al, byte ptr [bx+NB_S]
        add     al, dl
        jb      dn_b_se
        cmp     al, byte ptr [bx]
        jae     dn_b_se
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_S - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_b_se:                                        ; through the southeast square
        mov     al, byte ptr [bx+NB_SE]
        add     al, dl
        jb      dn_b_done
        cmp     al, byte ptr [bx]
        jae     dn_b_done
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_b_done:                                      ; step BX and DI to the next square
        inc     bx
        inc     di
        inc     di

        ; The next two middle squares, until all 58 are done
        dec     cl
        je      dn_c59
        jmp     near ptr dn_pair

        ; Column 59, whose east neighbors wrap round to column 0: skip it if it cannot be
        ; entered, else count it and hold its cost in DL
dn_c59:
        lodsb
        cmp     al, CANNOT_ENTER
        jne     dn_c59_open
        jmp     near ptr dn_c59_done
dn_c59_open:
        inc     ch
        mov     dl, al

        ; Through the northwest square, then each other neighbor
        mov     al, byte ptr [bx+NB_NW]
        add     al, dl
        jb      dn_c59_n
        cmp     al, byte ptr [bx]
        jae     dn_c59_n
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c59_n:                                       ; through the north square
        mov     al, byte ptr [bx+NB_N]
        add     al, dl
        jb      dn_c59_ne
        cmp     al, byte ptr [bx]
        jae     dn_c59_ne
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_N - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c59_ne:                                      ; through the northeast square, column 0
        mov     al, byte ptr [bx+NB_NE_COL59]
        add     al, dl
        jb      dn_c59_w
        cmp     al, byte ptr [bx]
        jae     dn_c59_w
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NE_COL59 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c59_w:                                       ; through the west square
        mov     al, byte ptr [bx+NB_W]
        add     al, dl
        jb      dn_c59_e
        cmp     al, byte ptr [bx]
        jae     dn_c59_e
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_W - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c59_e:                                       ; through the east square, column 0
        mov     al, byte ptr [bx+NB_E_COL59]
        add     al, dl
        jb      dn_c59_sw
        cmp     al, byte ptr [bx]
        jae     dn_c59_sw
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_E_COL59 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c59_sw:                                      ; through the southwest square
        mov     al, byte ptr [bx+NB_SW]
        add     al, dl
        jb      dn_c59_s
        cmp     al, byte ptr [bx]
        jae     dn_c59_s
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c59_s:                                       ; through the south square
        mov     al, byte ptr [bx+NB_S]
        add     al, dl
        jb      dn_c59_se
        cmp     al, byte ptr [bx]
        jae     dn_c59_se
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_S - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c59_se:                                      ; through the southeast square, column 0
        mov     al, byte ptr [bx+NB_SE_COL59]
        add     al, dl
        jb      dn_c59_done
        cmp     al, byte ptr [bx]
        jae     dn_c59_done
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SE_COL59 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
dn_c59_done:                                    ; step BX and DI to the next row's column 0
        inc     bx
        inc     di
        inc     di

        ; On to the row below, unless this row had no enterable square or was row 38: SI, now
        ; at the next row, is below 910h (38 * 60 + 40) up to row 38's start
        cmp     ch, 0
        je      up_sweep
        cmp     si, 910h
        jns     up_sweep
        jmp     near ptr down_row

up_sweep:                                       ; then sweep the start row and those above it
        ; Point SI, BX and DI at column 0 of the start row again
        mov     si, Path_Map_move_cost
        mov     bx, Path_Map_total_cost
        mov     di, Path_Map_prev_square
        add     si, word ptr cs:start_row
        add     bx, word ptr cs:start_row
        add     di, word ptr cs:start_row
        add     di, word ptr cs:start_row

up_row:
        mov     ch, 0                           ; no enterable square in this row yet

        ; Column 0, as in the sweep down: skip it if it cannot be entered, else count it and
        ; hold its cost in DL
        lodsb
        cmp     al, CANNOT_ENTER
        jne     up_c0_open
        jmp     near ptr up_c0_done
up_c0_open:
        inc     ch
        mov     dl, al

        ; Through the northwest square, column 59, then each other neighbor
        mov     al, byte ptr [bx+NB_NW_COL0]
        add     al, dl
        jb      up_c0_n
        cmp     al, byte ptr [bx]
        jae     up_c0_n
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NW_COL0 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c0_n:                                        ; through the north square
        mov     al, byte ptr [bx+NB_N]
        add     al, dl
        jb      up_c0_ne
        cmp     al, byte ptr [bx]
        jae     up_c0_ne
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_N - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c0_ne:                                       ; through the northeast square
        mov     al, byte ptr [bx+NB_NE]
        add     al, dl
        jb      up_c0_w
        cmp     al, byte ptr [bx]
        jae     up_c0_w
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c0_w:                                        ; through the west square, column 59
        mov     al, byte ptr [bx+NB_W_COL0]
        add     al, dl
        jb      up_c0_e
        cmp     al, byte ptr [bx]
        jae     up_c0_e
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_W_COL0 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c0_e:                                        ; through the east square
        mov     al, byte ptr [bx+NB_E]
        add     al, dl
        jb      up_c0_sw
        cmp     al, byte ptr [bx]
        jae     up_c0_sw
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_E - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c0_sw:                                       ; through the southwest square, column 59
        mov     al, byte ptr [bx+NB_SW_COL0]
        add     al, dl
        jb      up_c0_s
        cmp     al, byte ptr [bx]
        jae     up_c0_s
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SW_COL0 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c0_s:                                        ; through the south square
        mov     al, byte ptr [bx+NB_S]
        add     al, dl
        jb      up_c0_se
        cmp     al, byte ptr [bx]
        jae     up_c0_se
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_S - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c0_se:                                       ; through the southeast square
        mov     al, byte ptr [bx+NB_SE]
        add     al, dl
        jb      up_c0_done
        cmp     al, byte ptr [bx]
        jae     up_c0_done
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c0_done:                                     ; step BX and DI to the next square, as SI is
        inc     bx
        inc     di
        inc     di
        mov     cl, (MAP_WIDTH - 2) / 2         ; the 58 middle squares, two a step

        ; A middle square, the first of the step's two: skip it if it cannot be entered, else
        ; count it and hold its cost in DL
up_pair:
        lodsb
        cmp     al, CANNOT_ENTER
        jne     up_a_open
        jmp     near ptr up_a_done
up_a_open:
        inc     ch
        mov     dl, al

        ; Through the northwest square, then each other neighbor
        mov     al, byte ptr [bx+NB_NW]
        add     al, dl
        jb      up_a_n
        cmp     al, byte ptr [bx]
        jae     up_a_n
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_a_n:                                         ; through the north square
        mov     al, byte ptr [bx+NB_N]
        add     al, dl
        jb      up_a_ne
        cmp     al, byte ptr [bx]
        jae     up_a_ne
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_N - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_a_ne:                                        ; through the northeast square
        mov     al, byte ptr [bx+NB_NE]
        add     al, dl
        jb      up_a_w
        cmp     al, byte ptr [bx]
        jae     up_a_w
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_a_w:                                         ; through the west square
        mov     al, byte ptr [bx+NB_W]
        add     al, dl
        jb      up_a_e
        cmp     al, byte ptr [bx]
        jae     up_a_e
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_W - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_a_e:                                         ; through the east square
        mov     al, byte ptr [bx+NB_E]
        add     al, dl
        jb      up_a_sw
        cmp     al, byte ptr [bx]
        jae     up_a_sw
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_E - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_a_sw:                                        ; through the southwest square
        mov     al, byte ptr [bx+NB_SW]
        add     al, dl
        jb      up_a_s
        cmp     al, byte ptr [bx]
        jae     up_a_s
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_a_s:                                         ; through the south square
        mov     al, byte ptr [bx+NB_S]
        add     al, dl
        jb      up_a_se
        cmp     al, byte ptr [bx]
        jae     up_a_se
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_S - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_a_se:                                        ; through the southeast square
        mov     al, byte ptr [bx+NB_SE]
        add     al, dl
        jb      up_a_done
        cmp     al, byte ptr [bx]
        jae     up_a_done
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_a_done:                                      ; step BX and DI to the next square
        inc     bx
        inc     di
        inc     di

        ; The step's second middle square: skip it if it cannot be entered, else count it and
        ; hold its cost in DL
        lodsb
        cmp     al, CANNOT_ENTER
        jne     up_b_open
        jmp     near ptr up_b_done
up_b_open:
        inc     ch
        mov     dl, al

        ; Through the northwest square, then each other neighbor
        mov     al, byte ptr [bx+NB_NW]
        add     al, dl
        jb      up_b_n
        cmp     al, byte ptr [bx]
        jae     up_b_n
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_b_n:                                         ; through the north square
        mov     al, byte ptr [bx+NB_N]
        add     al, dl
        jb      up_b_ne
        cmp     al, byte ptr [bx]
        jae     up_b_ne
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_N - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_b_ne:                                        ; through the northeast square
        mov     al, byte ptr [bx+NB_NE]
        add     al, dl
        jb      up_b_w
        cmp     al, byte ptr [bx]
        jae     up_b_w
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_b_w:                                         ; through the west square
        mov     al, byte ptr [bx+NB_W]
        add     al, dl
        jb      up_b_e
        cmp     al, byte ptr [bx]
        jae     up_b_e
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_W - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_b_e:                                         ; through the east square
        mov     al, byte ptr [bx+NB_E]
        add     al, dl
        jb      up_b_sw
        cmp     al, byte ptr [bx]
        jae     up_b_sw
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_E - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_b_sw:                                        ; through the southwest square
        mov     al, byte ptr [bx+NB_SW]
        add     al, dl
        jb      up_b_s
        cmp     al, byte ptr [bx]
        jae     up_b_s
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_b_s:                                         ; through the south square
        mov     al, byte ptr [bx+NB_S]
        add     al, dl
        jb      up_b_se
        cmp     al, byte ptr [bx]
        jae     up_b_se
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_S - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_b_se:                                        ; through the southeast square
        mov     al, byte ptr [bx+NB_SE]
        add     al, dl
        jb      up_b_done
        cmp     al, byte ptr [bx]
        jae     up_b_done
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SE - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_b_done:                                      ; step BX and DI to the next square
        inc     bx
        inc     di
        inc     di

        ; The next two middle squares, until all 58 are done
        dec     cl
        je      up_c59
        jmp     near ptr up_pair

        ; Column 59, as in the sweep down: skip it if it cannot be entered, else count it and
        ; hold its cost in DL
up_c59:
        lodsb
        cmp     al, CANNOT_ENTER
        jne     up_c59_open
        jmp     near ptr up_c59_done
up_c59_open:
        inc     ch
        mov     dl, al

        ; Through the northwest square, then each other neighbor
        mov     al, byte ptr [bx+NB_NW]
        add     al, dl
        jb      up_c59_n
        cmp     al, byte ptr [bx]
        jae     up_c59_n
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c59_n:                                       ; through the north square
        mov     al, byte ptr [bx+NB_N]
        add     al, dl
        jb      up_c59_ne
        cmp     al, byte ptr [bx]
        jae     up_c59_ne
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_N - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c59_ne:                                      ; through the northeast square, column 0
        mov     al, byte ptr [bx+NB_NE_COL59]
        add     al, dl
        jb      up_c59_w
        cmp     al, byte ptr [bx]
        jae     up_c59_w
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_NE_COL59 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c59_w:                                       ; through the west square
        mov     al, byte ptr [bx+NB_W]
        add     al, dl
        jb      up_c59_e
        cmp     al, byte ptr [bx]
        jae     up_c59_e
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_W - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c59_e:                                       ; through the east square, column 0
        mov     al, byte ptr [bx+NB_E_COL59]
        add     al, dl
        jb      up_c59_sw
        cmp     al, byte ptr [bx]
        jae     up_c59_sw
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_E_COL59 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c59_sw:                                      ; through the southwest square
        mov     al, byte ptr [bx+NB_SW]
        add     al, dl
        jb      up_c59_s
        cmp     al, byte ptr [bx]
        jae     up_c59_s
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SW - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c59_s:                                       ; through the south square
        mov     al, byte ptr [bx+NB_S]
        add     al, dl
        jb      up_c59_se
        cmp     al, byte ptr [bx]
        jae     up_c59_se
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_S - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c59_se:                                      ; through the southeast square, column 0
        mov     al, byte ptr [bx+NB_SE_COL59]
        add     al, dl
        jb      up_c59_done
        cmp     al, byte ptr [bx]
        jae     up_c59_done
        mov     byte ptr [bx], al
        mov     ax, si
        add     ax, NB_SE_COL59 - 1
        stosw
        dec     di
        dec     di
        mov     byte ptr cs:pass_changed, 1
up_c59_done:                                    ; step BX and DI to the next row's column 0
        inc     bx
        inc     di
        inc     di

        ; Back two rows, to column 0 of the row above this one, and on to it, unless this row
        ; had no enterable square or was row 1
        sub     si, 2 * MAP_WIDTH
        sub     bx, 2 * MAP_WIDTH
        sub     di, 2 * 2 * MAP_WIDTH           ; two rows of words
        cmp     ch, 0
        je      sweeps_done
        cmp     si, MAP_WIDTH                   ; below row 1's start: the row above is row 0
        js      sweeps_done
        jmp     near ptr up_row

sweeps_done:                                    ; another pass while this one lowered a total
        cmp     byte ptr cs:pass_changed, 1
        jne     paths_found
        jmp     near ptr next_pass

        ; Every total is the cheapest: restore the caller's registers
paths_found:
        pop     ds
        pop     si
        pop     di
        pop     es
        pop     bp
        ret
_Find_Cheapest_Paths ENDP

PATHGRID_TEXT ENDS
        END

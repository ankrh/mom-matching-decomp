/* FUN_1F4B7: draws every entry of a list (records of `stride` bytes) as controls under a title
   control, waits for a click on an enabled entry and returns its index (-1 if cancelled).
   FUN_21202(n, state): redraws control n of control_table by its type f_08 and the given state: picture and
   centred text (types 0-3), text with highlight (10), grid cell from the mouse position (12), or calls FUN_1C3FF/FUN_1E4F3.
   FUN_222C8(n, x, y): for an on-screen point, makes control n of control_table the highlighted one (g_8250), redrawing the old one unhighlighted and the new one highlighted, and redraws the pointer at (x, y) (the current point for type 4); with g_824E clear, draws n highlighted once between FUN_12778 and FUN_1278A.
   FUN_225C1: reads two coordinates and passes them through three routines, then calls cleanup routines.
   FUN_225AF: resets the control table and sets g_E898 to 1 via FUN_1FC82.
   FUN_22575: calls FUN_0F818 and FUN_225C1, with additional calls when g_824A is set, using g_825A.
   FUN_2253B: calls FUN_0F818 and FUN_225C1, with additional calls when g_824A is set.
   FUN_2252B: calls the far function at g_E8A8 if g_824A is set.
   FUN_22520: sets g_824A to 1.
   FUN_22515: clears g_824A.
   FUN_19FF0: when g_8294 is set, calls FUN_18F24 and FUN_18F49 and sets g_8290 to 1.
   * FUN_1A00C: if g_8294 is set, calls FUN_18F42 and FUN_18F49 and sets g_8290 to -1.
   * FUN_1A028: clears g_8290, then calls FUN_18F50.
   FUN_1A038: calls FUN_07B8F with a*4/16+1, stores the result in g_8246, sets g_8294 to 1,
   g_8292 to b and g_8248 to a.
   * FUN_1A069: if g_8294 is set, reads g_8248 * 4 bytes of the named file into segment g_8246,
   *            calls FUN_18F6E and clears g_8290.
   * FUN_1A0BD: if g_8294 is set, writes g_8248 * 4 bytes at g_8246:0 to the named file ("wb")
   *            and clears g_8290.
   * FUN_1A104: sets the flag g_8272 to 1.
   * FUN_1A10F clears the word g_8272.
   * FUN_1A11A: sets the flag g_8274 to 1.
   * FUN_1A125: clears g_8274.
   * FUN_1A130: stores a record pointer in cur_help_regions and a count in g_8298, and sets flag g_8296 to 1.
   * FUN_1A147: clears g_8296, g_8298 and the record pointer cur_help_regions.
   * FUN_1A15E: finds the first of the g_8298 records at cur_help_regions whose rectangle holds the point
   *            (FUN_187EA, FUN_187F5), calls FUN_EB900 with its id and returns 0; else returns 1.
   FUN_1A221: for entry |n| of the far table control_table (g_E8A2 entries), returns f_04 - f_00 + 1,
   or 0 if n is out of range.
   FUN_1A26E: for entry |n| of the far table control_table (g_E8A2 entries), returns f_06 - f_02 + 1,
   or 0 if n is out of range.
   * FUN_1A2BC: returns the global g_E878.
   FUN_1A2C6 returns g_E876.
   FUN_1A2D0 returns g_E874.
   FUN_1A2DA: returns the word at g_8268.
   FUN_1A2E4: handles control keys and text entry, returning the selected control or its value.
   FUN_1AE25: from point (x, y) finds the nearest enabled entry of control_table in direction (dirx, diry),
   skipping cur, and returns its index (cur if none, 0 if no entry is enabled).
   FUN_1BBD1: unless g_824E is set, takes the centre of entry n of control_table and, if it is on the
   320x200 screen, stores it in g_E89C/g_E89A, offsets it by FUN_182A5's result (g_E89E) and
   passes it to FUN_18240, FUN_18800, FUN_18B89, FUN_18906 and FUN_18D32.
   * FUN_1BCE9: reads the point (FUN_187EA, FUN_187F5), passes it to FUN_18240, stores FUN_182A5's
   offset in g_E89E and returns the first entry of control_table (from 1) whose rectangle holds the
   offset point, or 0.
   FUN_1BDB9: finds the entry of control_table under the point (FUN_1BCE9); for type 9 stores f_18 at
   pointer f_1A and returns f_16; for type 10 with f_12 clear returns 0; for type 12 (unless
   g_8250 is also a type 12 entry) stores the point's cell (offset / f_18, / f_1A) at f_1C and
   f_1E; otherwise returns the entry's index.
   FUN_1BF2B: waits until FUN_1856B returns nonzero, then returns FUN_1858B's result.
   FUN_1BF42: clears g_8268, drains input, and when g_824E is set waits for release and clears state.
   FUN_1BF7E: waits for input while handling special keys, restores the control count and returns -1.
   FUN_1C109: maps a direction key (L R U D, diagonals W X Y Z) to a step, hands vertical steps
   to FUN_1F72E when g_8258 is set, else moves the pointer to the centre of the control_table entry
   FUN_1AE25 finds from the one under it (if on screen) and returns that entry's index.
   FUN_1C3FF: runs the text-entry edit loop for field n of control_table (cursor keys, delete, backspace,
   typed chars up to f_20 chars and the field's width) until Enter, Esc or a click, then stores the text.
   FUN_1C841: adds a text-entry field (FUN_1D008) at x, y of width w and runs its edit loop on text
   (up to maxlen chars), copies the result back to text and returns -1 if Esc ended it, else 0.
   FUN_1CC21: redraws text-entry field n of control_table with text: its background (f_1A), the text, and
   the cursor at char g_8282 (f_1E 0: lines of the f_22 pattern by g_8284; 1: blinking by g_8284 % 3).
   FUN_1D008: appends a type 4 entry to control_table (rectangle x, y to x+w, y+FUN_0EF1D(), its
   arguments, upper-cased key char) and returns its index.
   FUN_1D1D7: appends a type 11 entry with no key to control_table (rectangle x, y to x+w, y+FUN_0EF1D(),
   its arguments) and returns its index.
   FUN_1D33A: decrements f_06 (the bottom edge) of entry n of control_table.
   FUN_1D367: appends a type 10 entry to control_table (rectangle x, y-1 to x+w, y+FUN_0EF1D()+1, its
   arguments, upper-cased key char) and returns its index.
   FUN_1D577: appends a type 8 hotkey-only entry to control_table (off-screen rectangle at 500, the key
   string's length and upper-cased first char) and returns its index.
   FUN_1D6C7: appends a type 5 picture entry to control_table (rectangle x, y sized by FUN_13DD3 and
   FUN_13DE7 of pic, f_0A and pic, upper-cased key char) and returns its index.
   FUN_1D80E: like FUN_1D6C7 but clips the rectangle to the clip box g_76DA..g_76E0, returning
   -10000 without adding an entry if the picture lies wholly outside it.
   FUN_1D9DE: stores its two arguments in g_8252 and g_8254.
   FUN_1D9EF: fills entry g_E8A2 of control_table (without appending it) with a picture rectangle x, y
   to x+FUN_13DD3(pic)-1, y+FUN_13DE7(pic)-1, f_16, f_0C/f_0E from FUN_0D7F5/FUN_0D80A, f_0A,
   pic, f_1C from FUN_15F44(pic) and the upper-cased key char.
   FUN_1DB79: fills entry g_E8A2 of control_table with FUN_1D9EF, sets its type f_08 to 0, appends it
   and returns its index.
   FUN_1DBB8: like FUN_1DB79 but sets the type f_08 to 1 and f_1A to its fifth argument.
   FUN_1DC0C: like FUN_1DBB8 but sets the type f_08 to 2.
   FUN_1DC60: like FUN_1DBB8 but sets the type f_08 to 3 and also f_18 to its sixth argument.
   FUN_1DCC9: appends a type 7 entry to control_table (rectangle x1, y1 to x2, y2, its f_0A, and the key
   *key, uppercased if a lowercase letter) and returns its index.
   FUN_1DDC4: like FUN_1DCC9 but returns -10000 if the rectangle misses the clip box g_76DA..g_76E0
   and otherwise clips it to that box.
   FUN_1DF57: appends a type 7 hotkey-only entry to control_table (off-screen rectangle at 500, f_0A -1,
   upper-cased key char) and returns its index.
   FUN_1E04D: appends a type 9 entry to control_table (rectangle x1, y1 to x2, y2, f_0A, f_16, f_18, f_1A
   and the upper-cased key char) and returns its index.
   FUN_1E187: appends a type 12 grid entry to control_table (rectangle x, y to x+cols*cw-1, y+rows*ch-1,
   f_18 cols, f_1A rows, f_1C/f_1E the cell output pointers, f_0A, no key) and returns its index.
   FUN_1E2E5: forwards its arguments to FUN_1E316, inserting 0 before the key and last argument.
   FUN_1E9D3: clears the control table control_table (g_E8A2 = 1) and resets g_8250, g_8268, g_8288 and
   g_828E.
   FUN_1E9F6: sets g_826E to its argument if it is 1 to 14, otherwise to 0.
   FUN_1EA13: runs a scrolling list of vis type 10 entries (records of stride bytes at list, flags
   enabling them) with up/down arrow buttons, scrolling by page or line until a pick or Esc; stores
   the selection at *sel and returns the picked row (or -1 after restoring *sel).
   FUN_1F723: clears g_826A.
   FUN_1F72E: moves focus to the next (dir 1) or previous enabled type 10 entry of control_table from
   the one under the point (or from control_table[1]'s stored index), wrapping or flagging g_8270 when
   g_826C is set, then moves the pointer to its centre and stores its f_18 at f_1A; returns it.
   FUN_1FB53: truncates the control table control_table to n + 1 entries (g_E8A2) and resets g_8250.
   FUN_1FB65: returns g_E8A2, the number of entries in the control table control_table.
   FUN_1FB6F: allocates the control table control_table, sets g_824E by mode (0/2: 0 and pointer to
   158,100; 1: FUN_181FC(1, mouse_setup_region) then FUN_182F6's result as a flag), then resets the table.
   FUN_1FC38: counts down g_E898 or handles a control using the selected input mode.
   FUN_1FC82: sets g_E898 to its argument, then calls FUN_18862 and FUN_18873.
   FUN_1FC97: returns g_E898, the value FUN_1FC82 sets.
   FUN_1FCA1: clears f_12 of entry n of control_table if it is a type 10 entry.
   FUN_1FCD0: sets f_12 of entry n of control_table to 1 if it is a type 10 entry.
   FUN_1FCFF: redraws every entry of control_table by its type (the focused one via FUN_21202), clamping slider values, blinking the text-entry cursor, outlining entries when g_828A is set and the cur_help_regions rectangles when g_828C is set, then restores the clip window.
   FUN_224A3: stores its argument in g_8256.
   FUN_224AE: resets g_8256 to -1.
   FUN_224B9: stores the far routine pointer fn as the long g_E8A8, sets g_824A to 1 and g_825A to n (2 unless it is 1 to 9).
   FUN_224E9: copies g_E8A8 to g_E8A4.
   FUN_224FC: copies g_E8A4 to g_E8A8 and sets g_824A to 1.
   FUN_1E4F3: maps the pointer position along slider entry n of control_table (horizontal if f_20 is 0,
   else vertical) onto the range f_1C..f_1E, clamps it to f_16..f_18 and stores it at f_1A:f_22.
   FUN_1E8A2: for entry n of control_table, lowers the int at far f_1A:f_22 by 5 percent of the range
   f_1C..f_1E (to f_16 when below 0 percent), not below f_16, using inline asm for the far access.
   FUN_1E770: for entry n of control_table, raises the int at far f_1A:f_22 by 5 percent of the range
   f_1C..f_1E (to f_18 when above 100 percent), not above f_18, using inline asm for the far access.
   FUN_1E316: appends a type 6 entry to control_table (rectangle x, y to x+w, y+h, f_16, f_18, f_1C/f_1E
   pointers, f_0A, f_20 0 if w > h else 1, text offset f_22 and segment f_1A (DS if 0), upper-cased
   key char) and returns its index. */
#include "MOM.H"
struct Help_Region *cur_help_regions;
int g_E874;
int g_E876;
int g_E878;
char g_E87A[30];
int g_E898;
int g_E89A;
int g_E89C;
int g_E89E;
int g_E8A0;
int g_E8A2;
long g_E8A4;
long g_E8A8;
struct Control far *control_table;
int g_824A = 0;
int g_824C = 0;
int g_824E = 0;
int g_8250 = -1;
int g_8252 = 1;
int g_8254 = -1;
int g_8256 = -1;
int g_8258 = 0;
int g_825A = 2;
struct Mouse_Region mouse_setup_region = {0, 0, 0, 0x13F, 199, 0};
int g_8268 = 0;
int g_826A = 1;
int g_826C = 0;
int g_826E = 0;
int g_8270 = 0;
int g_8272 = 0;
int g_8274 = 0;
char g_8276[12] = "NOT IN USE\000";
int g_8282 = 0;
int g_8284 = 0;
int g_8286 = 0;
int g_8288 = 0;
int g_828A = 0;
int g_828C = 0;
int g_828E = -1;
int g_8290 = 0;
int g_8292 = 0;
int g_8294 = 0;
int g_8296 = 0;
int g_8298 = 0;
int g_829A = 0;

int far FUN_1906C(void)
{
    int i;
    int j;
    int mx;
    int my;
    int state;
    int flag;
    int x1;
    int y1;
    int x2;
    int y2;
    int unused;
    int field;
    char key;

    field = 0;
    g_8250 = -1;
    state = 0;
    g_8268 = 0;
    mx = FUN_187EA();
    my = FUN_187F5();
    g_E89E = FUN_182A5();
    if (FUN_1856B() != 0) {
        key = FUN_1A959(&field);
        if (key == 0) {
            FUN_18417();
            return 0;
        }
        if (key == (char)0x91) {
            FUN_10E66();
        }
        if (key == (char)0x92) {
            FUN_1852C();
            FUN_18B89();
            FUN_10E7B();
            FUN_18906(FUN_187EA(), FUN_187F5());
            FUN_18D32(FUN_187EA(), FUN_187F5());
            FUN_18800(FUN_187EA(), FUN_187F5());
            FUN_18544();
        }
        if (key == 0x1B && g_8272 == 0) {
            return -1;
        }
        if (key == '`' && FUN_1130D() == 0) {
            if (g_828A == 0) {
                g_828A = 1;
            } else {
                g_828A = 0;
            }
        }
        if (key == '~' && FUN_1130D() == 0) {
            if (g_828C == 0) {
                g_828C = 1;
            } else {
                g_828C = 0;
            }
        }
        if (control_table[field].type == 8) {
            FUN_18417();
            return field;
        }
        if (field != 0 && control_table[field].hotkey == key) {
            if (control_table[field].type == 6) {
                FUN_18417();
                return 0;
            }
            if (field != 0) {
                mx = control_table[field].x1 + (control_table[field].x2 - control_table[field].x1) / 2;
                my = control_table[field].y1 + (control_table[field].y2 - control_table[field].y1) / 2;
                FUN_222C8(field, mx, my);
                FUN_18417();
                switch (control_table[field].type) {
                case 2:
                    if (*(int *)control_table[field].f_1A == 0) {
                        *(int *)control_table[field].f_1A = 1;
                    } else {
                        FUN_2253B();
                        g_8250 = -1;
                        return 0;
                    }
                    break;
                case 9:
                    g_8250 = -1;
                    return control_table[field].f_16;
                case 1:
                    if (*(int *)control_table[field].f_1A == 0) {
                        *(int *)control_table[field].f_1A = 1;
                    } else {
                        *(int *)control_table[field].f_1A = 0;
                    }
                    break;
                default:
                    break;
                }
            }
            FUN_2253B();
            g_8250 = -1;
            return field;
        } else {
            if (key == 0x0C) {
                if (g_8288 != 0) {
                    i = g_828E;
                    strcpy((char *)control_table[i].f_16, g_E87A);
                    if (g_8274 == 0) {
                        FUN_2253B();
                    }
                    g_8250 = -1;
                    return i;
                }
                i = FUN_1BCE9();
                if (i == 0) {
                    return 0;
                }
                if (i > 0) {
                    if (control_table[i].type == 11) {
                        if (g_8288 == 0) {
                            strcpy(g_E87A, (char *)control_table[i].f_16);
                            g_8284 = 0;
                            g_8286 = 0;
                            g_8288 = 1;
                            g_828E = i;
                        } else if (g_828E != i) {
                            strcpy(g_E87A, (char *)control_table[i].f_16);
                            g_8284 = 0;
                            g_8286 = 0;
                            g_828E = i;
                        } else {
                            for (j = 0; g_E87A[j] != 0 && control_table[i].f_20 > j; j++) {
                            }
                            if (g_E87A[j - 1] == '_') {
                                j--;
                            }
                            g_E87A[j] = 0;
                            g_8284 = 0;
                            g_828E = -1;
                            strcpy((char *)control_table[i].f_16, g_E87A);
                        }
                    } else if (g_8288 != 0 && control_table[i].type != 11) {
                        for (j = 0; g_E87A[j] != 0 && control_table[g_828E].f_20 > j; j++) {
                        }
                        if (g_E87A[j - 1] == '_') {
                            j--;
                        }
                        g_E87A[j] = 0;
                        strcpy((char *)control_table[g_828E].f_16, g_E87A);
                        g_8284 = 0;
                        g_8288 = 0;
                        g_828E = -1;
                    }
                }
                if (i != 0) {
                    if (control_table[i].type != 6 && control_table[i].type != 11) {
                        FUN_222C8(i, mx, my);
                    }
                    FUN_18417();
                    switch (control_table[i].type) {
                    case 2:
                        if (*(int *)control_table[i].f_1A == 0) {
                            *(int *)control_table[i].f_1A = 1;
                        } else {
                            g_8250 = -1;
                            return 0;
                        }
                        break;
                    case 9:
                        g_8250 = -1;
                        return control_table[i].f_16;
                    case 1:
                        if (*(int *)control_table[i].f_1A == 0) {
                            *(int *)control_table[i].f_1A = 1;
                        } else {
                            *(int *)control_table[i].f_1A = 0;
                        }
                        break;
                    default:
                        break;
                    }
                    if (g_8274 == 0) {
                        FUN_2253B();
                    }
                    g_8250 = -1;
                    return i;
                }
                if (g_8258 != 0) {
                    for (i = 1; i < g_E8A2; i++) {
                        if (control_table[i].type == 10
                            && *(int *)control_table[i].f_1A == control_table[i].f_18
                            && control_table[i].enabled != 0) {
                            g_8250 = -1;
                            return i;
                        }
                    }
                }
            }
            if (key == '+' || key == '-') {
                i = FUN_1BCE9();
                if (i != 0 && control_table[i].type == 6) {
                    if (key == '+') {
                        FUN_1E770(i);
                    }
                    if (key == '-') {
                        FUN_1E8A2(i);
                    }
                    FUN_18417();
                    g_8250 = -1;
                    return i;
                }
            }
            if (g_8288 > 0) {
                if (key != 0x0B) {
                    flag = 0;
                    if ((key > '@' && key < ']') || (key > '-' && key < ';')
                        || key == ' ' || key == '-') {
                        flag = 1;
                    } else if (key > '`' && key < '{') {
                        flag = 1;
                    }
                    if (flag == 1) {
                        for (i = 0; g_E87A[i] != '_' && g_E87A[i] != 0
                             && control_table[g_828E].f_20 - 1 > i; i++) {
                        }
                        if (control_table[g_828E].f_20 - 1 > i) {
                            g_E87A[i] = key;
                            g_E87A[i + 1] = 0;
                        } else {
                            g_E87A[i] = 0;
                        }
                        g_8286 = 0;
                        g_8284 = 0;
                    }
                } else {
                    for (i = 0; g_E87A[i] != 0 && g_E87A[i] != '_'
                         && control_table[g_828E].f_20 - 1 > i; i++) {
                    }
                    if (i > 0) {
                        g_E87A[i - 1] = 0;
                        g_8284 = 0;
                    }
                }
            }
            g_8250 = -1;
            FUN_18417();
            return 0;
        }
    }
    FUN_183E2();
    if (FUN_182B0() == 0) {
        if (FUN_18862() == 0) {
            FUN_18417();
            return 0;
        } else {
            state = FUN_18857();
            if (state == 2) {
                if (g_8296 != 0 && FUN_1A15E() == 0) {
                    FUN_18862();
                    FUN_18873();
                    return 0;
                }
                if (g_8272 == 0) {
                    FUN_18862();
                    FUN_18873();
                    return -1;
                }
            }
            mx = FUN_18841();
            my = FUN_1884C();
            field = 0;
            unused = -1;
            key = 0;
            FUN_18240(mx, my);
            g_E89E = FUN_182A5();
            for (i = 1; i < g_E8A2; i = i + 1) {
                x1 = control_table[i].x1;
                y1 = control_table[i].y1;
                x2 = control_table[i].x2;
                y2 = control_table[i].y2;
                if (mx + g_E89E >= x1 && mx + g_E89E <= x2 &&
                    my + g_E89E >= y1 && my + g_E89E <= y2) {
                    field = i;
                    break;
                }
            }
            if (field != 0 && control_table[field].type != 11) {
                g_8268 = field;
                FUN_222C8(field, mx, my);
                FUN_2253B();
            }
            if (field != 0) {
                if (control_table[field].type == 11) {
                    if (g_8288 == 0) {
                        strcpy(g_E87A, (char *)control_table[field].f_16);
                        g_8284 = 0;
                        g_8286 = 0;
                        g_8288 = 1;
                        g_828E = field;
                    } else if (g_828E != field) {
                        strcpy(g_E87A, (char *)control_table[field].f_16);
                        g_8284 = 0;
                        g_8286 = 0;
                        g_828E = field;
                    } else {
                        for (j = 0; g_E87A[j] != 0 && control_table[field].f_20 > j; j++) {
                        }
                        if (g_E87A[j - 1] == '_') {
                            j--;
                        }
                        g_E87A[j] = 0;
                        g_8284 = 0;
                        g_828E = -1;
                        strcpy((char *)control_table[field].f_16, g_E87A);
                    }
                } else if (g_8288 != 0) {
                    for (j = 0; g_E87A[j] != 0 && control_table[g_828E].f_20 > j; j++) {
                    }
                    if (g_E87A[j - 1] == '_') {
                        j--;
                    }
                    g_E87A[j] = 0;
                    strcpy((char *)control_table[g_828E].f_16, g_E87A);
                    g_8288 = 0;
                    g_828E = -1;
                }
            }
            g_8250 = -1;
            if (field != 0) {
                FUN_18873();
                g_E878 = mx;
                g_E876 = my;
                g_E874 = state;
            }
            if (field != 0) {
                switch (control_table[field].type) {
                case 2:
                    if (*(int *)control_table[field].f_1A == 0) {
                        *(int *)control_table[field].f_1A = 1;
                    } else {
                        FUN_18417();
                        g_8250 = -1;
                        return 0;
                    }
                    break;
                case 9:
                    if (state == 2) {
                        FUN_18417();
                        g_8250 = -1;
                        if (g_8272 != 0) {
                            return -control_table[field].f_16;
                        } else {
                            return -1;
                        }
                    } else {
                        FUN_18417();
                        g_8250 = -1;
                        return control_table[field].f_16;
                    }
                case 1:
                    if (*(int *)control_table[field].f_1A == 0) {
                        *(int *)control_table[field].f_1A = 1;
                    } else {
                        *(int *)control_table[field].f_1A = 0;
                    }
                    break;
                case 4:
                    FUN_222C8(field, mx, my);
                    break;
                default:
                    break;
                }
            }
            FUN_18417();
            g_8268 = 0;
            if (state == 2) {
                return -field;
            } else {
                return field;
            }
        }
    } else {
        state = FUN_182B0();
        if (state == 2) {
            if (g_8296 != 0 && FUN_1A15E() == 0) {
                FUN_18862();
                FUN_18873();
                return 0;
            }
            if (g_8272 == 0) {
                while (FUN_182B0() == 2) {
                    FUN_2253B();
                }
                FUN_18862();
                FUN_18873();
                return -1;
            }
        }
        while (FUN_182B0() != 0) {
            mx = FUN_187EA();
            my = FUN_187F5();
            g_E89E = FUN_182A5();
            field = 0;
            unused = -1;
            key = 0;
            field = FUN_1BCE9();
            if (field == 0) {
                if (g_8250 != -1) {
                    if (control_table[g_8250].type == 6) {
                        FUN_2252B();
                    }
                    if (control_table[g_8250].type != 3 && control_table[g_8250].type != 10
                        && control_table[g_8250].type != 11) {
                        FUN_1852C();
                        FUN_18B89();
                        FUN_21202(g_8250, 0);
                        FUN_18906(mx, my);
                        FUN_18D32(mx, my);
                        FUN_18800(mx, my);
                        FUN_18544();
                    }
                    g_8250 = -1;
                }
                FUN_18884(mx, my);
                break;
            }
            if (field != g_8250 && control_table[field].type != 4 && control_table[field].type != 11
                && (g_8250 == -1 || control_table[field].type != 12
                    || control_table[g_8250].type != 12)) {
                if (control_table[g_8250].type == 6) {
                    FUN_2252B();
                }
                FUN_222C8(field, mx, my);
            }
            if (control_table[field].type == 11) {
                if (g_8288 == 0) {
                    strcpy(g_E87A, (char *)control_table[field].f_16);
                    g_8284 = 0;
                    g_8286 = 0;
                    g_8288 = 1;
                    g_828E = field;
                } else if (g_828E != field) {
                    strcpy(g_E87A, (char *)control_table[field].f_16);
                    g_8284 = 0;
                    g_8286 = 0;
                    g_8288 = 1;
                    g_828E = field;
                }
            } else if (g_8288 != 0) {
                for (j = 0; g_E87A[j] != 0 && control_table[g_828E].f_20 > j; j++) {
                }
                if (g_E87A[j - 1] == '_') {
                    j--;
                }
                g_E87A[j] = 0;
                strcpy((char *)control_table[g_828E].f_16, g_E87A);
                g_8288 = 0;
                g_828E = -1;
            }
            g_8268 = field;
            if (g_8274 != 0) {
                break;
            }
            if (FUN_182B0() != 0) {
                FUN_22575();
            }
        }
        if (control_table[g_8268].type == 6) {
            FUN_2252B();
        }
    }
    g_8268 = 0;
    if (field != 0) {
        FUN_18862();
        FUN_18873();
        g_E878 = mx;
        g_E876 = my;
        g_E874 = state;
        switch (control_table[field].type) {
        case 2:
            if (*(int *)control_table[field].f_1A == 0) {
                *(int *)control_table[field].f_1A = 1;
            } else {
                FUN_18417();
                g_8250 = -1;
                return 0;
            }
            break;
        case 9:
            if (state == 2) {
                FUN_18417();
                g_8250 = -1;
                if (g_8272 != 0) {
                    return -control_table[field].f_16;
                } else {
                    return -1;
                }
            } else {
                FUN_18417();
                g_8250 = -1;
                return control_table[field].f_16;
            }
        case 1:
            if (*(int *)control_table[field].f_1A == 0) {
                *(int *)control_table[field].f_1A = 1;
            } else {
                *(int *)control_table[field].f_1A = 0;
            }
            break;
        case 4:
            FUN_222C8(field, mx, my);
            break;
        default:
            break;
        }
    }
    FUN_18417();
    g_8250 = -1;
    switch (state) {
    case 0:
        return 0;
    case 1:
        return field;
    case 2:
        return -field;
    }
}

void far FUN_19FF0(void)
{
    if (g_8294 != 0) {
        FUN_18F24();
        FUN_18F49();
        g_8290 = 1;
    }
}
void far FUN_1A00C(void)
{
    if (g_8294 != 0) {
        FUN_18F42();
        FUN_18F49();
        g_8290 = -1;
    }
}
void far FUN_1A028(void)
{
    g_8290 = 0;
    FUN_18F50();
}
void far FUN_1A038(int a, int b)
{
    g_8246 = FUN_07B8F(a * 4 / 16 + 1);
    g_8294 = 1;
    g_8292 = b;
    g_8248 = a;
}
void far FUN_1A069(char *name)
{
    int fh;
    int result;

    if (g_8294 != 0) {
        fh = FUN_093A1(name, "rb");
        FUN_09418(0, g_8246, g_8248 << 2, 1, fh);
        FUN_0948C(fh);
        result = FUN_18F6E();
        g_8290 = 0;
    }
}
void far FUN_1A0BD(char *name)
{
    int fp;

    if (g_8294 != 0) {
        fp = FUN_093A1(name, "wb");
        FUN_09447(0, g_8246, g_8248 << 2, 1, fp);
        FUN_0948C(fp);
        g_8290 = 0;
    }
}
void far FUN_1A104(void)
{
    g_8272 = 1;
}
void far FUN_1A10F(void)
{
    g_8272 = 0;
}
void far FUN_1A11A(void)
{
    g_8274 = 1;
}
void far FUN_1A125(void)
{
    g_8274 = 0;
}
void far FUN_1A130(struct Help_Region *p, int n)
{
    cur_help_regions = p;
    g_8296 = 1;
    g_8298 = n;
}
void far FUN_1A147(void)
{
    g_8296 = 0;
    g_8298 = 0;
    cur_help_regions = 0;
}
int far FUN_1A15E(void)
{
    int unused;
    int x;
    int y;
    int i;
    int j;

    unused = 0;
    x = FUN_187EA();
    y = FUN_187F5();
    if (g_8298 == 0) {
        return 1;
    }
    for (i = 0; i < g_8298; i++) {
        j = i * 5;
        if (((int *)cur_help_regions)[j] != -1 && ((int *)cur_help_regions)[j + 1] <= x
            && ((int *)cur_help_regions)[j + 3] >= x && ((int *)cur_help_regions)[j + 2] <= y
            && ((int *)cur_help_regions)[j + 4] >= y) {
            FUN_EB900(((int *)cur_help_regions)[j]);
            i = g_8298;
            return 0;
        }
    }
    return 1;
}
int far FUN_1A221(int n)
{
    int count;

    if (n < 0) n = -n;
    if (n >= g_E8A2) return 0;
    count = control_table[n].x2 - control_table[n].x1 + 1;
    return count;
}
int far FUN_1A26E(int n)
{
    int count;

    if (n < 0) n = -n;
    if (n >= g_E8A2) return 0;
    count = control_table[n].y2 - control_table[n].y1 + 1;
    return count;
}
int far FUN_1A2BC(void)
{
    return g_E878;
}
int far FUN_1A2C6(void)
{
    return g_E876;
}
int far FUN_1A2D0(void)
{
    return g_E874;
}
int far FUN_1A2DA(void)
{
    return g_8268;
}
int far FUN_1A2E4(void)
{
    int i, j;
    int oldfield, x, y, field, flag;
    char key;

    x = g_E89C;
    y = g_E89A;
    FUN_18B89();
    FUN_18906(g_E89C, g_E89A);
    FUN_18D32(g_E89C, g_E89A);
    FUN_1829A(x, y);
    g_E89E = FUN_182A5();
    oldfield = 0;
    oldfield = FUN_1BCE9();
    field = 0;
    key = 0;
    if (FUN_1856B()) {
        key = FUN_1A959(&field);
        if (key == (char)0x91) FUN_10E66();
        if (key == (char)0x92) {
            FUN_18B89();
            FUN_10E7B();
            FUN_18906(FUN_187EA(), FUN_187F5());
            FUN_18D32(FUN_187EA(), FUN_187F5());
            FUN_18800(FUN_187EA(), FUN_187F5());
        }
        if (key == 0x1b) return -1;
        if (control_table[field].hotkey == key) {
            if (key == 0) return 0;
            if (field != 0) {
                x = g_E89C; y = g_E89A;
                g_E89C = control_table[field].x1 + (control_table[field].x2 - control_table[field].x1) / 2;
                g_E89A = control_table[field].y1 + (control_table[field].y2 - control_table[field].y1) / 2;
                if (g_E89C < 0 || g_E89C > 319) g_E89C = x;
                if (g_E89A < 0 || g_E89A > 199) g_E89A = y;
                FUN_222C8(field, g_E89C, g_E89A);
                switch (control_table[field].type) {
                case 2:
                    if (*(int *)control_table[field].f_1A == 0) *(int *)control_table[field].f_1A = 1;
                    else { g_8250 = -1; return 0; }
                    break;
                case 9: return control_table[field].f_16;
                case 1:
                    if (*(int *)control_table[field].f_1A == 0) *(int *)control_table[field].f_1A = 1;
                    else *(int *)control_table[field].f_1A = 0;
                    break;
                default: break;
                }
            }
            g_8250 = -1;
            return field;
        } else {
            if (key == 0x0c) {
                x = g_E89C; y = g_E89A;
                i = FUN_1BCE9();
                if (i > 0) {
                    if (control_table[i].type == 11) {
                        if (g_8288 == 0) {
                            strcpy(g_E87A, (char *)control_table[i].f_16);
                            g_8284 = 0; g_8286 = 0; g_8288 = 1; g_828E = i;
                        } else if (g_828E != i) {
                            strcpy(g_E87A, (char *)control_table[i].f_16);
                            g_8284 = 0; g_8286 = 0; g_828E = i;
                        }
                    } else if (g_8288 != 0 && control_table[i].type != 11) {
                        for (j = 0; g_E87A[j] != 0 && control_table[j].f_20 > j; j++) {}
                        if (g_E87A[j - 1] == '_') j--;
                        g_E87A[j] = 0;
                        strcpy((char *)control_table[g_828E].f_16, g_E87A);
                        g_8284 = 0; g_8288 = 0; g_828E = -1;
                    }
                }
                if (i != 0) {
                    if (control_table[i].type != 6 && control_table[i].type != 11) FUN_222C8(i, g_E89C, g_E89A);
                    switch (control_table[i].type) {
                    case 2:
                        if (*(int *)control_table[i].f_1A == 0) *(int *)control_table[i].f_1A = 1;
                        else { g_8250 = -1; return 0; }
                        break;
                    case 9: return control_table[i].f_16;
                    case 1:
                        if (*(int *)control_table[field].f_1A == 0) *(int *)control_table[i].f_1A = 1;
                        else *(int *)control_table[i].f_1A = 0;
                        break;
                    default: break;
                    }
                    if (g_8274 == 0) FUN_2253B();
                    return i;
                }
                if (g_8258 != 0) {
                    for (i = 1; i < g_E8A2; i++) {
                        if (control_table[i].type == 10 && *(int *)control_table[i].f_1A == control_table[i].f_18 && control_table[i].enabled != 0) {
                            g_8250 = -1; return i;
                        }
                    }
                }
            }
            if (key == '+' || key == '-') {
                i = FUN_1BCE9();
                if (i != 0) {
                    if (control_table[i].type == 6) {
                        if (key == '+') FUN_1E770(i);
                        if (key == '-') FUN_1E8A2(i);
                        return i;
                    }
                    return 0;
                }
            }
            if (g_8288 > 0) {
                if (key != 0x0b) {
                    flag = 0;
                    if ((key > '@' && key < ']') || (key > '-' && key < ';') || key == ' ' || key == '-') flag = 1;
                    else if (key > '`' && key < '{') flag = 1;
                    if (flag == 1) {
                        for (i = 0; g_E87A[i] != '_' && g_E87A[i] != 0 && control_table[g_828E].f_20 - 1 > i; i++) {}
                        if (control_table[g_828E].f_20 - 1 > i) { g_E87A[i] = key; g_E87A[i + 1] = 0; }
                        else g_E87A[i] = 0;
                        g_8286 = 0; g_8284 = 0;
                    }
                } else {
                    for (i = 0; g_E87A[i] != 0 && g_E87A[i] != '_' && control_table[g_828E].f_20 - 1 > i; i++) {}
                    if (i > 0) { g_E87A[i - 1] = 0; g_8284 = 0; }
                }
            }
        }
    }
    g_E89C = FUN_187EA();
    g_E89A = FUN_187F5();
    return 0;
}

int far FUN_1A959(int *field)
{
    char buf[30];
    int result;
    int j;
    int scan;
    char key;
    char orig;
    int i;

    key = FUN_1858B();
    if (g_824C >= g_E8A2) {
        g_824C = 0;
    }
    i = g_824C + 1;
    orig = key;
    if (key > 0x60 && key < 0x7B) {
        key -= 0x20;
    }
    if (g_829A != 0) {
        i = g_829A;
        key -= 0x5F;
        if (control_table[i].hotkey == key) {
            key += 0x5F;
        } else {
            key += 0x5F;
            i = g_E8A2;
        }
    } else {
        i = g_E8A2;
    }
    if (i == g_E8A2) {
        g_829A = 0;
        for (i = g_824C + 1;
             (control_table[i].hotkey != key || control_table[i].type == 8) && i != g_E8A2; ) {
            if (control_table[i].type == 8) {
                key -= 0x5F;
                if (control_table[i].hotkey == key) {
                    key += 0x5F;
                    break;
                } else {
                    key += 0x5F;
                    i++;
                }
            } else {
                i++;
            }
        }
        if (i == g_E8A2) {
            for (i = 1;
                 (control_table[i].hotkey != key || control_table[i].type == 8) && i != g_E8A2; ) {
                if (control_table[i].type == 8) {
                    key -= 0x5F;
                    if (control_table[i].hotkey == key) {
                        key += 0x5F;
                        break;
                    } else {
                        key += 0x5F;
                        i++;
                    }
                } else {
                    i++;
                }
            }
        }
    }
    g_824C = i;
    scan = 1;
    if (i < g_E8A2) {
        *field = i;
        if (control_table[i].x1 < 0x140 && control_table[i].y1 < 0xC8) {
            FUN_1852C();
            g_E89C = control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2;
            g_E89A = control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2;
            if (g_E89C < 0x140 && g_E89A < 0xC8) {
                FUN_18240(g_E89C, g_E89A);
                g_E89E = FUN_182A5();
                g_E89C = g_E89C - g_E89E;
                g_E89A = g_E89A - g_E89E;
                FUN_18800(g_E89C, g_E89A);
                FUN_18B89();
                FUN_18906(g_E89C, g_E89A);
                FUN_18D32(g_E89C, g_E89A);
            }
            FUN_18544();
        }
        if (control_table[i].type == 8) {
            strcpy(buf, (char *)control_table[i].f_16);
            control_table[i].f_18++;
            if (control_table[i].f_18 >= control_table[i].f_1A) {
                control_table[i].f_18 = 0;
                control_table[i].hotkey = buf[0];
                g_829A = 0;
            } else {
                control_table[i].hotkey = buf[control_table[i].f_18];
                g_829A = i;
                *field = 0;
                key = 0;
            }
            scan = 0;
        }
    } else {
        result = *field;
        switch (key) {
        case 1: result = FUN_1C109(0x4C); break;
        case 2: result = FUN_1C109(0x52); break;
        case 3: result = FUN_1C109(0x55); break;
        case 4: result = FUN_1C109(0x44); break;
        case 0x1A: result = FUN_1C109(0x57); break;
        case 0x19: result = FUN_1C109(0x58); break;
        case 0x1C: result = FUN_1C109(0x59); break;
        case 0x1D: result = FUN_1C109(0x5A); break;
        default: break;
        }
        *field = result;
    }
    if (scan) {
        for (j = 0; j < g_E8A2; j++) {
            if (control_table[j].type == 8) {
                strcpy(buf, (char *)control_table[j].f_16);
                control_table[j].f_18 = 0;
                control_table[j].hotkey = buf[0];
            }
        }
    }
    if (control_table[*field].hotkey != key) {
        key = orig;
    }
    return key;
}

int far FUN_1AE25(int dirx, int diry, int cur, int x, int y)
{
    int i;
    int dx;
    int dy;
    int result;
    int count;
    int flag;
    long ratio;
    long best;
    long dist;

    dx = 500;
    dy = 500;
    ratio = 500;
    best = 200000L;
    result = cur;
    for (i = 1, count = 0; i < g_E8A2; i++) {
        if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
            if (control_table[i].type != 10) {
                count++;
            } else if (control_table[i].enabled != 0) {
                count++;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    if (diry != 0 && dirx == 0) {
        for (i = 1; i < g_E8A2; i++) {
            if (i == cur) {
                if (g_E8A2 - 1 == i) break;
                else i = i + 1;
            }
            flag = 0;
            if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                if (control_table[i].type == 10) {
                    if (control_table[i].enabled != 0) flag = 1;
                } else {
                    flag = 1;
                }
            }
            if (flag == 0) continue;
            dy = (diry < 0)
                ? y - control_table[i].y1 - (control_table[i].y2 - control_table[i].y1) / 2
                : (control_table[i].y2 - control_table[i].y1) / 2 + control_table[i].y1 - y;
            dx = (control_table[i].x2 - control_table[i].x1) / 2 + control_table[i].x1 - x;
            if (control_table[i].x1 <= x && control_table[i].x2 >= x && (dx < -6 || dx > 6)) dx = 6;
            if (dx > -6 && dx < 6 && dy > 0 && dy < best) {
                best = dy;
                result = i;
            }
        }
        if (result == cur) {
            for (i = 1; i < g_E8A2; i++) {
                if (i == cur) {
                    if (g_E8A2 - 1 == i) break;
                    else i = i + 1;
                }
                flag = 0;
                if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                    if (control_table[i].type == 10) {
                        if (control_table[i].enabled != 0) flag = 1;
                    } else {
                        flag = 1;
                    }
                }
                if (flag == 0) continue;
                dy = (diry < 0)
                    ? y - control_table[i].y1 - (control_table[i].y2 - control_table[i].y1) / 2
                    : (control_table[i].y2 - control_table[i].y1) / 2 + control_table[i].y1 - y;
                dx = (control_table[i].x2 - control_table[i].x1) / 2 + control_table[i].x1 - x;
                if (control_table[i].x1 <= x && control_table[i].x2 >= x && (dx < -6 || dx > 6)) dx = 6;
                if (dx < 0) dx = -dx;
                if (dy < 0) dx = 500;
                if (dy == 0) dy = 1;
                ratio = (long)dx * 100 / dy;
                if (ratio >= 0 && ratio < 44) {
                    dist = (long)dx * dx + (long)dy * dy;
                    if (dist < best) {
                        best = dist;
                        result = i;
                    }
                }
            }
        }
    }
    if (dirx != 0 && diry == 0) {
        for (i = 1; i < g_E8A2; i++) {
            if (i == cur) {
                if (g_E8A2 - 1 == i) break;
                else i = i + 1;
            }
            flag = 0;
            if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                if (control_table[i].type == 10) {
                    if (control_table[i].enabled != 0) flag = 1;
                } else {
                    flag = 1;
                }
            }
            if (flag == 0) continue;
            dx = (dirx < 0)
                ? x - control_table[i].x1 - (control_table[i].x2 - control_table[i].x1) / 2
                : control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 - x;
            dy = (control_table[i].y2 - control_table[i].y1) / 2 + control_table[i].y1 - y;
            if (control_table[i].y1 <= y && control_table[i].y2 >= y && (dy < -6 || dy > 6)) dy = 6;
            if (dy > -6 && dy < 6 && dx > 0 && dx < best) {
                best = dx;
                result = i;
            }
        }
        if (result == cur) {
            for (i = 1; i < g_E8A2; i++) {
                if (i == cur) {
                    if (g_E8A2 - 1 == i) break;
                    else i = i + 1;
                }
                flag = 0;
                if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                    if (control_table[i].type == 10) {
                        if (control_table[i].enabled != 0) flag = 1;
                    } else {
                        flag = 1;
                    }
                }
                if (flag == 0) continue;
                dx = (dirx < 0)
                    ? x - control_table[i].x1 - (control_table[i].x2 - control_table[i].x1) / 2
                    : control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 - x;
                dy = (control_table[i].y2 - control_table[i].y1) / 2 + control_table[i].y1 - y;
                if (control_table[i].y1 <= y && control_table[i].y2 >= y && (dy < -6 || dy > 6)) dy = 6;
                if (dy < 0) dy = -dy;
                if (dx < 0) dy = 500;
                if (dx == 0) dx = 1;
                ratio = (long)dy * 100 / dx;
                if (ratio >= 0 && ratio < 44) {
                    dist = (long)dx * dx + (long)dy * dy;
                    if (dist < best) {
                        best = dist;
                        result = i;
                    }
                }
            }
        }
    }
    if (dirx != 0 && diry < 0) {
        for (i = 1; i < g_E8A2; i++) {
            if (i == cur) {
                if (g_E8A2 - 1 == i) break;
                else i = i + 1;
            }
            flag = 0;
            if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                if (control_table[i].type == 10) {
                    if (control_table[i].enabled != 0) flag = 1;
                } else {
                    flag = 1;
                }
            }
            if (flag == 0) continue;
            dx = (dirx > 0)
                ? control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 - x
                : x - control_table[i].x1 - (control_table[i].x2 - control_table[i].x1) / 2;
            dy = y - (control_table[i].y2 - control_table[i].y1) / 2 - control_table[i].y1;
            if (dx < 0 || dy < 0) {
                ratio = 500;
                continue;
            }
            if (dx >= dy && dy != 0) ratio = (long)dy * 100 / dx;
            if (dy > dx && dx != 0) ratio = (long)dx * 100 / dy;
            if (dx == 0 || dy == 0) ratio = 500;
            if (ratio >= 34 && ratio <= 105) {
                dist = (long)dx * dx + (long)dy * dy;
                if (dist < best) {
                    best = dist;
                    result = i;
                }
            }
        }
    }
    if (dirx != 0 && diry > 0) {
        for (i = 1; i < g_E8A2; i++) {
            if (i == cur) {
                if (g_E8A2 - 1 == i) break;
                else i = i + 1;
            }
            flag = 0;
            if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                if (control_table[i].type == 10) {
                    if (control_table[i].enabled != 0) flag = 1;
                } else {
                    flag = 1;
                }
            }
            if (flag == 0) continue;
            dx = (dirx > 0)
                ? control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 - x
                : x - control_table[i].x1 - (control_table[i].x2 - control_table[i].x1) / 2;
            dy = (control_table[i].y2 - control_table[i].y1) / 2 + control_table[i].y1 - y;
            if (dx < 0 || dy < 0) {
                ratio = 500;
                continue;
            }
            if (dx >= dy && dy != 0) ratio = (long)dy * 100 / dx;
            if (dy > dx && dx != 0) ratio = (long)dx * 100 / dy;
            if (dx == 0 || dy == 0) ratio = 500;
            if (ratio >= 34 && ratio <= 105) {
                dist = (long)dx * dx + (long)dy * dy;
                if (dist < best) {
                    best = dist;
                    result = i;
                }
            }
        }
    }
    return result;
}
void far FUN_1BBD1(int n)
{
    int x;
    int y;

    if (g_824E == 0) {
        x = control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2;
        y = control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2;
        if (y >= 0 && y < 200 && x >= 0 && x < 320) {
            g_E89C = x;
            g_E89A = y;
            FUN_18240(g_E89C, g_E89A);
            g_E89E = FUN_182A5();
            g_E89C = g_E89C - g_E89E;
            g_E89A = g_E89A - g_E89E;
            FUN_18800(g_E89C, g_E89A);
            FUN_18B89();
            FUN_18906(g_E89C, g_E89A);
            FUN_18D32(g_E89C, g_E89A);
        }
    }
}
int far FUN_1BCE9(void)
{
    int i;
    int x;
    int y;
    int result;
    int x1;
    int y1;
    int x2;
    int y2;

    x = FUN_187EA();
    y = FUN_187F5();
    result = 0;
    FUN_18240(x, y);
    g_E89E = FUN_182A5();
    for (i = 1; i < g_E8A2; i = i + 1) {
        x1 = control_table[i].x1;
        y1 = control_table[i].y1;
        x2 = control_table[i].x2;
        y2 = control_table[i].y2;
        if (x + g_E89E >= x1 && x + g_E89E <= x2 &&
            y + g_E89E >= y1 && y + g_E89E <= y2) {
            result = i;
            break;
        }
    }
    return result;
}
int far FUN_1BDB9(void)
{
    int x;
    int y;
    int i;

    x = FUN_187EA();
    y = FUN_187F5();
    i = 0;
    FUN_18240(x, y);
    g_E89E = FUN_182A5();
    i = FUN_1BCE9();
    if (control_table[i].type == 9) {
        *(int *)control_table[i].f_1A = control_table[i].f_18;
        return control_table[i].f_16;
    } else {
        if (control_table[i].type == 10 && control_table[i].enabled == 0) {
            return 0;
        }
        if (control_table[i].type == 12
            && (g_8250 == -1 || control_table[g_8250].type != 12)) {
            *control_table[i].f_1C = (FUN_187EA() - control_table[i].x1) / control_table[i].f_18;
            *control_table[i].f_1E = (FUN_187F5() - control_table[i].y1) / control_table[i].f_1A;
        }
        return i;
    }
}
int far FUN_1BF2B(void)
{
    while (!FUN_1856B()) {
    }
    return FUN_1858B();
}
void far FUN_1BF42(void)
{
    g_8268 = 0;
    while (FUN_1856B()) {
        FUN_1858B();
    }
    if (g_824E != 0) {
        while (FUN_182B0()) {
            FUN_22575();
        }
        FUN_18862();
        FUN_18873();
    }
}

int far FUN_1BF7E(void)
{
    char key;
    register int done;
    register int release;

    FUN_1BF42();
    done = 0;
    release = 0;
    g_E8A0 = g_E8A2;
    g_E8A2 = 1;
    while (!done) {
        if (g_824E != 0) {
            FUN_183E2();
            if (FUN_182B0() || FUN_18862()) {
                release = 1;
                done = 1;
            }
            if (FUN_1856B()) {
                key = FUN_1858B();
                switch (key) {
                case (char)0x91:
                    FUN_10E66();
                    break;
                case (char)0x92:
                    FUN_1852C();
                    FUN_18B89();
                    FUN_10E7B();
                    FUN_18906(FUN_187EA(), FUN_187F5());
                    FUN_18D32(FUN_187EA(), FUN_187F5());
                    FUN_18800(FUN_187EA(), FUN_187F5());
                    FUN_18544();
                    break;
                default:
                    FUN_18862();
                    done = 1;
                }
            }
        } else {
            if (FUN_1856B()) {
                key = FUN_1858B();
                switch (key) {
                case (char)0x91:
                    FUN_10E66();
                    break;
                case (char)0x92:
                    FUN_1852C();
                    FUN_18B89();
                    FUN_10E7B();
                    FUN_18906(FUN_187EA(), FUN_187F5());
                    FUN_18D32(FUN_187EA(), FUN_187F5());
                    FUN_18800(FUN_187EA(), FUN_187F5());
                    FUN_18544();
                    break;
                default:
                    done = 1;
                }
            }
        }
        FUN_18417();
        FUN_22575();
    }
    if (release) {
        FUN_183E2();
        while (FUN_182B0()) {
            FUN_22575();
        }
    }
    g_E8A2 = g_E8A0;
    FUN_18417();
    FUN_18862();
    FUN_18873();
    return -1;
}

int far FUN_1C109(char key)
{
    int x;
    int y;
    int best;
    int dx;
    int dy;
    register int result;
    register int i;

    switch (key) {
    case 'L':
        dx = -1;
        dy = 0;
        break;
    case 'R':
        dx = 1;
        dy = 0;
        break;
    case 'U':
        dx = 0;
        dy = -1;
        break;
    case 'D':
        dx = 0;
        dy = 1;
        break;
    case 'W':
        dx = -1;
        dy = -1;
        break;
    case 'X':
        dx = 1;
        dy = -1;
        break;
    case 'Y':
        dx = -1;
        dy = 1;
        break;
    case 'Z':
        dx = 1;
        dy = 1;
        break;
    default:
        dx = 0;
        dy = 0;
        break;
    }
    if (g_8258 != 0 && dy != 0) {
        result = 0;
        result = FUN_1F72E(dy);
        return result;
    }
    if (g_824E != 0) {
        x = FUN_187EA();
        y = FUN_187F5();
    } else {
        x = g_E89C;
        y = g_E89A;
    }
    best = 0;
    for (i = g_E8A2 - 1; i > 0; i--) {
        if (control_table[i].type < 12) {
            if (control_table[i].y1 <= y + g_E89E && control_table[i].y2 >= y + g_E89E &&
                control_table[i].x1 <= x + g_E89E && control_table[i].x2 >= x + g_E89E) {
                if (control_table[i].type != 10) {
                    best = i;
                } else if (control_table[i].enabled != 0) {
                    best = i;
                }
            }
        }
    }
    result = best;
    if (dx != 0 || dy != 0) {
        result = FUN_1AE25(dx, dy, best, x, y);
        if (result != best && result != 0) {
            g_E89C = control_table[result].x1 + (control_table[result].x2 - control_table[result].x1) / 2;
            g_E89A = control_table[result].y1 + (control_table[result].y2 - control_table[result].y1) / 2;
            FUN_1852C();
            if (g_E89C > 0 && g_E89C < 320 && g_E89A > 0 && g_E89A < 200) {
                FUN_18240(g_E89C, g_E89A);
                g_E89E = FUN_182A5();
                g_E89C = g_E89C - g_E89E;
                g_E89A = g_E89A - g_E89E;
                FUN_18B89();
                FUN_18906(g_E89C, g_E89A);
                FUN_18D32(g_E89C, g_E89A);
                FUN_18800(g_E89C, g_E89A);
            } else {
                result = best;
                g_E89C = x;
                g_E89A = y;
            }
            FUN_18544();
        }
    }
    return result;
}
void far FUN_1C3FF(int n)
{
    int ok;
    int maxlen;
    int edited;
    int width;
    int h;
    int done;
    int tries;
    char key;
    char buf[62];
    register int len;
    register int j;

    tries = 4;
    if (g_824E != 0) {
        while (FUN_182B0() != 0) FUN_2252B();
    }
    g_8282 = 0;
    g_8284 = 0;
    maxlen = control_table[n].f_20;
    width = control_table[n].x2 - control_table[n].x1;
    edited = 0;
    FUN_1852C();
    len = 0;
    key = 0;
    FUN_0DE88(control_table[n].font, control_table[n].color_set, control_table[n].color_set_2);
    strcpy(buf, (char *)control_table[n].f_16);
    while (buf[len] != 0) len++;
    while (FUN_0E26A(buf) > width && len > 0) {
        len -= len;
        buf[len] = 0;
    }
    g_8282 = len;
    if (g_8282 >= maxlen) g_8282 = maxlen;
    strcpy((char *)control_table[n].f_16, buf);
    h = FUN_0EF1D();
    FUN_1CC21(n, buf);
    done = 0;
    while (key != 12 && done == 0) {
        while (FUN_1856B() == 0 && done == 0) {
            if (g_8290 == -1) tries--;
            if (tries == 0) break;
            if (g_824E != 0 && (FUN_182B0() != 0 || FUN_18862() != 0)) {
                done = 1;
                break;
            }
            g_8284++;
            if (g_8284 > h * 2 - 1) g_8284 = 0;
            FUN_1CC21(n, buf);
        }
        if (tries == 0) break;
        if (done != 0) break;
        key = FUN_1858B();
        switch (key) {
        case 11:
            if (edited == 0) {
                buf[0] = 0;
                len = 0;
                g_8282 = 0;
                g_8284 = 0;
                edited = 1;
            } else if (len > 0) {
                if (g_8282 >= len) {
                    len = len - 1;
                    buf[len] = 0;
                    g_8282--;
                    g_8284 = 0;
                } else if (g_8282 > 0) {
                    for (j = g_8282; j < len; j++) buf[j - 1] = buf[j];
                    len--;
                    g_8282--;
                    g_8284 = 0;
                    buf[len] = 0;
                }
            }
            break;
        case 10:
            if (len > 0 && g_8282 < len) {
                for (j = g_8282; j < len; j++) buf[j] = buf[j + 1];
                len--;
                g_8284 = 0;
                buf[len] = 0;
            }
            break;
        case 1:
            edited = 1;
            if (g_8282 > 0) {
                g_8282--;
                g_8284 = 0;
            }
            break;
        case 2:
            if (g_8282 < maxlen && g_8282 < len) {
                g_8282++;
                g_8284 = 0;
                if (g_8282 >= len) {
                    buf[len] = ' ';
                    buf[len + 1] = 0;
                    if (g_8282 >= maxlen || FUN_0E26A(buf) > width) g_8282--;
                    buf[len] = 0;
                }
            }
            break;
        default:
            ok = 0;
            if (key == 27) {
                done = 2;
                ok = 0;
            } else if ((key > 64 && key < 93) || (key > 45 && key < 59) || key == ' ' ||
                       key == '-' || (key > 96 && key < 123)) {
                ok = 1;
            }
            if (ok == 1) {
                edited = 1;
                buf[len] = key;
                buf[len + 1] = 0;
                if (len < maxlen && FUN_0E26A(buf) <= width) {
                    buf[len] = 0;
                    if (g_8282 < len) {
                        for (j = len; j > g_8282; j--) buf[j] = buf[j - 1];
                        len++;
                        buf[g_8282] = key;
                        g_8282++;
                    } else {
                        buf[len] = key;
                        len = len + 1;
                        buf[len] = ' ';
                        buf[len + 1] = 0;
                        if (len < maxlen && FUN_0E26A(buf) <= width) g_8282++;
                    }
                    buf[len] = 0;
                    g_8284 = 0;
                } else {
                    buf[len] = 0;
                }
            }
            break;
        }
        FUN_1CC21(n, buf);
    }
    strcpy((char *)control_table[n].f_16, buf);
    if (done != 0 && g_824E != 0) {
        while (FUN_182B0() != 0) ;
    }
    FUN_18B89();
    FUN_18544();
    g_8250 = -1;
    g_8282 = 0;
    g_8284 = 0;
}

int far FUN_1C841(int x, int y, int w, char *text, int maxlen, int a6, int a7, int a8,
                  char *colors, int a10)
{
    int ok;
    int edited;
    int h;
    int tries;
    int done;
    int n;
    char key;
    char buf[62];
    register int len;
    register int j;

    tries = 4;
    FUN_1E9D3();
    if (g_824E != 0) {
        while (FUN_182B0() != 0) ;
        FUN_18862();
        FUN_18873();
    }
    FUN_1FC82(1);
    n = FUN_1D008(x, y, w, text, maxlen, a6, a7, a8, colors, "", a10);
    g_8250 = n;
    g_8282 = 0;
    g_8284 = 0;
    g_8286 = 0;
    edited = 0;
    len = 0;
    key = 0;
    h = FUN_0EF1D();
    strcpy(buf, text);
    while (buf[len] != 0) len++;
    while (FUN_0E26A(buf) > w && len > 0) {
        len -= len;
        buf[len] = 0;
    }
    g_8282 = len;
    if (g_8282 >= maxlen) g_8282 = maxlen;
    FUN_1CC21(n, buf);
    done = 0;
    while (key != 12 && done == 0) {
        while (FUN_1856B() == 0 && done == 0) {
            if (g_8290 == -1) tries--;
            if (tries == 0) break;
            if (g_824E != 0 && (FUN_182B0() != 0 || FUN_18862() != 0)) {
                done = 1;
                break;
            }
            g_8284++;
            if (g_8284 > h * 2 - 1) g_8284 = 0;
            FUN_1CC21(n, buf);
        }
        if (tries == 0) break;
        if (done != 0) break;
        key = FUN_1858B();
        switch (key) {
        case 11:
            if (edited == 0) {
                buf[0] = 0;
                len = 0;
                g_8282 = 0;
                g_8284 = 0;
                edited = 1;
            } else if (len > 0) {
                if (g_8282 >= len) {
                    len = len - 1;
                    buf[len] = 0;
                    g_8282--;
                    g_8284 = 0;
                } else if (g_8282 > 0) {
                    for (j = g_8282; j < len; j++) buf[j - 1] = buf[j];
                    len--;
                    g_8282--;
                    g_8284 = 0;
                    buf[len] = 0;
                }
            }
            break;
        case 10:
            if (len > 0 && g_8282 < len) {
                for (j = g_8282; j < len; j++) buf[j] = buf[j + 1];
                len--;
                g_8284 = 0;
                buf[len] = 0;
            }
            break;
        case 1:
            edited = 1;
            if (g_8282 > 0) {
                g_8282--;
                g_8284 = 0;
            }
            break;
        case 2:
            if (g_8282 < maxlen && g_8282 < len) {
                g_8282++;
                g_8284 = 0;
                if (g_8282 == len) {
                    buf[len] = ' ';
                    buf[len + 1] = 0;
                    if (FUN_0E26A(buf) > w) g_8282--;
                    buf[len] = 0;
                }
            }
            break;
        default:
            ok = 0;
            if (key == 27) {
                done = 2;
                ok = 0;
            } else if ((key > 64 && key < 93) || (key > 45 && key < 59) || key == ' ' ||
                       key == '-' || (key > 96 && key < 123)) {
                ok = 1;
            }
            if (ok == 1) {
                edited = 1;
                buf[len] = key;
                buf[len + 1] = 0;
                if (len < maxlen && FUN_0E26A(buf) <= w) {
                    buf[len] = 0;
                    if (g_8282 < len) {
                        for (j = len; j > g_8282; j--) buf[j] = buf[j - 1];
                        len++;
                        buf[g_8282] = key;
                        g_8282++;
                    } else {
                        buf[len] = key;
                        len = len + 1;
                        buf[len] = ' ';
                        buf[len + 1] = 0;
                        if (len < maxlen && FUN_0E26A(buf) <= w) g_8282++;
                    }
                    buf[len] = 0;
                    g_8284 = 0;
                } else {
                    buf[len] = 0;
                }
            }
            break;
        }
        FUN_1CC21(n, buf);
    }
    strcpy(text, buf);
    if (done != 0 && g_824E != 0) {
        while (FUN_182B0() != 0) ;
    }
    g_8250 = -1;
    FUN_1E9D3();
    FUN_18862();
    FUN_18873();
    g_8282 = 0;
    g_8284 = 0;
    if (done == 2) return -1;
    return 0;
}

void far FUN_1CC21(int n, char *text)
{
    char ch[2];
    int k;
    int cw;
    int x;
    int h;
    int y;
    int w;
    char buf[62];
    unsigned char cur[16];
    register int i;
    register int j;

    FUN_07246();
    FUN_1278A();
    FUN_100A4(cur, control_table[n].f_22, FUN_0EF1D());
    strcpy(buf, text);
    FUN_2252B();
    w = control_table[n].x2 - control_table[n].x1;
    i = n;
    FUN_0DE88(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
    h = FUN_0EF1D() - 1;
    if (control_table[i].f_1A != 0) {
        FUN_0B9E0(control_table[i].x1 - 1, control_table[i].y1, control_table[i].x2, control_table[i].y2,
                  control_table[i].f_1A);
    }
    ch[1] = 0;
    switch ((int)control_table[i].f_1E) {
    case 0:
        ch[0] = buf[g_8282];
        buf[g_8282] = 0;
        x = control_table[i].x1 + FUN_0E26A(buf);
        buf[g_8282] = ch[0];
        if (ch[0] == 0) ch[0] = ' ';
        cw = FUN_0E26A(ch);
        if (g_8284 > 0 && g_8284 <= h) {
            j = g_8284;
            y = control_table[i].y1 + h;
            for (k = 0; j > 0; k++, j--) {
                FUN_0BB1E(x, y - j + 1, x + cw + 1, y - j + 1, cur[k]);
            }
        } else if (g_8284 != 0) {
            j = h - (g_8284 - h);
            for (k = 0; j > 0; k++, j--) {
                FUN_0BB1E(x, control_table[i].y1 + j - 1, x + cw + 1, control_table[i].y1 + j - 1,
                          cur[h - k - 1]);
            }
        }
        break;
    case 1:
        ch[0] = buf[g_8282];
        buf[g_8282] = 0;
        x = control_table[i].x1 + FUN_0E26A(buf);
        buf[g_8282] = ch[0];
        if (ch[0] == 0) ch[0] = ' ';
        cw = FUN_0E26A(ch);
        j = g_8284 % 3;
        if (j == 0 && g_8286 == 0) {
            g_8286 = 1;
        } else if (j == 0 && g_8286 == 1) {
            g_8286 = 0;
        }
        y = control_table[i].y1 + h;
        if (g_8286 != 0) {
            FUN_0BB1E(x, y + 1, x + cw + 1, y + 1, cur[0]);
        }
        break;
    default:
        break;
    }
    FUN_0DE88(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
    FUN_0D04E();
    FUN_0CC63(control_table[n].x1, control_table[n].y1, buf);
    FUN_0F818();
    FUN_225C1();
    FUN_0726C(g_825A);
}

int far FUN_1D008(int x, int y, int w, char *a4, int a5, int a6, int a7, int a8, char *a9,
                  char *key, int a11)
{
    control_table[g_E8A2].x1 = x;
    control_table[g_E8A2].y1 = y;
    control_table[g_E8A2].font = FUN_0D7F5();
    control_table[g_E8A2].color_set = FUN_0D80A();
    control_table[g_E8A2].color_set_2 = FUN_0D81F();
    control_table[g_E8A2].x2 = x + w;
    control_table[g_E8A2].y2 = y + FUN_0EF1D();
    control_table[g_E8A2].f_20 = a5;
    control_table[g_E8A2].hotkey = *key;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    control_table[g_E8A2].help_entry = a11;
    control_table[g_E8A2].f_16 = (int)a4;
    control_table[g_E8A2].f_1A = a6;
    control_table[g_E8A2].f_1C = (int *)a7;
    control_table[g_E8A2].f_1E = (int *)a8;
    control_table[g_E8A2].f_22 = a9;
    control_table[g_E8A2].type = 4;
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1D1D7(int x, int y, int w, int a4, int a5, int a6, int a7, int a8, char *a9)
{
    control_table[g_E8A2].x1 = x;
    control_table[g_E8A2].y1 = y;
    control_table[g_E8A2].font = FUN_0D7F5();
    control_table[g_E8A2].color_set = FUN_0D80A();
    control_table[g_E8A2].color_set_2 = FUN_0D81F();
    control_table[g_E8A2].x2 = x + w;
    control_table[g_E8A2].y2 = y + FUN_0EF1D();
    control_table[g_E8A2].f_20 = a5;
    control_table[g_E8A2].hotkey = 0;
    control_table[g_E8A2].help_entry = a8;
    control_table[g_E8A2].f_16 = a4;
    control_table[g_E8A2].f_18 = a7;
    control_table[g_E8A2].f_1A = a6;
    control_table[g_E8A2].f_22 = a9;
    control_table[g_E8A2].type = 11;
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
void far FUN_1D33A(int n)
{
    control_table[n].y2 = control_table[n].y2 - 1;
}
int far FUN_1D367(int x, int y, int w, int a4, int a5, int a6, int a7, int a8, int *a9,
                  int *a10, int a11, char *a12, char *key, int a14)
{
    control_table[g_E8A2].x1 = x;
    control_table[g_E8A2].y1 = y - 1;
    control_table[g_E8A2].font = FUN_0D7F5();
    control_table[g_E8A2].color_set = FUN_0D80A();
    control_table[g_E8A2].color_set_2 = FUN_0D81F();
    control_table[g_E8A2].x2 = x + w;
    control_table[g_E8A2].y2 = y + FUN_0EF1D() + 1;
    control_table[g_E8A2].f_18 = a7;
    control_table[g_E8A2].hotkey = *key;
    control_table[g_E8A2].enabled = a5;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    control_table[g_E8A2].help_entry = a14;
    control_table[g_E8A2].f_16 = a4;
    control_table[g_E8A2].f_1A = a6;
    control_table[g_E8A2].highlight_mode = a8;
    control_table[g_E8A2].f_1C = a9;
    control_table[g_E8A2].f_1E = a10;
    control_table[g_E8A2].f_20 = a11;
    control_table[g_E8A2].f_22 = a12;
    control_table[g_E8A2].type = 10;
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1D577(char *key)
{
    char buf[30];
    int len;

    strcpy(buf, key);
    for (len = 0; buf[len] != 0 && len < 30; len++) {
    }
    control_table[g_E8A2].x1 = 500;
    control_table[g_E8A2].y1 = 500;
    control_table[g_E8A2].x2 = 500;
    control_table[g_E8A2].y2 = 500;
    control_table[g_E8A2].type = 8;
    control_table[g_E8A2].help_entry = -1;
    control_table[g_E8A2].f_16 = (int)key;
    control_table[g_E8A2].f_18 = 0;
    control_table[g_E8A2].f_1A = len;
    control_table[g_E8A2].hotkey = buf[0];
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1D6C7(int x, int y, int pic, char *key, int a5)
{
    control_table[g_E8A2].x1 = x;
    control_table[g_E8A2].y1 = y;
    control_table[g_E8A2].x2 = control_table[g_E8A2].x1 + FUN_13DD3(pic);
    control_table[g_E8A2].y2 = control_table[g_E8A2].y1 + FUN_13DE7(pic);
    control_table[g_E8A2].help_entry = a5;
    control_table[g_E8A2].f_20 = pic;
    control_table[g_E8A2].type = 5;
    control_table[g_E8A2].hotkey = *key;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1D80E(int x, int y, int pic, char *key, int a5)
{
    int x2;
    int y2;

    x2 = x + FUN_13DD3(pic);
    y2 = y + FUN_13DE7(pic);
    if (x2 < g_76DA || x > g_76DE) {
        return -10000;
    }
    if (y2 < g_76DC || y > g_76E0) {
        return -10000;
    }
    if (x >= g_76DA) {
        control_table[g_E8A2].x1 = x;
    } else {
        control_table[g_E8A2].x1 = g_76DA;
    }
    if (x2 <= g_76DE) {
        control_table[g_E8A2].x2 = x2;
    } else {
        control_table[g_E8A2].x2 = g_76DE;
    }
    if (y >= g_76DC) {
        control_table[g_E8A2].y1 = y;
    } else {
        control_table[g_E8A2].y1 = g_76DC;
    }
    if (y2 <= g_76E0) {
        control_table[g_E8A2].y2 = y2;
    } else {
        control_table[g_E8A2].y2 = g_76E0;
    }
    control_table[g_E8A2].help_entry = a5;
    control_table[g_E8A2].f_20 = pic;
    control_table[g_E8A2].type = 5;
    control_table[g_E8A2].hotkey = *key;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
void far FUN_1D9DE(int a, int b)
{
    g_8252 = a;
    g_8254 = b;
}
void far FUN_1D9EF(int x, int y, int a3, int pic, char *key, int a6)
{
    control_table[g_E8A2].x1 = x;
    control_table[g_E8A2].y1 = y;
    control_table[g_E8A2].f_16 = a3;
    control_table[g_E8A2].x2 = control_table[g_E8A2].x1 + FUN_13DD3(pic) - 1;
    control_table[g_E8A2].y2 = control_table[g_E8A2].y1 + FUN_13DE7(pic) - 1;
    control_table[g_E8A2].font = FUN_0D7F5();
    control_table[g_E8A2].color_set = FUN_0D80A();
    control_table[g_E8A2].help_entry = a6;
    control_table[g_E8A2].f_20 = pic;
    control_table[g_E8A2].f_1C = (int *)FUN_15F44(pic);
    control_table[g_E8A2].hotkey = *key;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
}
int far FUN_1DB79(int x, int y, char *a3, int pic, char *key, int a6)
{
    FUN_1D9EF(x, y, (int)a3, pic, key, a6);
    control_table[g_E8A2].type = 0;
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1DBB8(int x, int y, char *a3, int pic, int a5, char *key, int a6)
{
    FUN_1D9EF(x, y, (int)a3, pic, key, a6);
    control_table[g_E8A2].type = 1;
    control_table[g_E8A2].f_1A = a5;
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1DC0C(int x, int y, char *a3, int pic, int a5, char *key, int a6)
{
    FUN_1D9EF(x, y, (int)a3, pic, key, a6);
    control_table[g_E8A2].type = 2;
    control_table[g_E8A2].f_1A = a5;
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1DC60(int x, int y, char *a3, int pic, int a5, int a6, char *key, int a8)
{
    FUN_1D9EF(x, y, (int)a3, pic, key, a8);
    control_table[g_E8A2].type = 3;
    control_table[g_E8A2].f_1A = a5;
    control_table[g_E8A2].f_18 = a6;
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1DCC9(int x1, int y1, int x2, int y2, char *key, int a6)
{
    control_table[g_E8A2].x1 = x1;
    control_table[g_E8A2].y1 = y1;
    control_table[g_E8A2].x2 = x2;
    control_table[g_E8A2].y2 = y2;
    control_table[g_E8A2].type = 7;
    control_table[g_E8A2].help_entry = a6;
    control_table[g_E8A2].hotkey = *key;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1DDC4(int x1, int y1, int x2, int y2, char *key, int a6)
{
    if (x2 < g_76DA || x1 > g_76DE) {
        return -10000;
    }
    if (y2 < g_76DC || y1 > g_76E0) {
        return -10000;
    }
    if (x1 >= g_76DA) {
        control_table[g_E8A2].x1 = x1;
    } else {
        control_table[g_E8A2].x1 = g_76DA;
    }
    if (x2 <= g_76DE) {
        control_table[g_E8A2].x2 = x2;
    } else {
        control_table[g_E8A2].x2 = g_76DE;
    }
    if (y1 >= g_76DC) {
        control_table[g_E8A2].y1 = y1;
    } else {
        control_table[g_E8A2].y1 = g_76DC;
    }
    if (y2 <= g_76E0) {
        control_table[g_E8A2].y2 = y2;
    } else {
        control_table[g_E8A2].y2 = g_76E0;
    }
    control_table[g_E8A2].type = 7;
    control_table[g_E8A2].help_entry = a6;
    control_table[g_E8A2].hotkey = *key;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1DF57(char *key)
{
    control_table[g_E8A2].x1 = 500;
    control_table[g_E8A2].y1 = 500;
    control_table[g_E8A2].x2 = 500;
    control_table[g_E8A2].y2 = 500;
    control_table[g_E8A2].type = 7;
    control_table[g_E8A2].help_entry = -1;
    control_table[g_E8A2].hotkey = *key;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1E04D(int a6, int a8, int aA, int x1, int y1, int x2, int y2, char *key, int a16)
{
    control_table[g_E8A2].x1 = x1;
    control_table[g_E8A2].y1 = y1;
    control_table[g_E8A2].x2 = x2;
    control_table[g_E8A2].y2 = y2;
    control_table[g_E8A2].help_entry = a16;
    control_table[g_E8A2].type = 9;
    control_table[g_E8A2].f_18 = aA;
    control_table[g_E8A2].f_16 = a6;
    control_table[g_E8A2].f_1A = a8;
    control_table[g_E8A2].hotkey = *key;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
int far FUN_1E187(int x, int y, int cols, int rows, int cw, int ch, int *px, int *py, int a16)
{
    control_table[g_E8A2].x1 = x;
    control_table[g_E8A2].y1 = y;
    control_table[g_E8A2].x2 = x + cols * cw - 1;
    control_table[g_E8A2].y2 = y + rows * ch - 1;
    control_table[g_E8A2].help_entry = a16;
    control_table[g_E8A2].type = 12;
    control_table[g_E8A2].f_18 = cols;
    control_table[g_E8A2].f_1A = rows;
    control_table[g_E8A2].hotkey = 0;
    control_table[g_E8A2].f_1C = px;
    control_table[g_E8A2].f_1E = py;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
void far FUN_1E2E5(int a6, int a8, int aA, int aC, int aE, int a10, int a12, int a14, int *a16,
                   char *a18, int a1A)
{
    FUN_1E316(a6, a8, aA, aC, aE, a10, a12, a14, a16, 0, a18, a1A);
}
int far FUN_1E316(int x, int y, int px, int py, int a0E, int a10, int w, int h,
                  int *text, int tseg, char *key, int a1C)
{
    if (tseg == 0) {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov tseg, ax
    }
    control_table[g_E8A2].x1 = x;
    control_table[g_E8A2].y1 = y;
    control_table[g_E8A2].x2 = control_table[g_E8A2].x1 + w;
    control_table[g_E8A2].y2 = control_table[g_E8A2].y1 + h;
    control_table[g_E8A2].f_16 = a0E;
    control_table[g_E8A2].f_18 = a10;
    control_table[g_E8A2].f_1C = (int *)px;
    control_table[g_E8A2].f_1E = (int *)py;
    control_table[g_E8A2].help_entry = a1C;
    if (w > h) {
        control_table[g_E8A2].f_20 = 0;
    } else {
        control_table[g_E8A2].f_20 = 1;
    }
    control_table[g_E8A2].type = 6;
    control_table[g_E8A2].f_1A = tseg;
    control_table[g_E8A2].f_22 = (char *)text;
    control_table[g_E8A2].hotkey = *key;
    if (control_table[g_E8A2].hotkey > 96 && control_table[g_E8A2].hotkey < 123) {
        control_table[g_E8A2].hotkey = control_table[g_E8A2].hotkey - 32;
    }
    g_E8A2 = g_E8A2 + 1;
    return g_E8A2 - 1;
}
void far FUN_1E4F3(int n)
{
    int w;
    int val;
    int dst_seg;
    int dst_off;
    long t;
    int pos;

    if (control_table[n].f_20 == 0) {
        w = control_table[n].x2 - control_table[n].x1;
        pos = FUN_187EA() + g_E89E;
        t = (long)(pos - control_table[n].x1)
            * (long)((int)control_table[n].f_1E - (int)control_table[n].f_1C) / (long)w;
        if (control_table[n].x2 <= pos) {
            val = (int)control_table[n].f_1E;
        } else if (control_table[n].x1 >= pos) {
            val = (int)control_table[n].f_1C;
        } else {
            val = (int)control_table[n].f_1C + (int)t;
        }
    } else {
        w = control_table[n].y2 - control_table[n].y1;
        pos = FUN_187F5() + g_E89E;
        t = (long)(control_table[n].y2 - pos)
            * (long)((int)control_table[n].f_1E - (int)control_table[n].f_1C) / (long)w;
        if (control_table[n].y2 <= pos) {
            val = (int)control_table[n].f_1C;
        } else if (control_table[n].y1 >= pos) {
            val = (int)control_table[n].f_1E;
        } else {
            val = (int)t;
        }
    }
    if (control_table[n].f_16 > val) {
        val = control_table[n].f_16;
    }
    if (control_table[n].f_18 < val) {
        val = control_table[n].f_18;
    }
    dst_seg = control_table[n].f_1A;
    dst_off = (int)control_table[n].f_22;
    /* Assembly: a far access that saves ES (ASSEMBLY.md). */
    asm push es
    asm mov ax, val
    asm mov cx, dst_seg
    asm mov bx, dst_off
    asm mov es, cx
    asm mov es:[bx], ax
    asm pop es
}
void far FUN_1E770(int n)
{
    int pct;
    int range;
    int val;
    int vseg;
    int voff;
    long step;

    vseg = control_table[n].f_1A;
    voff = (int)control_table[n].f_22;
    /* Assembly: far accesses that save ES, this read and the write below (ASSEMBLY.md). */
    asm push es
    asm mov cx, vseg
    asm mov bx, voff
    asm mov es, cx
    asm mov ax, word ptr es:[bx]
    asm mov val, ax
    asm pop es
    range = (int)control_table[n].f_1E - (int)control_table[n].f_1C;
    pct = (int)((val - (int)control_table[n].f_1C) * 100L / range);
    pct += 5;
    if (pct > 100) {
        val = control_table[n].f_18;
    } else {
        step = pct * (long)range / 100;
        val = (int)control_table[n].f_1C + (int)step;
    }
    if (control_table[n].f_18 < val) {
        val = control_table[n].f_18;
    }
    asm push es
    asm mov ax, val
    asm mov cx, vseg
    asm mov bx, voff
    asm mov es, cx
    asm mov word ptr es:[bx], ax
    asm pop es
}

void far FUN_1E8A2(int n)
{
    int pct;
    int range;
    int val;
    int vseg;
    int voff;
    long step;

    vseg = control_table[n].f_1A;
    voff = (int)control_table[n].f_22;
    /* Assembly: far accesses that save ES, this read and the write below (ASSEMBLY.md). */
    asm push es
    asm mov cx, vseg
    asm mov bx, voff
    asm mov es, cx
    asm mov ax, word ptr es:[bx]
    asm mov val, ax
    asm pop es
    range = (int)control_table[n].f_1E - (int)control_table[n].f_1C;
    pct = (int)((val - (int)control_table[n].f_1C) * 100L / range);
    pct -= 5;
    if (pct < 0) {
        val = control_table[n].f_16;
    } else {
        step = pct * (long)range / 100;
        val = (int)control_table[n].f_1C + (int)step;
    }
    if (control_table[n].f_16 > val) {
        val = control_table[n].f_16;
    }
    asm push es
    asm mov ax, val
    asm mov cx, vseg
    asm mov bx, voff
    asm mov es, cx
    asm mov word ptr es:[bx], ax
    asm pop es
}
void far FUN_1E9D3(void)
{
    g_E8A2 = 1;
    g_8250 = -1;
    g_8268 = 0;
    g_8288 = 0;
    g_828E = -1;
}
void far FUN_1E9F6(int n)
{
    if (n > 0 && n < 15) {
        g_826E = n;
    } else {
        g_826E = 0;
    }
}
int far FUN_1EA13(int x, int y, int w, int a0C, char *list, int stride, int *sel, int *flags,
                  int vis, int ux, int uy, int upic, int dx, int dy, int dpic, int a24, int *a26,
                  int *a28, int a2A, char *a2C, int a2E)
{
    int done;
    int cnt;
    int lineh;
    int fh;
    int yy;
    int top;
    int ctl;
    char *p;
    int r;
    int flag;
    int hit;
    int dummy;
    int right;
    int j;
    int up;
    int down;
    int c1;
    int val;
    int c2;
    int saved;
    int shown;
    int upf;
    int downf;
    char buf[6];
    int i;

    g_8258 = 1;
    g_826C = 1;
    g_8270 = 0;
    c1 = FUN_0D834();
    c2 = FUN_0D81F();
    FUN_1FC82(1);
    FUN_1E9D3();
    right = x + w;
    fh = FUN_0EF1D();
    lineh = fh + FUN_0D866();
    done = 0;
    i = 0;
    cnt = 0;
    p = list;
    yy = y + lineh;
    r = 0;
    j = 0;
    while (done == 0) {
        FUN_100A4(buf, p, 2);
        if (buf[0] != 0) {
            if (cnt == 0 && (flags[i] != 0 || flags == 0)) {
                r = i;
                cnt = 1;
            }
            i++;
        } else {
            done = 1;
        }
        p += stride;
    }
    cnt = i;
    i = 0;
    if (*sel >= 0 && *sel < cnt) i = *sel;
    if (i + vis > cnt) {
        i = cnt - vis;
        if (i < 0) i = 0;
    }
    top = i;
    p = list + i * stride;
    for (j = 0; i < cnt && j < vis; i++, j++) {
        if (flags == 0) val = 1;
        else val = flags[i];
        FUN_1D367(x, yy, w, (int)p, val, (int)sel, i, a24, a26, a28, a2A, a2C, "", a2E);
        yy += lineh;
        p += stride;
    }
    shown = j;
    if (*sel < 0 || *sel >= cnt) {
        if (r > 0 && r < cnt) *sel = top;
        else *sel = -1;
    }
    FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), c1);
    dummy = 0;
    ctl = FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", g_8256);
    if (top == 0) upf = 1;
    else upf = 0;
    if (i >= cnt) downf = 1;
    else downf = 0;
    up = FUN_1DC0C(ux, uy, "", upic, (int)&upf, "\005", -1);
    down = FUN_1DC0C(dx, dy, "", dpic, (int)&downf, "\006", -1);
    done = 0;
    flag = 0;
    r = 0;
    saved = *sel;
    while (done == 0) {
        FUN_07246();
        r = FUN_1FC38();
        if (r < 0 || (r > 0 && r < up)) done = 1;
        if ((r > 0 && r < up && control_table[r].enabled == 0) || r == ctl) done = 0;
        if (r == up) {
            FUN_1E9D3();
            FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), c2);
            i = top - vis;
            if (i < 0) i = 0;
            top = i;
            *sel = -1;
            if (flags[i] != 0 || flags == 0) {
                *sel = top;
            } else {
                for (; top + vis > i; i++) {
                    if (flags[i] != 0 || flags == 0) {
                        *sel = i;
                        break;
                    }
                }
            }
            i = top;
            p = list + i * stride;
            j = 0;
            yy = y + lineh;
            for (; i < cnt && j < vis; i++, j++) {
                if (flags == 0) val = 1;
                else val = flags[i];
                FUN_1D367(x, yy, w, (int)p, val, (int)sel, i, a24, a26, a28, a2A, a2C, "", a2E);
                yy += lineh;
                p += stride;
            }
            shown = j;
            FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), c1);
            dummy = 0;
            FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", g_8256);
            if (top == 0) upf = 1;
            else upf = 0;
            if (i >= cnt) downf = 1;
            else downf = 0;
            up = FUN_1DC0C(ux, uy, "", upic, (int)&upf, "\005", -1);
            down = FUN_1DC0C(dx, dy, "", dpic, (int)&downf, "\006", -1);
        } else if (r == down) {
            FUN_1E9D3();
            FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), c2);
            i = top + vis;
            if (i + vis > cnt) {
                i = cnt - vis;
                if (i < 0) i = 0;
            }
            if (i >= cnt) i = top;
            top = i;
            *sel = -1;
            if (flags[top] != 0 || flags == 0) {
                *sel = top;
            } else {
                for (; top + vis > i; i++) {
                    if (flags[i] != 0 || flags == 0) {
                        *sel = i;
                        break;
                    }
                }
            }
            j = 0;
            i = top;
            p = list + i * stride;
            yy = y + lineh;
            for (; i < cnt && j < vis; i++, j++) {
                if (flags == 0) val = 1;
                else val = flags[i];
                FUN_1D367(x, yy, w, (int)p, val, (int)sel, i, a24, a26, a28, a2A, a2C, "", a2E);
                yy += lineh;
                p += stride;
            }
            shown = j;
            FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), c1);
            dummy = 0;
            FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", g_8256);
            if (top == 0) upf = 1;
            else upf = 0;
            if (i >= cnt) downf = 1;
            else downf = 0;
            up = FUN_1DC0C(ux, uy, "", upic, (int)&upf, "\005", -1);
            down = FUN_1DC0C(dx, dy, "", dpic, (int)&downf, "\006", -1);
        }
        if (g_826A != 0) {
            hit = FUN_1BDB9();
            if (hit > 0) *sel = control_table[hit].f_18;
        }
        if (g_8270 == 1) {
            FUN_1E9D3();
            FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), c2);
            i = top + 1;
            for (shown = top + vis; (flags[shown] == 0 && shown < cnt) || flags == 0; i++, shown++) {
            }
            if (shown >= cnt) i = top;
            if (i + vis > cnt) {
                i = cnt - vis;
                if (i < 0) i = 0;
            }
            top = i;
            p = list + i * stride;
            j = 0;
            yy = y + lineh;
            for (; i < cnt && j < vis; i++, j++) {
                if (flags == 0) val = 1;
                else val = flags[i];
                FUN_1D367(x, yy, w, (int)p, val, (int)sel, i, a24, a26, a28, a2A, a2C, "", a2E);
                yy += lineh;
                p += stride;
            }
            shown = j;
            if (flags[i - 1] != 0 || flags == 0) {
                *(int *)control_table[shown].f_1A = control_table[shown].f_18;
            }
            FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), c1);
            dummy = 0;
            FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", g_8256);
            if (top == 0) upf = 1;
            else upf = 0;
            if (i >= cnt) downf = 1;
            else downf = 0;
            up = FUN_1DC0C(ux, uy, "", upic, (int)&upf, "\005", -1);
            down = FUN_1DC0C(dx, dy, "", dpic, (int)&downf, "\006", -1);
        }
        if (g_8270 == -1) {
            FUN_1E9D3();
            FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), c2);
            i = top - 1;
            if (i < 0) i = 0;
            for (; (flags[i] == 0 && i > 0) || flags == 0; i--) {
            }
            top = i;
            p = list + i * stride;
            j = 0;
            yy = y + lineh;
            for (; i < cnt && j < vis; i++, j++) {
                if (flags == 0) val = 1;
                else val = flags[i];
                FUN_1D367(x, yy, w, (int)p, val, (int)sel, i, a24, a26, a28, a2A, a2C, "", a2E);
                yy += lineh;
                p += stride;
            }
            shown = j;
            *sel = control_table[1].f_18;
            FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), c1);
            dummy = 0;
            FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", g_8256);
            if (top == 0) upf = 1;
            else upf = 0;
            if (i >= cnt) downf = 1;
            else downf = 0;
            up = FUN_1DC0C(ux, uy, "", upic, (int)&upf, "\005", -1);
            down = FUN_1DC0C(dx, dy, "", dpic, (int)&downf, "\006", -1);
        }
        g_8270 = 0;
        FUN_2252B();
        FUN_0F818();
        FUN_225C1();
        if (flag == 0) {
            FUN_127E3();
            flag = 1;
        }
        FUN_0726C(g_825A);
    }
    FUN_1E9D3();
    g_8258 = 0;
    g_826A = 1;
    g_826C = 0;
    FUN_18862();
    FUN_18873();
    if (r < 0) {
        *sel = saved;
        return -1;
    }
    return r + top - 1;
}

int far FUN_1F4B7(int x, int y, int w, char *a0C, char *list, int stride, int *sel, int *flags,
                  int a16, int a18, int a1A, int a1C, int a1E, int a20)
{
    int done;
    int i;
    int cnt;
    int lineh;
    int fh;
    int yy;
    int right;
    int ctl;
    char *p;
    int flag;
    int hit;
    int dummy;
    int val;
    char buf[6];
    int r;

    g_8258 = 1;
    FUN_1FC82(1);
    FUN_1E9D3();
    right = x + w;
    fh = FUN_0EF1D();
    lineh = fh + FUN_0D866();
    done = 0;
    i = 0;
    cnt = 0;
    p = list;
    yy = y;
    r = -1;
    while (done == 0) {
        FUN_100A4(buf, p, 2);
        if (buf[0] != 0) {
            if (cnt == 0 && (flags[i] != 0 || flags == 0)) {
                r = i;
                cnt = 1;
            }
            yy += lineh;
            if (flags == 0) val = 1;
            else val = flags[i];
            FUN_1D367(x, yy, w, (int)p, val, (int)sel, i, a16, (int *)a18, (int *)a1A, a1C,
                      (char *)a1E, "", a20);
            i++;
        } else {
            done = 1;
        }
        p += stride;
    }
    cnt = i;
    FUN_0DE88(FUN_0D7F5(), FUN_0D80A(), FUN_0D834());
    dummy = 0;
    ctl = FUN_1D367(x, y, w, (int)a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", g_8256);
    if (*sel < 0 || *sel >= cnt || *sel < r) {
        if (r >= 0 && r < cnt) *sel = control_table[r + 1].f_18;
        else *sel = -1;
    }
    done = 0;
    flag = 0;
    r = 0;
    while (done == 0) {
        FUN_07246();
        r = FUN_1FC38();
        if (r != 0) done = 1;
        if ((r > 0 && flags[r - 1] == 0 && flags != 0) || r == ctl) done = 0;
        if (done != 0) break;
        FUN_2252B();
        if (g_826A != 0) {
            hit = FUN_1BDB9();
            if (hit > 0) *sel = control_table[hit].f_18;
        }
        FUN_0F818();
        FUN_225C1();
        if (flag == 0) {
            FUN_127E3();
            flag = 1;
        }
        FUN_0726C(g_825A);
    }
    FUN_1E9D3();
    g_8258 = 0;
    g_826A = 1;
    FUN_18862();
    FUN_18873();
    if (r < 0) return -1;
    return r - 1;
}

void far FUN_1F723(void)
{
    g_826A = 0;
}
int far FUN_1F72E(int dir)
{
    int i;
    int start;
    int j;

    start = FUN_1BDB9();
    i = start;
    if (start != 0) {
        if (dir == 1) {
            while ((i++, g_E8A2 - 1) > i && control_table[i].type == 10) {
                if (control_table[i].enabled != 0) break;
            }
            if (i >= g_E8A2 - 1 || control_table[i].type != 10) {
                if (g_826C == 0) {
                    for (i = 1; control_table[i].enabled == 0 && i < g_E8A2 - 1; i++) ;
                    if (i >= g_E8A2 - 1) i = start;
                } else {
                    i = start;
                    g_8270 = 1;
                }
            }
        } else if (g_826C != 0 && i == 1) {
            g_8270 = -1;
            i = 1;
        } else {
            if (i > 1) {
                i--;
            } else {
                i = g_E8A2 - 2;
            }
            for (; control_table[i].type != 10 && i > 0; i--) ;
            for (; i > 0; i--) {
                if (control_table[i].enabled != 0) break;
            }
            if (i <= 0) {
                if (g_826C != 0) {
                    g_8270 = -1;
                    i = 1;
                } else {
                    i = g_E8A2 - 2;
                    for (; control_table[i].type != 10 && i > 0; i--) ;
                    for (; control_table[i].enabled == 0 && i > 0; i--) ;
                    if (i == 0) i = start;
                }
            }
        }
    } else if (*(int *)control_table[1].f_1A >= 0) {
        start = *(int *)control_table[1].f_1A + 1;
        if (start < 0 || start > g_E8A2 - 1) start = 0;
        i = start;
        if (dir == 1) {
            while ((i++, g_E8A2 - 1) > i && control_table[i].type == 10) {
                if (control_table[i].enabled != 0) break;
            }
            if ((i >= g_E8A2 || control_table[i].type != 10) && g_826C != 0) {
                g_8270 = 1;
            } else if (i >= g_E8A2 - 1) {
                for (i = 1; control_table[i].enabled == 0 && i < g_E8A2 - 1; i++) ;
                if (i >= g_E8A2 - 1) i = start;
            }
        } else if (i == 1 && g_826C != 0) {
            g_8270 = -1;
        } else {
            if (i > 1) {
                i--;
            } else {
                i = g_E8A2 - 2;
            }
            for (; i > 0; i--) {
                if (control_table[i].enabled != 0) break;
            }
            if (i == 0) {
                i = g_E8A2 - 2;
                for (; control_table[i].enabled == 0 && i > 0; i--) ;
                if (i == 0) i = start;
            }
        }
    } else {
        for (j = 1; j < g_E8A2; j++) {
            if (control_table[j].enabled != 0) {
                i = j;
                break;
            }
        }
        if (j >= g_E8A2) i = 0;
    }
    if (i < 0 || i > g_E8A2 - 1) i = 0;
    if (i > 0) {
        g_E89C = control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2;
        g_E89A = control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2;
        if (FUN_187EA() != g_E89C || FUN_187F5() != g_E89A) {
            FUN_1852C();
            FUN_18240(g_E89C, g_E89A);
            g_E89E = FUN_182A5();
            g_E89C = g_E89C - g_E89E;
            g_E89A = g_E89A - g_E89E;
            FUN_18B89();
            FUN_18906(g_E89C, g_E89A);
            FUN_18D32(g_E89C, g_E89A);
            FUN_18800(g_E89C, g_E89A);
            *(int *)control_table[i].f_1A = control_table[i].f_18;
            FUN_18544();
        }
    }
    return i;
}
void far FUN_1FB53(int n)
{
    g_E8A2 = n + 1;
    g_8250 = -1;
}
int far FUN_1FB65(void)
{
    return g_E8A2;
}
void far FUN_1FB6F(int mode)
{
    control_table = (struct Control far *)FUN_07F20(FUN_07B8F(0x165));
    switch (mode) {
    case 0:
    reset:
        FUN_1838C();
        g_824E = 0;
        g_E89C = 158;
        g_E89A = 100;
        FUN_18800(158, 100);
        break;
    case 1:
        FUN_181FC(1, &mouse_setup_region);
        g_824E = FUN_182F6();
        if (g_824E == 0) {
            FUN_1838C();
            g_E89C = 158;
            g_E89A = 100;
            FUN_18800(158, 100);
        } else {
            g_824E = 1;
        }
        break;
    case 2:
        goto reset;
    default:
        break;
    }
    FUN_18AB7(158, 100);
    g_E898 = 0;
    g_8250 = -1;
    g_8272 = 0;
    FUN_1E9D3();
}
int far FUN_1FC38(void)
{
    int result;

    if (g_E898 > 0) {
        g_E898--;
        return 0;
    } else if (g_E898 < 0) {
        g_E898 = 0;
    }
    if (g_E8A2 <= 1) {
        return 0;
    }
    if (g_824E != 0) {
        result = FUN_1906C();
    } else {
        result = FUN_1A2E4();
    }
    FUN_1278A();
    return result;
}

void far FUN_1FC82(int n)
{
    g_E898 = n;
    FUN_18862();
    FUN_18873();
}
int far FUN_1FC97(void)
{
    return g_E898;
}
void far FUN_1FCA1(int n)
{
    if (control_table[n].type == 10) control_table[n].enabled = 0;
}
void far FUN_1FCD0(int n)
{
    if (control_table[n].type == 10) control_table[n].enabled = 1;
}
void far FUN_1FCFF(void)
{
    int i;
    int j;
    int h;
    int w;
    int val;
    int vseg;
    int voff;
    int flag;
    int x1;
    int x2;
    int y1;
    int y2;

    x1 = g_76DA;
    x2 = g_76DE;
    y1 = g_76DC;
    y2 = g_76E0;
    FUN_0B2A7();
    FUN_1278A();
    for (i = 1; i < g_E8A2; i++) {
        if (g_8250 == i && control_table[i].type != 4 && control_table[i].type != 12) {
            FUN_21202(i, 1);
        } else {
            switch (control_table[i].type) {
            case 0:
                FUN_13D92(control_table[i].f_20);
                ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
                FUN_0DE88(control_table[i].font, control_table[i].color_set);
                h = (FUN_0EF1D() - 1) / 2;
                FUN_0CA11(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                          control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                          (char *)control_table[i].f_16);
                break;
            case 1:
                if (*(int *)control_table[i].f_1A == 0) {
                    FUN_13D92(control_table[i].f_20);
                    ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
                    FUN_0DE88(control_table[i].font, control_table[i].color_set);
                    h = (FUN_0EF1D() - 1) / 2;
                    FUN_0CA11(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                              control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                              (char *)control_table[i].f_16);
                } else {
                    if (control_table[i].f_1C == 0) {
                        FUN_13D92(control_table[i].f_20);
                        ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
                    } else {
                        FUN_13D2C(control_table[i].f_20, 1);
                    }
                    FUN_13913(control_table[i].x1, control_table[i].y1, control_table[i].f_20);
                    FUN_0DE88(control_table[i].font, control_table[i].color_set);
                    h = (FUN_0EF1D() - 1) / 2;
                    FUN_0CA11(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 + g_8252,
                              control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + g_8254 - h,
                              (char *)control_table[i].f_16);
                }
                break;
            case 2:
                if (*(int *)control_table[i].f_1A == 0) {
                    FUN_13D92(control_table[i].f_20);
                    ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
                    FUN_0DE88(control_table[i].font, control_table[i].color_set);
                    h = (FUN_0EF1D() - 1) / 2;
                    FUN_0CA11(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                              control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                              (char *)control_table[i].f_16);
                } else {
                    if (control_table[i].f_1C == 0) {
                        FUN_13D92(control_table[i].f_20);
                        ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
                    } else {
                        FUN_13D2C(control_table[i].f_20, 1);
                    }
                    FUN_13913(control_table[i].x1, control_table[i].y1, control_table[i].f_20);
                    FUN_0DE88(control_table[i].font, control_table[i].color_set);
                    h = (FUN_0EF1D() - 1) / 2;
                    FUN_0CA11(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 + g_8252,
                              control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + g_8254 - h,
                              (char *)control_table[i].f_16);
                }
                break;
            case 3:
                if (*(int *)control_table[i].f_1A != control_table[i].f_18) {
                    FUN_13D92(control_table[i].f_20);
                    FUN_13913(control_table[i].x1, control_table[i].y1, control_table[i].f_20);
                    FUN_0DE88(control_table[i].font, control_table[i].color_set);
                    h = (FUN_0EF1D() - 1) / 2;
                    FUN_0CA11(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                              control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                              (char *)control_table[i].f_16);
                } else {
                    if (control_table[i].f_1C == 0) {
                        FUN_13D92(control_table[i].f_20);
                        ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
                    } else {
                        FUN_13D2C(control_table[i].f_20, 1);
                    }
                    FUN_13913(control_table[i].x1, control_table[i].y1, control_table[i].f_20);
                    FUN_0DE88(control_table[i].font, control_table[i].color_set);
                    h = (FUN_0EF1D() - 1) / 2;
                    FUN_0CA11(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 + g_8252,
                              control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + g_8254 - h,
                              (char *)control_table[i].f_16);
                }
                break;
            case 10:
                FUN_0DE88(control_table[i].font, control_table[i].color_set, g_826E);
                w = FUN_0D866() / 2;
                if (w == 0) {
                    w = 1;
                }
                h = FUN_0EF1D();
                if (*(int *)control_table[i].f_1A != control_table[i].f_18) {
                    if (control_table[i].enabled != 0) {
                        FUN_0CC63(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
                    } else {
                        FUN_0DE88(control_table[i].font, control_table[i].color_set_2, g_826E);
                        FUN_0CC63(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
                    }
                } else {
                    FUN_0B89D(control_table[i].x1 - 1, control_table[i].y1 - w + 1, control_table[i].x2,
                              control_table[i].y1 + h + 1, control_table[i].highlight_mode, control_table[i].f_1C,
                              control_table[i].f_1E, control_table[i].f_20, control_table[i].f_22);
                    FUN_0CC63(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
                }
                break;
            case 4:
                if (g_8250 != i) {
                    FUN_0DE88(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                    if (control_table[i].f_1A != 0) {
                        FUN_0B9E0(control_table[i].x1 - 1, control_table[i].y1, control_table[i].x2, control_table[i].y2,
                                  control_table[i].f_1A);
                    }
                    if (control_table[i].f_1C == 0) {
                        FUN_0CC63(control_table[i].x1, control_table[i].y1, (char *)control_table[i].f_16);
                    } else {
                        FUN_0C9DC(control_table[i].x2, control_table[i].y1, (char *)control_table[i].f_16);
                    }
                }
                break;
            case 6:
                vseg = control_table[i].f_1A;
                voff = (int)control_table[i].f_22;
                /* Assembly: far accesses that save ES, this read and the write below (ASSEMBLY.md). */
                asm push es
                asm mov ax, vseg
                asm mov bx, voff
                asm mov es, ax
                asm mov ax, word ptr es:[bx]
                asm mov val, ax
                asm pop es
                if (control_table[i].f_16 > val) {
                    val = control_table[i].f_16;
                }
                if (control_table[i].f_18 < val) {
                    val = control_table[i].f_18;
                }
                asm push es
                asm mov ax, val
                asm mov cx, vseg
                asm mov bx, voff
                asm mov es, cx
                asm mov word ptr es:[bx], ax
                asm pop es
                break;
            case 11:
                if (g_828E != i) {
                    switch ((int)control_table[i].f_22) {
                    case 0:
                    plain:
                        FUN_0DE88(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case 1:
                        ((void (far *)(int, int, int))FUN_0C57B)(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case -1:
                        FUN_0C54E(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    default:
                        goto plain;
                    }
                    if (control_table[i].f_1A != 0) {
                        FUN_0B9E0(control_table[i].x1 - 1, control_table[i].y1, control_table[i].x2, control_table[i].y2,
                                  control_table[i].f_1A);
                    }
                    FUN_0CC63(control_table[i].x1 + 10, control_table[i].y1, (char *)control_table[i].f_16);
                } else {
                    switch ((int)control_table[i].f_22) {
                    case 0:
                    focus:
                        FUN_0DE88(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case 1:
                        ((void (far *)(int, int, int))FUN_0C57B)(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case -1:
                        FUN_0C54E(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    default:
                        goto focus;
                    }
                    FUN_0D04E();
                    if (control_table[i].f_1A != 0) {
                        FUN_0B9E0(control_table[i].x1 - 1, control_table[i].y1, control_table[i].x2, control_table[i].y2,
                                  control_table[i].f_1A);
                    }
                    flag = 0;
                    if (g_8284 / 2 != g_8286) {
                        flag = 1;
                    }
                    g_8286 = g_8284 / 2;
                    g_8284++;
                    if (g_8284 > 3) {
                        g_8284 = 0;
                    }
                    if (flag != 0) {
                        if (g_8286 == 0) {
                            for (j = 0; g_E87A[j] != '_' && control_table[i].f_20 > j; j++) {
                            }
                            g_E87A[j] = 0;
                        } else {
                            for (j = 0; g_E87A[j] != 0 && control_table[i].f_20 - 1 > j; j++) {
                            }
                            if (control_table[i].f_20 - 1 > j) {
                                strcat(g_E87A, "_");
                            }
                        }
                    }
                    if (control_table[i].f_18 != 0) {
                        FUN_13913(control_table[i].x1, control_table[i].y1, control_table[i].f_18);
                    }
                    FUN_0CC63(control_table[i].x1 + 10, control_table[i].y1, g_E87A);
                    FUN_0D040();
                }
                break;
            default:
                break;
            }
            if (g_828A != 0 && control_table[i].type != 8) {
                FUN_0B37E(control_table[i].x1, control_table[i].y1, control_table[i].x2, control_table[i].y1, 14);
                FUN_0B37E(control_table[i].x1, control_table[i].y1, control_table[i].x1, control_table[i].y2, 14);
                FUN_0B37E(control_table[i].x1, control_table[i].y2, control_table[i].x2, control_table[i].y2, 14);
                FUN_0B37E(control_table[i].x2, control_table[i].y1, control_table[i].x2, control_table[i].y2, 14);
            }
        }
    }
    if (g_828C != 0 && g_8298 != 0) {
        for (i = 0; i < g_8298; i++) {
            j = i * 5;
            if (((int *)cur_help_regions)[j] != -1) {
                FUN_0B37E(((int *)cur_help_regions)[j + 1], ((int *)cur_help_regions)[j + 2],
                          ((int *)cur_help_regions)[j + 3], ((int *)cur_help_regions)[j + 2], 0xB4);
                FUN_0B37E(((int *)cur_help_regions)[j + 1], ((int *)cur_help_regions)[j + 2],
                          ((int *)cur_help_regions)[j + 1], ((int *)cur_help_regions)[j + 4], 0xB4);
                FUN_0B37E(((int *)cur_help_regions)[j + 1], ((int *)cur_help_regions)[j + 4],
                          ((int *)cur_help_regions)[j + 3], ((int *)cur_help_regions)[j + 4], 0xB4);
                FUN_0B37E(((int *)cur_help_regions)[j + 3], ((int *)cur_help_regions)[j + 2],
                          ((int *)cur_help_regions)[j + 3], ((int *)cur_help_regions)[j + 4], 0xB4);
            }
        }
    }
    FUN_0B250(x1, y1, x2, y2);
}

void far FUN_21202(int n, int state)
{
    int i;
    int h;
    int w;

    switch (control_table[n].type) {
    case 0:
        if (state == 0) {
            FUN_13D92(control_table[n].f_20);
            ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            FUN_0DE88(control_table[n].font, control_table[n].color_set);
            h = (FUN_0EF1D() - 1) / 2;
            FUN_0CA11(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2,
                      control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 - h,
                      (char *)control_table[n].f_16);
        } else {
            if (control_table[n].f_1C == 0) {
                FUN_13D92(control_table[n].f_20);
                ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            } else {
                FUN_13D2C(control_table[n].f_20, 1);
            }
            ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            FUN_0DE88(control_table[n].font, control_table[n].color_set);
            h = (FUN_0EF1D() - 1) / 2;
            FUN_0CA11(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2 + g_8252,
                      control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 + g_8254 - h,
                      (char *)control_table[n].f_16);
        }
        break;
    case 1:
        if (state == 0 || *(int *)control_table[n].f_1A == 1) {
            FUN_13D92(control_table[n].f_20);
            ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            FUN_0DE88(control_table[n].font, control_table[n].color_set);
            h = (FUN_0EF1D() - 1) / 2;
            FUN_0CA11(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2,
                      control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 - h,
                      (char *)control_table[n].f_16);
        } else {
            if (control_table[n].f_1C == 0) {
                FUN_13D92(control_table[n].f_20);
                ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            } else {
                FUN_13D2C(control_table[n].f_20, 1);
            }
            ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            FUN_0DE88(control_table[n].font, control_table[n].color_set);
            h = (FUN_0EF1D() - 1) / 2;
            FUN_0CA11(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2 + g_8252,
                      control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 + g_8254 - h,
                      (char *)control_table[n].f_16);
        }
        break;
    case 2:
        if (*(int *)control_table[n].f_1A == 0 && state != 1) {
            FUN_13D92(control_table[n].f_20);
            ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            FUN_0DE88(control_table[n].font, control_table[n].color_set);
            h = (FUN_0EF1D() - 1) / 2;
            FUN_0CA11(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2,
                      control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 - h,
                      (char *)control_table[n].f_16);
        } else {
            if (control_table[n].f_1C == 0) {
                FUN_13D92(control_table[n].f_20);
                ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            } else {
                FUN_13D2C(control_table[n].f_20, 1);
            }
            ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            FUN_0DE88(control_table[n].font, control_table[n].color_set);
            h = (FUN_0EF1D() - 1) / 2;
            FUN_0CA11(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2 + g_8252,
                      control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 + g_8254 - h,
                      (char *)control_table[n].f_16);
        }
        break;
    case 3:
        if (state == 0) {
            *(int *)control_table[n].f_1A = -1000;
        } else {
            *(int *)control_table[n].f_1A = control_table[n].f_18;
        }
        i = n;
        if (*(int *)control_table[i].f_1A != control_table[i].f_18) {
            FUN_13D92(control_table[i].f_20);
            FUN_13913(control_table[i].x1, control_table[i].y1, control_table[i].f_20);
            FUN_0DE88(control_table[i].font, control_table[i].color_set);
            h = (FUN_0EF1D() - 1) / 2;
            FUN_0CA11(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                      control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                      (char *)control_table[i].f_16);
        } else {
            if (control_table[i].f_1C == 0) {
                FUN_13D92(control_table[i].f_20);
                ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
            } else {
                FUN_13D2C(control_table[i].f_20, 1);
            }
            FUN_13913(control_table[i].x1, control_table[i].y1, control_table[i].f_20);
            FUN_0DE88(control_table[i].font, control_table[i].color_set);
            h = (FUN_0EF1D() - 1) / 2;
            FUN_0CA11(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 + g_8252,
                      control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + g_8254 - h,
                      (char *)control_table[i].f_16);
        }
        break;
    case 10:
        if (state == 0) {
            *(int *)control_table[n].f_1A = 0;
        } else if (control_table[n].enabled != 0) {
            *(int *)control_table[n].f_1A = control_table[n].f_18;
        }
        i = n;
        FUN_0DE88(control_table[i].font, control_table[i].color_set, g_826E);
        w = FUN_0D866() / 2;
        if (w == 0) {
            w = 1;
        }
        h = FUN_0EF1D();
        if (*(int *)control_table[i].f_1A != control_table[i].f_18) {
            if (control_table[i].enabled != 0) {
                FUN_0CC63(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
            } else {
                FUN_0DE88(control_table[i].font, control_table[i].color_set_2, g_826E);
                FUN_0CC63(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
                FUN_0D040();
            }
        } else {
            FUN_0B89D(control_table[i].x1 - 1, control_table[i].y1 - w + 1, control_table[i].x2,
                      control_table[i].y1 + h + 1, control_table[i].highlight_mode, control_table[i].f_1C,
                      control_table[i].f_1E, control_table[i].f_20, control_table[i].f_22);
            FUN_0CC63(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
        }
        break;
    case 12:
        if (state == 1) {
            *control_table[n].f_1C = (FUN_187EA() - control_table[n].x1) / control_table[n].f_18;
            *control_table[n].f_1E = (FUN_187F5() - control_table[n].y1) / control_table[n].f_1A;
            if ((control_table[n].x2 - control_table[n].x1) / control_table[n].f_18 < *control_table[n].f_1C) {
                *control_table[n].f_1C = (control_table[n].x2 - control_table[n].x1) / control_table[n].f_18;
            }
            if ((control_table[n].y2 - control_table[n].y1) / control_table[n].f_1A < *control_table[n].f_1E) {
                *control_table[n].f_1E = (control_table[n].y2 - control_table[n].y1) / control_table[n].f_1A;
            }
            if (*control_table[n].f_1C < 0) {
                *control_table[n].f_1C = 0;
            }
            if (*control_table[n].f_1E < 0) {
                *control_table[n].f_1E = 0;
            }
        }
        break;
    case 6:
        if (state == 1) {
            FUN_1E4F3(n);
        }
        break;
    case 9:
        if (state == 1) {
            *(int *)control_table[n].f_1A = control_table[n].f_18;
        }
        break;
    case 4:
        FUN_1C3FF(n);
        break;
    default:
        break;
    }
}

void far FUN_222C8(int n, int x, int y)
{
    if (x >= 0 && x < 0x140 && y >= 0 && y < 0xC8) {
        if (g_824E != 0) {
            FUN_1852C();
            if (n != g_8250) {
                if (g_8250 == -1) {
                    FUN_18B89();
                    g_8250 = n;
                    FUN_21202(n, 1);
                    if (control_table[n].type == 4) {
                        x = FUN_187EA();
                        y = FUN_187F5();
                    }
                    FUN_18906(x, y);
                    FUN_18D32(x, y);
                    FUN_18800(x, y);
                } else if (g_8250 != n) {
                    FUN_18B89();
                    if (control_table[g_8250].type != 3 || control_table[n].type == 3) {
                        if (control_table[g_8250].type == 10) {
                            if (control_table[n].type == 10 && control_table[n].enabled != 0) {
                                FUN_21202(g_8250, 0);
                            }
                        } else {
                            FUN_21202(g_8250, 0);
                        }
                    }
                    g_8250 = n;
                    FUN_21202(n, 1);
                    if (control_table[n].type == 4) {
                        x = FUN_187EA();
                        y = FUN_187F5();
                    }
                    FUN_18906(x, y);
                    FUN_18D32(x, y);
                    FUN_18800(x, y);
                }
            }
            FUN_18544();
        } else {
            FUN_18B89();
            FUN_12778();
            g_8250 = n;
            FUN_21202(n, 1);
            g_8250 = -1;
            FUN_1278A();
            FUN_18906(x, y);
            FUN_18D32(x, y);
            FUN_18800(x, y);
        }
    }
}

void far FUN_224A3(int n)
{
    g_8256 = n;
}
void far FUN_224AE(void)
{
    g_8256 = -1;
}
void far FUN_224B9(void (far *fn)(void), int n)
{
    g_E8A8 = (long)fn;
    g_824A = 1;
    if (n > 0 && n < 10) {
        g_825A = n;
    } else {
        g_825A = 2;
    }
}

void far FUN_224E9(void)
{
    g_E8A4 = g_E8A8;
}

void far FUN_224FC(void)
{
    g_E8A8 = g_E8A4;
    g_824A = 1;
}

void far FUN_22515(void)
{
    g_824A = 0;
}

void far FUN_22520(void)
{
    g_824A = 1;
}

void far FUN_2252B(void)
{
    if (g_824A)
        (*(void (far **)(void))&g_E8A8)();
}

void far FUN_2253B(void)
{
    if (g_824A) {
        FUN_07246();
        FUN_1278A();
        FUN_2252B();
        FUN_0F818();
        FUN_225C1();
        FUN_0726C(1);
    } else {
        FUN_0F818();
        FUN_225C1();
    }
}

void far FUN_22575(void)
{
    if (g_824A) {
        FUN_07246();
        FUN_1278A();
        FUN_2252B();
        FUN_0F818();
        FUN_225C1();
        FUN_0726C(g_825A);
    } else {
        FUN_0F818();
        FUN_225C1();
    }
}

void far FUN_225AF(void)
{
    FUN_1E9D3();
    FUN_1FC82(1);
}

void far FUN_225C1(void)
{
    int x, y;
    FUN_1852C();
    x = FUN_187EA();
    y = FUN_187F5();
    FUN_1FCFF();
    FUN_18240(x, y);
    FUN_189D9(x, y);
    FUN_18D58(x, y);
    FUN_127AF();
    FUN_18C19();
    FUN_18B6E();
    FUN_18544();
}


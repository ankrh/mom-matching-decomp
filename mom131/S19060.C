/* FUN_1F4B7: draws every entry of a list (records of `stride` bytes) as controls under a title
   control, waits for a click on an enabled entry and returns its index (-1 if cancelled).
   FUN_21202(n, state): redraws control n of control_table by its type f_08 and the given state: picture and
   centred text (types 0-3), text with highlight (10), grid cell from the mouse position (12), or calls FUN_1C3FF/Set_Slider_From_Pointer.
   FUN_222C8(n, x, y): for an on-screen point, makes control n of control_table the highlighted one (highlighted_control), redrawing the old one unhighlighted and the new one highlighted, and redraws the pointer at (x, y) (the current point for type 4); with mouse_input clear, draws n highlighted once between Set_Draw_To_Shown_Page and Set_Draw_To_Back_Page.
   FUN_225C1: reads two coordinates and passes them through three routines, then calls cleanup routines.
   Reset_Controls: empties the control table and drops any pending click, skipping input once (Set_Input_Delay(1)).
   FUN_22575: calls Apply_Palette and FUN_225C1, with additional calls when redraw_on is set, using redraw_ticks.
   FUN_2253B: calls Apply_Palette and FUN_225C1, with additional calls when redraw_on is set.
   Call_Redraw_Routine: draws the current screen with the routine Set_Redraw_Routine set (redraw_routine), if redraw_on is set.
   Enable_Redraw_Routine: sets redraw_on to 1.
   Disable_Redraw_Routine: clears redraw_on.
   Start_Recording: starts recording the pointer and buttons into an emptied recorder buffer (recorder_mode 1).
   * Start_Playback: starts playing back the recording from its start (recorder_mode -1).
   * Stop_Recording_Or_Playback: stops recording or playing back (recorder_mode 0, Stop_Recorder).
   FUN_1A038: calls FUN_07B8F with a*4/16+1, stores the result in recorder_buffer_seg, sets recorder_ready to 1,
   g_8292 to b and recorder_max_entries to a.
   * Load_Recording: loads a recording from the named file into the recorder buffer and finds its end (Find_Recording_End).
   * Save_Recording: saves the whole recorder buffer to the named file.
   * FUN_1A15E: finds the first of the help_region_count records at cur_help_regions whose rectangle holds the point
   *            (Get_Pointer_X, Get_Pointer_Y), calls FUN_EB900 with its id and returns 0; else returns 1.
   FUN_1A2E4: handles control keys and text entry, returning the selected control or its value.
   Move_Pointer_To_Control: without a mouse, moves the keyboard pointer to the centre of control n, if that is on the screen.
   * Find_Control_At_Pointer: returns the first control whose rectangle holds the pointer's hot spot, or 0.
   Get_Hovered_Control: returns the control under the pointer as a screen shows it hovered: a set-value area (type 9)
   stores its value and gives its return value, a list entry that cannot be selected gives 0, and a grid
   (type 12) stores the cell under the pointer.
   Wait_For_Key: waits for a key and returns the game's code for it.
   FUN_1BF42: clears pressed_control, drains input, and when mouse_input is set waits for release and clears state.
   FUN_1BF7E: waits for input while handling special keys, restores the control count and returns -1.
   Move_To_Control_In_Direction: for a direction (L R U D, diagonals W X Y Z) moves the keyboard pointer to the nearest control
   that way (Find_Control_In_Direction; in a list, up and down step along it with Move_To_Adjacent_List_Entry) and returns it.
   FUN_1C3FF: runs the text-entry edit loop for field n of control_table (cursor keys, delete, backspace,
   typed chars up to f_20 chars and the field's width) until Enter, Esc or a click, then stores the text.
   FUN_1C841: adds a text-entry field (FUN_1D008) at x, y of width w and runs its edit loop on text
   (up to maxlen chars), copies the result back to text and returns -1 if Esc ended it, else 0.
   FUN_1CC21: redraws text-entry field n of control_table with text: its background (f_1A), the text, and
   the cursor at char text_entry_cursor (f_1E 0: lines of the f_22 pattern by cursor_blink_count; 1: blinking by cursor_blink_count % 3).
   FUN_1D008: appends a type 4 entry to control_table (rectangle x, y to x+w, y+Get_Font_Height(), its
   arguments, upper-cased key char) and returns its index.
   FUN_1D1D7: appends a type 11 entry with no key to control_table (rectangle x, y to x+w, y+Get_Font_Height(),
   its arguments) and returns its index.
   FUN_1D367: appends a type 10 entry to control_table (rectangle x, y-1 to x+w, y+Get_Font_Height()+1, its
   arguments, upper-cased key char) and returns its index.
   FUN_1D6C7: appends a type 5 picture entry to control_table (rectangle x, y sized by FUN_13DD3 and
   FUN_13DE7 of pic, f_0A and pic, upper-cased key char) and returns its index.
   FUN_1D80E: like FUN_1D6C7 but clips the rectangle to the clip box clip_left..clip_bottom, returning
   -10000 without adding an entry if the picture lies wholly outside it.
   FUN_1D9EF: fills entry control_count of control_table (without appending it) with a picture rectangle x, y
   to x+FUN_13DD3(pic)-1, y+FUN_13DE7(pic)-1, f_16, f_0C/f_0E from Get_Current_Font/Get_Font_Color_Set_0, f_0A,
   pic, f_1C from Get_Picture_Full_Frames_Flag(pic) and the upper-cased key char.
   FUN_1DB79: fills entry control_count of control_table with FUN_1D9EF, sets its type f_08 to 0, appends it
   and returns its index.
   FUN_1DBB8: like FUN_1DB79 but sets the type f_08 to 1 and f_1A to its fifth argument.
   FUN_1DC0C: like FUN_1DBB8 but sets the type f_08 to 2.
   FUN_1DC60: like FUN_1DBB8 but sets the type f_08 to 3 and also f_18 to its sixth argument.
   *key, uppercased if a lowercase letter) and returns its index.
   Add_Clipped_Click_Area: like Add_Click_Area but returns -10000 if the rectangle misses the clip box clip_left..clip_bottom
   and otherwise clips it to that box.
   Set_List_Color_Set_2: sets list_color_set_2 to its argument if it is 1 to 14, otherwise to 0.
   FUN_1EA13: runs a scrolling list of vis type 10 entries (records of stride bytes at list, flags
   enabling them) with up/down arrow buttons, scrolling by page or line until a pick or Esc; stores
   the selection at *sel and returns the picked row (or -1 after restoring *sel).
   Move_To_Adjacent_List_Entry: steps the keyboard selection in a list to the next (direction 1) or previous selectable entry,
   wrapping round or, for a scrolling list, setting list_scroll at an end; moves the pointer there, selects it and returns it.
   Get_Control_Count: returns control_count, the number of entries in the control table control_table.
   FUN_1FB6F: allocates the control table control_table, sets mouse_input by mode (0/2: 0 and pointer to
   158,100; 1: Set_Mouse_Regions(1, mouse_setup_region) then Init_Mouse's result as a flag), then resets the table.
   FUN_1FC38: counts down input_delay or handles a control using the selected input mode.
   Set_Input_Delay: makes FUN_1FC38 skip input for its next `delay` calls (input_delay) and drops any pending click.
   Get_Input_Delay: returns input_delay, the value Set_Input_Delay sets.
   FUN_1FCFF: redraws every entry of control_table by its type (the focused one via FUN_21202), clamping slider values, blinking the text-entry cursor, outlining entries when show_control_outlines is set and the cur_help_regions rectangles when show_help_outlines is set, then restores the clip window.
   Set_List_Title_Help: stores its argument in list_title_help_entry.
   Clear_List_Title_Help: resets list_title_help_entry to -1.
   Set_Slider_From_Pointer: sets slider control n's value from the pointer's place along it (horizontal if f_20 is 0,
   else vertical), scaled to its range f_1C..f_1E and kept within f_16..f_18, at far f_1A:f_22.
   f_1C..f_1E (to f_16 when below 0 percent), not below f_16, using inline asm for the far access.
   f_1C..f_1E (to f_18 when above 100 percent), not above f_18, using inline asm for the far access.
   key char) and returns its index.
   * Disable_Cancel: stops Esc and a right-click cancelling the controls (cancel_disabled).
   * Enable_Cancel: lets Esc and a right-click cancel the controls again.
   * Enable_Return_On_Press: makes FUN_1906C return a control as soon as it is pressed (return_on_press).
   * Disable_Return_On_Press: makes FUN_1906C wait again for a pressed control's release.
   * Set_Help_Regions: sets the help regions (cur_help_regions, help_region_count) a right-click shows help for.
   * Clear_Help_Regions: removes the help regions.
   Get_Control_Width: returns the width of control |n| of control_table, or 0 if there is no such control.
   Get_Control_Height: returns the height of control |n| of control_table, or 0 if there is no such control.
   * Get_Click_X: returns the pointer x of the last click on a control (click_x).
   Get_Click_Y: returns the pointer y of the last click on a control (click_y).
   Get_Click_Button: returns the mouse buttons of the last click on a control (click_button).
   Get_Pressed_Control: returns the control being pressed (pressed_control), 0 for none.
   Find_Control_In_Direction: from point (x, y) finds the nearest selectable control in direction (dir_x, dir_y),
   skipping from_control, and returns its index (from_control if none, 0 if no control is selectable).
   Shorten_Control: moves the bottom edge (y2) of control n of control_table up one pixel.
   Add_Key_String: appends a type 8 key string control to control_table (off screen at 500, picked by typing
   the keys of its string in turn) and returns its index.
   Set_Pressed_Text_Offset: sets the offset of a pressed button's text (pressed_text_x_offset, pressed_text_y_offset).
   Add_Click_Area: appends a type 7 click area to control_table (rectangle x1, y1 to x2, y2, help entry, and the key
   Add_Hotkey: appends a type 7 click area off screen (at 500), picked only by its key, and returns its index.
   Add_Set_Value_Area: appends a type 9 click area to control_table (rectangle x1, y1 to x2, y2) that stores a value in
   a variable and returns return_value when picked, and returns its index.
   Add_Grid_Control: adds a grid control of cols x rows cells at x, y (type 12), whose click stores the cell's
   column and row at *col and *row, and returns its index.
   Add_Slider_Control: adds a slider control for an int in the data segment (Add_Far_Slider_Control with segment 0).
   Clear_Controls: empties the control table (control_count = 1) and resets highlighted_control, pressed_control,
   text_field_active and text_field_control.
   Disable_List_Hover_Select: clears list_hover_selects for the next list.
   Clear_Controls_After: drops every control after control n (control_count = n + 1) and resets highlighted_control.
   Disable_List_Entry: makes list entry control n (type 10) unselectable (enabled = 0).
   Enable_List_Entry: makes list entry control n (type 10) selectable (enabled = 1).
   Set_Redraw_Routine: makes draw the redraw routine (redraw_routine), turns it on and sets redraw_ticks to ticks (2 unless it is 1 to 9).
   Save_Redraw_Routine: remembers the redraw routine in saved_redraw_routine.
   Restore_Redraw_Routine: brings back saved_redraw_routine as the redraw routine and turns it on.
   Lower_Slider_Value: the '-' key on slider control n: lowers the int at far f_1A:f_22 by 5 percent of the range
   Raise_Slider_Value: the '+' key on slider control n: raises the int at far f_1A:f_22 by 5 percent of the range
   Add_Far_Slider_Control: adds a slider control (type 6: rectangle x, y to x+w, y+h, value limits f_16/f_18, range
   f_1C/f_1E, help f_0A, f_20 0 if w > h else 1, value offset f_22 and segment f_1A (DS if 0), upper-cased */
#include "MOM.H"
struct Help_Region *cur_help_regions;
int click_button;
int click_y;
int click_x;
char text_field_buffer[30];
int input_delay;
int keyboard_pointer_y;
int keyboard_pointer_x;
int cursor_hotspot;
int saved_control_count;
int control_count;
long saved_redraw_routine;
long redraw_routine;
struct Control far *control_table;
int redraw_on = 0;
int last_hotkey_control = 0;
int mouse_input = 0;
int highlighted_control = -1;
int pressed_text_x_offset = 1;
int pressed_text_y_offset = -1;
int list_title_help_entry = -1;
int list_active = 0;
int redraw_ticks = 2;
struct Mouse_Region mouse_setup_region = {0, 0, 0, 0x13F, 199, 0};
int pressed_control = 0;
int list_hover_selects = 1;
int list_scrolls = 0;
int list_color_set_2 = 0;
int list_scroll = 0;
int cancel_disabled = 0;
int return_on_press = 0;
char not_in_use_text[12] = "NOT IN USE\000";
int text_entry_cursor = 0;
int cursor_blink_count = 0;
int cursor_shown = 0;
int text_field_active = 0;
int show_control_outlines = 0;
int show_help_outlines = 0;
int text_field_control = -1;
int recorder_mode = 0;
int g_8292 = 0;
int recorder_ready = 0;
int help_regions_on = 0;
int help_region_count = 0;
int key_string_control = 0;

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
    highlighted_control = -1;
    state = 0;
    pressed_control = 0;
    mx = Get_Pointer_X();
    my = Get_Pointer_Y();
    cursor_hotspot = Get_Cursor_Hotspot();
    if (Key_Waiting() != 0) {
        key = Read_Control_Key(&field);
        if (key == 0) {
            Mouse_Moves_And_Clicks();
            return 0;
        }
        if (key == (char)0x91) {
            FUN_10E66();
        }
        if (key == (char)0x92) {
            Hold_Cursor_Drawing();
            Restore_Under_Cursor();
            FUN_10E7B();
            Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
            Draw_Cursor_Shown_Page(Get_Pointer_X(), Get_Pointer_Y());
            Set_Pointer_Position(Get_Pointer_X(), Get_Pointer_Y());
            Resume_Cursor_Drawing();
        }
        if (key == 0x1B && cancel_disabled == 0) {
            return -1;
        }
        if (key == '`' && Is_Debug_Disabled() == 0) {
            if (show_control_outlines == 0) {
                show_control_outlines = 1;
            } else {
                show_control_outlines = 0;
            }
        }
        if (key == '~' && Is_Debug_Disabled() == 0) {
            if (show_help_outlines == 0) {
                show_help_outlines = 1;
            } else {
                show_help_outlines = 0;
            }
        }
        if (control_table[field].type == 8) {
            Mouse_Moves_And_Clicks();
            return field;
        }
        if (field != 0 && control_table[field].hotkey == key) {
            if (control_table[field].type == 6) {
                Mouse_Moves_And_Clicks();
                return 0;
            }
            if (field != 0) {
                mx = control_table[field].x1 + (control_table[field].x2 - control_table[field].x1) / 2;
                my = control_table[field].y1 + (control_table[field].y2 - control_table[field].y1) / 2;
                FUN_222C8(field, mx, my);
                Mouse_Moves_And_Clicks();
                switch (control_table[field].type) {
                case 2:
                    if (*(int *)control_table[field].f_1A == 0) {
                        *(int *)control_table[field].f_1A = 1;
                    } else {
                        FUN_2253B();
                        highlighted_control = -1;
                        return 0;
                    }
                    break;
                case 9:
                    highlighted_control = -1;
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
            highlighted_control = -1;
            return field;
        } else {
            if (key == 0x0C) {
                if (text_field_active != 0) {
                    i = text_field_control;
                    strcpy((char *)control_table[i].f_16, text_field_buffer);
                    if (return_on_press == 0) {
                        FUN_2253B();
                    }
                    highlighted_control = -1;
                    return i;
                }
                i = Find_Control_At_Pointer();
                if (i == 0) {
                    return 0;
                }
                if (i > 0) {
                    if (control_table[i].type == 11) {
                        if (text_field_active == 0) {
                            strcpy(text_field_buffer, (char *)control_table[i].f_16);
                            cursor_blink_count = 0;
                            cursor_shown = 0;
                            text_field_active = 1;
                            text_field_control = i;
                        } else if (text_field_control != i) {
                            strcpy(text_field_buffer, (char *)control_table[i].f_16);
                            cursor_blink_count = 0;
                            cursor_shown = 0;
                            text_field_control = i;
                        } else {
                            for (j = 0; text_field_buffer[j] != 0 && control_table[i].f_20 > j; j++) {
                            }
                            if (text_field_buffer[j - 1] == '_') {
                                j--;
                            }
                            text_field_buffer[j] = 0;
                            cursor_blink_count = 0;
                            text_field_control = -1;
                            strcpy((char *)control_table[i].f_16, text_field_buffer);
                        }
                    } else if (text_field_active != 0 && control_table[i].type != 11) {
                        for (j = 0; text_field_buffer[j] != 0 && control_table[text_field_control].f_20 > j; j++) {
                        }
                        if (text_field_buffer[j - 1] == '_') {
                            j--;
                        }
                        text_field_buffer[j] = 0;
                        strcpy((char *)control_table[text_field_control].f_16, text_field_buffer);
                        cursor_blink_count = 0;
                        text_field_active = 0;
                        text_field_control = -1;
                    }
                }
                if (i != 0) {
                    if (control_table[i].type != 6 && control_table[i].type != 11) {
                        FUN_222C8(i, mx, my);
                    }
                    Mouse_Moves_And_Clicks();
                    switch (control_table[i].type) {
                    case 2:
                        if (*(int *)control_table[i].f_1A == 0) {
                            *(int *)control_table[i].f_1A = 1;
                        } else {
                            highlighted_control = -1;
                            return 0;
                        }
                        break;
                    case 9:
                        highlighted_control = -1;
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
                    if (return_on_press == 0) {
                        FUN_2253B();
                    }
                    highlighted_control = -1;
                    return i;
                }
                if (list_active != 0) {
                    for (i = 1; i < control_count; i++) {
                        if (control_table[i].type == 10
                            && *(int *)control_table[i].f_1A == control_table[i].f_18
                            && control_table[i].enabled != 0) {
                            highlighted_control = -1;
                            return i;
                        }
                    }
                }
            }
            if (key == '+' || key == '-') {
                i = Find_Control_At_Pointer();
                if (i != 0 && control_table[i].type == 6) {
                    if (key == '+') {
                        Raise_Slider_Value(i);
                    }
                    if (key == '-') {
                        Lower_Slider_Value(i);
                    }
                    Mouse_Moves_And_Clicks();
                    highlighted_control = -1;
                    return i;
                }
            }
            if (text_field_active > 0) {
                if (key != 0x0B) {
                    flag = 0;
                    if ((key > '@' && key < ']') || (key > '-' && key < ';')
                        || key == ' ' || key == '-') {
                        flag = 1;
                    } else if (key > '`' && key < '{') {
                        flag = 1;
                    }
                    if (flag == 1) {
                        for (i = 0; text_field_buffer[i] != '_' && text_field_buffer[i] != 0
                             && control_table[text_field_control].f_20 - 1 > i; i++) {
                        }
                        if (control_table[text_field_control].f_20 - 1 > i) {
                            text_field_buffer[i] = key;
                            text_field_buffer[i + 1] = 0;
                        } else {
                            text_field_buffer[i] = 0;
                        }
                        cursor_shown = 0;
                        cursor_blink_count = 0;
                    }
                } else {
                    for (i = 0; text_field_buffer[i] != 0 && text_field_buffer[i] != '_'
                         && control_table[text_field_control].f_20 - 1 > i; i++) {
                    }
                    if (i > 0) {
                        text_field_buffer[i - 1] = 0;
                        cursor_blink_count = 0;
                    }
                }
            }
            highlighted_control = -1;
            Mouse_Moves_And_Clicks();
            return 0;
        }
    }
    Mouse_Moves_Only();
    if (Mouse_Buttons() == 0) {
        if (Take_Click() == 0) {
            Mouse_Moves_And_Clicks();
            return 0;
        } else {
            state = Get_Last_Click_Buttons();
            if (state == 2) {
                if (help_regions_on != 0 && FUN_1A15E() == 0) {
                    Take_Click();
                    Take_Click_Point();
                    return 0;
                }
                if (cancel_disabled == 0) {
                    Take_Click();
                    Take_Click_Point();
                    return -1;
                }
            }
            mx = Get_Last_Click_X();
            my = Get_Last_Click_Y();
            field = 0;
            unused = -1;
            key = 0;
            Set_Cursor_For_Point(mx, my);
            cursor_hotspot = Get_Cursor_Hotspot();
            for (i = 1; i < control_count; i = i + 1) {
                x1 = control_table[i].x1;
                y1 = control_table[i].y1;
                x2 = control_table[i].x2;
                y2 = control_table[i].y2;
                if (mx + cursor_hotspot >= x1 && mx + cursor_hotspot <= x2 &&
                    my + cursor_hotspot >= y1 && my + cursor_hotspot <= y2) {
                    field = i;
                    break;
                }
            }
            if (field != 0 && control_table[field].type != 11) {
                pressed_control = field;
                FUN_222C8(field, mx, my);
                FUN_2253B();
            }
            if (field != 0) {
                if (control_table[field].type == 11) {
                    if (text_field_active == 0) {
                        strcpy(text_field_buffer, (char *)control_table[field].f_16);
                        cursor_blink_count = 0;
                        cursor_shown = 0;
                        text_field_active = 1;
                        text_field_control = field;
                    } else if (text_field_control != field) {
                        strcpy(text_field_buffer, (char *)control_table[field].f_16);
                        cursor_blink_count = 0;
                        cursor_shown = 0;
                        text_field_control = field;
                    } else {
                        for (j = 0; text_field_buffer[j] != 0 && control_table[field].f_20 > j; j++) {
                        }
                        if (text_field_buffer[j - 1] == '_') {
                            j--;
                        }
                        text_field_buffer[j] = 0;
                        cursor_blink_count = 0;
                        text_field_control = -1;
                        strcpy((char *)control_table[field].f_16, text_field_buffer);
                    }
                } else if (text_field_active != 0) {
                    for (j = 0; text_field_buffer[j] != 0 && control_table[text_field_control].f_20 > j; j++) {
                    }
                    if (text_field_buffer[j - 1] == '_') {
                        j--;
                    }
                    text_field_buffer[j] = 0;
                    strcpy((char *)control_table[text_field_control].f_16, text_field_buffer);
                    text_field_active = 0;
                    text_field_control = -1;
                }
            }
            highlighted_control = -1;
            if (field != 0) {
                Take_Click_Point();
                click_x = mx;
                click_y = my;
                click_button = state;
            }
            if (field != 0) {
                switch (control_table[field].type) {
                case 2:
                    if (*(int *)control_table[field].f_1A == 0) {
                        *(int *)control_table[field].f_1A = 1;
                    } else {
                        Mouse_Moves_And_Clicks();
                        highlighted_control = -1;
                        return 0;
                    }
                    break;
                case 9:
                    if (state == 2) {
                        Mouse_Moves_And_Clicks();
                        highlighted_control = -1;
                        if (cancel_disabled != 0) {
                            return -control_table[field].f_16;
                        } else {
                            return -1;
                        }
                    } else {
                        Mouse_Moves_And_Clicks();
                        highlighted_control = -1;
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
            Mouse_Moves_And_Clicks();
            pressed_control = 0;
            if (state == 2) {
                return -field;
            } else {
                return field;
            }
        }
    } else {
        state = Mouse_Buttons();
        if (state == 2) {
            if (help_regions_on != 0 && FUN_1A15E() == 0) {
                Take_Click();
                Take_Click_Point();
                return 0;
            }
            if (cancel_disabled == 0) {
                while (Mouse_Buttons() == 2) {
                    FUN_2253B();
                }
                Take_Click();
                Take_Click_Point();
                return -1;
            }
        }
        while (Mouse_Buttons() != 0) {
            mx = Get_Pointer_X();
            my = Get_Pointer_Y();
            cursor_hotspot = Get_Cursor_Hotspot();
            field = 0;
            unused = -1;
            key = 0;
            field = Find_Control_At_Pointer();
            if (field == 0) {
                if (highlighted_control != -1) {
                    if (control_table[highlighted_control].type == 6) {
                        Call_Redraw_Routine();
                    }
                    if (control_table[highlighted_control].type != 3 && control_table[highlighted_control].type != 10
                        && control_table[highlighted_control].type != 11) {
                        Hold_Cursor_Drawing();
                        Restore_Under_Cursor();
                        FUN_21202(highlighted_control, 0);
                        Save_Under_Cursor(mx, my);
                        Draw_Cursor_Shown_Page(mx, my);
                        Set_Pointer_Position(mx, my);
                        Resume_Cursor_Drawing();
                    }
                    highlighted_control = -1;
                }
                Set_Click_Point(mx, my);
                break;
            }
            if (field != highlighted_control && control_table[field].type != 4 && control_table[field].type != 11
                && (highlighted_control == -1 || control_table[field].type != 12
                    || control_table[highlighted_control].type != 12)) {
                if (control_table[highlighted_control].type == 6) {
                    Call_Redraw_Routine();
                }
                FUN_222C8(field, mx, my);
            }
            if (control_table[field].type == 11) {
                if (text_field_active == 0) {
                    strcpy(text_field_buffer, (char *)control_table[field].f_16);
                    cursor_blink_count = 0;
                    cursor_shown = 0;
                    text_field_active = 1;
                    text_field_control = field;
                } else if (text_field_control != field) {
                    strcpy(text_field_buffer, (char *)control_table[field].f_16);
                    cursor_blink_count = 0;
                    cursor_shown = 0;
                    text_field_active = 1;
                    text_field_control = field;
                }
            } else if (text_field_active != 0) {
                for (j = 0; text_field_buffer[j] != 0 && control_table[text_field_control].f_20 > j; j++) {
                }
                if (text_field_buffer[j - 1] == '_') {
                    j--;
                }
                text_field_buffer[j] = 0;
                strcpy((char *)control_table[text_field_control].f_16, text_field_buffer);
                text_field_active = 0;
                text_field_control = -1;
            }
            pressed_control = field;
            if (return_on_press != 0) {
                break;
            }
            if (Mouse_Buttons() != 0) {
                FUN_22575();
            }
        }
        if (control_table[pressed_control].type == 6) {
            Call_Redraw_Routine();
        }
    }
    pressed_control = 0;
    if (field != 0) {
        Take_Click();
        Take_Click_Point();
        click_x = mx;
        click_y = my;
        click_button = state;
        switch (control_table[field].type) {
        case 2:
            if (*(int *)control_table[field].f_1A == 0) {
                *(int *)control_table[field].f_1A = 1;
            } else {
                Mouse_Moves_And_Clicks();
                highlighted_control = -1;
                return 0;
            }
            break;
        case 9:
            if (state == 2) {
                Mouse_Moves_And_Clicks();
                highlighted_control = -1;
                if (cancel_disabled != 0) {
                    return -control_table[field].f_16;
                } else {
                    return -1;
                }
            } else {
                Mouse_Moves_And_Clicks();
                highlighted_control = -1;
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
    Mouse_Moves_And_Clicks();
    highlighted_control = -1;
    switch (state) {
    case 0:
        return 0;
    case 1:
        return field;
    case 2:
        return -field;
    }
}

/* Starts recording the pointer and mouse buttons into an emptied recorder buffer, if FUN_1A038 set one up. */
void far Start_Recording(void)
{
    if (recorder_ready != 0) {
        Clear_Recorder_Buffer();
        Start_Recorder();
        recorder_mode = 1;
    }
}
/* Starts playing back the recording from its start, if FUN_1A038 set up a recorder buffer. */
void far Start_Playback(void)
{
    if (recorder_ready != 0) {
        Rewind_Playback();
        Start_Recorder();
        recorder_mode = -1;
    }
}
/* Stops recording or playing back. */
void far Stop_Recording_Or_Playback(void)
{
    recorder_mode = 0;
    Stop_Recorder();
}
void far FUN_1A038(int a, int b)
{
    recorder_buffer_seg = FUN_07B8F(a * 4 / 16 + 1);
    recorder_ready = 1;
    g_8292 = b;
    recorder_max_entries = a;
}
/* Loads a recording from file_name into the recorder buffer (4 bytes an entry), finds its end, and
   leaves the recorder idle. */
void far Load_Recording(char *file_name)
{
    int file;
    int end_offset;  /* unused; the original stores it all the same */

    if (recorder_ready != 0) {
        file = DOS_Open_File(file_name, "rb");
        DOS_Read_File(0, recorder_buffer_seg, recorder_max_entries << 2, 1, file);
        DOS_Close_File(file);
        end_offset = Find_Recording_End();
        recorder_mode = 0;
    }
}
/* Saves the whole recorder buffer (4 bytes an entry) to file_name and leaves the recorder idle. */
void far Save_Recording(char *file_name)
{
    int file;

    if (recorder_ready != 0) {
        file = DOS_Open_File(file_name, "wb");
        DOS_Write_File(0, recorder_buffer_seg, recorder_max_entries << 2, 1, file);
        DOS_Close_File(file);
        recorder_mode = 0;
    }
}
/* Esc and a right-click no longer cancel the controls (FUN_1906C does not return -1 for them). */
void far Disable_Cancel(void)
{
    cancel_disabled = 1;
}
/* Esc and a right-click cancel the controls again. */
void far Enable_Cancel(void)
{
    cancel_disabled = 0;
}
/* FUN_1906C returns a control as soon as it is pressed, without waiting for its release. */
void far Enable_Return_On_Press(void)
{
    return_on_press = 1;
}
/* FUN_1906C waits again for a pressed control's release. */
void far Disable_Return_On_Press(void)
{
    return_on_press = 0;
}
/* Makes a right-click inside one of the count regions show that region's help (FUN_1A15E). */
void far Set_Help_Regions(struct Help_Region *regions, int count)
{
    cur_help_regions = regions;
    help_regions_on = 1;
    help_region_count = count;
}
/* Removes the help regions Set_Help_Regions set. */
void far Clear_Help_Regions(void)
{
    help_regions_on = 0;
    help_region_count = 0;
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
    x = Get_Pointer_X();
    y = Get_Pointer_Y();
    if (help_region_count == 0) {
        return 1;
    }
    for (i = 0; i < help_region_count; i++) {
        j = i * 5;
        if (((int *)cur_help_regions)[j] != -1 && ((int *)cur_help_regions)[j + 1] <= x
            && ((int *)cur_help_regions)[j + 3] >= x && ((int *)cur_help_regions)[j + 2] <= y
            && ((int *)cur_help_regions)[j + 4] >= y) {
            FUN_EB900(((int *)cur_help_regions)[j]);
            i = help_region_count;
            return 0;
        }
    }
    return 1;
}
/* Width in pixels of control |control| (as FUN_1906C returns it, negated for a right-click); 0 if there is no such control. */
int far Get_Control_Width(int control)
{
    int width;

    if (control < 0) control = -control;
    if (control >= control_count) return 0;
    width = control_table[control].x2 - control_table[control].x1 + 1;
    return width;
}
/* Height in pixels of control |control|; 0 if there is no such control. */
int far Get_Control_Height(int control)
{
    int height;

    if (control < 0) control = -control;
    if (control >= control_count) return 0;
    height = control_table[control].y2 - control_table[control].y1 + 1;
    return height;
}
/* The pointer position and mouse buttons of the last click on a control. */
int far Get_Click_X(void)
{
    return click_x;
}
int far Get_Click_Y(void)
{
    return click_y;
}
int far Get_Click_Button(void)
{
    return click_button;
}
/* The control being pressed, 0 for none. */
int far Get_Pressed_Control(void)
{
    return pressed_control;
}
int far FUN_1A2E4(void)
{
    int i, j;
    int oldfield, x, y, field, flag;
    char key;

    x = keyboard_pointer_x;
    y = keyboard_pointer_y;
    Restore_Under_Cursor();
    Save_Under_Cursor(keyboard_pointer_x, keyboard_pointer_y);
    Draw_Cursor_Shown_Page(keyboard_pointer_x, keyboard_pointer_y);
    Get_Cursor_Shape(x, y);
    cursor_hotspot = Get_Cursor_Hotspot();
    oldfield = 0;
    oldfield = Find_Control_At_Pointer();
    field = 0;
    key = 0;
    if (Key_Waiting()) {
        key = Read_Control_Key(&field);
        if (key == (char)0x91) FUN_10E66();
        if (key == (char)0x92) {
            Restore_Under_Cursor();
            FUN_10E7B();
            Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
            Draw_Cursor_Shown_Page(Get_Pointer_X(), Get_Pointer_Y());
            Set_Pointer_Position(Get_Pointer_X(), Get_Pointer_Y());
        }
        if (key == 0x1b) return -1;
        if (control_table[field].hotkey == key) {
            if (key == 0) return 0;
            if (field != 0) {
                x = keyboard_pointer_x; y = keyboard_pointer_y;
                keyboard_pointer_x = control_table[field].x1 + (control_table[field].x2 - control_table[field].x1) / 2;
                keyboard_pointer_y = control_table[field].y1 + (control_table[field].y2 - control_table[field].y1) / 2;
                if (keyboard_pointer_x < 0 || keyboard_pointer_x > 319) keyboard_pointer_x = x;
                if (keyboard_pointer_y < 0 || keyboard_pointer_y > 199) keyboard_pointer_y = y;
                FUN_222C8(field, keyboard_pointer_x, keyboard_pointer_y);
                switch (control_table[field].type) {
                case 2:
                    if (*(int *)control_table[field].f_1A == 0) *(int *)control_table[field].f_1A = 1;
                    else { highlighted_control = -1; return 0; }
                    break;
                case 9: return control_table[field].f_16;
                case 1:
                    if (*(int *)control_table[field].f_1A == 0) *(int *)control_table[field].f_1A = 1;
                    else *(int *)control_table[field].f_1A = 0;
                    break;
                default: break;
                }
            }
            highlighted_control = -1;
            return field;
        } else {
            if (key == 0x0c) {
                x = keyboard_pointer_x; y = keyboard_pointer_y;
                i = Find_Control_At_Pointer();
                if (i > 0) {
                    if (control_table[i].type == 11) {
                        if (text_field_active == 0) {
                            strcpy(text_field_buffer, (char *)control_table[i].f_16);
                            cursor_blink_count = 0; cursor_shown = 0; text_field_active = 1; text_field_control = i;
                        } else if (text_field_control != i) {
                            strcpy(text_field_buffer, (char *)control_table[i].f_16);
                            cursor_blink_count = 0; cursor_shown = 0; text_field_control = i;
                        }
                    } else if (text_field_active != 0 && control_table[i].type != 11) {
                        for (j = 0; text_field_buffer[j] != 0 && control_table[j].f_20 > j; j++) {}
                        if (text_field_buffer[j - 1] == '_') j--;
                        text_field_buffer[j] = 0;
                        strcpy((char *)control_table[text_field_control].f_16, text_field_buffer);
                        cursor_blink_count = 0; text_field_active = 0; text_field_control = -1;
                    }
                }
                if (i != 0) {
                    if (control_table[i].type != 6 && control_table[i].type != 11) FUN_222C8(i, keyboard_pointer_x, keyboard_pointer_y);
                    switch (control_table[i].type) {
                    case 2:
                        if (*(int *)control_table[i].f_1A == 0) *(int *)control_table[i].f_1A = 1;
                        else { highlighted_control = -1; return 0; }
                        break;
                    case 9: return control_table[i].f_16;
                    case 1:
                        if (*(int *)control_table[field].f_1A == 0) *(int *)control_table[i].f_1A = 1;
                        else *(int *)control_table[i].f_1A = 0;
                        break;
                    default: break;
                    }
                    if (return_on_press == 0) FUN_2253B();
                    return i;
                }
                if (list_active != 0) {
                    for (i = 1; i < control_count; i++) {
                        if (control_table[i].type == 10 && *(int *)control_table[i].f_1A == control_table[i].f_18 && control_table[i].enabled != 0) {
                            highlighted_control = -1; return i;
                        }
                    }
                }
            }
            if (key == '+' || key == '-') {
                i = Find_Control_At_Pointer();
                if (i != 0) {
                    if (control_table[i].type == 6) {
                        if (key == '+') Raise_Slider_Value(i);
                        if (key == '-') Lower_Slider_Value(i);
                        return i;
                    }
                    return 0;
                }
            }
            if (text_field_active > 0) {
                if (key != 0x0b) {
                    flag = 0;
                    if ((key > '@' && key < ']') || (key > '-' && key < ';') || key == ' ' || key == '-') flag = 1;
                    else if (key > '`' && key < '{') flag = 1;
                    if (flag == 1) {
                        for (i = 0; text_field_buffer[i] != '_' && text_field_buffer[i] != 0 && control_table[text_field_control].f_20 - 1 > i; i++) {}
                        if (control_table[text_field_control].f_20 - 1 > i) { text_field_buffer[i] = key; text_field_buffer[i + 1] = 0; }
                        else text_field_buffer[i] = 0;
                        cursor_shown = 0; cursor_blink_count = 0;
                    }
                } else {
                    for (i = 0; text_field_buffer[i] != 0 && text_field_buffer[i] != '_' && control_table[text_field_control].f_20 - 1 > i; i++) {}
                    if (i > 0) { text_field_buffer[i - 1] = 0; cursor_blink_count = 0; }
                }
            }
        }
    }
    keyboard_pointer_x = Get_Pointer_X();
    keyboard_pointer_y = Get_Pointer_Y();
    return 0;
}

/* Reads a key and finds the control it picks: the next with that hotkey after the one it last picked
   (moving the keyboard pointer to it), the next key of a key string typed with Alt (whose keys are the Alt+letter
   codes less 0x5F), or, for a direction key, the control Move_To_Control_In_Direction moves to. Stores the control (0 for
   none) at *control and returns the key, upper-cased if it picked a control by its hotkey. */
int far Read_Control_Key(int *control)
{
    char keys[30];
    int moved_to;
    int j;
    int restart_key_strings;
    char key;
    char typed_key;
    int i;

    key = Read_Game_Key();
    if (last_hotkey_control >= control_count) {
        last_hotkey_control = 0;
    }
    i = last_hotkey_control + 1;
    typed_key = key;
    if (key > 'a' - 1 && key < 'z' + 1) {  /* not >= 'a' && <= 'z': those compile otherwise */
        key -= 'a' - 'A';
    }
    /* A key string partly typed waits for its next key; otherwise search on from the control the last
       hotkey picked, then from the start. Alt+A..Z (A0h..B9h) less 0x5F is 'A'..'Z'. */
    if (key_string_control != 0) {
        i = key_string_control;
        key -= 0x5F;
        if (control_table[i].hotkey == key) {
            key += 0x5F;
        } else {
            key += 0x5F;
            i = control_count;
        }
    } else {
        i = control_count;
    }
    if (i == control_count) {
        key_string_control = 0;
        for (i = last_hotkey_control + 1;
             (control_table[i].hotkey != key || control_table[i].type == 8) && i != control_count; ) {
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
        if (i == control_count) {
            for (i = 1;
                 (control_table[i].hotkey != key || control_table[i].type == 8) && i != control_count; ) {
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
    last_hotkey_control = i;
    restart_key_strings = 1;
    if (i < control_count) {
        *control = i;
        if (control_table[i].x1 < 320 && control_table[i].y1 < 200) {
            Hold_Cursor_Drawing();
            keyboard_pointer_x = control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2;
            keyboard_pointer_y = control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2;
            if (keyboard_pointer_x < 320 && keyboard_pointer_y < 200) {
                Set_Cursor_For_Point(keyboard_pointer_x, keyboard_pointer_y);
                cursor_hotspot = Get_Cursor_Hotspot();
                keyboard_pointer_x = keyboard_pointer_x - cursor_hotspot;
                keyboard_pointer_y = keyboard_pointer_y - cursor_hotspot;
                Set_Pointer_Position(keyboard_pointer_x, keyboard_pointer_y);
                Restore_Under_Cursor();
                Save_Under_Cursor(keyboard_pointer_x, keyboard_pointer_y);
                Draw_Cursor_Shown_Page(keyboard_pointer_x, keyboard_pointer_y);
            }
            Resume_Cursor_Drawing();
        }
        if (control_table[i].type == 8) {
            /* A key string: picked once its last key is typed; until then it waits for its next key. */
            strcpy(keys, (char *)control_table[i].f_16);
            control_table[i].f_18++;
            if (control_table[i].f_18 >= control_table[i].f_1A) {
                control_table[i].f_18 = 0;
                control_table[i].hotkey = keys[0];
                key_string_control = 0;
            } else {
                control_table[i].hotkey = keys[control_table[i].f_18];
                key_string_control = i;
                *control = 0;
                key = 0;
            }
            restart_key_strings = 0;
        }
    } else {
        /* The arrow keys and keypad 7, 9, 1 and 3 move the pointer to a control that way. */
        moved_to = *control;
        switch (key) {
        case 1: moved_to = Move_To_Control_In_Direction('L'); break;
        case 2: moved_to = Move_To_Control_In_Direction('R'); break;
        case 3: moved_to = Move_To_Control_In_Direction('U'); break;
        case 4: moved_to = Move_To_Control_In_Direction('D'); break;
        case 0x1A: moved_to = Move_To_Control_In_Direction('W'); break;
        case 0x19: moved_to = Move_To_Control_In_Direction('X'); break;
        case 0x1C: moved_to = Move_To_Control_In_Direction('Y'); break;
        case 0x1D: moved_to = Move_To_Control_In_Direction('Z'); break;
        default: break;
        }
        *control = moved_to;
    }
    if (restart_key_strings) {
        for (j = 0; j < control_count; j++) {
            if (control_table[j].type == 8) {
                strcpy(keys, (char *)control_table[j].f_16);
                control_table[j].f_18 = 0;
                control_table[j].hotkey = keys[0];
            }
        }
    }
    if (control_table[*control].hotkey != key) {
        key = typed_key;
    }
    return key;
}

/* For a direction key: the selectable control (no key, no grid) nearest (x, y) along (dir_x, dir_y) or else within a
   cone, other than from_control; from_control if none lies that way, 0 if no control is selectable. */
int far Find_Control_In_Direction(int dir_x, int dir_y, int from_control, int x, int y)
{
    int i;
    int dx;
    int dy;
    int nearest;
    int num_selectable;
    int selectable;
    long ratio;
    long best;
    long dist;

    dx = 500;
    dy = 500;
    ratio = 500;
    best = 200000L;
    nearest = from_control;
    for (i = 1, num_selectable = 0; i < control_count; i++) {
        if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
            if (control_table[i].type != 10) {
                num_selectable++;
            } else if (control_table[i].enabled != 0) {
                num_selectable++;
            }
        }
    }
    if (num_selectable == 0) {
        return 0;
    }
    if (dir_y != 0 && dir_x == 0) {
        for (i = 1; i < control_count; i++) {
            if (i == from_control) {
                if (control_count - 1 == i) break;
                else i = i + 1;
            }
            selectable = 0;
            if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                if (control_table[i].type == 10) {
                    if (control_table[i].enabled != 0) selectable = 1;
                } else {
                    selectable = 1;
                }
            }
            if (selectable == 0) continue;
            dy = (dir_y < 0)
                ? y - control_table[i].y1 - (control_table[i].y2 - control_table[i].y1) / 2
                : (control_table[i].y2 - control_table[i].y1) / 2 + control_table[i].y1 - y;
            dx = (control_table[i].x2 - control_table[i].x1) / 2 + control_table[i].x1 - x;
            if (control_table[i].x1 <= x && control_table[i].x2 >= x && (dx < -6 || dx > 6)) dx = 6;
            if (dx > -6 && dx < 6 && dy > 0 && dy < best) {
                best = dy;
                nearest = i;
            }
        }
        if (nearest == from_control) {
            for (i = 1; i < control_count; i++) {
                if (i == from_control) {
                    if (control_count - 1 == i) break;
                    else i = i + 1;
                }
                selectable = 0;
                if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                    if (control_table[i].type == 10) {
                        if (control_table[i].enabled != 0) selectable = 1;
                    } else {
                        selectable = 1;
                    }
                }
                if (selectable == 0) continue;
                dy = (dir_y < 0)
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
                        nearest = i;
                    }
                }
            }
        }
    }
    if (dir_x != 0 && dir_y == 0) {
        for (i = 1; i < control_count; i++) {
            if (i == from_control) {
                if (control_count - 1 == i) break;
                else i = i + 1;
            }
            selectable = 0;
            if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                if (control_table[i].type == 10) {
                    if (control_table[i].enabled != 0) selectable = 1;
                } else {
                    selectable = 1;
                }
            }
            if (selectable == 0) continue;
            dx = (dir_x < 0)
                ? x - control_table[i].x1 - (control_table[i].x2 - control_table[i].x1) / 2
                : control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 - x;
            dy = (control_table[i].y2 - control_table[i].y1) / 2 + control_table[i].y1 - y;
            if (control_table[i].y1 <= y && control_table[i].y2 >= y && (dy < -6 || dy > 6)) dy = 6;
            if (dy > -6 && dy < 6 && dx > 0 && dx < best) {
                best = dx;
                nearest = i;
            }
        }
        if (nearest == from_control) {
            for (i = 1; i < control_count; i++) {
                if (i == from_control) {
                    if (control_count - 1 == i) break;
                    else i = i + 1;
                }
                selectable = 0;
                if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                    if (control_table[i].type == 10) {
                        if (control_table[i].enabled != 0) selectable = 1;
                    } else {
                        selectable = 1;
                    }
                }
                if (selectable == 0) continue;
                dx = (dir_x < 0)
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
                        nearest = i;
                    }
                }
            }
        }
    }
    if (dir_x != 0 && dir_y < 0) {
        for (i = 1; i < control_count; i++) {
            if (i == from_control) {
                if (control_count - 1 == i) break;
                else i = i + 1;
            }
            selectable = 0;
            if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                if (control_table[i].type == 10) {
                    if (control_table[i].enabled != 0) selectable = 1;
                } else {
                    selectable = 1;
                }
            }
            if (selectable == 0) continue;
            dx = (dir_x > 0)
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
                    nearest = i;
                }
            }
        }
    }
    if (dir_x != 0 && dir_y > 0) {
        for (i = 1; i < control_count; i++) {
            if (i == from_control) {
                if (control_count - 1 == i) break;
                else i = i + 1;
            }
            selectable = 0;
            if (control_table[i].type < 12 && control_table[i].hotkey == 0) {
                if (control_table[i].type == 10) {
                    if (control_table[i].enabled != 0) selectable = 1;
                } else {
                    selectable = 1;
                }
            }
            if (selectable == 0) continue;
            dx = (dir_x > 0)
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
                    nearest = i;
                }
            }
        }
    }
    return nearest;
}
/* Without a mouse, moves the keyboard pointer to the centre of the control, if that is on the screen. */
void far Move_Pointer_To_Control(int control)
{
    int x;
    int y;

    if (mouse_input == 0) {
        x = control_table[control].x1 + (control_table[control].x2 - control_table[control].x1) / 2;
        y = control_table[control].y1 + (control_table[control].y2 - control_table[control].y1) / 2;
        if (y >= 0 && y < 200 && x >= 0 && x < 320) {
            keyboard_pointer_x = x;
            keyboard_pointer_y = y;
            Set_Cursor_For_Point(keyboard_pointer_x, keyboard_pointer_y);
            cursor_hotspot = Get_Cursor_Hotspot();
            keyboard_pointer_x = keyboard_pointer_x - cursor_hotspot;
            keyboard_pointer_y = keyboard_pointer_y - cursor_hotspot;
            Set_Pointer_Position(keyboard_pointer_x, keyboard_pointer_y);
            Restore_Under_Cursor();
            Save_Under_Cursor(keyboard_pointer_x, keyboard_pointer_y);
            Draw_Cursor_Shown_Page(keyboard_pointer_x, keyboard_pointer_y);
        }
    }
}
/* Returns the first control whose rectangle holds the pointer's hot spot (setting the cursor shape
   for the point and cursor_hotspot), 0 for none. */
int far Find_Control_At_Pointer(void)
{
    int i;
    int x;
    int y;
    int found;
    int x1;
    int y1;
    int x2;
    int y2;

    x = Get_Pointer_X();
    y = Get_Pointer_Y();
    found = 0;
    Set_Cursor_For_Point(x, y);
    cursor_hotspot = Get_Cursor_Hotspot();
    for (i = 1; i < control_count; i = i + 1) {  /* not i++: that compiles otherwise */
        x1 = control_table[i].x1;
        y1 = control_table[i].y1;
        x2 = control_table[i].x2;
        y2 = control_table[i].y2;
        if (x + cursor_hotspot >= x1 && x + cursor_hotspot <= x2 &&
            y + cursor_hotspot >= y1 && y + cursor_hotspot <= y2) {
            found = i;
            break;
        }
    }
    return found;
}
/* Returns the control under the pointer, as a screen's redraw shows it hovered: a set-value area
   stores its value and gives its return value, a list entry that cannot be selected gives 0, and a
   grid stores the cell under the pointer (unless a grid is highlighted). */
int far Get_Hovered_Control(void)
{
    int x;
    int y;
    int control;

    x = Get_Pointer_X();
    y = Get_Pointer_Y();
    control = 0;
    Set_Cursor_For_Point(x, y);
    cursor_hotspot = Get_Cursor_Hotspot();
    control = Find_Control_At_Pointer();
    if (control_table[control].type == 9) {
        *(int *)control_table[control].f_1A = control_table[control].f_18;
        return control_table[control].f_16;
    } else {
        if (control_table[control].type == 10 && control_table[control].enabled == 0) {
            return 0;
        }
        if (control_table[control].type == 12
            && (highlighted_control == -1 || control_table[highlighted_control].type != 12)) {
            *control_table[control].f_1C = (Get_Pointer_X() - control_table[control].x1) / control_table[control].f_18;
            *control_table[control].f_1E = (Get_Pointer_Y() - control_table[control].y1) / control_table[control].f_1A;
        }
        return control;
    }
}
/* Waits for a key and returns the game's code for it (Read_Game_Key). */
int far Wait_For_Key(void)
{
    while (!Key_Waiting()) {
    }
    return Read_Game_Key();
}
void far FUN_1BF42(void)
{
    pressed_control = 0;
    while (Key_Waiting()) {
        Read_Game_Key();
    }
    if (mouse_input != 0) {
        while (Mouse_Buttons()) {
            FUN_22575();
        }
        Take_Click();
        Take_Click_Point();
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
    saved_control_count = control_count;
    control_count = 1;
    while (!done) {
        if (mouse_input != 0) {
            Mouse_Moves_Only();
            if (Mouse_Buttons() || Take_Click()) {
                release = 1;
                done = 1;
            }
            if (Key_Waiting()) {
                key = Read_Game_Key();
                switch (key) {
                case (char)0x91:
                    FUN_10E66();
                    break;
                case (char)0x92:
                    Hold_Cursor_Drawing();
                    Restore_Under_Cursor();
                    FUN_10E7B();
                    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
                    Draw_Cursor_Shown_Page(Get_Pointer_X(), Get_Pointer_Y());
                    Set_Pointer_Position(Get_Pointer_X(), Get_Pointer_Y());
                    Resume_Cursor_Drawing();
                    break;
                default:
                    Take_Click();
                    done = 1;
                }
            }
        } else {
            if (Key_Waiting()) {
                key = Read_Game_Key();
                switch (key) {
                case (char)0x91:
                    FUN_10E66();
                    break;
                case (char)0x92:
                    Hold_Cursor_Drawing();
                    Restore_Under_Cursor();
                    FUN_10E7B();
                    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
                    Draw_Cursor_Shown_Page(Get_Pointer_X(), Get_Pointer_Y());
                    Set_Pointer_Position(Get_Pointer_X(), Get_Pointer_Y());
                    Resume_Cursor_Drawing();
                    break;
                default:
                    done = 1;
                }
            }
        }
        Mouse_Moves_And_Clicks();
        FUN_22575();
    }
    if (release) {
        Mouse_Moves_Only();
        while (Mouse_Buttons()) {
            FUN_22575();
        }
    }
    control_count = saved_control_count;
    Mouse_Moves_And_Clicks();
    Take_Click();
    Take_Click_Point();
    return -1;
}

/* For a direction (L, R, U, D, or W X Y Z for up-left, up-right, down-left, down-right) moves the
   keyboard pointer to the nearest control that way from the one under it (up and down in a list step
   along its entries, Move_To_Adjacent_List_Entry) and returns that control, else the one under the pointer. */
int far Move_To_Control_In_Direction(char direction)
{
    int x;
    int y;
    int under_pointer;
    int dir_x;
    int dir_y;
    register int control;
    register int i;

    switch (direction) {
    case 'L':
        dir_x = -1;
        dir_y = 0;
        break;
    case 'R':
        dir_x = 1;
        dir_y = 0;
        break;
    case 'U':
        dir_x = 0;
        dir_y = -1;
        break;
    case 'D':
        dir_x = 0;
        dir_y = 1;
        break;
    case 'W':
        dir_x = -1;
        dir_y = -1;
        break;
    case 'X':
        dir_x = 1;
        dir_y = -1;
        break;
    case 'Y':
        dir_x = -1;
        dir_y = 1;
        break;
    case 'Z':
        dir_x = 1;
        dir_y = 1;
        break;
    default:
        dir_x = 0;
        dir_y = 0;
        break;
    }
    if (list_active != 0 && dir_y != 0) {
        control = 0;
        control = Move_To_Adjacent_List_Entry(dir_y);
        return control;
    }
    if (mouse_input != 0) {
        x = Get_Pointer_X();
        y = Get_Pointer_Y();
    } else {
        x = keyboard_pointer_x;
        y = keyboard_pointer_y;
    }
    under_pointer = 0;
    for (i = control_count - 1; i > 0; i--) {
        if (control_table[i].type < 12) {
            if (control_table[i].y1 <= y + cursor_hotspot && control_table[i].y2 >= y + cursor_hotspot &&
                control_table[i].x1 <= x + cursor_hotspot && control_table[i].x2 >= x + cursor_hotspot) {
                if (control_table[i].type != 10) {
                    under_pointer = i;
                } else if (control_table[i].enabled != 0) {
                    under_pointer = i;
                }
            }
        }
    }
    control = under_pointer;
    if (dir_x != 0 || dir_y != 0) {
        control = Find_Control_In_Direction(dir_x, dir_y, under_pointer, x, y);
        if (control != under_pointer && control != 0) {
            keyboard_pointer_x = control_table[control].x1 + (control_table[control].x2 - control_table[control].x1) / 2;
            keyboard_pointer_y = control_table[control].y1 + (control_table[control].y2 - control_table[control].y1) / 2;
            Hold_Cursor_Drawing();
            if (keyboard_pointer_x > 0 && keyboard_pointer_x < 320 && keyboard_pointer_y > 0 && keyboard_pointer_y < 200) {
                Set_Cursor_For_Point(keyboard_pointer_x, keyboard_pointer_y);
                cursor_hotspot = Get_Cursor_Hotspot();
                keyboard_pointer_x = keyboard_pointer_x - cursor_hotspot;
                keyboard_pointer_y = keyboard_pointer_y - cursor_hotspot;
                Restore_Under_Cursor();
                Save_Under_Cursor(keyboard_pointer_x, keyboard_pointer_y);
                Draw_Cursor_Shown_Page(keyboard_pointer_x, keyboard_pointer_y);
                Set_Pointer_Position(keyboard_pointer_x, keyboard_pointer_y);
            } else {
                control = under_pointer;
                keyboard_pointer_x = x;
                keyboard_pointer_y = y;
            }
            Resume_Cursor_Drawing();
        }
    }
    return control;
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
    if (mouse_input != 0) {
        while (Mouse_Buttons() != 0) Call_Redraw_Routine();
    }
    text_entry_cursor = 0;
    cursor_blink_count = 0;
    maxlen = control_table[n].f_20;
    width = control_table[n].x2 - control_table[n].x1;
    edited = 0;
    Hold_Cursor_Drawing();
    len = 0;
    key = 0;
    Set_Font(control_table[n].font, control_table[n].color_set, control_table[n].color_set_2);
    strcpy(buf, (char *)control_table[n].f_16);
    while (buf[len] != 0) len++;
    while (Get_String_Width(buf) > width && len > 0) {
        len -= len;
        buf[len] = 0;
    }
    text_entry_cursor = len;
    if (text_entry_cursor >= maxlen) text_entry_cursor = maxlen;
    strcpy((char *)control_table[n].f_16, buf);
    h = Get_Font_Height();
    FUN_1CC21(n, buf);
    done = 0;
    while (key != 12 && done == 0) {
        while (Key_Waiting() == 0 && done == 0) {
            if (recorder_mode == -1) tries--;
            if (tries == 0) break;
            if (mouse_input != 0 && (Mouse_Buttons() != 0 || Take_Click() != 0)) {
                done = 1;
                break;
            }
            cursor_blink_count++;
            if (cursor_blink_count > h * 2 - 1) cursor_blink_count = 0;
            FUN_1CC21(n, buf);
        }
        if (tries == 0) break;
        if (done != 0) break;
        key = Read_Game_Key();
        switch (key) {
        case 11:
            if (edited == 0) {
                buf[0] = 0;
                len = 0;
                text_entry_cursor = 0;
                cursor_blink_count = 0;
                edited = 1;
            } else if (len > 0) {
                if (text_entry_cursor >= len) {
                    len = len - 1;
                    buf[len] = 0;
                    text_entry_cursor--;
                    cursor_blink_count = 0;
                } else if (text_entry_cursor > 0) {
                    for (j = text_entry_cursor; j < len; j++) buf[j - 1] = buf[j];
                    len--;
                    text_entry_cursor--;
                    cursor_blink_count = 0;
                    buf[len] = 0;
                }
            }
            break;
        case 10:
            if (len > 0 && text_entry_cursor < len) {
                for (j = text_entry_cursor; j < len; j++) buf[j] = buf[j + 1];
                len--;
                cursor_blink_count = 0;
                buf[len] = 0;
            }
            break;
        case 1:
            edited = 1;
            if (text_entry_cursor > 0) {
                text_entry_cursor--;
                cursor_blink_count = 0;
            }
            break;
        case 2:
            if (text_entry_cursor < maxlen && text_entry_cursor < len) {
                text_entry_cursor++;
                cursor_blink_count = 0;
                if (text_entry_cursor >= len) {
                    buf[len] = ' ';
                    buf[len + 1] = 0;
                    if (text_entry_cursor >= maxlen || Get_String_Width(buf) > width) text_entry_cursor--;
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
                if (len < maxlen && Get_String_Width(buf) <= width) {
                    buf[len] = 0;
                    if (text_entry_cursor < len) {
                        for (j = len; j > text_entry_cursor; j--) buf[j] = buf[j - 1];
                        len++;
                        buf[text_entry_cursor] = key;
                        text_entry_cursor++;
                    } else {
                        buf[len] = key;
                        len = len + 1;
                        buf[len] = ' ';
                        buf[len + 1] = 0;
                        if (len < maxlen && Get_String_Width(buf) <= width) text_entry_cursor++;
                    }
                    buf[len] = 0;
                    cursor_blink_count = 0;
                } else {
                    buf[len] = 0;
                }
            }
            break;
        }
        FUN_1CC21(n, buf);
    }
    strcpy((char *)control_table[n].f_16, buf);
    if (done != 0 && mouse_input != 0) {
        while (Mouse_Buttons() != 0) ;
    }
    Restore_Under_Cursor();
    Resume_Cursor_Drawing();
    highlighted_control = -1;
    text_entry_cursor = 0;
    cursor_blink_count = 0;
}

/* The '-' key on slider control n: lowers its value by 5 percent of the slider's range, not below
   its minimum (f_16). */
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
    Clear_Controls();
    if (mouse_input != 0) {
        while (Mouse_Buttons() != 0) ;
        Take_Click();
        Take_Click_Point();
    }
    Set_Input_Delay(1);
    n = FUN_1D008(x, y, w, text, maxlen, a6, a7, a8, colors, "", a10);
    highlighted_control = n;
    text_entry_cursor = 0;
    cursor_blink_count = 0;
    cursor_shown = 0;
    edited = 0;
    len = 0;
    key = 0;
    h = Get_Font_Height();
    strcpy(buf, text);
    while (buf[len] != 0) len++;
    while (Get_String_Width(buf) > w && len > 0) {
        len -= len;
        buf[len] = 0;
    }
    text_entry_cursor = len;
    if (text_entry_cursor >= maxlen) text_entry_cursor = maxlen;
    FUN_1CC21(n, buf);
    done = 0;
    while (key != 12 && done == 0) {
        while (Key_Waiting() == 0 && done == 0) {
            if (recorder_mode == -1) tries--;
            if (tries == 0) break;
            if (mouse_input != 0 && (Mouse_Buttons() != 0 || Take_Click() != 0)) {
                done = 1;
                break;
            }
            cursor_blink_count++;
            if (cursor_blink_count > h * 2 - 1) cursor_blink_count = 0;
            FUN_1CC21(n, buf);
        }
        if (tries == 0) break;
        if (done != 0) break;
        key = Read_Game_Key();
        switch (key) {
        case 11:
            if (edited == 0) {
                buf[0] = 0;
                len = 0;
                text_entry_cursor = 0;
                cursor_blink_count = 0;
                edited = 1;
            } else if (len > 0) {
                if (text_entry_cursor >= len) {
                    len = len - 1;
                    buf[len] = 0;
                    text_entry_cursor--;
                    cursor_blink_count = 0;
                } else if (text_entry_cursor > 0) {
                    for (j = text_entry_cursor; j < len; j++) buf[j - 1] = buf[j];
                    len--;
                    text_entry_cursor--;
                    cursor_blink_count = 0;
                    buf[len] = 0;
                }
            }
            break;
        case 10:
            if (len > 0 && text_entry_cursor < len) {
                for (j = text_entry_cursor; j < len; j++) buf[j] = buf[j + 1];
                len--;
                cursor_blink_count = 0;
                buf[len] = 0;
            }
            break;
        case 1:
            edited = 1;
            if (text_entry_cursor > 0) {
                text_entry_cursor--;
                cursor_blink_count = 0;
            }
            break;
        case 2:
            if (text_entry_cursor < maxlen && text_entry_cursor < len) {
                text_entry_cursor++;
                cursor_blink_count = 0;
                if (text_entry_cursor == len) {
                    buf[len] = ' ';
                    buf[len + 1] = 0;
                    if (Get_String_Width(buf) > w) text_entry_cursor--;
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
                if (len < maxlen && Get_String_Width(buf) <= w) {
                    buf[len] = 0;
                    if (text_entry_cursor < len) {
                        for (j = len; j > text_entry_cursor; j--) buf[j] = buf[j - 1];
                        len++;
                        buf[text_entry_cursor] = key;
                        text_entry_cursor++;
                    } else {
                        buf[len] = key;
                        len = len + 1;
                        buf[len] = ' ';
                        buf[len + 1] = 0;
                        if (len < maxlen && Get_String_Width(buf) <= w) text_entry_cursor++;
                    }
                    buf[len] = 0;
                    cursor_blink_count = 0;
                } else {
                    buf[len] = 0;
                }
            }
            break;
        }
        FUN_1CC21(n, buf);
    }
    strcpy(text, buf);
    if (done != 0 && mouse_input != 0) {
        while (Mouse_Buttons() != 0) ;
    }
    highlighted_control = -1;
    Clear_Controls();
    Take_Click();
    Take_Click_Point();
    text_entry_cursor = 0;
    cursor_blink_count = 0;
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

    Mark_Time();
    Set_Draw_To_Back_Page();
    Near_Copy(cur, control_table[n].f_22, Get_Font_Height());
    strcpy(buf, text);
    Call_Redraw_Routine();
    w = control_table[n].x2 - control_table[n].x1;
    i = n;
    Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
    h = Get_Font_Height() - 1;
    if (control_table[i].f_1A != 0) {
        VGA_Fill_Rectangle(control_table[i].x1 - 1, control_table[i].y1, control_table[i].x2, control_table[i].y2,
                  control_table[i].f_1A);
    }
    ch[1] = 0;
    switch ((int)control_table[i].f_1E) {
    case 0:
        ch[0] = buf[text_entry_cursor];
        buf[text_entry_cursor] = 0;
        x = control_table[i].x1 + Get_String_Width(buf);
        buf[text_entry_cursor] = ch[0];
        if (ch[0] == 0) ch[0] = ' ';
        cw = Get_String_Width(ch);
        if (cursor_blink_count > 0 && cursor_blink_count <= h) {
            j = cursor_blink_count;
            y = control_table[i].y1 + h;
            for (k = 0; j > 0; k++, j--) {
                VGA_Draw_Line(x, y - j + 1, x + cw + 1, y - j + 1, cur[k]);
            }
        } else if (cursor_blink_count != 0) {
            j = h - (cursor_blink_count - h);
            for (k = 0; j > 0; k++, j--) {
                VGA_Draw_Line(x, control_table[i].y1 + j - 1, x + cw + 1, control_table[i].y1 + j - 1,
                          cur[h - k - 1]);
            }
        }
        break;
    case 1:
        ch[0] = buf[text_entry_cursor];
        buf[text_entry_cursor] = 0;
        x = control_table[i].x1 + Get_String_Width(buf);
        buf[text_entry_cursor] = ch[0];
        if (ch[0] == 0) ch[0] = ' ';
        cw = Get_String_Width(ch);
        j = cursor_blink_count % 3;
        if (j == 0 && cursor_shown == 0) {
            cursor_shown = 1;
        } else if (j == 0 && cursor_shown == 1) {
            cursor_shown = 0;
        }
        y = control_table[i].y1 + h;
        if (cursor_shown != 0) {
            VGA_Draw_Line(x, y + 1, x + cw + 1, y + 1, cur[0]);
        }
        break;
    default:
        break;
    }
    Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
    Toggle_Color_Block_1();
    Draw_String(control_table[n].x1, control_table[n].y1, buf);
    Apply_Palette();
    FUN_225C1();
    Wait_Ticks_After_Mark(redraw_ticks);
}

/* Stops the next list (FUN_1F4B7, FUN_1EA13) selecting the entry under the pointer as it moves; the
   list sets list_hover_selects back when it returns. */
int far FUN_1D008(int x, int y, int w, char *a4, int a5, int a6, int a7, int a8, char *a9,
                  char *key, int a11)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].font = Get_Current_Font();
    control_table[control_count].color_set = Get_Font_Color_Set_0();
    control_table[control_count].color_set_2 = Get_Font_Color_Set_1();
    control_table[control_count].x2 = x + w;
    control_table[control_count].y2 = y + Get_Font_Height();
    control_table[control_count].f_20 = a5;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_table[control_count].help_entry = a11;
    control_table[control_count].f_16 = (int)a4;
    control_table[control_count].f_1A = a6;
    control_table[control_count].f_1C = (int *)a7;
    control_table[control_count].f_1E = (int *)a8;
    control_table[control_count].f_22 = a9;
    control_table[control_count].type = 4;
    control_count = control_count + 1;
    return control_count - 1;
}
int far FUN_1D1D7(int x, int y, int w, int a4, int a5, int a6, int a7, int a8, char *a9)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].font = Get_Current_Font();
    control_table[control_count].color_set = Get_Font_Color_Set_0();
    control_table[control_count].color_set_2 = Get_Font_Color_Set_1();
    control_table[control_count].x2 = x + w;
    control_table[control_count].y2 = y + Get_Font_Height();
    control_table[control_count].f_20 = a5;
    control_table[control_count].hotkey = 0;
    control_table[control_count].help_entry = a8;
    control_table[control_count].f_16 = a4;
    control_table[control_count].f_18 = a7;
    control_table[control_count].f_1A = a6;
    control_table[control_count].f_22 = a9;
    control_table[control_count].type = 11;
    control_count = control_count + 1;
    return control_count - 1;
}
/* Moves the bottom edge of control `control` up one pixel. */
void far Shorten_Control(int control)
{
    control_table[control].y2 = control_table[control].y2 - 1;
}
int far FUN_1D367(int x, int y, int w, int a4, int a5, int a6, int a7, int a8, int *a9,
                  int *a10, int a11, char *a12, char *key, int a14)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y - 1;
    control_table[control_count].font = Get_Current_Font();
    control_table[control_count].color_set = Get_Font_Color_Set_0();
    control_table[control_count].color_set_2 = Get_Font_Color_Set_1();
    control_table[control_count].x2 = x + w;
    control_table[control_count].y2 = y + Get_Font_Height() + 1;
    control_table[control_count].f_18 = a7;
    control_table[control_count].hotkey = *key;
    control_table[control_count].enabled = a5;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_table[control_count].help_entry = a14;
    control_table[control_count].f_16 = a4;
    control_table[control_count].f_1A = a6;
    control_table[control_count].highlight_mode = a8;
    control_table[control_count].f_1C = a9;
    control_table[control_count].f_1E = a10;
    control_table[control_count].f_20 = a11;
    control_table[control_count].f_22 = a12;
    control_table[control_count].type = 10;
    control_count = control_count + 1;
    return control_count - 1;
}
/* Adds a key string control: off screen, picked by typing the keys of `keys` (such as "RVL") in turn;
   it starts at the first key (f_18), and f_1A holds the string's length. Returns its index. */
int far Add_Key_String(char *keys)
{
    char buf[30];
    int len;

    strcpy(buf, keys);
    for (len = 0; buf[len] != 0 && len < 30; len++) {
    }
    control_table[control_count].x1 = 500;
    control_table[control_count].y1 = 500;
    control_table[control_count].x2 = 500;
    control_table[control_count].y2 = 500;
    control_table[control_count].type = 8;
    control_table[control_count].help_entry = -1;
    control_table[control_count].f_16 = (int)keys;
    control_table[control_count].f_18 = 0;
    control_table[control_count].f_1A = len;
    control_table[control_count].hotkey = buf[0];
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}
int far FUN_1D6C7(int x, int y, int pic, char *key, int a5)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].x2 = control_table[control_count].x1 + FUN_13DD3(pic);
    control_table[control_count].y2 = control_table[control_count].y1 + FUN_13DE7(pic);
    control_table[control_count].help_entry = a5;
    control_table[control_count].f_20 = pic;
    control_table[control_count].type = 5;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}
int far FUN_1D80E(int x, int y, int pic, char *key, int a5)
{
    int x2;
    int y2;

    x2 = x + FUN_13DD3(pic);
    y2 = y + FUN_13DE7(pic);
    if (x2 < clip_left || x > clip_right) {
        return -10000;
    }
    if (y2 < clip_top || y > clip_bottom) {
        return -10000;
    }
    if (x >= clip_left) {
        control_table[control_count].x1 = x;
    } else {
        control_table[control_count].x1 = clip_left;
    }
    if (x2 <= clip_right) {
        control_table[control_count].x2 = x2;
    } else {
        control_table[control_count].x2 = clip_right;
    }
    if (y >= clip_top) {
        control_table[control_count].y1 = y;
    } else {
        control_table[control_count].y1 = clip_top;
    }
    if (y2 <= clip_bottom) {
        control_table[control_count].y2 = y2;
    } else {
        control_table[control_count].y2 = clip_bottom;
    }
    control_table[control_count].help_entry = a5;
    control_table[control_count].f_20 = pic;
    control_table[control_count].type = 5;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}
/* Sets how far a pressed button's text is drawn from its centre. */
void far Set_Pressed_Text_Offset(int x_offset, int y_offset)
{
    pressed_text_x_offset = x_offset;
    pressed_text_y_offset = y_offset;
}
void far FUN_1D9EF(int x, int y, int a3, int pic, char *key, int a6)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].f_16 = a3;
    control_table[control_count].x2 = control_table[control_count].x1 + FUN_13DD3(pic) - 1;
    control_table[control_count].y2 = control_table[control_count].y1 + FUN_13DE7(pic) - 1;
    control_table[control_count].font = Get_Current_Font();
    control_table[control_count].color_set = Get_Font_Color_Set_0();
    control_table[control_count].help_entry = a6;
    control_table[control_count].f_20 = pic;
    control_table[control_count].f_1C = (int *)Get_Picture_Full_Frames_Flag(pic);
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
}
int far FUN_1DB79(int x, int y, char *a3, int pic, char *key, int a6)
{
    FUN_1D9EF(x, y, (int)a3, pic, key, a6);
    control_table[control_count].type = 0;
    control_count = control_count + 1;
    return control_count - 1;
}
int far FUN_1DBB8(int x, int y, char *a3, int pic, int a5, char *key, int a6)
{
    FUN_1D9EF(x, y, (int)a3, pic, key, a6);
    control_table[control_count].type = 1;
    control_table[control_count].f_1A = a5;
    control_count = control_count + 1;
    return control_count - 1;
}
int far FUN_1DC0C(int x, int y, char *a3, int pic, int a5, char *key, int a6)
{
    FUN_1D9EF(x, y, (int)a3, pic, key, a6);
    control_table[control_count].type = 2;
    control_table[control_count].f_1A = a5;
    control_count = control_count + 1;
    return control_count - 1;
}
int far FUN_1DC60(int x, int y, char *a3, int pic, int a5, int a6, char *key, int a8)
{
    FUN_1D9EF(x, y, (int)a3, pic, key, a8);
    control_table[control_count].type = 3;
    control_table[control_count].f_1A = a5;
    control_table[control_count].f_18 = a6;
    control_count = control_count + 1;
    return control_count - 1;
}
/* Adds a grid control of cols x rows cells, each cell_width x cell_height, at x, y; a click stores the
   cell's column and row at *col and *row. Returns the control's index. */
/* Adds a click area control over the rectangle (x1, y1)-(x2, y2), also picked by the key *key,
   with HELP.LBX record help_entry (-1 for none). Returns its index. */
int far Add_Click_Area(int x1, int y1, int x2, int y2, char *key, int help_entry)
{
    control_table[control_count].x1 = x1;
    control_table[control_count].y1 = y1;
    control_table[control_count].x2 = x2;
    control_table[control_count].y2 = y2;
    control_table[control_count].type = 7;
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}
/* Add_Click_Area with the rectangle clipped to the clip window; -10000, and no control, if it lies wholly outside. */
int far Add_Clipped_Click_Area(int x1, int y1, int x2, int y2, char *key, int help_entry)
{
    if (x2 < clip_left || x1 > clip_right) {
        return -10000;
    }
    if (y2 < clip_top || y1 > clip_bottom) {
        return -10000;
    }
    if (x1 >= clip_left) {
        control_table[control_count].x1 = x1;
    } else {
        control_table[control_count].x1 = clip_left;
    }
    if (x2 <= clip_right) {
        control_table[control_count].x2 = x2;
    } else {
        control_table[control_count].x2 = clip_right;
    }
    if (y1 >= clip_top) {
        control_table[control_count].y1 = y1;
    } else {
        control_table[control_count].y1 = clip_top;
    }
    if (y2 <= clip_bottom) {
        control_table[control_count].y2 = y2;
    } else {
        control_table[control_count].y2 = clip_bottom;
    }
    control_table[control_count].type = 7;
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}
/* Adds a click area off screen, so that only the key *key picks it. Returns its index. */
int far Add_Hotkey(char *key)
{
    control_table[control_count].x1 = 500;
    control_table[control_count].y1 = 500;
    control_table[control_count].x2 = 500;
    control_table[control_count].y2 = 500;
    control_table[control_count].type = 7;
    control_table[control_count].help_entry = -1;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}
/* Adds a click area over (x1, y1)-(x2, y2) that, when picked, stores value in the int at address
   `variable` and makes FUN_1906C return return_value. Returns its index. */
int far Add_Set_Value_Area(int return_value, int variable, int value, int x1, int y1, int x2, int y2, char *key,
                  int help_entry)
{
    control_table[control_count].x1 = x1;
    control_table[control_count].y1 = y1;
    control_table[control_count].x2 = x2;
    control_table[control_count].y2 = y2;
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].type = 9;
    control_table[control_count].f_18 = value;
    control_table[control_count].f_16 = return_value;
    control_table[control_count].f_1A = variable;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}
int far Add_Grid_Control(int x, int y, int cell_width, int cell_height, int cols, int rows, int *col, int *row,
                  int help_entry)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].x2 = x + cell_width * cols - 1;
    control_table[control_count].y2 = y + cell_height * rows - 1;
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].type = 12;
    control_table[control_count].f_18 = cell_width;
    control_table[control_count].f_1A = cell_height;
    control_table[control_count].hotkey = 0;
    control_table[control_count].f_1C = col;
    control_table[control_count].f_1E = row;
    /* Upper-cases the (zero) hotkey as the routines adding other controls do; kept for the bytes. */
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}
/* Adds a slider control for the int *value in the data segment (Add_Far_Slider_Control with segment 0). Declared
   void, yet Add_Far_Slider_Control's control index stays in AX, and FUN_M32FED reads it through t_1E2E5. */
void far Add_Slider_Control(int x, int y, int range_min, int range_max, int min_value, int max_value, int w,
                   int h, int *value, char *key, int help_entry)
{
    Add_Far_Slider_Control(x, y, range_min, range_max, min_value, max_value, w, h, value, 0, key, help_entry);
}
/* Adds a slider control w x h at x, y for the int at value_seg:value (DS if 0): the slider's ends stand
   for range_min..range_max, the value is kept within min_value..max_value. Returns the control's index. */
int far Add_Far_Slider_Control(int x, int y, int range_min, int range_max, int min_value, int max_value, int w, int h,
                  int *value, int value_seg, char *key, int help_entry)
{
    if (value_seg == 0) {
        /* Assembly: the DS copy (ASSEMBLY.md). */
        asm mov ax, ds
        asm mov value_seg, ax
    }
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].x2 = control_table[control_count].x1 + w;
    control_table[control_count].y2 = control_table[control_count].y1 + h;
    control_table[control_count].f_16 = min_value;
    control_table[control_count].f_18 = max_value;
    control_table[control_count].f_1C = (int *)range_min;
    control_table[control_count].f_1E = (int *)range_max;
    control_table[control_count].help_entry = help_entry;
    if (w > h) {
        control_table[control_count].f_20 = 0;
    } else {
        control_table[control_count].f_20 = 1;
    }
    control_table[control_count].type = 6;
    control_table[control_count].f_1A = value_seg;
    control_table[control_count].f_22 = (char *)value;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 96 && control_table[control_count].hotkey < 123) {
        control_table[control_count].hotkey = control_table[control_count].hotkey - 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}
/* Sets the slider control's value from the pointer: its place along the slider (left to right, or bottom
   to top) scaled to the slider's range f_1C..f_1E, kept within f_16..f_18, stored at far f_1A:f_22. */
void far Set_Slider_From_Pointer(int control)
{
    int length;
    int value;
    int value_seg;
    int value_offset;
    long scaled;
    int pointer;

    if (control_table[control].f_20 == 0) {
        length = control_table[control].x2 - control_table[control].x1;
        pointer = Get_Pointer_X() + cursor_hotspot;
        scaled = (long)(pointer - control_table[control].x1)
            * (long)((int)control_table[control].f_1E - (int)control_table[control].f_1C) / (long)length;
        if (control_table[control].x2 <= pointer) {
            value = (int)control_table[control].f_1E;
        } else if (control_table[control].x1 >= pointer) {
            value = (int)control_table[control].f_1C;
        } else {
            value = (int)control_table[control].f_1C + (int)scaled;
        }
    } else {
        length = control_table[control].y2 - control_table[control].y1;
        pointer = Get_Pointer_Y() + cursor_hotspot;
        scaled = (long)(control_table[control].y2 - pointer)
            * (long)((int)control_table[control].f_1E - (int)control_table[control].f_1C) / (long)length;
        if (control_table[control].y2 <= pointer) {
            value = (int)control_table[control].f_1C;
        } else if (control_table[control].y1 >= pointer) {
            value = (int)control_table[control].f_1E;
        } else {
            value = (int)scaled;  /* the original leaves out f_1C here, unlike the horizontal case */
        }
    }
    if (control_table[control].f_16 > value) {
        value = control_table[control].f_16;
    }
    if (control_table[control].f_18 < value) {
        value = control_table[control].f_18;
    }
    value_seg = control_table[control].f_1A;
    value_offset = (int)control_table[control].f_22;
    /* Assembly: a far access that saves ES (ASSEMBLY.md). */
    asm push es
    asm mov ax, value
    asm mov cx, value_seg
    asm mov bx, value_offset
    asm mov es, cx
    asm mov es:[bx], ax
    asm pop es
}
/* The '+' key on slider control n: raises its value by 5 percent of the slider's range, not above
   its maximum (f_18). */
void far Raise_Slider_Value(int n)
{
    int percent;
    int range;
    int value;
    int value_seg;
    int value_off;
    long step;

    value_seg = control_table[n].f_1A;
    value_off = (int)control_table[n].f_22;
    /* Assembly: far accesses that save ES, this read and the write below (ASSEMBLY.md). */
    asm push es
    asm mov cx, value_seg
    asm mov bx, value_off
    asm mov es, cx
    asm mov ax, word ptr es:[bx]
    asm mov value, ax
    asm pop es
    range = (int)control_table[n].f_1E - (int)control_table[n].f_1C;
    percent = (int)((value - (int)control_table[n].f_1C) * 100L / range);
    percent += 5;
    if (percent > 100) {
        value = control_table[n].f_18;
    } else {
        step = percent * (long)range / 100;
        value = (int)control_table[n].f_1C + (int)step;
    }
    if (control_table[n].f_18 < value) {
        value = control_table[n].f_18;
    }
    asm push es
    asm mov ax, value
    asm mov cx, value_seg
    asm mov bx, value_off
    asm mov es, cx
    asm mov word ptr es:[bx], ax
    asm pop es
}

void far Lower_Slider_Value(int n)
{
    int percent;
    int range;
    int value;
    int value_seg;
    int value_off;
    long step;

    value_seg = control_table[n].f_1A;
    value_off = (int)control_table[n].f_22;
    /* Assembly: far accesses that save ES, this read and the write below (ASSEMBLY.md). */
    asm push es
    asm mov cx, value_seg
    asm mov bx, value_off
    asm mov es, cx
    asm mov ax, word ptr es:[bx]
    asm mov value, ax
    asm pop es
    range = (int)control_table[n].f_1E - (int)control_table[n].f_1C;
    percent = (int)((value - (int)control_table[n].f_1C) * 100L / range);
    percent -= 5;
    if (percent < 0) {
        value = control_table[n].f_16;
    } else {
        step = percent * (long)range / 100;
        value = (int)control_table[n].f_1C + (int)step;
    }
    if (control_table[n].f_16 > value) {
        value = control_table[n].f_16;
    }
    asm push es
    asm mov ax, value
    asm mov cx, value_seg
    asm mov bx, value_off
    asm mov es, cx
    asm mov word ptr es:[bx], ax
    asm pop es
}
/* Empties the control table, keeping only entry 0, and forgets the highlighted and pressed controls
   and the active text field. */
void far Clear_Controls(void)
{
    control_count = 1;
    highlighted_control = -1;
    pressed_control = 0;
    text_field_active = 0;
    text_field_control = -1;
}
/* Sets list_color_set_2, the third argument the list entries' text is drawn with (Set_Font), to
   color_set if it is 1 to 14, else to 0. */
void far Set_List_Color_Set_2(int color_set)
{
    if (color_set > 0 && color_set < 15) {
        list_color_set_2 = color_set;
    } else {
        list_color_set_2 = 0;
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

    list_active = 1;
    list_scrolls = 1;
    list_scroll = 0;
    c1 = Get_Font_Color_Set_2();
    c2 = Get_Font_Color_Set_1();
    Set_Input_Delay(1);
    Clear_Controls();
    right = x + w;
    fh = Get_Font_Height();
    lineh = fh + FUN_0D866();
    done = 0;
    i = 0;
    cnt = 0;
    p = list;
    yy = y + lineh;
    r = 0;
    j = 0;
    while (done == 0) {
        Near_Copy(buf, p, 2);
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
    Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), c1);
    dummy = 0;
    ctl = FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", list_title_help_entry);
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
        Mark_Time();
        r = FUN_1FC38();
        if (r < 0 || (r > 0 && r < up)) done = 1;
        if ((r > 0 && r < up && control_table[r].enabled == 0) || r == ctl) done = 0;
        if (r == up) {
            Clear_Controls();
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), c2);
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
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), c1);
            dummy = 0;
            FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", list_title_help_entry);
            if (top == 0) upf = 1;
            else upf = 0;
            if (i >= cnt) downf = 1;
            else downf = 0;
            up = FUN_1DC0C(ux, uy, "", upic, (int)&upf, "\005", -1);
            down = FUN_1DC0C(dx, dy, "", dpic, (int)&downf, "\006", -1);
        } else if (r == down) {
            Clear_Controls();
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), c2);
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
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), c1);
            dummy = 0;
            FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", list_title_help_entry);
            if (top == 0) upf = 1;
            else upf = 0;
            if (i >= cnt) downf = 1;
            else downf = 0;
            up = FUN_1DC0C(ux, uy, "", upic, (int)&upf, "\005", -1);
            down = FUN_1DC0C(dx, dy, "", dpic, (int)&downf, "\006", -1);
        }
        if (list_hover_selects != 0) {
            hit = Get_Hovered_Control();
            if (hit > 0) *sel = control_table[hit].f_18;
        }
        if (list_scroll == 1) {
            Clear_Controls();
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), c2);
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
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), c1);
            dummy = 0;
            FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", list_title_help_entry);
            if (top == 0) upf = 1;
            else upf = 0;
            if (i >= cnt) downf = 1;
            else downf = 0;
            up = FUN_1DC0C(ux, uy, "", upic, (int)&upf, "\005", -1);
            down = FUN_1DC0C(dx, dy, "", dpic, (int)&downf, "\006", -1);
        }
        if (list_scroll == -1) {
            Clear_Controls();
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), c2);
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
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), c1);
            dummy = 0;
            FUN_1D367(x, y, w, a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", list_title_help_entry);
            if (top == 0) upf = 1;
            else upf = 0;
            if (i >= cnt) downf = 1;
            else downf = 0;
            up = FUN_1DC0C(ux, uy, "", upic, (int)&upf, "\005", -1);
            down = FUN_1DC0C(dx, dy, "", dpic, (int)&downf, "\006", -1);
        }
        list_scroll = 0;
        Call_Redraw_Routine();
        Apply_Palette();
        FUN_225C1();
        if (flag == 0) {
            Copy_Shown_Page_To_Back_Page();
            flag = 1;
        }
        Wait_Ticks_After_Mark(redraw_ticks);
    }
    Clear_Controls();
    list_active = 0;
    list_hover_selects = 1;
    list_scrolls = 0;
    Take_Click();
    Take_Click_Point();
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

    list_active = 1;
    Set_Input_Delay(1);
    Clear_Controls();
    right = x + w;
    fh = Get_Font_Height();
    lineh = fh + FUN_0D866();
    done = 0;
    i = 0;
    cnt = 0;
    p = list;
    yy = y;
    r = -1;
    while (done == 0) {
        Near_Copy(buf, p, 2);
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
    Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), Get_Font_Color_Set_2());
    dummy = 0;
    ctl = FUN_1D367(x, y, w, (int)a0C, 0, (int)&dummy, 1, 0, 0, 0, 0, 0, "", list_title_help_entry);
    if (*sel < 0 || *sel >= cnt || *sel < r) {
        if (r >= 0 && r < cnt) *sel = control_table[r + 1].f_18;
        else *sel = -1;
    }
    done = 0;
    flag = 0;
    r = 0;
    while (done == 0) {
        Mark_Time();
        r = FUN_1FC38();
        if (r != 0) done = 1;
        if ((r > 0 && flags[r - 1] == 0 && flags != 0) || r == ctl) done = 0;
        if (done != 0) break;
        Call_Redraw_Routine();
        if (list_hover_selects != 0) {
            hit = Get_Hovered_Control();
            if (hit > 0) *sel = control_table[hit].f_18;
        }
        Apply_Palette();
        FUN_225C1();
        if (flag == 0) {
            Copy_Shown_Page_To_Back_Page();
            flag = 1;
        }
        Wait_Ticks_After_Mark(redraw_ticks);
    }
    Clear_Controls();
    list_active = 0;
    list_hover_selects = 1;
    Take_Click();
    Take_Click_Point();
    if (r < 0) return -1;
    return r - 1;
}

void far Disable_List_Hover_Select(void)
{
    list_hover_selects = 0;
}
/* Steps the keyboard selection in a list to the next (direction 1) or previous selectable list entry from
   the one under the pointer (or from the list's selection), wrapping round, or, for a scrolling list
   (list_scrolls), asking it to scroll at an end (list_scroll 1 or -1); moves the pointer to the entry,
   selects it and returns it (0 for none). */
int far Move_To_Adjacent_List_Entry(int direction)
{
    int i;
    int from_control;
    int j;

    from_control = Get_Hovered_Control();
    i = from_control;
    if (from_control != 0) {
        if (direction == 1) {
            /* (i++, ...) rather than ++i: ++i compiles otherwise. */
            while ((i++, control_count - 1) > i && control_table[i].type == 10) {
                if (control_table[i].enabled != 0) break;
            }
            if (i >= control_count - 1 || control_table[i].type != 10) {
                if (list_scrolls == 0) {
                    for (i = 1; control_table[i].enabled == 0 && i < control_count - 1; i++) ;
                    if (i >= control_count - 1) i = from_control;
                } else {
                    i = from_control;
                    list_scroll = 1;
                }
            }
        } else if (list_scrolls != 0 && i == 1) {
            list_scroll = -1;
            i = 1;
        } else {
            if (i > 1) {
                i--;
            } else {
                i = control_count - 2;
            }
            for (; control_table[i].type != 10 && i > 0; i--) ;
            for (; i > 0; i--) {
                if (control_table[i].enabled != 0) break;
            }
            if (i <= 0) {
                if (list_scrolls != 0) {
                    list_scroll = -1;
                    i = 1;
                } else {
                    i = control_count - 2;
                    for (; control_table[i].type != 10 && i > 0; i--) ;
                    for (; control_table[i].enabled == 0 && i > 0; i--) ;
                    if (i == 0) i = from_control;
                }
            }
        }
    } else if (*(int *)control_table[1].f_1A >= 0) {
        /* Not over the list: start from the entry of its selection (entries follow control 0). */
        from_control = *(int *)control_table[1].f_1A + 1;
        if (from_control < 0 || from_control > control_count - 1) from_control = 0;
        i = from_control;
        if (direction == 1) {
            while ((i++, control_count - 1) > i && control_table[i].type == 10) {
                if (control_table[i].enabled != 0) break;
            }
            if ((i >= control_count || control_table[i].type != 10) && list_scrolls != 0) {
                list_scroll = 1;
            } else if (i >= control_count - 1) {
                for (i = 1; control_table[i].enabled == 0 && i < control_count - 1; i++) ;
                if (i >= control_count - 1) i = from_control;
            }
        } else if (i == 1 && list_scrolls != 0) {
            list_scroll = -1;
        } else {
            if (i > 1) {
                i--;
            } else {
                i = control_count - 2;
            }
            for (; i > 0; i--) {
                if (control_table[i].enabled != 0) break;
            }
            if (i == 0) {
                i = control_count - 2;
                for (; control_table[i].enabled == 0 && i > 0; i--) ;
                if (i == 0) i = from_control;
            }
        }
    } else {
        /* No selection yet: the first selectable entry. */
        for (j = 1; j < control_count; j++) {
            if (control_table[j].enabled != 0) {
                i = j;
                break;
            }
        }
        if (j >= control_count) i = 0;
    }
    if (i < 0 || i > control_count - 1) i = 0;
    if (i > 0) {
        keyboard_pointer_x = control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2;
        keyboard_pointer_y = control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2;
        if (Get_Pointer_X() != keyboard_pointer_x || Get_Pointer_Y() != keyboard_pointer_y) {
            Hold_Cursor_Drawing();
            Set_Cursor_For_Point(keyboard_pointer_x, keyboard_pointer_y);
            cursor_hotspot = Get_Cursor_Hotspot();
            keyboard_pointer_x = keyboard_pointer_x - cursor_hotspot;
            keyboard_pointer_y = keyboard_pointer_y - cursor_hotspot;
            Restore_Under_Cursor();
            Save_Under_Cursor(keyboard_pointer_x, keyboard_pointer_y);
            Draw_Cursor_Shown_Page(keyboard_pointer_x, keyboard_pointer_y);
            Set_Pointer_Position(keyboard_pointer_x, keyboard_pointer_y);
            *(int *)control_table[i].f_1A = control_table[i].f_18;
            Resume_Cursor_Drawing();
        }
    }
    return i;
}
/* Drops every control added after control n, so a screen loop can add its changing controls again. */
void far Clear_Controls_After(int n)
{
    control_count = n + 1;
    highlighted_control = -1;
}
/* Returns the number of entries in the control table, entry 0 included. */
int far Get_Control_Count(void)
{
    return control_count;
}
void far FUN_1FB6F(int mode)
{
    control_table = (struct Control far *)Segment_To_Far_Pointer(FUN_07B8F(0x165));
    switch (mode) {
    case 0:
    reset:
        Assume_Mouse();
        mouse_input = 0;
        keyboard_pointer_x = 158;
        keyboard_pointer_y = 100;
        Set_Pointer_Position(158, 100);
        break;
    case 1:
        Set_Mouse_Regions(1, &mouse_setup_region);
        mouse_input = Init_Mouse();
        if (mouse_input == 0) {
            Assume_Mouse();
            keyboard_pointer_x = 158;
            keyboard_pointer_y = 100;
            Set_Pointer_Position(158, 100);
        } else {
            mouse_input = 1;
        }
        break;
    case 2:
        goto reset;
    default:
        break;
    }
    Save_Under_Cursor_Always(158, 100);
    input_delay = 0;
    highlighted_control = -1;
    cancel_disabled = 0;
    Clear_Controls();
}
int far FUN_1FC38(void)
{
    int result;

    if (input_delay > 0) {
        input_delay--;
        return 0;
    } else if (input_delay < 0) {
        input_delay = 0;
    }
    if (control_count <= 1) {
        return 0;
    }
    if (mouse_input != 0) {
        result = FUN_1906C();
    } else {
        result = FUN_1A2E4();
    }
    Set_Draw_To_Back_Page();
    return result;
}

/* Makes FUN_1FC38 skip input for its next `delay` calls and drops any pending click, so a click that
   opened a screen does not act on it too. */
void far Set_Input_Delay(int delay)
{
    input_delay = delay;
    Take_Click();
    Take_Click_Point();
}
/* Returns input_delay, the calls to FUN_1FC38 left before it reads input again. */
int far Get_Input_Delay(void)
{
    return input_delay;
}
/* Makes list entry control n unselectable; other kinds of control are left alone. */
void far Disable_List_Entry(int n)
{
    if (control_table[n].type == 10) control_table[n].enabled = 0;
}
/* Makes list entry control n selectable again; other kinds of control are left alone. */
void far Enable_List_Entry(int n)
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

    x1 = clip_left;
    x2 = clip_right;
    y1 = clip_top;
    y2 = clip_bottom;
    Reset_Window();
    Set_Draw_To_Back_Page();
    for (i = 1; i < control_count; i++) {
        if (highlighted_control == i && control_table[i].type != 4 && control_table[i].type != 12) {
            FUN_21202(i, 1);
        } else {
            switch (control_table[i].type) {
            case 0:
                FUN_13D92(control_table[i].f_20);
                ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
                Set_Font(control_table[i].font, control_table[i].color_set);
                h = (Get_Font_Height() - 1) / 2;
                Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                          control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                          (char *)control_table[i].f_16);
                break;
            case 1:
                if (*(int *)control_table[i].f_1A == 0) {
                    FUN_13D92(control_table[i].f_20);
                    ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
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
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 + pressed_text_x_offset,
                              control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + pressed_text_y_offset - h,
                              (char *)control_table[i].f_16);
                }
                break;
            case 2:
                if (*(int *)control_table[i].f_1A == 0) {
                    FUN_13D92(control_table[i].f_20);
                    ((void (far *)(int, int, int, int))FUN_13913)(control_table[i].x1, control_table[i].y1, control_table[i].f_20, 0);
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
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
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 + pressed_text_x_offset,
                              control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + pressed_text_y_offset - h,
                              (char *)control_table[i].f_16);
                }
                break;
            case 3:
                if (*(int *)control_table[i].f_1A != control_table[i].f_18) {
                    FUN_13D92(control_table[i].f_20);
                    FUN_13913(control_table[i].x1, control_table[i].y1, control_table[i].f_20);
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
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
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 + pressed_text_x_offset,
                              control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + pressed_text_y_offset - h,
                              (char *)control_table[i].f_16);
                }
                break;
            case 10:
                Set_Font(control_table[i].font, control_table[i].color_set, list_color_set_2);
                w = FUN_0D866() / 2;
                if (w == 0) {
                    w = 1;
                }
                h = Get_Font_Height();
                if (*(int *)control_table[i].f_1A != control_table[i].f_18) {
                    if (control_table[i].enabled != 0) {
                        Draw_String(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
                    } else {
                        Set_Font(control_table[i].font, control_table[i].color_set_2, list_color_set_2);
                        Draw_String(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
                    }
                } else {
                    Draw_Rectangle_Effect(control_table[i].x1 - 1, control_table[i].y1 - w + 1, control_table[i].x2,
                              control_table[i].y1 + h + 1, control_table[i].highlight_mode, control_table[i].f_1C,
                              control_table[i].f_1E, control_table[i].f_20, control_table[i].f_22);
                    Draw_String(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
                }
                break;
            case 4:
                if (highlighted_control != i) {
                    Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                    if (control_table[i].f_1A != 0) {
                        VGA_Fill_Rectangle(control_table[i].x1 - 1, control_table[i].y1, control_table[i].x2, control_table[i].y2,
                                  control_table[i].f_1A);
                    }
                    if (control_table[i].f_1C == 0) {
                        Draw_String(control_table[i].x1, control_table[i].y1, (char *)control_table[i].f_16);
                    } else {
                        Draw_String_Right(control_table[i].x2, control_table[i].y1, (char *)control_table[i].f_16);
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
                if (text_field_control != i) {
                    switch ((int)control_table[i].f_22) {
                    case 0:
                    plain:
                        Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case 1:
                        ((void (far *)(int, int, int))Set_Font_Style_Shadow_Up)(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case -1:
                        Set_Font_Style_Shadow_Down(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    default:
                        goto plain;
                    }
                    if (control_table[i].f_1A != 0) {
                        VGA_Fill_Rectangle(control_table[i].x1 - 1, control_table[i].y1, control_table[i].x2, control_table[i].y2,
                                  control_table[i].f_1A);
                    }
                    Draw_String(control_table[i].x1 + 10, control_table[i].y1, (char *)control_table[i].f_16);
                } else {
                    switch ((int)control_table[i].f_22) {
                    case 0:
                    focus:
                        Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case 1:
                        ((void (far *)(int, int, int))Set_Font_Style_Shadow_Up)(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case -1:
                        Set_Font_Style_Shadow_Down(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    default:
                        goto focus;
                    }
                    Toggle_Color_Block_1();
                    if (control_table[i].f_1A != 0) {
                        VGA_Fill_Rectangle(control_table[i].x1 - 1, control_table[i].y1, control_table[i].x2, control_table[i].y2,
                                  control_table[i].f_1A);
                    }
                    flag = 0;
                    if (cursor_blink_count / 2 != cursor_shown) {
                        flag = 1;
                    }
                    cursor_shown = cursor_blink_count / 2;
                    cursor_blink_count++;
                    if (cursor_blink_count > 3) {
                        cursor_blink_count = 0;
                    }
                    if (flag != 0) {
                        if (cursor_shown == 0) {
                            for (j = 0; text_field_buffer[j] != '_' && control_table[i].f_20 > j; j++) {
                            }
                            text_field_buffer[j] = 0;
                        } else {
                            for (j = 0; text_field_buffer[j] != 0 && control_table[i].f_20 - 1 > j; j++) {
                            }
                            if (control_table[i].f_20 - 1 > j) {
                                strcat(text_field_buffer, "_");
                            }
                        }
                    }
                    if (control_table[i].f_18 != 0) {
                        FUN_13913(control_table[i].x1, control_table[i].y1, control_table[i].f_18);
                    }
                    Draw_String(control_table[i].x1 + 10, control_table[i].y1, text_field_buffer);
                    Select_Color_Block_0();
                }
                break;
            default:
                break;
            }
            if (show_control_outlines != 0 && control_table[i].type != 8) {
                Draw_Clipped_Line(control_table[i].x1, control_table[i].y1, control_table[i].x2, control_table[i].y1, 14);
                Draw_Clipped_Line(control_table[i].x1, control_table[i].y1, control_table[i].x1, control_table[i].y2, 14);
                Draw_Clipped_Line(control_table[i].x1, control_table[i].y2, control_table[i].x2, control_table[i].y2, 14);
                Draw_Clipped_Line(control_table[i].x2, control_table[i].y1, control_table[i].x2, control_table[i].y2, 14);
            }
        }
    }
    if (show_help_outlines != 0 && help_region_count != 0) {
        for (i = 0; i < help_region_count; i++) {
            j = i * 5;
            if (((int *)cur_help_regions)[j] != -1) {
                Draw_Clipped_Line(((int *)cur_help_regions)[j + 1], ((int *)cur_help_regions)[j + 2],
                          ((int *)cur_help_regions)[j + 3], ((int *)cur_help_regions)[j + 2], 0xB4);
                Draw_Clipped_Line(((int *)cur_help_regions)[j + 1], ((int *)cur_help_regions)[j + 2],
                          ((int *)cur_help_regions)[j + 1], ((int *)cur_help_regions)[j + 4], 0xB4);
                Draw_Clipped_Line(((int *)cur_help_regions)[j + 1], ((int *)cur_help_regions)[j + 4],
                          ((int *)cur_help_regions)[j + 3], ((int *)cur_help_regions)[j + 4], 0xB4);
                Draw_Clipped_Line(((int *)cur_help_regions)[j + 3], ((int *)cur_help_regions)[j + 2],
                          ((int *)cur_help_regions)[j + 3], ((int *)cur_help_regions)[j + 4], 0xB4);
            }
        }
    }
    Set_Window(x1, y1, x2, y2);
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
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2,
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
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2 + pressed_text_x_offset,
                      control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 + pressed_text_y_offset - h,
                      (char *)control_table[n].f_16);
        }
        break;
    case 1:
        if (state == 0 || *(int *)control_table[n].f_1A == 1) {
            FUN_13D92(control_table[n].f_20);
            ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2,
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
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2 + pressed_text_x_offset,
                      control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 + pressed_text_y_offset - h,
                      (char *)control_table[n].f_16);
        }
        break;
    case 2:
        if (*(int *)control_table[n].f_1A == 0 && state != 1) {
            FUN_13D92(control_table[n].f_20);
            ((void (far *)(int, int, int, int))FUN_13913)(control_table[n].x1, control_table[n].y1, control_table[n].f_20, 0);
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2,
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
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2 + pressed_text_x_offset,
                      control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 + pressed_text_y_offset - h,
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
            Set_Font(control_table[i].font, control_table[i].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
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
            Set_Font(control_table[i].font, control_table[i].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2 + pressed_text_x_offset,
                      control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + pressed_text_y_offset - h,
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
        Set_Font(control_table[i].font, control_table[i].color_set, list_color_set_2);
        w = FUN_0D866() / 2;
        if (w == 0) {
            w = 1;
        }
        h = Get_Font_Height();
        if (*(int *)control_table[i].f_1A != control_table[i].f_18) {
            if (control_table[i].enabled != 0) {
                Draw_String(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
            } else {
                Set_Font(control_table[i].font, control_table[i].color_set_2, list_color_set_2);
                Draw_String(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
                Select_Color_Block_0();
            }
        } else {
            Draw_Rectangle_Effect(control_table[i].x1 - 1, control_table[i].y1 - w + 1, control_table[i].x2,
                      control_table[i].y1 + h + 1, control_table[i].highlight_mode, control_table[i].f_1C,
                      control_table[i].f_1E, control_table[i].f_20, control_table[i].f_22);
            Draw_String(control_table[i].x1, control_table[i].y1 + 1, (char *)control_table[i].f_16);
        }
        break;
    case 12:
        if (state == 1) {
            *control_table[n].f_1C = (Get_Pointer_X() - control_table[n].x1) / control_table[n].f_18;
            *control_table[n].f_1E = (Get_Pointer_Y() - control_table[n].y1) / control_table[n].f_1A;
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
            Set_Slider_From_Pointer(n);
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
        if (mouse_input != 0) {
            Hold_Cursor_Drawing();
            if (n != highlighted_control) {
                if (highlighted_control == -1) {
                    Restore_Under_Cursor();
                    highlighted_control = n;
                    FUN_21202(n, 1);
                    if (control_table[n].type == 4) {
                        x = Get_Pointer_X();
                        y = Get_Pointer_Y();
                    }
                    Save_Under_Cursor(x, y);
                    Draw_Cursor_Shown_Page(x, y);
                    Set_Pointer_Position(x, y);
                } else if (highlighted_control != n) {
                    Restore_Under_Cursor();
                    if (control_table[highlighted_control].type != 3 || control_table[n].type == 3) {
                        if (control_table[highlighted_control].type == 10) {
                            if (control_table[n].type == 10 && control_table[n].enabled != 0) {
                                FUN_21202(highlighted_control, 0);
                            }
                        } else {
                            FUN_21202(highlighted_control, 0);
                        }
                    }
                    highlighted_control = n;
                    FUN_21202(n, 1);
                    if (control_table[n].type == 4) {
                        x = Get_Pointer_X();
                        y = Get_Pointer_Y();
                    }
                    Save_Under_Cursor(x, y);
                    Draw_Cursor_Shown_Page(x, y);
                    Set_Pointer_Position(x, y);
                }
            }
            Resume_Cursor_Drawing();
        } else {
            Restore_Under_Cursor();
            Set_Draw_To_Shown_Page();
            highlighted_control = n;
            FUN_21202(n, 1);
            highlighted_control = -1;
            Set_Draw_To_Back_Page();
            Save_Under_Cursor(x, y);
            Draw_Cursor_Shown_Page(x, y);
            Set_Pointer_Position(x, y);
        }
    }
}

/* Gives the title control of the lists (FUN_1F4B7, FUN_1EA13) the HELP.LBX record help_entry. */
void far Set_List_Title_Help(int help_entry)
{
    list_title_help_entry = help_entry;
}
/* Takes the help off the lists' title control again. */
void far Clear_List_Title_Help(void)
{
    list_title_help_entry = -1;
}
/* Makes draw the screen's redraw routine, which FUN_2253B and FUN_22575 call before each frame, and
   turns it on; a frame then lasts ticks timer ticks (1 to 9, else 2). */
void far Set_Redraw_Routine(void (far *draw)(void), int ticks)
{
    redraw_routine = (long)draw;
    redraw_on = 1;
    if (ticks > 0 && ticks < 10) {
        redraw_ticks = ticks;
    } else {
        redraw_ticks = 2;
    }
}

/* Remembers the redraw routine, so a pop-up can set its own and Restore_Redraw_Routine bring it back. */
void far Save_Redraw_Routine(void)
{
    saved_redraw_routine = redraw_routine;
}

/* Brings back the redraw routine Save_Redraw_Routine remembered and turns it on. */
void far Restore_Redraw_Routine(void)
{
    redraw_routine = saved_redraw_routine;
    redraw_on = 1;
}

/* Stops the redraw routine being called. */
void far Disable_Redraw_Routine(void)
{
    redraw_on = 0;
}

/* Has the redraw routine called again. */
void far Enable_Redraw_Routine(void)
{
    redraw_on = 1;
}

/* Draws the current screen with the routine Set_Redraw_Routine set, if redraw_on is set. */
void far Call_Redraw_Routine(void)
{
    if (redraw_on)
        (*(void (far **)(void))&redraw_routine)();  /* redraw_routine is held as a long */
}

void far FUN_2253B(void)
{
    if (redraw_on) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Call_Redraw_Routine();
        Apply_Palette();
        FUN_225C1();
        Wait_Ticks_After_Mark(1);
    } else {
        Apply_Palette();
        FUN_225C1();
    }
}

void far FUN_22575(void)
{
    if (redraw_on) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Call_Redraw_Routine();
        Apply_Palette();
        FUN_225C1();
        Wait_Ticks_After_Mark(redraw_ticks);
    } else {
        Apply_Palette();
        FUN_225C1();
    }
}

/* Empties the control table and drops any pending click, skipping input for one call of FUN_1FC38. */
void far Reset_Controls(void)
{
    Clear_Controls();
    Set_Input_Delay(1);
}

void far FUN_225C1(void)
{
    int x, y;
    Hold_Cursor_Drawing();
    x = Get_Pointer_X();
    y = Get_Pointer_Y();
    FUN_1FCFF();
    Set_Cursor_For_Point(x, y);
    Save_Back_Page_Under_Cursor(x, y);
    Draw_Cursor_Back_Page(x, y);
    Flip_Screen_Pages();
    Restore_Back_Page_Under_Cursor();
    Copy_Back_Page_Under_Cursor();
    Resume_Cursor_Drawing();
}


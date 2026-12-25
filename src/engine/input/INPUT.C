/*
 * Input and the controls of a screen: buttons, click areas, hotkeys, text entries, lists, sliders and
 * grids, which a screen adds to the control table; reading the mouse and keyboard on them, drawing
 * them, and redrawing the screen while it waits.
 */
#include "GLOBALS.H"
int *cur_help_regions;    /* the Help_Region records, read as words */
int click_button;
int click_y;
int click_x;
char text_field_buffer[30];
int input_delay; /* calls of Get_Input still to skip */
int keyboard_pointer_y;
int keyboard_pointer_x;
int cursor_hotspot; /* from the pointer's position to the point the cursor points at, in x and y */
int saved_control_count; /* while Wait_For_Input sets the controls aside */
int control_count; /* the table's next free entry; entry 0 is none */
void (far *saved_redraw_routine)(void);
void (far *redraw_routine)(void);   /* the screen's redraw routine, called by Call_Redraw_Routine */
struct Control far *control_table;
int redraw_on = 0; /* 1: redraw_routine is called for each frame */
int last_hotkey_control = 0;
int mouse_input = 0; /* 0: the keyboard moves the pointer, else the mouse */
int highlighted_control = -1;
int pressed_text_x_offset = 1; /* moves a pressed button's label */
int pressed_text_y_offset = -1; /* moves a pressed button's label */
int list_title_help_entry = HELP_NONE;
int list_active = 0; /* 1: a list is waiting for a pick */
int redraw_ticks = 2; /* timer ticks a frame lasts */
struct Mouse_Region mouse_setup_region = {0, 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0};
int pressed_control = 0;
int list_hover_selects = 1; /* 1: moving over an entry selects it */
int list_scrolls = 0; /* 1: the list is longer than the rows shown */
int list_color_set_1 = 0;
int list_scroll = 0; /* the keyboard moved past the last row (1) or the first (-1), 0 neither */
int cancel_disabled = 0; /* 1: Esc and a right-click do not leave a screen */
int return_on_press = 0; /* 1: a control is picked when pressed, not when released */
char unused_not_in_use_text[12] = "NOT IN USE";
int text_entry_cursor = 0; /* a text entry's cursor: its place in the text */
int cursor_blink_count = 0; /* frames, 0 to 3; the text cursor shows in the last two */
int cursor_shown = 0; /* 1: the text cursor's blink is at its shown half */
int text_field_active = 0; /* 1: a text field is being typed in */
int show_control_outlines = 0; /* debug key: outlines the controls */
int show_help_outlines = 0; /* debug key: outlines the help regions */
int text_field_control = -1;
int recorder_mode = 0; /* 1 recording, -1 playing back, 0 neither */
int unused_recorder_setting = 0;
int recorder_ready = 0; /* 1: the recorder has a buffer */
int help_regions_on = 0; /* 1: a right-click shows a help region's entry */
int help_region_count = 0;
int key_string_control = 0;

/* Handles one key, click or press on the screen's controls, Get_Input's input with a mouse. Returns the
   control picked (negated for a right-click; a set-value area's value), -1 for Esc or a cancelling
   right-click, 0 for none. */
int far Get_Mouse_Input(void)
{
    int i;
    int j;
    int pointer_x;
    int pointer_y;
    int buttons;  /* CLICK_ constants */
    int typable;
    int x1;
    int y1;
    int x2;
    int y2;
    int unused;
    int control;
    char key;

    control = 0;
    highlighted_control = -1;
    buttons = 0;
    pressed_control = 0;
    pointer_x = Get_Pointer_X();
    pointer_y = Get_Pointer_Y();
    cursor_hotspot = Get_Cursor_Hotspot();
    if (Key_Waiting() != 0) {
        key = Read_Control_Key(&control);
        if (key == 0) {
            Mouse_Moves_And_Clicks();
            return 0;
        }
        if (key == GAME_KEY_F11) {  /* debug key: quit */
            Debug_Quit_With_Memory_Report();
        }
        if (key == GAME_KEY_F12) {  /* debug key: screen dump */
            Hold_Cursor_Drawing();
            Restore_Under_Cursor();
            Save_Screen_Dump();
            Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
            Draw_Cursor_Shown_Page(Get_Pointer_X(), Get_Pointer_Y());
            Set_Pointer_Position(Get_Pointer_X(), Get_Pointer_Y());
            Resume_Cursor_Drawing();
        }
        if (key == GAME_KEY_ESC && cancel_disabled == 0) {
            return -1;
        }
        if (key == '`' && Is_Debug_Disabled() == 0) {  /* debug keys: outline the controls, the help regions */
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
        if (control_table[control].type == CONTROL_KEY_STRING) {  /* a key string typed to its end */
            Mouse_Moves_And_Clicks();
            return control;
        }
        if (control != 0 && control_table[control].hotkey == key) {
            /* A hotkey: press its control at its center. */
            if (control_table[control].type == CONTROL_SLIDER) {
                Mouse_Moves_And_Clicks();
                return 0;
            }
            if (control != 0) {
                pointer_x = control_table[control].x1 + (control_table[control].x2 - control_table[control].x1) / 2;
                pointer_y = control_table[control].y1 + (control_table[control].y2 - control_table[control].y1) / 2;
                Highlight_Control(control, pointer_x, pointer_y);
                Mouse_Moves_And_Clicks();
                switch (control_table[control].type) {
                case CONTROL_LATCHING:
                    if (*control_table[control].u.button.variable == 0) {
                        *control_table[control].u.button.variable = 1;
                    } else {
                        Redraw_Screen_Quick();
                        highlighted_control = -1;
                        return 0;
                    }
                    break;
                case CONTROL_SET_VALUE_AREA:
                    highlighted_control = -1;
                    return control_table[control].u.set_value.return_value;
                case CONTROL_TOGGLE:
                    if (*control_table[control].u.button.variable == 0) {
                        *control_table[control].u.button.variable = 1;
                    } else {
                        *control_table[control].u.button.variable = 0;
                    }
                    break;
                default:
                    break;
                }
            }
            Redraw_Screen_Quick();
            highlighted_control = -1;
            return control;
        } else {
            if (key == GAME_KEY_ENTER) {  /* ends the text field, or picks the control under the pointer */
                if (text_field_active != 0) {
                    i = text_field_control;
                    strcpy(control_table[i].u.text_field.text, text_field_buffer);
                    if (return_on_press == 0) {
                        Redraw_Screen_Quick();
                    }
                    highlighted_control = -1;
                    return i;
                }
                i = Find_Control_At_Pointer();
                /* BUG: with a mouse, Enter with the pointer off a list, as on the diplomacy screen, does not
                   pick the list's selected entry, as it does without a mouse (Get_Keyboard_Input). With no
                   control under the pointer (i 0) Enter returns here, so the list code below, which only
                   i 0 can reach, never runs. */
                if (i == 0) {
                    return 0;
                }
                if (i > 0) {
                    /* Enter with a text field active has returned above, so text_field_active is 0 here and
                       only the first branch below can run. */
                    if (control_table[i].type == CONTROL_TEXT_FIELD) {
                        if (text_field_active == 0) {
                            strcpy(text_field_buffer, control_table[i].u.text_field.text);
                            cursor_blink_count = 0;
                            cursor_shown = 0;
                            text_field_active = 1;
                            text_field_control = i;
                        } else if (text_field_control != i) {
                            strcpy(text_field_buffer, control_table[i].u.text_field.text);
                            cursor_blink_count = 0;
                            cursor_shown = 0;
                            text_field_control = i;
                        } else {
                            /* Leaves the text field, dropping the '_' cursor from the end of its text. */
                            for (j = 0; text_field_buffer[j] != 0 && control_table[i].u.text_field.max_len > j; j++) {
                            }
                            if (text_field_buffer[j - 1] == '_') {
                                j--;
                            }
                            text_field_buffer[j] = 0;
                            cursor_blink_count = 0;
                            text_field_control = -1;
                            strcpy(control_table[i].u.text_field.text, text_field_buffer);
                        }
                    } else if (text_field_active != 0 && control_table[i].type != CONTROL_TEXT_FIELD) {
                        /* Leaves the text field for another control. */
                        for (j = 0; text_field_buffer[j] != 0
                            && control_table[text_field_control].u.text_field.max_len > j; j++) {
                        }
                        if (text_field_buffer[j - 1] == '_') {
                            j--;
                        }
                        text_field_buffer[j] = 0;
                        strcpy(control_table[text_field_control].u.text_field.text, text_field_buffer);
                        cursor_blink_count = 0;
                        text_field_active = 0;
                        text_field_control = -1;
                    }
                }
                if (i != 0) {
                    if (control_table[i].type != CONTROL_SLIDER && control_table[i].type != CONTROL_TEXT_FIELD) {
                        Highlight_Control(i, pointer_x, pointer_y);
                    }
                    Mouse_Moves_And_Clicks();
                    switch (control_table[i].type) {
                    case CONTROL_LATCHING:
                        if (*control_table[i].u.button.variable == 0) {
                            *control_table[i].u.button.variable = 1;
                        } else {
                            highlighted_control = -1;
                            return 0;
                        }
                        break;
                    case CONTROL_SET_VALUE_AREA:
                        highlighted_control = -1;
                        return control_table[i].u.set_value.return_value;
                    case CONTROL_TOGGLE:
                        if (*control_table[i].u.button.variable == 0) {
                            *control_table[i].u.button.variable = 1;
                        } else {
                            *control_table[i].u.button.variable = 0;
                        }
                        break;
                    default:
                        break;
                    }
                    if (return_on_press == 0) {
                        Redraw_Screen_Quick();
                    }
                    highlighted_control = -1;
                    return i;
                }
                if (list_active != 0) {
                    /* No control under the pointer: the list's selected entry. */
                    for (i = 1; i < control_count; i++) {
                        if (control_table[i].type == CONTROL_LIST_ENTRY
                            && *control_table[i].u.list_entry.selection == control_table[i].u.list_entry.value
                            && control_table[i].enabled != 0) {
                            highlighted_control = -1;
                            return i;
                        }
                    }
                }
            }
            if (key == '+' || key == '-') {  /* raise or lower the slider under the pointer */
                i = Find_Control_At_Pointer();
                if (i != 0 && control_table[i].type == CONTROL_SLIDER) {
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
                if (key != GAME_KEY_BACKSPACE) {
                    /* Typing: a letter, digit, space or one of - . / : [ \ goes on the end of the text. */
                    typable = 0;
                    if ((key > '@' && key < ']') || (key > '-' && key < ';')
                        || key == ' ' || key == '-') {
                        typable = 1;
                    } else if (key > '`' && key < '{') {
                        typable = 1;
                    }
                    if (typable == 1) {
                        for (i = 0; text_field_buffer[i] != '_' && text_field_buffer[i] != 0
                             && control_table[text_field_control].u.text_field.max_len - 1 > i; i++) {
                        }
                        if (control_table[text_field_control].u.text_field.max_len - 1 > i) {
                            text_field_buffer[i] = key;
                            text_field_buffer[i + 1] = 0;
                        } else {
                            text_field_buffer[i] = 0;
                        }
                        cursor_shown = 0;
                        cursor_blink_count = 0;
                    }
                } else {  /* Backspace */
                    for (i = 0; text_field_buffer[i] != 0 && text_field_buffer[i] != '_'
                         && control_table[text_field_control].u.text_field.max_len - 1 > i; i++) {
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
        /* No button held: a click made and released since the last call, if any. */
        if (Take_Click() == 0) {
            Mouse_Moves_And_Clicks();
            return 0;
        } else {
            buttons = Get_Last_Click_Buttons();
            if (buttons == CLICK_RIGHT) {
                if (help_regions_on != 0 && Show_Help_At_Pointer() == 0) {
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
            pointer_x = Get_Last_Click_X();
            pointer_y = Get_Last_Click_Y();
            control = 0;
            unused = -1;
            key = 0;
            Set_Cursor_For_Point(pointer_x, pointer_y);
            cursor_hotspot = Get_Cursor_Hotspot();
            for (i = 1; i < control_count; i = i + 1) {
                x1 = control_table[i].x1;
                y1 = control_table[i].y1;
                x2 = control_table[i].x2;
                y2 = control_table[i].y2;
                if (pointer_x + cursor_hotspot >= x1 && pointer_x + cursor_hotspot <= x2 &&
                    pointer_y + cursor_hotspot >= y1 && pointer_y + cursor_hotspot <= y2) {
                    control = i;
                    break;
                }
            }
            if (control != 0 && control_table[control].type != CONTROL_TEXT_FIELD) {
                pressed_control = control;
                Highlight_Control(control, pointer_x, pointer_y);
                Redraw_Screen_Quick();
            }
            if (control != 0) {
                if (control_table[control].type == CONTROL_TEXT_FIELD) {
                    if (text_field_active == 0) {
                        strcpy(text_field_buffer, control_table[control].u.text_field.text);
                        cursor_blink_count = 0;
                        cursor_shown = 0;
                        text_field_active = 1;
                        text_field_control = control;
                    } else if (text_field_control != control) {
                        strcpy(text_field_buffer, control_table[control].u.text_field.text);
                        cursor_blink_count = 0;
                        cursor_shown = 0;
                        text_field_control = control;
                    } else {
                        /* BUG: a quick click on the text field being typed in, such as a save slot's name on the
                           load/save screen, ends its typing but not the text field: keys typed next go by a stray
                           control's length, and Enter (which also returns -1, as for Esc) or a click on a control
                           that is no text field copies the typed name to wherever that control's text points in
                           the data segment, overwriting what lies there. This branch, for a click made and
                           released between two calls, sets text_field_control to -1 but leaves text_field_active
                           set, so the code then reads control -1, far past the control table's end in its
                           segment. */
                        for (j = 0; text_field_buffer[j] != 0 && control_table[control].u.text_field.max_len > j; j++) {
                        }
                        /* LATENT BUG: leaving a text field with an empty text would write the text's end over
                           click_x's high byte, were that byte '_'. With j 0 this test, here and in each copy of
                           it, reads text_field_buffer[-1], click_x's high byte, which is 0 or 1, never '_'. */
                        if (text_field_buffer[j - 1] == '_') {
                            j--;
                        }
                        text_field_buffer[j] = 0;
                        cursor_blink_count = 0;
                        text_field_control = -1;
                        strcpy(control_table[control].u.text_field.text, text_field_buffer);
                    }
                } else if (text_field_active != 0) {
                    for (j = 0; text_field_buffer[j] != 0
                        && control_table[text_field_control].u.text_field.max_len > j; j++) {
                    }
                    if (text_field_buffer[j - 1] == '_') {
                        j--;
                    }
                    text_field_buffer[j] = 0;
                    strcpy(control_table[text_field_control].u.text_field.text, text_field_buffer);
                    text_field_active = 0;
                    text_field_control = -1;
                }
            }
            highlighted_control = -1;
            if (control != 0) {
                Take_Click_Point();
                click_x = pointer_x;
                click_y = pointer_y;
                click_button = buttons;
            }
            if (control != 0) {
                switch (control_table[control].type) {
                case CONTROL_LATCHING:
                    if (*control_table[control].u.button.variable == 0) {
                        *control_table[control].u.button.variable = 1;
                    } else {
                        Mouse_Moves_And_Clicks();
                        highlighted_control = -1;
                        return 0;
                    }
                    break;
                case CONTROL_SET_VALUE_AREA:
                    if (buttons == CLICK_RIGHT) {
                        Mouse_Moves_And_Clicks();
                        highlighted_control = -1;
                        if (cancel_disabled != 0) {
                            return -control_table[control].u.set_value.return_value;
                        } else {
                            return -1;
                        }
                    } else {
                        Mouse_Moves_And_Clicks();
                        highlighted_control = -1;
                        return control_table[control].u.set_value.return_value;
                    }
                case CONTROL_TOGGLE:
                    if (*control_table[control].u.button.variable == 0) {
                        *control_table[control].u.button.variable = 1;
                    } else {
                        *control_table[control].u.button.variable = 0;
                    }
                    break;
                case CONTROL_TEXT_ENTRY:
                    Highlight_Control(control, pointer_x, pointer_y);
                    break;
                default:
                    break;
                }
            }
            Mouse_Moves_And_Clicks();
            pressed_control = 0;
            if (buttons == CLICK_RIGHT) {
                return -control;
            } else {
                return control;
            }
        }
    } else {
        /* A button held: follow the pointer over the controls until it is released or leaves them. */
        buttons = Mouse_Buttons();
        if (buttons == CLICK_RIGHT) {
            if (help_regions_on != 0 && Show_Help_At_Pointer() == 0) {
                Take_Click();
                Take_Click_Point();
                return 0;
            }
            if (cancel_disabled == 0) {
                while (Mouse_Buttons() == 2) {
                    Redraw_Screen_Quick();
                }
                Take_Click();
                Take_Click_Point();
                return -1;
            }
        }
        while (Mouse_Buttons() != 0) {
            pointer_x = Get_Pointer_X();
            pointer_y = Get_Pointer_Y();
            cursor_hotspot = Get_Cursor_Hotspot();
            control = 0;
            unused = -1;
            key = 0;
            control = Find_Control_At_Pointer();
            if (control == 0) {
                /* Off the controls: unhighlight the last one and stop following. */
                if (highlighted_control != -1) {
                    if (control_table[highlighted_control].type == CONTROL_SLIDER) {
                        Call_Redraw_Routine();
                    }
                    if (control_table[highlighted_control].type != CONTROL_RADIO
                        && control_table[highlighted_control].type != CONTROL_LIST_ENTRY
                        && control_table[highlighted_control].type != CONTROL_TEXT_FIELD) {
                        Hold_Cursor_Drawing();
                        Restore_Under_Cursor();
                        Set_Control_Highlight(highlighted_control, 0);
                        Save_Under_Cursor(pointer_x, pointer_y);
                        Draw_Cursor_Shown_Page(pointer_x, pointer_y);
                        Set_Pointer_Position(pointer_x, pointer_y);
                        Resume_Cursor_Drawing();
                    }
                    highlighted_control = -1;
                }
                Set_Click_Point(pointer_x, pointer_y);
                break;
            }
            if (control != highlighted_control && control_table[control].type != CONTROL_TEXT_ENTRY
                && control_table[control].type != CONTROL_TEXT_FIELD
                && (highlighted_control == -1 || control_table[control].type != CONTROL_GRID
                    || control_table[highlighted_control].type != CONTROL_GRID)) {
                /* LATENT BUG: a press would run the screen's redraw routine once more, which shows nothing, were a
                   stray word 6. With no control highlighted yet (highlighted_control -1, each press's first pass)
                   this reads the type of control -1, far past the control table's end in its segment. */
                if (control_table[highlighted_control].type == CONTROL_SLIDER) {
                    Call_Redraw_Routine();
                }
                Highlight_Control(control, pointer_x, pointer_y);
            }
            if (control_table[control].type == CONTROL_TEXT_FIELD) {
                if (text_field_active == 0) {
                    strcpy(text_field_buffer, control_table[control].u.text_field.text);
                    cursor_blink_count = 0;
                    cursor_shown = 0;
                    text_field_active = 1;
                    text_field_control = control;
                } else if (text_field_control != control) {
                    strcpy(text_field_buffer, control_table[control].u.text_field.text);
                    cursor_blink_count = 0;
                    cursor_shown = 0;
                    text_field_active = 1;
                    text_field_control = control;
                }
            } else if (text_field_active != 0) {
                for (j = 0; text_field_buffer[j] != 0
                    && control_table[text_field_control].u.text_field.max_len > j; j++) {
                }
                if (text_field_buffer[j - 1] == '_') {
                    j--;
                }
                text_field_buffer[j] = 0;
                strcpy(control_table[text_field_control].u.text_field.text, text_field_buffer);
                text_field_active = 0;
                text_field_control = -1;
            }
            pressed_control = control;
            if (return_on_press != 0) {
                break;
            }
            if (Mouse_Buttons() != 0) {
                Redraw_Screen();
            }
        }
        if (control_table[pressed_control].type == CONTROL_SLIDER) {
            Call_Redraw_Routine();
        }
    }
    /* The press is over: control is the one released on (pressed on, with return_on_press), 0 off the controls. */
    pressed_control = 0;
    if (control != 0) {
        Take_Click();
        Take_Click_Point();
        click_x = pointer_x;
        click_y = pointer_y;
        click_button = buttons;
        switch (control_table[control].type) {
        case CONTROL_LATCHING:
            if (*control_table[control].u.button.variable == 0) {
                *control_table[control].u.button.variable = 1;
            } else {
                Mouse_Moves_And_Clicks();
                highlighted_control = -1;
                return 0;
            }
            break;
        case CONTROL_SET_VALUE_AREA:
            if (buttons == CLICK_RIGHT) {
                Mouse_Moves_And_Clicks();
                highlighted_control = -1;
                if (cancel_disabled != 0) {
                    return -control_table[control].u.set_value.return_value;
                } else {
                    return -1;
                }
            } else {
                Mouse_Moves_And_Clicks();
                highlighted_control = -1;
                return control_table[control].u.set_value.return_value;
            }
        case CONTROL_TOGGLE:
            if (*control_table[control].u.button.variable == 0) {
                *control_table[control].u.button.variable = 1;
            } else {
                *control_table[control].u.button.variable = 0;
            }
            break;
        case CONTROL_TEXT_ENTRY:
            Highlight_Control(control, pointer_x, pointer_y);
            break;
        default:
            break;
        }
    }
    Mouse_Moves_And_Clicks();
    highlighted_control = -1;
    /* BUG: after a press with both mouse buttons held, the screen takes whatever is left in AX for
       the control picked. This switch has no case for both buttons (CLICK_BOTH), so the routine ends
       without a return value. Fixed in CP 1.60. */
    switch (buttons) {
    case CLICK_NONE:
        return 0;
    case CLICK_LEFT:
        return control;
    case CLICK_RIGHT:
        return -control;
    }
}

/* Starts recording the pointer and mouse buttons into an emptied recorder buffer, if Unused_Init_Recorder set one up.
   Nothing calls it. */
void far Unused_Start_Recording(void)
{
    if (recorder_ready != 0) {
        Clear_Recorder_Buffer();
        Start_Recorder();
        recorder_mode = 1;
    }
}

/* Starts playing back the recording from its start, if Unused_Init_Recorder set up a recorder buffer. Nothing
   calls it. */
void far Unused_Start_Playback(void)
{
    if (recorder_ready != 0) {
        Rewind_Playback();
        Start_Recorder();
        recorder_mode = -1;
    }
}

/* Stops recording or playing back. Nothing calls it. */
void far Unused_Stop_Record_Or_Playback(void)
{
    recorder_mode = 0;
    Stop_Recorder();
}

/* Sets up the recorder with a buffer of max_entries entries (4 bytes each), so that recordings can be
   made and played back; setting is kept in unused_recorder_setting, which nothing reads. Nothing calls it. */
void far Unused_Init_Recorder(int max_entries, int setting)
{
    recorder_buffer_seg = Allocate_Far_Space(max_entries * 4 / 16 + 1);
    recorder_ready = 1;
    unused_recorder_setting = setting;
    recorder_max_entries = max_entries;
}

/* Loads a recording from file_name into the recorder buffer (4 bytes an entry), finds its end, and
   leaves the recorder idle. Nothing calls it. */
void far Unused_Load_Recording(char *file_name)
{
    int file;
    int unused_end_offset;

    if (recorder_ready != 0) {
        file = DOS_Open_File(file_name, "rb");
        DOS_Read_File(0, recorder_buffer_seg, recorder_max_entries << 2, 1, file);
        DOS_Close_File(file);
        unused_end_offset = Find_Recording_End();
        recorder_mode = 0;
    }
}

/* Saves the whole recorder buffer (4 bytes an entry) to file_name and leaves the recorder idle. Nothing
   calls it. */
void far Unused_Save_Recording(char *file_name)
{
    int file;

    if (recorder_ready != 0) {
        file = DOS_Open_File(file_name, "wb");
        DOS_Write_File(0, recorder_buffer_seg, recorder_max_entries << 2, 1, file);
        DOS_Close_File(file);
        recorder_mode = 0;
    }
}

/* Stops Esc and a right-click from cancelling a screen with a mouse (Get_Mouse_Input returning -1):
   Esc then goes on to a screen's Esc hotkey, and a right-click picks the control under it, negated.
   Lasts until Unused_Enable_Cancel or Init_Input. */
void far Disable_Cancel(void)
{
    cancel_disabled = 1;
}

/* Lets Esc and a right-click cancel a screen again (Get_Mouse_Input returns -1 for them). Nothing calls it. */
void far Unused_Enable_Cancel(void)
{
    cancel_disabled = 0;
}

/* Makes Get_Mouse_Input return a control as soon as it is pressed, without waiting for its release.
   Nothing calls it. */
void far Unused_Enable_Return_On_Press(void)
{
    return_on_press = 1;
}

/* Makes Get_Mouse_Input wait again for a pressed control's release. Nothing calls it. */
void far Unused_Disable_Return_On_Press(void)
{
    return_on_press = 0;
}

/* Makes a right-click inside one of the count regions show that region's help (Show_Help_At_Pointer);
   the regions are kept by address, not copied. */
void far Set_Help_Regions(struct Help_Region *regions, int count)
{
    cur_help_regions = regions;
    help_regions_on = 1;
    help_region_count = count;
}

/* Removes the help regions Set_Help_Regions set, so that a right-click shows no help. */
void far Clear_Help_Regions(void)
{
    help_regions_on = 0;
    help_region_count = 0;
    cur_help_regions = 0;
}

/* Shows the help of the first help region (Set_Help_Regions) under the pointer that has help, for a
   right-click (Get_Mouse_Input). Returns 0 if it showed one, 1 if there was none. */
int far Show_Help_At_Pointer(void)
{
    int unused;
    int pointer_x;
    int pointer_y;
    int i;
    int word;

    unused = 0;
    pointer_x = Get_Pointer_X();
    pointer_y = Get_Pointer_Y();
    if (help_region_count == 0) {
        return 1;
    }
    for (i = 0; i < help_region_count; i++) {
        /* The regions are read as words (help_entry, x1, y1, x2, y2). */
        word = i * 5;
        if (cur_help_regions[word] != -1 && cur_help_regions[word + 1] <= pointer_x
            && cur_help_regions[word + 3] >= pointer_x && cur_help_regions[word + 2] <= pointer_y
            && cur_help_regions[word + 4] >= pointer_y) {
            Show_Help(cur_help_regions[word]);
            i = help_region_count;  /* ends the loop, though the return does already */
            return 0;
        }
    }
    return 1;
}

/* Returns the width in pixels of control |control| (as Get_Mouse_Input returns it, negated for a
   right-click); 0 if there is no such control. Nothing calls it. */
int far Unused_Get_Control_Width(int control)
{
    int width;

    if (control < 0) control = -control;
    if (control >= control_count) return 0;
    width = control_table[control].x2 - control_table[control].x1 + 1;
    return width;
}

/* Returns the height in pixels of control |control|; 0 if there is no such control. Nothing calls it. */
int far Unused_Get_Control_Height(int control)
{
    int height;

    if (control < 0) control = -control;
    if (control >= control_count) return 0;
    height = control_table[control].y2 - control_table[control].y1 + 1;
    return height;
}

/* Returns the pointer x of the last click on a control with a mouse (click_x). Nothing calls it. */
int far Unused_Get_Click_X(void)
{
    return click_x;
}

/* Returns the pointer y of the last click on a control with a mouse (click_y). Nothing calls it. */
int far Unused_Get_Click_Y(void)
{
    return click_y;
}

/* Returns the mouse buttons of the last click on a control (a CLICK_ constant).
   Nothing calls it. */
int far Unused_Get_Click_Button(void)
{
    return click_button;
}

/* Returns the control held pressed under the pointer (pressed_control), 0 for none, so that a
   screen's redraw routine can draw it pressed. */
int far Get_Pressed_Control(void)
{
    return pressed_control;
}

/* Without a mouse, Get_Input's input: handles one key on the screen's controls, as Get_Mouse_Input does
   for the mouse. Returns the control picked (a set-value area's value), -1 for Esc, 0 for none. */
int far Get_Keyboard_Input(void)
{
    int i;
    int j;
    int unused_hovered;
    int old_x;
    int old_y;
    int control;
    int typable;
    char key;

    old_x = keyboard_pointer_x;
    old_y = keyboard_pointer_y;
    Restore_Under_Cursor();
    Save_Under_Cursor(keyboard_pointer_x, keyboard_pointer_y);
    Draw_Cursor_Shown_Page(keyboard_pointer_x, keyboard_pointer_y);
    Get_Cursor_Shape(old_x, old_y);
    cursor_hotspot = Get_Cursor_Hotspot();
    unused_hovered = 0;
    unused_hovered = Find_Control_At_Pointer();
    control = 0;
    key = 0;
    if (Key_Waiting()) {
        key = Read_Control_Key(&control);
        if (key == GAME_KEY_F11) {  /* debug key: quit */
            Debug_Quit_With_Memory_Report();
        }
        if (key == GAME_KEY_F12) {  /* debug key: screen dump */
            Restore_Under_Cursor();
            Save_Screen_Dump();
            Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
            Draw_Cursor_Shown_Page(Get_Pointer_X(), Get_Pointer_Y());
            Set_Pointer_Position(Get_Pointer_X(), Get_Pointer_Y());
        }
        if (key == GAME_KEY_ESC) {
            return -1;
        }
        if (control_table[control].hotkey == key) {
            /* A hotkey: move the keyboard pointer to its control's center, if on the screen. */
            if (key == 0) {
                return 0;
            }
            if (control != 0) {
                old_x = keyboard_pointer_x;
                old_y = keyboard_pointer_y;
                keyboard_pointer_x = control_table[control].x1
                    + (control_table[control].x2 - control_table[control].x1) / 2;
                keyboard_pointer_y = control_table[control].y1
                    + (control_table[control].y2 - control_table[control].y1) / 2;
                if (keyboard_pointer_x < 0 || keyboard_pointer_x > SCREEN_WIDTH - 1) {
                    keyboard_pointer_x = old_x;
                }
                if (keyboard_pointer_y < 0 || keyboard_pointer_y > SCREEN_HEIGHT - 1) {
                    keyboard_pointer_y = old_y;
                }
                Highlight_Control(control, keyboard_pointer_x, keyboard_pointer_y);
                switch (control_table[control].type) {
                case CONTROL_LATCHING:
                    if (*control_table[control].u.button.variable == 0) {
                        *control_table[control].u.button.variable = 1;
                    } else {
                        highlighted_control = -1;
                        return 0;
                    }
                    break;
                case CONTROL_SET_VALUE_AREA:
                    return control_table[control].u.set_value.return_value;
                case CONTROL_TOGGLE:
                    if (*control_table[control].u.button.variable == 0) {
                        *control_table[control].u.button.variable = 1;
                    } else {
                        *control_table[control].u.button.variable = 0;
                    }
                    break;
                default:
                    break;
                }
            }
            highlighted_control = -1;
            return control;
        } else {
            if (key == GAME_KEY_ENTER) {  /* picks the control under the pointer */
                old_x = keyboard_pointer_x;
                old_y = keyboard_pointer_y;
                i = Find_Control_At_Pointer();
                if (i > 0) {
                    if (control_table[i].type == CONTROL_TEXT_FIELD) {
                        if (text_field_active == 0) {
                            strcpy(text_field_buffer, control_table[i].u.text_field.text);
                            cursor_blink_count = 0;
                            cursor_shown = 0;
                            text_field_active = 1;
                            text_field_control = i;
                        } else if (text_field_control != i) {
                            strcpy(text_field_buffer, control_table[i].u.text_field.text);
                            cursor_blink_count = 0;
                            cursor_shown = 0;
                            text_field_control = i;
                        }
                    } else if (text_field_active != 0 && control_table[i].type != CONTROL_TEXT_FIELD) {
                        /* Leaves the text field for another control, dropping the '_' cursor from the end of its text.
                           BUG: without a mouse, Enter on another control while a text field is typed in, such as a
                           save slot's name on the load/save screen, stores the name cut short, or empty. The loop
                           stops at control j's max_len, not the text field's (text_field_control).
                           Fixed in CP 1.60. */
                        for (j = 0; text_field_buffer[j] != 0 && control_table[j].u.text_field.max_len > j; j++) {
                        }
                        if (text_field_buffer[j - 1] == '_') {
                            j--;
                        }
                        text_field_buffer[j] = 0;
                        strcpy(control_table[text_field_control].u.text_field.text, text_field_buffer);
                        cursor_blink_count = 0;
                        text_field_active = 0;
                        text_field_control = -1;
                    }
                }
                if (i != 0) {
                    if (control_table[i].type != CONTROL_SLIDER && control_table[i].type != CONTROL_TEXT_FIELD) {
                        Highlight_Control(i, keyboard_pointer_x, keyboard_pointer_y);
                    }
                    switch (control_table[i].type) {
                    case CONTROL_LATCHING:
                        if (*control_table[i].u.button.variable == 0) {
                            *control_table[i].u.button.variable = 1;
                        } else {
                            highlighted_control = -1;
                            return 0;
                        }
                        break;
                    case CONTROL_SET_VALUE_AREA:
                        return control_table[i].u.set_value.return_value;
                    case CONTROL_TOGGLE:
                        /* LATENT BUG: without a mouse, Enter on a toggle button would set it by a stray word
                           instead of flipping it. This tests the variable of control (here 0, never set up), not of
                           control i; nothing adds a toggle button (Unused_Add_Toggle_Button).
                           Fixed in CP 1.60. */
                        if (*control_table[control].u.button.variable == 0) {
                            *control_table[i].u.button.variable = 1;
                        } else {
                            *control_table[i].u.button.variable = 0;
                        }
                        break;
                    default:
                        break;
                    }
                    if (return_on_press == 0) {
                        Redraw_Screen_Quick();
                    }
                    return i;
                }
                if (list_active != 0) {
                    /* No control under the pointer: the list's selected entry. */
                    for (i = 1; i < control_count; i++) {
                        if (control_table[i].type == CONTROL_LIST_ENTRY
                            && *control_table[i].u.list_entry.selection == control_table[i].u.list_entry.value
                            && control_table[i].enabled != 0) {
                            highlighted_control = -1;
                            return i;
                        }
                    }
                }
            }
            if (key == '+' || key == '-') {  /* raise or lower the slider under the pointer */
                i = Find_Control_At_Pointer();
                if (i != 0) {
                    if (control_table[i].type == CONTROL_SLIDER) {
                        if (key == '+') {
                            Raise_Slider_Value(i);
                        }
                        if (key == '-') {
                            Lower_Slider_Value(i);
                        }
                        return i;
                    }
                    return 0;
                }
            }
            if (text_field_active > 0) {
                if (key != GAME_KEY_BACKSPACE) {
                    /* Typing: a letter, digit, space or one of - . / : [ \ goes on the end of the text. */
                    typable = 0;
                    if ((key > '@' && key < ']') || (key > '-' && key < ';') || key == ' ' || key == '-') {
                        typable = 1;
                    } else if (key > '`' && key < '{') {
                        typable = 1;
                    }
                    if (typable == 1) {
                        for (i = 0; text_field_buffer[i] != '_' && text_field_buffer[i] != 0
                             && control_table[text_field_control].u.text_field.max_len - 1 > i; i++) {
                        }
                        if (control_table[text_field_control].u.text_field.max_len - 1 > i) {
                            text_field_buffer[i] = key;
                            text_field_buffer[i + 1] = 0;
                        } else {
                            text_field_buffer[i] = 0;
                        }
                        cursor_shown = 0;
                        cursor_blink_count = 0;
                    }
                } else {  /* Backspace */
                    for (i = 0; text_field_buffer[i] != 0 && text_field_buffer[i] != '_'
                         && control_table[text_field_control].u.text_field.max_len - 1 > i; i++) {
                    }
                    if (i > 0) {
                        text_field_buffer[i - 1] = 0;
                        cursor_blink_count = 0;
                    }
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
   codes less 0x5F), or, for a direction key, the control Move_To_Control_In_Direction moves to. Stores the
   control (0 for none) at *control and returns the key, upper-cased if it picked a control by its hotkey. */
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
       hotkey picked, then from the start. Alt+A..Z (0xA0..0xB9) less 0x5F is 'A'..'Z'. */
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
             (control_table[i].hotkey != key || control_table[i].type == CONTROL_KEY_STRING) && i != control_count; ) {
            if (control_table[i].type == CONTROL_KEY_STRING) {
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
                 (control_table[i].hotkey != key || control_table[i].type == CONTROL_KEY_STRING)
                     && i != control_count; ) {
                if (control_table[i].type == CONTROL_KEY_STRING) {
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
        if (control_table[i].x1 < SCREEN_WIDTH && control_table[i].y1 < SCREEN_HEIGHT) {
            Hold_Cursor_Drawing();
            keyboard_pointer_x = control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2;
            keyboard_pointer_y = control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2;
            if (keyboard_pointer_x < SCREEN_WIDTH && keyboard_pointer_y < SCREEN_HEIGHT) {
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
        if (control_table[i].type == CONTROL_KEY_STRING) {
            /* A key string: picked once its last key is typed; until then it waits for its next key. */
            strcpy(keys, control_table[i].u.key_string.keys);
            control_table[i].u.key_string.typed++;
            if (control_table[i].u.key_string.typed >= control_table[i].u.key_string.length) {
                control_table[i].u.key_string.typed = 0;
                control_table[i].hotkey = keys[0];
                key_string_control = 0;
            } else {
                control_table[i].hotkey = keys[control_table[i].u.key_string.typed];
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
        case GAME_KEY_LEFT: moved_to = Move_To_Control_In_Direction('L'); break;
        case GAME_KEY_RIGHT: moved_to = Move_To_Control_In_Direction('R'); break;
        case GAME_KEY_UP: moved_to = Move_To_Control_In_Direction('U'); break;
        case GAME_KEY_DOWN: moved_to = Move_To_Control_In_Direction('D'); break;
        case GAME_KEY_KEYPAD_7: moved_to = Move_To_Control_In_Direction('W'); break;
        case GAME_KEY_KEYPAD_9: moved_to = Move_To_Control_In_Direction('X'); break;
        case GAME_KEY_KEYPAD_1: moved_to = Move_To_Control_In_Direction('Y'); break;
        case GAME_KEY_KEYPAD_3: moved_to = Move_To_Control_In_Direction('Z'); break;
        default: break;
        }
        *control = moved_to;
    }
    if (restart_key_strings) {
        for (j = 0; j < control_count; j++) {
            if (control_table[j].type == CONTROL_KEY_STRING) {
                strcpy(keys, control_table[j].u.key_string.keys);
                control_table[j].u.key_string.typed = 0;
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
        if (control_table[i].type < CONTROL_GRID && control_table[i].hotkey == 0) {
            if (control_table[i].type != CONTROL_LIST_ENTRY) {
                num_selectable++;
            } else if (control_table[i].enabled != 0) {
                num_selectable++;
            }
        }
    }
    if (num_selectable == 0) {
        return 0;
    }
    /* up or down: the nearest control whose center is straight that way, within 5 pixels */
    if (dir_y != 0 && dir_x == 0) {
        for (i = 1; i < control_count; i++) {
            if (i == from_control) {
                if (control_count - 1 == i) break;
                else i = i + 1;
            }
            selectable = 0;
            if (control_table[i].type < CONTROL_GRID && control_table[i].hotkey == 0) {
                if (control_table[i].type == CONTROL_LIST_ENTRY) {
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
        /* none: the nearest whose center is less than 44% as far aside as ahead; one that spans the
           pointer's place counts as at most 6 pixels aside */
        if (nearest == from_control) {
            for (i = 1; i < control_count; i++) {
                if (i == from_control) {
                    if (control_count - 1 == i) break;
                    else i = i + 1;
                }
                selectable = 0;
                if (control_table[i].type < CONTROL_GRID && control_table[i].hotkey == 0) {
                    if (control_table[i].type == CONTROL_LIST_ENTRY) {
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
    /* left or right, likewise */
    if (dir_x != 0 && dir_y == 0) {
        for (i = 1; i < control_count; i++) {
            if (i == from_control) {
                if (control_count - 1 == i) break;
                else i = i + 1;
            }
            selectable = 0;
            if (control_table[i].type < CONTROL_GRID && control_table[i].hotkey == 0) {
                if (control_table[i].type == CONTROL_LIST_ENTRY) {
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
        /* none: the nearest whose center is less than 44% as far aside as ahead; one that spans the
           pointer's place counts as at most 6 pixels aside */
        if (nearest == from_control) {
            for (i = 1; i < control_count; i++) {
                if (i == from_control) {
                    if (control_count - 1 == i) break;
                    else i = i + 1;
                }
                selectable = 0;
                if (control_table[i].type < CONTROL_GRID && control_table[i].hotkey == 0) {
                    if (control_table[i].type == CONTROL_LIST_ENTRY) {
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
    /* up-left or up-right: the nearest center whose shorter offset is at least 34% of its longer */
    if (dir_x != 0 && dir_y < 0) {
        for (i = 1; i < control_count; i++) {
            if (i == from_control) {
                if (control_count - 1 == i) break;
                else i = i + 1;
            }
            selectable = 0;
            if (control_table[i].type < CONTROL_GRID && control_table[i].hotkey == 0) {
                if (control_table[i].type == CONTROL_LIST_ENTRY) {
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
    /* down-left or down-right, likewise */
    if (dir_x != 0 && dir_y > 0) {
        for (i = 1; i < control_count; i++) {
            if (i == from_control) {
                if (control_count - 1 == i) break;
                else i = i + 1;
            }
            selectable = 0;
            if (control_table[i].type < CONTROL_GRID && control_table[i].hotkey == 0) {
                if (control_table[i].type == CONTROL_LIST_ENTRY) {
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

/* Without a mouse, moves the keyboard pointer to the center of the control, if that is on the screen. */
void far Move_Pointer_To_Control(int control)
{
    int x;
    int y;

    if (mouse_input == 0) {
        x = control_table[control].x1 + (control_table[control].x2 - control_table[control].x1) / 2;
        y = control_table[control].y1 + (control_table[control].y2 - control_table[control].y1) / 2;
        if (y >= 0 && y < SCREEN_HEIGHT && x >= 0 && x < SCREEN_WIDTH) {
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
    for (i = 1; i < control_count; i = i + 1) {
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
    if (control_table[control].type == CONTROL_SET_VALUE_AREA) {
        *control_table[control].u.set_value.variable = control_table[control].u.set_value.value;
        return control_table[control].u.set_value.return_value;
    } else {
        if (control_table[control].type == CONTROL_LIST_ENTRY && control_table[control].enabled == 0) {
            return 0;
        }
        if (control_table[control].type == CONTROL_GRID
            && (highlighted_control == -1 || control_table[highlighted_control].type != CONTROL_GRID)) {
            *control_table[control].u.grid.col
                = (Get_Pointer_X() - control_table[control].x1) / control_table[control].u.grid.cell_width;
            *control_table[control].u.grid.row
                = (Get_Pointer_Y() - control_table[control].y1) / control_table[control].u.grid.cell_height;
        }
        return control;
    }
}

/* Waits for a key and returns the game's code for it (Read_Game_Key). */
int far Unused_Wait_For_Key(void)
{
    while (!Key_Waiting()) {
    }
    return Read_Game_Key();
}

/* Throws away pending input: forgets the pressed control, reads away every waiting key and, with a
   mouse, redraws the screen until the buttons are released and drops the click.
   Changed in CP 1.60 (W641FIX): while a mouse button is held it waits without redrawing the
   screen. */
void far Flush_Input(void)
{
    pressed_control = 0;
    while (Key_Waiting()) {
        Read_Game_Key();
    }
    if (mouse_input != 0) {
        while (Mouse_Buttons()) {
            Redraw_Screen();
        }
        Take_Click();
        Take_Click_Point();
    }
}

/* Waits for a key or, with a mouse, a click, redrawing the screen meanwhile with its controls set aside
   (the debug keys still act), as after a message box, help page or spell's animation. Returns -1. */
int far Wait_For_Input(void)
{
    char key;
    register int done;
    int clicked;  /* then wait for the buttons' release */

    Flush_Input();
    done = 0;
    clicked = 0;
    saved_control_count = control_count;
    control_count = 1;  /* no controls while it waits */
    while (!done) {
        if (mouse_input != 0) {
            Mouse_Moves_Only();
            if (Mouse_Buttons() || Take_Click()) {
                clicked = 1;
                done = 1;
            }
            if (Key_Waiting()) {
                key = Read_Game_Key();
                switch (key) {
                case GAME_KEY_F11:  /* debug key: quit */
                    Debug_Quit_With_Memory_Report();
                    break;
                case GAME_KEY_F12:  /* debug key: screen dump */
                    Hold_Cursor_Drawing();
                    Restore_Under_Cursor();
                    Save_Screen_Dump();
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
                case GAME_KEY_F11:  /* debug key: quit */
                    Debug_Quit_With_Memory_Report();
                    break;
                case GAME_KEY_F12:  /* debug key: screen dump */
                    Hold_Cursor_Drawing();
                    Restore_Under_Cursor();
                    Save_Screen_Dump();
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
        Redraw_Screen();
    }
    if (clicked) {
        Mouse_Moves_Only();
        while (Mouse_Buttons()) {
            Redraw_Screen();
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
    case 'W':  /* up-left */
        dir_x = -1;
        dir_y = -1;
        break;
    case 'X':  /* up-right */
        dir_x = 1;
        dir_y = -1;
        break;
    case 'Y':  /* down-left */
        dir_x = -1;
        dir_y = 1;
        break;
    case 'Z':  /* down-right */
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
    /* the control under the pointer, the first added where several overlap */
    under_pointer = 0;
    for (i = control_count - 1; i > 0; i--) {
        if (control_table[i].type < CONTROL_GRID &&
            control_table[i].y1 <= y + cursor_hotspot && control_table[i].y2 >= y + cursor_hotspot &&
            control_table[i].x1 <= x + cursor_hotspot && control_table[i].x2 >= x + cursor_hotspot) {
            if (control_table[i].type != CONTROL_LIST_ENTRY) {
                under_pointer = i;
            } else if (control_table[i].enabled != 0) {
                under_pointer = i;
            }
        }
    }
    control = under_pointer;
    if (dir_x != 0 || dir_y != 0) {
        control = Find_Control_In_Direction(dir_x, dir_y, under_pointer, x, y);
        if (control != under_pointer && control != 0) {
            keyboard_pointer_x = control_table[control].x1
                + (control_table[control].x2 - control_table[control].x1) / 2;
            keyboard_pointer_y = control_table[control].y1
                + (control_table[control].y2 - control_table[control].y1) / 2;
            Hold_Cursor_Drawing();
            if (keyboard_pointer_x > 0 && keyboard_pointer_x < SCREEN_WIDTH && keyboard_pointer_y > 0
                && keyboard_pointer_y < SCREEN_HEIGHT) {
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

/* Lets the player edit text entry control `control` in place (arrows, Backspace, Del, typing up to
   its max_len characters and its width) until Enter, Esc or a click, and stores the text back. */
void far Edit_Text_Entry(int control)
{
    int typable;
    int max_len;
    int edited;
    int width;
    int font_height;
    int done;          /* 1 ended by a click, 2 by Esc */
    int polls_left;    /* only counted while the recorder plays back (recorder_mode -1) */
    char key;
    char buf[62];
    register int len;
    int i;

    polls_left = 4;
    if (mouse_input != 0) {
        while (Mouse_Buttons() != 0) Call_Redraw_Routine();
    }
    text_entry_cursor = 0;
    cursor_blink_count = 0;
    max_len = control_table[control].u.text_entry.max_len;
    width = control_table[control].x2 - control_table[control].x1;
    edited = 0;
    Hold_Cursor_Drawing();
    len = 0;
    key = 0;
    Set_Font(control_table[control].font, control_table[control].color_set, control_table[control].color_set_2);
    strcpy(buf, control_table[control].u.text_entry.text);
    while (buf[len] != 0) len++;
    while (Get_String_Width(buf) > width && len > 0) {
        /* LATENT BUG: a text already too wide for its box would be emptied as it is edited, rather
           than cut to fit. The loop takes len -= len, not len--; every text the game puts in a box was
           typed in it or fits it. */
        len -= len;
        buf[len] = 0;
    }
    text_entry_cursor = len;
    if (text_entry_cursor >= max_len) text_entry_cursor = max_len;
    strcpy(control_table[control].u.text_entry.text, buf);
    font_height = Get_Font_Height();
    Draw_Text_Entry(control, buf);
    done = 0;
    while (key != GAME_KEY_ENTER && done == 0) {
        /* blink the cursor until a key or a click */
        while (Key_Waiting() == 0 && done == 0) {
            if (recorder_mode == -1) polls_left--;
            if (polls_left == 0) break;
            if (mouse_input != 0 && (Mouse_Buttons() != 0 || Take_Click() != 0)) {
                done = 1;
                break;
            }
            cursor_blink_count++;
            if (cursor_blink_count > font_height * 2 - 1) cursor_blink_count = 0;
            Draw_Text_Entry(control, buf);
        }
        if (polls_left == 0) break;
        if (done != 0) break;
        key = Read_Game_Key();
        switch (key) {
        case GAME_KEY_BACKSPACE:  /* the first, before any typing or Left, clears the whole text */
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
                    for (i = text_entry_cursor; i < len; i++) buf[i - 1] = buf[i];
                    len--;
                    text_entry_cursor--;
                    cursor_blink_count = 0;
                    buf[len] = 0;
                }
            }
            break;
        case GAME_KEY_DEL:
            if (len > 0 && text_entry_cursor < len) {
                for (i = text_entry_cursor; i < len; i++) buf[i] = buf[i + 1];
                len--;
                cursor_blink_count = 0;
                buf[len] = 0;
            }
            break;
        case GAME_KEY_LEFT:
            edited = 1;
            if (text_entry_cursor > 0) {
                text_entry_cursor--;
                cursor_blink_count = 0;
            }
            break;
        case GAME_KEY_RIGHT:
            if (text_entry_cursor < max_len && text_entry_cursor < len) {
                text_entry_cursor++;
                cursor_blink_count = 0;
                if (text_entry_cursor >= len) {
                    buf[len] = ' ';
                    buf[len + 1] = 0;
                    if (text_entry_cursor >= max_len || Get_String_Width(buf) > width) text_entry_cursor--;
                    buf[len] = 0;
                }
            }
            break;
        default:
            typable = 0;
            if (key == GAME_KEY_ESC) {
                done = 2;
                typable = 0;
            } else if ((key > '@' && key < ']') || (key > '-' && key < ';') || key == ' ' ||
                       key == '-' || (key > '`' && key < '{')) {
                typable = 1;
            }
            if (typable == 1) {
                edited = 1;
                /* try the character at the end of the text, to see that it fits */
                buf[len] = key;
                buf[len + 1] = 0;
                if (len < max_len && Get_String_Width(buf) <= width) {
                    buf[len] = 0;
                    /* insert it at the cursor, or add it and step the cursor past it if one more would fit */
                    if (text_entry_cursor < len) {
                        for (i = len; i > text_entry_cursor; i--) buf[i] = buf[i - 1];
                        len++;
                        buf[text_entry_cursor] = key;
                        text_entry_cursor++;
                    } else {
                        buf[len] = key;
                        len = len + 1;
                        buf[len] = ' ';
                        buf[len + 1] = 0;
                        if (len < max_len && Get_String_Width(buf) <= width) text_entry_cursor++;
                    }
                    buf[len] = 0;
                    cursor_blink_count = 0;
                } else {
                    buf[len] = 0;
                }
            }
            break;
        }
        Draw_Text_Entry(control, buf);
    }
    strcpy(control_table[control].u.text_entry.text, buf);
    if (done != 0 && mouse_input != 0) {
        while (Mouse_Buttons() != 0) ;
    }
    Restore_Under_Cursor();
    Resume_Cursor_Drawing();
    highlighted_control = -1;
    text_entry_cursor = 0;
    cursor_blink_count = 0;
}

/* Lets the player type or edit `text` in a text entry box at x, y, the only control (as Edit_Text_Entry,
   the box added by Add_Text_Entry with these arguments). Returns -1 if left with Esc, else 0. */
int far Edit_Text(int x, int y, int width, char *text, int max_len, int background, int right_align,
                  int cursor_style, char *cursor_colors, int help_entry)
{
    int typable;
    int edited;
    int font_height;
    int polls_left;    /* only counted while the recorder plays back (recorder_mode -1) */
    int done;          /* 1 ended by a click, 2 by Esc */
    int control;
    char key;
    char buf[62];
    register int len;
    register int i;

    polls_left = 4;
    Clear_Controls();
    if (mouse_input != 0) {
        while (Mouse_Buttons() != 0) ;
        Take_Click();
        Take_Click_Point();
    }
    Set_Input_Delay(1);
    control =
        Add_Text_Entry(x, y, width, text, max_len, background, right_align, cursor_style, cursor_colors, "",
            help_entry);
    highlighted_control = control;
    text_entry_cursor = 0;
    cursor_blink_count = 0;
    cursor_shown = 0;
    edited = 0;
    len = 0;
    key = 0;
    font_height = Get_Font_Height();
    strcpy(buf, text);
    while (buf[len] != 0) len++;
    while (Get_String_Width(buf) > width && len > 0) {
        /* LATENT BUG: a name already too wide for its box would be emptied, rather than cut to fit.
           The loop takes len -= len, not len--; every name the game passes fits its box. */
        len -= len;
        buf[len] = 0;
    }
    text_entry_cursor = len;
    if (text_entry_cursor >= max_len) text_entry_cursor = max_len;
    Draw_Text_Entry(control, buf);
    done = 0;
    while (key != GAME_KEY_ENTER && done == 0) {
        /* blink the cursor until a key or a click */
        while (Key_Waiting() == 0 && done == 0) {
            if (recorder_mode == -1) polls_left--;
            if (polls_left == 0) break;
            if (mouse_input != 0 && (Mouse_Buttons() != 0 || Take_Click() != 0)) {
                done = 1;
                break;
            }
            cursor_blink_count++;
            if (cursor_blink_count > font_height * 2 - 1) cursor_blink_count = 0;
            Draw_Text_Entry(control, buf);
        }
        if (polls_left == 0) break;
        if (done != 0) break;
        key = Read_Game_Key();
        switch (key) {
        case GAME_KEY_BACKSPACE:  /* the first, before any typing or Left, clears the whole text */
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
                    for (i = text_entry_cursor; i < len; i++) buf[i - 1] = buf[i];
                    len--;
                    text_entry_cursor--;
                    cursor_blink_count = 0;
                    buf[len] = 0;
                }
            }
            break;
        case GAME_KEY_DEL:
            if (len > 0 && text_entry_cursor < len) {
                for (i = text_entry_cursor; i < len; i++) buf[i] = buf[i + 1];
                len--;
                cursor_blink_count = 0;
                buf[len] = 0;
            }
            break;
        case GAME_KEY_LEFT:
            edited = 1;
            if (text_entry_cursor > 0) {
                text_entry_cursor--;
                cursor_blink_count = 0;
            }
            break;
        case GAME_KEY_RIGHT:
            if (text_entry_cursor < max_len && text_entry_cursor < len) {
                text_entry_cursor++;
                cursor_blink_count = 0;
                if (text_entry_cursor == len) {
                    buf[len] = ' ';
                    buf[len + 1] = 0;
                    if (Get_String_Width(buf) > width) text_entry_cursor--;
                    buf[len] = 0;
                }
            }
            break;
        default:
            typable = 0;
            if (key == GAME_KEY_ESC) {
                done = 2;
                typable = 0;
            } else if ((key > '@' && key < ']') || (key > '-' && key < ';') || key == ' ' ||
                       key == '-' || (key > '`' && key < '{')) {
                typable = 1;
            }
            if (typable == 1) {
                edited = 1;
                /* try the character at the end of the text, to see that it fits */
                buf[len] = key;
                buf[len + 1] = 0;
                if (len < max_len && Get_String_Width(buf) <= width) {
                    buf[len] = 0;
                    /* insert it at the cursor, or add it and step the cursor past it if one more would fit */
                    if (text_entry_cursor < len) {
                        for (i = len; i > text_entry_cursor; i--) buf[i] = buf[i - 1];
                        len++;
                        buf[text_entry_cursor] = key;
                        text_entry_cursor++;
                    } else {
                        buf[len] = key;
                        len = len + 1;
                        buf[len] = ' ';
                        buf[len + 1] = 0;
                        if (len < max_len && Get_String_Width(buf) <= width) text_entry_cursor++;
                    }
                    buf[len] = 0;
                    cursor_blink_count = 0;
                } else {
                    buf[len] = 0;
                }
            }
            break;
        }
        Draw_Text_Entry(control, buf);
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

/* Draws a frame of the screen with text entry control `control` showing `text`: its background color
   (0 none), the cursor at text_entry_cursor in its cursor style and colors, and the text. */
void far Draw_Text_Entry(int control, char *text)
{
    char cursor_char[2];
    int line;
    int char_width;
    int cursor_x;
    int bottom;        /* the font's last line, from the top of the box */
    int cursor_y;
    int unused_width;
    char buf[62];
    unsigned char cursor_colors[16];
    register int c;
    int count;

    Mark_Time();
    Set_Draw_To_Back_Page();
    Near_Copy(cursor_colors, control_table[control].u.text_entry.cursor_colors, Get_Font_Height());
    strcpy(buf, text);
    Call_Redraw_Routine();
    unused_width = control_table[control].x2 - control_table[control].x1;
    c = control;
    Set_Font(control_table[c].font, control_table[c].color_set, control_table[c].color_set_2);
    bottom = Get_Font_Height() - 1;
    if (control_table[c].u.text_entry.background != 0) {
        VGA_Fill_Rectangle(control_table[c].x1 - 1, control_table[c].y1, control_table[c].x2, control_table[c].y2,
            control_table[c].u.text_entry.background);
    }
    cursor_char[1] = 0;
    switch (control_table[c].u.text_entry.cursor_style) {
    case ENTRY_CURSOR_BLOCK:
        /* A block over the character at the cursor that fills line by line from the bottom up as
           cursor_blink_count rises, then drains away upwards, a color of cursor_colors for each line. */
        cursor_char[0] = buf[text_entry_cursor];
        buf[text_entry_cursor] = 0;
        cursor_x = control_table[c].x1 + Get_String_Width(buf);
        buf[text_entry_cursor] = cursor_char[0];
        if (cursor_char[0] == 0) cursor_char[0] = ' ';
        char_width = Get_String_Width(cursor_char);
        if (cursor_blink_count > 0 && cursor_blink_count <= bottom) {
            count = cursor_blink_count;
            cursor_y = control_table[c].y1 + bottom;
            for (line = 0; count > 0; line++, count--) {
                VGA_Draw_Line(cursor_x, cursor_y - count + 1, cursor_x + char_width + 1, cursor_y - count + 1,
                    cursor_colors[line]);
            }
        } else if (cursor_blink_count != 0) {
            count = bottom - (cursor_blink_count - bottom);
            for (line = 0; count > 0; line++, count--) {
                VGA_Draw_Line(cursor_x, control_table[c].y1 + count - 1, cursor_x + char_width + 1,
                    control_table[c].y1 + count - 1, cursor_colors[bottom - line - 1]);
            }
        }
        break;
    case ENTRY_CURSOR_UNDERLINE:
        /* An underline in cursor_colors' first color, blinking every third cursor_blink_count. */
        cursor_char[0] = buf[text_entry_cursor];
        buf[text_entry_cursor] = 0;
        cursor_x = control_table[c].x1 + Get_String_Width(buf);
        buf[text_entry_cursor] = cursor_char[0];
        if (cursor_char[0] == 0) cursor_char[0] = ' ';
        char_width = Get_String_Width(cursor_char);
        count = cursor_blink_count % 3;
        if (count == 0 && cursor_shown == 0) {
            cursor_shown = 1;
        } else if (count == 0 && cursor_shown == 1) {
            cursor_shown = 0;
        }
        cursor_y = control_table[c].y1 + bottom;
        if (cursor_shown != 0) {
            VGA_Draw_Line(cursor_x, cursor_y + 1, cursor_x + char_width + 1, cursor_y + 1, cursor_colors[0]);
        }
        break;
    default:
        break;
    }
    Set_Font(control_table[c].font, control_table[c].color_set, control_table[c].color_set_2);
    Toggle_Color_Block_1();
    Draw_String(control_table[control].x1, control_table[control].y1, buf);
    Apply_Palette();
    Draw_Controls_And_Flip();
    Wait_Ticks_After_Mark(redraw_ticks);
}

/* Adds a text entry control for `text`, width wide and a line of the current font high, edited
   in place (Edit_Text_Entry) when picked. Returns its index. */
int far Add_Text_Entry(int x, int y, int width, char *text, int max_len, int background, int right_align,
                  int cursor_style, char *cursor_colors, char *key, int help_entry)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].font = Get_Current_Font();
    control_table[control_count].color_set = Get_Font_Color_Set_0();
    control_table[control_count].color_set_2 = Get_Font_Color_Set_1();
    control_table[control_count].x2 = x + width;
    control_table[control_count].y2 = y + Get_Font_Height();
    control_table[control_count].u.text_entry.max_len = max_len;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].u.text_entry.text = text;
    control_table[control_count].u.text_entry.background = background;
    control_table[control_count].u.text_entry.right_align = right_align;
    control_table[control_count].u.text_entry.cursor_style = cursor_style;
    control_table[control_count].u.text_entry.cursor_colors = cursor_colors;
    control_table[control_count].type = CONTROL_TEXT_ENTRY;
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a text field control for `text`, typed into while picked (Get_Mouse_Input), with no key.
   Returns its index. The save slots (LOADSAVE.C) pass no font_style, so GLOBALS.H lists no parameters. */
int far Add_Text_Field(int x, int y, int width, char *text, int max_len, int background, int active_picture,
                  int help_entry, int font_style)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].font = Get_Current_Font();
    control_table[control_count].color_set = Get_Font_Color_Set_0();
    control_table[control_count].color_set_2 = Get_Font_Color_Set_1();
    control_table[control_count].x2 = x + width;
    control_table[control_count].y2 = y + Get_Font_Height();
    control_table[control_count].u.text_field.max_len = max_len;
    control_table[control_count].hotkey = 0;
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].u.text_field.text = text;
    control_table[control_count].u.text_field.active_picture = active_picture;
    control_table[control_count].u.text_field.background = background;
    control_table[control_count].u.text_field.font_style = font_style;
    control_table[control_count].type = CONTROL_TEXT_FIELD;
    control_count = control_count + 1;
    return control_count - 1;
}

/* Moves the bottom edge of control `control` up one pixel. */
void far Unused_Shorten_Control(int control)
{
    control_table[control].y2 = control_table[control].y2 - 1;
}

/* Adds a list entry control for the string at `text`, shown selected (boxed by Draw_Rectangle_Effect
   with the highlight arguments) while the int at `selection` holds `value`. Returns its index. */
int far Add_List_Entry(int x, int y, int width, char *text, int enabled, int *selection, int value, int highlight_mode,
                  int highlight_arg1, int highlight_arg2, int highlight_arg3, int highlight_arg4, char *key,
                  int help_entry)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y - 1;
    control_table[control_count].font = Get_Current_Font();
    control_table[control_count].color_set = Get_Font_Color_Set_0();
    control_table[control_count].color_set_2 = Get_Font_Color_Set_1();
    control_table[control_count].x2 = x + width;
    control_table[control_count].y2 = y + Get_Font_Height() + 1;
    control_table[control_count].u.list_entry.value = value;
    control_table[control_count].hotkey = *key;
    control_table[control_count].enabled = enabled;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].u.list_entry.text = text;
    control_table[control_count].u.list_entry.selection = selection;
    control_table[control_count].highlight_mode = highlight_mode;
    control_table[control_count].u.list_entry.highlight_arg1 = highlight_arg1;
    control_table[control_count].u.list_entry.highlight_arg2 = highlight_arg2;
    control_table[control_count].u.list_entry.highlight_arg3 = highlight_arg3;
    control_table[control_count].u.list_entry.highlight_arg4 = highlight_arg4;
    control_table[control_count].type = CONTROL_LIST_ENTRY;
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a key string control: off screen, picked by typing the keys of `keys` (such as "RVL") in turn;
   it starts at the first key. Returns its index. */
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
    control_table[control_count].type = CONTROL_KEY_STRING;
    control_table[control_count].help_entry = HELP_NONE;
    control_table[control_count].u.key_string.keys = keys;
    control_table[control_count].u.key_string.typed = 0;
    control_table[control_count].u.key_string.length = len;
    control_table[control_count].hotkey = buf[0];
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a picture area control: a click area at x, y the size of `picture`, which it does not
   draw, also picked by the key *key. Returns its index. */
int far Add_Picture_Area(int x, int y, int picture, char *key, int help_entry)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].x2 = control_table[control_count].x1 + Get_Bitmap_Width(picture);
    control_table[control_count].y2 = control_table[control_count].y1 + Get_Bitmap_Height(picture);
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].u.picture_area.picture = picture;
    control_table[control_count].type = CONTROL_PICTURE_AREA;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}

/* Add_Picture_Area with the area clipped to the clip window; CONTROL_OUTSIDE, and no control, if the
   picture lies wholly outside it. */
int far Unused_Add_Clipped_Picture_Area(int x, int y, int picture, char *key, int help_entry)
{
    int x2;
    int y2;

    x2 = x + Get_Bitmap_Width(picture);
    y2 = y + Get_Bitmap_Height(picture);
    if (x2 < clip_left || x > clip_right) {
        return CONTROL_OUTSIDE;
    }
    if (y2 < clip_top || y > clip_bottom) {
        return CONTROL_OUTSIDE;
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
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].u.picture_area.picture = picture;
    control_table[control_count].type = CONTROL_PICTURE_AREA;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}

/* Sets how far a pressed button's text is drawn from its center. */
void far Set_Pressed_Text_Offset(int x_offset, int y_offset)
{
    pressed_text_x_offset = x_offset;
    pressed_text_y_offset = y_offset;
}

/* Fills in the next control, without adding it, as a button at x, y: the size of `picture` (its first
   frame drawn up, its second pressed), with `label` centered on it in the current font. */
void far Init_Button_Control(int x, int y, char *label, int picture, char *key, int help_entry)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].u.button.label = label;
    control_table[control_count].x2 = control_table[control_count].x1 + Get_Bitmap_Width(picture) - 1;
    control_table[control_count].y2 = control_table[control_count].y1 + Get_Bitmap_Height(picture) - 1;
    control_table[control_count].font = Get_Current_Font();
    control_table[control_count].color_set = Get_Font_Color_Set_0();
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].u.button.picture = picture;
    control_table[control_count].u.button.full_frames = Get_Picture_Full_Frames_Flag(picture);
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
}

/* Adds a button, drawn pressed while it is highlighted. Returns its index. */
int far Add_Button(int x, int y, char *label, int picture, char *key, int help_entry)
{
    Init_Button_Control(x, y, label, picture, key, help_entry);
    control_table[control_count].type = CONTROL_BUTTON;
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a toggle button: picking it flips the int at address `variable` between 0 and 1, and it
   is drawn pressed while that is nonzero. Returns its index. */
int far Unused_Add_Toggle_Button(int x, int y, char *label, int picture, int *variable, char *key, int help_entry)
{
    Init_Button_Control(x, y, label, picture, key, help_entry);
    control_table[control_count].type = CONTROL_TOGGLE;
    control_table[control_count].u.button.variable = variable;
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a latching button: picking it sets the int at address `variable` to 1; while that is
   nonzero it is drawn pressed and picking it does nothing. Returns its index. */
int far Add_Latching_Button(int x, int y, char *label, int picture, int *variable, char *key, int help_entry)
{
    Init_Button_Control(x, y, label, picture, key, help_entry);
    control_table[control_count].type = CONTROL_LATCHING;
    control_table[control_count].u.button.variable = variable;
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a radio button: highlighting it stores `value` in the int at address `variable`, and
   it is drawn pressed while that holds its value. Returns its index. */
int far Unused_Add_Radio_Button(int x, int y, char *label, int picture, int *variable, int value, char *key,
    int help_entry)
{
    Init_Button_Control(x, y, label, picture, key, help_entry);
    control_table[control_count].type = CONTROL_RADIO;
    control_table[control_count].u.button.variable = variable;
    control_table[control_count].u.button.value = value;
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a click area control over the rectangle (x1, y1)-(x2, y2), also picked by the key *key,
   with HELP.LBX record help_entry (-1 for none). Returns its index. A key of "" is none; the screens
   that pass -1 for it, here or to Add_Button, get the last byte of the data segment as the key. */
int far Add_Click_Area(int x1, int y1, int x2, int y2, char *key, int help_entry)
{
    control_table[control_count].x1 = x1;
    control_table[control_count].y1 = y1;
    control_table[control_count].x2 = x2;
    control_table[control_count].y2 = y2;
    control_table[control_count].type = CONTROL_CLICK_AREA;
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}

/* Add_Click_Area with the rectangle clipped to the clip window; CONTROL_OUTSIDE, and no control, if it lies
   wholly outside. */
int far Unused_Add_Clipped_Click_Area(int x1, int y1, int x2, int y2, char *key, int help_entry)
{
    if (x2 < clip_left || x1 > clip_right) {
        return CONTROL_OUTSIDE;
    }
    if (y2 < clip_top || y1 > clip_bottom) {
        return CONTROL_OUTSIDE;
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
    control_table[control_count].type = CONTROL_CLICK_AREA;
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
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
    control_table[control_count].type = CONTROL_CLICK_AREA;
    control_table[control_count].help_entry = HELP_NONE;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a click area over (x1, y1)-(x2, y2) that, when picked, stores value in the int at address
   `variable` and makes Get_Input return return_value rather than its index. Returns its index. */
int far Add_Set_Value_Area(int return_value, int *variable, int value, int x1, int y1, int x2, int y2, char *key,
                  int help_entry)
{
    control_table[control_count].x1 = x1;
    control_table[control_count].y1 = y1;
    control_table[control_count].x2 = x2;
    control_table[control_count].y2 = y2;
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].type = CONTROL_SET_VALUE_AREA;
    control_table[control_count].u.set_value.value = value;
    control_table[control_count].u.set_value.return_value = return_value;
    control_table[control_count].u.set_value.variable = variable;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a grid control of cols x rows cells, each cell_width x cell_height, at x, y; a click stores the
   cell's column and row at *col and *row. Returns the control's index. */
int far Add_Grid_Control(int x, int y, int cell_width, int cell_height, int cols, int rows, int *col, int *row,
                  int help_entry)
{
    control_table[control_count].x1 = x;
    control_table[control_count].y1 = y;
    control_table[control_count].x2 = x + cell_width * cols - 1;
    control_table[control_count].y2 = y + cell_height * rows - 1;
    control_table[control_count].help_entry = help_entry;
    control_table[control_count].type = CONTROL_GRID;
    control_table[control_count].u.grid.cell_width = cell_width;
    control_table[control_count].u.grid.cell_height = cell_height;
    control_table[control_count].hotkey = 0;
    control_table[control_count].u.grid.col = col;
    control_table[control_count].u.grid.row = row;
    /* Upper-cases the (zero) hotkey as the routines adding other controls do. */
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}

/* Adds a slider control for the int *value in the data segment (Add_Far_Slider_Control with segment 0).
   Returns its control index only as Add_Far_Slider_Control leaves it in AX: the return was forgotten. */
int far Add_Slider_Control(int x, int y, int range_min, int range_max, int min_value, int max_value, int w,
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
    control_table[control_count].u.slider.min_value = min_value;
    control_table[control_count].u.slider.max_value = max_value;
    control_table[control_count].u.slider.range_min = range_min;
    control_table[control_count].u.slider.range_max = range_max;
    control_table[control_count].help_entry = help_entry;
    if (w > h) {
        control_table[control_count].u.slider.vertical = 0;
    } else {
        control_table[control_count].u.slider.vertical = 1;
    }
    control_table[control_count].type = CONTROL_SLIDER;
    control_table[control_count].u.slider.value_seg = value_seg;
    control_table[control_count].u.slider.value = value;
    control_table[control_count].hotkey = *key;
    if (control_table[control_count].hotkey > 'a' - 1 && control_table[control_count].hotkey < 'z' + 1) {
        control_table[control_count].hotkey -= 32;
    }
    control_count = control_count + 1;
    return control_count - 1;
}

/* Sets the slider control's value from the pointer: its place along the slider (left to right, or bottom
   to top) scaled to the slider's range, kept within its minimum and maximum. */
void far Set_Slider_From_Pointer(int control)
{
    int length;
    int value;
    int value_seg;
    int *value_offset;
    long scaled;
    int pointer;

    if (control_table[control].u.slider.vertical == 0) {
        length = control_table[control].x2 - control_table[control].x1;
        pointer = Get_Pointer_X() + cursor_hotspot;
        scaled = (pointer - control_table[control].x1)
            * (long)(control_table[control].u.slider.range_max - control_table[control].u.slider.range_min)
                / length;
        if (control_table[control].x2 <= pointer) {
            value = control_table[control].u.slider.range_max;
        } else if (control_table[control].x1 >= pointer) {
            value = control_table[control].u.slider.range_min;
        } else {
            value = control_table[control].u.slider.range_min + scaled;
        }
    } else {
        length = control_table[control].y2 - control_table[control].y1;
        pointer = Get_Pointer_Y() + cursor_hotspot;
        scaled = (control_table[control].y2 - pointer)
            * (long)(control_table[control].u.slider.range_max - control_table[control].u.slider.range_min)
                / length;
        if (control_table[control].y2 <= pointer) {
            value = control_table[control].u.slider.range_min;
        } else if (control_table[control].y1 >= pointer) {
            value = control_table[control].u.slider.range_max;
        } else {
            /* LATENT BUG: a vertical slider whose range does not start at 0 would set too low a value.
               This leaves out the range's start range_min, unlike the horizontal case; the game's
               only vertical sliders, the magic screen's power distribution staffs, start at 0. */
            value = scaled;
        }
    }
    if (control_table[control].u.slider.min_value > value) {
        value = control_table[control].u.slider.min_value;
    }
    if (control_table[control].u.slider.max_value < value) {
        value = control_table[control].u.slider.max_value;
    }
    value_seg = control_table[control].u.slider.value_seg;
    value_offset = control_table[control].u.slider.value;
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
   its maximum. */
void far Raise_Slider_Value(int n)
{
    int percent;
    int range;
    int value;
    int value_seg;
    int *value_off;
    long step;

    value_seg = control_table[n].u.slider.value_seg;
    value_off = control_table[n].u.slider.value;
    /* Assembly: far accesses that save ES, this read and the write below (ASSEMBLY.md). */
    asm push es
    asm mov cx, value_seg
    asm mov bx, value_off
    asm mov es, cx
    asm mov ax, word ptr es:[bx]
    asm mov value, ax
    asm pop es
    range = control_table[n].u.slider.range_max - control_table[n].u.slider.range_min;
    percent = (int)((value - control_table[n].u.slider.range_min) * 100L / range);
    percent += 5;
    if (percent > 100) {
        value = control_table[n].u.slider.max_value;
    } else {
        step = percent * (long)range / 100;
        value = control_table[n].u.slider.range_min + (int)step;
    }
    if (control_table[n].u.slider.max_value < value) {
        value = control_table[n].u.slider.max_value;
    }
    asm push es
    asm mov ax, value
    asm mov cx, value_seg
    asm mov bx, value_off
    asm mov es, cx
    asm mov word ptr es:[bx], ax
    asm pop es
}

/* The '-' key on slider control n: lowers its value by 5 percent of the slider's range, not below
   its minimum. */
void far Lower_Slider_Value(int n)
{
    int percent;
    int range;
    int value;
    int value_seg;
    int *value_off;
    long step;

    value_seg = control_table[n].u.slider.value_seg;
    value_off = control_table[n].u.slider.value;
    /* Assembly: far accesses that save ES, this read and the write below (ASSEMBLY.md). */
    asm push es
    asm mov cx, value_seg
    asm mov bx, value_off
    asm mov es, cx
    asm mov ax, word ptr es:[bx]
    asm mov value, ax
    asm pop es
    range = control_table[n].u.slider.range_max - control_table[n].u.slider.range_min;
    percent = (int)((value - control_table[n].u.slider.range_min) * 100L / range);
    percent -= 5;
    if (percent < 0) {
        value = control_table[n].u.slider.min_value;
    } else {
        step = percent * (long)range / 100;
        value = control_table[n].u.slider.range_min + (int)step;
    }
    if (control_table[n].u.slider.min_value > value) {
        value = control_table[n].u.slider.min_value;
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

/* Sets list_color_set_1, the list entries' color set for color block 1 (Set_Font's color_set_1),
   to color_set if it is 1 to 14, else to 0. Nothing calls it. */
void far Unused_Set_List_Color_Set_1(int color_set)
{
    if (color_set > 0 && color_set < 15) {
        list_color_set_1 = color_set;
    } else {
        list_color_set_1 = 0;
    }
}

/*
 * Runs a scrolling list: shows `rows` of the list's entries (strings `stride` bytes apart at `list`, ended
 * by an empty one; `selectable` flags each, 0 for all) under the title, with page up and page down buttons,
 * scrolling a line when the keys step past either end, until an entry is picked or Esc. Keeps the
 * highlighted entry at *selection; returns the picked entry, or -1 for Esc with *selection restored.
 * Nothing calls it.
 */
int far Unused_Run_Scrolling_List(int x, int y, int width, char *title, char *list, int stride, int *selection,
                  int *selectable, int rows, int up_x, int up_y, int up_picture, int down_x, int down_y,
                  int down_picture, int highlight_mode, int highlight_arg1, int highlight_arg2,
                  int highlight_arg3, int highlight_arg4, int help_entry)
{
    int done;
    int count;            /* first nonzero once a selectable entry is found, then the entries */
    int line_height;
    int font_height;
    int entry_y;
    int top;              /* the first entry shown */
    int title_control;
    char *entry;
    int picked;           /* first the first selectable entry, then the control picked */
    int page_copied;
    int hovered;
    int title_selection;  /* 0, never the title's value 1: the title never shows selected */
    int unused_right;
    int row;
    int up_button;
    int down_button;
    int title_color_set;
    int enabled;
    int entry_color_set;
    int old_selection;
    int shown;            /* the entries shown; while scrolling down, the entry below them */
    int at_top;           /* latches the page up button while the list is at its top */
    int at_bottom;        /* and the page down button while at its bottom */
    char first_chars[6];
    int i;

    list_active = 1;
    list_scrolls = 1;
    list_scroll = 0;
    title_color_set = Get_Font_Color_Set_2();
    entry_color_set = Get_Font_Color_Set_1();
    Set_Input_Delay(1);
    Clear_Controls();
    unused_right = x + width;
    font_height = Get_Font_Height();
    line_height = font_height + Get_Font_Line_Spacing();
    done = 0;
    i = 0;
    count = 0;
    entry = list;
    entry_y = y + line_height;
    picked = 0;
    row = 0;
    while (done == 0) {
        Near_Copy(first_chars, entry, 2);
        if (first_chars[0] != 0) {
            if (count == 0 && (selectable[i] != 0 || selectable == 0)) {
                picked = i;
                count = 1;
            }
            i++;
        } else {
            done = 1;
        }
        entry += stride;
    }
    count = i;
    i = 0;
    if (*selection >= 0 && *selection < count) i = *selection;
    if (i + rows > count) {
        i = count - rows;
        if (i < 0) i = 0;
    }
    top = i;
    entry = list + i * stride;
    for (row = 0; i < count && row < rows; i++, row++) {
        if (selectable == 0) enabled = 1;
        else enabled = selectable[i];
        Add_List_Entry(x, entry_y, width, entry, enabled, selection, i, highlight_mode,
                       highlight_arg1, highlight_arg2, highlight_arg3, highlight_arg4, "", help_entry);
        entry_y += line_height;
        entry += stride;
    }
    shown = row;
    if (*selection < 0 || *selection >= count) {
        /* LATENT BUG: a scrolling list shown with no entry selected would select its top entry shown,
           selectable or not, and none when its first selectable entry is entry 0. This sets *selection to
           top where Run_List_Menu takes the first selectable entry, and tests picked > 0 though picked
           starts at 0, not -1; nothing calls Unused_Run_Scrolling_List. */
        if (picked > 0 && picked < count) *selection = top;
        else *selection = -1;
    }
    Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), title_color_set);
    title_selection = 0;
    title_control = Add_List_Entry(x, y, width, title, 0, &title_selection, 1, 0, 0, 0, 0, 0, "",
                                   list_title_help_entry);
    if (top == 0) at_top = 1;
    else at_top = 0;
    if (i >= count) at_bottom = 1;
    else at_bottom = 0;
    up_button = Add_Latching_Button(up_x, up_y, "", up_picture, &at_top, HOTKEY_PGUP, -1);
    down_button = Add_Latching_Button(down_x, down_y, "", down_picture, &at_bottom, HOTKEY_PGDN, -1);
    done = 0;
    page_copied = 0;
    picked = 0;
    old_selection = *selection;
    while (done == 0) {
        Mark_Time();
        picked = Get_Input();
        if (picked < 0 || (picked > 0 && picked < up_button)) done = 1;
        if ((picked > 0 && picked < up_button && control_table[picked].enabled == 0) || picked == title_control) {
            done = 0;
        }
        if (picked == up_button) {
            /* a page up */
            Clear_Controls();
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), entry_color_set);
            i = top - rows;
            if (i < 0) i = 0;
            top = i;
            *selection = -1;
            if (selectable[i] != 0 || selectable == 0) {
                *selection = top;
            } else {
                for (; i < top + rows; i++) {
                    if (selectable[i] != 0 || selectable == 0) {
                        *selection = i;
                        break;
                    }
                }
            }
            i = top;
            entry = list + i * stride;
            row = 0;
            entry_y = y + line_height;
            for (; i < count && row < rows; i++, row++) {
                if (selectable == 0) enabled = 1;
                else enabled = selectable[i];
                Add_List_Entry(x, entry_y, width, entry, enabled, selection, i, highlight_mode,
                               highlight_arg1, highlight_arg2, highlight_arg3, highlight_arg4, "", help_entry);
                entry_y += line_height;
                entry += stride;
            }
            shown = row;
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), title_color_set);
            title_selection = 0;
            Add_List_Entry(x, y, width, title, 0, &title_selection, 1, 0, 0, 0, 0, 0, "",
                           list_title_help_entry);
            if (top == 0) at_top = 1;
            else at_top = 0;
            if (i >= count) at_bottom = 1;
            else at_bottom = 0;
            up_button = Add_Latching_Button(up_x, up_y, "", up_picture, &at_top, HOTKEY_PGUP, -1);
            down_button = Add_Latching_Button(down_x, down_y, "", down_picture, &at_bottom, HOTKEY_PGDN, -1);
        } else if (picked == down_button) {
            /* a page down */
            Clear_Controls();
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), entry_color_set);
            i = top + rows;
            if (i + rows > count) {
                i = count - rows;
                if (i < 0) i = 0;
            }
            if (i >= count) i = top;
            top = i;
            *selection = -1;
            if (selectable[top] != 0 || selectable == 0) {
                *selection = top;
            } else {
                for (; i < top + rows; i++) {
                    if (selectable[i] != 0 || selectable == 0) {
                        *selection = i;
                        break;
                    }
                }
            }
            row = 0;
            i = top;
            entry = list + i * stride;
            entry_y = y + line_height;
            for (; i < count && row < rows; i++, row++) {
                if (selectable == 0) enabled = 1;
                else enabled = selectable[i];
                Add_List_Entry(x, entry_y, width, entry, enabled, selection, i, highlight_mode,
                               highlight_arg1, highlight_arg2, highlight_arg3, highlight_arg4, "", help_entry);
                entry_y += line_height;
                entry += stride;
            }
            shown = row;
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), title_color_set);
            title_selection = 0;
            Add_List_Entry(x, y, width, title, 0, &title_selection, 1, 0, 0, 0, 0, 0, "",
                           list_title_help_entry);
            if (top == 0) at_top = 1;
            else at_top = 0;
            if (i >= count) at_bottom = 1;
            else at_bottom = 0;
            up_button = Add_Latching_Button(up_x, up_y, "", up_picture, &at_top, HOTKEY_PGUP, -1);
            down_button = Add_Latching_Button(down_x, down_y, "", down_picture, &at_bottom, HOTKEY_PGDN, -1);
        }
        if (list_hover_selects != 0) {
            hovered = Get_Hovered_Control();
            if (hovered > 0) *selection = control_table[hovered].u.list_entry.value;
        }
        if (list_scroll == 1) {
            /* the keys stepped past the bottom: down to the next selectable entry, selecting it */
            Clear_Controls();
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), entry_color_set);
            i = top + 1;
            /* LATENT BUG: a scrolling list with no selectable flags (selectable 0) would hang at the first
               line it scrolls down. The "|| selectable == 0" keeps this loop going for ever; nothing calls
               Unused_Run_Scrolling_List. */
            for (shown = top + rows; (selectable[shown] == 0 && shown < count) || selectable == 0; i++, shown++) {
            }
            if (shown >= count) i = top;
            if (i + rows > count) {
                i = count - rows;
                if (i < 0) i = 0;
            }
            top = i;
            entry = list + i * stride;
            row = 0;
            entry_y = y + line_height;
            for (; i < count && row < rows; i++, row++) {
                if (selectable == 0) enabled = 1;
                else enabled = selectable[i];
                Add_List_Entry(x, entry_y, width, entry, enabled, selection, i, highlight_mode,
                               highlight_arg1, highlight_arg2, highlight_arg3, highlight_arg4, "", help_entry);
                entry_y += line_height;
                entry += stride;
            }
            shown = row;
            if (selectable[i - 1] != 0 || selectable == 0) {
                /* select the bottom entry shown */
                *control_table[shown].u.list_entry.selection = control_table[shown].u.list_entry.value;
            }
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), title_color_set);
            title_selection = 0;
            Add_List_Entry(x, y, width, title, 0, &title_selection, 1, 0, 0, 0, 0, 0, "",
                           list_title_help_entry);
            if (top == 0) at_top = 1;
            else at_top = 0;
            if (i >= count) at_bottom = 1;
            else at_bottom = 0;
            up_button = Add_Latching_Button(up_x, up_y, "", up_picture, &at_top, HOTKEY_PGUP, -1);
            down_button = Add_Latching_Button(down_x, down_y, "", down_picture, &at_bottom, HOTKEY_PGDN, -1);
        }
        if (list_scroll == -1) {
            /* the keys stepped past the top: up to the previous selectable entry, selecting it */
            Clear_Controls();
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), entry_color_set);
            i = top - 1;
            if (i < 0) i = 0;
            /* LATENT BUG: a scrolling list with no selectable flags (selectable 0) would hang at the first
               line it scrolls up. The "|| selectable == 0" keeps this loop going for ever; nothing calls
               Unused_Run_Scrolling_List. */
            for (; (selectable[i] == 0 && i > 0) || selectable == 0; i--) {
            }
            top = i;
            entry = list + i * stride;
            row = 0;
            entry_y = y + line_height;
            for (; i < count && row < rows; i++, row++) {
                if (selectable == 0) enabled = 1;
                else enabled = selectable[i];
                Add_List_Entry(x, entry_y, width, entry, enabled, selection, i, highlight_mode,
                               highlight_arg1, highlight_arg2, highlight_arg3, highlight_arg4, "", help_entry);
                entry_y += line_height;
                entry += stride;
            }
            shown = row;
            *selection = control_table[1].u.list_entry.value;
            Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), title_color_set);
            title_selection = 0;
            Add_List_Entry(x, y, width, title, 0, &title_selection, 1, 0, 0, 0, 0, 0, "",
                           list_title_help_entry);
            if (top == 0) at_top = 1;
            else at_top = 0;
            if (i >= count) at_bottom = 1;
            else at_bottom = 0;
            up_button = Add_Latching_Button(up_x, up_y, "", up_picture, &at_top, HOTKEY_PGUP, -1);
            down_button = Add_Latching_Button(down_x, down_y, "", down_picture, &at_bottom, HOTKEY_PGDN, -1);
        }
        list_scroll = 0;
        Call_Redraw_Routine();
        Apply_Palette();
        Draw_Controls_And_Flip();
        if (page_copied == 0) {
            Copy_Shown_Page_To_Back_Page();
            page_copied = 1;
        }
        Wait_Ticks_After_Mark(redraw_ticks);
    }
    Clear_Controls();
    list_active = 0;
    list_hover_selects = 1;
    list_scrolls = 0;
    Take_Click();
    Take_Click_Point();
    if (picked < 0) {
        *selection = old_selection;
        return -1;
    }
    /* the list entries are controls 1 on */
    return picked + top - 1;
}

/*
 * Runs a list menu: shows every entry of the list (strings `stride` bytes apart at `list`, ended by an
 * empty one; `selectable` flags each, 0 for all) under the title until a selectable entry is picked or
 * Esc. Keeps the highlighted entry at *selection; returns the picked entry, or -1 for Esc.
 */
int far Run_List_Menu(int x, int y, int width, char *title, char *list, int stride, int *selection,
                  int *selectable, int highlight_mode, int highlight_arg1, int highlight_arg2,
                  int highlight_arg3, int highlight_arg4, int help_entry)
{
    int done;
    int i;
    int count;            /* first nonzero once a selectable entry is found, then the entries */
    int line_height;
    int font_height;
    int entry_y;
    int unused_right;
    int title_control;
    char *entry;
    int page_copied;
    int hovered;
    int title_selection;  /* 0, never the title's value 1: the title never shows selected */
    int enabled;
    char first_chars[6];
    int picked;           /* first the first selectable entry, then the control picked */

    list_active = 1;
    Set_Input_Delay(1);
    Clear_Controls();
    unused_right = x + width;
    font_height = Get_Font_Height();
    line_height = font_height + Get_Font_Line_Spacing();
    done = 0;
    i = 0;
    count = 0;
    entry = list;
    entry_y = y;
    picked = -1;
    while (done == 0) {
        Near_Copy(first_chars, entry, 2);
        if (first_chars[0] != 0) {
            if (count == 0 && (selectable[i] != 0 || selectable == 0)) {
                picked = i;
                count = 1;
            }
            entry_y += line_height;
            if (selectable == 0) enabled = 1;
            else enabled = selectable[i];
            Add_List_Entry(x, entry_y, width, entry, enabled, selection, i, highlight_mode,
                           highlight_arg1, highlight_arg2, highlight_arg3, highlight_arg4, "", help_entry);
            i++;
        } else {
            done = 1;
        }
        entry += stride;
    }
    count = i;
    Set_Font(Get_Current_Font(), Get_Font_Color_Set_0(), Get_Font_Color_Set_2());
    title_selection = 0;
    title_control = Add_List_Entry(x, y, width, title, 0, &title_selection, 1, 0, 0, 0, 0, 0, "",
                                   list_title_help_entry);
    if (*selection < 0 || *selection >= count || *selection < picked) {
        /* the first selectable entry: its control's value (the list entries are controls 1 on) */
        if (picked >= 0 && picked < count) *selection = control_table[picked + 1].u.list_entry.value;
        else *selection = -1;
    }
    done = 0;
    page_copied = 0;
    picked = 0;
    while (done == 0) {
        Mark_Time();
        picked = Get_Input();
        if (picked != 0) done = 1;
        if ((picked > 0 && selectable[picked - 1] == 0 && selectable != 0) || picked == title_control) {
            done = 0;
        }
        if (done != 0) break;
        Call_Redraw_Routine();
        if (list_hover_selects != 0) {
            hovered = Get_Hovered_Control();
            if (hovered > 0) *selection = control_table[hovered].u.list_entry.value;
        }
        Apply_Palette();
        Draw_Controls_And_Flip();
        if (page_copied == 0) {
            Copy_Shown_Page_To_Back_Page();
            page_copied = 1;
        }
        Wait_Ticks_After_Mark(redraw_ticks);
    }
    Clear_Controls();
    list_active = 0;
    list_hover_selects = 1;
    Take_Click();
    Take_Click_Point();
    if (picked < 0) return -1;
    return picked - 1;
}

/* Stops the next list (Run_List_Menu, Unused_Run_Scrolling_List) selecting the entry under the pointer, by
   clearing list_hover_selects, which the list sets again as it ends. Nothing calls it. */
void far Unused_Disable_List_Hover_Select(void)
{
    list_hover_selects = 0;
}

/* The up and down keys, diagonals too, in a list (Move_To_Control_In_Direction): steps to the next
   (direction 1, down) or previous (-1, up) selectable list entry from the one under the pointer (or
   from the list's selection), wrapping round, or, for a scrolling list (list_scrolls), asks it to
   scroll at an end (list_scroll 1 or -1); moves the pointer to the entry and selects it, unless the
   pointer is there already, and returns it (0 for none). */
int far Move_To_Adjacent_List_Entry(int direction)
{
    int i;
    int from_control;
    int j;

    from_control = Get_Hovered_Control();
    i = from_control;
    if (from_control != 0) {
        if (direction == 1) {
            while ((i++, control_count - 1) > i && control_table[i].type == CONTROL_LIST_ENTRY) {
                if (control_table[i].enabled != 0) break;
            }
            if (i >= control_count - 1 || control_table[i].type != CONTROL_LIST_ENTRY) {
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
            for (; control_table[i].type != CONTROL_LIST_ENTRY && i > 0; i--) ;
            for (; i > 0; i--) {
                if (control_table[i].enabled != 0) break;
            }
            if (i <= 0) {
                if (list_scrolls != 0) {
                    list_scroll = -1;
                    i = 1;
                } else {
                    i = control_count - 2;
                    for (; control_table[i].type != CONTROL_LIST_ENTRY && i > 0; i--) ;
                    for (; control_table[i].enabled == 0 && i > 0; i--) ;
                    if (i == 0) i = from_control;
                }
            }
        }
    } else if (*control_table[1].u.list_entry.selection >= 0) {
        /* Not over the list: start from the entry of its selection (entries follow control 0).
           LATENT BUG: in a scrolling list scrolled down, the up and down keys with the pointer off the list
           would step from the wrong entry, or from the first. The selected entry's control there is the
           selection less the top entry shown, plus 1, not the selection plus 1; nothing calls
           Unused_Run_Scrolling_List. */
        from_control = *control_table[1].u.list_entry.selection + 1;
        if (from_control < 0 || from_control > control_count - 1) from_control = 0;
        i = from_control;
        if (direction == 1) {
            while ((i++, control_count - 1) > i && control_table[i].type == CONTROL_LIST_ENTRY) {
                if (control_table[i].enabled != 0) break;
            }
            if ((i >= control_count || control_table[i].type != CONTROL_LIST_ENTRY) && list_scrolls != 0) {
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
            *control_table[i].u.list_entry.selection = control_table[i].u.list_entry.value;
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

/* Returns the number of entries in the control table, entry 0 included: the index the next control
   added gets. */
int far Get_Control_Count(void)
{
    return control_count;
}

/* At start-up, sets up the screens' controls: allocates the control table and takes input from the
   mouse (input_mode 1, if a mouse driver is found) or from the keyboard alone (0 or 2). */
void far Init_Input(int input_mode)
{
    /* 0x165 paragraphs: room for 150 controls */
    control_table = Segment_To_Far_Pointer(Allocate_Far_Space(0x165));
    switch (input_mode) {
    case INPUT_KEYBOARD:
        Assume_Mouse();
        mouse_input = 0;
        keyboard_pointer_x = 158;
        keyboard_pointer_y = 100;
        Set_Pointer_Position(158, 100);
        break;
    case INPUT_MOUSE:
        Set_Mouse_Regions(1, &mouse_setup_region);
        mouse_input = Init_Mouse();
        if (mouse_input == 0) {
            /* no mouse driver: the keyboard */
            Assume_Mouse();
            keyboard_pointer_x = 158;
            keyboard_pointer_y = 100;
            Set_Pointer_Position(158, 100);
        } else {
            mouse_input = 1;
        }
        break;
    case INPUT_KEYBOARD_2:
        Assume_Mouse();
        mouse_input = 0;
        keyboard_pointer_x = 158;
        keyboard_pointer_y = 100;
        Set_Pointer_Position(158, 100);
        break;
    default:
        break;
    }
    Save_Under_Cursor_Always(158, 100);
    input_delay = 0;
    highlighted_control = -1;
    cancel_disabled = 0;
    Clear_Controls();
}

/* Reads one input on the screen's controls, the mouse's (Get_Mouse_Input) or else the keyboard's (Get_Keyboard_Input),
   and draws on the back page again. Returns the control picked, -1 for Esc, and 0 for none, also while
   input_delay counts down or no control is set up. */
int far Get_Input(void)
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
        result = Get_Mouse_Input();
    } else {
        result = Get_Keyboard_Input();
    }
    Set_Draw_To_Back_Page();
    return result;
}

/* Makes Get_Input skip input for its next `delay` calls and drops any pending click, so a click that
   opened a screen does not act on it too. */
void far Set_Input_Delay(int delay)
{
    input_delay = delay;
    Take_Click();
    Take_Click_Point();
}

/* Returns input_delay, the calls to Get_Input left before it reads input again. Nothing calls it. */
int far Unused_Get_Input_Delay(void)
{
    return input_delay;
}

/* Makes list entry control n unselectable; other kinds of control are left alone. Nothing calls it. */
void far Unused_Disable_List_Entry(int n)
{
    if (control_table[n].type == CONTROL_LIST_ENTRY) control_table[n].enabled = 0;
}

/* Makes list entry control n selectable again; other kinds of control are left alone. Nothing calls it. */
void far Unused_Enable_List_Entry(int n)
{
    if (control_table[n].type == CONTROL_LIST_ENTRY) control_table[n].enabled = 1;
}

/* Draws the screen's controls on the back page, each by its type (the highlighted one by Set_Control_Highlight),
   keeping sliders' values in range and blinking the text field's cursor; the debug keys ` and ~
   outline the controls and the help regions. */
void far Draw_Controls(void)
{
    int i;
    int j;
    int h;           /* half the font's height; for list entries, the whole height */
    int w;           /* list entries: half the line spacing, at least 1 */
    int value;
    int value_seg;
    int *value_off;
    int blinked;     /* the cursor turned on or off this frame */
    int old_left;
    int old_right;
    int old_top;
    int old_bottom;

    old_left = clip_left;
    old_right = clip_right;
    old_top = clip_top;
    old_bottom = clip_bottom;
    Reset_Window();
    Set_Draw_To_Back_Page();
    for (i = 1; i < control_count; i++) {
        if (highlighted_control == i && control_table[i].type != CONTROL_TEXT_ENTRY
            && control_table[i].type != CONTROL_GRID) {
            Set_Control_Highlight(i, 1);
        } else {
            switch (control_table[i].type) {
            case CONTROL_BUTTON:
                Reset_Picture_Frame(control_table[i].u.button.picture);
                Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture, 0);
                Set_Font(control_table[i].font, control_table[i].color_set);
                h = (Get_Font_Height() - 1) / 2;
                Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                    control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                    control_table[i].u.button.label);
                break;
            case CONTROL_TOGGLE:
                if (*control_table[i].u.button.variable == 0) {
                    Reset_Picture_Frame(control_table[i].u.button.picture);
                    Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture, 0);
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                        control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                        control_table[i].u.button.label);
                } else {
                    if (control_table[i].u.button.full_frames == 0) {
                        Reset_Picture_Frame(control_table[i].u.button.picture);
                        Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture, 0);
                    } else {
                        Set_Picture_Frame(control_table[i].u.button.picture, 1);
                    }
                    Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture);
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2
                            + pressed_text_x_offset,
                        control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + pressed_text_y_offset
                            - h,
                        control_table[i].u.button.label);
                }
                break;
            case CONTROL_LATCHING:
                if (*control_table[i].u.button.variable == 0) {
                    Reset_Picture_Frame(control_table[i].u.button.picture);
                    Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture, 0);
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                        control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                        control_table[i].u.button.label);
                } else {
                    if (control_table[i].u.button.full_frames == 0) {
                        Reset_Picture_Frame(control_table[i].u.button.picture);
                        Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture, 0);
                    } else {
                        Set_Picture_Frame(control_table[i].u.button.picture, 1);
                    }
                    Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture);
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2
                            + pressed_text_x_offset,
                        control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + pressed_text_y_offset
                            - h,
                        control_table[i].u.button.label);
                }
                break;
            case CONTROL_RADIO:
                if (*control_table[i].u.button.variable != control_table[i].u.button.value) {
                    Reset_Picture_Frame(control_table[i].u.button.picture);
                    Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture);
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                        control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                        control_table[i].u.button.label);
                } else {
                    if (control_table[i].u.button.full_frames == 0) {
                        Reset_Picture_Frame(control_table[i].u.button.picture);
                        Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture, 0);
                    } else {
                        Set_Picture_Frame(control_table[i].u.button.picture, 1);
                    }
                    Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture);
                    Set_Font(control_table[i].font, control_table[i].color_set);
                    h = (Get_Font_Height() - 1) / 2;
                    Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2
                            + pressed_text_x_offset,
                        control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + pressed_text_y_offset
                            - h,
                        control_table[i].u.button.label);
                }
                break;
            case CONTROL_LIST_ENTRY:
                Set_Font(control_table[i].font, control_table[i].color_set, list_color_set_1);
                w = Get_Font_Line_Spacing() / 2;
                if (w == 0) {
                    w = 1;
                }
                h = Get_Font_Height();
                if (*control_table[i].u.list_entry.selection != control_table[i].u.list_entry.value) {
                    if (control_table[i].enabled != 0) {
                        Draw_String(control_table[i].x1, control_table[i].y1 + 1, control_table[i].u.list_entry.text);
                    } else {
                        Set_Font(control_table[i].font, control_table[i].color_set_2, list_color_set_1);
                        Draw_String(control_table[i].x1, control_table[i].y1 + 1, control_table[i].u.list_entry.text);
                    }
                } else {
                    Draw_Rectangle_Effect(control_table[i].x1 - 1, control_table[i].y1 - w + 1, control_table[i].x2,
                        control_table[i].y1 + h + 1, control_table[i].highlight_mode,
                        control_table[i].u.list_entry.highlight_arg1, control_table[i].u.list_entry.highlight_arg2,
                        control_table[i].u.list_entry.highlight_arg3, control_table[i].u.list_entry.highlight_arg4);
                    Draw_String(control_table[i].x1, control_table[i].y1 + 1, control_table[i].u.list_entry.text);
                }
                break;
            case CONTROL_TEXT_ENTRY:
                if (highlighted_control != i) {
                    Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                    if (control_table[i].u.text_entry.background != 0) {
                        VGA_Fill_Rectangle(control_table[i].x1 - 1, control_table[i].y1,
                            control_table[i].x2, control_table[i].y2, control_table[i].u.text_entry.background);
                    }
                    if (control_table[i].u.text_entry.right_align == 0) {
                        Draw_String(control_table[i].x1, control_table[i].y1, control_table[i].u.text_entry.text);
                    } else {
                        Draw_String_Right(control_table[i].x2, control_table[i].y1, control_table[i].u.text_entry.text);
                    }
                }
                break;
            case CONTROL_SLIDER:
                /* keeps the slider's value within its minimum and maximum */
                value_seg = control_table[i].u.slider.value_seg;
                value_off = control_table[i].u.slider.value;
                /* Assembly: far accesses that save ES, this read and the write below (ASSEMBLY.md). */
                asm push es
                asm mov ax, value_seg
                asm mov bx, value_off
                asm mov es, ax
                asm mov ax, word ptr es:[bx]
                asm mov value, ax
                asm pop es
                if (control_table[i].u.slider.min_value > value) {
                    value = control_table[i].u.slider.min_value;
                }
                if (control_table[i].u.slider.max_value < value) {
                    value = control_table[i].u.slider.max_value;
                }
                asm push es
                asm mov ax, value
                asm mov cx, value_seg
                asm mov bx, value_off
                asm mov es, cx
                asm mov word ptr es:[bx], ax
                asm pop es
                break;
            case CONTROL_TEXT_FIELD:
                if (text_field_control != i) {
                    switch (control_table[i].u.text_field.font_style) {
                    case TEXT_FIELD_PLAIN:
                        Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case TEXT_FIELD_SHADOW_UP:
                        Set_Font_Style_Shadow_Up(control_table[i].font, control_table[i].color_set,
                            control_table[i].color_set_2);
                        break;
                    case TEXT_FIELD_SHADOW_DOWN:
                        Set_Font_Style_Shadow_Down(control_table[i].font, control_table[i].color_set,
                            control_table[i].color_set_2);
                        break;
                    default:
                        Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    }
                    if (control_table[i].u.text_field.background != 0) {
                        VGA_Fill_Rectangle(control_table[i].x1 - 1, control_table[i].y1,
                            control_table[i].x2, control_table[i].y2, control_table[i].u.text_field.background);
                    }
                    Draw_String(control_table[i].x1 + 10, control_table[i].y1, control_table[i].u.text_field.text);
                } else {
                    switch (control_table[i].u.text_field.font_style) {
                    case TEXT_FIELD_PLAIN:
                        Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    case TEXT_FIELD_SHADOW_UP:
                        Set_Font_Style_Shadow_Up(control_table[i].font, control_table[i].color_set,
                            control_table[i].color_set_2);
                        break;
                    case TEXT_FIELD_SHADOW_DOWN:
                        Set_Font_Style_Shadow_Down(control_table[i].font, control_table[i].color_set,
                            control_table[i].color_set_2);
                        break;
                    default:
                        Set_Font(control_table[i].font, control_table[i].color_set, control_table[i].color_set_2);
                        break;
                    }
                    Toggle_Color_Block_1();
                    if (control_table[i].u.text_field.background != 0) {
                        VGA_Fill_Rectangle(control_table[i].x1 - 1, control_table[i].y1,
                            control_table[i].x2, control_table[i].y2, control_table[i].u.text_field.background);
                    }
                    /* the cursor, a '_' at the end of the text, shows for two frames of four */
                    blinked = 0;
                    if (cursor_blink_count / 2 != cursor_shown) {
                        blinked = 1;
                    }
                    cursor_shown = cursor_blink_count / 2;
                    cursor_blink_count++;
                    if (cursor_blink_count > 3) {
                        cursor_blink_count = 0;
                    }
                    if (blinked) {
                        if (cursor_shown == 0) {
                            for (j = 0; text_field_buffer[j] != '_' && control_table[i].u.text_field.max_len > j; j++) {
                            }
                            text_field_buffer[j] = 0;
                        } else {
                            for (j = 0; text_field_buffer[j] != 0
                                && control_table[i].u.text_field.max_len - 1 > j; j++) {
                            }
                            if (control_table[i].u.text_field.max_len - 1 > j) {
                                strcat(text_field_buffer, "_");
                            }
                        }
                    }
                    if (control_table[i].u.text_field.active_picture != 0) {
                        Draw_Picture(control_table[i].x1, control_table[i].y1,
                            control_table[i].u.text_field.active_picture);
                    }
                    Draw_String(control_table[i].x1 + 10, control_table[i].y1, text_field_buffer);
                    Select_Color_Block_0();
                }
                break;
            default:
                break;
            }
            if (show_control_outlines != 0 && control_table[i].type != CONTROL_KEY_STRING) {
                Draw_Clipped_Line(control_table[i].x1, control_table[i].y1, control_table[i].x2,
                    control_table[i].y1, 14);
                Draw_Clipped_Line(control_table[i].x1, control_table[i].y1, control_table[i].x1,
                    control_table[i].y2, 14);
                Draw_Clipped_Line(control_table[i].x1, control_table[i].y2, control_table[i].x2,
                    control_table[i].y2, 14);
                Draw_Clipped_Line(control_table[i].x2, control_table[i].y1, control_table[i].x2,
                    control_table[i].y2, 14);
            }
        }
    }
    if (show_help_outlines != 0 && help_region_count != 0) {
        for (i = 0; i < help_region_count; i++) {
            /* a Help_Region read as 5 ints (help_entry, x1, y1, x2, y2) */
            j = i * 5;
            if (cur_help_regions[j] != -1) {
                Draw_Clipped_Line(cur_help_regions[j + 1], cur_help_regions[j + 2], cur_help_regions[j + 3],
                    cur_help_regions[j + 2], 180);
                Draw_Clipped_Line(cur_help_regions[j + 1], cur_help_regions[j + 2], cur_help_regions[j + 1],
                    cur_help_regions[j + 4], 180);
                Draw_Clipped_Line(cur_help_regions[j + 1], cur_help_regions[j + 4], cur_help_regions[j + 3],
                    cur_help_regions[j + 4], 180);
                Draw_Clipped_Line(cur_help_regions[j + 3], cur_help_regions[j + 2], cur_help_regions[j + 3],
                    cur_help_regions[j + 4], 180);
            }
        }
    }
    Set_Window(old_left, old_top, old_right, old_bottom);
}

/* Draws control n highlighted (pressed) or not and does what highlighting it does: sets the variable
   of a radio button, list entry or set value area, picks a grid cell or sets a slider from the
   pointer, or edits a text entry. */
void far Set_Control_Highlight(int n, int highlighted)
{
    int i;  /* = n, for the drawing copied from Draw_Controls, which draws control i */
    int h;
    int w;

    switch (control_table[n].type) {
    case CONTROL_BUTTON:
        if (highlighted == 0) {
            Reset_Picture_Frame(control_table[n].u.button.picture);
            Draw_Picture(control_table[n].x1, control_table[n].y1, control_table[n].u.button.picture, 0);
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2,
                control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 - h,
                control_table[n].u.button.label);
        } else {
            if (control_table[n].u.button.full_frames == 0) {
                Reset_Picture_Frame(control_table[n].u.button.picture);
                Draw_Picture(control_table[n].x1, control_table[n].y1, control_table[n].u.button.picture, 0);
            } else {
                Set_Picture_Frame(control_table[n].u.button.picture, 1);
            }
            Draw_Picture(control_table[n].x1, control_table[n].y1, control_table[n].u.button.picture, 0);
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2
                    + pressed_text_x_offset,
                control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 + pressed_text_y_offset - h,
                control_table[n].u.button.label);
        }
        break;
    case CONTROL_TOGGLE:
        /* highlighted, a toggle shows the state it is not in */
        if (highlighted == 0 || *control_table[n].u.button.variable == 1) {
            Reset_Picture_Frame(control_table[n].u.button.picture);
            Draw_Picture(control_table[n].x1, control_table[n].y1, control_table[n].u.button.picture, 0);
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2,
                control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 - h,
                control_table[n].u.button.label);
        } else {
            if (control_table[n].u.button.full_frames == 0) {
                Reset_Picture_Frame(control_table[n].u.button.picture);
                Draw_Picture(control_table[n].x1, control_table[n].y1, control_table[n].u.button.picture, 0);
            } else {
                Set_Picture_Frame(control_table[n].u.button.picture, 1);
            }
            Draw_Picture(control_table[n].x1, control_table[n].y1, control_table[n].u.button.picture, 0);
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2
                    + pressed_text_x_offset,
                control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 + pressed_text_y_offset - h,
                control_table[n].u.button.label);
        }
        break;
    case CONTROL_LATCHING:
        /* a latching button stays down once pressed */
        if (*control_table[n].u.button.variable == 0 && highlighted != 1) {
            Reset_Picture_Frame(control_table[n].u.button.picture);
            Draw_Picture(control_table[n].x1, control_table[n].y1, control_table[n].u.button.picture, 0);
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2,
                control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 - h,
                control_table[n].u.button.label);
        } else {
            if (control_table[n].u.button.full_frames == 0) {
                Reset_Picture_Frame(control_table[n].u.button.picture);
                Draw_Picture(control_table[n].x1, control_table[n].y1, control_table[n].u.button.picture, 0);
            } else {
                Set_Picture_Frame(control_table[n].u.button.picture, 1);
            }
            Draw_Picture(control_table[n].x1, control_table[n].y1, control_table[n].u.button.picture, 0);
            Set_Font(control_table[n].font, control_table[n].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[n].x1 + (control_table[n].x2 - control_table[n].x1) / 2
                    + pressed_text_x_offset,
                control_table[n].y1 + (control_table[n].y2 - control_table[n].y1) / 2 + pressed_text_y_offset - h,
                control_table[n].u.button.label);
        }
        break;
    case CONTROL_RADIO:
        /* the variable is set first, then the button drawn by it, as in Draw_Controls */
        if (highlighted == 0) {
            *control_table[n].u.button.variable = NO_CONTROL;
        } else {
            *control_table[n].u.button.variable = control_table[n].u.button.value;
        }
        i = n;
        if (*control_table[i].u.button.variable != control_table[i].u.button.value) {
            Reset_Picture_Frame(control_table[i].u.button.picture);
            Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture);
            Set_Font(control_table[i].font, control_table[i].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2,
                control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 - h,
                control_table[i].u.button.label);
        } else {
            if (control_table[i].u.button.full_frames == 0) {
                Reset_Picture_Frame(control_table[i].u.button.picture);
                Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture, 0);
            } else {
                Set_Picture_Frame(control_table[i].u.button.picture, 1);
            }
            Draw_Picture(control_table[i].x1, control_table[i].y1, control_table[i].u.button.picture);
            Set_Font(control_table[i].font, control_table[i].color_set);
            h = (Get_Font_Height() - 1) / 2;
            Draw_String_Centered(control_table[i].x1 + (control_table[i].x2 - control_table[i].x1) / 2
                    + pressed_text_x_offset,
                control_table[i].y1 + (control_table[i].y2 - control_table[i].y1) / 2 + pressed_text_y_offset - h,
                control_table[i].u.button.label);
        }
        break;
    case CONTROL_LIST_ENTRY:
        /* an entry that cannot be selected leaves the selection as it was */
        if (highlighted == 0) {
            *control_table[n].u.list_entry.selection = 0;
        } else if (control_table[n].enabled != 0) {
            *control_table[n].u.list_entry.selection = control_table[n].u.list_entry.value;
        }
        i = n;
        Set_Font(control_table[i].font, control_table[i].color_set, list_color_set_1);
        w = Get_Font_Line_Spacing() / 2;
        if (w == 0) {
            w = 1;
        }
        h = Get_Font_Height();
        if (*control_table[i].u.list_entry.selection != control_table[i].u.list_entry.value) {
            if (control_table[i].enabled != 0) {
                Draw_String(control_table[i].x1, control_table[i].y1 + 1, control_table[i].u.list_entry.text);
            } else {
                Set_Font(control_table[i].font, control_table[i].color_set_2, list_color_set_1);
                Draw_String(control_table[i].x1, control_table[i].y1 + 1, control_table[i].u.list_entry.text);
                Select_Color_Block_0();
            }
        } else {
            Draw_Rectangle_Effect(control_table[i].x1 - 1, control_table[i].y1 - w + 1, control_table[i].x2,
                control_table[i].y1 + h + 1, control_table[i].highlight_mode,
                control_table[i].u.list_entry.highlight_arg1, control_table[i].u.list_entry.highlight_arg2,
                control_table[i].u.list_entry.highlight_arg3, control_table[i].u.list_entry.highlight_arg4);
            Draw_String(control_table[i].x1, control_table[i].y1 + 1, control_table[i].u.list_entry.text);
        }
        break;
    case CONTROL_GRID:
        /* the grid's cell under the pointer into *col and *row */
        if (highlighted == 1) {
            *control_table[n].u.grid.col = (Get_Pointer_X() - control_table[n].x1) / control_table[n].u.grid.cell_width;
            *control_table[n].u.grid.row = (Get_Pointer_Y() - control_table[n].y1)
                / control_table[n].u.grid.cell_height;
            if ((control_table[n].x2 - control_table[n].x1)
                / control_table[n].u.grid.cell_width < *control_table[n].u.grid.col) {
                *control_table[n].u.grid.col = (control_table[n].x2 - control_table[n].x1)
                    / control_table[n].u.grid.cell_width;
            }
            if ((control_table[n].y2 - control_table[n].y1)
                / control_table[n].u.grid.cell_height < *control_table[n].u.grid.row) {
                *control_table[n].u.grid.row = (control_table[n].y2 - control_table[n].y1)
                    / control_table[n].u.grid.cell_height;
            }
            if (*control_table[n].u.grid.col < 0) {
                *control_table[n].u.grid.col = 0;
            }
            if (*control_table[n].u.grid.row < 0) {
                *control_table[n].u.grid.row = 0;
            }
        }
        break;
    case CONTROL_SLIDER:
        if (highlighted == 1) {
            Set_Slider_From_Pointer(n);
        }
        break;
    case CONTROL_SET_VALUE_AREA:
        if (highlighted == 1) {
            *control_table[n].u.set_value.variable = control_table[n].u.set_value.value;
        }
        break;
    case CONTROL_TEXT_ENTRY:
        Edit_Text_Entry(n);
        break;
    default:
        break;
    }
}

/* Makes control n, which the pointer at (x, y) is over or a hotkey picked, the highlighted one:
   unhighlights the old one and highlights n by Set_Control_Highlight, then redraws the pointer at (x, y).
   Does nothing if (x, y) is off the screen. */
void far Highlight_Control(int n, int x, int y)
{
    if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
        if (mouse_input != 0) {
            Hold_Cursor_Drawing();
            if (n != highlighted_control) {
                if (highlighted_control == -1) {
                    Restore_Under_Cursor();
                    highlighted_control = n;
                    Set_Control_Highlight(n, 1);
                    if (control_table[n].type == CONTROL_TEXT_ENTRY) {
                        x = Get_Pointer_X();
                        y = Get_Pointer_Y();
                    }
                    Save_Under_Cursor(x, y);
                    Draw_Cursor_Shown_Page(x, y);
                    Set_Pointer_Position(x, y);
                } else if (highlighted_control != n) {  /* always so, but the original tests it again */
                    Restore_Under_Cursor();
                    /* a radio button stays selected unless n is another radio button; a list
                       entry stays selected unless n is another, selectable entry */
                    if (control_table[highlighted_control].type != CONTROL_RADIO
                        || control_table[n].type == CONTROL_RADIO) {
                        if (control_table[highlighted_control].type == CONTROL_LIST_ENTRY) {
                            if (control_table[n].type == CONTROL_LIST_ENTRY && control_table[n].enabled != 0) {
                                Set_Control_Highlight(highlighted_control, 0);
                            }
                        } else {
                            Set_Control_Highlight(highlighted_control, 0);
                        }
                    }
                    highlighted_control = n;
                    Set_Control_Highlight(n, 1);
                    if (control_table[n].type == CONTROL_TEXT_ENTRY) {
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
            /* keyboard only: n flashes highlighted on the shown page and stays unhighlighted */
            Restore_Under_Cursor();
            Set_Draw_To_Shown_Page();
            highlighted_control = n;
            Set_Control_Highlight(n, 1);
            highlighted_control = -1;
            Set_Draw_To_Back_Page();
            Save_Under_Cursor(x, y);
            Draw_Cursor_Shown_Page(x, y);
            Set_Pointer_Position(x, y);
        }
    }
}

/* Gives the title control of the lists (Run_List_Menu, Unused_Run_Scrolling_List) the HELP.LBX record help_entry.
   Nothing calls it. */
void far Unused_Set_List_Title_Help(int help_entry)
{
    list_title_help_entry = help_entry;
}

/* Takes the help off the lists' title control again. Nothing calls it. */
void far Unused_Clear_List_Title_Help(void)
{
    list_title_help_entry = HELP_NONE;
}

/* Makes `draw` the screen's redraw routine, which Redraw_Screen_Quick and Redraw_Screen call before each
   frame, and turns it on; a frame then lasts `ticks` timer ticks (1 to 9, else 2). */
void far Set_Redraw_Routine(void (far *draw)(void), int ticks)
{
    redraw_routine = draw;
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

/* Has the redraw routine called again. Nothing calls it. */
void far Unused_Enable_Redraw_Routine(void)
{
    redraw_on = 1;
}

/* Draws the current screen with the routine Set_Redraw_Routine set, if redraw_on is set. */
void far Call_Redraw_Routine(void)
{
    if (redraw_on)
        redraw_routine();
}

/* Redraw_Screen for a frame of one timer tick: redraws the screen (its redraw routine, if on) with the
   controls and shows it. */
void far Redraw_Screen_Quick(void)
{
    if (redraw_on) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Call_Redraw_Routine();
        Apply_Palette();
        Draw_Controls_And_Flip();
        Wait_Ticks_After_Mark(1);
    } else {
        Apply_Palette();
        Draw_Controls_And_Flip();
    }
}

/* Draws a frame of the screen: its redraw routine (if on), the palette, the controls and the pointer,
   shown by a page flip; with the redraw routine on, the frame lasts redraw_ticks timer ticks. */
void far Redraw_Screen(void)
{
    if (redraw_on) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        Call_Redraw_Routine();
        Apply_Palette();
        Draw_Controls_And_Flip();
        Wait_Ticks_After_Mark(redraw_ticks);
    } else {
        Apply_Palette();
        Draw_Controls_And_Flip();
    }
}

/* Empties the control table and drops any pending click, skipping input for one call of Get_Input.
   Nothing calls it. */
void far Unused_Reset_Controls(void)
{
    Clear_Controls();
    Set_Input_Delay(1);
}

/* Draws the controls (Draw_Controls) and the pointer on the back page and flips the pages to show it,
   then takes the pointer off the page now behind. */
void far Draw_Controls_And_Flip(void)
{
    int x, y;

    Hold_Cursor_Drawing();
    x = Get_Pointer_X();
    y = Get_Pointer_Y();
    Draw_Controls();
    Set_Cursor_For_Point(x, y);
    Save_Back_Page_Under_Cursor(x, y);
    Draw_Cursor_Back_Page(x, y);
    Flip_Screen_Pages();
    Restore_Back_Page_Under_Cursor();
    Copy_Back_Page_Under_Cursor();
    Resume_Cursor_Drawing();
}

/*
 * A frame of a screen shake (Nature's Wrath, Earthquake); and ways of bringing the next screen onto
 * the shown one, wipes, slides and scrolls, that the game does not use.
 */
#include "GLOBALS.H"
/* One frame of a screen shake (Nature's Wrath, Earthquake): draws the screen stored in page 2
   to the back page moved shift_x pixels right and shift_y down, and blacks out the strips
   at the left and top that it uncovers. */
void far Draw_Screen_Shake_Frame(int shift_x, int shift_y)
{
    Copy_Stored_Screen_Shifted(shift_x, shift_y);
    if (shift_x) {
        VGA_Fill_Rectangle(0, 0, shift_x - 1, 199, 0);
    }
    if (shift_y) {
        VGA_Fill_Rectangle(0, 0, 319, shift_y - 1, 0);
    }
}

/* Venetian-blind wipe: copies the back page onto the shown page in bands of 20 rows, each band
   revealed from its bottom row up, one row of every band at a time, then saves the new
   background under the cursor. Has no caller. */
void far Unused_Blinds_Wipe_To_Back_Page(void)
{
    int row;
    int band_top;

    for (row = 19; row >= 0; row--) {
        for (band_top = 0; band_top < SCREEN_HEIGHT; band_top = band_top + 20) {
            VGA_Copy_Back_Page_Line(0, band_top + row, 319, band_top + row, 0);
        }
    }
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

/* Wipe in squares: copies the back page onto the shown page as a grid of 20-by-20 squares,
   each revealed from its edges in to its center, one ring of every square at a time, then
   saves the new background under the cursor. Has no caller. */
void far Unused_Squares_Wipe_To_Back_Page(void)
{
    int left, top;
    int inset;

    for (inset = 0; inset < 10; inset++) {
        for (left = 0; left < SCREEN_WIDTH; left += 20) {
            for (top = 0; top < SCREEN_HEIGHT; top += 20) {
                Copy_Back_Page_Square_Ring(left, top, inset);
            }
        }
    }
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

/* Copies from the back page to the shown page the outline of the 20-by-20 square whose
   top left corner is (left, top), drawn inset pixels in from its edges. */
void far Copy_Back_Page_Square_Ring(int left, int top, int inset)
{
    int right, bottom;

    right = left + 19;
    bottom = top + 19;
    left += inset;
    top += inset;
    right -= inset;
    bottom -= inset;
    VGA_Copy_Back_Page_Line(left, top, right, top, 0);
    VGA_Copy_Back_Page_Line(left, top, left, bottom, 0);
    VGA_Copy_Back_Page_Line(left, bottom, right, bottom, 0);
    VGA_Copy_Back_Page_Line(right, top, right, bottom, 0);
}

/* Interlaced slide: the back page slides onto the screen in 40 steps of 8 pixels, its even
   rows in from the left and its odd rows from the right; then flips the pages and saves the
   background under the cursor. Has no caller. */
void far Unused_Interlaced_Slide_To_Back(void)
{
    int step;

    for (step = 0; step < 40; step++) {
        VGA_Interlaced_Slide_Shift();
        VGA_Interlaced_Slide_Fill(step);
    }
    Flip_Screen_Pages();
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

/* The interlaced slide with a slanted front: each of the screen's 100 row pairs slides in over
   40 steps, one step after the pair above it, 139 steps in all; then flips the pages and saves
   the background under the cursor. Has no caller. */
void far Unused_Banded_Slide_To_Back_Page(void)
{
    int pairs, lead_step;
    int step, first_pair;

    for (step = 0; step < 139; step++) {
        /* The band still sliding: from first_pair, whose own step is lead_step, down pairs row
           pairs, each one step behind the pair above it. */
        if (step < 40) {
            first_pair = 0;
            pairs = step + 1;
            lead_step = step;
        } else {
            lead_step = 39;
            first_pair = step - 39;
            if (first_pair < 60)
                pairs = 40;
            else
                pairs = 100 - first_pair;
        }
        /* 160 bytes: a row pair of 80 bytes per row (per plane) */
        VGA_Banded_Slide_Shift(first_pair * 160, pairs);
        VGA_Banded_Slide_Fill(lead_step, first_pair * 160, pairs);
    }
    Flip_Screen_Pages();
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

/* Scrolls the screen left in 40 steps of 8 pixels, bringing the back page in from the right;
   then flips the pages and saves the background under the cursor. Has no caller. */
void far Unused_Scroll_Left_To_Back_Page(void)
{
    int step;

    for (step = 0; step < 40; step++) {
        Scroll_Screen_Left_Step(step);
    }
    Flip_Screen_Pages();
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

/* Scrolls the screen right in 40 steps of 8 pixels, bringing the back page in from the left;
   then flips the pages and saves the background under the cursor. Has no caller. */
void far Unused_Scroll_Right_To_Back_Page(void)
{
    int step;

    for (step = 0; step < 40; step++) {
        Scroll_Screen_Right_Step(step);
    }
    Flip_Screen_Pages();
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

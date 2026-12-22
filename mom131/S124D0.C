/*
   Draw_Screen_Shake_Frame: one frame of a screen shake: the stored screen drawn shifted, the uncovered left and top strips black.
   Blinds_Wipe_To_Back_Page: venetian-blind wipe from the shown page to the back page, in bands of 20 rows.
   Squares_Wipe_To_Back_Page: wipe from the shown page to the back page in 20-by-20 squares, each from its edges in.
   Copy_Back_Page_Square_Ring: copies one inset outline of a 20-by-20 square from the back page to the shown page.
   FUN_12658: shifts the display inward and fills its edges over 40 steps, then swaps the display page and restores the current point.
   FUN_1268D: draws changing spans over 139 steps, then swaps the display page and restores the current point.
   FUN_12718: calls Scroll_Screen_Left_Step for columns 0 through 39, swaps the display page, and calls Save_Under_Cursor at the current point.
   FUN_12748: calls Scroll_Screen_Right_Step for columns 0 through 39, swaps the display page, and calls Save_Under_Cursor at the current point.
 */
#include "MOM.H"
/* One frame of a screen shake (Nature's Wrath, Earthquake): draws the screen stored in page 2
   to the back page moved shift_x pixels right and shift_y down, and blacks out the strips
   at the left and top that it uncovers. */
void far Draw_Screen_Shake_Frame(register int shift_x, register int shift_y)
{
    Copy_Stored_Screen_Shifted(shift_x, shift_y);
    if (shift_x) {
        VGA_Fill_Rectangle(0, 0, shift_x - 1, 199, 0);
    }
    if (shift_y) {
        VGA_Fill_Rectangle(0, 0, 319, shift_y - 1, 0);
    }
}

/* Venetian-blind wipe: shows the back page in bands of 20 rows, each band revealed from its
   bottom row up, one row of every band at a time. No caller in WIZARDS.EXE. */
void far Blinds_Wipe_To_Back_Page(void)
{
    int row;
    int band_top;

    for (row = 19; row >= 0; row--) {
        for (band_top = 0; band_top < 200; band_top = band_top + 20) {
            VGA_Copy_Back_Page_Line(0, band_top + row, 319, band_top + row, 0);
        }
    }
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

/* Wipe in squares: shows the back page as a grid of 20-by-20 squares, each revealed from its
   edges in to its centre, one ring of every square at a time. No caller in WIZARDS.EXE. */
void far Squares_Wipe_To_Back_Page(void)
{
    register int left, top;
    int inset;

    for (inset = 0; inset < 10; inset++) {
        for (left = 0; left < 320; left += 20) {
            for (top = 0; top < 200; top += 20) {
                Copy_Back_Page_Square_Ring(left, top, inset);
            }
        }
    }
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

/* Copies from the back page to the shown page the outline of the 20-by-20 square whose
   top left corner is (left, top), drawn inset pixels in from its edges. */
void far Copy_Back_Page_Square_Ring(register int left, register int top, int inset)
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

void far FUN_12658(void)
{
    register int i;

    for (i = 0; i < 40; i++) {
        VGA_Interlaced_Slide_Shift();
        VGA_Interlaced_Slide_Fill(i);
    }
    Flip_Screen_Pages();
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

void far FUN_1268D(void)
{
    int a, b;
    register int i, j;

    for (i = 0; i < 139; i++) {
        if (i < 40) {
            j = 0;
            a = i + 1;
            b = i;
        } else {
            b = 39;
            j = i - 39;
            if (j < 60)
                a = 40;
            else
                a = 100 - j;
        }
        VGA_Banded_Slide_Shift(j * 160, a);
        VGA_Banded_Slide_Fill(b, j * 160, a);
    }
    Flip_Screen_Pages();
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

void far FUN_12718(void)
{
    register int i;

    for (i = 0; i < 40; i++) {
        Scroll_Screen_Left_Step(i);
    }
    Flip_Screen_Pages();
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

void far FUN_12748(void)
{
    register int i;

    for (i = 0; i < 40; i++) {
        Scroll_Screen_Right_Step(i);
    }
    Flip_Screen_Pages();
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

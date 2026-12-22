/*
   FUN_124D9: calls Copy_Stored_Screen_Shifted(a, b), then VGA_Fill_Rectangle to fill the screen right of column a-1 and below row b-1 when they are nonzero.
   FUN_1252B: calls VGA_Copy_Back_Page_Line for rows i, i+20, ... below 200, for i from 19 down to 0 (a full-width row wipe), then Save_Under_Cursor at the point Get_Pointer_X, Get_Pointer_Y return.
   FUN_1257E: draws increasingly inset squares across the screen, then calls Save_Under_Cursor at the current point.
   FUN_125D6: draws the four sides of a 20-by-20 square inset by the third argument.
   FUN_12658: shifts the display inward and fills its edges over 40 steps, then swaps the display page and restores the current point.
   FUN_1268D: draws changing spans over 139 steps, then swaps the display page and restores the current point.
   FUN_12718: calls Scroll_Screen_Left_Step for columns 0 through 39, swaps the display page, and calls Save_Under_Cursor at the current point.
   FUN_12748: calls Scroll_Screen_Right_Step for columns 0 through 39, swaps the display page, and calls Save_Under_Cursor at the current point.
 */
#include "MOM.H"
void far FUN_124D9(int p1, int p2)
{
    register int a;
    register int b;

    a = p1;
    b = p2;
    Copy_Stored_Screen_Shifted(a, b);
    if (a) {
        VGA_Fill_Rectangle(0, 0, a - 1, 0xC7, 0);
    }
    if (b) {
        VGA_Fill_Rectangle(0, 0, 0x13F, b - 1, 0);
    }
}

void far FUN_1252B(void)
{
    int i;
    int y;

    for (i = 0x13; i >= 0; i--) {
        for (y = 0; y < 200; y = y + 20) {
            VGA_Copy_Back_Page_Line(0, y + i, 0x13F, y + i, 0);
        }
    }
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

void far FUN_1257E(void)
{
    register int x, y;
    int inset;

    for (inset = 0; inset < 10; inset++) {
        for (x = 0; x < 320; x += 20) {
            for (y = 0; y < 200; y += 20) {
                FUN_125D6(x, y, inset);
            }
        }
    }
    Save_Under_Cursor(Get_Pointer_X(), Get_Pointer_Y());
}

void far FUN_125D6(int p1, int p2, int inset)
{
    register int x, y;
    int right, bottom;

    x = p1;
    y = p2;
    right = x + 19;
    bottom = y + 19;
    x += inset;
    y += inset;
    right -= inset;
    bottom -= inset;
    VGA_Copy_Back_Page_Line(x, y, right, y, 0);
    VGA_Copy_Back_Page_Line(x, y, x, bottom, 0);
    VGA_Copy_Back_Page_Line(x, bottom, right, bottom, 0);
    VGA_Copy_Back_Page_Line(right, y, right, bottom, 0);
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

/*
   FUN_23F14: seeks an open file's 6-byte index entries for the pair (b, a), reads the record it
   points to (a size word, then the rest) into the buffer g_E8E8 and returns that buffer, or 0.
 */
#include "MOM.H"

int far *far FUN_23F14(int handle, int b, int a)
{
    if (handle == 0) {
        return 0;
    }
    FUN_09476(handle, 0L, 0);
    /* FUN_09418 is called unprototyped: one call passes a far pointer, another a sixth word */
    do {
        ((void (far *)())FUN_09418)((int)&g_E8CC, 0, 6, 1, handle);
        if (g_E8CC.f_01 == -1) {
            return 0;
        }
    } while (g_E8CC.f_01 != b || g_E8CC.f_00 != a);
    FUN_09476(handle, g_E8CC.f_02, 0, 0);
    ((void (far *)())FUN_09418)((int)&g_E8B0, 0, 2, 1, handle, 0);
    *g_E8E8 = g_E8B0;
    ((void (far *)())FUN_09418)(g_E8E8 + 1, g_E8B0 - 2, 1, handle);
    return g_E8E8;
}

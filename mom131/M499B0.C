/* FUN_M49B83 initializes two globals and allocates and clears a 280 by 122 buffer.
 */
#include "MOM.H"
void far FUN_M499B0(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_M49B83(void)
{
    g_M38D8 = 0;
    g_M38DA = 95;
    g_M948C = FUN_07D1E(g_998E, 0xC35);
    FUN_13176(0x118, 0x7A, g_M948C);
}


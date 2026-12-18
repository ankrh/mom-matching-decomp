/*
 * FUN_8B3D0: allocates this screen's buffers, loads its background into one, and loads the
 *   picture entries of one LBX file into globals (string contents are guesses of the right length).
 */
#include "MOM.H"

void far FUN_8B3D0(void)
{
    int i;
    int entry;

    g_C8CA = FUN_07AD2(0x7DA);
    g_C8C8 = FUN_07B09(0x6C);
    g_C8C6 = FUN_07B09(0x6C);
    g_C8C4 = FUN_07B09(0x14);
    g_C8DA = FUN_07B09(0x14);
    g_C8CE = FUN_07B09(0x10);
    g_C8D4 = FUN_07B09(0x6C);
    g_C8C2 = FUN_07B09(0x14);
    g_C8C0 = FUN_07B09(0x78);
    FUN_08C3F("MAPBACK", 0, g_C8CA, 0, 0x43, 0x1E);
    entry = FUN_08266("BACKGRND", 0xD, g_998E);
    FUN_1278A();
    FUN_13913(0, 0, entry);
    FUN_1291A();
    FUN_12778();
    g_C8E4 = FUN_08266("BACKGRND", 0x18, g_998E);
    for (i = 0; i < 0x10; i++) {
        g_C8CE[i] = i % 4 + 0xB1;
    }
    for (i = 0; i < 10; i++) {
        g_C8C4[i] = FUN_08283("BACKGRND", i + 0xE, g_998E);
    }
    for (i = 0; i < 10; i++) {
        g_C8C2[i] = FUN_08283("BACKGRND", i + 0x19, g_998E);
    }
    g_CA42 = FUN_08283("BACKGRND", 0x23, g_998E);
    g_CA40 = FUN_08283("BACKGRND", 0x24, g_998E);
    g_C8BE = FUN_08283("BACKGRND", 0x25, g_998E);
    for (i = 0; i < 4; i++) {
        g_C8B6[i] = FUN_08283("BACKGRND", i + 0x26, g_998E);
    }
    g_C8DC = FUN_07E1C(g_998E, 0x1E);
    g_C8E0 = 0;
    g_C8F8 = 1;
}

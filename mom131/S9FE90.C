/*
   FUN_A0248: draws the settings screen: the on/off marks of each option and the option labels.
   FUN_A07DE: initializes settings and clears player names and associated arrays.
   FUN_A08C3: loads 21 help records from hlpentry.lbx entry 34 into g_BB7A and registers them.
 */
#include "MOM.H"
void far FUN_9FE90(void)
{
    "LOAD.LBX";
    "MAGIC.SET";
    "rb";
    "\033";
    "O";
    "wb";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_A0248(void)
{
    int cur;
    char colors[4] = { 0x62, 0x62, 0x62, 0x62 };
    int i;
    int n;

    cur = FUN_1A2DA();
    FUN_13913(0, 0, g_C9CA);
    FUN_0B9E0(0x109, 0xAF, 0x132, 0xBD, 0);
    ((void (far *)(int, int, int))FUN_0C54E)(2, 2, 0x2D);
    n = 0;
    for (i = 0; i < 3; i++) {
        if (g_C998[i] == 0)
            FUN_13913(0x1F, i * 11 + 0x34, g_C98C[n % 3]);
        else
            FUN_13913(0x1F, i * 11 + 0x34, g_C992[n % 3]);
        n++;
    }
    for (i = 0; i < 5; i++) {
        if (g_C998[i + 3] == 0)
            FUN_13913(0x1F, i * 11 + 0x65, g_C98C[n % 3]);
        else
            FUN_13913(0x1F, i * 11 + 0x65, g_C992[n % 3]);
        n++;
    }
    if (g_C998[8] == 0)
        FUN_13913(0x1F, 0xA3, g_C98C[n % 3]);
    else
        FUN_13913(0x1F, 0xA3, g_C992[n % 3]);
    n++;
    if (g_C998[9] == 0)
        FUN_13913(0x1F, 0xAE, g_C98C[n % 3]);
    else
        FUN_13913(0x1F, 0xAE, g_C992[n % 3]);
    n++;
    for (i = 0; i < 2; i++) {
        if (g_C998[i + 10] == 0)
            FUN_13913(0xC0, i * 11 + 0x34, g_C98C[n % 3]);
        else
            FUN_13913(0xC0, i * 11 + 0x34, g_C992[n % 3]);
        n++;
    }
    for (i = 0; i < 6; i++) {
        if (g_C998[i + 12] == 0)
            FUN_13913(0xC0, i * 11 + 0x65, g_C98C[n % 3]);
        else
            FUN_13913(0xC0, i * 11 + 0x65, g_C992[n % 3]);
        n++;
    }
    if (g_BE7E == 0)
        FUN_13913(0xC0, 0x4A, g_C98C[0]);
    else
        FUN_13913(0xC0, 0x4A, g_C992[0]);
    if (cur == g_C9B0)
        FUN_13913(0x10B, 0xB1, g_C9C4);
    else
        FUN_13913(0x10A, 0xB0, g_C9C4);
    FUN_0CC63(0x2F, 0x36, "Sound Effects");
    FUN_0CC63(0x2F, 0x41, "Background Music");
    FUN_0CC63(0x2F, 0x4C, "Event Music");
    FUN_0CC63(0x2F, 0x67, "City Spell Events");
    FUN_0CC63(0x2F, 0x72, "Overland Spell Events");
    FUN_0CC63(0x2F, 0x7D, "Summoning Events");
    FUN_0CC63(0x2F, 0x88, "End of Turn Summary");
    FUN_0CC63(0x2F, 0x93, "Raze City");
    FUN_0CC63(0x2F, 0xA5, "Random Events");
    FUN_0CC63(0x2F, 0xB0, "End of Turn Wait");
    FUN_0CC63(0xD0, 0x36, "Strategic Combat Only");
    FUN_0CC63(0xD0, 0x41, "Auto Unit Information");
    FUN_0CC63(0xD0, 0x4C, "Movement Animations");
    FUN_0CC63(0xD0, 0x67, "Enemy Moves");
    FUN_0CC63(0xD0, 0x72, "Enemy Spells");
    FUN_0CC63(0xD0, 0x7D, "Spell Book Ordering");
    FUN_0CC63(0xD0, 0x88, "Spell Animations");
    FUN_0CC63(0xD0, 0x93, "Show Node Owners");
    FUN_0CC63(0xD0, 0x9E, "Expanding Help");
    FUN_0C6BD(3, colors);
    ((void (far *)(int, int, int))FUN_0C54E)(3, 0xF, 0x2D);
    FUN_0CC63(0x1F, 0x2A, "Sound and Music");
    FUN_0CC63(0x1F, 0x5C, "Messages");
    FUN_0CC63(0xC0, 0x2A, "Combat");
    FUN_0CC63(0xC0, 0x5C, "Display");
}

void far FUN_A06B7(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0);
}

void far FUN_A07DE(void)
{
    int i;
    g_BD9E = 1;
    g_BDA0 = 1;
    g_BDA2 = 1;
    g_BDB6 = 1;
    g_BDB8 = 1;
    g_BDAE = 1;
    g_BDB0 = 1;
    g_BDAA = 1;
    g_BDAC = 1;
    g_BDBA = 1;
    g_BDB2 = 0;
    g_BDBC = 1;
    g_BDA4 = 1;
    g_BDA6 = 1;
    g_BDA8 = 1;
    g_BDB4 = 1;
    g_BDBE = 1;
    g_BDC0 = 1;
    g_BE7E = 1;
    g_BDC6 = 0;
    g_BDC8 = 4;
    g_BDCC = 1;
    g_BDCA = 1;
    g_BDC4 = 1;
    g_BDC2 = 2;
    for (i = 0; i < 8; i++)
        g_BDCE[i] = 0;
    for (i = 0; i < 10; i++) {
        g_BF48[i] = 0;
        g_BF5C[i] = 0;
        FUN_06637(g_BE80[i], "");
    }
}

void far FUN_A08C3(void)
{
    FUN_08C3F("hlpentry.lbx", 0x22, (char *)g_BB7A, 0, 21, 10);
    FUN_1A130(g_BB7A, 21);
}


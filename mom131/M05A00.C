/* FUN_M05E3F reads CONFIG.MOM and runs the main menu until quit, dispatching its choices.
   FUN_M05F2A loads main screen and vortex assets, fourteen wizard assets, and opens SPELLDAT.
   FUN_M05FEA: the main menu: returns a pending g_M52FC choice if set; else scans SAVE1..9.GAM into g_M5300 (g_M52E4 when any of 1..8 exists, g_M52F2 when SAVE9 does), sets up the buttons, hotkeys and help entries, and loops redrawing with FUN_M064BA until a control is chosen, returning g_M52C4 (0 continue, 1 load, 2 new, 3 quit, 4 hall of fame).
   FUN_M064BA: clears the screen and redraws a menu: background g_M52E8 (all its frames) and g_M52F4, then up to five buttons at (0x7B, 0x8D + 12 * n), each reset to frame 0 when FUN_1BDB9's hit is its control, else frame 1; then steps g_M206C modulo 20.
   * FUN_M05A09: MAGIC.EXE's main: reads CONFIG.MOM's sound settings into drivers, clears the MAGIC.SET flag of each missing SAVE1..8.GAM, starts the fonts and sound drivers, plays the intro unless argv[1] is "JENNY", sets up the screens and music, then runs FUN_M05E3F.
   FUN_07215 does nothing.
   FUN_M06694 loads 0x302 six-byte TERRSTAT records and stores their far pointer in g_M5BAC.
   FUN_395EF loads 0xD7 0x24-byte SPELLDAT records and stores their far pointer in g_912C.
   FUN_M066EE loads four help records from hlpentry entry 25 and registers them. */
#include "MOM.H"
void far FUN_M05A09(int argc, char **argv)
{
    int music;
    int fp;
    int i;
    int io;
    int irq;
    int midi;
    int midi_io;
    int midi_irq;
    int midi_dma;
    char name[40];
    char buf[30];
    register int drv;
    register int dma;

    g_7628 = 0x9e;
    if (!FUN_074B0("CONFIG.MOM", buf))
        FUN_07689("Run INSTALL to configure MASTER OF MAGIC.\n\n");
    fp = fopen("CONFIG.MOM", "rb");
    fread(&g_M87A4, 0x12, 1, fp);
    fclose(fp);
    FUN_A06B7();
    io = g_M87A4;
    irq = g_M87A8;
    dma = -1;
    switch (g_M87A6) {
    case 0: drv = 0; io = -1; irq = -1; dma = -1; break;
    case 1: drv = 1; io = -1; irq = -1; dma = -1; break;
    case 0x10: drv = 2; io = -1; irq = -1; dma = -1; break;
    case 0x12: drv = 3; irq = -1; dma = -1; break;
    case 0x18: drv = 4; irq = -1; dma = -1; break;
    case 0x20: drv = 5; irq = -1; dma = -1; break;
    case 0x19: drv = 6; io = -1; irq = -1; dma = -1; break;
    case 0x21: drv = 7; io = -1; irq = -1; dma = -1; break;
    case 0x22: drv = 8; io = -1; irq = -1; dma = -1; break;
    case 0x30: drv = 9; dma = -1; break;
    case 0x31: drv = 9; dma = -1; break;
    case 0x38: drv = 10; dma = -1; break;
    }
    if (drv >= 9) {
        FUN_0B977("Initializing Roland Drivers...$");
        FUN_07246();
        FUN_0726C(2);
    }
    midi_io = g_M87AA;
    midi_irq = g_M87AE;
    midi_dma = g_M87B0;
    switch (g_M87AC) {
    case 0: midi = 0; midi_io = -1; midi_irq = -1; midi_dma = -1; break;
    case 1: midi = 1; midi_io = -1; midi_irq = -1; midi_dma = -1; break;
    case 0x10: midi = 0; midi_io = -1; midi_irq = -1; midi_dma = -1; break;
    case 0x12: midi = 3; break;
    case 0x18: midi = 4; break;
    case 0x20: midi = 5; irq = midi_irq; dma = midi_dma; break;
    case 0x19: midi = 6; midi_io = -1; break;
    case 0x21: midi = 7; midi_io = -1; break;
    case 0x22: midi = 8; break;
    case 0x30: midi = 9; midi_io = -1; midi_irq = -1; midi_dma = -1; break;
    case 0x31: midi = 9; midi_io = -1; midi_irq = -1; midi_dma = -1; break;
    case 0x38: midi = 10; midi_io = -1; midi_irq = -1; midi_dma = -1; break;
    }
    if (drv == 2)
        midi = 2;
    if (g_BDC2 > 2 || g_BDC2 < 0)
        g_BDC2 = 0;
    g_BDC4 = 1;
    for (i = 1; i < 9; i++) {
        if (g_BDCE[i - 1] != 0) {
            itoa(i, buf, 10);
            strcpy(name, "SAVE");
            strcat(name, buf);
            strcat(name, ".GAM");
            FUN_074B0(name, buf);
            if (buf[0] == 0) {
                g_BDCE[i - 1] = 0;
                strcpy(g_M8814[i - 1], g_M2077);
                fp = fopen("MAGIC.SET", "wb");
                fwrite(&g_BD9E, 0x1d2, 1, fp);
                fclose(fp);
            }
        }
    }
    FUN_0B03F(0xa8c);
    FUN_09396(0x247);
    g_BDC4 = 1;
    g_BDC2 = 2;
    FUN_0B091(g_BDC4, g_BDC2, "FONTS.LBX", drv, io, irq, dma, midi, midi_io, midi_irq, midi_dma);
    FUN_11302();
    FUN_D5540(0x17d4);
    FUN_1A104();
    FUN_0F19E(0, -1);
    FUN_0F818();
    if (argv[1][0] == 'J' && argv[1][1] == 'E' && argv[1][2] == 'N' && argv[1][3] == 'N' &&
        argv[1][4] == 'Y') {
    } else {
        FUN_M48E70();
    }
    FUN_M05F2A();
    FUN_M06694();
    FUN_395EF();
    FUN_M49B83();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_12778();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_1278A();
    FUN_24AEF();
    music = ((int (far *)(char *, int))FUN_0824A)("music", 0x68);
    if (g_BDA0 == 1)
        FUN_2467B(music);
    FUN_0F19E(0, -1);
    FUN_0F818();
    FUN_M05E3F();
    FUN_37F90(8);
    FUN_07552();
}

void far FUN_07215(void)
{
}

void far FUN_M05E3F(void)
{
    register int fp;
    register int done;
    int choice;
    char buf[30];

    if (!FUN_074B0("CONFIG.MOM", buf))
        FUN_07689("Run INSTALL to configure MASTER OF MAGIC.\n\n");
    fp = fopen("CONFIG.MOM", "rb");
    "Initializing Roland Drivers...$";
    "SAVE";
    ".GAM";
    "MAGIC.SET";
    "wb";
    "FONTS.LBX";
    "music";
    fread(&g_M87A4, 0x12, 1, fp);
    fclose(fp);
    done = 0;
    g_M64AE = 1;
    g_M52FC = -1;
    FUN_1A104();
    while (!done) {
        FUN_0C62F(0);
        FUN_1A147();
        choice = FUN_M05FEA();
        FUN_1A147();
        g_M64AE = 0;
        switch (choice) {
        case 0: FUN_24AEF(); FUN_M304CF(8); g_60E0 = -1; break;
        case 1: FUN_M30516(); break;
        case 2: FUN_M303A0(); g_60E0 = -1; break;
        case 3: done = 1; g_60E0 = -1; break;
        case 4: FUN_7C8F0(); FUN_M49B83(); break;
        }
    }
    FUN_07689("Thank you for playing Master of Magic!");
}

void far FUN_M05F2A(void)
{
    int i;
    FUN_0991C("MAINSCRN");
    g_M52E8 = ((int (far *)(char *, int))FUN_0824A)("MAINSCRN", 0);
    g_M52F0 = ((int (far *)(char *, int))FUN_0824A)("VORTEX", 1);
    g_M52BE = ((int (far *)(char *, int))FUN_0824A)("VORTEX", 2);
    g_M52C2 = ((int (far *)(char *, int))FUN_0824A)("VORTEX", 5);
    g_M52EC = ((int (far *)(char *, int))FUN_0824A)("VORTEX", 4);
    g_M52BA = ((int (far *)(char *, int))FUN_0824A)("VORTEX", 3);
    g_M52F4 = ((int (far *)(char *, int))FUN_0824A)("MAINSCRN", 5);
    FUN_0991C("WIZARDS");
    for (i = 0; i < 14; i++)
        g_M52C6[i] = ((int (far *)(char *, int))FUN_0824A)("WIZARDS", i);
    FUN_0991C("SPELLDAT");
}

int far FUN_M05FEA(void)
{
    register int hit;
    register int done;
    int i;
    int row;
    int cont;
    int newg;
    int quit;
    int first;
    int esc;
    int hof;
    int load;
    char name[30];
    char num[30];
    char buf[30];

    if (g_M52FC != -1) {
        i = g_M52FC;
        g_M52FC = -1;
        return i;
    }
    g_60E0 = -1;
    first = 0;
    g_M52F2 = 0;
    g_M52C4 = -1;
    g_M52E4 = 0;
    g_M206C = 0;
    done = 0;
    g_M64AE = 1;
    if (g_M64AE != 0)
        FUN_06E38();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_12778();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_1278A();
    FUN_0F19E(2, -1);
    FUN_A06B7();
    g_BB7A[0].f_00 = -1;
    g_BB7A[1].f_00 = -1;
    g_BB7A[2].f_00 = -1;
    g_BB7A[3].f_00 = -1;
    g_BB7A[4].f_00 = -1;
    g_M52FE = 0;
    for (i = 1; i < 10; i++) {
        strcpy(name, g_M2859);
        itoa(i, num, 10);
        strcat(name, num);
        strcat(name, g_M285E);
        if (FUN_074B0(name, buf) != 0) {
            if (i < 9) {
                g_M5300[g_M52FE] = i - 1;
                g_M52FE++;
            } else {
                g_M52F2 = 1;
            }
        } else {
            g_M5300[g_M52FE] = -1;
        }
    }
    if (g_M52FE > 0)
        g_M52E4 = 1;
    FUN_1E9D3();
    row = 0;
    if (g_M52E4 != 0) {
        g_M52B6 = FUN_1DCC9(0x6C, 0x96, 0xD3, 0xA1, g_M2077, -1);
        g_BB7A[0].f_00 = 0x275;
        g_BB7A[0].f_02 = 0x6C;
        g_BB7A[0].f_04 = 0x94;
        g_BB7A[0].f_06 = 0xD3;
        g_BB7A[0].f_08 = 0xA2;
    } else {
        g_M52B6 = -1000;
        row = 1;
    }
    if (g_M52F2 != 0) {
        g_M52EE = FUN_1DCC9(0x6C, row * 12 + 0x8A, 0xD3, row * 12 + 0x95, g_M2077, -1);
        g_BB7A[1].f_00 = 0x274;
        g_BB7A[1].f_02 = 0x6C;
        g_BB7A[1].f_04 = row * 12 + 0x8A;
        g_BB7A[1].f_06 = 0xD3;
        g_BB7A[1].f_08 = row * 12 + 0x95;
    } else {
        g_M52EE = -1000;
    }
    g_M52EA = FUN_1DCC9(0x6C, 0xA2, 0xD3, 0xAD, g_M2077, -1);
    g_BB7A[2].f_00 = 0x276;
    g_BB7A[2].f_02 = 0x6C;
    g_BB7A[2].f_04 = 0xA2;
    g_BB7A[2].f_06 = 0xD3;
    g_BB7A[2].f_08 = 0xAD;
    g_M52BC = FUN_1DCC9(0x6C, 0xAE, 0xD3, 0xB9, g_M2077, -1);
    g_BB7A[3].f_00 = 0x31E;
    g_BB7A[3].f_02 = 0x6C;
    g_BB7A[3].f_04 = 0xAE;
    g_BB7A[3].f_06 = 0xD3;
    g_BB7A[3].f_08 = 0xB9;
    g_M52C0 = FUN_1DCC9(0x6C, 0xBA, 0xD3, 0xC7, g_M2077, -1);
    g_BB7A[4].f_00 = 0x277;
    g_BB7A[4].f_02 = 0x6C;
    g_BB7A[4].f_04 = 0xBA;
    g_BB7A[4].f_06 = 0xD3;
    g_BB7A[4].f_08 = 0xC7;
    if (g_M52F2 != 0)
        cont = FUN_1DF57(g_M28C8, -1);
    else
        cont = -1000;
    if (g_M52E4 != 0)
        load = FUN_1DF57(g_M28CA, -1);
    else
        load = -1000;
    newg = FUN_1DF57(g_M28AE, -1);
    hof = FUN_1DF57(g_M28CC, -1);
    quit = FUN_1DF57(g_M28CE, -1);
    esc = FUN_1DF57(g_M28D0, -1);
    FUN_181FC(1, g_M205E);
    FUN_18906(FUN_187EA(), FUN_187F5());
    FUN_1BBD1(g_M52EA);
    FUN_13D92(g_M52E8);
    g_M52C4 = -1;
    FUN_224B9(FUN_M064BA, 2);
    FUN_1A130(g_BB7A, 5);
    FUN_1FC82(4);
    while (done == 0) {
        FUN_07246();
        hit = FUN_1FC38();
        if (hit != 0)
            done = 1;
        if (hit == cont || hit == g_M52EE) {
            done = 1;
            g_M52C4 = 0;
        }
        if (hit == load || hit == g_M52B6) {
            done = 1;
            g_M52C4 = 1;
        }
        if (hit == newg || hit == g_M52EA) {
            done = 1;
            g_M52C4 = 2;
        }
        if (hit == quit || hit == g_M52C0 || hit == esc) {
            done = 1;
            g_M52C4 = 3;
        }
        if (hit == hof || hit == g_M52BC) {
            done = 1;
            g_M52C4 = 4;
        }
        if (g_M52C4 == -1)
            done = 0;
        if (done == 0) {
            FUN_M064BA();
            FUN_225C1();
            if (g_M64AE != 0 && first == 0) {
                FUN_06E70();
                FUN_127E3();
                first = 1;
                g_M64AE = 0;
            }
            FUN_0726C(2);
        }
    }
    FUN_22515();
    FUN_1A147();
    return g_M52C4;
}

void far FUN_M064BA(void)
{
    register int x = 0x7B;
    register int y = 0x8D;
    int hit;
    int row;
    int i;
    int n;

    hit = FUN_1BDB9();
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    n = FUN_13DA9(g_M52E8);
    FUN_13D2C(g_M52E8, 0);
    for (i = 0; i <= n; i++)
        FUN_13913(0, 0, g_M52E8);
    FUN_13913(0, 0x29, g_M52F4);
    if (g_M64AE == 0)
        FUN_M499B0();
    row = 0;
    if (g_M52E4 != 0) {
        if (hit == g_M52B6)
            FUN_13D92(g_M52C2);
        else
            FUN_13D2C(g_M52C2, 1);
        FUN_13913(x, y + 12, g_M52C2);
    } else {
        row = 1;
    }
    if (g_M52F2 != 0) {
        if (hit == g_M52EE)
            FUN_13D92(g_M52F0);
        else
            FUN_13D2C(g_M52F0, 1);
        FUN_13913(x, y + row * 12, g_M52F0);
    }
    if (hit == g_M52EA)
        FUN_13D92(g_M52EC);
    else
        FUN_13D2C(g_M52EC, 1);
    FUN_13913(x, y + 24, g_M52EC);
    if (hit == g_M52BC)
        FUN_13D92(g_M52BE);
    else
        FUN_13D2C(g_M52BE, 1);
    FUN_13913(x, y + 36, g_M52BE);
    if (hit == g_M52C0)
        FUN_13D92(g_M52BA);
    else
        FUN_13D2C(g_M52BA, 1);
    FUN_13913(x, y + 48, g_M52BA);
    g_M206C = (g_M206C + 1) % 20;
}

void far FUN_M06694(void)
{
    "MAINSCRN";
    "VORTEX";
    "WIZARDS";
    "SPELLDAT";
    "C";
    "L";
    "H";
    "Q";
    "\x1b";
    g_M5BAC = FUN_07F20(FUN_082A0("TERRSTAT", 0, 0, 0x302, 6));
}

void far FUN_395EF(void)
{
    g_912C = (struct s_912C far *)FUN_07F20(FUN_082A0("SPELLDAT", 0, 0, 0xD7, 0x24));
}

void far FUN_M066EE(void)
{
    FUN_08C3F("hlpentry", 25, (char *)g_BB7A, 0, 4, 10);
    FUN_1A130(g_BB7A, 4);
}


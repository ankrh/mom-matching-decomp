/*
   FUN_23F14: seeks an open file's 6-byte index entries for the pair (b, a), reads the record it
   points to (a size word, then the rest) into the buffer g_E8E8 and returns that buffer, or 0.
   FUN_23FD3: starts the sound drivers (digital drv, music drv2, from SNDDRV.LBX; BLASTER picks
   types 4/5), sets mode g_82BE, applies optional port/IRQ/DMA overrides, reports failures through
   FUN_24D5D(1..8), allocates the buffers, builds the FAT. file name in g_E908 and returns 1.
   FUN_2467B: plays sound resource pic (checked for its 0xDEAF tag; FUN_24D5D reports errors
   9..16): in mode 2 (g_82BE) its type 1 starts it through FUN_232CC and feeds it entries read
   from file g_E908, its type 2 goes through g_82B0; mode 1 plays type 2 only; returns 1 if off.
   FUN_249D8: returns 0 if g_82AC is clear; otherwise, unless g_82B2 is -2, clamps its argument to
   0..100 and passes it with g_82AE and g_82B2 to FUN_23326 (the original returns no value there).
   FUN_24A20: returns 0 if g_82AC is clear or g_82B2 is -2, else FUN_2331A(g_82AE, g_82B2).
   FUN_24A57: returns 0 if g_82AC is clear; otherwise, unless g_82B2 is -2, calls FUN_23326(g_82AE,
   g_82B2, 0, 1000) when FUN_23314(g_82AE, g_82B2) is 1, then calls FUN_2329C(g_82B0) if g_82B0
   is not -1 and g_82AA is positive (the original returns no value on that path).
   FUN_24ABB: returns 2 if g_82AC is clear or g_82BE is below 2, else FUN_23314(g_82AE, g_82B2).
   FUN_24AEF: returns 0 if g_82AC, g_82A8 or g_82BE is clear; unless g_82A8 is 1 or g_82B2 is -2,
   calls FUN_23308(g_82AE, g_82B2) when FUN_23314 gives 1, then FUN_232D2, and sets g_82B2 to -2
   (its tests of g_82B0 and g_82AA have empty bodies; the original returns no value there).
   FUN_24B6C: calls FUN_22D28("") when g_82AC is set and g_82A8 or g_82AA is nonzero, then
   sets g_82AE and g_82B0 to -1 and clears g_82AC.
   FUN_24BA4: sets g_82BE by mode: 0 calls FUN_24AEF and clears it if g_82A8 is set; 1 calls
   FUN_24AEF and sets it to 1 if g_82A8 is set and g_82AA positive, else 0; 2 sets it to 2, 1 or
   0 as g_82A8 is above 1, 1 or neither.
   FUN_24C1B: parses the BLASTER environment variable, storing each A, I, D and T setting (hex for
   A, decimal for the rest, per g_82C0/g_82C6) through g_82CE; returns 0 if it is missing, empty
   or has no T, else the T value g_E8CA capped at 4.
 */
#include "MOM.H"
unsigned g_E8B0;
char g_E8B2[12];
int g_E8BE;
int g_E8C0;
int g_E8C2;
char g_E8C4[6];
int g_E8CA;
struct Timbre_Entry timbre_entry;
char g_E8D2[22];
int far *g_E8E8;
int far *g_E8EC;
int far *g_E8F0;
int far *g_E8F4;
struct Driver_Description far *g_E8F8;
struct Driver_Description far *music_driver_description;
int far *g_E900;
int far *g_E904;
char g_E908[16];
int g_E918;
int g_82A8 = 0;
int g_82AA = 0;
int g_82AC = 0;
int g_82AE = -1;
int g_82B0 = -1;
int g_82B2 = -2;
char g_82B4[2] = {-2, -1};
long g_82B6 = 0;
char g_82BA[4] = {0, 0, 0, 0};
int g_82BE = 0;
char g_82C0[6] = "AIDT\000";
int g_82C6[4] = {16, 10, 10, 10};
int *g_82CE[4] = {&g_E8BE, &g_E8C0, &g_E8C2, &g_E8CA};

int far *far FUN_23F14(int handle, int b, int a)
{
    if (handle == 0) {
        return 0;
    }
    FUN_09476(handle, 0L, 0);
    /* FUN_09418 is called unprototyped: one call passes a far pointer, another a sixth word */
    do {
        ((void (far *)())FUN_09418)((int)&timbre_entry, 0, 6, 1, handle);
        if (timbre_entry.bank == -1) {
            return 0;
        }
    } while (timbre_entry.bank != b || timbre_entry.patch != a);
    FUN_09476(handle, timbre_entry.offset, 0, 0);
    ((void (far *)())FUN_09418)((int)&g_E8B0, 0, 2, 1, handle, 0);
    *g_E8E8 = g_E8B0;
    ((void (far *)())FUN_09418)(g_E8E8 + 1, g_E8B0 - 2, 1, handle);
    return g_E8E8;
}

int far FUN_23FD3(int drv, int mode, int x1, int y1, int z1, int drv2, int x2, int y2,
                  int z2)
{
    int blaster;
    int pic1;
    int pic2;
    int set1;
    int handle;
    int unused;
    int handle2;
    int handle3;
    int set2;
    int far *buf;
    unsigned long size;
    int newX1;
    int newY1;
    int newZ1;
    int oldX1;
    int oldY1;
    int oldZ1;
    int oldX2;
    int oldZ2;
    int oldY2;
    int newX2;
    int newY2;
    int newZ2;
    unsigned len;

    set1 = 0;
    set2 = 0;
    unused;     /* BCC drops a never-named local; the frame keeps this one's word at bp-0xC */
    g_82A8 = drv;
    g_82AA = drv2;
    if (g_82AC != 0) {
        return 1;
    }
    if (x1 != -1 || y1 != -1 || z1 != -1) {
        set1 = 1;
        newX1 = x1;
        newY1 = y1;
        newZ1 = z1;
    }
    if (x2 != -1 || y2 != -1 || z2 != -1) {
        set2 = 1;
        newX2 = x2;
        newY2 = y2;
        newZ2 = z2;
    }
    if (drv == 0 && drv2 == 0) {
        g_82BE = 0;
        return 1;
    } else if (drv == 1) {
        g_82BE = 1;
    } else {
        if (mode == 1 && drv2 == 0) {
            g_82BE = 0;
            return 1;
        } else {
            g_82BE = 1;
        }
        if (mode == 2 && g_82A8 > 1) {
            g_82BE = 2;
        } else if (drv2 == 0) {
            g_82BE = 0;
            return 1;
        } else {
            g_82BE = 1;
        }
    }
    if (g_82A8 == 4 || g_82A8 == 5) {
        blaster = FUN_24C1B();
        if (blaster == 0) {
            FUN_24D5D(0);
        }
        switch (blaster) {
        case 1:
            g_82A8 = 3;
            drv = 3;
            break;
        case 3:
            g_82A8 = 3;
            drv = 3;
            break;
        case 2:
            g_82A8 = 4;
            drv = 4;
            break;
        case 4:
            g_82A8 = 5;
            drv = 5;
            break;
        }
    }
    if (g_82A8 > 1) {
        g_E8F4 = FUN_07F20(((int (far *)(char *, int))FUN_0824A)("SNDDRV.LBX", (drv - 1) * 2));
    }
    if (g_82AA > 0) {
        g_E8F0 = FUN_07F20(((int (far *)(char *, int))FUN_0824A)("SNDDRV.LBX",
                                                                    (g_82AA - 1) * 2 + 1));
    }
    FUN_22CDD();
    if (g_82A8 > 1) {
        g_82AE = FUN_23031(g_E8F4);
    }
    if (g_82AA > 0) {
        g_82B0 = FUN_23031(g_E8F0);
    }
    if (g_82AE == -1 && g_82A8 > 1) {
        FUN_22D28(0L);
        g_82BE = 0;
        FUN_24D5D(1);
    }
    if (g_82B0 == -1 && g_82AA > 0) {
        FUN_22D28(0L);
        g_82BE = 0;
        FUN_24D5D(2);
    }
    if (g_82A8 > 1) {
        music_driver_description = FUN_2315B(g_82AE);
    }
    if (g_82AA > 0) {
        g_E8F8 = FUN_2315B(g_82B0);
    }
    if (music_driver_description->driver_type != 3 && g_82A8 > 1) {
        FUN_22D28(0L);
        g_82BE = 0;
        FUN_24D5D(3);
    }
    if (g_E8F8->driver_type != 2 && g_82AA > 0) {
        FUN_22D28(0L);
        g_82BE = 0;
        FUN_24D5D(4);
    }
    if (set1) {
        if (z1 != -1) {
            oldZ1 = music_driver_description->dma_channel;
            music_driver_description->dma_channel = newZ1;
        }
        if (x1 != -1) {
            oldX1 = music_driver_description->io_port;
            music_driver_description->io_port = newX1;
        }
        if (y1 != -1) {
            oldY1 = music_driver_description->irq;
            music_driver_description->irq = newY1;
        }
    }
    if (set2) {
        if (z2 != -1) {
            oldZ2 = g_E8F8->dma_channel;
            g_E8F8->dma_channel = newZ2;
        }
        if (x2 != -1) {
            oldX2 = g_E8F8->io_port;
            g_E8F8->io_port = newX2;
        }
        if (y2 != -1) {
            oldY2 = g_E8F8->irq;
            g_E8F8->irq = newY2;
        }
    }
    if (g_82A8 > 1) {
        if (FUN_23181(g_82AE, music_driver_description->io_port, music_driver_description->irq, music_driver_description->dma_channel, music_driver_description->drq) == 0) {
            if (set1) {
                music_driver_description->dma_channel = oldZ1;
                music_driver_description->io_port = oldX1;
                music_driver_description->irq = oldY1;
                if (FUN_23181(g_82AE, music_driver_description->io_port, music_driver_description->irq, music_driver_description->dma_channel,
                              music_driver_description->drq) == 0) {
                    FUN_22D28(0L);
                    g_82BE = 0;
                    FUN_24D5D(5);
                }
            } else {
                FUN_22D28(0L);
                g_82BE = 0;
                FUN_24D5D(6);
            }
        }
    }
    if (g_82AA > 0) {
        if (FUN_23181(g_82B0, g_E8F8->io_port, g_E8F8->irq, g_E8F8->dma_channel, g_E8F8->drq) == 0) {
            if (set2) {
                g_E8F8->dma_channel = oldZ2;
                g_E8F8->io_port = oldX2;
                g_E8F8->irq = oldY2;
                if (FUN_23181(g_82B0, g_E8F8->io_port, g_E8F8->irq, g_E8F8->dma_channel,
                              g_E8F8->drq) == 0) {
                    FUN_22D28(0L);
                    g_82BE = 0;
                    FUN_24D5D(7);
                }
            } else {
                FUN_22D28(0L);
                g_82BE = 0;
                FUN_24D5D(8);
            }
        }
    }
    if (g_82AA > 0) {
        FUN_23187(g_82B0, g_E8F8->io_port, g_E8F8->irq, g_E8F8->dma_channel, g_E8F8->drq);
    }
    if (g_82A8 > 1) {
        FUN_23187(g_82AE, music_driver_description->io_port, music_driver_description->irq, music_driver_description->dma_channel, music_driver_description->drq);
    }
    size = FUN_232C6(g_82AE);
    handle2 = FUN_07B8F((size >> 4) + 1);
    g_82B6 = (long)FUN_07F20(handle2);
    strcpy(g_E908, "FAT.");
    FUN_08211(g_E8D2, 0, music_driver_description->data_suffix);
    strcat(g_E908, g_E8D2);
    len = FUN_232D8(g_82AE);
    if (len > 2000) {
        len = 2000;
    }
    if (len != 0) {
        handle = FUN_07B8F(((unsigned long)len >> 4) + 1);
        buf = FUN_07F20(handle);
        FUN_232DE(g_82AE, buf, len);
    }
    g_82AC = 1;
    handle3 = FUN_07B8F(20);
    g_E8E8 = FUN_07F20(handle3);
    if (g_82A8 == 9) {
        pic1 = ((int (far *)(char *, int))FUN_0824A)("SNDDRV.LBX", 20);
        FUN_2467B(pic1);
        while (FUN_24ABB() != 2) {
        }
    }
    if (g_82A8 == 10) {
        pic2 = ((int (far *)(char *, int))FUN_0824A)("SNDDRV.LBX", 21);
        FUN_2467B(pic2);
        while (FUN_24ABB() != 2) {
        }
    }
    return 1;
}
int far FUN_2467B(int pic)
{
    int type;
    unsigned entry;

    if (g_82AC == 0 || g_82BE == 0) {
        return 1;
    }
    if (g_82BE == 2) {
        if (FUN_07A3D(pic, 0) != 0xDEAF) {
            FUN_22D28(0L);
            FUN_24D5D(9);
        }
        type = FUN_07A3D(pic, 2);
        pic++;
        if (type == 1) {
            if (g_82A8 < 2) {
                return 1;
            }
            FUN_24AEF();
            g_E904 = FUN_07F20(pic);
            if (g_E904 == 0) {
                FUN_22D28(0L);
                FUN_24D5D(10);
            }
            if ((g_82B2 = FUN_232CC(g_82AE, g_E904, 0, g_82B6, 0L)) == -1) {
                FUN_24D5D(11);
            }
            if (g_82A8 != 10) {
                g_E918 = FUN_093A1(g_E908, "rb");
                while ((entry = FUN_232E4(g_82AE, g_82B2)) != 0xFFFF) {
                    g_E8EC = FUN_23F14(g_E918, entry >> 8, entry & 0xFF);
                    if (g_E8EC != 0) {
                        FUN_232EA(g_82AE, entry >> 8, entry & 0xFF, g_E8EC);
                    } else {
                        FUN_22D28(0L);
                        FUN_24D5D(12);
                    }
                }
                if (g_E918 != 0) {
                    FUN_0948C(g_E918);
                }
            }
            FUN_23302(g_82AE, g_82B2);
        } else if (type == 2) {
            if (g_82AA == 0) {
                return 1;
            }
            g_E900 = FUN_07F20(pic);
            if (g_E900 == 0) {
                FUN_22D28(0L);
                FUN_24D5D(13);
            }
            if (FUN_07A3D(pic - 1, 4) != 0xDEAD) {
                if (g_82B0 != -1 && g_82AA > 0) {
                    FUN_2329C(g_82B0);
                }
                FUN_07A7D(pic - 1, 4, 0xDEAD);
                FUN_2328A(g_82B0, g_E900, -1);
            }
            FUN_23284(g_82B0, g_E900, -1);
            FUN_23296(g_82B0);
        } else {
            FUN_24D5D(14);
        }
    }
    if (g_82BE == 1) {
        if (g_82AA == 0) {
            return 1;
        }
        if (FUN_07A3D(pic, 0) != 0xDEAF) {
            FUN_22D28(0L);
            FUN_24D5D(15);
        }
        type = FUN_07A3D(pic, 2);
        pic++;
        if (type == 2) {
            g_E900 = FUN_07F20(pic);
            if (g_E900 == 0) {
                FUN_22D28(0L);
                FUN_24D5D(16);
            }
            if (FUN_07A3D(pic - 1, 4) != 0xDEAD) {
                if (g_82B0 != -1 && g_82AA > 0) {
                    FUN_2329C(g_82B0);
                }
                FUN_2328A(g_82B0, g_E900, -1);
                FUN_07A7D(pic - 1, 4, 0xDEAD);
            }
            FUN_23284(g_82B0, g_E900, -1);
            FUN_23296(g_82B0);
        }
    }
}
int far FUN_249D8(int level)
{
    int clamped;

    if (g_82AC == 0) {
        return 0;
    }
    if (g_82B2 != -2) {
        if (level < 0) {
            level = 0;
        }
        if (level > 100) {
            level = 100;
        }
        clamped = level;
        FUN_23326(g_82AE, g_82B2, clamped, 0);
    }
}

int far FUN_24A20(void)
{
    int result;

    if (g_82AC == 0) {
        return 0;
    }
    if (g_82B2 != -2) {
        result = FUN_2331A(g_82AE, g_82B2);
        return result;
    } else {
        return 0;
    }
}

int far FUN_24A57(void)
{
    int volume;

    if (g_82AC == 0) {
        return 0;
    }
    if (g_82B2 != -2) {
        volume = 0;
        if (FUN_23314(g_82AE, g_82B2) == 1) {
            FUN_23326(g_82AE, g_82B2, volume, 1000);
        }
    }
    if (g_82B0 != -1 && g_82AA > 0) {
        FUN_2329C(g_82B0);
    }
}

int far FUN_24ABB(void)
{
    int result;

    if (g_82AC == 0 || g_82BE < 2) {
        return 2;
    }
    result = FUN_23314(g_82AE, g_82B2);
    return result;
}

int far FUN_24AEF(void)
{
    if (g_82AC == 0) {
        return 0;
    }
    if (g_82A8 == 0 || g_82BE == 0) {
        return 0;
    }
    if (g_82A8 == 1) {
        if (g_82B0 != -1 && g_82AA > 0) {
        }
    } else {
        if (g_82B2 != -2) {
            if (FUN_23314(g_82AE, g_82B2) == 1) {
                FUN_23308(g_82AE, g_82B2);
            }
            FUN_232D2(g_82AE, g_82B2);
            g_82B2 = -2;
        }
        if (g_82B0 != -1) {
        }
    }
}

void far FUN_24B6C(void)
{
    if ((g_82A8 != 0 || g_82AA != 0) && g_82AC != 0) {
        FUN_22D28("");
    }
    g_82AE = -1;
    g_82B0 = -1;
    g_82AC = 0;
}

void far FUN_24BA4(int mode)
{
    switch (mode) {
    case 0:
        if (g_82A8 != 0) {
            FUN_24AEF();
            g_82BE = 0;
        }
        break;
    case 1:
        if (g_82A8 != 0 && g_82AA > 0) {
            FUN_24AEF();
            g_82BE = 1;
        } else {
            FUN_24AEF();
            g_82BE = 0;
        }
        break;
    case 2:
        if (g_82A8 > 1) {
            g_82BE = 2;
        } else if (g_82A8 == 1) {
            g_82BE = 1;
        } else {
            g_82BE = 0;
        }
        break;
    }
}

int far FUN_24C1B(void)
{
    int digit;
    int key;
    int ch;
    int value;
    int pos;
    char *env;
    char buf[128];
    int i;
    int j;

    env = getenv("BLASTER");
    if (env == 0) {
        return 0;
    }
    strncpy(buf, env, 127);
    if (strlen(buf) == 0) {
        return 0;
    }
    strupr(buf);
    for (i = 0; i < strlen(buf); i++) {
        if (i == 0 || buf[i] == ' ') {
            i += buf[i] == ' ' ? 1 : 0;
            key = buf[i];
            for (j = 0; j < 4; j++) {
                if (g_82C0[j] == key) {
                    pos = i + 1;
                    value = 0;
                    do {
                        ch = buf[pos];
                        pos++;
                        for (digit = 0; digit < g_82C6[j]; digit++) {
                            if (toupper(ch) == "0123456789ABCDEF"[digit]) {
                                value = g_82C6[j] * value + digit;
                            }
                        }
                    } while (isalnum(ch));
                    *g_82CE[j] = value;
                    break;
                }
            }
        }
    }
    if (g_E8CA == 0) {
        return 0;
    }
    if (g_E8CA > 4) {
        g_E8CA = 4;
    }
    return g_E8CA;
}

#pragma option -a
void far FUN_24D5D(int error)
{
    char msg[120];

    switch (error) {
    case 0:
        strcpy(msg, "You selected an invalid sound driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 1:
        strcpy(msg, "You selected an invalid sound driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 2:
        strcpy(msg, "You selected an invalid digi driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 3:
        strcpy(msg, "Sound driver is not a valid XMIDI driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 4:
        strcpy(msg, "Digi driver is not a valid DSP driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 5:
        strcpy(msg, "Music ");
        strcpy(msg, "I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 6:
        strcpy(msg, "Music I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 7:
        strcpy(msg, "Digi Driver ");
        strcpy(msg, "I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 8:
        strcpy(msg, "Digi Driver ");
        strcpy(msg, "I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 9:
        strcpy(msg, "Not a valid sound file");
        break;
    case 10:
        strcpy(msg, "Couldn't load XMIDI file");
        break;
    case 11:
        strcpy(msg, "Sequence did not register");
        break;
    case 12:
        strcpy(msg, "Timbre not found");
        break;
    case 13:
        strcpy(msg, "Could not load");
        strcat(msg, " sound file");
        break;
    case 14:
        strcpy(msg, "Not a valid");
        strcat(msg, " sound file");
        break;
    case 15:
        strcpy(msg, "Not a valid");
        strcat(msg, " sound file");
        break;
    case 16:
        strcpy(msg, "Could not load sound file");
        break;
    }
    FUN_07689(msg);
}
#pragma option -a-



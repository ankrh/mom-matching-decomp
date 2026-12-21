/*
 * FUN_0824A: calls FUN_08361 with the given name and entry and three zero arguments.
 * FUN_08266: loads the given LBX entry into the given segment via FUN_08361 (arguments 1, 0)
 *   and returns its result.
 * FUN_08283: like FUN_08266 but with arguments 2, 0 to FUN_08361; returns its result.
 * FUN_082A0: loads records of an LBX entry into new memory via FUN_08777 (mode 0) and returns
 *   its result.
 * FUN_082C2: loads records of an LBX entry into the given block via FUN_08777 (mode 1) and
 *   returns its result.
 * FUN_082E5: appends records of an LBX entry to the end of the given block via FUN_08777
 *   (mode 2) and returns its result.
 * FUN_08308: calls FUN_08361 with the given name and entry and arguments 0, 0, 1.
 * FUN_08325: like FUN_08266 but with arguments 1, 1 to FUN_08361; returns its result.
 * FUN_08343: like FUN_08266 but with arguments 2, 1 to FUN_08361; returns its result.
 * FUN_08361: loads an LBX entry into new memory, a given block, or the end of a block.
 * FUN_08777: loads records first..first+count-1 of an LBX entry (opening NAME.LBX and reading
 *   its header if needed) into new memory, a given block or the end of a given block (mode 0, 1,
 *   2), checking record size and count; returns the segment, or FUN_0A46A's result if nonzero.
 * FUN_08C3F: like FUN_08777, but reads records first..first+count-1 of an LBX entry into the
 *   given near buffer (count * record size, modulo 60000 bytes), unless FUN_0A72C handles it.
 * FUN_08F6E: opens NAME.LBX (reading its header at offset 0, or 0x200 when flag is set and
 *   g_7392 is not 2) if needed, stores an entry's file offset and size in *start and *size, and
 *   returns the file handle g_7390.
 * FUN_09187: copies the given string into the buffer g_7394 via FUN_06637.
 * FUN_0919A: builds an LBX error message ("NAME.LBX [entry N] " plus the text for error code
 *   1..16, some with free memory or missing pages) and exits with it via FUN_07689.
 * FUN_09359: upper-cases a file name in place (bytes above 0x60 lose 0x20) and turns every '.'
 *   into a 0, so the string ends before the extension.
 * FUN_09396: sets g_E5CE, the free memory in K that FUN_0919A's "Insufficient memory" message
 *   asks for.
 */
#include "MOM.H"
int g_E5CE;
int g_E5D0;
int g_E5D2;
int g_E5D4;
char g_E5D6[16];
int g_738E = 0;
int g_7390 = -1;
int g_7392 = 0;
char g_7394[50] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

char g_73C6[] = ".LBX";
void far FUN_0824A(char *name, int entry)
{
    FUN_08361(name, entry, 0, 0, 0);
}
int far FUN_08266(char *name, int entry, int seg)
{
    FUN_08361(name, entry, seg, 1, 0);  /* result stays in AX: no return, no jmp to the epilogue */
}
int far FUN_08283(char *name, int entry, int seg)
{
    FUN_08361(name, entry, seg, 2, 0);  /* result stays in AX: no return, no jmp to the epilogue */
}
int far FUN_082A0(char *name, int entry, unsigned first, unsigned count, int recsize)
{
    FUN_08777(name, entry, 0, 0, first, count, recsize);  /* result stays in AX: no return */
}
int far FUN_082C2(char *name, int entry, int seg, unsigned first, unsigned count, int recsize)
{
    FUN_08777(name, entry, seg, 1, first, count, recsize);  /* result stays in AX: no return */
}
int far FUN_082E5(char *name, int entry, int seg, unsigned first, unsigned count, int recsize)
{
    FUN_08777(name, entry, seg, 2, first, count, recsize);  /* result stays in AX: no return */
}
void far FUN_08308(char *name, int entry)
{
    FUN_08361(name, entry, 0, 0, 1);
}
int far FUN_08325(char *name, int entry, int seg)
{
    FUN_08361(name, entry, seg, 1, 1);  /* result stays in AX: no return, no jmp to the epilogue */
}
int far FUN_08343(char *name, int entry, int seg)
{
    FUN_08361(name, entry, seg, 2, 1);  /* result stays in AX: no return, no jmp to the epilogue */
}
int far FUN_08361(char *name, int entry, int seg, int mode, int flag)
{
    int result;
    int offs;
    int hdr;
    unsigned paras;
    int dst;
    unsigned chunk;
    long pos;
    long start;
    long end;
    long size;
    char file[20];
    char path[60];

    if (entry < 0) {
        FUN_0919A(name, 1, entry);
    }
    if (g_738E == 0) {
        g_738E = 1;
        g_E5D4 = FUN_07C2E(32);
    }
    FUN_09359(name);
    if (flag == 0 || g_7392 == 2) {
        hdr = 0;
    } else {
        hdr = 1;
    }
    result = FUN_09FCB((int)name, entry, seg, mode, hdr);
    if (result == 0) {
        if (g_7390 == -1 || FUN_06659(name, g_E5D6) != 0 || g_E5D2 != hdr) {
            g_E5D2 = hdr;
            if (g_7390 != -1) {
                FUN_08156(g_7390);
            }
            FUN_06637(g_E5D6, name);
            FUN_06637(file, name);
            FUN_065FE(file, g_73C6);
            g_7390 = FUN_08136(file);
            if (g_7390 == 0) {
                if (g_7394[0] == 0) {
                    FUN_0919A(name, 1, entry);
                }
                FUN_06637(path, g_7394);
                FUN_065FE(path, file);
                g_7390 = FUN_08136(path);
                if (g_7390 == 0) {
                    FUN_0919A(name, 1, entry);
                }
            }
            if (g_E5D2) {
                pos = 0x200;
            } else {
                pos = 0;
            }
            if (!FUN_0816A(pos, g_7390)) {
                FUN_0919A(name, 2, entry);
            } else {
                FUN_081BC(g_E5D4, 0x200, g_7390);
            }
            if (FUN_07A3D(g_E5D4, 2) != (int)0xFEAD) {
                FUN_0919A(name, 7, entry);
            }
            g_E5D0 = FUN_07A3D(g_E5D4, 0);
        }
        if (entry >= g_E5D0) {
            FUN_0919A(name, 8, entry);
        }
        offs = entry * 4 + 8;
        start = FUN_07A4F(g_E5D4, offs);
        end = FUN_07A4F(g_E5D4, offs + 4);
        size = end - start;
        if (!FUN_0816A(start, g_7390)) {
            FUN_0919A(g_E5D6, 2, entry);
        }
        paras = size / 16 + 1;
        switch (mode) {
        case 0:
            result = FUN_07C78(paras);
            if (result == 0) {
                FUN_0919A(name, 3, entry);
            }
            break;
        case 1:
            if (!FUN_07A02(seg)) {
                FUN_0919A(name, 2, entry);
            }
            if (FUN_07A3D(seg, 8) - 1 < paras) {
                FUN_0919A(name, 4, entry, paras - FUN_07A3D(seg, 8) + 1);
            }
            result = seg + 1;
            FUN_07A7D(seg, 10, paras + 1);
            break;
        case 2:
            if (!FUN_07A02(seg)) {
                FUN_0919A(name, 2, entry);
            }
            if (FUN_07EED(seg) < paras) {
                FUN_0919A(name, 5, entry, paras - FUN_07EED(seg));
            }
            result = seg + FUN_07A3D(seg, 10);
            FUN_07A7D(seg, 10, paras + FUN_07A3D(seg, 10));
            break;
        }
        dst = result;
        chunk = 0x8000;
        while (size >= 0x8000L) {
            size -= 0x8000L;
            if (FUN_081BC(dst, chunk, g_7390) == 0) {
                FUN_0919A(name, 2, entry);
            }
            dst += 0x800;
        }
        if (size > 0) {
            chunk = size;
            if (FUN_081BC(dst, chunk, g_7390) == 0) {
                FUN_0919A(name, 2, entry);
            }
        }
    }
    FUN_07795();
    return result;
}

int far FUN_08777(char *name, int entry, int seg, int mode, unsigned first, unsigned count,
                  int recsize)
{
    int result;
    int off;
    int index;
    unsigned nrec;
    unsigned paras;
    int dseg;
    unsigned chunk;
    unsigned recsz;
    long pos;
    long start;
    long end;
    long size;
    char base[20];
    char path[80];

    if (entry < 0) {
        FUN_0919A(name, 1, entry);
    }
    if (g_738E == 0) {
        g_738E = 1;
        g_E5D4 = FUN_07C2E(32);
    }
    FUN_09359(name);
    result = FUN_0A46A((int)name, entry, seg, mode, first, count, recsize);
    index = 0;
    if (result == 0) {
        if (g_7390 == -1 || FUN_06659(name, g_E5D6) != 0 || g_E5D2 != index) {
            g_E5D2 = index;
            if (g_7390 != -1) {
                FUN_08156(g_7390);
            }
            FUN_06637(g_E5D6, name);
            FUN_06637(base, name);
            FUN_065FE(base, g_73C6);
            g_7390 = FUN_08136(base);
            if (g_7390 == 0) {
                if (g_7394[0] == 0) {
                    FUN_0919A(name, 1, entry);
                }
                FUN_06637(path, g_7394);
                FUN_065FE(path, base);
                g_7390 = FUN_08136(path);
                if (g_7390 == 0) {
                    FUN_0919A(name, 1, entry);
                }
            }
            if (g_7390 == 0) {
                FUN_0919A(name, 1, entry);
            }
            pos = 0;
            if (FUN_0816A(pos, g_7390) == 0) {
                FUN_0919A(name, 2, entry);
            } else {
                FUN_081BC(g_E5D4, 0x200, g_7390);
            }
            if (FUN_07A3D(g_E5D4, 2) != (int)0xFEAD) {
                FUN_0919A(name, 7, entry);
            }
            g_E5D0 = FUN_07A3D(g_E5D4, 0);
        }
        if (entry >= g_E5D0) {
            FUN_0919A(name, 8, entry);
        }
        off = entry * 4 + 8;
        start = FUN_07A4F(g_E5D4, off);
        end = FUN_07A4F(g_E5D4, off + 4);
        size = end - start;
        if (FUN_0816A(start, g_7390) == 0) {
            FUN_0919A(g_E5D6, 2, entry);
        }
        FUN_081E9(&nrec, 2, g_7390);
        FUN_081E9(&recsz, 2, g_7390);
        if (recsz == 0 || recsize != recsz) {
            FUN_0919A(g_E5D6, 9, entry);
        }
        if (first + count > nrec) {
            FUN_0919A(g_E5D6, 10, entry);
        }
        start += (long)first * recsz + 4;
        if (FUN_0816A(start, g_7390) == 0) {
            FUN_0919A(g_E5D6, 2, entry);
        }
        size = (long)count * recsz;
        paras = size / 16 + 1;
        switch (mode) {
        case 0:
            result = FUN_07C78(paras);
            if (result == 0) {
                FUN_0919A(name, 3, entry);
            }
            break;
        case 1:
            if (FUN_07A02(seg) == 0) {
                FUN_0919A(name, 2, entry);
            }
            if (FUN_07A3D(seg, 8) - 1 < paras) {
                FUN_0919A(name, 4, entry, paras - FUN_07A3D(seg, 8) + 1);
            }
            result = seg + 1;
            FUN_07A7D(seg, 10, paras + 1);
            break;
        case 2:
            if (FUN_07A02(seg) == 0) {
                FUN_0919A(name, 2, entry);
            }
            if (FUN_07EED(seg) < paras) {
                FUN_0919A(name, 5, entry, paras - FUN_07EED(seg));
            }
            result = seg + FUN_07A3D(seg, 10);
            FUN_07A7D(seg, 10, paras + FUN_07A3D(seg, 10));
            break;
        }
        dseg = result;
        chunk = 0x8000;
        while (size >= 0x8000L) {
            size -= 0x8000L;
            if (FUN_081BC(dseg, chunk, g_7390) == 0) {
                FUN_0919A(name, 2, entry);
            }
            dseg += 0x800;
        }
        if (size > 0) {
            chunk = size;
            if (FUN_081BC(dseg, chunk, g_7390) == 0) {
                FUN_0919A(name, 2, entry);
            }
        }
    }
    FUN_07795();
    return result;
}
void far FUN_08C3F(char *name, int entry, char *buf, int first, int count, int recsize)
{
    int result;
    int off;
    int index;
    unsigned nrec;
    unsigned nbytes;
    unsigned recsz;
    long pos;
    long start;
    long end;
    long size;
    char base[20];
    char path[80];

    if (entry < 0) {
        FUN_0919A(name, 1, entry);
    }
    if (g_738E == 0) {
        g_738E = 1;
        g_E5D4 = FUN_07C2E(32);
    }
    FUN_09359(name);
    result = FUN_0A72C((int)name, entry, (int)buf, first, count, recsize);
    index = 0;
    if (result == 0) {
        if (g_7390 == -1 || FUN_06659(name, g_E5D6) != 0 || g_E5D2 != index) {
            g_E5D2 = index;
            if (g_7390 != -1) {
                FUN_08156(g_7390);
            }
            FUN_06637(g_E5D6, name);
            FUN_06637(base, name);
            FUN_065FE(base, g_73C6);
            g_7390 = FUN_08136(base);
            if (g_7390 == 0) {
                if (g_7394[0] == 0) {
                    FUN_0919A(name, 1, entry);
                }
                FUN_06637(path, g_7394);
                FUN_065FE(path, base);
                g_7390 = FUN_08136(path);
                if (g_7390 == 0) {
                    FUN_0919A(name, 1, entry);
                }
            }
            pos = 0;
            if (FUN_0816A(pos, g_7390) == 0) {
                FUN_0919A(name, 2, entry);
            } else {
                FUN_081BC(g_E5D4, 0x200, g_7390);
            }
            if (FUN_07A3D(g_E5D4, 2) != (int)0xFEAD) {
                FUN_0919A(name, 7, entry);
            }
            g_E5D0 = FUN_07A3D(g_E5D4, 0);
        }
        if (entry >= g_E5D0) {
            FUN_0919A(name, 8, entry);
        }
        off = entry * 4 + 8;
        start = FUN_07A4F(g_E5D4, off);
        end = FUN_07A4F(g_E5D4, off + 4);
        size = end - start;
        if (FUN_0816A(start, g_7390) == 0) {
            FUN_0919A(g_E5D6, 2, entry);
        }
        FUN_081E9(&nrec, 2, g_7390);
        FUN_081E9(&recsz, 2, g_7390);
        if (recsz == 0 || recsize != recsz) {
            FUN_0919A(g_E5D6, 9, entry);
        }
        if (first + count > nrec) {
            FUN_0919A(g_E5D6, 10, entry);
        }
        start += (long)first * recsz + 4;
        if (FUN_0816A(start, g_7390) == 0) {
            FUN_0919A(g_E5D6, 2, entry);
        }
        size = (long)count * recsz;
        nbytes = size % 60000L;
        if (FUN_081E9(buf, nbytes, g_7390) == 0) {
            FUN_0919A(name, 2, entry);
        }
    }
    FUN_07795();
}
int far FUN_08F6E(char *name, int entry, long *start, long *size, int flag)
{
    int index;
    int off;
    long end;
    long pos;
    char base[20];
    char path[80];

    if (entry < 0) {
        FUN_0919A(name, 1, entry);
    }
    if (g_738E == 0) {
        g_738E = 1;
        g_E5D4 = FUN_07C2E(32);
    }
    FUN_09359(name);
    if (flag == 0 || g_7392 == 2) {
        index = 0;
    } else {
        index = 1;
    }
    if (g_7390 == -1 || FUN_06659(name, g_E5D6) != 0 || g_E5D2 != index) {
        g_E5D2 = index;
        if (g_7390 != -1) {
            FUN_08156(g_7390);
        }
        FUN_06637(g_E5D6, name);
        FUN_06637(base, name);
        FUN_065FE(base, g_73C6);
        g_7390 = FUN_08136(base);
        if (g_7390 == 0) {
            if (g_7394[0] == 0) {
                FUN_0919A(name, 1, entry);
            }
            FUN_06637(path, g_7394);
            FUN_065FE(path, base);
            g_7390 = FUN_08136(path);
            if (g_7390 == 0) {
                FUN_0919A(name, 1, entry);
            }
        }
        if (g_E5D2 != 0) {
            pos = 0x200;
        } else {
            pos = 0;
        }
        if (FUN_0816A(pos, g_7390) == 0) {
            FUN_0919A(name, 2, entry);
        } else {
            FUN_081BC(g_E5D4, 0x200, g_7390);
        }
        if (FUN_07A3D(g_E5D4, 2) != (int)0xFEAD) {
            FUN_0919A(name, 7, entry);
        }
        g_E5D0 = FUN_07A3D(g_E5D4, 0);
    }
    if (entry >= g_E5D0) {
        FUN_0919A(name, 8, entry);
    }
    off = entry * 4 + 8;
    *start = FUN_07A4F(g_E5D4, off);
    end = FUN_07A4F(g_E5D4, off + 4);
    *size = end - *start;
    return g_7390;
}
void far FUN_09187(char *s)
{
    FUN_06637(g_7394, s);
}
void far FUN_0919A(char *name, int code, int entry, int extra)
{
    char msg[120];
    char num[20];

    FUN_06637(msg, name);
    FUN_05CD0(entry, num, 10);
    FUN_065FE(msg, ".LBX [entry ");
    FUN_065FE(msg, num);
    FUN_065FE(msg, "] ");
    switch (code) {
    case 1:
        FUN_065FE(msg, " could not be found.");
        break;
    case 2:
        FUN_065FE(msg, " has been corrupted.");
        break;
    case 3:
        FUN_06637(msg, "Insufficient memory. You need at least ");
        FUN_05CD0(g_E5CE, num, 10);
        FUN_065FE(msg, num);
        FUN_065FE(msg, "K free. Try removing all TSR's.");
        break;
    case 4:
        FUN_065FE(msg, " was not properly allocated or has been corrupted.");
        break;
    case 5:
        FUN_065FE(msg, " failed to reload. Allocation too small by ");
        FUN_05CD0(extra, num, 10);
        FUN_065FE(msg, num);
        FUN_065FE(msg, " pages");
        break;
    case 7:
        FUN_065FE(msg, " is not an LBX file");
        break;
    case 8:
        FUN_065FE(msg, " exceeds number of LBX entries");
        break;
    case 9:
        FUN_065FE(msg, " has an incorrect record size");
        break;
    case 10:
        FUN_065FE(msg, " exceeds number of defined records");
        break;
    case 11:
        FUN_06637(msg, name);
        FUN_065FE(msg, g_73C6);
        FUN_065FE(msg, " cannot be reloaded into EMS w/o being first released.");
        break;
    case 12:
        FUN_065FE(msg, " EMM loading error. Insufficient EMM.");
        break;
    case 13:
        FUN_065FE(msg, " Only pictures may be loaded into reserved EMM");
        break;
    case 14:
        FUN_065FE(msg, " EMM loading error. Insufficient EMM.");
        FUN_065FE(msg, " (Reserved EMM) ");
    case 15:
        FUN_065FE(msg, " LBX to");
        FUN_065FE(msg, " EMM loading error. Insufficient EMM.");
        FUN_065FE(msg, " (Reserved EMM) ");
        break;
    case 16:
        FUN_065FE(msg, " Vga file animation frames cannot exceed 65536 bytes");
    }
    FUN_07689(msg);
}

void far FUN_09359(char *s)
{
    int i;

    for (i = 0; s[i] != 0; i++) {
        if (s[i] > 0x60) {
            s[i] -= 0x20;
        }
        if (s[i] == '.') {
            s[i] = 0;
        }
    }
}
void far FUN_09396(int n)
{
    g_E5CE = n;
}





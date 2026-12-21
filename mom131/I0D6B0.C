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
 * FUN_0919A: builds an LBX error message ("NAME.LBX [entry N] " plus the text for error code
 *   1..16, some with free memory or missing pages) and exits with it via FUN_07689.
 *   Same text as WIZARDS.EXE's copy; ITEMMAKE.EXE has no g_7394 path buffer, so this file omits it.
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
int far FUN_08361(char * p1, int p2, int p3, int p4, int p5)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_08777(char * p1, int p2, int p3, int p4, unsigned p5, unsigned p6, int p7)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0);
}

void far FUN_08C3F(char * p1, int p2, char * p3, int p4, int p5, int p6)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0);
}

int far FUN_08F6E(char * p1, int p2, long * p3, long * p4, int p5)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_0919A(char *name, int code, int entry, int extra)
{
    char msg[120];
    char num[20];

    strcpy(msg, name);
    itoa(entry, num, 10);
    strcat(msg, ".LBX [entry ");
    strcat(msg, num);
    strcat(msg, "] ");
    switch (code) {
    case 1:
        strcat(msg, " could not be found.");
        break;
    case 2:
        strcat(msg, " has been corrupted.");
        break;
    case 3:
        strcpy(msg, "Insufficient memory. You need at least ");
        itoa(g_E5CE, num, 10);
        strcat(msg, num);
        strcat(msg, "K free. Try removing all TSR's.");
        break;
    case 4:
        strcat(msg, " was not properly allocated or has been corrupted.");
        break;
    case 5:
        strcat(msg, " failed to reload. Allocation too small by ");
        itoa(extra, num, 10);
        strcat(msg, num);
        strcat(msg, " pages");
        break;
    case 7:
        strcat(msg, " is not an LBX file");
        break;
    case 8:
        strcat(msg, " exceeds number of LBX entries");
        break;
    case 9:
        strcat(msg, " has an incorrect record size");
        break;
    case 10:
        strcat(msg, " exceeds number of defined records");
        break;
    case 11:
        strcpy(msg, name);
        strcat(msg, g_73C6);
        strcat(msg, " cannot be reloaded into EMS w/o being first released.");
        break;
    case 12:
        strcat(msg, " EMM loading error. Insufficient EMM.");
        break;
    case 13:
        strcat(msg, " Only pictures may be loaded into reserved EMM");
        break;
    case 14:
        strcat(msg, " EMM loading error. Insufficient EMM.");
        strcat(msg, " (Reserved EMM) ");
    case 15:
        strcat(msg, " LBX to");
        strcat(msg, " EMM loading error. Insufficient EMM.");
        strcat(msg, " (Reserved EMM) ");
        break;
    case 16:
        strcat(msg, " Vga file animation frames cannot exceed 65536 bytes");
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

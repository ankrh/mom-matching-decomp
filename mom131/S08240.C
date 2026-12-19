/*
 * FUN_0824A: calls FUN_08361 with the given name and entry and three zero arguments.
 * FUN_08266: loads the given LBX entry into the given segment via FUN_08361 (arguments 1, 0)
 *   and returns its result.
 * FUN_08283: like FUN_08266 but with arguments 2, 0 to FUN_08361; returns its result.
 * FUN_08308: calls FUN_08361 with the given name and entry and arguments 0, 0, 1.
 * FUN_08325: like FUN_08266 but with arguments 1, 1 to FUN_08361; returns its result.
 * FUN_08343: like FUN_08266 but with arguments 2, 1 to FUN_08361; returns its result.
 * FUN_09187: copies the given string into the buffer g_7394 via FUN_06637.
 * FUN_0919A: builds an LBX error message ("NAME.LBX [entry N] " plus the text for error code
 *   1..16, some with free memory or missing pages) and exits with it via FUN_07689.
 * FUN_09359: upper-cases a file name in place (bytes above 0x60 lose 0x20) and turns every '.'
 *   into a 0, so the string ends before the extension.
 */
#include "MOM.H"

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
/* placeholder */
int far FUN_08361(char *name, int entry, int a, int b, int c)
{
    return 0;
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




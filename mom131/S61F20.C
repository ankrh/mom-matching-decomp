/* FUN_62050 finds a matching active record and passes it to FUN_62084, or returns 1 if none exists.
   FUN_62B9B selects "an" or "a" according to the first character of a string.
   FUN_62B5C increments a count and appends a list separator when needed.
   FUN_62B1B adds a g_9CC0 record's f_0A and f_0C amounts to the supplied player.
   FUN_61F20 finds the first active g_9CC0 record matching three supplied values, or returns -1.
   FUN_61F97 deactivates a record and, if its type is zero, the first active record at its coordinates.
   Maps the signed byte at +4 of record idx of the 0x18-byte table at g_9CC0 to 0..4; other
   values draw FUN_0FFA8(5) - 1. */
#include "MOM.H"

int far FUN_61F20(int p1, int p2, int p3)
{
    register int result = -1;
    register int i;
    for (i = 0; i < 102 && result == -1; i++) {
        if (g_9CC0[i].f_02 == p3 && g_9CC0[i].f_03 == 1 &&
            g_9CC0[i].f_01 == p2 && g_9CC0[i].f_00 == p1)
            result = i;
    }
    return result;
}

void far FUN_61F97(int p1)
{
    register int idx = p1;
    register int found;
    register int i;
    g_9CC0[idx].f_03 = 0;
    if (g_9CC0[idx].f_04 == 0) {
        found = -1;
        for (i = 0; i < 102 && found == -1; i++) {
            if (g_9CC0[i].f_03 == 1 && g_9CC0[i].f_01 == g_9CC0[idx].f_01 &&
                g_9CC0[i].f_00 == g_9CC0[idx].f_00) {
                g_9CC0[i].f_03 = 0;
                found = 0;
            }
        }
    }
}

int far FUN_62050(int p1, int p2, int p3, int p4)
{
    register int idx = FUN_61F20(p1, p2, p3);
    register int result = 1;
    if (idx != -1)
        result = FUN_62084(idx, p4);
    return result;
}

int far FUN_62084(int p1, int p2)
{
    "MUSIC";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_623EE(void)
{
    "You have found ";
    ".";
    "  Scouts have spotted ";
    " within the ";
    ".  Do you wish to enter?";
    "RELOAD";
    "RESOURCE";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, 0, 0, 0, 0);
}

void far FUN_62617(void)
{
    "Inside you find ";
    "absolutely nothing";
    " gold";
    " mana crystals";
    "a prisoner";
    " spell";
    " spell book";
    "a retort of ";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_62B1B(int p1, int p2)
{
    register int idx = p1;
    register int player = p2;
    FUN_40478(player, g_9CC0[idx].f_0A);
    FUN_404EC(player, g_9CC0[idx].f_0C);
}

void far FUN_62B5C(int * p1, int p2, char * p3)
{
    register int *count = p1;
    register char *text = p3;
    *count = *count + 1;
    if (*count == p2) {
        if (*count > 1)
            FUN_065FE(text, " and ");
    } else {
        if (*count > 1)
            FUN_065FE(text, ", ");
    }
}

char *far FUN_62B9B(int p1)
{
    register char *p = (char *)p1;
    char *words[3];
    words[0] = g_4B63;
    words[1] = g_4B61;
    if (*p == 'A' || *p == 'a' || *p == 'E' || *p == 'e' ||
        *p == 'I' || *p == 'i' || *p == 'O' || *p == 'o' ||
        *p == 'U' || *p == 'u')
        return words[0];
    else
        return words[1];
}

void far FUN_62BF2(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0);
}

void far FUN_62F3C(void)
{
    "Y";
    "N";
    "\033";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_63138(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6334B(void)
{
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0);
}

int far FUN_635C8(int idx)
{
    int r;
    switch (g_9CC0[idx].f_04) {
    case 1: r = 2; break;
    case 2: r = 0; break;
    case 3: r = 1; break;
    case 6: case 10: r = 3; break;
    case 5: case 7: case 9: r = 4; break;
    default: r = FUN_0FFA8(5) - 1; break;
    }
    return r;
}

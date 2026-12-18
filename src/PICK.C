/* Maps the signed byte at +4 of record idx of the 0x18-byte table at g_9CC0 to 0..4; other
   values draw FUN_0FFA8(5) - 1. */
struct s_9CC0 { char pad[4]; signed char kind; char rest[0x18 - 5]; };
extern struct s_9CC0 far *g_9CC0;
int far FUN_0FFA8(int faces);

int far FUN_635C8(int idx)
{
    int r;
    switch (g_9CC0[idx].kind) {
    case 1: r = 2; break;
    case 2: r = 0; break;
    case 3: r = 1; break;
    case 6: case 10: r = 3; break;
    case 5: case 7: case 9: r = 4; break;
    default: r = FUN_0FFA8(5) - 1; break;
    }
    return r;
}

/*
 * FUN_7B220: loads 25 help entries (records 0..24 of "hlpentry" entry 1) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B253: loads 16 help entries (records 0..15 of "hlpentry" entry 2) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B286: loads 23 help entries (records 0..22 of "hlpentry" entry 3) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B2B9: loads 10 help entries (records 0..9 of "hlpentry" entry 4) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B2EC: loads 47 help entries (records 0..46 of "hlpentry" entry 5) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B31F: loads 22 help entries (records 0..21 of "hlpentry" entry 6) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B352: loads 18 help entries (records 0..17 of "hlpentry" entry 7) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B3B8: loads one help entry (record 0 of "hlpentry" entry 9) into g_BB7A and registers it with FUN_1A130.
 * FUN_7B3EB: loads one help entry (record 0 of "hlpentry" entry 10) into g_BB7A and registers it with FUN_1A130.
 * FUN_7B41E: loads 6 help entries (records 0..5 of "hlpentry" entry 11) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B451: loads 43 help entries (records 0..42 of "hlpentry" entry 12) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B484: loads 23 help entries from "hlpentry" entry 22 if the argument is 2, otherwise entry 13, and registers them with FUN_1A130.
 * FUN_7B4D1: loads 11 help entries (records 0..10 of "hlpentry" entry 14) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B504: loads 8 help entries (records 0..7 of "hlpentry" entry 15) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B537: registers 50 help entries in g_BB7A with FUN_1A130.
 * FUN_7B54B: loads 4 help entries (records 0..3 of "hlpentry" entry 17) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B57E: loads 12 help entries (records 0..11 of "hlpentry" entry 18) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B5B1: loads 13 help entries (records 0..12 of "hlpentry" entry 19) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B5E4: loads 12 help entries (records 0..11 of "hlpentry" entry 20) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B617: loads 17 help entries (records 0..16 of "hlpentry" entry 21) into g_BB7A and registers them with FUN_1A130.
 * FUN_7B64A: loads one help entry (record 0 of "hlpentry" entry 38) into g_BB7A and registers it with FUN_1A130.
 * FUN_7B67D: loads one help entry (record 0 of "hlpentry" entry 39) into g_BB7A and registers it with FUN_1A130.
 * FUN_7B6B0: loads 7 help entries (records 0..6 of "hlpentry" entry 40) into g_BB7A and registers them with FUN_1A130.
 */
#include "MOM.H"
void far FUN_7B220(void)
{
    FUN_08C3F("hlpentry", 1, (char *)g_BB7A, 0, 25, 10);
    FUN_1A130(g_BB7A, 25);
}

void far FUN_7B253(void)
{
    FUN_08C3F("hlpentry", 2, (char *)g_BB7A, 0, 16, 10);
    FUN_1A130(g_BB7A, 16);
}

void far FUN_7B286(void)
{
    FUN_08C3F("hlpentry", 3, (char *)g_BB7A, 0, 23, 10);
    FUN_1A130(g_BB7A, 23);
}

void far FUN_7B2B9(void)
{
    FUN_08C3F("hlpentry", 4, (char *)g_BB7A, 0, 10, 10);
    FUN_1A130(g_BB7A, 10);
}

void far FUN_7B2EC(void)
{
    FUN_08C3F("hlpentry", 5, (char *)g_BB7A, 0, 47, 10);
    FUN_1A130(g_BB7A, 47);
}

void far FUN_7B31F(void)
{
    FUN_08C3F("hlpentry", 6, (char *)g_BB7A, 0, 22, 10);
    FUN_1A130(g_BB7A, 22);
}

void far FUN_7B352(void)
{
    FUN_08C3F("hlpentry", 7, (char *)g_BB7A, 0, 18, 10);
    FUN_1A130(g_BB7A, 18);
}

void far FUN_7B385(void)
{
    FUN_08C3F("hlpentry", 8, (char *)g_BB7A, 0, 5, 10);
    FUN_1A130(g_BB7A, 5);
}

void far FUN_7B3B8(void)
{
    FUN_08C3F("hlpentry", 9, (char *)g_BB7A, 0, 1, 10);
    FUN_1A130(g_BB7A, 1);
}

void far FUN_7B3EB(void)
{
    FUN_08C3F("hlpentry", 10, (char *)g_BB7A, 0, 1, 10);
    FUN_1A130(g_BB7A, 1);
}

void far FUN_7B41E(void)
{
    FUN_08C3F("hlpentry", 11, (char *)g_BB7A, 0, 6, 10);
    FUN_1A130(g_BB7A, 6);
}

void far FUN_7B451(void)
{
    FUN_08C3F("hlpentry", 12, (char *)g_BB7A, 0, 43, 10);
    FUN_1A130(g_BB7A, 43);
}

void far FUN_7B484(int p1)
{
    if (p1 != 2)
        FUN_08C3F("hlpentry", 13, (char *)g_BB7A, 0, 23, 10);
    else
        FUN_08C3F("hlpentry", 22, (char *)g_BB7A, 0, 23, 10);
    FUN_1A130(g_BB7A, 23);
}

void far FUN_7B4D1(void)
{
    FUN_08C3F("hlpentry", 14, (char *)g_BB7A, 0, 11, 10);
    FUN_1A130(g_BB7A, 11);
}

void far FUN_7B504(void)
{
    FUN_08C3F("hlpentry", 15, (char *)g_BB7A, 0, 8, 10);
    FUN_1A130(g_BB7A, 8);
}

void far FUN_7B537(void)
{
    FUN_1A130(g_BB7A, 50);
}

void far FUN_7B54B(void)
{
    FUN_08C3F("hlpentry", 17, (char *)g_BB7A, 0, 4, 10);
    FUN_1A130(g_BB7A, 4);
}

void far FUN_7B57E(void)
{
    FUN_08C3F("hlpentry", 18, (char *)g_BB7A, 0, 12, 10);
    FUN_1A130(g_BB7A, 12);
}

void far FUN_7B5B1(void)
{
    FUN_08C3F("hlpentry", 19, (char *)g_BB7A, 0, 13, 10);
    FUN_1A130(g_BB7A, 13);
}

void far FUN_7B5E4(void)
{
    FUN_08C3F("hlpentry", 20, (char *)g_BB7A, 0, 12, 10);
    FUN_1A130(g_BB7A, 12);
}

void far FUN_7B617(void)
{
    FUN_08C3F("hlpentry", 21, (char *)g_BB7A, 0, 17, 10);
    FUN_1A130(g_BB7A, 17);
}

void far FUN_7B64A(void)
{
    FUN_08C3F("hlpentry", 38, (char *)g_BB7A, 0, 1, 10);
    FUN_1A130(g_BB7A, 1);
}

void far FUN_7B67D(void)
{
    FUN_08C3F("hlpentry", 39, (char *)g_BB7A, 0, 1, 10);
    FUN_1A130(g_BB7A, 1);
}

void far FUN_7B6B0(void)
{
    FUN_08C3F("hlpentry", 40, (char *)g_BB7A, 0, 7, 10);
    FUN_1A130(g_BB7A, 7);
}


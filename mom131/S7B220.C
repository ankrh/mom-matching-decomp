/*
 * FUN_7B220: loads 25 help entries (records 0..24 of "hlpentry" entry 1) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B253: loads 16 help entries (records 0..15 of "hlpentry" entry 2) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B286: loads 23 help entries (records 0..22 of "hlpentry" entry 3) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B2B9: loads 10 help entries (records 0..9 of "hlpentry" entry 4) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B2EC: loads 47 help entries (records 0..46 of "hlpentry" entry 5) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B31F: loads 22 help entries (records 0..21 of "hlpentry" entry 6) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B352: loads 18 help entries (records 0..17 of "hlpentry" entry 7) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B3B8: loads one help entry (record 0 of "hlpentry" entry 9) into help_regions and registers it with Set_Help_Regions.
 * FUN_7B3EB: loads one help entry (record 0 of "hlpentry" entry 10) into help_regions and registers it with Set_Help_Regions.
 * FUN_7B41E: loads 6 help entries (records 0..5 of "hlpentry" entry 11) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B451: loads 43 help entries (records 0..42 of "hlpentry" entry 12) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B484: loads 23 help entries from "hlpentry" entry 22 if the argument is 2, otherwise entry 13, and registers them with Set_Help_Regions.
 * FUN_7B4D1: loads 11 help entries (records 0..10 of "hlpentry" entry 14) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B504: loads 8 help entries (records 0..7 of "hlpentry" entry 15) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B54B: loads 4 help entries (records 0..3 of "hlpentry" entry 17) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B57E: loads 12 help entries (records 0..11 of "hlpentry" entry 18) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B5B1: loads 13 help entries (records 0..12 of "hlpentry" entry 19) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B5E4: loads 12 help entries (records 0..11 of "hlpentry" entry 20) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B617: loads 17 help entries (records 0..16 of "hlpentry" entry 21) into help_regions and registers them with Set_Help_Regions.
 * FUN_7B64A: loads one help entry (record 0 of "hlpentry" entry 38) into help_regions and registers it with Set_Help_Regions.
 * FUN_7B67D: loads one help entry (record 0 of "hlpentry" entry 39) into help_regions and registers it with Set_Help_Regions.
 * FUN_7B6B0: loads 7 help entries (records 0..6 of "hlpentry" entry 40) into help_regions and registers them with Set_Help_Regions.
 */
#include "MOM.H"
void far FUN_7B220(void)
{
    FUN_08C3F("hlpentry", 1, (char *)help_regions, 0, 25, 10);
    Set_Help_Regions(help_regions, 25);
}

void far FUN_7B253(void)
{
    FUN_08C3F("hlpentry", 2, (char *)help_regions, 0, 16, 10);
    Set_Help_Regions(help_regions, 16);
}

void far FUN_7B286(void)
{
    FUN_08C3F("hlpentry", 3, (char *)help_regions, 0, 23, 10);
    Set_Help_Regions(help_regions, 23);
}

void far FUN_7B2B9(void)
{
    FUN_08C3F("hlpentry", 4, (char *)help_regions, 0, 10, 10);
    Set_Help_Regions(help_regions, 10);
}

void far FUN_7B2EC(void)
{
    FUN_08C3F("hlpentry", 5, (char *)help_regions, 0, 47, 10);
    Set_Help_Regions(help_regions, 47);
}

void far FUN_7B31F(void)
{
    FUN_08C3F("hlpentry", 6, (char *)help_regions, 0, 22, 10);
    Set_Help_Regions(help_regions, 22);
}

void far FUN_7B352(void)
{
    FUN_08C3F("hlpentry", 7, (char *)help_regions, 0, 18, 10);
    Set_Help_Regions(help_regions, 18);
}

void far FUN_7B385(void)
{
    FUN_08C3F("hlpentry", 8, (char *)help_regions, 0, 5, 10);
    Set_Help_Regions(help_regions, 5);
}

void far FUN_7B3B8(void)
{
    FUN_08C3F("hlpentry", 9, (char *)help_regions, 0, 1, 10);
    Set_Help_Regions(help_regions, 1);
}

void far FUN_7B3EB(void)
{
    FUN_08C3F("hlpentry", 10, (char *)help_regions, 0, 1, 10);
    Set_Help_Regions(help_regions, 1);
}

void far FUN_7B41E(void)
{
    FUN_08C3F("hlpentry", 11, (char *)help_regions, 0, 6, 10);
    Set_Help_Regions(help_regions, 6);
}

void far FUN_7B451(void)
{
    FUN_08C3F("hlpentry", 12, (char *)help_regions, 0, 43, 10);
    Set_Help_Regions(help_regions, 43);
}

void far FUN_7B484(int p1)
{
    if (p1 != 2)
        FUN_08C3F("hlpentry", 13, (char *)help_regions, 0, 23, 10);
    else
        FUN_08C3F("hlpentry", 22, (char *)help_regions, 0, 23, 10);
    Set_Help_Regions(help_regions, 23);
}

void far FUN_7B4D1(void)
{
    FUN_08C3F("hlpentry", 14, (char *)help_regions, 0, 11, 10);
    Set_Help_Regions(help_regions, 11);
}

void far FUN_7B504(void)
{
    FUN_08C3F("hlpentry", 15, (char *)help_regions, 0, 8, 10);
    Set_Help_Regions(help_regions, 8);
}

/* Registers the group list's help: no hlpentry record is loaded, as FUN_5EF82 fills help_regions
   as it draws (5 statistics per unit row, then the window; the rest of the 50 stay unused). */
void far Set_Group_List_Help(void)
{
    Set_Help_Regions(help_regions, 50);
}

void far FUN_7B54B(void)
{
    FUN_08C3F("hlpentry", 17, (char *)help_regions, 0, 4, 10);
    Set_Help_Regions(help_regions, 4);
}

void far FUN_7B57E(void)
{
    FUN_08C3F("hlpentry", 18, (char *)help_regions, 0, 12, 10);
    Set_Help_Regions(help_regions, 12);
}

void far FUN_7B5B1(void)
{
    FUN_08C3F("hlpentry", 19, (char *)help_regions, 0, 13, 10);
    Set_Help_Regions(help_regions, 13);
}

void far FUN_7B5E4(void)
{
    FUN_08C3F("hlpentry", 20, (char *)help_regions, 0, 12, 10);
    Set_Help_Regions(help_regions, 12);
}

void far FUN_7B617(void)
{
    FUN_08C3F("hlpentry", 21, (char *)help_regions, 0, 17, 10);
    Set_Help_Regions(help_regions, 17);
}

void far FUN_7B64A(void)
{
    FUN_08C3F("hlpentry", 38, (char *)help_regions, 0, 1, 10);
    Set_Help_Regions(help_regions, 1);
}

void far FUN_7B67D(void)
{
    FUN_08C3F("hlpentry", 39, (char *)help_regions, 0, 1, 10);
    Set_Help_Regions(help_regions, 1);
}

void far FUN_7B6B0(void)
{
    FUN_08C3F("hlpentry", 40, (char *)help_regions, 0, 7, 10);
    Set_Help_Regions(help_regions, 7);
}


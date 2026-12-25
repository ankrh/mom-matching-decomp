/*
 * The help regions of each screen: loading a screen's records of HLPENTRY.LBX into help_regions.
 */
#include "GLOBALS.H"
/* Sets the main screen's help: the 25 records of HLPENTRY.LBX entry 1, into help_regions. */
void far Set_Main_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_MAIN_SCREEN, help_regions, 0, 25, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 25);
}

/* Sets the Army List's help: the 16 records of HLPENTRY.LBX entry 2, into help_regions. */
void far Set_Army_List_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_ARMY_LIST, help_regions, 0, 16, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 16);
}

/* Sets the hero items screen's help: the 23 records of HLPENTRY.LBX entry 3, into help_regions. */
void far Set_Hero_Items_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_HERO_ITEMS, help_regions, 0, 23, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 23);
}

/* Sets the cities screen's help: the 10 records of HLPENTRY.LBX entry 4, into help_regions. */
void far Set_Cities_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_CITY_LIST, help_regions, 0, 10, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 10);
}

/* Sets the magic screen's help: the 47 records of HLPENTRY.LBX entry 5, into help_regions. */
void far Set_Magic_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_MAGIC_SCREEN, help_regions, 0, 47, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 47);
}

/* Sets the city screen's help: the 22 records of HLPENTRY.LBX entry 6, into help_regions. */
void far Set_City_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_CITY_SCREEN, help_regions, 0, 22, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 22);
}

/* Sets the Mirror's help: the 18 records of HLPENTRY.LBX entry 7, into help_regions. */
void far Set_Mirror_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_MIRROR, help_regions, 0, 18, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 18);
}

/* Sets the Cartographer's map screen's help: the 5 records of HLPENTRY.LBX entry 8, into help_regions. */
void far Set_Cartographer_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_CARTOGRAPHER, help_regions, 0, 5, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 5);
}

/* Sets the Historian's screen's help: the one record of HLPENTRY.LBX entry 9, into help_regions. */
void far Set_Historian_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_HISTORIAN, help_regions, 0, 1, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 1);
}

/* Sets the Astrologer's screen's help: the one record of HLPENTRY.LBX entry 10, into help_regions. */
void far Set_Astrologer_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_ASTROLOGER, help_regions, 0, 1, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 1);
}

/* Sets the Alchemy panel's help: the 6 records of HLPENTRY.LBX entry 11, into help_regions. */
void far Set_Alchemy_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_ALCHEMY, help_regions, 0, 6, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 6);
}

/* Sets the city's build screen's help: the 43 records of HLPENTRY.LBX entry 12, into help_regions. */
void far Set_Build_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_BUILD_SCREEN, help_regions, 0, 43, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 43);
}

/*
 * Sets the unit view's help: the 23 records of HLPENTRY.LBX entry 13, or of entry 22 in combat
 * (view_mode as unit_view_mode), into help_regions.
 */
void far Set_Unit_View_Help(int view_mode)
{
    if (view_mode != UNIT_VIEW_COMBAT)
        Load_LBX_Records_To_Buffer("hlpentry", HELP_UNIT_VIEW, help_regions, 0, 23, sizeof(struct Help_Region));
    else
        Load_LBX_Records_To_Buffer("hlpentry", HELP_COMBAT_UNIT_VIEW, help_regions, 0, 23, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 23);
}

/* Sets the city view's help: the 11 records of HLPENTRY.LBX entry 14, into help_regions. */
void far Set_City_View_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_ENEMY_CITY, help_regions, 0, 11, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 11);
}

/* Sets the hero level-up panel's help: the 8 records of HLPENTRY.LBX entry 15, into help_regions. */
void far Set_Hero_Level_Up_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_LEVEL, help_regions, 0, 8, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 8);
}

/* Sets the group list's help: the 50 help_regions as they stand, loading no HLPENTRY.LBX record, since
   Draw_Group_List fills them as it draws (5 statistics per unit row, then the window; the rest -1). */
void far Set_Group_List_Help(void)
{
    Set_Help_Regions(help_regions, 50);
}

/* Sets the outpost screen's help: the 4 records of HLPENTRY.LBX entry 17, into help_regions. */
void far Set_Outpost_Screen_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_OUTPOST, help_regions, 0, 4, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 4);
}

/* Sets the spell target screen's help: the 12 records of HLPENTRY.LBX entry 18, into help_regions. */
void far Set_Spell_Target_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_CASTING, help_regions, 0, 12, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 12);
}

/* Sets the road building screen's help: the 13 records of HLPENTRY.LBX entry 19, into help_regions. */
void far Set_Road_Building_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_ROAD_BUILDING, help_regions, 0, 13, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 13);
}

/* Sets the Surveyor's help: the 12 records of HLPENTRY.LBX entry 20, into help_regions. */
void far Set_Surveyor_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_SURVEYOR, help_regions, 0, 12, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 12);
}

/* Sets the combat screen's help: the 17 records of HLPENTRY.LBX entry 21, into help_regions. */
void far Set_Combat_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_COMBAT, help_regions, 0, 17, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 17);
}

/* Sets the Tax Collector's tax rate list's help: the one record of HLPENTRY.LBX entry 38, into help_regions. */
void far Set_Tax_Collector_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_TAX_COLLECTOR, help_regions, 0, 1, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 1);
}

/* Sets the "Select An Advisor" list's help: the one record of HLPENTRY.LBX entry 39, into help_regions. */
void far Set_Advisor_Menu_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_ADVISOR, help_regions, 0, 1, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 1);
}

/* Sets the Final Score screen's help: the 7 records of HLPENTRY.LBX entry 40, into help_regions. */
void far Set_Final_Score_Help(void)
{
    Load_LBX_Records_To_Buffer("hlpentry", HELP_FINAL_SCORE, help_regions, 0, 7, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 7);
}

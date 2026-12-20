/*
   FUN_A09B0: calls FUN_127E3, then draws g_C9CE at (0x9C, 0x0D) when g_C9DC is negative and
   g_C9CC at (0x9C, 0xAC) when g_C9DC exceeds 0x7F - g_C9DA (FUN_13913).
   FUN_A09F7: calls FUN_4A5D0 and loads three Scroll resources into g_C9D0, g_C9CE and g_C9CC.
 */
#include "MOM.H"
void far FUN_A09B0(void)
{
    FUN_127E3();
    if (g_C9DC < 0) FUN_13913(0x9C, 0x0D, g_C9CE);
    if (-g_C9DA + 0x7F < g_C9DC) FUN_13913(0x9C, 0xAC, g_C9CC);
}

void far FUN_A09F7(void)
{
    FUN_4A5D0();
    g_C9D0 = FUN_08283("Scroll", 5, g_998E);
    g_C9CE = FUN_08283("Scroll", 0, g_998E);
    g_C9CC = FUN_08283("Scroll", 1, g_998E);
}

void far FUN_A0A45(void)
{
    "The outpost of ";
    " has been deserted.";
    " has grown into a hamlet.";
    "scroll";
    "U";
    "D";
    "\033";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_A1129(void)
{
    "RANDOM EVENTS";
    "Plague in ";
    "Population Boom in ";
    "Good Moon";
    "Bad Moon";
    "Red Conjunction";
    "Green Conjunction";
    "Blue Conjunction";
    "Mana Short";
    "UNITS DISBANDED";
    " - deserted: lack of food.";
    " - deserted: lack of gold.";
    " - dispelled: lack of mana.";
    " deserted to make room for new units";
    " drowned because unit carrying it was destroyed.";
    "UNITS KILLED";
    " killed by ";
    "CITY GROWTH";
    " has grown to a population of ";
    "CITY DEATHS";
    " now has a population of ";
    "Destroyed Buildings";
    " has lost its ";
    "UNIT SPELLS DISSIPATED";
    "CITY SPELLS DISSIPATED";
    "GLOBAL SPELLS DISSIPATED";
    "NO EVENTS THIS MONTH";
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}


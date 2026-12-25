/* The helpers of TRIAL.C for the tests bugtest.py runs. Include after GLOBALS.H. */
/* The log: texts (at most 200 characters) and `name=value` pairs, a line ended by Log_End. A text
   written in the call itself takes no room in the game's data segment, which has some 700 bytes for
   a test file's variables and other strings. */
void far Log(char far *text);
void far Log_Value(char far *name, int value);
void far Log_Long(char far *name, long value);
void far Log_End(void);
/* The screen as the player sees it, saved as SCREENn.PNG beside the log. */
void far Save_Screen(int n);
/* Puts a key in the keyboard buffer (scan code << 8 | character; Esc 0x011B, Enter 0x1C0D), 15 at
   most, for a routine that will wait for one. */
void far Push_Key(int key);
#ifndef NO_GAME       /* the rest is for WIZARDS.EXE alone */
/* trial_x, trial_y: the n-th free land square of Arcanus, with no unit, city, lair or tower within
   distance squares of it. */
extern int trial_x, trial_y;
void far Find_Land(int n, int distance);
/* Adds a unit on plane 0 (no home city); returns its unit_list index. */
int far Place_Unit(int unit_type, int owner, int x, int y);
/* Adds a hero with item_list's record item in its first slot, cleared but for its type (a sword),
   its cost and powers; returns its unit_list index. slot is its place in the wizard's heroes[]. */
int far Place_Hero(int unit_type, int owner, int slot, int item, long powers, int x, int y);
/* Adds a city on plane 0, named by letter; population 0 is an outpost. Returns its city_list index.
   Call Update_City_Areas and Update_City_Economy after setting up the cities. */
int far Place_City(int owner, int population, int x, int y, int letter);
/* Takes the units from unit_list index first on out of the game. */
void far Drop_Units(int first);
/* A tactical battle up to its first turn: attacker_units (n of them, unit_list indices, beside the
   square) against the units on the square of unit target, by the steps of Run_Combat. Log_Battle
   lists battle_units. For a battle without the combat screen call Resolve_Group_Attack instead,
   with combat_target_type set. */
void far Start_Battle(int attacker, int defender, int *attacker_units, int n, int target);
void far Log_Battle(void);
#endif

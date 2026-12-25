/* Helpers for tests of the game's routines in the running game (bugtest.py; see TRIAL.H). */
#include "GLOBALS.H"
#include "TRIAL.H"

static char number[14];

/* opened and closed each time, so that nothing is lost when the game stops */
static void Append(char far *text)
{
    char line[202];
    int file, i;

    for (i = 0; i < 201 && text[i]; i++) line[i] = text[i];
    file = fopen("TEST.LOG", "ab");
    fwrite(line, i, 1, file);
    fclose(file);
}

void far Log(char far *text) { Append(text); }
void far Log_End(void) { Append("\r\n"); }

void far Log_Long(char far *name, long value)
{
    Append(" ");
    Append(name);
    Append("=");
    ltoa(value, number, 10);
    Append(number);
}

void far Log_Value(char far *name, int value) { Log_Long(name, (long)value); }

void far Save_Screen(int n)
{
    char name[12];
    char buffer[400];
    char far *screen;
    int file, plane, i, j, start;

    asm mov dx, 3D4h
    asm mov al, 0Ch
    asm out dx, al
    asm inc dx
    asm in al, dx
    asm mov ah, al
    asm dec dx
    asm mov al, 0Dh
    asm out dx, al
    asm inc dx
    asm in al, dx
    asm mov start, ax
    strcpy(name, "SCREEN0.RAW");
    name[6] = '0' + n;
    file = fopen(name, "wb");
    for (plane = 0; plane < 4; plane++) {
        screen = (char far *)(0xA0000000L + (unsigned)start);
        for (i = 0; i < 40; i++) {
            asm mov dx, 3CEh
            asm mov al, 4
            asm mov ah, byte ptr plane
            asm out dx, ax
            for (j = 0; j < 400; j++) buffer[j] = *screen++;
            fwrite(buffer, 400, 1, file);
        }
    }
    asm mov dx, 3C7h
    asm xor al, al
    asm out dx, al
    for (i = 0; i < 768; i++) {
        asm mov dx, 3C9h
        asm in al, dx
        asm mov byte ptr buffer, al
        fwrite(buffer, 1, 1, file);
    }
    fclose(file);
}

void far Push_Key(int key)
{
    asm mov ah, 5
    asm mov cx, key
    asm int 16h
}

#ifndef NO_GAME
int trial_x, trial_y;

void far Find_Land(int n, int distance)
{
    int x, y, dx, dy, free, count, units[40];

    for (y = 5; y < 35; y++) {
        for (x = 3; x < 56; x++) {
            if (square_landmass[0][y][x] == 0 || Square_Is_Sailable(x, y, 0)) continue;
            free = 1;
            for (dy = -distance; dy <= distance; dy++) {
                for (dx = -distance; dx <= distance; dx++) {
                    if (Find_Lair_At(x + dx, y + dy, 0) != -1 || Find_City_On_Square(x + dx, y + dy, 0) != -1
                        || Unsealed_Tower_At_Square(x + dx, y + dy, 0)) free = 0;
                    List_Square_Units(x + dx, y + dy, 0, &count, units);
                    if (count) free = 0;
                }
            }
            if (free && n-- == 0) {
                trial_x = x;
                trial_y = y;
                return;
            }
        }
    }
    Log("Find_Land: no such square");
    Log_End();
}

int far Place_Unit(int unit_type, int owner, int x, int y)
{
    if (!Add_Unit(unit_type, owner, x, y, 0, -1)) Log("Place_Unit: refused\r\n");
    return unit_count - 1;
}

int far Place_Hero(int unit_type, int owner, int slot, int item, long powers, int x, int y)
{
    int unit;

    unit = Place_Unit(unit_type, owner, x, y);
    unit_list[unit].hero_idx = slot;
    wizard_records[owner].heroes[slot].unit_idx = unit;
    wizard_records[owner].heroes[slot].items[0] = item;
    wizard_records[owner].heroes[slot].items[1] = -1;
    wizard_records[owner].heroes[slot].items[2] = -1;
    Far_Clear(&item_list[item], sizeof(struct Item_Record));
    item_list[item].type = ITEM_SWORD;
    item_list[item].slot = ITEM_SLOT_SWORD;
    item_list[item].cost = 100;
    item_list[item].powers = powers;
    return unit;
}

int far Place_City(int owner, int population, int x, int y, int letter)
{
    int city;

    Add_City();
    city = city_count - 1;
    city_list[city].x = x;
    city_list[city].y = y;
    city_list[city].owner = owner;
    city_list[city].population = population;
    city_list[city].population_tens = 5;
    city_list[city].size = population ? (population + 3) / 4 : CITY_OUTPOST;
    city_list[city].farmers = population;
    city_list[city].name[0] = letter;
    city_list[city].name[1] = 0;
    return city;
}

void far Drop_Units(int first)
{
    int i;

    for (i = first; i < unit_count; i++) unit_list[i].owner = unit_list[i].plane = -1;
    unit_count = first;
}

void far Start_Battle(int attacker, int defender, int *attacker_units, int n, int target)
{
    combat_target_type = COMBAT_TARGET_UNITS;
    combat_target_idx = target;
    ai_idle_turns = 0;
    wizard_city_combat = 0;
    opponent_fled = 0;
    Disable_Redraw_Routine();
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Allocate_Combat_Buffers();
    Allocate_Combat_Tables_And_Icons();
    combat_x = unit_list[target].x;
    combat_y = unit_list[target].y;
    combat_plane = unit_list[target].plane;
    combat_attacker = attacker;
    combat_defender = defender;
    Load_Pictures_For_Combat();
    Set_Up_Combat_Map(combat_x, combat_y, combat_plane);
    Set_Up_Battle_Units(n, attacker_units);
    Set_Redraw_Routine(Draw_Combat_Screen, 1);
    first_attacker_enchantment_icon = 0;
    first_defender_enchantment_icon = 0;
    combat_terrain = Get_Combat_Terrain(combat_x, combat_y, combat_plane, 0);
    List_Combat_Enchantment_Icons();
    Find_Combat_Node_Aura();
    combat_turn = 0;
    wizard_can_cast = 1;
    num_combat_effects = Count_Combat_Effects();
    Calc_Combat_Bonuses(combat_terrain);
    Save_World_Data_Space();
    silent_sound = Load_LBX_Entry_Into_Space("SOUNDFX", SOUND_SILENCE, world_data_space);
    units_immobilized = 0;
    ai_defend_walls = 1;
    mouse_battle_unit = -1;
    Load_Picture_Base_Palette(combat_panel_picture);
    Apply_Palette();
    Build_Remap_Tables();
    Set_Active_Battle_Unit(0);
    collateral_damage = 0;
    combat_turn_started = 1;
    auto_combat = 0;
    Draw_Combat_Screen();
    Show_Back_Page();
    Start_Combat_Turn();
}

void far Log_Battle(void)
{
    int i;

    for (i = 0; i < num_battle_units; i++) {
        Log_Value("battle unit", i);
        Log_Value("type", unit_list[battle_units[i].unit_idx].unit_type);
        Log_Value("owner", battle_units[i].owner);
        Log_Value("status", battle_units[i].status);
        Log_Value("x", battle_units[i].x);
        Log_Value("y", battle_units[i].y);
        Log_End();
    }
}
#endif

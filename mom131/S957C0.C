/*
 * FUN_957C0 runs the end of a turn: the turn's processing steps (or, while time_stop_player is set, charges that player 200 of f_25C), caps each player's f_356 and f_25C at 30000 and advances game_turn.
 * FUN_95A5C updates all records, raising f_15 to the calculated value when needed.
 * FUN_95AB6 updates matching records, raising f_15 to the calculated value when needed.
 */
#include "MOM.H"
char g_5E90[2] = {0, 0};
long turn_random_seed = 0x2A57; /* random number state kept from one turn's end to the next */
void far FUN_957C0(void)
{
    int i;
    int flag;
    Set_Random_Seed(turn_random_seed);
    Set_Mouse_Regions(1, &standard_mouse_regions[2]);
    FUN_BC4A0();
    Disband_Cheap_Units();
    FUN_CAB1F();
    Advance_Purify_Orders();
    Clear_End_Of_Turn_Summary();
    if (time_stop_player == 0) {
        Count_Down_Peace_Turns();
        Collect_Gold_Income();
        Compute_Wizards_Power();
        Collect_Mana_Research_Skill();
        FUN_BE657();
        Stop_Shortage_Flash();
        if (debug_auto_end_turn == 0 && random_events_enabled == 1)
            Roll_Random_Event();
        FUN_600E7();
        Pay_Upkeep();
        Map_EMM_Data();
        Update_Outpost_Growth();
        FUN_BD98D();
        FUN_BEE1F();
        if (grand_vizier == 1) {
            for (i = 0; i < city_count; i++) {
                if (city_list[i].owner == 0) {
                    flag = 0;
                    if (city_list[i].producing == -4)
                        flag = 1;
                    if (city_list[i].producing == 2 || city_list[i].producing == 1) {
                        if (Roll_Die(4) == 1)
                            flag = 1;
                    }
                    if (flag == 1)
                        FUN_E4ACD(i);
                }
            }
        }
        FUN_BE267();
        Set_Mouse_Regions(1, &standard_mouse_regions[2]);
        Count_Nightshade_In_Cities();
        Update_Relations();
        Queue_New_Contact_Greetings();
        Set_Mouse_Regions(1, &standard_mouse_regions[2]);
        FUN_67A20();
        Set_Mouse_Regions(1, &standard_mouse_regions[2]);
        FUN_6885B();
        FUN_690DF();
        Set_Mouse_Regions(1, &standard_mouse_regions[2]);
        Raise_Diplomacy_Interests();
        Recover_Interests_Clear_Messages();
        FUN_BF5BF();
    } else {
        wizard_records[time_stop_player - 1].mana -= 200;
        if (wizard_records[time_stop_player - 1].mana < 0) {
            wizard_records[time_stop_player - 1].mana = 0;
            /* wizard_records[time_stop_player - 1].f_482[6]: BCC folds the -1 record into one displacement only in this form. */
            wizard_records[time_stop_player].enchantments[6 - (int)sizeof(struct Wizard_Record)] = 0;
            if (time_stop_player == 1)
                global_spells_dissipated = 1;
            time_stop_player = 0;
        }
    }
    Advance_Spell_Casting();
    Delete_Dead_Units();
    Set_Unit_Draw_Priorities();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Clear_Sold_Buildings();
    FUN_BF11F();
    Heal_All_Units();
    Update_Astrologer_And_Historian();
    FUN_44F3E();
    game_turn++;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].gold > 30000)
            wizard_records[i].gold = 30000;
        if (wizard_records[i].mana > 30000)
            wizard_records[i].mana = 30000;
    }
    Start_Shortage_Flash();
    Autosave_Every_Fourth_Turn();
    FUN_BC4A0();
    turn_random_seed = Get_Random_Seed();
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
}

void far FUN_95A5C(void)
{
    int value;
    int i;
    for (i = 0; i < city_count; i++) {
        Update_City_Economy(i);
        value = City_Minimum_Farmers(i);
        if (city_list[i].farmers < value)
            city_list[i].farmers = value;
        City_Rebels(i);
    }
}

void far FUN_95AB6(int player)
{
    int value;
    int i;
    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == player) {
            Update_City_Economy(i);
            value = City_Minimum_Farmers(i);
            if (city_list[i].farmers < value)
                city_list[i].farmers = value;
            City_Rebels(i);
        }
    }
}


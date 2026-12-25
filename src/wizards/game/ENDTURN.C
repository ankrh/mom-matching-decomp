/*
 * The end of a turn, and recomputing the cities' economy and farmers.
 */
#include "GLOBALS.H"
char unused_end_turn_bytes[2] = {0};
long turn_random_seed = 0x2A57; /* random number state kept from one turn's end to the next */

/* Ends the overland turn: the computer wizards move, then income, research, events, upkeep,
   city growth, diplomacy and healing, and gold and mana are capped at 30000; under Time Stop
   the economy, cities and diplomacy stand still. Every fourth turn the game is autosaved.
   Changed in CP 1.60 (W032FIX): it no longer autosaves the game halfway through the end of turn.
   Changed in CP 1.60 (W560FIX): the turn counter does not advance while a wizard's Time Stop is in
   force.
   Changed in CP 1.60 (W733FIX): the turn no longer starts its random numbers from turn_random_seed
   nor keeps them there at its end. */
void far Process_End_Of_Turn(void)
{
    int i;
    int choose;

    Set_Random_Seed(turn_random_seed);
    Set_Mouse_Regions(1, &standard_mouse_regions[2]);
    Update_All_City_Economies();
    Disband_Cheap_Units();
    AI_Take_Overland_Turn();
    Advance_Purify_Orders();
    Clear_End_Of_Turn_Summary();
    if (time_stop_player == 0) {
        Count_Down_Peace_Turns();
        Collect_Gold_Income();
        Compute_Wizards_Power();
        Collect_Mana_Research_Skill();
        Learn_Researched_Spells();
        Stop_Shortage_Flash();
        if (debug_auto_end_turn == 0 && settings.random_events_enabled == 1)
            Roll_Random_Event();
        Apply_Random_Events();
        Pay_Upkeep();
        Map_EMM_Data();
        Update_Outpost_Growth();
        Advance_Cities();
        Apply_Enchantment_Turn_Effects();
        if (grand_vizier == 1) {
            /* Grand Vizier: the human player's cities left for the computer to choose, and one in four of
               those on Housing or Trade Goods */
            for (i = 0; i < city_count; i++) {
                if (city_list[i].owner == PLAYER_HUMAN) {
                    choose = 0;
                    if (city_list[i].producing == PRODUCING_COMPUTER_CHOOSES)
                        choose = 1;
                    if (city_list[i].producing == BUILDING_HOUSING || city_list[i].producing == BUILDING_TRADE_GOODS) {
                        if (Roll_Die(4) == 1)
                            choose = 1;
                    }
                    if (choose == 1)
                        Grand_Vizier_Choose_Production(i);
                }
            }
        }
        Roll_Merchant_And_Hire_Offers();
        Set_Mouse_Regions(1, &standard_mouse_regions[2]);
        Count_Nightshade_In_Cities();
        Update_Relations();
        Queue_New_Contact_Greetings();
        Set_Mouse_Regions(1, &standard_mouse_regions[2]);
        Computer_Wizard_Diplomacy();
        /* BUG: when a computer wizard opens the diplomacy screen at a turn's end, the mouse pointer
           stays an hourglass throughout the talks. The wait pointer set here
           (standard_mouse_regions[2]) is still up when Deliver_Diplomacy_Messages calls
           Run_Wizard_Initiated_Diplomacy, which sets no pointer of its own. Fixed in CP 1.60
           (W350FIX). */
        Set_Mouse_Regions(1, &standard_mouse_regions[2]);
        Choose_Diplomacy_Messages();
        Deliver_Diplomacy_Messages();
        Set_Mouse_Regions(1, &standard_mouse_regions[2]);
        Raise_Diplomacy_Interests();
        Recover_Interests_Clear_Messages();
        Volcanoes_To_Mountains();
    } else {
        /* Time Stop costs its caster 200 mana a turn; it ends when the mana runs out */
        wizard_records[time_stop_player - 1].mana -= 200;
        if (wizard_records[time_stop_player - 1].mana < 0) {
            wizard_records[time_stop_player - 1].mana = 0;
            /* wizard_records[time_stop_player - 1].enchantments[GLOBAL_TIME_STOP], Time Stop: BCC folds the
               -1 record into one displacement only in this form. */
            wizard_records[time_stop_player].enchantments[GLOBAL_TIME_STOP - sizeof(struct Wizard_Record)] = 0;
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
    End_Of_Turn_Unit_Effects();
    Heal_All_Units();
    Update_Astrologer_And_Historian();
    Check_Background_Music();
    game_turn++;
    for (i = 0; i < num_players; i++) {
        if (wizard_records[i].gold > MAX_GOLD)
            wizard_records[i].gold = MAX_GOLD;
        if (wizard_records[i].mana > MAX_MANA)
            wizard_records[i].mana = MAX_MANA;
    }
    Start_Shortage_Flash();
    Autosave_Every_Fourth_Turn();
    Update_All_City_Economies();
    turn_random_seed = Get_Random_Seed();
    Set_Mouse_Regions(1, standard_mouse_regions);
}

/* Recomputes every city's economy, raises its farmers to the fewest that feed it, then
   lowers them to leave room for its rebels (City_Rebels; its count is not kept). Run when a
   saved game is loaded, at startup or on the load/save screen. */
void far Update_All_Cities(void)
{
    int min_farmers;
    int i;

    for (i = 0; i < city_count; i++) {
        Update_City_Economy(i);
        min_farmers = City_Minimum_Farmers(i);
        if (city_list[i].farmers < min_farmers)
            city_list[i].farmers = min_farmers;
        City_Rebels(i);
    }
}

/* As Update_All_Cities, for the cities of one wizard only.
   Changed in CP 1.60 (W591FIX, W597FIX, W602FIX): after raising a city's farmers to the minimum it
   works out the city's economy again, up to three times, counting its rebels before the farmers,
   and once more at the end. */
void far Unused_Update_Wizard_Cities(int wizard)
{
    int min_farmers;
    int i;

    for (i = 0; i < city_count; i++) {
        if (city_list[i].owner == wizard) {
            Update_City_Economy(i);
            min_farmers = City_Minimum_Farmers(i);
            if (city_list[i].farmers < min_farmers)
                city_list[i].farmers = min_farmers;
            City_Rebels(i);
        }
    }
}

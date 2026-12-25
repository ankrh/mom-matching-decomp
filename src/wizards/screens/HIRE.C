/*
 * The offers on the HIRE screens: a merchant's magic item, a hero for hire, summoned or freed as a
 * prisoner, and mercenaries; and a computer wizard's hiring of a hero.
 */
#include "GLOBALS.H"
char *hero_name;
int merchant_item; /* item_list index of the merchant's item; on the hero-for-hire screen, 1 once the hero is hired */
int hero_offer_type; /* OFFER_ constants */
int unused_hire_name_box_picture; /* HIRE 4, loaded with the hero and mercenary hire screen's pictures;
                                     nothing draws it */
int merchant_button;
int hire_background;
int num_mercenaries;
int mercenary_unit_type;
int hire_price; /* in gold */

/* Loads the merchant's offer screen: saves the overland view behind it, loads its HIRE panel
 * and button pictures, and allocates the buffers for the item's picture. */
void far Load_Merchant_Screen(void)
{
    Reset_Screen_Space();
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    hire_background = Append_LBX_Entry_To_Space("HIRE", 2, screen_space);
    merchant_button = Append_LBX_Entry_To_Space("HIRE", 1, screen_space);
    item_picture_work_buf = Allocate_Next_Space_Block(screen_space, 1200);
    work_picture_buf2 = Allocate_Next_Space_Block(screen_space, 30);
}

/* Draws the merchant's offer: the HIRE panel, the item for sale with its picture,
 * and the message naming it and its price in gold. */
void far Draw_Merchant_Offer(void)
{
    int x;
    int y;
    char text[30]; /* the item's name, then its price */

    x = 5;
    y = 15;
    Advance_Item_Glow();
    Draw_Item_Popup(merchant_item, item_picture_work_buf, work_picture_buf2);
    Restore_Back_Page_From_Page_2();
    Draw_Picture(x, y, hire_background);
    strcpy(message_buffer, "A merchant arrives and offers a magic ");
    Far_String_Copy(text, 0, item_list[merchant_item].name); /* the name opens the record */
    strcat(message_buffer, text);
    strcat(message_buffer, " for sale.  The price is only ");
    itoa(hire_price, text, 10);
    strcat(message_buffer, text);
    strcat(message_buffer, " gold pieces.");
    Set_Text_Background_Color(0xA3);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Text_Shadow_Color(0xFD);
    Draw_Wrapped_Text(x + 57, y + 9, 182, message_buffer, ALIGN_LEFT);
    Draw_Bitmap(x + 14, y + 65, item_picture_work_buf);
}

/* Shows the merchant's offer of merchant_item at its cost in gold (halved if Charismatic): Buy pays
 * and has the item placed on the hero items screen, Reject destroys it. */
void far Show_Merchant_Offer(void)
{
    int reject_button, buy_button, x, y;
    register int done, input;

    Stop_Shortage_Flash();
    Set_Pressed_Text_Offset(1, 1);
    Load_Merchant_Screen();
    x = 5;
    y = 15;
    Clear_Controls();
    hire_price = item_list[merchant_item].cost;
    if (wizard_records[PLAYER_HUMAN].charismatic > 0) hire_price /= 2;
    Set_Font(4, 4, 0, 0);
    buy_button = Add_Button(x + 252, y + 121, "Buy", merchant_button, "", -1);
    reject_button = Add_Button(x + 252, y + 140, "Reject", merchant_button, (char *)-1, -1);
    Set_Redraw_Routine(Draw_Merchant_Offer, 2);
    done = 0;
    Set_Input_Delay(2);
    while (!done) {
        input = Get_Input();
        if (input == reject_button) {
            Destroy_Item(merchant_item);
            done = 1;
        }
        if (input == buy_button) {
            wizard_records[PLAYER_HUMAN].gold -= hire_price;
            Dissolve_To_Main_Screen();
            Hero_Items_Place_New_Items(1, &merchant_item);
            cur_screen = SCREEN_MAIN;
            done = 1;
        }
        if (!done) {
            Set_Draw_To_Back_Page();
            Draw_Merchant_Offer();
            Show_Back_Page();
        }
    }
    Undo_Space_To_Mark(screen_space);
    Clear_Controls();
    Disable_Redraw_Routine();
}

/* Loads the hero or mercenary hire screen: its pictures and the unit view's buffers, and for a
 * hero (unit types 0 to 34) its name from NAMES.LBX into hero_name, else the unit's figure. */
void far Load_Hire_Screen(register int unit_type)
{
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Reset_Space(screen_space);
    Near_Allocate_Reset();
    Allocate_Unit_View_Buffers();
    minimap_picture = Allocate_Next_Space_Block(screen_space, 0x12F);
    hire_background = Append_LBX_Entry_To_Space("HIRE", 0, screen_space);
    item_picture_work_buf = Allocate_Next_Space_Block(screen_space, 30);
    unused_hire_name_box_picture = Append_LBX_Entry_To_Space("HIRE", 4, screen_space);
    hero_name = Near_Allocate_Next(HERO_NAME_SIZE);
    if (unit_type > UNIT_HERO_CHOSEN)
        Load_Unit_Figure_Picture(unit_type, 1);
    else
        Load_LBX_Records_To_Buffer("NAMES", 0, hero_name, unit_type, 1, HERO_NAME_SIZE);
}

/* Draws the hero offer: the hero's unit view on the HIRE panel and its title (for hire with the price
 * in gold, summoned hero or champion, or prisoner), and once accepted the Name Your Hero panel. */
void far Draw_Hero_Offer(void)
{
    char price[10];
    register int x = 25, y = 17;

    Restore_Back_Page_From_Page_2();
    Draw_Unit_View(x, y, UNIT_VIEW_OVERLAND, unit_count - 1, unit_abilities, num_abilities, item_picture_work_buf);
    Draw_Picture(x - 25, 0, hire_background);
    Set_Text_Background_Color(0xA3);
    Set_Font(4, 4, 4, 4);
    if (hero_offer_type == OFFER_FOR_HIRE) {
        strcpy(message_buffer, "Hero for Hire: ");
        itoa(hire_price, price, 10);
        strcat(message_buffer, price);
        strcat(message_buffer, " gold");
    } else if (hero_offer_type == OFFER_SUMMONED) {
        strcpy(message_buffer, "Hero Summoned");
    } else if (hero_offer_type == OFFER_CHAMPION) {
        strcpy(message_buffer, "Champion Summoned");
    } else {
        strcpy(message_buffer, "A prisoner asks to join your army");
    }
    Draw_String_Centered(x + 103, y - 11, message_buffer);
    if (merchant_item == 1) { /* the offer is accepted */
        Set_Font(4, 4, 4, 4);
        Draw_Picture(x + 29, y + 55, name_dialog_picture);
        Draw_String_Centered(x + 104, y + 61, "Name Your Hero");
        Reset_Picture_Frame(blank_button_picture);
        Draw_Picture(x + 221, y + 143, blank_button_picture);
        Reset_Picture_Frame(blank_button_picture);
        Draw_Picture(x + 221, y + 162, blank_button_picture);
        if (hero_offer_type == OFFER_FOR_HIRE)
            Draw_String_Centered(x + 246, y + 144, "Hire");
        else
            Draw_String_Centered(x + 246, y + 144, "Accept");
        Draw_String_Centered(x + 246, y + 163, "Reject");
    }
}

/* Offers the human the hero unit_type for their hero_slot, as offer_type (an OFFER_ constant)
 * says. Returns 1 if the hero is taken on, and then named; else 0. */
int far Show_Hero_Offer(int hero_slot, int unit_type, int offer_type)
{
    int input, done, i, reject_button, accept_button, y, ok, accepted;
    char cursor_colors[20];
    register int hero = unit_type, x;

    for (i = 0; i < 20; i++)
        cursor_colors[i] = i % 10 + 0xB0;
    accepted = 0;
    merchant_item = 0;
    hero_offer_type = offer_type;
    Stop_Shortage_Flash();
    Reset_Screen_Space();
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Redraw_Main_Screen();
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    Load_Pictures_For_Unit_View();
    Load_Hire_Screen(hero);
    Set_Redraw_Routine(Draw_Hero_Offer, 2);
    Set_Pressed_Text_Offset(1, 1);
    screen_transition = TRANSITION_NONE;
    x = 25;
    y = 17;
    strcpy(wizard_records[PLAYER_HUMAN].heroes[hero_slot].name, hero_name); /* Add_Hero loads the name again */
    ok = Add_Hero(PLAYER_HUMAN, hero, hero_slot, 0);
    if (ok == 0) { /* never: Add_Hero returns 1 */
        Load_Pictures_For_Overland();
        return 0;
    }
    /* the cost, a quarter more for each level; a hero the wizard cannot pay for (before
     * Charismatic halves the price) goes unseen, and comes again a level higher, up to Champion */
    hire_price = unit_types[hero].cost + unit_list[unit_count - 1].level * unit_types[hero].cost / 4;
    /* BUG: a Charismatic wizard with gold enough for a hero's halved price but not its full price is
       not offered the hero. The gold is compared with hire_price before Charismatic halves it.
       Fixed in CP 1.60 (IW098). */
    if (wizard_records[PLAYER_HUMAN].gold < hire_price && offer_type == OFFER_FOR_HIRE) {
        if (unit_list[unit_count - 1].level < HERO_LEVEL_CHAMPION) {
            unit_list[unit_count - 1].level += 1;
            unit_list[unit_count - 1].experience = level_experience[unit_list[unit_count - 1].level];
        }
        Remove_Unit(unit_count - 1, REMOVE_DISMISSED);
        Load_Pictures_For_Overland();
        return 0;
    }
    if (wizard_records[PLAYER_HUMAN].charismatic > 0) hire_price /= 2;
    Load_Battle_Unit(unit_count - 1, battle_unit);
    List_Unit_Abilities(unit_count - 1, unit_abilities, &num_abilities);
    Init_Hire_View_Abilities(unit_count - 1, num_abilities);
    Clear_Controls();
    Set_Font(4, 4, 0, 0);
    if (hero_offer_type == OFFER_FOR_HIRE)
        accept_button = Add_Button(x + 221, y + 143, "Hire", blank_button_picture, "H", -1);
    else
        accept_button = Add_Button(x + 221, y + 143, "Accept", blank_button_picture, "A", -1);
    reject_button = Add_Button(x + 221, y + 162, "Reject", blank_button_picture, (char *)-1, -1);
    Add_Ability_Controls(x + 8, y + 108, unit_abilities, num_abilities, first_shown_ability);
    Set_Font(0, 0, 2, 0);
    Set_Draw_To_Back_Page();
    Draw_Hero_Offer();
    Draw_Controls();
    Apply_Palette();
    Dissolve_To_Back_Page();
    Load_LBX_Records_To_Buffer("hlpentry", HELP_HIRING, help_regions, 0, 23, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 23);
    done = 0;
    Set_Input_Delay(2);
    while (!done) {
        Set_Ability_Help(unit_abilities, num_abilities, 0);
        Mark_Time();
        input = Get_Input();
        Scroll_Unit_Abilities(input, &i); /* i: the abilities shown, not used */
        if (input == reject_button) {
            done = 1;
            Play_Click_Sound_2();
            if (unit_list[unit_count - 1].level < HERO_LEVEL_CHAMPION && offer_type == OFFER_FOR_HIRE) {
                unit_list[unit_count - 1].level += 1;
                unit_list[unit_count - 1].experience = level_experience[unit_list[unit_count - 1].level];
            }
            Remove_Unit(unit_count - 1, REMOVE_DISMISSED);
        }
        if (input == accept_button) {
            Play_Click_Sound();
            merchant_item = 1; /* the hero is taken on: Draw_Hero_Offer shows Name Your Hero */
            hero_stats[PLAYER_HUMAN][hero].level = HERO_LEVEL_GONE; /* hired */
            if (hero_offer_type == OFFER_FOR_HIRE) wizard_records[PLAYER_HUMAN].gold -= hire_price;
            if (hero_offer_type % 2 == 1) { /* summoned: at the summoning circle */
                unit_list[unit_count - 1].x = wizard_records[PLAYER_HUMAN].summoning_circle_x;
                unit_list[unit_count - 1].y = wizard_records[PLAYER_HUMAN].summoning_circle_y;
                unit_list[unit_count - 1].plane = wizard_records[PLAYER_HUMAN].summoning_circle_plane;
            }
            /* BUG: a prisoner freed from a lair while 9 units stand in the wizard's fortress city can push
               one of them out to a square nearby, or lose it, though the hero never comes there. Add_Hero
               puts every hero in the fortress city, and Enter_Lair moves the prisoner to the lair only after
               room has been made. Once the fortress has fallen, the unit pushed out can be the enemy's. */
            Make_Room_In_Group(unit_count - 1);
            accepted = 1;
            done = 1;
        }
        Clear_Controls_After(reject_button);
        Add_Ability_Controls(x + 8, y + 108, unit_abilities, num_abilities, first_shown_ability);
        if (!done) {
            Set_Draw_To_Back_Page();
            Draw_Hero_Offer();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    if (accepted == 1) {
        Set_Font(4, 4, 4, 4);
        /* LATENT BUG: help on the hero's name box would come from a wrong help entry instead of none.
           Edit_Text takes no key string, as Add_Text_Entry does, so the "" passed lands in its
           help_entry and the -1 meant for it is ignored. Edit_Text reads keys and clicks itself and
           ends at any click, never looking up a control's help, so the wrong entry is never used. */
        Edit_Text(x + 45, y + 75, 120, wizard_records[PLAYER_HUMAN].heroes[hero_slot].name, 13, 0, 0, 0, cursor_colors,
                  "", -1);
        Far_String_Copy(player_heroes[hero].name, wizard_records[PLAYER_HUMAN].heroes[hero_slot].name, 0);
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    Load_Pictures_For_Overland();
    Redraw_And_Show_Main_Screen();
    Start_Shortage_Flash();
    Clear_Help_Regions();
    return accepted;
}

/* Draws the mercenary offer: the unit's view on the HIRE panel and the title giving how many
 * mercenaries are for hire and their price in gold. */
void far Draw_Mercenary_Offer(void)
{
    char number[10]; /* the count, then the price */
    register int x = 25, y = 17;

    Restore_Back_Page_From_Page_2();
    Draw_Unit_View(x, y, UNIT_VIEW_OVERLAND, unit_count - 1, unit_abilities, num_abilities, item_picture_work_buf);
    Draw_Picture(x - 25, 0, hire_background);
    Set_Text_Background_Color(0xA3);
    Set_Font(4, 4, 0, 0);
    if (num_mercenaries == 1) {
        strcpy(message_buffer, "Mercenary for Hire: ");
    } else {
        itoa(num_mercenaries, number, 10);
        strcpy(message_buffer, number);
        strcat(message_buffer, " Mercenaries for Hire: ");
    }
    itoa(hire_price, number, 10);
    strcat(message_buffer, number);
    strcat(message_buffer, " gold");
    Draw_String_Centered(x + 103, y - 11, message_buffer);
}

/* Offers the human count mercenaries of unit_type at level for price gold, showing one made for the
 * view and removed again. Returns 1 if hired, else 0; the caller makes the units and takes the gold. */
int far Show_Mercenary_Offer(int unit_type, int count, int level, int price)
{
    int input, reject_button, hire_button, x, y, hired;
    register int done, unit = unit_type;

    x = 25;
    y = 17;
    Stop_Shortage_Flash();
    Reset_Screen_Space();
    Set_Draw_To_Back_Page();
    Reset_Map_Draw();
    Redraw_Main_Screen();
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    Load_Pictures_For_Unit_View();
    mercenary_unit_type = unit;
    num_mercenaries = count;
    hire_price = price;
    Set_Pressed_Text_Offset(1, 1);
    Add_Unit(mercenary_unit_type, PLAYER_HUMAN, wizard_fortresses->x, wizard_fortresses->y, wizard_fortresses->plane,
        HOME_CITY_NONE);
    unit_list[unit_count - 1].level = level;
    unit_list[unit_count - 1].experience = level_experience[level];
    Load_Hire_Screen(unit);
    Load_Battle_Unit(unit_count - 1, battle_unit);
    List_Unit_Abilities(unit_count - 1, unit_abilities, &num_abilities);
    Init_Hire_View_Abilities(unit_count - 1, num_abilities);
    Set_Redraw_Routine(Draw_Mercenary_Offer, 2);
    Clear_Controls();
    Set_Font(4, 4, 0, 0);
    hire_button = Add_Button(x + 221, y + 143, "Hire", blank_button_picture, "", -1);
    reject_button = Add_Button(x + 221, y + 162, "Reject", blank_button_picture, (char *)-1, -1);
    Set_Font(0, 0, 2, 0);
    screen_transition = TRANSITION_DISSOLVE;
    Set_Draw_To_Back_Page();
    Draw_Mercenary_Offer();
    Draw_Controls();
    Show_Back_Page();
    screen_transition = TRANSITION_NONE;
    done = 0;
    Set_Input_Delay(2);
    Load_LBX_Records_To_Buffer("hlpentry", HELP_HIRING, help_regions, 0, 23, sizeof(struct Help_Region));
    Set_Help_Regions(help_regions, 23);
    while (!done) {
        Set_Ability_Help(unit_abilities, num_abilities, 0);
        input = Get_Input();
        if (input == reject_button) {
            done = 1;
            Play_Click_Sound_2();
            unit_count = unit_count - 1; /* the unit made for the view */
            hired = 0;
        }
        if (input == hire_button) {
            Play_Click_Sound();
            done = 1;
            unit_count = unit_count - 1;
            hired = 1;
        }
        if (!done) {
            Set_Draw_To_Back_Page();
            Draw_Mercenary_Offer();
            Show_Back_Page();
        }
    }
    Clear_Controls();
    Load_Pictures_For_Overland();
    Redraw_And_Show_Main_Screen();
    Disable_Redraw_Routine();
    Undo_Space_To_Mark(screen_space);
    Near_Allocate_Undo(screen_space); /* screen_space is not read: it takes no parameter */
    Start_Shortage_Flash();
    Clear_Help_Regions();
    return hired;
}

/* A computer wizard hires the hero unit_type into hero_slot at its cost (halved if Charismatic) if
 * that leaves a tenth of their gold. Returns 0 if Add_Hero fails, which it never does.
 * Changed in CP 1.60 (IW099): a computer wizard turns down a hero whose unit type number is not
 * above four times the number of heroes it has, keeping its slots for stronger heroes. */
int far AI_Hire_Hero(int player_arg, int hero_slot, int unit_type)
{
    int spendable, ok;
    int player = player_arg, cost;

    cost = unit_types[unit_type].cost;
    if (wizard_records[player].charismatic > 0) cost /= 2;
    spendable = (long)wizard_records[player].gold * 90 / 100;
    if (spendable >= cost) {
        ok = Add_Hero(player, unit_type, hero_slot, 0);
        if (ok == 0) return 0;
        Make_Room_In_Group(unit_count - 1);
        wizard_records[player].gold -= cost;
        hero_stats[player][unit_type].level = HERO_LEVEL_GONE; /* hired */
    }
    /* LATENT BUG: whether the computer wizard hired the hero would be read wrongly. Once the hero is
       hired or the gold falls short, AI_Hire_Hero returns no value, leaving whatever AX holds; its
       one caller, Roll_Merchant_And_Hire_Offers, ignores the result. */
}

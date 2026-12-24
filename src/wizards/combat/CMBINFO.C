#include "GLOBALS.H"
int movement_icons[3];     /* walking, flying, swimming or sailing */
int damage_bar_picture;
int unit_figures_picture;        /* the unit's figures drawn together, to fade it out and in */
signed char combat_heavenly_light;    /* combat_map's, owner + 1 or 0 */
signed char combat_cloud_of_shadow;    /* combat_map's, owner + 1 or 0 */
signed char combat_structure;    /* combat_map's structure */
int effect_frame_picture;        /* drawn behind each effect's picture */
int combat_info_bottom_picture;
int combat_info_middle_picture;
int combat_info_top_picture;
int num_enchantment_rows;        /* the larger wizard's count of its own effects, one per row */
int combat_node_aura;        /* -1 none, else the type of the node whose aura holds the combat square:
                      0 sorcery, 1 nature, 2 chaos */
int num_common_effects;        /* entries both sides share, padded to even: two per row */
int num_combat_effects;        /* all effects in play; while the panel fills, the wizards' own */
struct Combat_Effect *combat_effects[14];
int combat_info_top;        /* screen y */
int combat_info_left;        /* screen x */
char compix_lbx[6] = "COMPIX";
char empty_text[1] = {0};
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char escape_hotkey[2] = {27, 0};
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char spells_suffix[8] = " Spells";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char crusade_name[8] = "Crusade";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char holy_arms_name[10] = "Holy Arms";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char charm_of_life_name[14] = "Charm Of Life";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char zombie_mastery_name[15] = "Zombie Mastery";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char dispels_non_sorcery_text[21] = "Dispells Non-Sorcery";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char dispels_non_chaos_text[19] = "Dispells Non-Chaos";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char dispels_non_nature_text[20] = "Dispells Non-Nature";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char sorcery_node_aura_name[18] = "Sorcery Node Aura";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char nature_node_aura_name[17] = "Nature Node Aura";
/* Changed in CP 1.60 (W755FEAT): its bytes hold other strings and tables of the new combat info
   panel. */
char chaos_node_aura_name[16] = "Chaos Node Aura";

/*
 * Shows the combat info panel of the combat screen's Info button: the effects in play for both sides and each
 * wizard's own combat enchantments, centred over the battlefield, until the player clicks anywhere or presses Esc.
 * Changed in CP 1.60 (W755FEAT): the panel also shows the global enchantments and retorts that act
 * in the battle, any Spell Ward, and each side's strongest unit and hero auras.
 */
void far Show_Combat_Info_Panel(void)
{
    int done;
    int key;
    int screen_area;    /* the whole screen, so that any click closes the panel */
    register int i;
    register int height;

    combat_structure = combat_map->structure;
    combat_cloud_of_shadow = combat_map->city_enchantments[CITY_SPELL_CLOUD_OF_SHADOW];
    combat_heavenly_light = combat_map->city_enchantments[CITY_SPELL_HEAVENLY_LIGHT];
    Clear_Controls();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Combat_Info_Panel, 1);
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    text_buf = Near_Allocate_First(0x50);
    for (i = 0; i < 14; i++) {
        combat_effects[i] = Near_Allocate_Next(0x1E);
    }
    Mark_Space(world_data_space);
    Mark_Space(screen_space);
    Allocate_Next_Space_Block(screen_space, 0x3DE);
    combat_info_bottom_picture = Append_LBX_Entry_To_Space(compix_lbx, 56, world_data_space);
    combat_info_middle_picture = Append_LBX_Entry_To_Space(compix_lbx, 57, world_data_space);
    effect_frame_picture = Append_LBX_Entry_To_Space(compix_lbx, 59, world_data_space);
    for (i = 0; i < 14; i++) {  /* the 14 effect pictures lie in memory one after another from crusade_picture */
        (&crusade_picture)[i] = Append_LBX_Entry_To_Space(compix_lbx, i + 42, world_data_space);
    }
    combat_info_top_picture = Append_LBX_Entry_To_Space(compix_lbx, 58, screen_space);
    Fill_Combat_Effects();
    combat_info_left = 50;
    combat_info_top = 10;
    if (num_common_effects > 0) {
        height = num_common_effects / 2 * 19 + 9;
    } else {
        height = 4;
    }
    if (num_enchantment_rows > 0) {
        height = combat_info_top + num_enchantment_rows * 20 + height + 21;
    } else {
        height = combat_info_top + num_enchantment_rows * 20 + height;
    }
    combat_info_top = 100 - height / 2;  /* centred on the screen, the starting top taken as a margin */
    height = combat_info_top + height;   /* the panel's bottom, not used further */
    Clear_Help_Regions();
    for (i = 0; i < 20; i++) {
        help_regions[i].help_entry = -1;
        help_regions[i].x1 = 0;
        help_regions[i].y1 = 0;
        help_regions[i].x2 = 0;
        help_regions[i].y2 = 0;
    }
    Set_Help_Regions(help_regions, 20);
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        screen_area = Add_Click_Area(0, 0, 319, 199, escape_hotkey, -1);
        key = Get_Input();
        if (key == screen_area) {
            done = -1;
        }
        if (done == 0) {
            Restore_Back_Page_From_Page_2();
            Draw_Combat_Info_Panel();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Undo_Space_To_Mark(screen_space);
    Undo_Space_To_Mark(world_data_space);
    Clear_Controls();
    Disable_Redraw_Routine();
    screen_transition = 3;
    Clear_Help_Regions();
}
/*
 * Draws the combat info panel: its frame sized to num_common_effects and num_enchantment_rows, a
 * "<name> Spells" heading over each wizard's column and each effect in play, recording its help area.
 * Changed in CP 1.60 (W755FEAT): it draws the new panel: the shared effects at the top, then each
 * side's global effects or auras, four at a time, under its wizard's name.
 */
void far Draw_Combat_Info_Panel(void)
{
    int bottom_y;
    int x;
    int y;
    int row_y;          /* below combat_info_top */
    char colors[4];
    int past_common;    /* the loop has reached the wizards' own effects */
    register int i;
    register int middle_y;

    Set_Draw_To_Back_Page();
    if (num_common_effects > 0) {
        middle_y = num_common_effects / 2 * 19 + 9;
    } else {
        middle_y = 4;
    }
    middle_y = combat_info_top + middle_y;
    Set_Window(0, 0, 319, middle_y);
    Draw_Clipped_Picture(combat_info_left, combat_info_top, combat_info_top_picture);
    Reset_Window();
    if (num_enchantment_rows > 0) {
        bottom_y = num_enchantment_rows * 20 + middle_y + 21;
    } else {
        bottom_y = num_enchantment_rows * 20 + middle_y;
    }
    Set_Window(0, 0, 319, bottom_y);
    Draw_Clipped_Picture(combat_info_left, middle_y, combat_info_middle_picture);
    if (num_enchantment_rows > 0) {
        Reset_Window();
    } else {
        Set_Window(0, bottom_y, 319, 199);
        bottom_y -= 2;
    }
    Draw_Clipped_Picture(combat_info_left, bottom_y, combat_info_bottom_picture);
    Reset_Window();
    colors[0] = 0xFA;
    colors[1] = 0xB1;
    Set_Text_Shadow_Color(0xFE);
    Set_Font_Colors(2, colors);
    Set_Font_Style_Shadow_Down(2, 0xF, 0, 0);
    Set_Font_Space_Width(2);
    if (num_enchantment_rows > 0) {
        if (num_common_effects > 0) {
            row_y = num_common_effects / 2 * 19 + 15;
        } else {
            row_y = 11;
        }
        if (combat_opponent < PLAYER_NEUTRAL) {  /* not the neutral player */
            strcpy(text_buf, wizard_records[combat_opponent].name);
            strcat(text_buf, spells_suffix);
            Draw_String_Centered(combat_info_left + 54, combat_info_top + row_y, text_buf);
        }
        strcpy(text_buf, wizard_records[human_side].name);
        strcat(text_buf, spells_suffix);
        Draw_String_Centered(combat_info_left + 170, combat_info_top + row_y, text_buf);
    }
    if (num_common_effects > 0) {
        row_y = 10;
    } else {
        row_y = 26;
    }
    past_common = 0;
    for (i = 0; i < num_common_effects + num_enchantment_rows * 2; i++) {
        if (i >= num_common_effects && num_common_effects > 0 && past_common == 0) {
            past_common = 1;
            row_y = 31;
        }
        x = combat_info_left + i % 2 * 112 + 11;
        y = combat_info_top + row_y + i / 2 * 19;
        Draw_Picture(x - 1, y - 1, effect_frame_picture);
        if (combat_effects[i]->picture == -1) {
            continue;
        }
        Draw_Picture(x, y, combat_effects[i]->picture);
        Draw_String(x + 20, y + 5, combat_effects[i]->name);
        help_regions[i].help_entry = combat_effects[i]->help_entry;
        help_regions[i].x1 = x;
        help_regions[i].y1 = y;
        help_regions[i].x2 = x + 100;
        help_regions[i].y2 = y + 15;
    }
}
/* Fills combat_effects for the combat info panel: the common effects, then each wizard's own
   enchantments that act in combat, two to a row (the opponent's on the left, the human player's on the right);
   num_enchantment_rows gets the longer column's length.
   Changed in CP 1.60 (W755FEAT): it fills the new panel's lists itself: the node's aura, the city's
   enchantments, the global enchantments and retorts that act, and each side's strongest auras. */
void far Fill_Combat_Effects(void)
{
    int side;
    int num_opponent_effects;
    register int slot;
    register int wizard;

    Fill_Common_Combat_Effects();
    num_combat_effects = 0;
    slot = num_common_effects;
    num_opponent_effects = 0;
    wizard = combat_opponent;
    for (side = 0; side < 2; side++) {
        if (wizard < PLAYER_NEUTRAL) {  /* not the neutral player */
            if (wizard_records[wizard].enchantments[GLOBAL_CRUSADE] > 0) {
                combat_effects[slot]->picture = crusade_picture;
                combat_effects[slot]->help_entry = 622;
                strcpy(combat_effects[slot]->name, crusade_name);
                num_combat_effects++;
                slot += 2;
            }
            if (wizard_records[wizard].enchantments[GLOBAL_HOLY_ARMS] > 0) {
                combat_effects[slot]->picture = holy_arms_picture;
                combat_effects[slot]->help_entry = 623;
                strcpy(combat_effects[slot]->name, holy_arms_name);
                num_combat_effects++;
                slot += 2;
            }
            if (wizard_records[wizard].enchantments[GLOBAL_CHARM_OF_LIFE] > 0) {
                combat_effects[slot]->picture = charm_of_life_picture;
                combat_effects[slot]->help_entry = 624;
                strcpy(combat_effects[slot]->name, charm_of_life_name);
                num_combat_effects++;
                slot += 2;
            }
            if (wizard_records[wizard].enchantments[GLOBAL_ZOMBIE_MASTERY] > 0) {
                combat_effects[slot]->picture = zombie_mastery_picture;
                combat_effects[slot]->help_entry = 625;
                strcpy(combat_effects[slot]->name, zombie_mastery_name);
                num_combat_effects++;
                slot += 2;
            }
        }
        wizard = human_player;
        slot = num_common_effects + 1;
        if (side == 0) {
            num_opponent_effects = num_combat_effects;
        }
    }
    num_enchantment_rows = (num_combat_effects - num_opponent_effects > num_opponent_effects)
                         ? num_combat_effects - num_opponent_effects : num_opponent_effects;
}

/* Empties combat_effects and fills it with the effects in play for both sides: the node's dispelling,
   its aura, the city's Cloud Of Shadow and Heavenly Light (shown as "Cloud Of Darkness" and "Holy Light"),
   Chaos Surge and Eternal Night, padded to even.
   Changed in CP 1.60 (W755FEAT): its bytes hold part of Show_Combat_Info_Panel's new code. */
void far Fill_Common_Combat_Effects(void)
{
    int slot;
    int i;

    for (i = 0; i < 14; i++) {
        combat_effects[i]->picture = -1;
    }
    slot = 0;
    /* a combat at a node: the node dispels the other realms' spells */
    switch (combat_structure) {
    case 9:
        combat_effects[slot]->picture = dispels_non_sorcery_picture;
        combat_effects[slot]->help_entry = 612;
        strcpy(combat_effects[slot]->name, dispels_non_sorcery_text);
        slot++;
        break;
    case 10:
        combat_effects[slot]->picture = dispels_non_chaos_picture;
        combat_effects[slot]->help_entry = 613;
        strcpy(combat_effects[slot]->name, dispels_non_chaos_text);
        slot++;
        break;
    case 11:
        combat_effects[slot]->picture = dispels_non_nature_picture;
        combat_effects[slot]->help_entry = 614;
        strcpy(combat_effects[slot]->name, dispels_non_nature_text);
        slot++;
        break;
    }
    switch (combat_node_aura) {
    case 0:
        combat_effects[slot]->picture = sorcery_node_aura_picture;
        combat_effects[slot]->help_entry = 615;
        strcpy(combat_effects[slot]->name, sorcery_node_aura_name);
        slot++;
        break;
    case 1:
        combat_effects[slot]->picture = nature_node_aura_picture;
        combat_effects[slot]->help_entry = 617;
        strcpy(combat_effects[slot]->name, nature_node_aura_name);
        slot++;
        break;
    case 2:
        combat_effects[slot]->picture = chaos_node_aura_picture;
        combat_effects[slot]->help_entry = 616;
        strcpy(combat_effects[slot]->name, chaos_node_aura_name);
        slot++;
        break;
    }
    if (combat_target_type == 1) {  /* a city */
        if (combat_cloud_of_shadow > 0) {
            combat_effects[slot]->picture = cloud_of_darkness_picture;
            combat_effects[slot]->help_entry = 618;
            strcpy(combat_effects[slot]->name, "Cloud Of Darkness");
            slot++;
        }
        if (combat_heavenly_light > 0) {
            combat_effects[slot]->picture = holy_light_picture;
            combat_effects[slot]->help_entry = 619;
            strcpy(combat_effects[slot]->name, "Holy Light");
            slot++;
        }
    }
    /* Chaos Surge and Eternal Night act on every combat, whichever wizard cast them */
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[GLOBAL_CHAOS_SURGE] > 0) {
            combat_effects[slot]->picture = chaos_surge_picture;
            combat_effects[slot]->help_entry = 620;
            strcpy(combat_effects[slot]->name, "Chaos Surge");
            slot++;
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[GLOBAL_ETERNAL_NIGHT] > 0) {
            combat_effects[slot]->picture = eternal_night_picture;
            combat_effects[slot]->help_entry = 621;
            strcpy(combat_effects[slot]->name, "Eternal Night");
            slot++;
            break;
        }
    }
    if (slot % 2) {  /* two to a row: an empty slot ends an odd row */
        combat_effects[slot]->picture = -1;
        slot++;
    }
    num_common_effects = slot;
}

/* Returns how many effects are in play in this combat: the ones Fill_Common_Combat_Effects and Fill_Combat_Effects list,
   without the padding, read from combat_map since Show_Combat_Info_Panel's copies may not be set yet.
   Changed in CP 1.60 (W755FEAT): it only tells whether the panel has anything to show, the new
   effects included, not how many. */
int far Count_Combat_Effects(void)
{
    int count;
    int wizard;
    int i;

    count = 0;
    wizard = combat_opponent;
    for (i = 0; i < 2; i++) {  /* the opponent, then the human player */
        if (wizard < PLAYER_NEUTRAL) {  /* not the neutral player */
            if (wizard_records[wizard].enchantments[GLOBAL_CRUSADE] > 0) {
                count++;
            }
            if (wizard_records[wizard].enchantments[GLOBAL_HOLY_ARMS] > 0) {
                count++;
            }
            if (wizard_records[wizard].enchantments[GLOBAL_CHARM_OF_LIFE] > 0) {
                count++;
            }
            if (wizard_records[wizard].enchantments[GLOBAL_ZOMBIE_MASTERY] > 0) {
                count++;
            }
        }
        wizard = human_player;
    }
    /* one case per node kind, as in Fill_Common_Combat_Effects */
    switch (combat_map->structure) {
    case 9:
        count++;
        break;
    case 10:
        count++;
        break;
    case 11:
        count++;
        break;
    }
    switch (combat_node_aura) {
    case 0:
        count++;
        break;
    case 1:
        count++;
        break;
    case 2:
        count++;
        break;
    }
    if (combat_target_type == 1) {  /* a city */
        if (combat_map->city_enchantments[CITY_SPELL_CLOUD_OF_SHADOW] > 0) {
            count++;
        }
        if (combat_map->city_enchantments[CITY_SPELL_HEAVENLY_LIGHT] > 0) {
            count++;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[GLOBAL_CHAOS_SURGE] > 0) {
            count++;
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[GLOBAL_ETERNAL_NIGHT] > 0) {
            count++;
            break;
        }
    }
    return count;
}

/* Sets combat_node_aura to the type of the first node on combat_plane whose aura holds the
   combat square (combat_x, combat_y), or to -1 if no node's does. */
void far Find_Combat_Node_Aura(void)
{
    int node;
    int square;
    int aura;

    aura = -1;
    for (node = 0; node < 30 && aura == -1; node++) {
        if (magic_nodes[node].plane == combat_plane) {
            for (square = 0; square < magic_nodes[node].power && aura == -1; square++) {
                if (magic_nodes[node].aura_x[square] == combat_x && magic_nodes[node].aura_y[square] == combat_y) {
                    aura = magic_nodes[node].type;
                }
            }
        }
    }
    combat_node_aura = aura;
}

/* Draws a live battle unit's figures together into unit_figures_picture (allocated in
   world_data_space even for a dead unit), always facing 7, for the animations that teleport it,
   sink it into or raise it from the battlefield. */
void far Draw_Unit_Figures_Picture(int unit)
{
    int num_figures;
    int max_figures;
    int x;
    int y;
    int owner;
    int enchantment_outline;
    int picture_effect;
    int figure_pictures_idx;
    int frame;
    int square_x;
    int square_y;
    int facing_x;
    int facing_y;
    int far *facing_pictures;
    int table_segment;
    int offset;
    int figure;
    int facing;

    unit_figures_picture = Allocate_Next_Space_Block(world_data_space, 0x7C);
    if (battle_units[unit].status != BATTLE_ACTIVE) {
        return;
    }
    /* LATENT BUG: the picture of a unit teleporting, merging or appearing would overwrite the first
       6 bytes of anything lying after it in world_data_space. Create_Blank_Bitmap's 47 by 42 bitmap and
       its header take 1990 bytes, 6 more than the 0x7C paragraphs allocated for unit_figures_picture;
       nothing is allocated in world_data_space after it while the picture is in use. */
    Create_Blank_Bitmap(47, 42, unit_figures_picture);
    num_figures = battle_units[unit].figures;
    max_figures = battle_units[unit].max_figures;
    /* spell 111, Hydra: its unit is one figure, its figures are its heads */
    if (unit_list[battle_units[unit].unit_idx].unit_type == spell_data[SPELL_HYDRA].effect.w) {
        num_figures = 1;
        max_figures = 1;
    }
    Set_Enchantment_Outline(unit);
    Set_Battle_Unit_Animation(unit);
    Set_Invisibility_Effect(unit);
    figure_pictures_idx = battle_units[unit].figure_pictures_idx;
    owner = battle_units[unit].owner;
    enchantment_outline = battle_units[unit].enchantment_outline;
    picture_effect = battle_units[unit].picture_effect;
    if (battle_units[unit].always_animated == 1) {
        frame = animated_unit_frame;
    } else if (battle_units[unit].moving == 1) {
        frame = (battle_units[unit].animated_moving == 1) ? animated_unit_frame : walk_frame;
    } else {
        frame = 1;
    }
    /* the facing, worked out as Add_Combat_Figure does */
    square_x = battle_units[unit].x;
    square_y = battle_units[unit].y;
    facing_x = battle_units[unit].facing_x;
    facing_y = battle_units[unit].facing_y;
    if (square_x > facing_x) {
        if (square_y > facing_y) {
            facing = 0;
        } else if (square_y < facing_y) {
            facing = 6;
        } else {
            facing = 7;
        }
    } else if (square_x < facing_x) {
        if (square_y > facing_y) {
            facing = 2;
        } else if (square_y < facing_y) {
            facing = 4;
        } else {
            facing = 3;
        }
    } else {
        if (square_y > facing_y) {
            facing = 1;
        } else if (square_y < facing_y) {
            facing = 5;
        } else {
            facing = 2;
        }
    }
    /* the unit's figure picture set, as Reset_Figure_EMM_Space maps it; its first block holds
       the picture for each facing */
    Reset_Figure_EMM_Space(figure_pictures_idx);
    if ((figure_pictures_idx & 1) == 0) {
        offset = 0;
    } else {
        offset = 0x200;
    }
    offset += figure_pictures_idx * 0x38;
    table_segment = Allocate_First_Space_Block(emm_page_frame + offset, 2);
    facing_pictures = Segment_To_Far_Pointer(table_segment);
    facing = 7;    /* the original overrides the facing worked out above */
    Set_Picture_Frame(facing_pictures[facing], frame);
    Draw_Picture_To_Bitmap(facing_pictures[facing], work_picture_buf);
    Set_Banner_Colors(owner);
    Add_Enchantment_Outline(enchantment_outline);
    Apply_Picture_Effect(picture_effect);
    for (figure = 0; figure < num_figures; figure++) {
        Get_Combat_Figure_Position(max_figures, figure, &x, &y);
        Draw_Bitmap_To_Bitmap(x, y - 4, unit_figures_picture, work_picture_buf);
    }
}

/* Makes active the owner's unit with moves left nearest the active one (Activate_Nearest_Battle_Unit),
   setting no_unit_can_move if none has any; then, if the active unit is not human_side's, makes the
   attacker's first battle unit active, without Set_Active_Battle_Unit.
   Changed in CP 1.60 (W451FIX): when the active unit is not the human's it makes the human side's
   first unit active, not the attacker's, and any active unit that can move clears the immobilized
   state. */
void far Activate_Next_Battle_Unit(int owner)
{
    int none_can_move;
    register int i;
    register int done;

    none_can_move = 0;
    done = 0;
    while (done == 0) {    /* runs once, but the compiler needs the loop for the bytes */
        none_can_move = Activate_Nearest_Battle_Unit(owner);
        if (none_can_move == 1) {
            no_unit_can_move = 1;
        } else {
            units_immobilized = 0;
        }
        done = 1;
    }
    if (all_units_moved == 0) {    /* the overland map's flag, not a combat one */
        if (battle_units[active_battle_unit].moves > 0 && battle_units[active_battle_unit].owner == human_side) {
            units_immobilized = 0;
        }
    } else {
        /* empty, but the compiler needs it for the bytes */
    }
    if (battle_units[active_battle_unit].owner != human_side) {
        for (i = 0; i < num_battle_units; i++) {
            /* BUG: when none of a defending player's units can move, their battle turn ends at once,
               without "All units are immobilized. Select an action.", so their wizard cannot cast a
               spell in it. The test is combat_attacker, not human_side: for a defending human it
               makes the computer's first unit active, and Run_Combat ends the turn (clearing
               units_immobilized) while the active unit is not human_side's. Fixed in CP 1.60
               (W495FIX). */
            if (battle_units[i].owner == combat_attacker) {
                active_battle_unit = i;
                break;
            }
        }
    }
}
/* Makes active the owner's live unit with moves left nearest the active unit, preferring units
   not told to Wait (action 5); picking a waiting one clears every Wait. Returns 1 if none can move. */
int far Activate_Nearest_Battle_Unit(int owner)
{
    int done;
    int none_can_move;
    int distance;
    int next_unit;
    int nearest_waiting_distance;
    int nearest_waiting_unit;
    int nearest_distance;
    int nearest_unit;
    int num_own_units;
    int unused;
    int num_seen;
    int active_x;
    int active_y;
    register int i;
    register int unit;

    active_x = battle_units[active_battle_unit].x;
    active_y = battle_units[active_battle_unit].y;
    num_own_units = 0;
    for (i = 0; i < num_battle_units; i++) {
        if (battle_units[i].status == BATTLE_ACTIVE && battle_units[i].owner == owner) {
            num_own_units++;
        }
    }
    nearest_waiting_distance = 1000;
    nearest_waiting_unit = -1;
    nearest_distance = 1000;
    nearest_unit = -1;
    unused = -1;
    none_can_move = 0;
    done = 0;
    next_unit = 0;
    num_seen = 0;
    while (done == 0) {
        unit = next_unit;
        if (battle_units[unit].status == BATTLE_ACTIVE && battle_units[unit].owner == owner) {
            if (battle_units[unit].moves > 0) {
                /* the battlefield does not wrap; 60 is the overland width */
                distance = Wrapped_Distance(active_x, active_y, battle_units[unit].x, battle_units[unit].y, 60);
                switch (battle_units[unit].action) {
                case 5:    /* Wait */
                    if (nearest_waiting_distance > distance) {
                        nearest_waiting_distance = distance;
                        nearest_waiting_unit = unit;
                    }
                    break;
                default:
                    if (nearest_distance > distance) {
                        nearest_distance = distance;
                        nearest_unit = unit;
                    }
                    break;
                }
            }
            num_seen++;
        }
        next_unit++;
        if (num_seen == num_own_units) {
            if (nearest_unit == -1) {
                if (nearest_waiting_unit == -1) {
                    done = 1;
                    none_can_move = 1;
                } else {
                    Set_Active_Battle_Unit(nearest_waiting_unit);
                    done = 1;
                    for (i = 0; i < num_battle_units; i++) {
                        if (battle_units[i].action == 5) {
                            battle_units[i].action = 0;
                        }
                    }
                }
            } else {
                done = 1;
                Set_Active_Battle_Unit(nearest_unit);
            }
        }
    }
    return none_can_move;
}

/* Warns in combat that the player cannot cast a spell now: reason 1 when the wizard has already
   cast this turn, 2 when an attempt to cast found nothing that could be cast. */
void far Show_Combat_Cast_Warning(int reason)
{
    Clear_Controls();
    switch (reason) {
    case 2:
        Show_Alt_Warning("You are unable to throw spells at this time.");
        break;
    case 1:
        Show_Alt_Warning("You may only cast once per turn.");
        break;
    }
}

/* Moves a battle unit under Confusion's random-move effect to a random square it can reach
   (up to 600 tries at combat_grid), then ends its turn. */
void far Move_Confused_Unit_Randomly(int unit_arg)
{
    int target_x;
    int target_y;
    int y;
    int x;
    int found;
    register int unit;
    register int i;

    unit = unit_arg;    /* a register copy: a register parameter compiles differently */
    found = 0;
    for (i = 0; i < 600 && found == 0; i++) {
        x = Roll_Die(21) - 1;
        y = Roll_Die(22) - 1;
        if (combat_grid[y][x] == -1) {
            target_x = x;
            target_y = y;
            found = 1;
        }
    }
    if (found == 1) {
        Move_Battle_Unit(unit, target_x, target_y);
    }
    battle_units[unit].action = 4;
    battle_units[unit].moves = 0;
}

/* Allocates a battle's tables in screen_space (battle_units, the bonus tables, a cleared combat_wide_enchantments),
   loads COMPIX's buttons and icons, and gives figure_pictures work blocks past a mark that it then undoes. */
void far Allocate_Combat_Tables_And_Icons(void)
{
    register int i;

    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 0xF9));
    holy_bonus = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 6));
    resistance_to_all_bonus = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 6));
    leadership_bonus = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 6));
    combat_spell_button = Append_LBX_Entry_To_Space(compix_lbx, 1, screen_space);
    combat_wait_button = Append_LBX_Entry_To_Space(compix_lbx, 2, screen_space);
    combat_done_button = Append_LBX_Entry_To_Space(compix_lbx, 3, screen_space);
    combat_auto_button = Append_LBX_Entry_To_Space(compix_lbx, 4, screen_space);
    combat_info_button = Append_LBX_Entry_To_Space(compix_lbx, 20, screen_space);
    combat_flee_button = Append_LBX_Entry_To_Space(compix_lbx, 21, screen_space);
    combat_wide_enchantments = (signed char far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 3));
    for (i = 0; i < 30; i++) {
        combat_wide_enchantments[i] = 0;
    }
    combat_enchantment_icons[0] = Append_LBX_Entry_To_Space(compix_lbx, 5, screen_space);
    combat_enchantment_icons[1] = Append_LBX_Entry_To_Space(compix_lbx, 6, screen_space);
    combat_enchantment_icons[2] = Append_LBX_Entry_To_Space(compix_lbx, 7, screen_space);
    combat_enchantment_icons[3] = Append_LBX_Entry_To_Space(compix_lbx, 8, screen_space);
    combat_enchantment_icons[4] = Append_LBX_Entry_To_Space(compix_lbx, 9, screen_space);
    combat_enchantment_icons[5] = Append_LBX_Entry_To_Space(compix_lbx, 10, screen_space);
    combat_enchantment_icons[6] = Append_LBX_Entry_To_Space(compix_lbx, 11, screen_space);
    combat_enchantment_icons[7] = Append_LBX_Entry_To_Space(compix_lbx, 12, screen_space);
    combat_enchantment_icons[8] = Append_LBX_Entry_To_Space(compix_lbx, 13, screen_space);
    combat_enchantment_icons[9] = Append_LBX_Entry_To_Space(compix_lbx, 14, screen_space);
    combat_enchantment_icons[10] = Append_LBX_Entry_To_Space(compix_lbx, 15, screen_space);
    combat_enchantment_icons[11] = Append_LBX_Entry_To_Space(compix_lbx, 41, screen_space);
    combat_enchantment_icons[12] = Append_LBX_Entry_To_Space(compix_lbx, 60, screen_space);
    combat_enchantment_icons[13] = Append_LBX_Entry_To_Space(compix_lbx, 79, screen_space);
    combat_enchantment_icons[14] = Append_LBX_Entry_To_Space(compix_lbx, 80, screen_space);
    combat_cancel_button = Append_LBX_Entry_To_Space(compix_lbx, 22, screen_space);
    combat_spell_button_disabled = Append_LBX_Entry_To_Space(compix_lbx, 23, screen_space);
    combat_wait_button_disabled = Append_LBX_Entry_To_Space(compix_lbx, 24, screen_space);
    combat_done_button_disabled = Append_LBX_Entry_To_Space(compix_lbx, 28, screen_space);
    unused_combat_auto_disabled = Append_LBX_Entry_To_Space(compix_lbx, 26, screen_space);
    combat_info_button_disabled = Append_LBX_Entry_To_Space(compix_lbx, 25, screen_space);
    combat_flee_button_disabled = Append_LBX_Entry_To_Space(compix_lbx, 27, screen_space);
    for (i = 0; i < 9; i++) {
        active_unit_attack_icons[i] = Append_LBX_Entry_To_Space(compix_lbx, i + 29, screen_space);
    }
    for (i = 0; i < 3; i++) {
        movement_icons[i] = Append_LBX_Entry_To_Space(compix_lbx, i + 38, screen_space);
    }
    for (i = 0; i < 18; i++) {
        combat_stat_icons[i] = Append_LBX_Entry_To_Space(compix_lbx, i + 61, screen_space);
    }
    damage_bar_picture = Append_LBX_Entry_To_Space(compix_lbx, 18, screen_space);
    Mark_Space(screen_space);
    for (i = 0; i < 18; i++) {
        figure_pictures[i] = Allocate_Next_Space_Block(screen_space, 0x37);
    }
    Undo_Space_To_Mark(screen_space);
    Allocate_Combat_Near_Buffers();
}
/* Allocates combat's near-heap buffers from its start: the movement and path tables,
   combat_mouse_region, combat_grid's 22 rows and text_buf; again after screens that reuse it. */
void far Allocate_Combat_Near_Buffers(void)
{
    register int i;

    combat_move_costs = Near_Allocate_First(0x1F8);
    combat_path_costs = Near_Allocate_Next(0x1F8);
    combat_path_from_cells = Near_Allocate_Next(0x3F0);
    combat_path_x = Near_Allocate_Next(0x3C);
    combat_path_y = Near_Allocate_Next(0x3C);
    combat_mouse_region = Near_Allocate_Next(0xC);
    for (i = 0; i < 22; i++) {
        combat_grid[i] = Near_Allocate_Next(0x15);
    }
    text_buf = Near_Allocate_Next(0x14);
}
/* The Spell button when the player's battle unit unit can cast: if the wizard has not cast this turn, asks "Who Will
   Cast" (the wizard, the unit or Cancel), else the unit casts; warns when the caster can cast nothing, then redraws. */
void far Cast_Spell_As_Wizard_Or_Unit(int unit)
{
    int choice;
    char *choices[4];
    register int result;            /* Cast_Combat_Spell's: 0 nothing castable, 2 cast; 1 on Cancel */

    if (wizard_can_cast == 1) {
        choices[0] = wizard_records[0].name;
        choices[1] = unit_types[unit_list[battle_units[unit].unit_idx].unit_type].name;
        choices[2] = "Cancel";
        choices[3] = empty_text;
        Clear_Controls();
        choice = Show_List_Box(3, choices, 0, "Who Will Cast");
        switch (choice) {
        case 0:
            result = Cast_Combat_Spell(human_player + 20, combat_x, combat_y, combat_plane);
            switch (result) {       /* a switch, not an if: the bytes need its jump */
            case 2:
                wizard_can_cast = 0;
                break;
            }
            break;
        case 1:
            result = Cast_Combat_Spell(unit, combat_x, combat_y, combat_plane);
            break;
        default:
            result = 1;
        }
    } else {
        result = Cast_Combat_Spell(unit, combat_x, combat_y, combat_plane);
    }
    if (result == 0) {
        Show_Combat_Cast_Warning(2);
    }
    Draw_Combat_Background();
}



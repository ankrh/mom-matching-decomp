/* FUN_799B0: loads the panel's pictures and entries, centres the panel, then redraws it with
   FUN_79C5B until Add_Click_Area's field is the one FUN_1FC38 returns, and releases them.
   FUN_79C5B: draws the panel sized by num_common_effects and num_enchantment_rows, the two players' names over their
   columns, and each combat_effects entry's picture and text, recording its hit box in help_regions.
   Fill_Combat_Effects: fills the panel's effects: the common ones with Fill_Common_Combat_Effects, then the opponent's Crusade,
   Holy Arms, Charm Of Life and Zombie Mastery in the left column and the human player's in the right.
   Fill_Common_Combat_Effects: fills the effects both sides share (the node's dispelling, its aura, the city's Cloud Of
   Shadow and Heavenly Light, Chaos Surge, Eternal Night), padded to even, into num_common_effects.
   Count_Combat_Effects: returns how many effects are in play, the count Fill_Combat_Effects and Fill_Common_Combat_Effects fill before padding.
   Find_Combat_Node_Aura: sets combat_node_aura to the type of the node on combat_plane whose aura holds the
   combat square, or to -1 if none does.
   FUN_7A50E: unless battle_units[unit].f_34 is set, draws the unit's figure picture (from its f_0E
   table) and its f_0D figures at the Get_Combat_Figure_Position positions for its f_13.
   FUN_7AAAE: calls Clear_Controls, then passes FUN_CF622 the message "You are unable to throw spells at this time." for 2 or "You may only cast once per turn." for 1.
   FUN_7AAD8: tries up to 600 random squares for one whose combat_grid entry is -1 and moves the unit
   there with FUN_6CC78, then sets its f_54 to 4 and its f_07 to 0.
   FUN_7AB77: loads screen_space's tables (battle_units, holy_bonus/9A/96, a cleared combat_wide_enchantments) and pictures into
   combat_enchantment_icons, g_C42x, active_unit_attack_icons, movement_icons, combat_stat_icons and figure_pictures, then allocates buffers with FUN_7AF70.
   FUN_7AF70: allocates the buffers combat_move_costs, combat_path_costs, combat_path_from_cells, combat_path_x, combat_path_y, combat_mouse_region, combat_grid's 22
   rows and text_buf with FUN_07AD2 and FUN_07B09.
   FUN_7AFEE: if wizard_can_cast is 1, asks with FUN_CF89D (naming the unit's unit_types entry) whether to run
   FUN_831CB for human_player + 20 (clearing wizard_can_cast on 2) or for the unit, else runs it for the unit;
   reports a 0 result with FUN_7AAAE(2), then calls FUN_F2840. */
#include "MOM.H"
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
char escape_hotkey[2] = {27, 0};
char spells_suffix[8] = " Spells";
char crusade_name[8] = "Crusade";
char holy_arms_name[10] = "Holy Arms";
char charm_of_life_name[14] = "Charm Of Life";
char zombie_mastery_name[15] = "Zombie Mastery";
char dispels_non_sorcery_text[21] = "Dispells Non-Sorcery";
char dispels_non_chaos_text[19] = "Dispells Non-Chaos";
char dispels_non_nature_text[20] = "Dispells Non-Nature";
char sorcery_node_aura_name[18] = "Sorcery Node Aura";
char nature_node_aura_name[17] = "Nature Node Aura";
char chaos_node_aura_name[16] = "Chaos Node Aura";

void far FUN_799B0(void)
{
    int done;
    int key;
    int field;
    register int i;
    register int height;

    combat_structure = combat_map->structure;
    combat_cloud_of_shadow = combat_map->city_enchantments[6];
    combat_heavenly_light = combat_map->city_enchantments[0x15];
    Clear_Controls();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(FUN_79C5B, 1);
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    text_buf = FUN_07AD2(0x50);
    for (i = 0; i < 14; i++) {
        combat_effects[i] = FUN_07B09(0x1E);
    }
    Mark_Space(world_data_space);
    Mark_Space(screen_space);
    FUN_07E1C(screen_space, 0x3DE);
    combat_info_bottom_picture = FUN_08283(compix_lbx, 0x38, world_data_space);
    combat_info_middle_picture = FUN_08283(compix_lbx, 0x39, world_data_space);
    effect_frame_picture = FUN_08283(compix_lbx, 0x3B, world_data_space);
    for (i = 0; i < 14; i++) {
        (&crusade_picture)[i] = FUN_08283(compix_lbx, i + 0x2A, world_data_space);
    }
    combat_info_top_picture = FUN_08283(compix_lbx, 0x3A, screen_space);
    Fill_Combat_Effects();
    combat_info_left = 0x32;
    combat_info_top = 0xA;
    if (num_common_effects > 0) {
        height = num_common_effects / 2 * 19 + 9;
    } else {
        height = 4;
    }
    if (num_enchantment_rows > 0) {
        height = combat_info_top + num_enchantment_rows * 20 + height + 0x15;
    } else {
        height = combat_info_top + num_enchantment_rows * 20 + height;
    }
    combat_info_top = 100 - height / 2;
    height = combat_info_top + height;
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
        field = Add_Click_Area(0, 0, 0x13F, 0xC7, escape_hotkey, -1);
        key = FUN_1FC38();
        if (key == field) {
            done = -1;
        }
        if (done == 0) {
            Restore_Back_Page_From_Page_2();
            FUN_79C5B();
            FUN_06DC3();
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
void far FUN_79C5B(void)
{
    int bottom;
    int x;
    int y;
    int row;
    char str[4];
    int second;
    register int i;
    register int top;

    Set_Draw_To_Back_Page();
    if (num_common_effects > 0) {
        top = num_common_effects / 2 * 19 + 9;
    } else {
        top = 4;
    }
    top = combat_info_top + top;
    Set_Window(0, 0, 0x13F, top);
    FUN_13A01(combat_info_left, combat_info_top, combat_info_top_picture);
    Reset_Window();
    if (num_enchantment_rows > 0) {
        bottom = num_enchantment_rows * 20 + top + 0x15;
    } else {
        bottom = num_enchantment_rows * 20 + top;
    }
    Set_Window(0, 0, 0x13F, bottom);
    FUN_13A01(combat_info_left, top, combat_info_middle_picture);
    if (num_enchantment_rows > 0) {
        Reset_Window();
    } else {
        Set_Window(0, bottom, 0x13F, 0xC7);
        bottom -= 2;
    }
    FUN_13A01(combat_info_left, bottom, combat_info_bottom_picture);
    Reset_Window();
    str[0] = 0xFA;
    str[1] = 0xB1;
    Set_Text_Shadow_Color(0xFE);
    Set_Font_Colors(2, str);
    Set_Font_Style_Shadow_Down(2, 0xF, 0, 0);
    Set_Font_Space_Width(2);
    if (num_enchantment_rows > 0) {
        if (num_common_effects > 0) {
            row = num_common_effects / 2 * 19 + 0xF;
        } else {
            row = 0xB;
        }
        if (combat_opponent < 5) {
            strcpy(text_buf, wizard_records[combat_opponent].name);
            strcat(text_buf, spells_suffix);
            Draw_String_Centered(combat_info_left + 0x36, combat_info_top + row, text_buf);
        }
        strcpy(text_buf, wizard_records[human_side].name);
        strcat(text_buf, spells_suffix);
        Draw_String_Centered(combat_info_left + 0xAA, combat_info_top + row, text_buf);
    }
    if (num_common_effects > 0) {
        row = 0xA;
    } else {
        row = 0x1A;
    }
    second = 0;
    for (i = 0; i < num_common_effects + num_enchantment_rows * 2; i++) {
        if (i >= num_common_effects && num_common_effects > 0 && second == 0) {
            second = 1;
            row = 0x1F;
        }
        x = combat_info_left + i % 2 * 0x70 + 0xB;
        y = combat_info_top + row + i / 2 * 19;
        FUN_13913(x - 1, y - 1, effect_frame_picture);
        if (combat_effects[i]->picture == -1) {
            continue;
        }
        FUN_13913(x, y, combat_effects[i]->picture);
        Draw_String(x + 0x14, y + 5, combat_effects[i]->name);
        help_regions[i].help_entry = combat_effects[i]->help_entry;
        help_regions[i].x1 = x;
        help_regions[i].y1 = y;
        help_regions[i].x2 = x + 100;
        help_regions[i].y2 = y + 0xF;
    }
}
/* Fills combat_effects for the combat info panel: the common effects, then each wizard's own
   enchantments that act in combat, two to a row (the opponent's on the left, the human player's on the right);
   num_enchantment_rows gets the longer column's length. */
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
        if (wizard < 5) {  /* not the neutral player */
            if (wizard_records[wizard].enchantments[17] > 0) {
                combat_effects[slot]->picture = crusade_picture;
                combat_effects[slot]->help_entry = 0x26E;
                strcpy(combat_effects[slot]->name, crusade_name);
                num_combat_effects++;
                slot += 2;
            }
            if (wizard_records[wizard].enchantments[19] > 0) {
                combat_effects[slot]->picture = holy_arms_picture;
                combat_effects[slot]->help_entry = 0x26F;
                strcpy(combat_effects[slot]->name, holy_arms_name);
                num_combat_effects++;
                slot += 2;
            }
            if (wizard_records[wizard].enchantments[21] > 0) {
                combat_effects[slot]->picture = charm_of_life_picture;
                combat_effects[slot]->help_entry = 0x270;
                strcpy(combat_effects[slot]->name, charm_of_life_name);
                num_combat_effects++;
                slot += 2;
            }
            if (wizard_records[wizard].enchantments[2] > 0) {
                combat_effects[slot]->picture = zombie_mastery_picture;
                combat_effects[slot]->help_entry = 0x271;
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
   Chaos Surge and Eternal Night, padded to even. */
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
        combat_effects[slot]->help_entry = 0x264;
        strcpy(combat_effects[slot]->name, dispels_non_sorcery_text);
        slot++;
        break;
    case 10:
        combat_effects[slot]->picture = dispels_non_chaos_picture;
        combat_effects[slot]->help_entry = 0x265;
        strcpy(combat_effects[slot]->name, dispels_non_chaos_text);
        slot++;
        break;
    case 11:
        combat_effects[slot]->picture = dispels_non_nature_picture;
        combat_effects[slot]->help_entry = 0x266;
        strcpy(combat_effects[slot]->name, dispels_non_nature_text);
        slot++;
        break;
    }
    switch (combat_node_aura) {
    case 0:
        combat_effects[slot]->picture = sorcery_node_aura_picture;
        combat_effects[slot]->help_entry = 0x267;
        strcpy(combat_effects[slot]->name, sorcery_node_aura_name);
        slot++;
        break;
    case 1:
        combat_effects[slot]->picture = nature_node_aura_picture;
        combat_effects[slot]->help_entry = 0x269;
        strcpy(combat_effects[slot]->name, nature_node_aura_name);
        slot++;
        break;
    case 2:
        combat_effects[slot]->picture = chaos_node_aura_picture;
        combat_effects[slot]->help_entry = 0x268;
        strcpy(combat_effects[slot]->name, chaos_node_aura_name);
        slot++;
        break;
    }
    if (combat_target_type == 1) {  /* a city */
        if (combat_cloud_of_shadow > 0) {
            combat_effects[slot]->picture = cloud_of_darkness_picture;
            combat_effects[slot]->help_entry = 0x26A;
            strcpy(combat_effects[slot]->name, "Cloud Of Darkness");
            slot++;
        }
        if (combat_heavenly_light > 0) {
            combat_effects[slot]->picture = holy_light_picture;
            combat_effects[slot]->help_entry = 0x26B;
            strcpy(combat_effects[slot]->name, "Holy Light");
            slot++;
        }
    }
    /* Chaos Surge and Eternal Night act on every combat, whichever wizard cast them */
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[10] > 0) {
            combat_effects[slot]->picture = chaos_surge_picture;
            combat_effects[slot]->help_entry = 0x26C;
            strcpy(combat_effects[slot]->name, "Chaos Surge");
            slot++;
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[0] > 0) {
            combat_effects[slot]->picture = eternal_night_picture;
            combat_effects[slot]->help_entry = 0x26D;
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
   without the padding, read from combat_map since FUN_799B0's copies may not be set yet. */
int far Count_Combat_Effects(void)
{
    int count;
    int wizard;
    int i;

    count = 0;
    wizard = combat_opponent;
    for (i = 0; i < 2; i++) {  /* the opponent, then the human player */
        if (wizard < 5) {  /* not the neutral player */
            if (wizard_records[wizard].enchantments[17] > 0) {  /* Crusade */
                count++;
            }
            if (wizard_records[wizard].enchantments[19] > 0) {  /* Holy Arms */
                count++;
            }
            if (wizard_records[wizard].enchantments[21] > 0) {  /* Charm Of Life */
                count++;
            }
            if (wizard_records[wizard].enchantments[2] > 0) {  /* Zombie Mastery */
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
        if (combat_map->city_enchantments[6] > 0) {  /* Cloud Of Shadow */
            count++;
        }
        if (combat_map->city_enchantments[0x15] > 0) {  /* Heavenly Light */
            count++;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[10] > 0) {  /* Chaos Surge */
            count++;
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        if (wizard_records[i].enchantments[0] > 0) {  /* Eternal Night */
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

void far FUN_7A50E(int unit)
{
    int count;
    int frames;
    int x;
    int y;
    int f35;
    int f50;
    int f60;
    int f0E;
    int mode;
    int x1;
    int y1;
    int x2;
    int y2;
    int far *table;
    int handle;
    int offset;
    int i;
    int dir;

    unit_figures_picture = ((int (far *)(int, int))FUN_07E1C)(world_data_space, 0x7C);
    if (battle_units[unit].status != 0) {
        return;
    }
    FUN_13176(0x2F, 0x2A, unit_figures_picture);
    count = battle_units[unit].figures;
    frames = battle_units[unit].max_figures;
    if (unit_list[battle_units[unit].unit_idx].unit_type == spell_data[111].f_20.w) {
        count = 1;
        frames = 1;
    }
    Set_Enchantment_Outline(unit);
    Set_Battle_Unit_Animation(unit);
    Set_Invisibility_Effect(unit);
    f0E = battle_units[unit].figure_pictures_idx;
    f35 = battle_units[unit].owner;
    f50 = battle_units[unit].enchantment_outline;
    f60 = battle_units[unit].picture_effect;
    if (battle_units[unit].always_animated == 1) {
        mode = animated_unit_frame;
    } else if (battle_units[unit].moving == 1) {
        mode = (battle_units[unit].f_62 == 1) ? animated_unit_frame : walk_frame;
    } else {
        mode = 1;
    }
    x1 = battle_units[unit].x;
    y1 = battle_units[unit].y;
    x2 = battle_units[unit].facing_x;
    y2 = battle_units[unit].facing_y;
    if (x1 > x2) {
        if (y1 > y2) {
            dir = 0;
        } else if (y1 < y2) {
            dir = 6;
        } else {
            dir = 7;
        }
    } else if (x1 < x2) {
        if (y1 > y2) {
            dir = 2;
        } else if (y1 < y2) {
            dir = 4;
        } else {
            dir = 3;
        }
    } else {
        if (y1 > y2) {
            dir = 1;
        } else if (y1 < y2) {
            dir = 5;
        } else {
            dir = 2;
        }
    }
    Reset_Figure_EMM_Space(f0E);
    if ((f0E & 1) == 0) {
        offset = 0;
    } else {
        offset = 0x200;
    }
    offset += f0E * 0x38;
    handle = FUN_07D1E(emm_page_frame + offset, 2);
    table = Segment_To_Far_Pointer(handle);
    dir = 7;
    FUN_13D2C(table[dir], mode);
    FUN_13BBB(table[dir], work_picture_buf);
    Set_Banner_Colors(f35);
    FUN_7BD5E(f50);
    FUN_7B90E(f60);
    for (i = 0; i < count; i++) {
        Get_Combat_Figure_Position(frames, i, &x, &y);
        FUN_15438(x, y - 4, unit_figures_picture, work_picture_buf);
    }
}

/* Makes the owner's next unit with moves left the active one, setting no_unit_can_move if none
   has any; then, if the active unit is not human_side's, makes the attacker's first unit active. */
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
    if (all_units_moved == 0) {
        if (battle_units[active_battle_unit].moves > 0 && battle_units[active_battle_unit].owner == human_side) {
            units_immobilized = 0;
        }
    } else {
        /* empty, but the compiler needs it for the bytes */
    }
    if (battle_units[active_battle_unit].owner != human_side) {
        for (i = 0; i < num_battle_units; i++) {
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
        if (battle_units[i].status == 0 && battle_units[i].owner == owner) {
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
        if (battle_units[unit].status == 0 && battle_units[unit].owner == owner) {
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

void far FUN_7AAAE(int which)
{
    Clear_Controls();
    switch (which) {
    case 2:
        FUN_CF622("You are unable to throw spells at this time.");
        break;
    case 1:
        FUN_CF622("You may only cast once per turn.");
        break;
    }
}

void far FUN_7AAD8(int unitArg)
{
    int foundX;
    int foundY;
    int y;
    int x;
    int found;
    register int unit;
    register int i;

    unit = unitArg;
    found = 0;
    for (i = 0; i < 600 && found == 0; i++) {
        x = FUN_0FFA8(0x15) - 1;
        y = FUN_0FFA8(0x16) - 1;
        if (combat_grid[y][x] == -1) {
            foundX = x;
            foundY = y;
            found = 1;
        }
    }
    if (found == 1) {
        FUN_6CC78(unit, foundX, foundY);
    }
    battle_units[unit].action = 4;
    battle_units[unit].moves = 0;
}

void far FUN_7AB77(void)
{
    register int i;

    battle_units = (struct Battle_Unit far *)Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 0xF9));
    holy_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 6));
    resistance_to_all_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 6));
    leadership_bonus = Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 6));
    combat_spell_button = FUN_08283(compix_lbx, 1, screen_space);
    combat_wait_button = FUN_08283(compix_lbx, 2, screen_space);
    combat_done_button = FUN_08283(compix_lbx, 3, screen_space);
    combat_auto_button = FUN_08283(compix_lbx, 4, screen_space);
    combat_info_button = FUN_08283(compix_lbx, 0x14, screen_space);
    combat_flee_button = FUN_08283(compix_lbx, 0x15, screen_space);
    combat_wide_enchantments = (signed char far *)Segment_To_Far_Pointer(((int (far *)(int, int))FUN_07E1C)(screen_space, 3));
    for (i = 0; i < 30; i++) {
        combat_wide_enchantments[i] = 0;
    }
    combat_enchantment_icons[0] = FUN_08283(compix_lbx, 5, screen_space);
    combat_enchantment_icons[1] = FUN_08283(compix_lbx, 6, screen_space);
    combat_enchantment_icons[2] = FUN_08283(compix_lbx, 7, screen_space);
    combat_enchantment_icons[3] = FUN_08283(compix_lbx, 8, screen_space);
    combat_enchantment_icons[4] = FUN_08283(compix_lbx, 9, screen_space);
    combat_enchantment_icons[5] = FUN_08283(compix_lbx, 0xA, screen_space);
    combat_enchantment_icons[6] = FUN_08283(compix_lbx, 0xB, screen_space);
    combat_enchantment_icons[7] = FUN_08283(compix_lbx, 0xC, screen_space);
    combat_enchantment_icons[8] = FUN_08283(compix_lbx, 0xD, screen_space);
    combat_enchantment_icons[9] = FUN_08283(compix_lbx, 0xE, screen_space);
    combat_enchantment_icons[10] = FUN_08283(compix_lbx, 0xF, screen_space);
    combat_enchantment_icons[11] = FUN_08283(compix_lbx, 0x29, screen_space);
    combat_enchantment_icons[12] = FUN_08283(compix_lbx, 0x3C, screen_space);
    combat_enchantment_icons[13] = FUN_08283(compix_lbx, 0x4F, screen_space);
    combat_enchantment_icons[14] = FUN_08283(compix_lbx, 0x50, screen_space);
    combat_cancel_button = FUN_08283(compix_lbx, 0x16, screen_space);
    combat_spell_button_disabled = FUN_08283(compix_lbx, 0x17, screen_space);
    combat_wait_button_disabled = FUN_08283(compix_lbx, 0x18, screen_space);
    combat_done_button_disabled = FUN_08283(compix_lbx, 0x1C, screen_space);
    g_C428 = FUN_08283(compix_lbx, 0x1A, screen_space);
    combat_info_button_disabled = FUN_08283(compix_lbx, 0x19, screen_space);
    combat_flee_button_disabled = FUN_08283(compix_lbx, 0x1B, screen_space);
    for (i = 0; i < 9; i++) {
        active_unit_attack_icons[i] = FUN_08283(compix_lbx, i + 0x1D, screen_space);
    }
    for (i = 0; i < 3; i++) {
        movement_icons[i] = FUN_08283(compix_lbx, i + 0x26, screen_space);
    }
    for (i = 0; i < 18; i++) {
        combat_stat_icons[i] = FUN_08283(compix_lbx, i + 0x3D, screen_space);
    }
    damage_bar_picture = FUN_08283(compix_lbx, 0x12, screen_space);
    Mark_Space(screen_space);
    for (i = 0; i < 18; i++) {
        figure_pictures[i] = ((int (far *)(int, int))FUN_07E1C)(screen_space, 0x37);
    }
    Undo_Space_To_Mark(screen_space);
    FUN_7AF70();
}
void far FUN_7AF70(void)
{
    register int i;

    combat_move_costs = FUN_07AD2(0x1F8);
    combat_path_costs = FUN_07B09(0x1F8);
    combat_path_from_cells = FUN_07B09(0x3F0);
    combat_path_x = FUN_07B09(0x3C);
    combat_path_y = FUN_07B09(0x3C);
    combat_mouse_region = FUN_07B09(0xC);
    for (i = 0; i < 22; i++) {
        combat_grid[i] = FUN_07B09(0x15);
    }
    text_buf = FUN_07B09(0x14);
}
void far FUN_7AFEE(int unit)
{
    int choice;
    char *list[4];
    register int result;

    if (wizard_can_cast == 1) {
        list[0] = wizard_records[0].name;
        list[1] = unit_types[unit_list[battle_units[unit].unit_idx].unit_type].name;
        list[2] = "Cancel";
        list[3] = empty_text;
        Clear_Controls();
        choice = FUN_CF89D(3, list, 0, "Who Will Cast");
        switch (choice) {
        case 0:
            result = ((int (far *)(int, int, int, int))FUN_831CB)(human_player + 0x14, combat_x, combat_y, combat_plane);
            switch (result) {
            case 2:
                wizard_can_cast = 0;
                break;
            }
            break;
        case 1:
            result = ((int (far *)(int, int, int, int))FUN_831CB)(unit, combat_x, combat_y, combat_plane);
            break;
        default:
            result = 1;
        }
    } else {
        result = ((int (far *)(int, int, int, int))FUN_831CB)(unit, combat_x, combat_y, combat_plane);
    }
    if (result == 0) {
        FUN_7AAAE(2);
    }
    FUN_F2840();
}



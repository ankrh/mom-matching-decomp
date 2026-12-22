#include "MOM.H"

/*
 * Picks a file name by kind (1-6) and alt flag, then loads its entries 0-47 into
 * combat_tile_pictures, 48-52 into terrain_decoration_pictures and 53-57 into
 * terrain_feature_pictures (kind 0 does nothing, returns 0).
 */
int far FUN_F2710(int kind, int alt)
{
    int handle;
    char name[30];
    int i;

    Reset_Combat_Tile_EMM_Space();
    if (kind == 0)
        return 0;
    if (kind == 1 || kind == 2 || kind == 6)
        strcpy(name, alt == 0 ? "CMBGRASS" : "CMBGRASC");
    else if (kind == 3)
        strcpy(name, alt == 0 ? "CMBDESRT" : "CMBDESRC");
    else if (kind == 4)
        strcpy(name, alt == 0 ? "CMBMOUNT" : "CMBMOUNC");
    else if (kind == 5)
        strcpy(name, alt == 0 ? "CMBTUNDR" : "CMBTUNDC");
    handle = Allocate_First_Space_Block(emm_page_frame, 1);
    for (i = 0; i < 0x30; i++)
        combat_tile_pictures[i] = Append_LBX_Entry_To_Space(name, i, emm_page_frame);
    for (i = 0; i < 5; i++)
        terrain_decoration_pictures[i] = Append_LBX_Entry_To_Space(name, i + 0x30, emm_page_frame);
    for (i = 0; i < 5; i++)
        terrain_feature_pictures[i] = Append_LBX_Entry_To_Space(name, i + 0x35, emm_page_frame);
}

/*
 * Draws the combat screen's background (the squares' ground, a Chaos Node's picture, the combat
 * panel) and saves it as page 2; steps the combat animations' frames. River squares get plain ground.
 */
void far Draw_Combat_Background(void)
{
    int first_x;
    int first_y;
    int screen_x;
    int screen_y;
    int square_x;
    int square_y;
    int tile;
    int screen_row;
    int screen_col;

    Set_Draw_To_Back_Page();
    Reset_Window();
    Reset_Combat_Tile_EMM_Space();
    for (screen_row = 0; screen_row < 22; screen_row++) {
        first_x = screen_row / 2;
        first_y = (screen_row + 1) / 2 + 9;
        for (screen_col = 0; screen_col < 11; screen_col++) {
            square_x = first_x + screen_col;
            square_y = first_y - screen_col;
            screen_x = screen_col * 32 - (screen_row & 1) * 16;
            screen_y = screen_row * 8 - 8;
            tile = combat_map->tiles[square_y][square_x];
            if (tile >= 0x38)
                tile = (square_x + square_y) & 3;
            if (tile < 0x30)
                Draw_Clipped_Picture(screen_x, screen_y, combat_tile_pictures[tile]);
        }
    }
    road_frame = (road_frame + 1) % 5;
    water_frame = (water_frame + 1) % 5;
    node_frame = (node_frame + 1) % 8;
    if (wall_frame_toggle == 0)
        wall_frame = (wall_frame + 1) % 4;
    wall_frame_toggle = 1 - wall_frame_toggle;
    combat_spell_frame++;
    if (combat_spell_frame > 30000)
        combat_spell_frame = 0;
    if (combat_map->structure == 10) {
        Combat_Square_To_Screen(6, 11, 0, 0, &screen_x, &screen_y);
        screen_x -= 46;
        screen_y -= 13;
        Draw_Picture(screen_x, screen_y, combat_chaos_node_still_picture);
    }
    if (walk_frame_falling == 0) {
        walk_frame++;
        if (walk_frame == 3) {
            walk_frame_falling = 1;
            walk_frame = 1;
        }
    } else {
        walk_frame--;
        if (walk_frame == -1) {
            walk_frame_falling = 0;
            walk_frame = 1;
        }
    }
    animated_unit_frame = (animated_unit_frame + 1) % 3;
    if (attacker_melee_frame == 1)
        attacker_melee_frame = 3;
    else
        attacker_melee_frame = 1;
    if (defender_melee_frame == 1)
        defender_melee_frame = 3;
    else
        defender_melee_frame = 1;
    Draw_Picture(0, 164, combat_panel_picture);
    Save_Back_Page_To_Page_2();
}

/*
 * Stores kind in wall_rise_kind, fills figure_pictures[0-17] from Allocate_Next_Space_Block and loads the kind's
 * WALLRISE entries (0: 12 from city_walls_style*12, 1: 14 from 0x24, 2: 14 from 0x32) into
 * wall_rise_pictures.
 */
void far FUN_F2A2D(int kind)
{
    int i;

    wall_rise_kind = kind;
    Mark_Space(screen_space);
    for (i = 0; i < 0x12; i++)
        figure_pictures[i] = Allocate_Next_Space_Block(screen_space, 0x37);
    switch (kind) {
    case 0:
        for (i = 0; i < 0xC; i++)
            wall_rise_pictures[i] = Append_LBX_Entry_To_Space("WALLRISE", city_walls_style * 12 + i, screen_space);
        break;
    case 1:
        for (i = 0; i < 0xE; i++)
            wall_rise_pictures[i] = Append_LBX_Entry_To_Space("WALLRISE", i + 0x24, screen_space);
        break;
    case 2:
        for (i = 0; i < 0xE; i++)
            wall_rise_pictures[i] = Append_LBX_Entry_To_Space("WALLRISE", i + 0x32, screen_space);
        break;
    }
    Undo_Space_To_Mark(screen_space);
}

/* Allocates a battle's combat map, draw list, missiles and vortexes at the start of screen_space, and
   its movement and path tables at the start of the near heap (Allocate_Combat_Near_Buffers redoes these). */
void far Allocate_Combat_Buffers(void)
{
    combat_map = (struct Combat_Map far *)Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 0x15C));
    combat_draw_entries = (struct Combat_Draw_Entry far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 0x1E2));
    combat_missiles = (struct Combat_Missile far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 0xA));
    vortexes = (struct Combat_Vortex far *)Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 9));
    combat_move_costs = Near_Allocate_First(0x1F8);
    combat_path_costs = Near_Allocate_Next(0x1F8);
    combat_path_from_cells = Near_Allocate_Next(0x3F0);
    combat_path_x = Near_Allocate_Next(0x3C);
    combat_path_y = Near_Allocate_Next(0x3C);
}

/* Starts a ranged attack's missiles: one from each of the shooter's num_figures figures on square
   (from_x, from_y) to a figure on square (to_x, to_y), facing one of 8 ways, drawn from missile_pictures[picture]. */
void far Start_Ranged_Attack_Missiles(int num_figures, int num_target_figures, int from_x, int from_y, int to_x, int to_y,
                   int picture)
{
    int i;
    int facing;
    int angle;
    int figure_x;
    int figure_y;
    int target_figure_x;
    int target_figure_y;
    int start_x;
    int start_y;
    int target_x;
    int target_y;
    int square_x;
    int square_y;

    for (i = 0; i < num_figures; i++) {
        Get_Combat_Figure_Position(num_figures, i, &figure_x, &figure_y);
        /* the original places the target figure by num_figures, not num_target_figures */
        Get_Combat_Figure_Position(num_figures, i % num_target_figures, &target_figure_x, &target_figure_y);
        Combat_Square_To_Screen(from_x, from_y, 0, 0, &start_x, &start_y);
        Combat_Square_To_Screen(to_x, to_y, 0, 0, &target_x, &target_y);
        figure_y -= 8;
        target_figure_y -= 8;
        square_x = start_x;
        square_y = start_y + 8;
        start_x += figure_x;
        start_y += figure_y;
        target_x += target_figure_x;
        target_y += target_figure_y;
        /* the facing is the 45-degree sector of the angle, in degrees, from the shooter's square */
        angle = Vector_Angle(target_x - square_x, target_y - square_y);
        if (angle < 22 || angle > 337)
            facing = 2;
        else if (angle < 69)
            facing = 3;
        else if (angle < 112)
            facing = 4;
        else if (angle < 158)
            facing = 5;
        else if (angle < 202)
            facing = 6;
        else if (angle < 248)
            facing = 7;
        else if (angle < 292)
            facing = 0;
        else
            facing = 1;
        combat_missiles[i].start_x = start_x;
        combat_missiles[i].start_y = start_y;
        combat_missiles[i].target_x = target_x;
        combat_missiles[i].target_y = target_y;
        combat_missiles[i].picture = picture;
        combat_missiles[i].progress = 10;
        combat_missiles[i].facing = facing;
    }
    num_combat_missiles = num_figures;
}

/*
 * Allocates 2 from the heap emm_page_frame + (unit & 1) * 0x200 + unit * 0x38 and loads the type's
 * 8 figure pictures (file type / 15 + 1, entries (type % 15) * 8 on) into it, then returns unit.
 */
int far FUN_F2D72(int type, int unit)
{
    int i;
    int handle;
    int base;
    int off;
    int far *pics;
    char num[6];
    char name[20];

    Reset_Figure_EMM_Space(unit);
    if ((unit & 1) == 0)
        off = 0;
    else
        off = 0x200;
    off += unit * 0x38;
    handle = Allocate_First_Space_Block(emm_page_frame + off, 2);
    pics = Segment_To_Far_Pointer(handle);
    itoa(type / 15 + 1, num, 10);
    strcpy(name, "FIGURE");
    if (type / 15 + 1 < 10)
        strcat(name, "S");
    strcat(name, num);
    strcat(name, "");
    base = type % 15 * 8;
    for (i = 0; i < 8; i++)
        pics[i] = Append_LBX_Entry_To_Space(name, base + i, emm_page_frame + off);
    Draw_Figure_Picture_To_Bitmap(unit, 0, 0, 0, 0);
    return unit;
}

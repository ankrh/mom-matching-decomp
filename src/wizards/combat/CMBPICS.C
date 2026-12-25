/*
 * Loading a battle's pictures: the ground, the terrain, structures and rising walls, the units'
 * figures and the missiles; and the allocation of its map and draw list.
 */
#include "GLOBALS.H"

/*
 * Loads the combat map's terrain pictures for the battle's terrain_kind (as Build_Combat_Map's) and plane
 * into the TILEXXX EMM space: the 48 tiles, 5 decorations and 5 terrain features of CMBGRASS
 * (grasslands, swamp, river, hills, forest), CMBDESRT, CMBMOUNT or CMBTUNDR, their Myrror sets
 * ending in C. Water (0) loads nothing and returns 0; otherwise the original returns no value.
 */
int far Load_Combat_Terrain_Pictures(int terrain_kind, int plane)
{
    int unused_handle;    /* the space's first block, set but not used */
    char lbx_name[30];
    int i;

    Reset_Combat_Tile_EMM_Space();
    if (terrain_kind == BATTLEFIELD_WATER)
        return 0;
    if (terrain_kind == BATTLEFIELD_GRASSLANDS || terrain_kind == BATTLEFIELD_HILLS ||
        terrain_kind == BATTLEFIELD_FOREST)
        strcpy(lbx_name, plane == PLANE_ARCANUS ? "CMBGRASS" : "CMBGRASC");
    else if (terrain_kind == BATTLEFIELD_DESERT)
        strcpy(lbx_name, plane == PLANE_ARCANUS ? "CMBDESRT" : "CMBDESRC");
    else if (terrain_kind == BATTLEFIELD_MOUNTAIN)
        strcpy(lbx_name, plane == PLANE_ARCANUS ? "CMBMOUNT" : "CMBMOUNC");
    else if (terrain_kind == BATTLEFIELD_TUNDRA)
        strcpy(lbx_name, plane == PLANE_ARCANUS ? "CMBTUNDR" : "CMBTUNDC");
    unused_handle = Allocate_First_Space_Block(emm_page_frame, 1);
    for (i = 0; i < 48; i++)
        combat_tile_pictures[i] = Append_LBX_Entry_To_Space(lbx_name, i, emm_page_frame);
    for (i = 0; i < 5; i++)
        terrain_decoration_pictures[i] = Append_LBX_Entry_To_Space(lbx_name, 48 + i, emm_page_frame);
    for (i = 0; i < 5; i++)
        terrain_feature_pictures[i] = Append_LBX_Entry_To_Space(lbx_name, 53 + i, emm_page_frame);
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
    for (screen_row = 0; screen_row < COMBAT_SCREEN_ROWS; screen_row++) {
        first_x = screen_row / 2;
        first_y = (screen_row + 1) / 2 + 9;
        for (screen_col = 0; screen_col < COMBAT_SCREEN_COLUMNS; screen_col++) {
            square_x = first_x + screen_col;
            square_y = first_y - screen_col;
            screen_x = screen_col * 32 - (screen_row & 1) * 16;
            screen_y = screen_row * 8 - 8;
            tile = combat_map->tiles[square_y][square_x];
            if (tile >= COMBAT_TILE_RIVER)
                tile = (square_x + square_y) & 3;
            if (tile < COMBAT_TILE_OCEAN)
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
    if (combat_map->structure == STRUCTURE_CHAOS_NODE) {
        Combat_Square_To_Screen(STRUCTURE_X, STRUCTURE_Y, 0, 0, &screen_x, &screen_y);
        screen_x -= 46;
        screen_y -= 13;
        Draw_Picture(screen_x, screen_y, combat_chaos_node_pictures[8]);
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
 * Loads into wall_rise_pictures the WALLRISE frames of the wall a combat spell raises, wall_kind
 * (a WALL_RISE_ constant; Wall of Stone in the city walls' style), past figure_pictures'
 * 18 work bitmaps as Allocate_Combat_Tables_And_Icons places them, in space it then undoes to its mark.
 */
void far Load_Wall_Rise_Pictures(int wall_kind)
{
    int i;

    wall_rise_kind = wall_kind;
    Mark_Space(screen_space);
    for (i = 0; i < MAX_FIGURE_PICTURES; i++)
        figure_pictures[i] = Allocate_Next_Space_Block(screen_space, 0x37);
    switch (wall_kind) {
    case WALL_RISE_CITY_WALLS:
        for (i = 0; i < 12; i++)
            wall_rise_pictures[i] = Append_LBX_Entry_To_Space("WALLRISE", city_walls_style * 12 + i, screen_space);
        break;
    case WALL_RISE_FIRE:
        /* LATENT BUG: the rising Wall of Fire's last section, on square (8, 10), would share its picture
           with a hit of no severity. wall_rise_pictures holds 13, so the 14th frame goes into
           hit_pictures[0], from which Add_Combat_Wall_Of_Fire reads it back for section 13; nothing else
           writes hit_pictures[0], and Draw_Combat_Draw_List draws no hit of hit_severity 0. */
        for (i = 0; i < NUM_WALL_SECTIONS; i++)
            wall_rise_pictures[i] = Append_LBX_Entry_To_Space("WALLRISE", 36 + i, screen_space);
        break;
    case WALL_RISE_DARKNESS:
        /* LATENT BUG: as for Wall of Fire, the rising Wall of Darkness's last section would share its
           picture with a hit of no severity: the 14th frame goes into hit_pictures[0], from which
           Add_Combat_Wall_Of_Darkness reads it back. */
        for (i = 0; i < NUM_WALL_SECTIONS; i++)
            wall_rise_pictures[i] = Append_LBX_Entry_To_Space("WALLRISE", 50 + i, screen_space);
        break;
    }
    Undo_Space_To_Mark(screen_space);
}

/* Allocates a battle's combat map, draw list, missiles and vortexes at the start of screen_space, and
   its movement and path tables at the start of the near heap (Allocate_Combat_Near_Buffers redoes these). */
void far Allocate_Combat_Buffers(void)
{
    combat_map = Segment_To_Far_Pointer(Allocate_First_Space_Block(screen_space, 0x15C));
    combat_draw_entries =
        Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space,
        0x1E2));
    combat_missiles = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 0xA));
    vortexes = Segment_To_Far_Pointer(Allocate_Next_Space_Block(screen_space, 9));
    combat_move_costs = Near_Allocate_First(0x1F8);
    combat_path_costs = Near_Allocate_Next(0x1F8);
    combat_path_from_cells = Near_Allocate_Next(0x3F0);
    combat_path_x = Near_Allocate_Next(0x3C);
    combat_path_y = Near_Allocate_Next(0x3C);
}

/* Starts a ranged attack's missiles: one from each of the shooter's num_figures figures on square
   (from_x, from_y) to a figure on square (to_x, to_y), facing one of 8 ways, drawn from missile_pictures[picture]. */
void far Start_Ranged_Attack_Missiles(int num_figures, int num_target_figures, int from_x, int from_y,
    int to_x, int to_y, int picture)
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
        /* BUG: where the shooter and its target have different numbers of figures (as at a lone hero),
           the missiles land a few pixels away from the target's figures. The target figure is placed by
           Get_Combat_Figure_Position with the shooter's num_figures, not num_target_figures. A shot at
           a city wall comes only from a one-figure Wall Crusher, so it lands right. */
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
            facing = FACING_RIGHT;
        else if (angle < 69)
            facing = FACING_DOWN_RIGHT;
        else if (angle < 112)
            facing = FACING_DOWN;
        else if (angle < 158)
            facing = FACING_DOWN_LEFT;
        else if (angle < 202)
            facing = FACING_LEFT;
        else if (angle < 248)
            facing = FACING_UP_LEFT;
        else if (angle < 292)
            facing = FACING_UP;
        else
            facing = FACING_UP_RIGHT;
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
 * Loads a unit type's eight figure pictures, one by facing, into figure picture set figure_pictures_idx's
 * FIGUREX EMM space, from FIGURES1-9 or FIGURE10-16 (15 unit types to a file), and returns
 * figure_pictures_idx. It then draws the first facing into work_picture_buf.
 */
int far Load_Figure_Picture_Set(int unit_type, int figure_pictures_idx)
{
    int i;
    int handle;
    int first_entry;
    int offset;    /* paragraphs into the mapped pages: idx * 0x38, + half a page if idx is odd */
    int far *pictures;
    char file_number[6];
    char lbx_name[20];

    Reset_Figure_EMM_Space(figure_pictures_idx);
    if ((figure_pictures_idx & 1) == 0)
        offset = 0;
    else
        offset = 0x200;
    offset += figure_pictures_idx * 0x38;
    /* the space's first block holds the table of the eight pictures */
    handle = Allocate_First_Space_Block(emm_page_frame + offset, 2);
    pictures = Segment_To_Far_Pointer(handle);
    itoa(unit_type / 15 + 1, file_number, 10);
    strcpy(lbx_name, "FIGURE");
    if (unit_type / 15 + 1 < 10)
        strcat(lbx_name, "S");
    strcat(lbx_name, file_number);
    strcat(lbx_name, "");    /* adds nothing, but the original has it */
    first_entry = unit_type % 15 * 8;
    for (i = 0; i < 8; i++)
        pictures[i] = Append_LBX_Entry_To_Space(lbx_name, first_entry + i, emm_page_frame + offset);
    Draw_Figure_Picture_To_Bitmap(figure_pictures_idx, FACING_UP, PLAYER_HUMAN, 0, 0);
    return figure_pictures_idx;
}

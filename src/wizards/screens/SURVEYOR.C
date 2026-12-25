/*
 * The Surveyor advisor's screen: the map with a panel describing the square under the mouse (its
 * terrain, special, site or city, and whether and how well a city could be built there).
 */
#include "GLOBALS.H"
char *surveyor_guard2_name;   /* second guard unit type's name, or "" */
char *surveyor_guard1_text;   /* first guard unit type's name, "Unexplored", or a node's "Warped"/spirit */
char *surveyor_site_name;   /* lair or node name, e.g. "Cave", "Chaos Node" */

/* Runs the Surveyor advisor's screen: the map, scrolled by right-click or the minimap, with a panel on
   the square under the mouse, until Cancel or Esc; the plane switch lasts only while it is open. */
void far Run_Surveyor_Screen(void)
{
    int unused_hovered;
    int origin_x;   /* the minimap's top-left square */
    int origin_y;
    int saved_plane;
    int esc_hotkey;
    register int input;
    int done;

    Stop_Group_Blink();
    Set_Text_Shadow_Color(0);
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Surveyor_Screen, 1);
    saved_plane = map_plane;
    minimap_picture = Allocate_First_Space_Block(screen_space, 153);
    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(100);
    surveyor_site_name = Near_Allocate_Next(100);
    surveyor_guard1_text = Near_Allocate_Next(50);
    surveyor_guard2_name = Near_Allocate_Next(50);
    Set_Unit_Draw_Priorities();
    Fill_Map_View_Squares(map_view_x, map_view_y, map_plane);
    Reset_Map_Draw();
    Build_Main_Screen_Minimap();
    Set_Input_Delay(1);
    Clear_Help_Regions();
    Set_Surveyor_Help();
    done = 0;
    while (done == 0) {
        Mark_Time();
        Clear_Controls();
        Add_Surveyor_Controls();
        esc_hotkey = Add_Hotkey(HOTKEY_ESC);
        input = Get_Input();
        unused_hovered = Get_Hovered_Control();
        if (input == map_cancel_control || input == esc_hotkey) {
            Play_Click_Sound();
            cur_screen = SCREEN_MAIN;
            done = -1;
        }
        if (input == plane_control) {
            Play_Click_Sound();
            /* BUG: the Surveyor's Plane button takes the selected units to the other plane, but on
               leaving the Surveyor the main screen shows the plane they have left. Change_Planes, the
               main screen's Plane routine, moves units that can change planes with the view, and
               Run_Surveyor_Screen then puts map_plane back to saved_plane. Fixed in CP 1.60. */
            Change_Planes(human_player, &map_view_x, &map_view_y, &map_plane);
            Reset_Map_Draw();
            Build_Main_Screen_Minimap();
            Disable_Redraw_Routine();
            Set_Redraw_Routine(Draw_Surveyor_Screen, 1);
        }
        if (input == minimap_control) {
            Play_Click_Sound();
            Get_Minimap_Origin(&origin_x, &origin_y, (map_view_x + MAP_VIEW_WIDTH / 2) % MAP_WIDTH,
                map_view_y + MAP_VIEW_HEIGHT / 2, MINIMAP_WIDTH, MINIMAP_HEIGHT);
            map_view_target_x = minimap_grid_col + origin_x;
            map_view_target_y = minimap_grid_row + origin_y;
            map_view_x = map_view_target_x;
            map_view_y = map_view_target_y;
            Center_Map_View(&map_view_x, &map_view_y, map_view_target_x, map_view_target_y, map_plane);
            Build_Main_Screen_Minimap();
            Set_Standard_Cursor();
            Reset_Map_Draw();
        }
        if (-map_grid_control == input) {   /* a right-click on the map scrolls it there */
            map_view_target_x += map_grid_col - MAP_VIEW_WIDTH / 2;
            map_view_target_y += map_grid_row - MAP_VIEW_HEIGHT / 2;
            Clamp_Map_View_Target();
        }
        if (done == 0) {
            Draw_Surveyor_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    Reset_Window();
    map_plane = saved_plane;
}

/* Adds the surveyor screen's controls: the menu bar buttons, the map and minimap click grids while
   the view is not scrolling, and the Cancel (C) button. */
void far Add_Surveyor_Controls(void)
{
    map_grid_control = NO_CONTROL;
    minimap_control = NO_CONTROL;
    Add_Menu_Bar_Buttons();
    /* the same view test twice: one if around both calls compiles differently */
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        map_grid_control = Add_Grid_Control(0, MAP_VIEW_TOP, MAP_SQUARE_WIDTH, MAP_SQUARE_HEIGHT,
            MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, &map_grid_col, &map_grid_row, -1);
    if (map_view_x == map_view_target_x && map_view_y == map_view_target_y)
        minimap_control = Add_Grid_Control(MINIMAP_LEFT, MINIMAP_TOP, 1, 1, MINIMAP_WIDTH, MINIMAP_HEIGHT,
            &minimap_grid_col, &minimap_grid_row, -1);
    map_cancel_control = Add_Button(263, 181, "", panel_cancel_button_picture, "C", -1);
}

/* Draws the surveyor screen to the back page: the map view scrolled toward its target, the main screen's
   frame, minimap, menu bar buttons, gold and mana, and the surveyor panel with Cancel. */
void far Draw_Surveyor_Screen(void)
{
    Reset_Window();
    Set_Draw_To_Back_Page();
    Scroll_And_Draw_Map_View(0, MAP_VIEW_TOP, MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT, &map_view_x, &map_view_y, map_plane,
        map_view_target_x, map_view_target_y, human_player);
    Draw_Picture(0, 0, main_screen_background_picture);
    Draw_Minimap(MINIMAP_LEFT, MINIMAP_TOP, MINIMAP_WIDTH, MINIMAP_HEIGHT);
    Draw_Menu_Bar_Buttons();
    Draw_Gold_And_Mana();
    Draw_Picture(242, 173, bottom_panel_backdrop_picture);
    Draw_Picture(240, 76, surveyor_panel_picture);
    Draw_Picture(240, 173, cancel_panel_picture);
    Draw_Surveyor_Panel();
    Reset_Map_Draw();
}

/* Draws the Surveyor panel for the map square under the mouse: the city resources a city there would
   have, or why a city cannot be built there, then the square's terrain and its special, site or city.
   special codes the latter for Draw_Surveyor_Square: SQUARE_CORRUPTION (32) for corruption, the
   terrain special's mineral or its SPECIAL_WILD_GAME or SPECIAL_NIGHTSHADE bit, a lair's type + 100,
   a node's index + 200, a city's index + 300 (+ 1032 if corrupted). */
void far Draw_Surveyor_Panel(void)
{
    int y;
    int site_problem;
    int max_population;
    int production_bonus;
    int gold_bonus;
    int unit_cost_reduction, terrain_special_gold, terrain_special_power, nightshade;
    int mithril_ore, adamantium_ore, sailable_nearby, unexplored;
    register int x;
    register int special;

    /* x, y: the mouse's screen position, then the map square under it */
    x = Get_Pointer_X();
    y = Get_Pointer_Y();
    Set_Font_Style_Shadow_Down(4, 0, 0, 0);
    Set_Text_Shadow_Color(0x94);
    Draw_String_Centered(280, 80, "Surveyor");
    if (x < MAP_VIEW_WIDTH * MAP_SQUARE_WIDTH && y > MAP_VIEW_TOP) {
        x = (x / MAP_SQUARE_WIDTH + map_view_x) % MAP_WIDTH;
        /* BUG: over the bottom two pixel lines of each map square, the Surveyor describes the square
           below it. y / 18 + map_view_y - 1 takes the map view's rows to start at screen line 18, not
           at 20, where Add_Surveyor_Controls and Draw_Surveyor_Screen put them. */
        y = y / MAP_SQUARE_HEIGHT + map_view_y - 1;
        max_population = 0;
        production_bonus = 0;
        gold_bonus = 0;
        if (square_explored[map_plane][y][x] != 0) {
            Set_Surveyor_Title_Font();
            site_problem = City_Site_Problem(x, y, map_plane);
            if (site_problem == SITE_PROBLEM_CITY_NEAR) {    /* too near a city: fine if it is that city's own square */
                special = Surveyor_City_At(x, y, map_plane);
                if (special > 0)
                    site_problem = SITE_PROBLEM_NONE;
            }
            switch (site_problem) {
            case SITE_PROBLEM_NONE:
                Survey_City_Site(x, y, map_plane, &max_population, &production_bonus, &gold_bonus,
                    &unit_cost_reduction, &terrain_special_gold, &terrain_special_power, &nightshade,
                    &mithril_ore, &adamantium_ore, &sailable_nearby, &unexplored);
                Set_Surveyor_Title_Font();
                Draw_String_Centered(280, 143, "City Resources");
                Set_Surveyor_Detail_Font();
                Draw_String(245, 151, "Maximum Pop");
                Draw_Number_Right(306, 151, max_population);
                Draw_String(245, 158, "Prod Bonus");
                itoa(production_bonus, text_buf, 10);
                strcpy(text_part_buf, "+");
                strcat(text_part_buf, text_buf);
                strcat(text_part_buf, "%");
                Draw_String_Right(312, 158, text_part_buf);
                Draw_String(245, 165, "Gold Bonus");
                itoa(gold_bonus, text_buf, 10);
                strcpy(text_part_buf, "+");
                strcat(text_part_buf, text_buf);
                strcat(text_part_buf, "%");
                Draw_String_Right(312, 165, text_part_buf);
                break;
            case SITE_PROBLEM_WATER:
                strcpy(text_buf, "on water.");
                break;
            case SITE_PROBLEM_LAIR:
                strcpy(text_buf, "on lairs.");
                break;
            case SITE_PROBLEM_TOWER:
                strcpy(text_buf, "on towers.");
                break;
            case SITE_PROBLEM_NODE:
                strcpy(text_buf, "on magic nodes.");
                break;
            case SITE_PROBLEM_CITY_NEAR:
                strcpy(text_buf, "less than 3 squares from any other city.");
                break;
            }
            if (site_problem > SITE_PROBLEM_NONE) {
                strcpy(text_part_buf, "Cities cannot be built ");
                strcat(text_part_buf, text_buf);
                Draw_Wrapped_Text(246, 143, 67, text_part_buf, ALIGN_LEFT);
            }
        }
        if (square_explored[map_plane][y][x] != 0) {
            /* the first of: city, corruption, mineral, wild game, nightshade, lair, node */
            special = Surveyor_City_At(x, y, map_plane);
            if (special == 0)
                special = square_flags[map_plane][y][x] & SQUARE_CORRUPTION;
            else if (square_flags[map_plane][y][x] & SQUARE_CORRUPTION)
                special = special + (square_flags[map_plane][y][x] & SQUARE_CORRUPTION) +
                    SURVEY_CORRUPTED;
            if (special == 0)
                special = square_terrain_specials[map_plane][y][x] & SPECIAL_MINERAL_MASK;     /* its mineral */
            if (special == 0)
                special = square_terrain_specials[map_plane][y][x] & SPECIAL_WILD_GAME;
            if (special == 0)
                special = square_terrain_specials[map_plane][y][x] & SPECIAL_NIGHTSHADE;
            if (special == 0)
                special = Surveyor_Lair_At(x, y, map_plane);
            if (special == 0)
                special = Surveyor_Node_At(x, y, map_plane);
            if (Square_Is_Forest(x, y, map_plane) == 1)
                Draw_Surveyor_Square(SURVEY_FOREST, special);
            else if (Square_Is_Volcano(x, y, map_plane) == 1)
                Draw_Surveyor_Square(SURVEY_VOLCANO, special);
            else if (Square_Is_Mountain(x, y, map_plane) == 1)
                Draw_Surveyor_Square(SURVEY_MOUNTAIN, special);
            else if (Square_Is_Hills(x, y, map_plane) == 1)
                Draw_Surveyor_Square(SURVEY_HILLS, special);
            else if (Square_Is_Desert(x, y, map_plane) == 1)
                Draw_Surveyor_Square(SURVEY_DESERT, special);
            else if (Square_Is_Swamp(x, y, map_plane) == 1)
                Draw_Surveyor_Square(SURVEY_SWAMP, special);
            else if (Square_Is_Grasslands(x, y, map_plane) == 1)
                Draw_Surveyor_Square(SURVEY_GRASSLANDS, special);
            else if (Square_Is_Tundra(x, y, map_plane) == 1)
                Draw_Surveyor_Square(SURVEY_TUNDRA, special);
            else if (Square_Is_River(x, y, map_plane) == 1) {
                if (Square_Next_To_Ocean_Or_Shore(x, y, map_plane) == 1)
                    Draw_Surveyor_Square(SURVEY_RIVER_MOUTH, special);
                else
                    Draw_Surveyor_Square(SURVEY_RIVER, special);
            } else if (Square_Is_Sailable(x, y, map_plane) == 1) {
                if (Square_Is_Ocean(x, y, map_plane) == 1)
                    Draw_Surveyor_Square(SURVEY_OCEAN, special);
                else
                    Draw_Surveyor_Square(SURVEY_SHORE, special);
            } else if (special == SURVEY_NODE + 1)
                Draw_Surveyor_Square(SURVEY_FOREST, special);
        }
    }
}

/* Draws the surveyor panel's terrain name and its food/gold/production bonuses, then Corruption, the
   city (special >= 300), the terrain special, lair or node (terrain and special as Draw_Surveyor_Panel codes them). */
void far Draw_Surveyor_Square(int terrain, int special)
{
    /* BUG: the Surveyor misstates what some squares give a city. A River Mouth gives 2 food, not 1/2; a
       Sorcery node, shown as Grasslands, 2 and not 1 1/2; a Nature node, shown as Forest, 2 1/2 and not
       1/2; a Chaos node, shown as a Volcano, 5% production, of which it says nothing; a shore square
       that a river runs into (tiles 0xC5-0xE8), shown as Shore, 2 food and not 1/2; and a River with
       ocean or shore only diagonally beside it gives a city there +30% gold, not +20%. The texts go by
       the terrain's name, not by Square_Food_In_Quarters, Square_Production_Bonus and Square_Gold_Bonus,
       which counts the diagonal squares that Square_Next_To_Ocean_Or_Shore leaves out. */
    Set_Surveyor_Title_Font();
    strcpy(text_buf, "");
    strcpy(text_part_buf, "");
    switch (terrain) {
    case SURVEY_RIVER:
        Draw_String_Centered(280, 91, "River");
        strcpy(text_buf, "2 food");
        strcpy(text_part_buf, "+20% gold");
        break;
    case SURVEY_RIVER_MOUTH:
        Draw_String_Centered(280, 91, "River Mouth");
        strcpy(text_buf, "1/2 food");
        strcpy(text_part_buf, "+30% gold");
        break;
    case SURVEY_GRASSLANDS:
        Draw_String_Centered(280, 91, "Grasslands");
        strcpy(text_buf, "1   1/2 food");
        break;
    case SURVEY_FOREST:
        Draw_String_Centered(280, 91, "Forest");
        strcpy(text_buf, "1/2 food");
        strcpy(text_part_buf, "+3% production");
        break;
    case SURVEY_MOUNTAIN:
        Draw_String_Centered(280, 91, "Mountain");
        strcpy(text_buf, "+5% production");
        break;
    case SURVEY_DESERT:
        Draw_String_Centered(280, 91, "Desert");
        strcpy(text_buf, "+3% production");
        break;
    case SURVEY_SWAMP:
        Draw_String_Centered(280, 91, "Swamp");
        strcpy(text_buf, "1/2 food");
        break;
    case SURVEY_TUNDRA:
        Draw_String_Centered(280, 91, "Tundra");
        strcpy(text_buf, "");
        break;
    case SURVEY_HILLS:
        Draw_String_Centered(280, 91, "Hills");
        strcpy(text_buf, "1/2 food");
        strcpy(text_part_buf, "+3% production");
        break;
    case SURVEY_PLAINS:
        Draw_String_Centered(280, 91, "Plains");
        strcpy(text_buf, "1 food");
        break;
    case SURVEY_OCEAN:
        Draw_String_Centered(280, 91, "Ocean");
        strcpy(text_buf, "");
        strcpy(text_part_buf, "");
        break;
    case SURVEY_SHORE:
        Draw_String_Centered(280, 91, "Shore");
        strcpy(text_buf, "1/2 food");
        strcpy(text_part_buf, "+10% gold");
        break;
    case SURVEY_VOLCANO:
        Draw_String_Centered(280, 91, "Volcano");
        strcpy(text_buf, "");
        break;
    }
    Set_Surveyor_Detail_Font();
    /* corrupted land yields nothing: say so instead of its bonuses */
    if (special == SQUARE_CORRUPTION || special > SURVEY_CORRUPTED) {
        strcpy(text_buf, "Corruption");
        strcpy(text_part_buf, "");
        if (special > SURVEY_CORRUPTED)     /* a city on corrupted land: city code + 32 + 1000 */
            special = special - (SURVEY_CORRUPTED + SQUARE_CORRUPTION);
    }
    Draw_String_Centered(280, 98, text_buf);
    Draw_String_Centered(280, 105, text_part_buf);
    Set_Surveyor_Title_Font();
    /* a city: its size and name */
    if (special >= SURVEY_CITY) {
        special -= SURVEY_CITY;
        strcpy(text_buf, city_size_names[city_list[special].size]);
        strcat(text_buf, " of");
        Draw_String_Centered(280, 114, text_buf);
        Far_String_Copy(text_buf, 0, city_list[special].name);
        Draw_String_Centered(280, 121, text_buf);
        return;
    }
    strcpy(text_buf, "");
    switch (special) {
    case SPECIAL_GOLD_ORE:
        Draw_String_Centered(280, 114, "Gold Ore");
        strcpy(text_buf, "+3 gold");
        break;
    case SPECIAL_SILVER_ORE:
        Draw_String_Centered(280, 114, "Silver Ore");
        strcpy(text_buf, "+2 gold");
        break;
    case SPECIAL_GEMS:
        Draw_String_Centered(280, 114, "Gems");
        strcpy(text_buf, "+5 gold");
        break;
    case SPECIAL_MITHRIL_ORE:
        Draw_String_Centered(280, 114, "Mithril Ore");
        strcpy(text_buf, "+1 power");
        break;
    case SPECIAL_ADAMANTIUM_ORE:
        Draw_String_Centered(280, 114, "Adamantium Ore");
        strcpy(text_buf, "+2 power");
        break;
    case SPECIAL_QUORK_CRYSTALS:
        Draw_String_Centered(280, 114, "Quork Crystals");
        strcpy(text_buf, "+3 power");
        break;
    case SPECIAL_CRYSX_CRYSTALS:
        Draw_String_Centered(280, 114, "Crysx Crystals");
        strcpy(text_buf, "+5 power");
        break;
    case SPECIAL_IRON_ORE:
        Draw_String_Centered(280, 114, "Iron Ore");
        strcpy(text_buf, "Reduces normal unit cost by 5%");
        break;
    case SPECIAL_COAL:
        Draw_String_Centered(280, 114, "Coal");
        strcpy(text_buf, "Reduces normal unit cost by 10%");
        break;
    case SPECIAL_WILD_GAME:
        Draw_String_Centered(280, 114, "Wild Game");
        strcpy(text_buf, "+2 food");
        break;
    case SPECIAL_NIGHTSHADE:
        Draw_String_Centered(280, 114, "Nightshade");
        strcpy(text_buf, "Protects city from spells");
        break;
    case SURVEY_LAIR + LAIR_TOWER:
    case SURVEY_LAIR + LAIR_MYSTERIOUS_CAVE:
    case SURVEY_LAIR + LAIR_DUNGEON:
    case SURVEY_LAIR + LAIR_ANCIENT_TEMPLE:
    case SURVEY_LAIR + LAIR_ABANDONED_KEEP:
    case SURVEY_LAIR + LAIR_MONSTER_LAIR:
    case SURVEY_LAIR + LAIR_RUINS:
    case SURVEY_LAIR + LAIR_FALLEN_TEMPLE:
        Draw_String_Centered(280, 114, surveyor_site_name);
        Set_Surveyor_Detail_Font();
        Draw_String_Centered(280, 121, surveyor_guard1_text);
        Draw_String_Centered(280, 128, surveyor_guard2_name);
        Set_Surveyor_Title_Font();
        break;
    }
    if (special >= SURVEY_NODE) {
        Draw_String_Centered(280, 114, surveyor_site_name);
        Set_Surveyor_Detail_Font();
        Draw_String_Centered(280, 121, surveyor_guard1_text);
        Draw_String_Centered(280, 128, surveyor_guard2_name);
    }
    Set_Surveyor_Detail_Font();
    Draw_Wrapped_Text(247, 121, 66, text_buf, ALIGN_CENTER);
}

/* Finds the standing tower or lair (not a node) at x, y on plane, puts its name and its scouted
   guards' names (or "Unexplored") in the surveyor's texts, and returns its type + 100, or 0. */
int far Surveyor_Lair_At(int x, int y, int plane)
{
    register int i;
    register int special;

    special = 0;
    for (i = 0; i < NUM_LAIR_SITES && special == 0; i++) {
        if (lair_sites[i].plane == plane && lair_sites[i].active == 1 &&
            (lair_sites[i].type == LAIR_TOWER || lair_sites[i].type > LAIR_SORCERY_NODE) &&
            lair_sites[i].x == x && lair_sites[i].y == y) {
            switch (lair_sites[i].type) {
            case LAIR_TOWER:
                strcpy(surveyor_site_name, "Tower");
                break;
            case LAIR_MYSTERIOUS_CAVE:
                strcpy(surveyor_site_name, "Cave");
                break;
            case LAIR_DUNGEON:
                strcpy(surveyor_site_name, "Dungeon");
                break;
            case LAIR_ANCIENT_TEMPLE:
                strcpy(surveyor_site_name, "Temple");
                break;
            case LAIR_ABANDONED_KEEP:
                strcpy(surveyor_site_name, "Keep");
                break;
            case LAIR_MONSTER_LAIR:
                strcpy(surveyor_site_name, "Lair");
                break;
            case LAIR_RUINS:
                strcpy(surveyor_site_name, "Ruins");
                break;
            case LAIR_FALLEN_TEMPLE:
                strcpy(surveyor_site_name, "Temple");
                break;
            }
            strcpy(surveyor_guard2_name, "");
            if (Far_Test_Bit(LAIR_BIT_GUARD1_SCOUTED, &lair_sites[i].flags)) {
                strcpy(surveyor_guard1_text, unit_types[lair_sites[i].guard1_unit_type].name);
                if (Far_Test_Bit(LAIR_BIT_GUARD2_SCOUTED, &lair_sites[i].flags) &&
                    (lair_sites[i].guard2_count & 0xF) > 0)
                    strcpy(surveyor_guard2_name, unit_types[lair_sites[i].guard2_unit_type].name);
            } else {
                strcpy(surveyor_guard1_text, "Unexplored");
            }
            special = lair_sites[i].type + SURVEY_LAIR;
        }
    }
    return special;
}

/* Finds the node at x, y on plane, puts its name and, if owned, "Warped" or its spirit, else its
   lair's scouted guards' names (or "Unexplored"), in the surveyor's texts; returns its index + 200, or 0. */
int far Surveyor_Node_At(int x, int y, int plane)
{
    int special;
    int found;
    register int j;
    register int i;

    special = 0;
    for (i = 0; i < NUM_NODES && special == 0; i++) {
        if (magic_nodes[i].plane == plane && magic_nodes[i].x == x && magic_nodes[i].y == y) {
            switch (magic_nodes[i].type) {
            case NODE_SORCERY:
                strcpy(surveyor_site_name, "Sorcery Node");
                break;
            case NODE_NATURE:
                strcpy(surveyor_site_name, "Nature Node");
                break;
            case NODE_CHAOS:
                strcpy(surveyor_site_name, "Chaos Node");
                break;
            }
            strcpy(surveyor_guard1_text, "");
            strcpy(surveyor_guard2_name, "");
            if (magic_nodes[i].owner != PLAYER_NONE) {
                if (magic_nodes[i].flags & NODE_WARPED)
                    strcpy(surveyor_guard1_text, "Warped");
                else if (magic_nodes[i].flags & NODE_GUARDIAN_SPIRIT)
                    strcpy(surveyor_guard1_text, "Guardian Spirit");
                else
                    strcpy(surveyor_guard1_text, "Magic Spirit");
            } else {
                found = 0;
                for (j = 0; j < NUM_LAIR_SITES && found == 0; j++) {
                    if (lair_sites[j].plane == plane && lair_sites[j].active == 1 &&
                        lair_sites[j].x == x && lair_sites[j].y == y) {
                        found = 1;
                        strcpy(surveyor_guard2_name, "");
                        if (Far_Test_Bit(LAIR_BIT_GUARD1_SCOUTED, &lair_sites[j].flags)) {
                            strcpy(surveyor_guard1_text, unit_types[lair_sites[j].guard1_unit_type].name);
                            if (Far_Test_Bit(LAIR_BIT_GUARD2_SCOUTED, &lair_sites[j].flags) &&
                                (lair_sites[j].guard2_count & 0xF) > 0)
                                strcpy(surveyor_guard2_name, unit_types[lair_sites[j].guard2_unit_type].name);
                        } else {
                            strcpy(surveyor_guard1_text, "Unexplored");
                        }
                    }
                }
            }
            special = i + SURVEY_NODE;
        }
    }
    return special;
}

/* Returns the city_list index + 300 of the city at x, y on plane (the surveyor's special code for a city),
   or 0 if there is none. */
int far Surveyor_City_At(int x, int y, int plane)
{
    int result = 0;
    int i;

    for (i = 0; i < city_count && result == 0; i++)
        if (city_list[i].plane == plane && city_list[i].x == x && city_list[i].y == y)
            result = i + SURVEY_CITY;
    return result;
}

/* Sets the surveyor panel's title font: font 1 in colors 8 and 0xA1 (COLOR_SET_CUSTOM) with a
   shadow down-right. Set_Font_Colors reads sixteen colors; only the first three are set here. */
void far Set_Surveyor_Title_Font(void)
{
    char colors[4];

    colors[0] = 0x08;
    colors[1] = 0xA1;
    colors[2] = 0xA1;
    Set_Font_Colors(1, colors);
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    Set_Text_Shadow_Color(0x94);
    Set_Font_Space_Width(1);
    Set_Font_Line_Spacing(1);
}

/* Sets the surveyor panel's detail font: font 1 in color set 0 with a shadow down-right. */
void far Set_Surveyor_Detail_Font(void)
{
    Set_Font_Style_Shadow_Down(1, 0, 0, 0);
    Set_Text_Shadow_Color(0x94);
    Set_Font_Space_Width(1);
    Set_Font_Line_Spacing(1);
}

/* Returns 1 if a square north, south, east or west of x, y (wrapping east-west) is ocean or shore,
   else 0: the surveyor's test for a river mouth. */
int far Square_Next_To_Ocean_Or_Shore(int x, int y, int plane)
{
    int neighbor_x;

    /* LATENT BUG: a river in the map's second row with ocean or shore north of it would not be a
       River Mouth. y - 1 > 0 never checks row 0; but Set_Terrain_By_Land_Height makes the top row
       all Tundra, and nothing in the game turns it into ocean or shore. */
    if (y - 1 > 0 && Wrapped_Square_Is_Ocean_Or_Shore(x, y - 1, plane) == 1)
        return 1;
    if (y + 1 < MAP_HEIGHT && Wrapped_Square_Is_Ocean_Or_Shore(x, y + 1, plane) == 1)
        return 1;
    neighbor_x = (x + 1) % MAP_WIDTH;
    if (Wrapped_Square_Is_Ocean_Or_Shore(neighbor_x, y, plane) == 1)
        return 1;
    neighbor_x = x - 1;
    if (neighbor_x < 0)
        neighbor_x = MAP_WIDTH - 1;
    if (Wrapped_Square_Is_Ocean_Or_Shore(neighbor_x, y, plane) == 1)
        return 1;
    return 0;
}

/*
 * Unused_City_Area_Stub is empty and called from nowhere.
 * Square_Food_In_Halves(x, y, plane) returns the square's food in halves by its terrain: 3 Grasslands, 1 Forest, Hills and shore, 4 river (and shore 0xC5-0xE8) and Sorcery or Nature node, 0 open Ocean and the rest.
 * Get_City_Area_Food(x, y, plane) returns the food of the city area around the square: half the sum of Square_Food_In_Halves over Get_City_Area_Squares's squares.
 * Get_City_Area_Squares(x, y, unused_plane, xs, ys) fills xs/ys with the city area's squares (5 by 5 without corners, wrapping east-west, rows off the map dropped) and returns their number.
 * Is_Grasslands_Square returns whether the square is Grasslands (tiles 0xA2, 0xAC, 0xAD, 0xB4, or 1).
 * Is_Desert_Square returns whether the square is Desert (tiles 0xA5, 0xAE-0xB0, 0x124-0x1C3).
 * Is_Forest_Square returns whether the square is Forest (tiles 0xA3, 0xB7, 0xB8), not counting a Nature node.
 * Explore_Starting_Area clears square_explored on both planes, then explores the squares round the human player's fortress.
 * Draw_Building_Worlds_Progress draws a bar proportional to its argument, capped at 100, after updating the display.
 * Set_Lair_Starting_Guard_Counts copies each lair's two guard counts into their high nibbles, the counts at the start.
 * Clear_Landmasses clears a plane's square_landmass and starts the landmass numbers again at 1.
 * Node_Aura_Overlaps returns whether a node's aura shares a square with an earlier node's aura, of either plane.
 * Set_Square_Landmass(plane, x, y): gives a new land square its landmass: a new one if neither it nor its 8 neighbours has one, else the first found, merging every other landmass found into it.
 * Pick_City_Name selects a random city name, retrying names already in use.
 */
#include "MOM.H"
int landmass_races[200]; /* race of each square_landmass number, for neutral cities */
int next_landmass; /* square_landmass number the next new landmass gets */
char g_M9042[10];
int map_direction_dx[5] = { 0, -1, 0, 1, 0 }; /* square x step of direction 0 south, 1 west, 2 north, 3 east */
int map_direction_dy[5] = { 1, 0, -1, 0, 0 }; /* square y step of the same directions */
int opposite_direction[4] = { 2, 3, 0, 1 }; /* the direction opposite each direction */
int scatter_direction_dx[5] = { 0, -1, 0, 1, 0 }; /* square x step of direction 0 south, 1 west, 2 north, 3 east */
int scatter_direction_dy[5] = { 1, 0, -1, 0, 0 }; /* square y step of the same directions */
struct Mouse_Region building_worlds_mouse_region = { 6, 0, 0, 0, 319, 199 };

/* Makes the computer wizards and their spells, then builds Arcanus and Myrror for a new game behind
   the "Building The Worlds..." progress bar: land, terrain, nodes, towers, lairs, fortresses,
   cities, rivers and movement, and explores the human player's starting area. */
void far Build_The_Worlds(void)
{
    int pass, tries;
    magic_exe_building_data = (struct Building_Type far *)Segment_To_Far_Pointer(Load_LBX_Records("BUILDDAT", 0, 0, 36, 52));
    Set_Mouse_Regions(1, &building_worlds_mouse_region);
    Copy_Shown_Page_To_Back_Page();
    Set_Draw_To_Back_Page();
    Draw_Picture(75, 67, building_worlds_picture);
    Set_Font(3, 3);
    Draw_String(88, 76, "Building The Worlds...");
    Clear_Controls();
    Disable_Redraw_Routine();
    Draw_Controls_And_Flip();
    Copy_Shown_Page_To_Back_Page();
    Init_Wizards_And_Spells();
    Draw_Building_Worlds_Progress(5);
    Clear_Landmasses(0);
    Draw_Building_Worlds_Progress(10);
    Clear_Landmasses(1);
    Draw_Building_Worlds_Progress(15);
    Raise_Land(0);
    Draw_Building_Worlds_Progress(20);
    Raise_Land(1);
    Draw_Building_Worlds_Progress(25);
    Set_Terrain_By_Land_Height(0);
    Draw_Building_Worlds_Progress(30);
    Set_Terrain_By_Land_Height(1);
    Draw_Building_Worlds_Progress(35);
    Add_Tundra_Desert_And_Swamp(0);
    Draw_Building_Worlds_Progress(40);
    Add_Tundra_Desert_And_Swamp(1);
    Draw_Building_Worlds_Progress(45);
    Place_Nodes();
    Draw_Building_Worlds_Progress(50);
    Balance_Node_Realms(0);
    Balance_Node_Realms(1);
    Draw_Building_Worlds_Progress(55);
    Place_Towers();
    Draw_Building_Worlds_Progress(60);
    Add_Land_Around_Island_Sites(0);
    Add_Land_Around_Island_Sites(1);
    Generate_Lairs();
    Draw_Building_Worlds_Progress(65);
    unit_count = 0;
    Place_Fortresses_And_Capitals();
    Draw_Building_Worlds_Progress(70);
    Place_Neutral_Cities(0);
    Place_Neutral_Cities(1);
    Draw_Building_Worlds_Progress(75);
    Place_Terrain_Specials(0);
    Place_Terrain_Specials(1);
    Build_Neutral_City_Roads(0);
    Build_Neutral_City_Roads(1);
    Draw_Building_Worlds_Progress(80);
    Fit_Shore_Mountain_Tundra_Hills();
    Draw_Building_Worlds_Progress(85);
    /* up to 10 rivers on each plane, each given about 2000 tries */
    for (pass = 0; pass < 10; pass++) {
        for (tries = 0; Try_Lay_River(0) == 0 && tries < 2000; tries++)
            ;
        for (tries = 0; Try_Lay_River(1) == 0 && tries < 2000; tries++)
            ;
    }
    Set_River_And_Mouth_Tiles(0);
    Set_River_And_Mouth_Tiles(1);
    Fit_Desert_Tiles();
    Draw_Building_Worlds_Progress(85);
    Vary_Terrain_Tiles();
    Set_Square_Movement_Costs(0);
    Set_Square_Movement_Costs(1);
    Draw_Building_Worlds_Progress(90);
    Build_Plane_Block_Exits(0);
    Build_Plane_Block_Exits(1);
    Draw_Building_Worlds_Progress(95);
    Explore_Starting_Area();
    Vary_Ocean_Squares();
    Set_Lair_Starting_Guard_Counts();
}

char *lair_type_names[11] = { "tower", "chaos node", "nature node", "sorcery node", "mysterious cave", "dungeon", "ancient temple", "abandoned keep", "monster lair", "ancient ruins", "fallen temple" }; /* by Lair_Site type */
int river_tiles[16][4] = { /* 4 river tiles for each mask of river or water neighbours: 1 north, 2 east, 4 south, 8 west */
    { 0xA2, 0xA2, 0xA2, 0xA2 }, { 0xBB, 0xBB, 0xBB, 0xBB }, { 0xBC, 0xBC, 0xBC, 0xBC }, { 0xBD, 0xC1, 0xE9, 0xBD },
    { 0xB9, 0xB9, 0xB9, 0xB9 }, { 0xED, 0xEE, 0xEF, 0xED }, { 0xBF, 0xC3, 0xEB, 0xBF }, { 0xFB, 0xFC, 0xFD, 0xFE },
    { 0xBA, 0xBA, 0xBA, 0xBA }, { 0xC0, 0xC4, 0xEC, 0xC0 }, { 0xF0, 0xF1, 0xF2, 0xF0 }, { 0xF3, 0xF4, 0xF5, 0xF6 },
    { 0xBE, 0xC2, 0xEA, 0xBE }, { 0xFF, 0x100, 0x101, 0x102 }, { 0xF7, 0xF8, 0xF9, 0xFA }, { 0x1D4, 0x1D5, 0x1D6, 0x1D7 }
};

/* Copies each lair's two guard counts (low 4 bits, the guards left) into their high 4 bits, the
   counts at the start. */
void far Set_Lair_Starting_Guard_Counts(void)
{
    int i;
    for (i = 0; i < 102; i++) {
        lair_sites[i].guard1_count = lair_sites[i].guard1_count + (lair_sites[i].guard1_count << 4);
        lair_sites[i].guard2_count = lair_sites[i].guard2_count + (lair_sites[i].guard2_count << 4);
    }
}

/* Gives a node or tower standing alone in the sea (Ocean or Shore on all four sides), two times in
   three, 2-9 tries at turning a random square beside it into Grasslands, so that it stands on land. */
void far Add_Land_Around_Island_Sites(int plane)
{
    int x, y;
    int tile, i, on_tower, num_tries, dx, dy, add_land, neighbour;
    for (y = 1; y < 39; y++) {
        for (x = 1; x < 59; x++) {
            tile = square_terrain[plane][y][x];
            on_tower = 0;
            for (i = 0; i < 6; i++)
                if (tower_sites[i].y == y && tower_sites[i].x == x)
                    on_tower = 1;
            if (tile == 0xA8 || tile == 0xA9 || tile == 0xAA || on_tower == 1) {  /* a node or a tower */
                if (Square_Is_Ocean_Or_Shore(x, y - 1, plane) == 1 && Square_Is_Ocean_Or_Shore(x - 1, y, plane) == 1 &&
                    Square_Is_Ocean_Or_Shore(x + 1, y, plane) == 1 && Square_Is_Ocean_Or_Shore(x, y + 1, plane) == 1 &&
                    Roll_Die(3) > 1) {
                    num_tries = Roll_Die(8) + 1;
                    for (i = 0; i < num_tries; i++) {
                        dx = Roll_Die(3) - 2;
                        dy = Roll_Die(3) - 2;
                        if ((dx != 0 || dy != 0) && Tower_At_Square(x + dx, y + dy) == 0 &&
                            Node_At_Square(x + dx, y + dy, plane) == 0) {
                            /* the cases number the 3 by 3 squares 1-9 from the northwest, the site
                               itself 5: a side square is always land, a corner only beside land. */
                            /* BUG: the number should be dx + dy * 3 + 5; as it is, only the squares
                               east and south of the site (cases 2 and 4) and the one southwest
                               (case 3, when a square beyond it is land) are ever turned, never those
                               to the north or west, so the land always grows to one side. */
                            neighbour = dx + dy * 3 + 1;
                            add_land = 0;
                            switch (neighbour) {
                            case 1:
                                if (square_terrain[plane][y + dy + 1][x + dx] != 0 || square_terrain[plane][y + dy][x + dx + 1] != 0)
                                    add_land = 1;
                                else
                                    add_land = 0;
                                break;
                            case 2:
                                add_land = 1;
                                break;
                            case 3:
                                if (square_terrain[plane][y + dy + 1][x + dx] != 0 || square_terrain[plane][y + dy][x + dx - 1] != 0)
                                    add_land = 1;
                                else
                                    add_land = 0;
                                break;
                            case 4:
                                add_land = 1;
                                break;
                            case 5:
                                add_land = 0;
                                break;
                            case 6:
                                add_land = 1;
                                break;
                            case 7:
                                if (square_terrain[plane][y + dy - 1][x + dx] != 0 || square_terrain[plane][y + dy][x + dx + 1] != 0)
                                    add_land = 1;
                                else
                                    add_land = 0;
                                break;
                            case 8:
                                add_land = 1;
                                break;
                            case 9:
                                if (square_terrain[plane][y + dy - 1][x + dx] != 0 || square_terrain[plane][y + dy][x + dx - 1] != 0)
                                    add_land = 1;
                                else
                                    add_land = 0;
                                break;
                            }
                            if (add_land == 1) {
                                Set_Square_Landmass(plane, x + dx, y + dy);
                                square_terrain[plane][y + dy][x + dx] = 0xA2;  /* Grasslands */
                            }
                        }
                    }
                }
            }
        }
    }
}

/* Places the 6 towers on random squares, the same on both planes, mostly where either plane has land,
   at least 10 squares from each other (fewer after every 50 tries past 500) and 4 from every node;
   each tower's square becomes Grasslands on both planes. */
void far Place_Towers(void)
{
    int x, y, min_distance, tries;
    int i, tower;
    min_distance = 10;
    for (tower = 0; tower < 6; tower++) {
    retry:
        /* BUG: tries is never set to 0, so it starts at whatever the stack holds: from more than
           500 the towers may stand closer than 10 squares at once, and from a large negative
           number the distance never shrinks. */
        tries++;
        if (tries > 500) {
            tries = 450;
            min_distance--;
        }
        x = Roll_Die(54) + 2;
        y = Roll_Die(34) + 2;
        if (square_terrain[0][y][x] == 0 && square_terrain[1][y][x] == 0 && Roll_Die(40) > 1)  /* Ocean on both */
            goto retry;
        for (i = 0; i < tower; i++)
            if (Wrapped_Distance(x, y, tower_sites[i].x, tower_sites[i].y, 60) < min_distance)
                goto retry;
        for (i = 0; i < 30; i++)
            if (Wrapped_Distance(x, y, magic_nodes[i].x, magic_nodes[i].y, 60) < 4)
                goto retry;
        tower_sites[tower].x = x;
        tower_sites[tower].y = y;
        tower_sites[tower].owner = -1;
        Set_Square_Landmass(0, x, y);
        Set_Square_Landmass(1, x, y);
        square_terrain[0][y][x] = 0xA2;  /* Grasslands */
        square_terrain[1][y][x] = 0xA2;
    }
}

/* Places the wizards' fortresses on random land squares of each wizard's plane, with enough food
   round them and away from each other, nodes, towers and lairs (easing the distances after every
   1000 tries); then founds each player's capital there, of a random race for computer wizards
   (the plane's races, fewer on Hard and Impossible), and gives it its starting garrison. */
void far Place_Fortresses_And_Capitals(void)
{
    int k, unit_type;
    int wizard, num_on_plane[2], plane, x, y, tries, blocked, player, min_fortress_distance, min_site_distance, food_tries;
    /* num_on_plane is counted but never used */
    min_fortress_distance = 16;
    min_site_distance = 8;
restart:
    min_fortress_distance--;
    min_site_distance--;
    if (min_site_distance < 1)
        min_site_distance = 1;
    if (min_fortress_distance < 10)
        min_fortress_distance = 10;
    tries = 0;
    num_on_plane[0] = 0;
    num_on_plane[1] = 0;
    food_tries = 0;
again:
    /* all six fortresses, the last one the neutral player's; after 500 squares short of food,
       each further one starts the fortresses over */
    for (wizard = 0; wizard < 6 && tries < 1000; wizard++) {
    retry:
        tries++;
        plane = 0;
        if (wizard_records[wizard].myrran != 0)
            plane = 1;
        x = Roll_Die(54) + 2;
        y = Roll_Die(34) + 2;
        blocked = 0;
        if (square_terrain[plane][y][x] == 0)  /* Ocean */
            blocked = 1;
        for (k = 0; k < wizard; k++)
            if (wizard_fortresses[k].plane == plane &&
                Wrapped_Distance(x, y, wizard_fortresses[k].x, wizard_fortresses[k].y, 60) < min_fortress_distance)
                blocked = 1;
        for (k = 0; k < 30; k++)
            if (magic_nodes[k].plane == plane &&
                Wrapped_Distance(x, y, magic_nodes[k].x, magic_nodes[k].y, 60) < min_site_distance / 2)
                blocked = 1;
        for (k = 0; k < 6; k++)
            if (Approximate_Distance(x, y, tower_sites[k].x, tower_sites[k].y) < min_site_distance / 2)
                blocked = 1;
        for (k = 0; k < 102; k++)
            if (lair_sites[k].plane == plane &&
                Wrapped_Distance(x, y, lair_sites[k].x, lair_sites[k].y, 60) < min_site_distance / 2)
                blocked = 1;
        if (tries < 1000 && blocked == 1)
            goto retry;
        if (Get_City_Area_Food(x, y, plane) < 8 - wizard / 3) {
            food_tries++;
            if (food_tries > 500)
                goto again;
            else
                goto retry;
        }
        wizard_fortresses[wizard].x = x;
        wizard_fortresses[wizard].y = y;
        wizard_fortresses[wizard].plane = plane;
        wizard_fortresses[wizard].active = 1;
        num_on_plane[plane]++;
    }
    if (tries >= 1000)
        goto restart;
    city_count = 0;
    for (player = 0; player < num_players; player++) {
        if (player == 0) {
            city_list[city_count].race = starting_race;
        } else {
            if (wizard_records[player].myrran != 0) {
                switch (Roll_Die(5)) {
                case 1: city_list[city_count].race = 1; break;     /* Beastmen */
                case 2: city_list[city_count].race = 2; break;     /* Dark Elf */
                case 3: city_list[city_count].race = 3; break;     /* Draconian */
                case 4: city_list[city_count].race = 4; break;     /* Dwarven */
                case 5: city_list[city_count].race = 13; break;    /* Troll */
                }
            } else if (game_difficulty > 2) {
                switch (Roll_Die(5)) {
                case 1: city_list[city_count].race = 9; break;     /* Klackon */
                case 2: city_list[city_count].race = 7; break;     /* High Elf */
                case 3: city_list[city_count].race = 6; break;     /* Halfling */
                case 4: city_list[city_count].race = 8; break;     /* High Men */
                case 5: city_list[city_count].race = 11; break;    /* Nomad */
                }
            } else {
                switch (Roll_Die(9)) {
                case 1: city_list[city_count].race = 0; break;     /* Barbarian */
                case 2: city_list[city_count].race = 5; break;     /* Gnoll */
                case 3: city_list[city_count].race = 6; break;     /* Halfling */
                case 4: city_list[city_count].race = 7; break;     /* High Elf */
                case 5: city_list[city_count].race = 8; break;     /* High Men */
                case 6: city_list[city_count].race = 9; break;     /* Klackon */
                case 7: city_list[city_count].race = 10; break;    /* Lizardman */
                case 8: city_list[city_count].race = 11; break;    /* Nomad */
                case 9: city_list[city_count].race = 12; break;    /* Orc */
                }
            }
            /* BUG: a High Elf capital is meant only in Forest, but x, y and plane are the last
               fortress's square, not this player's, and the goto re-enters the fortress loop with
               wizard at 6: it places a seventh fortress past the six, then founds every capital
               anew with new rolls, so High Elf capitals still stand outside Forest. */
            if (city_list[city_count].race == 7 && Is_Forest_Square(x, y, plane) == 0)
                goto retry;
        }
        city_list[city_count].x = wizard_fortresses[player].x;
        city_list[city_count].y = wizard_fortresses[player].y;
        city_list[city_count].plane = wizard_fortresses[player].plane;
        city_list[city_count].owner = player;
        city_list[city_count].size = 1;
        city_list[city_count].population = 4;
        city_list[city_count].num_buildings = 0;
        city_list[city_count].production_accumulated = 0;
        city_list[city_count].population_tens = 0;
        if (player == 0)
            city_list[city_count].producing = 2;    /* Housing */
        else
            city_list[city_count].producing = -4;   /* the computer chooses */
        /* no city spells */
        city_list[city_count].city_spells[0] = 0;
        city_list[city_count].city_spells[23] = 0;
        city_list[city_count].city_spells[1] = 0;
        city_list[city_count].city_spells[2] = 0;
        city_list[city_count].city_spells[3] = 0;
        city_list[city_count].city_spells[4] = 0;
        city_list[city_count].city_spells[5] = 0;
        city_list[city_count].city_spells[6] = 0;
        city_list[city_count].city_spells[24] = 0;
        city_list[city_count].city_spells[7] = 0;
        city_list[city_count].city_spells[8] = 0;
        city_list[city_count].city_spells[13] = 0;
        city_list[city_count].city_spells[11] = 0;
        city_list[city_count].city_spells[12] = 0;
        city_list[city_count].city_spells[10] = 0;
        city_list[city_count].city_spells[9] = 0;
        city_list[city_count].city_spells[14] = 0;
        city_list[city_count].city_spells[15] = 0;
        city_list[city_count].city_spells[16] = 0;
        city_list[city_count].city_spells[17] = 0;
        city_list[city_count].city_spells[18] = 0;
        city_list[city_count].city_spells[19] = 0;
        city_list[city_count].city_spells[20] = 0;
        city_list[city_count].city_spells[21] = 0;
        city_list[city_count].city_spells[22] = 0;
        city_list[city_count].city_spells[25] = 0;
        city_list[city_count].farmers = 3;
        for (k = 0; k < 36; k++)
            city_list[city_count].buildings[k] = -1;
        city_list[city_count].buildings[0] = 0;
        city_list[city_count].buildings[8] = 1;     /* Smithy */
        city_list[city_count].buildings[3] = 1;     /* Barracks */
        city_list[city_count].buildings[32] = 1;    /* Builders Hall */
        Pick_City_Name(city_list[city_count].race, &city_list[city_count]);
        city_count++;
    }
    /* each capital's garrison: one unit of its race's Spearmen and one of its Swordsmen; Dwarven
       capitals, the race having no Spearmen, two of Dwarven Swordsmen */
    for (player = 0; player < num_players; player++) {
        switch (city_list[player].race) {
        case 0: unit_type = 0x27; break;
        case 1: unit_type = 0x2E; break;
        case 2: unit_type = 0x39; break;
        case 3: unit_type = 0x42; break;
        case 4: unit_type = 0x4C; break;
        case 5: unit_type = 0x53; break;
        case 6: unit_type = 0x59; break;
        case 7: unit_type = 0x5F; break;
        case 8: unit_type = 0x68; break;
        case 9: unit_type = 0x72; break;
        case 10: unit_type = 0x78; break;
        case 11: unit_type = 0x7F; break;
        case 12: unit_type = 0x89; break;
        case 13: unit_type = 0x93; break;
        }
        if (city_list[player].race != 4)
            Create_Unit(unit_type, player, city_list[player].x, city_list[player].y, city_list[player].plane, player);
    }
    for (player = 0; player < num_players; player++) {
        switch (city_list[player].race) {
        case 0: unit_type = 0x28; break;
        case 1: unit_type = 0x2F; break;
        case 2: unit_type = 0x3A; break;
        case 3: unit_type = 0x43; break;
        case 4: unit_type = 0x4C; break;
        case 5: unit_type = 0x54; break;
        case 6: unit_type = 0x5A; break;
        case 7: unit_type = 0x60; break;
        case 8: unit_type = 0x69; break;
        case 9: unit_type = 0x73; break;
        case 10: unit_type = 0x79; break;
        case 11: unit_type = 0x80; break;
        case 12: unit_type = 0x8A; break;
        case 13: unit_type = 0x94; break;
        }
        if (city_list[player].race == 4)
            Create_Unit(unit_type, player, city_list[player].x, city_list[player].y, city_list[player].plane, player);
        Create_Unit(unit_type, player, city_list[player].x, city_list[player].y, city_list[player].plane, player);
    }
}

/* Clears the plane's square_landmass, no square yet on a landmass, and numbers the next one 1. */
void far Clear_Landmasses(int plane)
{
    int x, y;
    next_landmass = 1;
    for (y = 0; y < 40; y++)
        for (x = 0; x < 60; x++)
            square_landmass[plane][y][x] = 0;
}

/* Where the plane has more than 9 (Arcanus) or 4 (Myrror) Sorcery nodes, turns random Sorcery nodes
   into Chaos and then Nature nodes, toward 6 (Arcanus) or 3 (Myrror) of each. */
void far Balance_Node_Realms(int plane)
{
    int num_chaos, num_sorcery, num_nature, i, chaos_to_add, nature_to_add, excess;
    int node;
    num_chaos = 0;
    num_sorcery = 0;
    num_nature = 0;
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].plane == plane) {
            switch (magic_nodes[i].type) {
            case 0:
                num_sorcery++;
                break;
            case 1:
                num_nature++;
                break;
            case 2:
                num_chaos++;
                break;
            }
        }
    }
    /* BUG: excess, the Sorcery nodes too many, is never counted down as nodes are turned, so a
       single one too many raises the Chaos and Nature nodes to 6 (or 3) each. */
    chaos_to_add = 0;
    nature_to_add = 0;
    if (plane == 0) {
        if (num_sorcery > 9)
            excess = num_sorcery - 9;
        else
            excess = 0;
        while (num_chaos < 6 && excess > 0) {
            num_chaos++;
            chaos_to_add++;
        }
        while (num_nature < 6 && excess > 0) {
            num_nature++;
            nature_to_add++;
        }
    } else {
        if (num_sorcery > 4)
            excess = num_sorcery - 4;
        else
            excess = 0;
        while (num_chaos < 3 && excess > 0) {
            num_chaos++;
            chaos_to_add++;
        }
        while (num_nature < 3 && excess > 0) {
            num_nature++;
            nature_to_add++;
        }
    }
    while (chaos_to_add > 0) {
        node = Roll_Die(30) - 1;
        if (magic_nodes[node].plane == plane && magic_nodes[node].type == 0) {
            magic_nodes[node].type = 2;
            square_terrain[plane][magic_nodes[node].y][magic_nodes[node].x] = 0xAA;  /* Chaos node */
            Set_Square_Landmass(plane, magic_nodes[node].x, magic_nodes[node].y);
            chaos_to_add--;
        }
    }
    while (nature_to_add > 0) {
        node = Roll_Die(30) - 1;
        if (magic_nodes[node].plane == plane && magic_nodes[node].type == 0) {
            magic_nodes[node].type = 1;
            square_terrain[plane][magic_nodes[node].y][magic_nodes[node].x] = 0xA9;  /* Nature node */
            Set_Square_Landmass(plane, magic_nodes[node].x, magic_nodes[node].y);
            nature_to_add--;
        }
    }
}

/* Turns Grasslands and Forest near the north and south edges (rows 2-7 and 32-37) into Tundra, less
   often the further from the edge, then lays 8 patches of Desert over the land and 8 of Swamp over
   Forest, each by random walks from a random square away from the edges. */
void far Add_Tundra_Desert_And_Swamp(int plane)
{
    int step;
    int x;
    int y;
    int patch;
    int walk_x;
    int walk_y;
    int arm;
    int direction;
    int num_steps;
    int unused;
    register int row;
    register int col;

    for (row = 2; row < 8; row++) {
        for (col = 0; col < 60; col++) {
            if ((square_terrain[plane][row][col] == 0xA2 || square_terrain[plane][row][col] == 0xA3)  /* Grasslands, Forest */
                && Roll_Die(8) + 2 >= row) {
                square_terrain[plane][row][col] = 0xA7;  /* Tundra */
            }
            if ((square_terrain[plane][39 - row][col] == 0xA2 || square_terrain[plane][39 - row][col] == 0xA3)
                && Roll_Die(8) + 2 >= row) {
                square_terrain[plane][39 - row][col] = 0xA7;
            }
        }
    }
    /* Desert: from the centre and the four squares beside it, a walk of 5-10 steps each */
    for (patch = 0; patch < 8; patch++) {
        x = Roll_Die(54) + 2;
        y = Roll_Die(24) + 8;
        if (square_terrain[plane][y][x] == 0xA3) {  /* Forest */
            square_terrain[plane][y][x] = 0xA5;  /* Desert */
        }
        for (arm = 0; arm < 5; arm++) {
            walk_x = scatter_direction_dx[arm] + x;
            walk_y = scatter_direction_dy[arm] + y;
            unused = -1;
            num_steps = Roll_Die(6) + 4;
            for (step = 0; step < num_steps; step++) {
                direction = Roll_Die(4) - 1;
                col = walk_x + scatter_direction_dx[direction];
                row = walk_y + scatter_direction_dy[direction];
                /* BUG: the rows wrap like the columns, though the map does not wrap north and
                   south: a walk that leaves it at the bottom goes on at the top, laying Desert
                   among the Tundra there (and the other way round). */
                if (col >= 60) col = col - 60;
                if (row >= 40) row = row - 40;
                if (col < 0) col = col + 60;
                if (row < 0) row = row + 40;
                walk_x = col;
                walk_y = row;
                if (square_terrain[plane][walk_y][walk_x] != 0) {  /* any land */
                    square_terrain[plane][walk_y][walk_x] = 0xA5;
                }
            }
        }
    }
    /* Swamp: the same, walks of 3-5 steps */
    for (patch = 0; patch < 8; patch++) {
    retry:
        x = Roll_Die(56) + 1;
        y = Roll_Die(20) + 10;
        /* never true, y being 11-30: it would keep a patch off the southern rows (35 on; the
           map ends at row 39) */
        if (y >= 35 && y <= 45) goto retry;
        if (square_terrain[plane][y][x] == 0xA3) {  /* Forest */
            square_terrain[plane][y][x] = 0xA6;  /* Swamp */
        }
        for (arm = 0; arm < 5; arm++) {
            walk_x = scatter_direction_dx[arm] + x;
            walk_y = scatter_direction_dy[arm] + y;
            unused = -1;
            num_steps = Roll_Die(3) + 2;
            for (step = 0; step < num_steps; step++) {
                direction = Roll_Die(4) - 1;
                col = walk_x + scatter_direction_dx[direction];
                row = walk_y + scatter_direction_dy[direction];
                if (col >= 60) col = col - 60;
                if (row >= 40) row = row - 40;
                if (col < 0) col = col + 60;
                if (row < 0) row = row + 40;
                walk_x = col;
                walk_y = row;
                if (square_terrain[plane][walk_y][walk_x] == 0xA3) {
                    square_terrain[plane][walk_y][walk_x] = 0xA6;
                }
            }
        }
    }
}

/* Turns the land Raise_Land raised into terrain by its height (the walks that crossed each square):
   1 Grasslands (Forest 1 time in 4), 2-3 Forest, 4-5 Hills, more Mountain. Then makes the top and
   bottom rows Tundra, with runs of 1-4 Tundra squares in the rows beside them. */
void far Set_Terrain_By_Land_Height(int plane)
{
    int row;
    int i;
    int run_length;
    register int col;

    for (row = 0; row < 40; row++) {
        for (col = 0; col < 60; col++) {
            if (square_terrain[plane][row][col] != 0) {
                if (square_terrain[plane][row][col] > 3) {
                    if (square_terrain[plane][row][col] == 4 || square_terrain[plane][row][col] == 5) {
                        square_terrain[plane][row][col] = 0xAB;  /* Hills */
                    } else {
                        square_terrain[plane][row][col] = 0xA4;  /* Mountain */
                    }
                } else if (square_terrain[plane][row][col] > 1) {
                    square_terrain[plane][row][col] = 0xA3;  /* Forest */
                } else if (Roll_Die(4) == 1) {
                    square_terrain[plane][row][col] = 0xA3;
                } else {
                    square_terrain[plane][row][col] = 0xA2;  /* Grasslands */
                }
            }
        }
    }
    for (col = 0; col < 60; col++) {
        square_terrain[plane][0][col] = 0xA7;  /* Tundra */
        square_terrain[plane][39][col] = 0xA7;
        if (Roll_Die(4) == 1) {
            run_length = Roll_Die(4);
            for (i = 0; i < run_length && col + i < 60; i++) {
                square_terrain[plane][1][col + i] = 0xA7;
            }
        }
        if (Roll_Die(4) == 1) {
            run_length = Roll_Die(4);
            for (i = 0; i < run_length && col + i < 60; i++) {
                square_terrain[plane][38][col + i] = 0xA7;
            }
        }
    }
}

/* Empties the plane to Ocean, then raises land until more squares than the Land Size allows (360,
   480 or 720) are land: from each random seed square (the first 8 in different parts of the map),
   3-5 random walks, longer for a larger Land Size, add one to the height of each square they cross
   and put it on a landmass. A walk keeps its direction ever less often and stays off the edges. */
void far Raise_Land(int plane)
{
    int land_squares;
    int max_land_squares;
    int x;
    int y;
    int next_x;
    int next_y;
    int num_steps;
    int step;
    int direction;
    int last_direction;
    int repeats;        /* how often in a row the walk has kept last_direction, plus 1 */
    int seeds_left;     /* seeds still to be put in a cell of seed_cells no seed has */
    int cell_width;
    int cell_height;
    int num_arms;
    int arm;
    int seed_x;
    int seed_y;
    int seed_cells[5][5];
    register int col;
    register int row;

    for (row = 0; row < 40; row++)
        for (col = 0; col < 60; col++)
            square_terrain[plane][row][col] = 0;
    for (row = 0; row < 5; row++)
        for (col = 0; col < 5; col++)
            seed_cells[row][col] = 0;
    seeds_left = 8;
    cell_width = 16;
    cell_height = 11;
    land_squares = 0;
    switch (land_size) {
    case 0:  /* Small */
        max_land_squares = 360;
        break;
    case 1:  /* Medium */
        max_land_squares = 480;
        break;
    case 2:  /* Large */
        max_land_squares = 720;
        break;
    }
    while (land_squares <= max_land_squares) {
        last_direction = -1;
        repeats = 1;
    retry:
        seed_x = Roll_Die(46) + 6;
        seed_y = Roll_Die(26) + 6;
        if (seeds_left > 0) {
            if (seed_cells[seed_y / cell_height][seed_x / cell_width] == 1)
                goto retry;
            seed_cells[seed_y / cell_height][seed_x / cell_width] = 1;
            seeds_left--;
        }
        num_arms = Roll_Die(3) + 2;
        for (arm = 0; arm < num_arms; arm++) {
            switch (land_size) {
            case 0:
                num_steps = Roll_Die(10) + 5;
                break;
            case 1:
                num_steps = Roll_Die(10) + 10;
                break;
            case 2:
                num_steps = Roll_Die(10) + 20;
                break;
            }
            /* each arm starts beside the seed, or on it for the fifth */
            x = seed_x + scatter_direction_dx[arm];
            y = seed_y + scatter_direction_dy[arm];
            for (step = 0; step < num_steps && land_squares <= max_land_squares; step++) {
                if (square_terrain[plane][y][x] == 0)
                    land_squares++;
                square_terrain[plane][y][x]++;
                Set_Square_Landmass(plane, x, y);
            again:
                direction = Roll_Die(4) - 1;
                if (direction == last_direction) {
                    if (Roll_Die(repeats * 2) != 1)
                        goto again;
                    repeats++;
                } else {
                    repeats = 1;
                }
                last_direction = direction;
                next_x = x + map_direction_dx[direction];
                next_y = y + map_direction_dy[direction];
                /* off columns 2-57 or rows 4-35: choose again; one test with || compiles
                   differently */
                if (next_x < 2) goto off_edge;
                if (next_y < 4) goto off_edge;
                if (next_x >= 58) goto off_edge;
                if (next_y >= 36) {
                off_edge:
                    last_direction = -1;
                    goto again;
                }
                x = next_x;
                y = next_y;
            }
        }
    }
}

/* Places the 30 nodes, 16 on Arcanus of power 5-10 and 14 on Myrror of power 10-20, each on a random
   square near its own place in a grid over the map, mostly on land, off the edges, at least 3 squares
   from the plane's earlier nodes and with an aura clear of every earlier node's, of either plane;
   each gets its aura and realm. */
void far Place_Nodes(void)
{
    int grid_x, grid_y, x, y;
    int node, other;
    for (node = 0; node < 16; node++) {
    retry_arcanus:
        grid_x = node % 5 * 12;
        grid_y = node / 5 * 10;
        x = Roll_Die(24) + grid_x - 1;
        y = Roll_Die(20) + grid_y - 1;
        if (x >= 60)
            x = x - 60;
        if (y >= 40)
            y = y - 40;
        if (x < 0)
            x = x + 60;
        if (y < 0)
            y = y + 40;
        /* off columns 3-56 or rows 2-36: one test with || compiles differently */
        if (x < 3)
            goto retry_arcanus;
        if (y < 2)
            goto retry_arcanus;
        if (x >= 57)
            goto retry_arcanus;
        if (y >= 37)
            goto retry_arcanus;
        if (square_terrain[0][y][x] == 0 && Roll_Die(40) != 1)  /* Ocean, 39 times in 40 */
            goto retry_arcanus;
        for (other = 0; other < node; other++)
            if (Wrapped_Distance(x, y, magic_nodes[other].x, magic_nodes[other].y, 60) < 3)
                goto retry_arcanus;
        magic_nodes[node].x = x;
        magic_nodes[node].y = y;
        magic_nodes[node].plane = 0;
        magic_nodes[node].flags = 0;
        magic_nodes[node].owner = -1;
        magic_nodes[node].power = Roll_Die(6) + 4;
        Place_Node_Aura(magic_nodes[node].power, magic_nodes[node].aura_x, magic_nodes[node].aura_y, x, y);
        if (Node_Aura_Overlaps(node) == 1)
            goto retry_arcanus;
        Choose_Node_Realm(magic_nodes[node].power, magic_nodes[node].aura_x, magic_nodes[node].aura_y, magic_nodes[node].plane, &magic_nodes[node].type);
    }
    for (node = 16; node < 30; node++) {
    retry_myrror:
        /* node - 20 is negative for the first four, whose places wrap round from the east */
        grid_x = (node - 20) % 5 * 12;
        grid_y = (node - 20) / 5 * 20;
        x = Roll_Die(24) + grid_x - 1;
        y = Roll_Die(40) + grid_y - 1;
        if (x >= 60)
            x = x - 60;
        if (y >= 40)
            y = y - 40;
        if (x < 0)
            x = x + 60;
        if (y < 0)
            y = y + 40;
        if (x < 3)
            goto retry_myrror;
        if (y < 2)
            goto retry_myrror;
        if (x >= 57)
            goto retry_myrror;
        if (y >= 37)
            goto retry_myrror;
        /* BUG: the land test reads Arcanus's square, not Myrror's, so Myrror's nodes are kept
           off Arcanus's oceans instead of their own and may stand in Myrror's sea. */
        if (square_terrain[0][y][x] == 0 && Roll_Die(25) != 1)
            goto retry_myrror;
        for (other = 0; other < node; other++)
            if (magic_nodes[other].plane == 1)
                if (Wrapped_Distance(x, y, magic_nodes[other].x, magic_nodes[other].y, 60) < 3)
                    goto retry_myrror;
        magic_nodes[node].x = x;
        magic_nodes[node].y = y;
        magic_nodes[node].plane = 1;
        magic_nodes[node].flags = 0;
        magic_nodes[node].owner = -1;
        magic_nodes[node].power = Roll_Die(11) + 9;
        Place_Node_Aura(magic_nodes[node].power, magic_nodes[node].aura_x, magic_nodes[node].aura_y, x, y);
        if (Node_Aura_Overlaps(node) == 1)
            goto retry_myrror;
        Choose_Node_Realm(magic_nodes[node].power, magic_nodes[node].aura_x, magic_nodes[node].aura_y, magic_nodes[node].plane, &magic_nodes[node].type);
    }
}

/* Lays out a node's num_squares aura squares in aura_x/aura_y: the node's own square (x, y), then up to 8
   distinct squares one step away and the rest up to two steps away, none on the map's edge rows or columns. */
void far Place_Node_Aura(int num_squares, signed char far *aura_x, signed char far *aura_y, int x, int y)
{
    int new_x;
    int new_y;
    int dir_x;   /* the x step and the y step come from separate random map directions */
    int dir_y;
    int taken;
    register int i;
    register int j;

    aura_x[0] = x;
    aura_y[0] = y;
    for (i = 1; i < num_squares && i < 9; i++) {
        do {
            dir_x = Roll_Die(4) - 1;
            dir_y = Roll_Die(4) - 1;
            new_x = map_direction_dx[dir_x] + x;
            new_y = map_direction_dy[dir_y] + y;
            taken = 0;
            for (j = 0; j < i; j++) {
                if (aura_x[j] == (char)new_x && aura_y[j] == (char)new_y) taken = 1;
            }
            if (new_x <= 0 || new_y <= 0 || new_x >= 59 || new_y >= 39) taken = 1;
        } while (taken == 1);
        aura_x[i] = new_x;
        aura_y[i] = new_y;
    }
    for (i = 9; i < num_squares; i++) {
        do {
            dir_x = Roll_Die(4) - 1;
            dir_y = Roll_Die(4) - 1;
            new_x = Roll_Die(2) * map_direction_dx[dir_x] + x;
            new_y = Roll_Die(2) * map_direction_dy[dir_y] + y;
            taken = 0;
            for (j = 0; j < i; j++) {
                if (aura_x[j] == (char)new_x && aura_y[j] == (char)new_y) taken = 1;
            }
            /* the casts, unlike the first loop's, give the original's byte compares */
            if (new_x <= 0 || new_y <= 0 || (char)new_x >= 59 || (char)new_y >= 39) taken = 1;
        } while (taken == 1);
        aura_x[i] = new_x;
        aura_y[i] = new_y;
    }
}

/* Returns 1 if one of node node_idx's aura squares is also an aura square of an earlier node, of
   either plane, else 0. */
int far Node_Aura_Overlaps(int node_idx)
{
    int num_squares, aura_x[20], aura_y[20];
    register int i, j, k;

    num_squares = magic_nodes[node_idx].power;
    for (i = 0; i < num_squares; i++) {
        aura_x[i] = magic_nodes[node_idx].aura_x[i];
        aura_y[i] = magic_nodes[node_idx].aura_y[i];
    }
    /* each earlier node i, its square j, this node's square k; the casts, needless for the values, keep
       the original's byte compares */
    for (i = 0; i < node_idx; i++)
        for (j = 0; j < magic_nodes[i].power; j++)
            for (k = 0; k < num_squares; k++)
                if ((signed char)aura_x[k] == magic_nodes[i].aura_x[j] &&
                    (signed char)aura_y[k] == magic_nodes[i].aura_y[j])
                    return 1;
    return 0;
}

/* Chooses a node's realm at random (Sorcery about 3 in 5, Nature and Chaos about 1 in 5 each), stores it in
   *node_type (0 Sorcery, 1 Nature, 2 Chaos) and gives the node's own square its node tile and landmass. */
void far Choose_Node_Realm(int num_squares, signed char far *aura_x, signed char far *aura_y, int plane, signed char far *node_type)
{
    int sorcery;
    int chaos;
    int nature;
    int i;

    /* the aura's Ocean, Mountain or Desert, and Grasslands or Forest squares are counted, but the
       original then overwrites the counts with plain rolls */
    sorcery = 0;
    chaos = 0;
    nature = 0;
    for (i = 0; i < num_squares; i++) {
        if (square_terrain[plane][aura_y[i]][aura_x[i]] == 0) sorcery++;
        if (square_terrain[plane][aura_y[i]][aura_x[i]] == 0xA4 || square_terrain[plane][aura_y[i]][aura_x[i]] == 0xA5) chaos++;
        if (square_terrain[plane][aura_y[i]][aura_x[i]] == 0xA2 || square_terrain[plane][aura_y[i]][aura_x[i]] == 0xA3) nature++;
    }
    sorcery = Roll_Die(25);
    chaos = Roll_Die(15);
    nature = Roll_Die(15);
    if (chaos > sorcery && chaos > nature) {
        square_terrain[plane][aura_y[0]][aura_x[0]] = 0xAA;
        *node_type = 2;
        Set_Square_Landmass(plane, aura_x[0], aura_y[0]);
    } else if (sorcery > nature) {
        square_terrain[plane][aura_y[0]][aura_x[0]] = 0xA8;
        *node_type = 0;
        Set_Square_Landmass(plane, aura_x[0], aura_y[0]);
    } else {
        square_terrain[plane][aura_y[0]][aura_x[0]] = 0xA9;
        *node_type = 1;
        Set_Square_Landmass(plane, aura_x[0], aura_y[0]);
    }
}

/* Puts land square (x, y) of the plane on a landmass: a new one if neither it nor any of its 8
   neighbours is on one, else the first found, into which every other landmass found is merged. */
void far Set_Square_Landmass(int plane, int x, int y)
{
    int landmass;
    int i;
    int j;
    int col;
    int row;
    int merged;
    int found[10];
    int num_found;

    landmass = 0;
    num_found = 0;
    if (square_landmass[plane][y][x] != 0) found[num_found++] = square_landmass[plane][y][x];
    if (square_landmass[plane][y - 1][x - 1] != 0) found[num_found++] = square_landmass[plane][y - 1][x - 1];
    if (square_landmass[plane][y - 1][x] != 0) found[num_found++] = square_landmass[plane][y - 1][x];
    if (square_landmass[plane][y - 1][x + 1] != 0) found[num_found++] = square_landmass[plane][y - 1][x + 1];
    if (square_landmass[plane][y][x - 1] != 0) found[num_found++] = square_landmass[plane][y][x - 1];
    if (square_landmass[plane][y][x + 1] != 0) found[num_found++] = square_landmass[plane][y][x + 1];
    if (square_landmass[plane][y + 1][x - 1] != 0) found[num_found++] = square_landmass[plane][y + 1][x - 1];
    if (square_landmass[plane][y + 1][x] != 0) found[num_found++] = square_landmass[plane][y + 1][x];
    if (square_landmass[plane][y + 1][x + 1] != 0) found[num_found++] = square_landmass[plane][y + 1][x + 1];
    if (num_found == 0) {
        square_landmass[plane][y][x] = next_landmass;
        next_landmass++;
        return;
    }
    landmass = found[0];
    for (i = 1; i < num_found; i++) {
        if (found[i] == landmass) continue;
        merged = found[i];
        for (j = i; j < num_found; j++)
            if (found[j] == merged) found[j] = landmass;
        for (row = 0; row < 40; row++)
            for (col = 0; col < 60; col++)
                if (square_landmass[plane][row][col] == merged) square_landmass[plane][row][col] = landmass;
    }
    square_landmass[plane][y][x] = landmass;
}

/*
 * Unused_Shore_Test returns whether the square is one of the ocean or shore tiles 0xC9-0xE8, 0x1C4-0x1D3 or
 * 0x1D9-0x258; no routine calls it. Set_Square_Movement_Costs(plane): fills the 6 square_movement_costs layers of
 * the plane from each square_terrain tile's 6-byte terrain_move_costs (TERRSTAT) record; where
 * square_flags has bit 8 sets layers 0-4 to 1 (plane 0) or 0 (plane 1) and layer 5 to -1.
 * Unused_Ocean_Or_Shore_Test returns whether the square is one of the ocean or shore tiles 2-0xA1, 0xC9-0xE8,
 * 0x1C4-0x1D3 or 0x1D9-0x258; no routine calls it. Is_Mountain_Square returns whether the square
 * is Mountain (tiles 0xA4, 0x103-0x112). Create_Unit(unit_type, owner, x, y, plane, home_city):
 * adds a unit of the type for the owner at the square (magic weapons with Alchemy); with a home
 * city, its Fighters Guild or War College raises the level (the city read is an uninitialized
 * local), and Warlord adds one; returns 0 for type 0. Is_Hills_Square returns whether the square
 * is Hills (tiles 0xAB, 0x113-0x123). Is_Swamp_Square returns whether the square is Swamp (tiles
 * 0xA6, 0xB1, 0xB2).
 */

/* Fills the 102 lair_sites records: the 6 towers on Arcanus (0-5) and their Myrror copies (6-11), the 30
   nodes (12-41), 25 lairs (42-66) and 32 weaker ones (67-98) on random land squares at least 2 from
   every earlier site; 99-101 stay empty. */
void far Generate_Lairs(void)
{
    int num_strong_lairs;
    int plane;
    int j;
    int x;
    int y;
    int i;
    int level;  /* a lair's level, which Generate_Lair ignores; the random lairs pass their budget */

    num_strong_lairs = 25;
    for (i = 0; i < 6; i++)
        Generate_Lair(i, 0, tower_sites[i].x, tower_sites[i].y, 3, 0, Roll_Die(11) * 50 + 650);
    for (i = 6; i < 12; i++) {
        Far_Copy(&lair_sites[i], &lair_sites[i - 6], sizeof(struct Lair_Site));
        lair_sites[i].plane = 1;
    }
    for (i = 0; i < 30; i++) {
        level = (magic_nodes[i].power - 1) * game_magic / 2 / 6 + 1;
        if (level > 4)
            level = 4;
        if (level < 1)
            level = 1;
        Generate_Lair(i + 12, magic_nodes[i].plane, magic_nodes[i].x, magic_nodes[i].y, level, magic_nodes[i].type + 1,
                   magic_nodes[i].power * magic_nodes[i].power * (Roll_Die(11) + 4) * (game_magic + 1) / 2);
    }
    for (i = 0; i < num_strong_lairs; i++) {
    retry_strong:
        plane = Roll_Die(2) - 1;
        x = Roll_Die(54) + 2;
        y = Roll_Die(34) + 2;
        if (Square_Is_Ocean_Or_Shore(x, y, plane) == 1)
            goto retry_strong;
        for (j = 0; j < i + 42; j++)
            if (Wrapped_Distance(x, y, lair_sites[j].x, lair_sites[j].y, 60) < 2)
                goto retry_strong;
        if (plane == 0)
            level = Roll_Die(29) * 50 + 50;
        else
            level = Roll_Die(24) * 100 + 100;
        Generate_Lair(i + 42, plane, x, y, level, 4, level);
    }
    for (i = 0; i < 32; i++) {
    retry_weak:
        plane = Roll_Die(2) - 1;
        x = Roll_Die(54) + 2;
        y = Roll_Die(34) + 2;
        if (Square_Is_Ocean_Or_Shore(x, y, plane) == 1)
            goto retry_weak;
        for (j = 0; j < num_strong_lairs + i + 42; j++)
            if (Wrapped_Distance(x, y, lair_sites[j].x, lair_sites[j].y, 60) < 2)
                goto retry_weak;
        if (plane == 0)
            level = Roll_Die(10) * 10;
        else
            level = Roll_Die(20) * 10;
        Generate_Lair(i + num_strong_lairs + 42, plane, x, y, level, 4, level);
    }
    for (i = num_strong_lairs + 74; i < num_strong_lairs + 77; i++)
        lair_sites[i].active = 0;
}

/* Sets up lair_sites record lair_idx at the square: kind 0 tower, 1-3 Sorcery, Nature or Chaos node, 4 a
   random other lair; picks up to two monster guards worth the budget, then treasure worth about as much. */
void far Generate_Lair(int lair_idx, int plane, int x, int y, int unused_level, int kind, int budget)
{
    int i;
    int guard_realm;  /* the guards' realm, as a Unit_Type race: 16 Nature, 17 Sorcery, 18 Chaos, 19 Life, 20 Death */
    int roll;
    int best_type;
    int best_cost;
    int max_cost;
    int tries;
    int treasure;

    budget = (long)budget * (game_difficulty + 1) / 4;
    lair_sites[lair_idx].x = x;
    lair_sites[lair_idx].y = y;
    lair_sites[lair_idx].plane = plane;
    lair_sites[lair_idx].active = 1;
    switch (kind) {
    case 0:
        lair_sites[lair_idx].type = 0;
        break;
    case 3:
        lair_sites[lair_idx].type = 1;
        break;
    case 2:
        lair_sites[lair_idx].type = 2;
        break;
    case 1:
        lair_sites[lair_idx].type = 3;
        break;
    case 4:
        lair_sites[lair_idx].type = Roll_Die(7) + 3;
        break;
    }
    lair_sites[lair_idx].gold = 0;
    lair_sites[lair_idx].mana = 0;
    lair_sites[lair_idx].spell_or_special = 0;
    lair_sites[lair_idx].num_items = 0;
    lair_sites[lair_idx].flags = 0;
    lair_sites[lair_idx].guard1_unit_type = 0;
    lair_sites[lair_idx].guard2_unit_type = 0;
    lair_sites[lair_idx].guard1_count = 0;
    lair_sites[lair_idx].guard2_count = 0;
    if (kind == 1) {
        guard_realm = 0x11;
    } else if (kind == 3) {
        guard_realm = 0x12;
    } else if (kind == 2) {
        guard_realm = 0x10;
    } else if (kind == 0) {
        /* the gotos, not shared case labels, give the original's code: its repeated cases jump to
           the first */
        switch (Roll_Die(6) - 1) {
        case 0:
        death_tower:
            guard_realm = 0x14;
            break;
        case 1:
            goto death_tower;
        case 2:
            guard_realm = 0x12;
            break;
        case 3:
            guard_realm = 0x13;
            break;
        case 4:
            guard_realm = 0x10;
            break;
        case 5:
            guard_realm = 0x11;
            break;
        }
    } else if (lair_sites[lair_idx].type == 6 || lair_sites[lair_idx].type == 9 || lair_sites[lair_idx].type == 10) {
        switch (Roll_Die(4) - 1) {
        case 0:
        death_temple:
            guard_realm = 0x14;
            break;
        case 1:
            goto death_temple;
        case 2:
            goto death_temple;
        case 3:
            guard_realm = 0x13;
            break;
        }
    } else {
        /* BUG: the cases have no breaks, so each falls through to the last: every cave, dungeon,
           keep and monster lair gets Nature guards, never the Death or Chaos ones its rolls give. */
        switch (Roll_Die(5) - 1) {
        case 0:
            guard_realm = 0x14;
        case 1:
            guard_realm = 0x14;
        case 2:
            guard_realm = 0x12;
        case 3:
            guard_realm = 0x12;
        case 4:
            guard_realm = 0x10;
        }
    }
    /* the first guard: the dearest monster of the realm costing less than a random share of the budget */
    tries = 0;
    do {
        max_cost = budget / Roll_Die(4);
        best_cost = 0;
        best_type = -1;
        for (i = 150; i < 198; i++) {
            if (magic_exe_unit_types[i].race == guard_realm && magic_exe_unit_types[i].transport_capacity == 0
                && magic_exe_unit_types[i].cost > best_cost && magic_exe_unit_types[i].cost < max_cost) {
                best_cost = magic_exe_unit_types[i].cost;
                best_type = i;
            }
        }
        tries++;
    } while (best_type == -1 && tries < 200);
    if (tries < 200) {
        lair_sites[lair_idx].guard1_unit_type = best_type;
        lair_sites[lair_idx].guard1_count = budget / magic_exe_unit_types[lair_sites[lair_idx].guard1_unit_type].cost;
        if (lair_sites[lair_idx].guard1_count > 1 && Roll_Die(2) == 1)
            lair_sites[lair_idx].guard1_count = lair_sites[lair_idx].guard1_count - 1;
        if (lair_sites[lair_idx].guard1_count > 8)
            lair_sites[lair_idx].guard1_count = 8;
        budget -= magic_exe_unit_types[lair_sites[lair_idx].guard1_unit_type].cost * lair_sites[lair_idx].guard1_count;
    }
    /* the second guard, another monster of the realm, from what is left; at most 9 guards in all */
    tries = 0;
    if (lair_sites[lair_idx].guard1_count != 9 && lair_sites[lair_idx].guard1_count != 0) {
        do {
            max_cost = budget / Roll_Die(10 - lair_sites[lair_idx].guard1_count);
            best_cost = 0;
            best_type = -1;
            for (i = 150; i < 198; i++) {
                if (magic_exe_unit_types[i].race == guard_realm && magic_exe_unit_types[i].transport_capacity == 0
                    && magic_exe_unit_types[i].cost > best_cost && magic_exe_unit_types[i].cost < max_cost
                    && lair_sites[lair_idx].guard1_unit_type != i) {
                    best_cost = magic_exe_unit_types[i].cost;
                    best_type = i;
                }
            }
            tries++;
        } while (best_type == -1 && tries < 200);
        if (tries < 200) {
            lair_sites[lair_idx].guard2_unit_type = best_type;
            lair_sites[lair_idx].guard2_count = budget / magic_exe_unit_types[lair_sites[lair_idx].guard2_unit_type].cost;
            if (lair_sites[lair_idx].guard1_count + lair_sites[lair_idx].guard2_count > 9)
                lair_sites[lair_idx].guard2_count = 9 - lair_sites[lair_idx].guard1_count;
        }
    }
    if (lair_sites[lair_idx].guard1_unit_type == 0)
        lair_sites[lair_idx].guard1_count = 0;
    if (lair_sites[lair_idx].guard2_unit_type == 0)
        lair_sites[lair_idx].guard2_count = 0;
    /* the treasure's worth: the first guards' cost and half the second's, scaled by difficulty and a
       random percent (more on Myrror) */
    treasure = magic_exe_unit_types[lair_sites[lair_idx].guard1_unit_type].cost * lair_sites[lair_idx].guard1_count
         + magic_exe_unit_types[lair_sites[lair_idx].guard2_unit_type].cost * lair_sites[lair_idx].guard2_count / 2;
    if (game_difficulty != 4)
        treasure = ((long)treasure << 2) / (game_difficulty + 1);
    if (plane == 0)
        treasure = (long)treasure * (Roll_Die(76) + 49) / 100;
    else
        treasure = (long)treasure * (Roll_Die(100) + 75) / 100;
    if (treasure < 50)
        treasure = 50;
    if (kind == 0) {
        roll = Roll_Die(4);
        treasure -= roll * roll * 50 - 100;
        lair_sites[lair_idx].spell_or_special = roll;
    }
    while (treasure >= 50) {
        switch (Roll_Die(15) - 1) {
        case 0:
        case 1:
            roll = Roll_Die(20) * 10;
            if (roll > treasure)
                roll = treasure;
            roll = roll / 10 * 10;
            treasure -= 200;
            lair_sites[lair_idx].gold += roll;
            break;
        case 2:
        case 3:
            roll = Roll_Die(20) * 10;
            if (roll > treasure)
                roll = treasure;
            roll = roll / 10 * 10;
            treasure -= 200;
            lair_sites[lair_idx].mana += roll;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (lair_sites[lair_idx].num_items < 3 && treasure >= 300) {
                roll = Roll_Die(27) * 100 + 300;
                if (roll > treasure)
                    roll = treasure;
                roll = roll / 10 * 10;
                treasure -= roll;
                (&lair_sites[lair_idx].item_value_1)[lair_sites[lair_idx].num_items] = roll;
                lair_sites[lair_idx].num_items = lair_sites[lair_idx].num_items + 1;
            }
            break;
        case 9:
            if (treasure >= 400 && lair_sites[lair_idx].flags == 0) {
                lair_sites[lair_idx].flags = LAIR_PRISONER;
                treasure -= 1000;
            }
            break;
        case 10:
        case 11:
        case 12:
            roll = Roll_Die(4);
            if (roll * roll * 50 <= treasure && lair_sites[lair_idx].spell_or_special < 4) {
                treasure -= roll * roll * 50;
                lair_sites[lair_idx].spell_or_special = lair_sites[lair_idx].spell_or_special + roll;
                if (lair_sites[lair_idx].spell_or_special > 4)
                    lair_sites[lair_idx].spell_or_special = 4;
            }
            break;
        case 13:
        case 14:
            /* 6 two spell books or retorts, 5 one */
            roll = Roll_Die(4);
            if (roll == 1 && treasure >= 3000) {
                lair_sites[lair_idx].spell_or_special = 6;
                treasure -= 3000;
            } else if (treasure >= 2000) {
                lair_sites[lair_idx].spell_or_special = 6;
                treasure -= 3000;
            } else if (treasure >= 1000) {
                lair_sites[lair_idx].spell_or_special = 5;
                treasure -= 3000;
            }
            break;
        }
    }
    /* spell books or retorts are the whole treasure */
    if (lair_sites[lair_idx].spell_or_special > 4) {
        lair_sites[lair_idx].gold = 0;
        lair_sites[lair_idx].mana = 0;
        lair_sites[lair_idx].num_items = 0;
        lair_sites[lair_idx].flags = 0;
    }
}

/* Returns a random unit type of the race with melee and an upkeep of at most max_upkeep, the limit
   dropping every 10 tries after 50; 0 if 500 tries find none. Nothing calls it. */
int far Random_Unit_Type_Of_Race(int race, int max_upkeep)
{
    int unit_type;
    register int i, upkeep_limit;
    upkeep_limit = max_upkeep;
    for (i = 0; i < 500; i++) {
        unit_type = Roll_Die(197);
        if (magic_exe_unit_types[unit_type].race == race &&
            magic_exe_unit_types[unit_type].upkeep <= upkeep_limit &&
            magic_exe_unit_types[unit_type].melee != 0)
            return unit_type;
        /* LATENT BUG: the limit drops, not rises, as tries fail, so the longer the search the
           fewer unit types it accepts. */
        if (i > 50 && i % 10 == 0 && upkeep_limit > 0)
            upkeep_limit--;
    }
    return 0;
}

/* On both planes puts each 0x134 Desert square on a neighbouring landmass, then gives each plain Desert
   square (0xA5, 0xAE-0xB0, 0x134) the TERRTYPE edge tile for its non-Desert neighbours (0xA5 with none). */
void far Fit_Desert_Tiles(void)
{
    int plane;
    int mask;  /* one bit per non-Desert neighbour, clockwise from the northwest */
    int dx;
    int dy;
    int *terrain_types;  /* the TERRTYPE records; this uses the first, the Shore, Desert and Tundra one */
    register int col, row;

    terrain_types = (int *)Near_Allocate_First(0xA00);
    Load_LBX_Records_To_Buffer("TERRTYPE", 0, (char *)terrain_types, 0, 5, 0x200);
    for (plane = 0; plane < 2; plane++) {
        for (row = 0; row < 40; row++) {
            for (col = 0; col < 60; col++) {
                if (square_terrain[plane][row][col] == 0x134) {
                    for (dy = -1; dy < 2; dy++) {
                        for (dx = -1; dx < 2; dx++) {
                            if (square_landmass[plane][row + dy][dx + col] != 0) {
                                square_landmass[plane][row][col] = square_landmass[plane][row + dy][dx + col];
                            }
                        }
                    }
                }
            }
        }
    }
    for (plane = 0; plane < 2; plane++) {
        for (row = 0; row < 40; row++) {
            for (col = 0; col < 60; col++) {
                if (square_terrain[plane][row][col] == 0xA5 || square_terrain[plane][row][col] == 0xAE
                    || square_terrain[plane][row][col] == 0xAF || square_terrain[plane][row][col] == 0xB0
                    || square_terrain[plane][row][col] == 0x134) {
                    mask = 0;
                    if (Is_Desert_Square(col - 1, row - 1, plane) == 0 && col - 1 >= 0 && row - 1 >= 0) mask++;
                    if (Is_Desert_Square(col, row - 1, plane) == 0 && row - 1 >= 0) mask += 2;
                    if (Is_Desert_Square(col + 1, row - 1, plane) == 0 && col + 1 < 60 && row - 1 >= 0) mask += 4;
                    if (Is_Desert_Square(col + 1, row, plane) == 0 && col + 1 < 60) mask += 8;
                    if (Is_Desert_Square(col + 1, row + 1, plane) == 0 && col + 1 < 60 && row + 1 < 40) mask += 16;
                    if (Is_Desert_Square(col, row + 1, plane) == 0 && row + 1 < 40) mask += 32;
                    if (Is_Desert_Square(col - 1, row + 1, plane) == 0 && col - 1 >= 0 && row + 1 < 40) mask += 64;
                    if (Is_Desert_Square(col - 1, row, plane) == 0 && col - 1 >= 0) mask += 128;
                    if (mask > 0) {
                        square_terrain[plane][row][col] = terrain_types[mask] + 0x122;
                    } else {
                        square_terrain[plane][row][col] = 0xA5;
                    }
                }
            }
        }
    }
}

/*
 * Vary_Ocean_Squares randomly replaces map values 0 and 0x2FA with 0x259 and 0x553 across both planes.
 */

/* On both planes gives Ocean squares their Shore tiles, then Mountain, Tundra and Hills squares their
   edge tiles, each by a mask of its eight neighbours and the TERRTYPE records. */
void far Fit_Shore_Mountain_Tundra_Hills(void)
{
    int col;
    int plane;
    int mask;        /* one bit per neighbour, clockwise from the northwest */
    int wrapped_col;
    int (*terrain_types)[256];  /* the TERRTYPE records: 0 Shore, Desert and Tundra, 1 Mountain and Hills */
    register int row;

    /* Ocean and Tundra wrap the columns and Mountain and Hills do not; the tests of the row below
       check row < 40 where they mean row + 1 < 40, which matters only for the Tundra, since the
       bottom row is all Tundra */
    terrain_types = (int (*)[256])Near_Allocate_First(0xA00);
    Load_LBX_Records_To_Buffer("TERRTYPE", 0, (char *)terrain_types, 0, 5, 0x200);
    for (plane = 0; plane < 2; plane++) {
        for (row = 0; row < 40; row++) {
            for (col = 0; col < 60; col++) {
                if (square_terrain[plane][row][col] == 0) {
                    mask = 0;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += 60;
                    if (square_terrain[plane][row - 1][wrapped_col] >= 0xA2 && square_terrain[plane][row - 1][wrapped_col] <= 0xAB
                        && row - 1 >= 0) mask++;
                    if (square_terrain[plane][row - 1][col] >= 0xA2 && square_terrain[plane][row - 1][col] <= 0xAB
                        && row - 1 >= 0) mask += 2;
                    wrapped_col = col + 1;
                    if (wrapped_col >= 60) wrapped_col -= 60;
                    if (square_terrain[plane][row - 1][wrapped_col] >= 0xA2 && square_terrain[plane][row - 1][wrapped_col] <= 0xAB
                        && row - 1 >= 0) mask += 4;
                    wrapped_col = col + 1;
                    if (wrapped_col >= 60) wrapped_col -= 60;
                    if (square_terrain[plane][row][wrapped_col] >= 0xA2 && square_terrain[plane][row][wrapped_col] <= 0xAB) mask += 8;
                    wrapped_col = col + 1;
                    if (wrapped_col >= 60) wrapped_col -= 60;
                    if (square_terrain[plane][row + 1][wrapped_col] >= 0xA2 && square_terrain[plane][row + 1][wrapped_col] <= 0xAB
                        && row < 40) mask += 16;
                    if (square_terrain[plane][row + 1][col] >= 0xA2 && square_terrain[plane][row + 1][col] <= 0xAB
                        && row < 40) mask += 32;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += 60;
                    if (square_terrain[plane][row + 1][wrapped_col] >= 0xA2 && square_terrain[plane][row + 1][wrapped_col] <= 0xAB
                        && row < 40) mask += 64;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += 60;
                    if (square_terrain[plane][row][wrapped_col] >= 0xA2 && square_terrain[plane][row][wrapped_col] <= 0xAB) mask += 128;
                    if (mask > 0) square_terrain[plane][row][col] = terrain_types[0][mask];
                }
            }
        }
    }
    for (plane = 0; plane < 2; plane++) {
        for (row = 0; row < 40; row++) {
            for (col = 0; col < 60; col++) {
                if (square_terrain[plane][row][col] == 0xA4) {
                    mask = 0;
                    if ((square_terrain[plane][row - 1][col - 1] == 0xA4
                         || (square_terrain[plane][row - 1][col - 1] >= 0x103 && square_terrain[plane][row - 1][col - 1] <= 0x112))
                        && col - 1 >= 0 && row - 1 >= 0) mask++;
                    if ((square_terrain[plane][row - 1][col] == 0xA4
                         || (square_terrain[plane][row - 1][col] >= 0x103 && square_terrain[plane][row - 1][col] <= 0x112))
                        && row - 1 >= 0) mask += 2;
                    if ((square_terrain[plane][row - 1][col + 1] == 0xA4
                         || (square_terrain[plane][row - 1][col + 1] >= 0x103 && square_terrain[plane][row - 1][col + 1] <= 0x112))
                        && col + 1 < 60 && row - 1 >= 0) mask += 4;
                    if ((square_terrain[plane][row][col + 1] == 0xA4
                         || (square_terrain[plane][row][col + 1] >= 0x103 && square_terrain[plane][row][col + 1] <= 0x112))
                        && col + 1 < 60) mask += 8;
                    if ((square_terrain[plane][row + 1][col + 1] == 0xA4
                         || (square_terrain[plane][row + 1][col + 1] >= 0x103 && square_terrain[plane][row + 1][col + 1] <= 0x112))
                        && col + 1 < 60 && row < 40) mask += 16;
                    if ((square_terrain[plane][row + 1][col] == 0xA4
                         || (square_terrain[plane][row + 1][col] >= 0x103 && square_terrain[plane][row + 1][col] <= 0x112))
                        && row < 40) mask += 32;
                    if ((square_terrain[plane][row + 1][col - 1] == 0xA4
                         || (square_terrain[plane][row + 1][col - 1] >= 0x103 && square_terrain[plane][row + 1][col - 1] <= 0x112))
                        && col - 1 >= 0 && row < 40) mask += 64;
                    if ((square_terrain[plane][row][col - 1] == 0xA4
                         || (square_terrain[plane][row][col - 1] >= 0x103 && square_terrain[plane][row][col - 1] <= 0x112))
                        && col - 1 >= 0) mask += 128;
                    if (mask > 0) square_terrain[plane][row][col] = terrain_types[1][mask];
                }
            }
        }
    }
    for (plane = 0; plane < 2; plane++) {
        for (row = 0; row < 40; row++) {
            for (col = 0; col < 60; col++) {
                if (square_terrain[plane][row][col] == 0xA7) {
                    /* BUG: row < 40 lets Myrror's bottom row read a row below it from memory past
                       the map, so its Tundra may get south edges toward nothing; and the east test's
                       col + 1 < 60, though the column wraps, gives Tundra in the last column no
                       edge toward the first. */
                    mask = 0;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += 60;
                    if (square_terrain[plane][row - 1][wrapped_col] != 0xA7
                        && (square_terrain[plane][row - 1][wrapped_col] < 0x25A || square_terrain[plane][row - 1][wrapped_col] > 0x2FA)
                        && row - 1 >= 0) mask++;
                    if (square_terrain[plane][row - 1][col] != 0xA7
                        && (square_terrain[plane][row - 1][col] < 0x25A || square_terrain[plane][row - 1][col] > 0x2FA)
                        && row - 1 >= 0) mask += 2;
                    wrapped_col = col + 1;
                    if (wrapped_col >= 60) wrapped_col -= 60;
                    if (square_terrain[plane][row - 1][wrapped_col] != 0xA7
                        && (square_terrain[plane][row - 1][wrapped_col] < 0x25A || square_terrain[plane][row - 1][wrapped_col] > 0x2FA)
                        && row - 1 >= 0) mask += 4;
                    wrapped_col = col + 1;
                    if (wrapped_col >= 60) wrapped_col -= 60;
                    if (square_terrain[plane][row][wrapped_col] != 0xA7
                        && (square_terrain[plane][row][wrapped_col] < 0x25A || square_terrain[plane][row][wrapped_col] > 0x2FA)
                        && col + 1 < 60) mask += 8;
                    wrapped_col = col + 1;
                    if (wrapped_col >= 60) wrapped_col -= 60;
                    if (square_terrain[plane][row + 1][wrapped_col] != 0xA7
                        && (square_terrain[plane][row + 1][wrapped_col] < 0x25A || square_terrain[plane][row + 1][wrapped_col] > 0x2FA)
                        && row < 40) mask += 16;
                    if (square_terrain[plane][row + 1][col] != 0xA7
                        && (square_terrain[plane][row + 1][col] < 0x25A || square_terrain[plane][row + 1][col] > 0x2FA)
                        && row < 40) mask += 32;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += 60;
                    if (square_terrain[plane][row + 1][wrapped_col] != 0xA7
                        && (square_terrain[plane][row + 1][wrapped_col] < 0x25A || square_terrain[plane][row + 1][wrapped_col] > 0x2FA)
                        && row < 40) mask += 64;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += 60;
                    if (square_terrain[plane][row][wrapped_col] != 0xA7
                        && (square_terrain[plane][row][wrapped_col] < 0x25A || square_terrain[plane][row][wrapped_col] > 0x2FA)) mask += 128;
                    if (mask > 0) square_terrain[plane][row][col] = terrain_types[0][mask] + 0x258;
                }
            }
        }
    }
    for (plane = 0; plane < 2; plane++) {
        for (row = 0; row < 40; row++) {
            for (col = 0; col < 60; col++) {
                if (square_terrain[plane][row][col] == 0xAB) {
                    mask = 0;
                    if ((square_terrain[plane][row - 1][col - 1] == 0xAB
                         || (square_terrain[plane][row - 1][col - 1] >= 0x113 && square_terrain[plane][row - 1][col - 1] <= 0x123))
                        && col - 1 >= 0 && row - 1 >= 0) mask++;
                    if ((square_terrain[plane][row - 1][col] == 0xAB
                         || (square_terrain[plane][row - 1][col] >= 0x113 && square_terrain[plane][row - 1][col] <= 0x123))
                        && row - 1 >= 0) mask += 2;
                    if ((square_terrain[plane][row - 1][col + 1] == 0xAB
                         || (square_terrain[plane][row - 1][col + 1] >= 0x113 && square_terrain[plane][row - 1][col + 1] <= 0x123))
                        && col + 1 < 60 && row - 1 >= 0) mask += 4;
                    if ((square_terrain[plane][row][col + 1] == 0xAB
                         || (square_terrain[plane][row][col + 1] >= 0x113 && square_terrain[plane][row][col + 1] <= 0x123))
                        && col + 1 < 60) mask += 8;
                    if ((square_terrain[plane][row + 1][col + 1] == 0xAB
                         || (square_terrain[plane][row + 1][col + 1] >= 0x113 && square_terrain[plane][row + 1][col + 1] <= 0x123))
                        && col + 1 < 60 && row < 40) mask += 16;
                    if ((square_terrain[plane][row + 1][col] == 0xAB
                         || (square_terrain[plane][row + 1][col] >= 0x113 && square_terrain[plane][row + 1][col] <= 0x123))
                        && row < 40) mask += 32;
                    if ((square_terrain[plane][row + 1][col - 1] == 0xAB
                         || (square_terrain[plane][row + 1][col - 1] >= 0x113 && square_terrain[plane][row + 1][col - 1] <= 0x123))
                        && col - 1 >= 0 && row < 40) mask += 64;
                    if ((square_terrain[plane][row][col - 1] == 0xAB
                         || (square_terrain[plane][row][col - 1] >= 0x113 && square_terrain[plane][row][col - 1] <= 0x123))
                        && col - 1 >= 0) mask += 128;
                    if (mask > 0) square_terrain[plane][row][col] = terrain_types[1][mask] + 0x10;
                }
            }
        }
    }
}

/*
 * Square_Is_Ocean_Or_Shore checks whether a square is ocean or shore: its map tile modulo 0x2FA in
 * 0-0xA1, 0xC5-0xE8, 0x1C4-0x1D3 or 0x1D9-0x259, excluding 1. Build_Neutral_City_Roads(plane):
 * clears the plane's square_flags, then joins each two neutral cities of the plane on the same
 * landmass and less than 11 apart with a road (enchanted on Myrror) along the straight path
 * between them, unless a path square holds tile 0, 2-0xA1, 0xD9-0xE8 or 0x1C4-0x259; finally gives
 * every city's square a road (the Myrror enchantment there reuses the last path square).
 * Node_At_Square returns whether one of the 30 nodes stands on the square. Tower_At_Square returns
 * whether one of the 6 towers stands on the square (on either plane). Add_Land_Around_Island_Sites(plane): for each
 * inner square of square_terrain plane holding 0xA8-0xAA or a tower_sites site, whose 4 neighbours
 * all pass Square_Is_Ocean_Or_Shore, on a 2-in-3 roll tries 1-8 random offsets (-1..1 each way,
 * skipping sites and magic_nodes records) and turns the chosen square to 0xA2 (joining regions
 * with Set_Square_Landmass) when a 3x3 switch on dx+3*dy+1 accepts it (cases 1-9 suit offsets
 * 0..2, so only (1,0), (0,1) and, beside nonzero land, (-1,1) are ever accepted). Is_River_Square
 * returns whether the square is a river (tiles 0xB9-0xC5, 0xE9-0x102, 0x1D4-0x1D8) or 1000, the
 * mark of a river being laid.
 */

/* On both planes gives plain Grasslands, Forest, Desert, Swamp and Tundra squares one of their tiles at
   random. */
void far Vary_Terrain_Tiles(void)
{
    int plane;
    int roll;
    char *terrain_types;  /* the TERRTYPE records, loaded but not used */
    register int col;
    register int row;

    terrain_types = Near_Allocate_First(0xA00);
    Load_LBX_Records_To_Buffer("TERRTYPE", 0, terrain_types, 0, 5, 0x200);
    for (plane = 0; plane < 2; plane++) {
        for (row = 0; row < 40; row++) {
            for (col = 0; col < 60; col++) {
                if (square_terrain[plane][row][col] == 0xA2) {
                    roll = Roll_Die(4);
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = 0xA2; break;
                    case 2: square_terrain[plane][row][col] = 0xB4; break;
                    case 3: square_terrain[plane][row][col] = 0xAC; break;
                    case 4: square_terrain[plane][row][col] = 0xAD; break;
                    }
                }
                if (square_terrain[plane][row][col] == 0xA3) {
                    roll = Roll_Die(3);
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = 0xA3; break;
                    case 2: square_terrain[plane][row][col] = 0xB7; break;
                    case 3: square_terrain[plane][row][col] = 0xB8; break;
                    }
                }
                if (square_terrain[plane][row][col] == 0xA5) {
                    roll = Roll_Die(4);
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = 0xA5; break;
                    case 2: square_terrain[plane][row][col] = 0xAE; break;
                    case 3: square_terrain[plane][row][col] = 0xAF; break;
                    case 4: square_terrain[plane][row][col] = 0xB0; break;
                    }
                }
                if (square_terrain[plane][row][col] == 0xA6) {
                    roll = Roll_Die(3);
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = 0xA6; break;
                    case 2: square_terrain[plane][row][col] = 0xB1; break;
                    case 3: square_terrain[plane][row][col] = 0xB2; break;
                    }
                }
                if (square_terrain[plane][row][col] == 0xA7) {
                    roll = Roll_Die(3);
                    /* BUG: the cases are 1, 3 and 4 for a roll of 1-3, so Tundra keeps its plain
                       tile 2 times in 3 and never gets its tile 0xB6. */
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = 0xA7; break;
                    case 3: square_terrain[plane][row][col] = 0xB5; break;
                    case 4: square_terrain[plane][row][col] = 0xB6; break;
                    }
                }
            }
        }
    }
}

/* Tries to lay one river on the plane: from a random inland square it walks, mostly in the one
   direction it starts in, to the sea or another river, then marks its squares 1000 on square_terrain for Set_River_And_Mouth_Tiles to tile.
   Returns 1 if a river was laid, 0 if this try failed (a bad start, too short, too long, or ending
   on or beside a shore tile 0x62-0xA1). */
int far Try_Lay_River(int plane)
{
    int length;
    int x;
    int y;
    int direction;
    int last_step;
    int i;
    int step;
    int done;
    int tries;
    int next_x;
    int next_y;
    int unused_last;
    int end_x;
    int end_y;
    int xs[30];
    int ys[30];
    int steps[30]; /* written, never read */

    x = Roll_Die(52) + 4;
    y = Roll_Die(32) + 4;
    if (square_terrain_specials[plane][y][x] != 0) return 0;
    if (Square_Is_Ocean_Or_Shore(x - 1, y - 1, plane) == 1) return 0;
    if (Square_Is_Ocean_Or_Shore(x - 1, y, plane) == 1) return 0;
    if (Square_Is_Ocean_Or_Shore(x - 1, y + 1, plane) == 1) return 0;
    if (Square_Is_Ocean_Or_Shore(x, y - 1, plane) == 1) return 0;
    if (Square_Is_Ocean_Or_Shore(x, y, plane) == 1) return 0;
    if (Square_Is_Ocean_Or_Shore(x, y + 1, plane) == 1) return 0;
    if (Square_Is_Ocean_Or_Shore(x + 1, y - 1, plane) == 1) return 0;
    if (Square_Is_Ocean_Or_Shore(x + 1, y, plane) == 1) return 0;
    if (Square_Is_Ocean_Or_Shore(x + 1, y + 1, plane) == 1) return 0;
    if (Is_Mountain_Square(x, y, plane) == 1) return 0;
    if (Is_Hills_Square(x, y, plane) == 1) return 0;
    if (Node_At_Square(x, y, plane) == 1) return 0;
    if (Is_River_Square(x, y, plane) == 1) return 0;
    xs[0] = x;
    ys[0] = y;
    length = 1;
    done = 0;
    tries = 0;
    direction = Roll_Die(4) - 1;
    last_step = -1;
    steps[0] = direction;
    while (done == 0) {
        /* each step keeps the river's direction, or on a 1-in-2 roll any other but back */
        do {
            if (Roll_Die(2) > 1 || last_step == -1) {
                step = direction;
            } else {
            reroll: /* a goto, as a do-while here does not give the same bytes */
                step = Roll_Die(4) - 1;
                if (opposite_direction[direction] == step) goto reroll;
            }
            steps[length] = step;
            last_step = step;
            next_x = xs[length - 1] + map_direction_dx[step];
            next_y = ys[length - 1] + map_direction_dy[step];
            unused_last = step;
            tries++;
            if (tries > 30) return 0;
        } while (square_terrain_specials[plane][next_y][next_x] != 0 || Is_Mountain_Square(next_x, next_y, plane) == 1 ||
                 Is_Hills_Square(next_x, next_y, plane) == 1 || Node_At_Square(next_x, next_y, plane) == 1 ||
                 Is_Desert_Square(next_x, next_y, plane) == 1);
        if (Is_River_Square(next_x, next_y, plane) == 1) done = 1;
        xs[length] = next_x;
        ys[length] = next_y;
        length++;
        if (Square_Is_Ocean_Or_Shore(next_x, next_y - 1, plane) == 1) done = 1;
        if (Square_Is_Ocean_Or_Shore(next_x - 1, next_y, plane) == 1) done = 1;
        if (Square_Is_Ocean_Or_Shore(next_x, next_y, plane) == 1) done = 1;
        if (Square_Is_Ocean_Or_Shore(next_x + 1, next_y, plane) == 1) done = 1;
        if (Square_Is_Ocean_Or_Shore(next_x, next_y + 1, plane) == 1) done = 1;
        if (length > 28) return 0;
        last_step = step;
    }
    if (length < 4) return 0;
    end_x = xs[length - 1];
    end_y = ys[length - 1];
    if (Square_Is_Shore_Range_1(end_x, end_y - 1, plane) == 1) return 0;
    if (Square_Is_Shore_Range_1(end_x - 1, end_y, plane) == 1) return 0;
    if (Square_Is_Shore_Range_1(end_x, end_y, plane) == 1) return 0;
    if (Square_Is_Shore_Range_1(end_x + 1, end_y, plane) == 1) return 0;
    if (Square_Is_Shore_Range_1(end_x, end_y + 1, plane) == 1) return 0;
    for (i = 0; i < length; i++)
        square_terrain[plane][ys[i]][xs[i]] = 1000;
    return 1;
}

/* Gives every river square of the plane (Try_Lay_River's new ones marked 1000 among them) a random
   one of its river_tiles by which of its neighbours are river or water, then turns each lake (0x12)
   and shore tile (3-0x61) that a river meets into a River Mouth tile, and a lake that none meets
   into Desert (0x134). Where a mouth also turns a river neighbour into Grasslands (0xA2), ending the
   river there, the scan goes back to the row above to tile the squares around it again. */
void far Set_River_And_Mouth_Tiles(int plane)
{
    int mask; /* the neighbours: 1 north, 2 east, 4 south, 8 west */
    int tile;
    register int x;
    register int y;

    for (y = 0; y < 40; y++) {
        for (x = 0; x < 60; x++) {
            tile = square_terrain[plane][y][x];
            if (Is_River_Square(x, y, plane) == 1)
                tile = 1000;
            if (tile == 1000) {
                mask = 0;
                if (Square_Is_Ocean_Or_Shore(x, y - 1, plane) == 1 || Is_River_Square(x, y - 1, plane) == 1) mask++;
                if (Square_Is_Ocean_Or_Shore(x + 1, y, plane) == 1 || Is_River_Square(x + 1, y, plane) == 1) mask += 2;
                if (Square_Is_Ocean_Or_Shore(x, y + 1, plane) == 1 || Is_River_Square(x, y + 1, plane) == 1) mask += 4;
                if (Square_Is_Ocean_Or_Shore(x - 1, y, plane) == 1 || Is_River_Square(x - 1, y, plane) == 1) mask += 8;
                square_terrain[plane][y][x] = river_tiles[mask][Roll_Die(4) - 1];
            }
            /* from here on, the river neighbours only */
            mask = 0;
            if (Is_River_Square(x, y - 1, plane) == 1) mask++;
            if (Is_River_Square(x + 1, y, plane) == 1) mask += 2;
            if (Is_River_Square(x, y + 1, plane) == 1) mask += 4;
            if (Is_River_Square(x - 1, y, plane) == 1) mask += 8;
            if (tile == 0x12) {
                switch (mask) {
                case 0:
                    square_terrain[plane][y][x] = 0x134;
                    break;
                case 1:
                    square_terrain[plane][y][x] = 0xC6;
                    break;
                case 2:
                    square_terrain[plane][y][x] = 0xC7;
                    break;
                case 3:
                    square_terrain[plane][y][x] = 0xC6;
                    square_terrain[plane][y][x + 1] = 0xA2;
                    x--;
                    y--;
                    break;
                case 4:
                    square_terrain[plane][y][x] = 0xC8;
                    break;
                case 5:
                    square_terrain[plane][y][x] = 0xC6;
                    square_terrain[plane][y + 1][x] = 0xA2;
                    x--;
                    y--;
                    break;
                case 6:
                    square_terrain[plane][y][x] = 0xC8;
                    square_terrain[plane][y][x + 1] = 0xA2;
                    x--;
                    y--;
                    break;
                case 7:
                    square_terrain[plane][y][x] = 0xC6;
                    square_terrain[plane][y + 1][x] = 0xA2;
                    square_terrain[plane][y][x + 1] = 0xA2;
                    x--;
                    y--;
                    break;
                case 8:
                    square_terrain[plane][y][x] = 0xC5;
                    break;
                case 9:
                    square_terrain[plane][y][x] = 0xC6;
                    square_terrain[plane][y][x - 1] = 0xA2;
                    x -= 2;
                    y--;
                    break;
                case 10:
                    square_terrain[plane][y][x] = 0xC5;
                    square_terrain[plane][y][x + 1] = 0xA2;
                    x--;
                    y--;
                    break;
                case 11:
                    square_terrain[plane][y][x] = 0xC6;
                    square_terrain[plane][y][x + 1] = 0xA2;
                    square_terrain[plane][y][x - 1] = 0xA2;
                    x -= 2;
                    y--;
                    break;
                case 12:
                    square_terrain[plane][y][x] = 0xC5;
                    square_terrain[plane][y + 1][x] = 0xA2;
                    x -= 2;
                    y--;
                    break;
                case 13:
                    square_terrain[plane][y][x] = 0xC6;
                    square_terrain[plane][y][x - 1] = 0xA2;
                    square_terrain[plane][y + 1][x] = 0xA2;
                    x -= 2;
                    y--;
                    break;
                case 14:
                    square_terrain[plane][y][x] = 0xC5;
                    square_terrain[plane][y][x + 1] = 0xA2;
                    square_terrain[plane][y + 1][x] = 0xA2;
                    x -= 2;
                    y--;
                    break;
                case 15:
                    square_terrain[plane][y][x] = 0xC6;
                    square_terrain[plane][y][x - 1] = 0xA2;
                    square_terrain[plane][y + 1][x] = 0xA2;
                    square_terrain[plane][y][x + 1] = 0xA2;
                    x -= 2;
                    y--;
                    break;
                }
            } else if (tile < 0x1F) {
                switch (tile) {
                case 3:
                    if (mask == 4) square_terrain[plane][y][x] = 0xDA;
                    break;
                case 4:
                    if (mask == 4) square_terrain[plane][y][x] = 0xD9;
                    break;
                case 5:
                    if (mask == 4) square_terrain[plane][y][x] = 0xDB;
                    break;
                case 10:
                    if (mask == 2) square_terrain[plane][y][x] = 0xE7;
                    break;
                case 11:
                    if (mask == 4) square_terrain[plane][y][x] = 0xDC;
                    break;
                case 12:
                    if (mask == 8) square_terrain[plane][y][x] = 0xDE;
                    break;
                case 16:
                    if (mask == 2) square_terrain[plane][y][x] = 0xE5;
                    break;
                case 17:
                    if (mask == 2) square_terrain[plane][y][x] = 0xE8;
                    break;
                case 19:
                    if (mask == 8) square_terrain[plane][y][x] = 0xE0;
                    break;
                case 20:
                    if (mask == 8) square_terrain[plane][y][x] = 0xDD;
                    break;
                case 21:
                    if (mask == 2) square_terrain[plane][y][x] = 0xE6;
                    break;
                case 22:
                    if (mask == 1) square_terrain[plane][y][x] = 0xE4;
                    break;
                case 23:
                    if (mask == 8) square_terrain[plane][y][x] = 0xDF;
                    break;
                case 28:
                    if (mask == 1) square_terrain[plane][y][x] = 0xE3;
                    break;
                case 29:
                    if (mask == 1) square_terrain[plane][y][x] = 0xE1;
                    break;
                case 30:
                    if (mask == 1) square_terrain[plane][y][x] = 0xE2;
                    break;
                }
            } else if (tile >= 0x22 && tile <= 0x32) {
                switch (tile) {
                case 0x22:
                    if (mask == 1) square_terrain[plane][y][x] = 0x1E9;
                    if (mask == 8) square_terrain[plane][y][x] = 0x1D9;
                    if (mask == 9) square_terrain[plane][y][x] = 0xC9;
                    break;
                case 0x23:
                    if (mask == 1) square_terrain[plane][y][x] = 0x1EA;
                    if (mask == 8) square_terrain[plane][y][x] = 0x1DA;
                    if (mask == 9) square_terrain[plane][y][x] = 0xCA;
                    break;
                case 0x24:
                    if (mask == 1) square_terrain[plane][y][x] = 0x1EB;
                    if (mask == 8) square_terrain[plane][y][x] = 0x1DB;
                    if (mask == 9) square_terrain[plane][y][x] = 0xCB;
                    break;
                case 0x25:
                    if (mask == 1) square_terrain[plane][y][x] = 0x1EC;
                    if (mask == 8) square_terrain[plane][y][x] = 0x1DC;
                    if (mask == 9) square_terrain[plane][y][x] = 0xCC;
                    break;
                case 0x26:
                    if (mask == 2) square_terrain[plane][y][x] = 0x1ED;
                    if (mask == 4) square_terrain[plane][y][x] = 0x1DD;
                    if (mask == 6) square_terrain[plane][y][x] = 0xCD;
                    break;
                case 0x27:
                    if (mask == 2) square_terrain[plane][y][x] = 0x1EE;
                    if (mask == 4) square_terrain[plane][y][x] = 0x1DE;
                    if (mask == 6) square_terrain[plane][y][x] = 0xCE;
                    break;
                case 0x28:
                    if (mask == 2) square_terrain[plane][y][x] = 0x1EF;
                    if (mask == 4) square_terrain[plane][y][x] = 0x1DF;
                    if (mask == 6) square_terrain[plane][y][x] = 0xCF;
                    break;
                case 0x29:
                    if (mask == 2) square_terrain[plane][y][x] = 0x1F0;
                    if (mask == 4) square_terrain[plane][y][x] = 0x1E0;
                    if (mask == 6) square_terrain[plane][y][x] = 0xD0;
                    break;
                case 0x2A:
                    if (mask == 1) square_terrain[plane][y][x] = 0x1E1;
                    if (mask == 2) square_terrain[plane][y][x] = 0x1F1;
                    if (mask == 3) square_terrain[plane][y][x] = 0xD1;
                    break;
                case 0x2B:
                    if (mask == 1) square_terrain[plane][y][x] = 0x1E2;
                    if (mask == 2) square_terrain[plane][y][x] = 0x1F2;
                    if (mask == 3) square_terrain[plane][y][x] = 0xD2;
                    break;
                case 0x2C:
                    if (mask == 1) square_terrain[plane][y][x] = 0x1E3;
                    if (mask == 2) square_terrain[plane][y][x] = 0x1F3;
                    if (mask == 3) square_terrain[plane][y][x] = 0xD3;
                    break;
                case 0x2D:
                    if (mask == 1) square_terrain[plane][y][x] = 0x1E4;
                    if (mask == 2) square_terrain[plane][y][x] = 0x1F4;
                    if (mask == 3) square_terrain[plane][y][x] = 0xD4;
                    break;
                case 0x2E:
                    if (mask == 4) square_terrain[plane][y][x] = 0x1E5;
                    if (mask == 8) square_terrain[plane][y][x] = 0x1F5;
                    if (mask == 12) square_terrain[plane][y][x] = 0xD5;
                    break;
                case 0x2F:
                    if (mask == 4) square_terrain[plane][y][x] = 0x1E6;
                    if (mask == 8) square_terrain[plane][y][x] = 0x1F6;
                    if (mask == 12) square_terrain[plane][y][x] = 0xD6;
                    break;
                case 0x30:
                    if (mask == 4) square_terrain[plane][y][x] = 0x1E7;
                    if (mask == 8) square_terrain[plane][y][x] = 0x1F7;
                    if (mask == 12) square_terrain[plane][y][x] = 0xD7;
                    break;
                case 0x31:
                    if (mask == 4) square_terrain[plane][y][x] = 0x1E8;
                    if (mask == 8) square_terrain[plane][y][x] = 0x1F8;
                    if (mask == 12) square_terrain[plane][y][x] = 0xD8;
                    break;
                }
            } else {
                if (tile >= 0x32 && tile <= 0x41) {
                    if (mask == 1) {
                        square_terrain[plane][y][x] = tile + 0x1E7;
                    } else if (mask == 4) {
                        square_terrain[plane][y][x] = tile + 0x1F7;
                    } else if (mask == 5) {
                        square_terrain[plane][y][x] = tile + 0x1E7;
                        square_terrain[plane][y + 1][x] = 0xA2;
                        x--;
                        y--;
                    }
                }
                if (tile >= 0x42 && tile <= 0x51) {
                    if (mask == 2) {
                        square_terrain[plane][y][x] = tile + 0x207;
                    } else if (mask == 8) {
                        square_terrain[plane][y][x] = tile + 0x1F7;
                    } else if (mask == 10) {
                        square_terrain[plane][y][x] = tile + 0x1F7;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        x--;
                        y--;
                    }
                }
                if (tile == 0x52 || tile == 0x56 || tile == 0x5A || tile == 0x5E) {
                    switch (mask) {
                    case 2:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        break;
                    case 4:
                        square_terrain[plane][y][x] = tile + 0x172;
                        break;
                    case 8:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        break;
                    case 6:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 10:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 12:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y + 1][x] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 14:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        square_terrain[plane][y + 1][x] = 0xA2;
                        x--;
                        y--;
                        break;
                    }
                }
                if (tile == 0x53 || tile == 0x57 || tile == 0x5B || tile == 0x5F) {
                    switch (mask) {
                    case 1:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        break;
                    case 4:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        break;
                    case 8:
                        square_terrain[plane][y][x] = tile + 0x172;
                        break;
                    case 5:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y + 1][x] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 9:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x - 1] = 0xA2;
                        x -= 2;
                        y--;
                        break;
                    case 12:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y + 1][x] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 13:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x - 1] = 0xA2;
                        square_terrain[plane][y + 1][x] = 0xA2;
                        x -= 2;
                        y--;
                        break;
                    }
                }
                if (tile == 0x54 || tile == 0x58 || tile == 0x5C || tile == 0x60) {
                    switch (mask) {
                    case 1:
                        square_terrain[plane][y][x] = tile + 0x172;
                        break;
                    case 2:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        break;
                    case 8:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        break;
                    case 3:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 9:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x - 1] = 0xA2;
                        x -= 2;
                        y--;
                        break;
                    case 10:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 11:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x - 1] = 0xA2;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        x -= 2;
                        y--;
                        break;
                    }
                }
                if (tile == 0x55 || tile == 0x59 || tile == 0x5D || tile == 0x61) {
                    switch (mask) {
                    case 1:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        break;
                    case 2:
                        square_terrain[plane][y][x] = tile + 0x172;
                        break;
                    case 4:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        break;
                    case 3:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 5:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y + 1][x] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 6:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        x--;
                        y--;
                        break;
                    case 7:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x + 1] = 0xA2;
                        square_terrain[plane][y + 1][x] = 0xA2;
                        x--;
                        y--;
                        break;
                    }
                }
            }
        }
    }
}

/* Gives every landmass of the plane a random race of its plane, then founds 15 neutral cities on
   random land squares away from fortresses, cities, nodes, towers and lairs, each with a race (3 in
   4 its landmass's; High Elf rather than High Men on Forest), a population and size that grow with
   the difficulty, the buildings of its population that its race may build, a garrison of its race's
   normal units and a name. Returns 0 when 1000 tries for squares run out, else nothing. */
int far Place_Neutral_Cities(int plane)
{
    int x;
    int y;
    int blocked;
    int forbidden;
    int melee_unit_type;
    int ranged_unit_type;
    int tries;
    int forest;
    register int i;
    register int n;

    tries = 0;
    /* the gotos are the original's: merged case labels compile without their jumps. On Arcanus the
       roll gives 0-8, so cases 9-12 never come up */
    for (n = 1; n < 200; n++) {
        if (plane == 0) {
            switch (Roll_Die(9) - 1) {
            case 0:
            landmass_barbarian:
                landmass_races[n] = 0;      /* Barbarian */
                break;
            case 1:
                landmass_races[n] = 5;      /* Gnoll */
                break;
            case 2:
                landmass_races[n] = 6;      /* Halfling */
                break;
            case 3:
                goto landmass_high_men;
            case 4:
                goto landmass_high_men;
            case 5:
                landmass_races[n] = 9;      /* Klackon */
                break;
            case 6:
                landmass_races[n] = 10;     /* Lizardman */
                break;
            case 7:
                goto landmass_nomad;
            case 8:
                landmass_races[n] = 12;     /* Orc */
                break;
            case 9:
                goto landmass_barbarian;
            case 10:
                goto landmass_high_men;
            case 11:
            landmass_nomad:
                landmass_races[n] = 11;     /* Nomad */
                break;
            case 12:
            landmass_high_men:
                landmass_races[n] = 8;      /* High Men */
                break;
            }
        } else {
            switch (Roll_Die(5) - 1) {
            case 0:
                landmass_races[n] = 1;      /* Beastmen */
                break;
            case 1:
                landmass_races[n] = 2;      /* Dark Elf */
                break;
            case 2:
                landmass_races[n] = 3;      /* Draconian */
                break;
            case 3:
                landmass_races[n] = 4;      /* Dwarven */
                break;
            case 4:
                landmass_races[n] = 13;     /* Troll */
                break;
            }
        }
    }
    for (n = 0; n < 15 && tries < 1000; n++) {
    retry:  /* the goto is the original's: a do-while compiles differently */
        tries++;
        x = Roll_Die(54) + 3;
        y = Roll_Die(34) + 3;
        blocked = 0;
        if (square_terrain[plane][y][x] == 0)       /* Ocean */
            blocked = 1;
        if (square_terrain[plane][y][x] >= 2 && square_terrain[plane][y][x] <= 0xA1)  /* shore */
            blocked = 1;
        /* BUG: unlike the tests below, this one does not test the plane, so no neutral city is founded
           within 5 squares of where a wizard's fortress stands on the other plane either */
        for (i = 0; i < num_players; i++)
            if (Approximate_Distance(x, y, wizard_fortresses[i].x, wizard_fortresses[i].y) < 5)
                blocked = 1;
        for (i = 0; i < city_count; i++)
            if (city_list[i].plane == plane &&
                Wrapped_Distance(x, y, city_list[i].x, city_list[i].y, 60) < 4)
                blocked = 1;
        for (i = 0; i < 30; i++)
            if (magic_nodes[i].plane == plane &&
                Approximate_Distance(x, y, magic_nodes[i].x, magic_nodes[i].y) < 4)
                blocked = 1;
        for (i = 0; i < 6; i++)
            if (Approximate_Distance(x, y, tower_sites[i].x, tower_sites[i].y) < 4)
                blocked = 1;
        for (i = 0; i < 102; i++)
            if (lair_sites[i].plane == plane &&
                Approximate_Distance(x, y, lair_sites[i].x, lair_sites[i].y) < 4)
                blocked = 1;
        if (tries < 1000 && blocked == 1)
            goto retry;
        if (tries >= 1000)
            return 0;
        forest = Is_Forest_Square(x, y, plane);
        if (plane == 0) {
            switch (Roll_Die(9) - 1) {
            case 0:
            city_barbarian:
                city_list[city_count].race = 0;     /* Barbarian */
                break;
            case 1:
                city_list[city_count].race = 5;     /* Gnoll */
                break;
            case 2:
                city_list[city_count].race = 6;     /* Halfling */
                break;
            case 3:
                if (forest == 1)
                    city_list[city_count].race = 7; /* High Elf */
                else
                    city_list[city_count].race = 8; /* High Men */
                break;
            case 4:
                goto city_high_men;
            case 5:
                city_list[city_count].race = 9;     /* Klackon */
                break;
            case 6:
                city_list[city_count].race = 10;    /* Lizardman */
                break;
            case 7:
                goto city_nomad;
            case 8:
                city_list[city_count].race = 12;    /* Orc */
                break;
            case 9:
                goto city_barbarian;
            case 10:
                goto city_high_men;
            case 11:
            city_nomad:
                city_list[city_count].race = 11;    /* Nomad */
                break;
            case 12:
            city_high_men:
                city_list[city_count].race = 8;     /* High Men */
                break;
            }
        } else {
            switch (Roll_Die(5) - 1) {
            case 0:
                city_list[city_count].race = 1;     /* Beastmen */
                break;
            case 1:
                city_list[city_count].race = 2;     /* Dark Elf */
                break;
            case 2:
                city_list[city_count].race = 3;     /* Draconian */
                break;
            case 3:
                city_list[city_count].race = 4;     /* Dwarven */
                break;
            case 4:
                city_list[city_count].race = 13;    /* Troll */
                break;
            }
        }
        if (Roll_Die(4) > 1)
            city_list[city_count].race = landmass_races[square_landmass[plane][y][x]];
        city_list[city_count].x = x;
        city_list[city_count].y = y;
        city_list[city_count].plane = plane;
        city_list[city_count].owner = 5;    /* neutral */
        city_list[city_count].population = Roll_Die(4) + (game_difficulty + 1) / 3 + 1;
        if (game_difficulty > 2 && Roll_Die(5) == 1)
            city_list[city_count].population = Roll_Die(10) + (game_difficulty + 1) / 3;
        city_list[city_count].size = city_list[city_count].population / 4;
        city_list[city_count].num_buildings = 0;
        /* no city spells */
        city_list[city_count].city_spells[23] = 0;
        city_list[city_count].city_spells[0] = 0;
        city_list[city_count].city_spells[1] = 0;
        city_list[city_count].city_spells[2] = 0;
        city_list[city_count].city_spells[3] = 0;
        city_list[city_count].city_spells[4] = 0;
        city_list[city_count].city_spells[5] = 0;
        city_list[city_count].city_spells[6] = 0;
        city_list[city_count].city_spells[24] = 0;
        city_list[city_count].city_spells[7] = 0;
        city_list[city_count].city_spells[8] = 0;
        city_list[city_count].city_spells[13] = 0;
        city_list[city_count].city_spells[11] = 0;
        city_list[city_count].city_spells[12] = 0;
        city_list[city_count].city_spells[10] = 0;
        city_list[city_count].city_spells[9] = 0;
        city_list[city_count].city_spells[14] = 0;
        city_list[city_count].city_spells[15] = 0;
        city_list[city_count].city_spells[16] = 0;
        city_list[city_count].city_spells[17] = 0;
        city_list[city_count].city_spells[18] = 0;
        city_list[city_count].city_spells[19] = 0;
        city_list[city_count].city_spells[20] = 0;
        city_list[city_count].city_spells[21] = 0;
        city_list[city_count].city_spells[22] = 0;
        city_list[city_count].city_spells[25] = 0;
        city_list[city_count].producing = -4;   /* the computer chooses */
        for (i = 0; i < 36; i++)
            city_list[city_count].buildings[i] = -1;
        city_list[city_count].buildings[0] = 0;
        /* the bigger the city, the more buildings: each case falls through to the smaller ones */
        switch (city_list[city_count].population) {
        case 14: case 15: case 16: case 17: case 18: case 19:
        case 20: case 21: case 22: case 23: case 24: case 25:
            city_list[city_count].buildings[22] = 1;    /* Shrine */
        case 13:
            city_list[city_count].buildings[6] = 1;     /* Armorers Guild */
        case 12:
            city_list[city_count].buildings[5] = 1;     /* Fighters Guild */
        case 10:
        case 11:
            city_list[city_count].buildings[35] = 1;    /* City Walls */
        case 8:
        case 9:
            city_list[city_count].buildings[9] = 1;     /* Stables */
        case 7:
            city_list[city_count].buildings[29] = 1;    /* Granary */
        case 5:
        case 6:
            city_list[city_count].buildings[4] = 1;     /* Armory */
        case 4:
            city_list[city_count].buildings[32] = 1;    /* Builders Hall */
        case 3:
            city_list[city_count].buildings[8] = 1;     /* Smithy */
        case 2:
            city_list[city_count].buildings[3] = 1;     /* Barracks */
        }
        for (forbidden = 0; forbidden < magic_exe_race_types[city_list[city_count].race].num_forbidden_buildings; forbidden++)
            city_list[city_count].buildings[magic_exe_race_types[city_list[city_count].race].forbidden_buildings[forbidden]] = -1;
        /* drop buildings whose prerequisites the city lacks, then mark those they replace */
        for (i = 1; i <= 35; i++) {
            if (city_list[city_count].buildings[i] == 1) {
                if (magic_exe_building_data[i].building_1_or_terrain > 100) {
                    if (city_list[city_count].buildings[magic_exe_building_data[i].building_1_or_terrain] == -1)
                        city_list[city_count].buildings[i] = -1;
                } else if (city_list[city_count].buildings[magic_exe_building_data[i].building_1_or_terrain] == -1 ||
                           city_list[city_count].buildings[magic_exe_building_data[i].building_2] == -1) {
                    city_list[city_count].buildings[i] = -1;
                }
            }
        }
        for (i = 1; i <= 35; i++) {
            if (magic_exe_building_data[i].replaces > 0 && city_list[city_count].buildings[i] == 1 &&
                city_list[city_count].buildings[magic_exe_building_data[i].replaces] == 1)
                city_list[city_count].buildings[magic_exe_building_data[i].replaces] = 0;
        }
        /* the garrison: of the race's normal units the city can build, but not settlers (Create Outpost),
           engineers or ships, the last whose ranged_attack_type is -1 or 100 up, and the last whose is 1-99 */
        melee_unit_type = 0;
        for (i = 40; i < 154; i++) {
            if (magic_exe_unit_types[i].race == (int)city_list[city_count].race &&
                (magic_exe_unit_types[i].building_1_or_portrait == 0 || city_list[city_count].buildings[magic_exe_unit_types[i].building_1_or_portrait] == 1 ||
                 city_list[city_count].buildings[magic_exe_unit_types[i].building_1_or_portrait] == 0) &&
                (magic_exe_unit_types[i].building_2_or_slots == 0 || city_list[city_count].buildings[magic_exe_unit_types[i].building_2_or_slots] == 1 ||
                 city_list[city_count].buildings[magic_exe_unit_types[i].building_2_or_slots] == 0) &&
                (magic_exe_unit_types[i].abilities & ABILITY_CREATE_OUTPOST) == 0 && magic_exe_unit_types[i].construction == 0 && magic_exe_unit_types[i].transport_capacity == 0 &&
                (magic_exe_unit_types[i].ranged_attack_type == -1 || magic_exe_unit_types[i].ranged_attack_type >= 100))
                melee_unit_type = i;
        }
        ranged_unit_type = 0;
        for (i = 40; i < 154; i++) {
            if (magic_exe_unit_types[i].race == (int)city_list[city_count].race &&
                (magic_exe_unit_types[i].building_1_or_portrait == 0 || city_list[city_count].buildings[magic_exe_unit_types[i].building_1_or_portrait] == 1 ||
                 city_list[city_count].buildings[magic_exe_unit_types[i].building_1_or_portrait] == 0) &&
                (magic_exe_unit_types[i].building_2_or_slots == 0 || city_list[city_count].buildings[magic_exe_unit_types[i].building_2_or_slots] == 1 ||
                 city_list[city_count].buildings[magic_exe_unit_types[i].building_2_or_slots] == 0) &&
                (magic_exe_unit_types[i].abilities & ABILITY_CREATE_OUTPOST) == 0 && magic_exe_unit_types[i].construction == 0 && magic_exe_unit_types[i].transport_capacity == 0 &&
                magic_exe_unit_types[i].ranged_attack_type > 0 && magic_exe_unit_types[i].ranged_attack_type < 100)
                ranged_unit_type = i;
        }
        /* a quarter of the population (at most 9) of each, the melee unit type in place of a missing ranged one */
        for (i = 0; i < city_list[city_count].population / 4 && i < 9; i++)
            Create_Unit(melee_unit_type, 5, city_list[city_count].x, city_list[city_count].y, city_list[city_count].plane, city_count);
        if (ranged_unit_type == 0) {
            for (i = 0; i < city_list[city_count].population / 4 && i < 9; i++)
                Create_Unit(melee_unit_type, 5, city_list[city_count].x, city_list[city_count].y, city_list[city_count].plane, city_count);
        } else {
            for (i = 0; i < city_list[city_count].population / 4 && i < 9; i++)
                Create_Unit(ranged_unit_type, 5, city_list[city_count].x, city_list[city_count].y, city_list[city_count].plane, city_count);
        }
        Pick_City_Name(city_list[city_count].race, &city_list[city_count]);
        city_count++;
    }
}

/*
 * Names a new city: copies to city_name one of the 20 names of the race's "CITYNAME" record, picked
 * at random until no city has it; after 200 tries a random race's record is taken instead.
 */
void far Pick_City_Name(int race, char far *city_name)
{
    int tries;
    int pick;
    char other_name[20];
    register int city;
    register char *names;    /* 20 names of 14 bytes */

    names = Near_Allocate_First(0x118);
    Load_LBX_Records_To_Buffer("CITYNAME", 0, names, race, 1, 0x118);
    tries = 0;
retry:
    tries++;
    pick = Roll_Die(20) - 1;
    for (city = 0; city < city_count; city++) {
        Far_String_Copy(other_name, 0, city_list[city].name);    /* segment 0: DS */
        if (stricmp(other_name, names + pick * 14) == 0) {
            if (tries < 200) {
                goto retry;
            } else {    /* the cities already passed are not checked again */
                Load_LBX_Records_To_Buffer("CITYNAME", 0, names, Roll_Die(14) - 1, 1, 0x118);
            }
        }
    }
    /* a far pointer of segment 0, which Far_String_Copy takes for DS */
    Far_String_Copy(city_name, (char _seg *)0 + (char near *)(names + pick * 14));
}

/* Clears the plane's square_flags, then joins each two neutral cities of the plane on the same
   landmass and less than 11 apart with a road (enchanted on Myrror, plane 1) along the straight
   path between them, unless it crosses Ocean or Shore; then gives every city of both planes a road
   on its square. */
void far Build_Neutral_City_Roads(int plane)
{
    int city1;
    int city2;
    int blocked;
    int path_length;
    int step;
    int x;
    int y;
    int city;
    int city1_x;
    int city1_y;
    int city2_x;
    int city2_y;
    signed char path_xs[70];
    signed char path_ys[70];

    for (y = 0; y < 40; y++)
        for (x = 0; x < 60; x++)
            square_flags[plane][y][x] = 0;

    for (city1 = 0; city1 < city_count; city1++) {
        city1_x = city_list[city1].x;
        city1_y = city_list[city1].y;
        for (city2 = city1 + 1; city2 < city_count; city2++) {
            city2_x = city_list[city2].x;
            city2_y = city_list[city2].y;
            if (city_list[city1].plane != plane)
                continue;
            if (city_list[city2].plane != plane)
                continue;
            if (city_list[city1].owner != 5)  /* 5: neutral */
                continue;
            if (city_list[city2].owner != 5)
                continue;
            if (square_landmass[plane][city1_y][city1_x] != square_landmass[plane][city2_y][city2_x])
                continue;
            if (Approximate_Distance(city1_x, city1_y, city2_x, city2_y) >= 11)
                continue;
            path_length = Get_Wrapped_Line_Path(city1_x, city1_y, city2_x, city2_y, path_xs, path_ys, 60);
            blocked = 0;
            /* the path's last square is the second city's */
            for (step = 0; step < path_length - 1 && blocked == 0; step++) {
                x = path_xs[step];
                y = path_ys[step];
                if (square_terrain[plane][y][x] >= 2 && square_terrain[plane][y][x] <= 0xA1)
                    blocked = 1;
                if (square_terrain[plane][y][x] == 0)
                    blocked = 1;
                if (square_terrain[plane][y][x] >= 0xD9 && square_terrain[plane][y][x] <= 0xE8)
                    blocked = 1;
                if (square_terrain[plane][y][x] >= 0x1C4 && square_terrain[plane][y][x] <= 0x259)
                    blocked = 1;
            }
            if (blocked != 0)
                continue;
            for (step = 0; step < path_length - 1; step++) {
                x = path_xs[step];
                y = path_ys[step];
                /* written out in full: |= compiles differently */
                square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_ROAD;
                if (plane == 1)
                    square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_ENCHANTED_ROAD;
            }
        }
    }

    for (city = 0; city < city_count; city++) {
        square_flags[city_list[city].plane][city_list[city].y][city_list[city].x] = square_flags[city_list[city].plane][city_list[city].y][city_list[city].x] | SQUARE_ROAD;
        /* BUG: x and y still hold the last path square looked at, not the city's square: on Myrror the
           cities' squares keep a plain road, not an enchanted one, and that path square gets the
           enchantment instead (or, if no path was looked at, x 60 and y 40, past the end of Myrror's flags) */
        if (plane == 1)
            square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_ENCHANTED_ROAD;
    }
}

/* Builds the plane's two 12 x 8 block-exit maps of the kind Find_Block_Route searches: walking_block_exits from
   the walking costs (square_movement_costs layer 1), sailing_block_exits from the sailing costs (layer 5), 96
   bytes a plane. The game saves and loads them, but nothing uses them. */
void far Build_Plane_Block_Exits(int plane)
{
    Map_EMM_Data();     /* square_movement_costs lies in expanded memory */
    Build_Block_Exits((unsigned char far *)square_movement_costs[plane][1], (unsigned char far *)(walking_block_exits + plane * 96));
    Build_Block_Exits((unsigned char far *)square_movement_costs[plane][5], (unsigned char far *)(sailing_block_exits + plane * 96));
}

/* Clears the plane's terrain specials and square_flags, then picks a random square near every 4th
   (Arcanus) or 3rd (Myrror) row and column; one holding no lair, tower or city, if Grasslands or (half
   the time) Forest, becomes Mountain, Hills or Swamp, and gets the terrain special of its terrain:
   Wild Game (0x40) in Forest, Nightshade (0x80) in Swamp, ores and crystals by Random_Mountain_Terrain_Special, Random_Hills_Terrain_Special
   and Random_Desert_Terrain_Special in Mountain, Hills and Desert. */
void far Place_Terrain_Specials(int plane)
{
    int i;
    int grid_x;
    int grid_y;
    int on_site;
    int on_city;
    int spacing;
    int x, y;

    for (y = 0; y < 40; y++)
        for (x = 0; x < 60; x++) {
            square_terrain_specials[plane][y][x] = 0;
            square_flags[plane][y][x] = 0;
        }
    if (plane == 0)
        spacing = 4;
    else
        spacing = 3;
    for (grid_y = 0; grid_y < 40; grid_y += spacing)
        for (grid_x = 0; grid_x < 60; grid_x += spacing) {
            /* a quirk of the original: the square may lie past the map's bottom or east edge */
            y = grid_y + Roll_Die(spacing * 2);
            x = grid_x + Roll_Die(spacing * 2);
            on_city = 0;
            on_site = 0;
            for (i = 0; i < 102; i++)
                if (lair_sites[i].plane == plane && lair_sites[i].x == x && lair_sites[i].y == y)
                    on_site = 1;
            for (i = 0; i < 6; i++)
                if (tower_sites[i].x == x && tower_sites[i].y == y)
                    on_site = 1;
            for (i = 0; i < city_count; i++)
                if (city_list[i].plane == plane && city_list[i].x == x && city_list[i].y == y)
                    on_city = 1;
            /* BUG: || where && was meant makes the edge test always true, so specials, with the Mountain,
               Hills or Swamp they bring, land by the map's edges and on the squares picked past them:
               past the east edge, the next row's west end; past Arcanus's bottom, Myrror's top rows,
               given Arcanus tiles; past Myrror's, the bytes after its maps, so a special may land in the
               square flags of Arcanus's top rows */
            if (square_terrain_specials[plane][y][x] == 0 && on_city == 0 && on_site == 0
                && (y > 2 || y < 38 || x > 2 || x < 58)) {
                if (Is_Grasslands_Square(x, y, plane) == 1
                    || (Is_Forest_Square(x, y, plane) == 1 && Roll_Die(2) == 1)) {
                    switch (Roll_Die(7)) {
                    case 1:
                        square_terrain[plane][y][x] = 0xA4;  /* Mountain */
                        break;
                    case 2:
                        square_terrain[plane][y][x] = 0xA4;
                        break;
                    case 3:
                        square_terrain[plane][y][x] = 0xA4;
                        break;
                    case 4:
                        square_terrain[plane][y][x] = 0xAB;  /* Hills */
                        break;
                    case 5:
                        square_terrain[plane][y][x] = 0xAB;
                        break;
                    case 6:
                        square_terrain[plane][y][x] = 0xAB;
                        break;
                    case 7:
                        square_terrain[plane][y][x] = 0xA6;  /* Swamp */
                        break;
                    }
                }
                if (Is_Forest_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = 0x40;
                if (Is_Mountain_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = Random_Mountain_Terrain_Special(plane);
                if (Is_Hills_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = Random_Hills_Terrain_Special(plane);
                if (Is_Swamp_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = 0x80;
                if (Is_Desert_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = Random_Desert_Terrain_Special(plane);
            }
        }
}

/* Rolls the terrain special for a Desert square, Arcanus (plane 0) rolling 1-9, Myrror 6-10:
   5 Gems, 8 Quork Crystals, 9 Crysx Crystals. */
int far Random_Desert_Terrain_Special(int plane)
{
    int special = 0;
    int roll;

    if (plane == 0)
        roll = Roll_Die(9);
    else
        roll = Roll_Die(5) + 5;
    switch (roll) {
    case 1: case 2: case 3: case 4: case 5: case 6:
        special = 5;    /* Gems */
        break;
    case 7: case 8: case 9:
        special = 8;    /* Quork Crystals */
        break;
    case 10:
        special = 9;    /* Crysx Crystals */
        break;
    }
    return special;
}

/* Rolls the terrain special for a Hills square, Arcanus (plane 0) rolling 1-18, Myrror 11-20:
   1 Iron Ore, 2 Coal, 3 Silver Ore, 4 Gold Ore, 6 Mithril Ore, 7 Adamantium Ore. */
int far Random_Hills_Terrain_Special(int plane)
{
    int special = 0;
    int roll;
    if (plane == 0)
        roll = Roll_Die(18);
    else
        roll = Roll_Die(10) + 10;
    /* the gotos are the original's: merged case labels compile without their jumps */
    switch (roll) {
    case 1: case 2: case 3: case 4: case 5:
    iron_ore:
        special = 1; break;
    case 6: case 7: case 8: goto silver_ore;
    case 9: case 10: goto coal;
    case 11: goto iron_ore;
    case 12:
    coal:
        special = 2; break;
    case 13:
    silver_ore:
        special = 3; break;
    case 14: case 15: case 16: case 17:
        special = 4; break;
    case 18: case 19:
        special = 6; break;
    case 20:
        special = 7; break;
    }
    return special;
}

/* Rolls the terrain special for a Mountain square, Arcanus (plane 0) rolling 1-18, Myrror 11-20:
   1 Iron Ore, 2 Coal, 3 Silver Ore, 4 Gold Ore, 6 Mithril Ore, 7 Adamantium Ore. */
int far Random_Mountain_Terrain_Special(int plane)
{
    int special = 0;
    int roll;
    if (plane == 0)
        roll = Roll_Die(18);
    else
        roll = Roll_Die(10) + 10;
    /* the gotos are the original's: merged case labels compile without their jumps */
    switch (roll) {
    case 1: case 2: case 3:
    iron_ore:
        special = 1; break;
    case 4: case 5: goto silver_ore;
    case 6: case 7: case 8: case 9: goto coal;
    case 10: goto gold_ore;
    case 11: goto iron_ore;
    case 12:
    silver_ore:
        special = 3; break;
    case 13:
    coal:
        special = 2; break;
    case 14: case 15:
    gold_ore:
        special = 4; break;
    case 16: case 17: case 18:
        special = 6; break;
    case 19: case 20:
        special = 7; break;
    }
    return special;
}

/* Leaves both planes unexplored but round the human player's fortress: its square and the 4 beside
   it explored whole (15), the 4 diagonal squares and the ring beyond them in part (1-14), a rounded patch. */
void far Explore_Starting_Area(void)
{
    register int x, y;
    int plane, dx;
    for (plane = 0; plane < 2; plane++)
        for (y = 0; y < 40; y++)
            for (x = 0; x < 60; x++)
                square_explored[plane][y][x] = 0;
    plane = wizard_fortresses[0].plane;
    x = wizard_fortresses[0].x;
    y = wizard_fortresses[0].y;
    for (dx = -1; dx <= 1; dx++)
        Set_Square_Explored(plane, x + dx, y, 15);
    for (dx = -1; dx <= 1; dx++)
        Set_Square_Explored(plane, x + dx, y - 1, 15);
    for (dx = -1; dx <= 1; dx++)
        Set_Square_Explored(plane, x + dx, y + 1, 15);
    Set_Square_Explored(plane, x - 1, y - 2, 8);
    Set_Square_Explored(plane, x, y - 2, 9);
    Set_Square_Explored(plane, x + 1, y - 2, 1);
    Set_Square_Explored(plane, x - 1, y + 2, 4);
    Set_Square_Explored(plane, x, y + 2, 6);
    Set_Square_Explored(plane, x + 1, y + 2, 2);
    Set_Square_Explored(plane, x - 2, y - 1, 8);
    Set_Square_Explored(plane, x - 2, y, 12);
    Set_Square_Explored(plane, x - 2, y + 1, 4);
    Set_Square_Explored(plane, x + 2, y - 1, 1);
    Set_Square_Explored(plane, x + 2, y + 1, 2);
    Set_Square_Explored(plane, x + 2, y, 3);
    Set_Square_Explored(plane, x - 1, y - 1, 13);
    Set_Square_Explored(plane, x - 1, y + 1, 14);
    Set_Square_Explored(plane, x + 1, y + 1, 7);
    Set_Square_Explored(plane, x + 1, y - 1, 11);
}

/* Sets square (x, y)'s square_explored value (0 unexplored, 15 explored, 1-14 in part) if the square
   is on the map. */
void far Set_Square_Explored(int plane, int x, int y, int explored)
{
    if (x >= 0 && x < 60 && y >= 0 && y < 40)
        square_explored[plane][y][x] = explored;
}

/* Fills the plane's 6 square_movement_costs layers from each square's terrain_move_costs (TERRSTAT)
   record; a road square costs 1 to move on Arcanus, 0 on Myrror (enchanted), and cannot be sailed (-1). */
void far Set_Square_Movement_Costs(int plane)
{
    int y;
    int tile;
    register int x;

    Map_EMM_Data();     /* square_movement_costs lies in expanded memory */
    for (y = 0; y < 40; y++) {
        for (x = 0; x < 60; x++) {
            tile = square_terrain[plane][y][x];
            square_movement_costs[plane][1][y][x] = terrain_move_costs[tile].walking_cost;
            square_movement_costs[plane][0][y][x] = terrain_move_costs[tile].f_0;
            square_movement_costs[plane][2][y][x] = terrain_move_costs[tile].forester_cost;
            square_movement_costs[plane][3][y][x] = terrain_move_costs[tile].mountaineer_cost;
            square_movement_costs[plane][4][y][x] = terrain_move_costs[tile].swimming_cost;
            square_movement_costs[plane][5][y][x] = terrain_move_costs[tile].sailing_cost;
            if (square_flags[plane][y][x] & 8) {  /* road */
                if (plane == 0) {
                    square_movement_costs[plane][1][y][x] = 1;
                    square_movement_costs[plane][0][y][x] = 1;
                    square_movement_costs[plane][2][y][x] = 1;
                    square_movement_costs[plane][3][y][x] = 1;
                    square_movement_costs[plane][4][y][x] = 1;
                } else {
                    square_movement_costs[plane][1][y][x] = 0;
                    square_movement_costs[plane][0][y][x] = 0;
                    square_movement_costs[plane][2][y][x] = 0;
                    square_movement_costs[plane][3][y][x] = 0;
                    square_movement_costs[plane][4][y][x] = 0;
                }
                square_movement_costs[plane][5][y][x] = -1;
            }
        }
    }
}

/* Returns 1 if the square is one of the shore tiles 0x62-0xA1, else 0; Try_Lay_River lays no river
   that ends beside one. */
int far Square_Is_Shore_Range_1(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile >= 0x62 && tile <= 0xA1)
        return 1;
    return 0;
}

/* Fills the "Building The Worlds..." box's progress bar (x 90-225, y 89-94) to percent of its
   width, at most all of it, and shows it. Draws nothing for 0 and returns 0; else returns nothing. */
int far Draw_Building_Worlds_Progress(int percent)
{
    int bar_width;

    Set_Draw_To_Back_Page();
    if (percent == 0)
        return 0;
    if (percent >= 100) {
        VGA_Fill_Rectangle(90, 89, 225, 94, 0xAC);
    } else {
        bar_width = (percent * 136) / 100;
        VGA_Fill_Rectangle(90, 89, 90 + bar_width, 94, 0xAC);
    }
    Draw_Controls_And_Flip();
}

/* Adds a unit of unit_type at square (x, y) of the plane for the owner, with magic weapons if the owner
   has Alchemy. With a home city (home_city >= 0), a Fighters Guild there makes it Regular and a War
   College Veteran, Warlord one level more (but see the BUG below). Returns 0
   for unit type 0, else nothing. */
int far Create_Unit(int unit_type, int owner, int x, int y, int plane, int home_city)
{
    int city_idx;  /* never set: see the BUG below */

    if (unit_type == 0) {
        return 0;
    }
    unit_list[unit_count].x = x;
    unit_list[unit_count].y = y;
    unit_list[unit_count].plane = plane;
    unit_list[unit_count].owner = owner;
    unit_list[unit_count].movement = magic_exe_unit_types[unit_type].movement;
    unit_list[unit_count].unit_type = unit_type;
    unit_list[unit_count].hero_idx = -1;
    unit_list[unit_count].finished = 0;
    unit_list[unit_count].moves = magic_exe_unit_types[unit_type].movement;
    unit_list[unit_count].scouting = magic_exe_unit_types[unit_type].scouting;
    unit_list[unit_count].dest_x = 0;
    unit_list[unit_count].dest_y = 0;
    unit_list[unit_count].order = 0;
    unit_list[unit_count].level = 0;
    unit_list[unit_count].experience = 0;
    unit_list[unit_count].damage = 0;
    unit_list[unit_count].draw_priority = 0;
    unit_list[unit_count].enchantments = 0;
    unit_list[unit_count].move_blocked = 0;
    unit_list[unit_count].road_turns_left = -1;
    unit_list[unit_count].mutations = 0;
    if (wizard_records[owner].alchemy != 0) {
        unit_list[unit_count].mutations = 1;
    }
    if (home_city >= 0) {
        /* BUG: city_idx, never set, where home_city was meant: whether a wizard's starting units and a
           neutral city's garrison start Regular or Veteran goes by whatever city its stray value names,
           not by their own city's Fighters Guild and War College */
        if (city_list[city_idx].buildings[5] > 0) {  /* Fighters Guild: Regular */
            unit_list[unit_count].experience = magic_exe_level_experience[1];
            unit_list[unit_count].level = 1;
        }
        if (city_list[city_idx].buildings[7] > 0) {  /* War College: Veteran */
            unit_list[unit_count].experience = magic_exe_level_experience[2];
            unit_list[unit_count].level = 2;
        }
        if (unit_list[unit_count].level > 3) {
            unit_list[unit_count].experience = magic_exe_level_experience[3];
            unit_list[unit_count].level = 3;
        }
        if (wizard_records[owner].warlord > 0) {
            unit_list[unit_count].level = unit_list[unit_count].level + 1;
        }
    }
    unit_count++;
}

/* Turns about one in five open Ocean squares of both planes (tile 0, or 0x2FA) into the other open
   Ocean tile (0x259, or 0x2FA + 0x259). */
void far Vary_Ocean_Squares(void)
{
    register int plane, y;
    int x;

    /* LATENT BUG: <= takes in one row and one column past the map's edges. The extra column is the next
       row's first square and Arcanus's extra row is Myrror's first, which only get a second roll;
       Myrror's extra row lies past its maps, where words of 0 or 0x2FA, in the next block's header and
       the walking block-exit map walking_block_exits, may change, but nothing reads that map */
    for (plane = 0; plane < 2; plane++)
        for (y = 0; y <= 40; y++)
            for (x = 0; x <= 60; x++) {
                if (square_terrain[plane][y][x] == 0 && Roll_Die(5) == 1)
                    square_terrain[plane][y][x] = 0x259;
                if (square_terrain[plane][y][x] == 0x2FA && Roll_Die(5) == 1)
                    square_terrain[plane][y][x] = 0x553;
            }
}

/*
 * Square_Is_Ocean_Or_Shore: returns 1 if square (x, y) on plane is ocean or shore: its square_terrain tile, mod
 * 0x2FA (one plane's tiles), in 0-0xA1, 0xC5-0xE8, 0x1C4-0x1D3 or 0x1D9-0x259, but not tile 1.
 */
int far Square_Is_Ocean_Or_Shore(int x, int y, int plane)
{
    register int tile;

    tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 1)
        return 0;
    if (tile < 0xA2)
        return 1;
    if (tile > 0xC4 && tile < 0xE9)
        return 1;
    if (tile > 0x1C3 && tile < 0x1D4)
        return 1;
    if (tile > 0x1D8 && tile < 0x25A)
        return 1;
    return 0;
}

/* Returns 1 if one of the 30 nodes stands on square (x, y) of the plane, else 0. */
int far Node_At_Square(int x, int y, int plane)
{
    register int i;
    for (i = 0; i < 30; i++)
        if (magic_nodes[i].x == x && magic_nodes[i].y == y && magic_nodes[i].plane == plane)
            return 1;
    return 0;
}

/* Returns 1 if one of the 6 towers, which stand on both planes, is on square (x, y), else 0. */
int far Tower_At_Square(int x, int y)
{
    register int i;
    for (i = 0; i < 6; i++)
        if (tower_sites[i].x == x && tower_sites[i].y == y)
            return 1;
    return 0;
}

/* Returns 1 if the square is Forest (tiles 0xA3, 0xB7, 0xB8), else 0; unlike Square_Is_Forest, a
   Nature node does not count. */
int far Is_Forest_Square(int x, int y, int plane)
{
    register int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA3 || tile == 0xB7 || tile == 0xB8)
        return 1;
    return 0;
}

/* Returns 1 if the square is a river (tiles 0xB9-0xC5, 0xE9-0x102, 0x1D4-0x1D8: Square_Is_River's and
   0xC5) or 1000, which Try_Lay_River marks a new river's squares with; else 0. */
int far Is_River_Square(int x, int y, int plane)
{
    register int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile > 0xB8 && tile < 0xC6)
        return 1;
    if (tile > 0xE8 && tile < 0x103)
        return 1;
    if (tile > 0x1D3 && tile < 0x1D9)
        return 1;
    if (tile == 0x3E8)
        return 1;
    return 0;
}

/* Returns 1 if the square is one of the ocean or shore tiles 0xC9-0xE8, 0x1C4-0x1D3 or 0x1D9-0x258,
   else 0; no routine calls it. */
int far Unused_Shore_Test(int x, int y, int plane)
{
    register int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile > 0xC8 && tile < 0xE9)
        return 1;
    if (tile > 0x1C3 && tile < 0x1D4)
        return 1;
    if (tile > 0x1D8 && tile < 0x259)
        return 1;
    return 0;
}

/* Returns 1 if the square is one of the ocean or shore tiles 2-0xA1, 0xC9-0xE8, 0x1C4-0x1D3 or
   0x1D9-0x258 (Square_Is_Ocean_Or_Shore's less 0, 0xC5-0xC8 and 0x259), else 0; no routine calls it. */
int far Unused_Ocean_Or_Shore_Test(int x, int y, int plane)
{
    register int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile > 1 && tile < 0xA2)
        return 1;
    if (tile > 0xC8 && tile < 0xE9)
        return 1;
    if (tile > 0x1C3 && tile < 0x1D4)
        return 1;
    if (tile > 0x1D8 && tile < 0x259)
        return 1;
    return 0;
}

/* Returns 1 if the square is Mountain (tiles 0xA4, 0x103-0x112), else 0; unlike Square_Is_Mountain,
   a Chaos node or Volcano does not count. */
int far Is_Mountain_Square(int x, int y, int plane)
{
    register int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA4 || (tile > 0x102 && tile < 0x113))
        return 1;
    return 0;
}

/* Returns 1 if the square is Hills (tiles 0xAB, 0x113-0x123), else 0. */
int far Is_Hills_Square(int x, int y, int plane)
{
    register int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xAB || (tile > 0x112 && tile < 0x124))
        return 1;
    return 0;
}

/* Returns 1 if the square is Swamp (tiles 0xA6, 0xB1, 0xB2), else 0. */
int far Is_Swamp_Square(int x, int y, int plane)
{
    register int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xB1 || tile == 0xB2 || tile == 0xA6)
        return 1;
    return 0;
}

/* Returns 1 if the square is Desert (tiles 0xA5, 0xAE-0xB0, 0x124-0x1C3), else 0. */
int far Is_Desert_Square(int x, int y, int plane)
{
    register int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA5 || tile == 0xAE || tile == 0xAF || tile == 0xB0 || (tile > 0x123 && tile < 0x1C4))
        return 1;
    return 0;
}

/* Returns 1 if the square is Grasslands (tiles 0xA2, 0xAC, 0xAD, 0xB4, and 1), else 0; unlike
   Square_Is_Grasslands, a Sorcery node does not count. */
int far Is_Grasslands_Square(int x, int y, int plane)
{
    register int tile = square_terrain[plane][y][x] % 0x2FA;
    if (tile == 0xA2 || tile == 0xAC || tile == 0xAD || tile == 0xB4 || tile == 1)
        return 1;
    return 0;
}

/* The square's food in halves, by its terrain: 3 Grasslands, 1 Forest, Hills and shore, 4 rivers (and
   the shore tiles 0xC5-0xE8 among them) and Sorcery and Nature nodes, 0 open Ocean and the rest. */
int far Square_Food_In_Halves(int x, int y, int plane)
{
    int half_food;
    int tile;
    half_food = 0;
    tile = square_terrain[plane][y][x];
    if (tile == 0)
        return 0;
    if (tile >= 0x259)       /* open Ocean, Tundra */
        return 0;
    else if (tile == 1)
        half_food = 3;
    else if (tile < 0xA2)    /* shore */
        half_food = 1;
    else if (tile > 0x1D8)   /* shore */
        half_food = 1;
    else if (tile > 0x1D3)   /* river */
        half_food = 4;
    else if (tile > 0x1C3)   /* shore */
        half_food = 1;
    else if (tile > 0x123)   /* Desert */
        return 0;
    else if (tile > 0x112)   /* Hills */
        half_food = 1;
    else if (tile > 0x102)   /* Mountain */
        return 0;
    else if (tile > 0xB8)    /* river, and shore 0xC5-0xE8 */
        half_food = 4;
    else switch (tile) {
    case 0xA2: case 0xAC: case 0xAD: case 0xB4:  /* Grasslands */
        half_food = 3;
        break;
    case 0xA3: case 0xB7: case 0xB8:  /* Forest */
        half_food = 1;
        break;
    case 0xA4:  /* Mountain */
        half_food = 0;
        break;
    case 0xA5: case 0xAE: case 0xAF: case 0xB0:  /* Desert */
        half_food = 0;
        break;
    case 0xA6: case 0xB1: case 0xB2:  /* Swamp */
        half_food = 0;
        break;
    case 0xA7: case 0xB5: case 0xB6:  /* Tundra */
        half_food = 0;
        break;
    case 0xA8:  /* Sorcery node */
        half_food = 4;
        break;
    case 0xA9:  /* Nature node */
        half_food = 4;
        break;
    case 0xAA:  /* Chaos node */
        half_food = 0;
        break;
    case 0xB3:  /* Volcano */
        half_food = 0;
        break;
    case 0xAB:  /* Hills */
        half_food = 1;
        break;
    }
    return half_food;
}

/* Food of the city area around square (x, y) of the plane, in whole units: Square_Food_In_Halves gives each
   square's food in halves (Grasslands 3, Forest 1, River 4). Rates a wizard's fortress site. */
int far Get_City_Area_Food(int x, int y, int plane)
{
    int num_squares, xs[25], ys[25];
    register int half_food, i;
    num_squares = Get_City_Area_Squares(x, y, plane, xs, ys);
    half_food = 0;
    for (i = 0; i < num_squares; i++)
        half_food += Square_Food_In_Halves(xs[i], ys[i], plane);
    return half_food / 2;
}

/* Fills xs/ys with the squares of a city area around (x, y): the 5 by 5 squares without their
   corners, wrapping east-west and dropping rows off the map; returns how many (21 at most). */
int far Get_City_Area_Squares(int x, int y, int unused_plane, int *xs, int *ys)
{
    int first_dx, last_dx, row;
    register int num_squares, dx, dy, col;
    num_squares = 0;
    for (dy = -2; dy <= 2; dy++) {
        row = y + dy;
        if (row >= 0 && row < 40) {
            first_dx = -2;
            last_dx = 2;
            if (dy == -2 || dy == 2) {
                first_dx = -1;
                last_dx = 1;
            }
            for (dx = first_dx; dx <= last_dx; dx++) {
                col = x + dx;
                if (col < 0) col += 60;
                if (col >= 60) col -= 60;
                xs[num_squares] = col;
                ys[num_squares] = row;
                num_squares++;
            }
        }
    }
    return num_squares;
}

/* An empty routine, called from nowhere. */
void far Unused_City_Area_Stub(void)
{
}


/*
 * Making the worlds of a new game: each plane's land, climate, rivers and tiles, its nodes, towers,
 * lairs and terrain specials, the wizards' fortresses, and the neutral cities with their roads; and
 * tests of the terrain of a square.
 */
#include "GLOBALS.H"
int landmass_races[200]; /* race of each square_landmass number, for neutral cities */
int next_landmass; /* square_landmass number the next new landmass gets */
char unused_M9042[10];
int map_direction_dx[5] = { 0, -1, 0, 1, 0 }; /* square x step of each DIRECTION_ */
int map_direction_dy[5] = { 1, 0, -1, 0, 0 }; /* square y step of the same directions */
/* the direction opposite each direction */
int opposite_direction[4] = { DIRECTION_NORTH, DIRECTION_EAST, DIRECTION_SOUTH, DIRECTION_WEST };
int scatter_direction_dx[5] = { 0, -1, 0, 1, 0 }; /* square x step of each DIRECTION_ */
int scatter_direction_dy[5] = { 1, 0, -1, 0, 0 }; /* square y step of the same directions */
struct Mouse_Region building_worlds_mouse_region = { CURSOR_WAIT, 0, 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1 };

/* Makes the computer wizards and their spells, then builds Arcanus and Myrror for a new game behind
   the "Building The Worlds..." progress bar: land, terrain, nodes, towers, lairs, fortresses,
   cities, rivers and movement, and explores the human player's starting area. */
void far Build_The_Worlds(void)
{
    int pass, tries;

    building_data =
        Segment_To_Far_Pointer(Load_LBX_Records("BUILDDAT", 0, 0, NUM_BUILDINGS, sizeof(struct Building_Type)));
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
    Clear_Landmasses(PLANE_ARCANUS);
    Draw_Building_Worlds_Progress(10);
    Clear_Landmasses(PLANE_MYRROR);
    Draw_Building_Worlds_Progress(15);
    Raise_Land(PLANE_ARCANUS);
    Draw_Building_Worlds_Progress(20);
    Raise_Land(PLANE_MYRROR);
    Draw_Building_Worlds_Progress(25);
    Set_Terrain_By_Land_Height(PLANE_ARCANUS);
    Draw_Building_Worlds_Progress(30);
    Set_Terrain_By_Land_Height(PLANE_MYRROR);
    Draw_Building_Worlds_Progress(35);
    Add_Tundra_Desert_And_Swamp(PLANE_ARCANUS);
    Draw_Building_Worlds_Progress(40);
    Add_Tundra_Desert_And_Swamp(PLANE_MYRROR);
    Draw_Building_Worlds_Progress(45);
    Place_Nodes();
    Draw_Building_Worlds_Progress(50);
    Balance_Node_Realms(PLANE_ARCANUS);
    Balance_Node_Realms(PLANE_MYRROR);
    Draw_Building_Worlds_Progress(55);
    Place_Towers();
    Draw_Building_Worlds_Progress(60);
    Add_Land_Around_Island_Sites(PLANE_ARCANUS);
    Add_Land_Around_Island_Sites(PLANE_MYRROR);
    Generate_Lairs();
    Draw_Building_Worlds_Progress(65);
    unit_count = 0;
    Place_Fortresses_And_Capitals();
    Draw_Building_Worlds_Progress(70);
    Place_Neutral_Cities(PLANE_ARCANUS);
    Place_Neutral_Cities(PLANE_MYRROR);
    Draw_Building_Worlds_Progress(75);
    Place_Terrain_Specials(PLANE_ARCANUS);
    Place_Terrain_Specials(PLANE_MYRROR);
    Build_Neutral_City_Roads(PLANE_ARCANUS);
    Build_Neutral_City_Roads(PLANE_MYRROR);
    Draw_Building_Worlds_Progress(80);
    Fit_Shore_Mountain_Tundra_Hills();
    Draw_Building_Worlds_Progress(85);
    /* up to 10 rivers on each plane, each given about 2000 tries */
    for (pass = 0; pass < 10; pass++) {
        for (tries = 0; Try_Lay_River(PLANE_ARCANUS) == 0 && tries < 2000; tries++)
            ;
        for (tries = 0; Try_Lay_River(PLANE_MYRROR) == 0 && tries < 2000; tries++)
            ;
    }
    Set_River_And_Mouth_Tiles(PLANE_ARCANUS);
    Set_River_And_Mouth_Tiles(PLANE_MYRROR);
    Fit_Desert_Tiles();
    Draw_Building_Worlds_Progress(85);
    Vary_Terrain_Tiles();
    Set_Square_Movement_Costs(PLANE_ARCANUS);
    Set_Square_Movement_Costs(PLANE_MYRROR);
    Draw_Building_Worlds_Progress(90);
    Build_Plane_Block_Exits(PLANE_ARCANUS);
    Build_Plane_Block_Exits(PLANE_MYRROR);
    Draw_Building_Worlds_Progress(95);
    Explore_Starting_Area();
    Vary_Ocean_Squares();
    Set_Lair_Starting_Guard_Counts();
}

/* by Lair_Site type */
char *unused_lair_type_names[11] = { "tower", "chaos node", "nature node", "sorcery node",
    "mysterious cave", "dungeon", "ancient temple", "abandoned keep", "monster lair", "ancient ruins",
    "fallen temple" };
int river_tiles[16][4] = { /* 4 river tiles for each mask of river or water neighbors (SIDE_ constants) */
    { TERRAIN_GRASSLANDS, TERRAIN_GRASSLANDS, TERRAIN_GRASSLANDS, TERRAIN_GRASSLANDS },
    { 0xBB, 0xBB, 0xBB, 0xBB }, { 0xBC, 0xBC, 0xBC, 0xBC }, { 0xBD, 0xC1, 0xE9, 0xBD },
    { 0xB9, 0xB9, 0xB9, 0xB9 }, { 0xED, 0xEE, 0xEF, 0xED }, { 0xBF, 0xC3, 0xEB, 0xBF }, { 0xFB, 0xFC, 0xFD, 0xFE },
    { 0xBA, 0xBA, 0xBA, 0xBA }, { 0xC0, 0xC4, 0xEC, 0xC0 }, { 0xF0, 0xF1, 0xF2, 0xF0 }, { 0xF3, 0xF4, 0xF5, 0xF6 },
    { 0xBE, 0xC2, 0xEA, 0xBE }, { 0xFF, 0x100, 0x101, 0x102 }, { 0xF7, 0xF8, 0xF9, 0xFA },
    { 0x1D4, 0x1D5, 0x1D6, 0x1D7 }
};

/* Copies each lair's two guard counts (low 4 bits, the guards left) into their high 4 bits, the
   counts at the start. */
void far Set_Lair_Starting_Guard_Counts(void)
{
    int i;

    for (i = 0; i < NUM_LAIR_SITES; i++) {
        lair_sites[i].guard1_count += lair_sites[i].guard1_count << 4;
        lair_sites[i].guard2_count += lair_sites[i].guard2_count << 4;
    }
}

/* Gives a node or tower standing alone in the sea (Ocean or Shore on all four sides), two times in
   three, 2-9 tries at turning a random square beside it into Grasslands, so that it stands on land. */
void far Add_Land_Around_Island_Sites(int plane)
{
    int x, y;
    int tile, i, on_tower, num_tries, dx, dy, add_land, neighbor;

    for (y = 1; y < MAP_HEIGHT - 1; y++) {
        for (x = 1; x < MAP_WIDTH - 1; x++) {
            tile = square_terrain[plane][y][x];
            on_tower = 0;
            for (i = 0; i < NUM_TOWERS; i++)
                if (tower_sites[i].y == y && tower_sites[i].x == x)
                    on_tower = 1;
            if (tile == TERRAIN_SORCERY_NODE || tile == TERRAIN_NATURE_NODE || tile == TERRAIN_CHAOS_NODE
                || on_tower == 1) {  /* a node or a tower */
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
                            /* BUG: the land added around a lone node or tower only ever grows east,
                               south or southwest of it, never north, west or southeast. neighbor is
                               dx + dy * 3 + 1 where dx + dy * 3 + 5 was meant, so only cases 2 (east),
                               3 (southwest, when a square beyond it is land), 4 (south) and 5 (southeast,
                               never turned) are reached. Fixed in CP 1.60. */
                            neighbor = dx + dy * 3 + 1;
                            add_land = 0;
                            switch (neighbor) {
                            case 1:
                                if (square_terrain[plane][y + dy + 1][x + dx] != TERRAIN_OCEAN
                                    || square_terrain[plane][y + dy][x + dx + 1] != TERRAIN_OCEAN)
                                    add_land = 1;
                                else
                                    add_land = 0;
                                break;
                            case 2:
                                add_land = 1;
                                break;
                            case 3:
                                if (square_terrain[plane][y + dy + 1][x + dx] != TERRAIN_OCEAN
                                    || square_terrain[plane][y + dy][x + dx - 1] != TERRAIN_OCEAN)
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
                                if (square_terrain[plane][y + dy - 1][x + dx] != TERRAIN_OCEAN
                                    || square_terrain[plane][y + dy][x + dx + 1] != TERRAIN_OCEAN)
                                    add_land = 1;
                                else
                                    add_land = 0;
                                break;
                            case 8:
                                add_land = 1;
                                break;
                            case 9:
                                if (square_terrain[plane][y + dy - 1][x + dx] != TERRAIN_OCEAN
                                    || square_terrain[plane][y + dy][x + dx - 1] != TERRAIN_OCEAN)
                                    add_land = 1;
                                else
                                    add_land = 0;
                                break;
                            }
                            if (add_land == 1) {
                                Set_Square_Landmass(plane, x + dx, y + dy);
                                square_terrain[plane][y + dy][x + dx] = TERRAIN_GRASSLANDS;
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
    for (tower = 0; tower < NUM_TOWERS; tower++) {
    retry:
        /* BUG: the towers may stand closer than 10 squares from the first try, or their distance
           may never ease however long the search. tries is never set to 0, so it starts at
           whatever the stack holds: from more than 500 min_distance drops at once, and from a
           large negative number only after that many tries. */
        tries++;
        if (tries > 500) {
            tries = 450;
            min_distance--;
        }
        x = Roll_Die(54) + 2;
        y = Roll_Die(34) + 2;
        if (square_terrain[PLANE_ARCANUS][y][x] == TERRAIN_OCEAN && square_terrain[PLANE_MYRROR][y][x] == TERRAIN_OCEAN
            && Roll_Die(40) > 1)  /* Ocean on both */
            goto retry;
        for (i = 0; i < tower; i++)
            if (Wrapped_Distance(x, y, tower_sites[i].x, tower_sites[i].y, MAP_WIDTH) < min_distance)
                goto retry;
        for (i = 0; i < NUM_NODES; i++)
            if (Wrapped_Distance(x, y, magic_nodes[i].x, magic_nodes[i].y, MAP_WIDTH) < 4)
                goto retry;
        tower_sites[tower].x = x;
        tower_sites[tower].y = y;
        tower_sites[tower].owner = PLAYER_NONE;
        Set_Square_Landmass(PLANE_ARCANUS, x, y);
        Set_Square_Landmass(PLANE_MYRROR, x, y);
        square_terrain[PLANE_ARCANUS][y][x] = TERRAIN_GRASSLANDS;
        square_terrain[PLANE_MYRROR][y][x] = TERRAIN_GRASSLANDS;
    }
}

/* Places the wizards' fortresses on random land squares of each wizard's plane, with enough food
   round them and away from each other, nodes, towers and lairs (easing the distances after every
   1000 tries); then founds each player's capital there, of a random race for computer wizards
   (the plane's races, fewer on Hard and Impossible), and gives it its starting garrison. */
void far Place_Fortresses_And_Capitals(void)
{
    int k, unit_type;
    int wizard, num_on_plane[NUM_PLANES], plane, x, y, tries, blocked, player, min_fortress_distance,
        min_site_distance, food_tries;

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
    num_on_plane[PLANE_ARCANUS] = 0;
    num_on_plane[PLANE_MYRROR] = 0;
    food_tries = 0;
again:
    /* all six fortresses, the last one the neutral player's; after 500 squares short of food,
       each further one starts the fortresses over */
    for (wizard = 0; wizard < NUM_PLAYERS && tries < 1000; wizard++) {
    retry:
        tries++;
        plane = PLANE_ARCANUS;
        if (wizard_records[wizard].myrran != 0)
            plane = PLANE_MYRROR;
        x = Roll_Die(54) + 2;
        y = Roll_Die(34) + 2;
        blocked = 0;
        if (square_terrain[plane][y][x] == TERRAIN_OCEAN)
            blocked = 1;
        for (k = 0; k < wizard; k++)
            if (wizard_fortresses[k].plane == plane &&
                Wrapped_Distance(x, y, wizard_fortresses[k].x, wizard_fortresses[k].y, MAP_WIDTH)
                < min_fortress_distance)
                blocked = 1;
        for (k = 0; k < NUM_NODES; k++)
            if (magic_nodes[k].plane == plane &&
                Wrapped_Distance(x, y, magic_nodes[k].x, magic_nodes[k].y, MAP_WIDTH) < min_site_distance / 2)
                blocked = 1;
        for (k = 0; k < NUM_TOWERS; k++)
            if (Approximate_Distance(x, y, tower_sites[k].x, tower_sites[k].y) < min_site_distance / 2)
                blocked = 1;
        for (k = 0; k < NUM_LAIR_SITES; k++)
            if (lair_sites[k].plane == plane &&
                Wrapped_Distance(x, y, lair_sites[k].x, lair_sites[k].y, MAP_WIDTH) < min_site_distance / 2)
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
    /* the capitals; cities 0 on are those of players 0 on */
    for (player = 0; player < num_players; player++) {
        if (player == PLAYER_HUMAN) {
            city_list[city_count].race = starting_race;
        } else {
            if (wizard_records[player].myrran != 0) {
                switch (Roll_Die(5)) {
                case 1: city_list[city_count].race = RACE_BEASTMEN; break;
                case 2: city_list[city_count].race = RACE_DARK_ELF; break;
                case 3: city_list[city_count].race = RACE_DRACONIAN; break;
                case 4: city_list[city_count].race = RACE_DWARVEN; break;
                case 5: city_list[city_count].race = RACE_TROLL; break;
                }
            } else if (game_difficulty > DIFFICULTY_NORMAL) {
                switch (Roll_Die(5)) {
                case 1: city_list[city_count].race = RACE_KLACKON; break;
                case 2: city_list[city_count].race = RACE_HIGH_ELF; break;
                case 3: city_list[city_count].race = RACE_HALFLING; break;
                case 4: city_list[city_count].race = RACE_HIGH_MEN; break;
                case 5: city_list[city_count].race = RACE_NOMAD; break;
                }
            } else {
                switch (Roll_Die(9)) {
                case 1: city_list[city_count].race = RACE_BARBARIAN; break;
                case 2: city_list[city_count].race = RACE_GNOLL; break;
                case 3: city_list[city_count].race = RACE_HALFLING; break;
                case 4: city_list[city_count].race = RACE_HIGH_ELF; break;
                case 5: city_list[city_count].race = RACE_HIGH_MEN; break;
                case 6: city_list[city_count].race = RACE_KLACKON; break;
                case 7: city_list[city_count].race = RACE_LIZARDMAN; break;
                case 8: city_list[city_count].race = RACE_NOMAD; break;
                case 9: city_list[city_count].race = RACE_ORC; break;
                }
            }
            /* BUG: a computer wizard's High Elf capital is not kept to Forest, and a High Elf roll
               founds every capital anew with new races. The Forest test reads x, y and plane, the
               last fortress placed, not this player's, and its goto re-enters the fortress loop
               with wizard at 6, placing a seventh fortress past the six. Fixed in CP 1.60. */
            if (city_list[city_count].race == RACE_HIGH_ELF && Is_Forest_Square(x, y, plane) == 0)
                goto retry;
        }
        city_list[city_count].x = wizard_fortresses[player].x;
        city_list[city_count].y = wizard_fortresses[player].y;
        city_list[city_count].plane = wizard_fortresses[player].plane;
        city_list[city_count].owner = player;
        city_list[city_count].size = CITY_HAMLET;
        city_list[city_count].population = 4;
        city_list[city_count].num_buildings = 0;
        city_list[city_count].production_accumulated = 0;
        city_list[city_count].population_tens = 0;
        if (player == PLAYER_HUMAN)
            city_list[city_count].producing = BUILDING_HOUSING;
        else
            city_list[city_count].producing = PRODUCING_COMPUTER_CHOOSES;   /* the computer chooses */
        /* no city spells */
        city_list[city_count].city_spells[CITY_SPELL_WALL_OF_FIRE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_WALL_OF_DARKNESS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CHAOS_RIFT] = 0;
        city_list[city_count].city_spells[CITY_SPELL_DARK_RITUALS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_EVIL_PRESENCE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CURSED_LANDS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_PESTILENCE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CLOUD_OF_SHADOW] = 0;
        city_list[city_count].city_spells[CITY_SPELL_ALTAR_OF_BATTLE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_FAMINE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_FLYING_FORTRESS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_DEATH_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CHAOS_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_LIFE_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_SORCERY_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_NATURE_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_NATURES_EYE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_EARTH_GATE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_STREAM_OF_LIFE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_GAIAS_BLESSING] = 0;
        city_list[city_count].city_spells[CITY_SPELL_INSPIRATIONS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_PROSPERITY] = 0;
        city_list[city_count].city_spells[CITY_SPELL_ASTRAL_GATE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_HEAVENLY_LIGHT] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CONSECRATION] = 0;
        city_list[city_count].city_spells[CITY_SPELL_NIGHTSHADE] = 0;
        city_list[city_count].farmers = 3;
        for (k = 0; k < NUM_BUILDINGS; k++)
            city_list[city_count].buildings[k] = NOT_BUILT;
        city_list[city_count].buildings[BUILDING_NONE] = REPLACED;
        city_list[city_count].buildings[BUILDING_SMITHY] = BUILT;
        city_list[city_count].buildings[BUILDING_BARRACKS] = BUILT;
        city_list[city_count].buildings[BUILDING_BUILDERS_HALL] = BUILT;
        Pick_City_Name(city_list[city_count].race, city_list[city_count].name);
        city_count++;
    }
    /* each capital's garrison: one unit of its race's Spearmen and one of its Swordsmen; Dwarven
       capitals, the race having no Spearmen, two of Dwarven Swordsmen */
    for (player = 0; player < num_players; player++) {
        switch (city_list[player].race) {
        case RACE_BARBARIAN: unit_type = UNIT_BARBARIAN_SPEARMEN; break;
        case RACE_BEASTMEN: unit_type = UNIT_BEASTMEN_SPEARMEN; break;
        case RACE_DARK_ELF: unit_type = UNIT_DARK_ELF_SPEARMEN; break;
        case RACE_DRACONIAN: unit_type = UNIT_DRACONIAN_SPEARMEN; break;
        case RACE_DWARVEN: unit_type = UNIT_DWARVEN_SWORDSMEN; break;
        case RACE_GNOLL: unit_type = UNIT_GNOLL_SPEARMEN; break;
        case RACE_HALFLING: unit_type = UNIT_HALFLING_SPEARMEN; break;
        case RACE_HIGH_ELF: unit_type = UNIT_HIGH_ELF_SPEARMEN; break;
        case RACE_HIGH_MEN: unit_type = UNIT_HIGH_MEN_SPEARMEN; break;
        case RACE_KLACKON: unit_type = UNIT_KLACKON_SPEARMEN; break;
        case RACE_LIZARDMAN: unit_type = UNIT_LIZARDMAN_SPEARMEN; break;
        case RACE_NOMAD: unit_type = UNIT_NOMAD_SPEARMEN; break;
        case RACE_ORC: unit_type = UNIT_ORC_SPEARMEN; break;
        case RACE_TROLL: unit_type = UNIT_TROLL_SPEARMEN; break;
        }
        if (city_list[player].race != RACE_DWARVEN)
            Create_Unit(unit_type, player, city_list[player].x, city_list[player].y, city_list[player].plane, player);
    }
    for (player = 0; player < num_players; player++) {
        switch (city_list[player].race) {
        case RACE_BARBARIAN: unit_type = UNIT_BARBARIAN_SWORDSMEN; break;
        case RACE_BEASTMEN: unit_type = UNIT_BEASTMEN_SWORDSMEN; break;
        case RACE_DARK_ELF: unit_type = UNIT_DARK_ELF_SWORDSMEN; break;
        case RACE_DRACONIAN: unit_type = UNIT_DRACONIAN_SWORDSMEN; break;
        case RACE_DWARVEN: unit_type = UNIT_DWARVEN_SWORDSMEN; break;
        case RACE_GNOLL: unit_type = UNIT_GNOLL_SWORDSMEN; break;
        case RACE_HALFLING: unit_type = UNIT_HALFLING_SWORDSMEN; break;
        case RACE_HIGH_ELF: unit_type = UNIT_HIGH_ELF_SWORDSMEN; break;
        case RACE_HIGH_MEN: unit_type = UNIT_HIGH_MEN_SWORDSMEN; break;
        case RACE_KLACKON: unit_type = UNIT_KLACKON_SWORDSMEN; break;
        case RACE_LIZARDMAN: unit_type = UNIT_LIZARDMAN_SWORDSMEN; break;
        case RACE_NOMAD: unit_type = UNIT_NOMAD_SWORDSMEN; break;
        case RACE_ORC: unit_type = UNIT_ORC_SWORDSMEN; break;
        case RACE_TROLL: unit_type = UNIT_TROLL_SWORDSMEN; break;
        }
        if (city_list[player].race == RACE_DWARVEN)
            Create_Unit(unit_type, player, city_list[player].x, city_list[player].y, city_list[player].plane, player);
        Create_Unit(unit_type, player, city_list[player].x, city_list[player].y, city_list[player].plane, player);
    }
}

/* Clears the plane's square_landmass, no square yet on a landmass, and numbers the next one 1. */
void far Clear_Landmasses(int plane)
{
    int x, y;

    next_landmass = 1;
    for (y = 0; y < MAP_HEIGHT; y++)
        for (x = 0; x < MAP_WIDTH; x++)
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
    for (i = 0; i < NUM_NODES; i++) {
        if (magic_nodes[i].plane == plane) {
            switch (magic_nodes[i].type) {
            case NODE_SORCERY:
                num_sorcery++;
                break;
            case NODE_NATURE:
                num_nature++;
                break;
            case NODE_CHAOS:
                num_chaos++;
                break;
            }
        }
    }
    /* BUG: a plane with even one Sorcery node too many has Sorcery nodes turned until it has 6
       (Myrror 3) Chaos and 6 (3) Nature nodes. excess, the Sorcery nodes too many, is never
       counted down in the loops that count chaos_to_add and nature_to_add. */
    chaos_to_add = 0;
    nature_to_add = 0;
    if (plane == PLANE_ARCANUS) {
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
        node = Roll_Die(NUM_NODES) - 1;
        if (magic_nodes[node].plane == plane && magic_nodes[node].type == NODE_SORCERY) {
            magic_nodes[node].type = NODE_CHAOS;
            square_terrain[plane][magic_nodes[node].y][magic_nodes[node].x] = TERRAIN_CHAOS_NODE;
            Set_Square_Landmass(plane, magic_nodes[node].x, magic_nodes[node].y);
            chaos_to_add--;
        }
    }
    while (nature_to_add > 0) {
        node = Roll_Die(NUM_NODES) - 1;
        if (magic_nodes[node].plane == plane && magic_nodes[node].type == NODE_SORCERY) {
            magic_nodes[node].type = NODE_NATURE;
            square_terrain[plane][magic_nodes[node].y][magic_nodes[node].x] = TERRAIN_NATURE_NODE;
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
    int col;

    for (row = 2; row < 8; row++) {
        for (col = 0; col < MAP_WIDTH; col++) {
            if ((square_terrain[plane][row][col] == TERRAIN_GRASSLANDS
                || square_terrain[plane][row][col] == TERRAIN_FOREST)  /* Grasslands, Forest */
                && Roll_Die(8) + 2 >= row) {
                square_terrain[plane][row][col] = TERRAIN_TUNDRA;
            }
            if ((square_terrain[plane][39 - row][col] == TERRAIN_GRASSLANDS
                || square_terrain[plane][39 - row][col] == TERRAIN_FOREST)
                && Roll_Die(8) + 2 >= row) {
                square_terrain[plane][39 - row][col] = TERRAIN_TUNDRA;
            }
        }
    }
    /* Desert: from the center and the four squares beside it, a walk of 5-10 steps each */
    for (patch = 0; patch < 8; patch++) {
        x = Roll_Die(54) + 2;
        y = Roll_Die(24) + 8;
        if (square_terrain[plane][y][x] == TERRAIN_FOREST) {
            square_terrain[plane][y][x] = TERRAIN_DESERT;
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
                /* BUG: a Desert walk that leaves the map at its south edge goes on at its north
                   edge, laying Desert among the Tundra there, and the other way round. row wraps
                   by 40 like col by 60, though the map does not wrap north and south. Fixed in
                   CP 1.60. */
                if (col >= MAP_WIDTH) col = col - MAP_WIDTH;
                if (row >= MAP_HEIGHT) row = row - MAP_HEIGHT;
                if (col < 0) col = col + MAP_WIDTH;
                if (row < 0) row = row + MAP_HEIGHT;
                walk_x = col;
                walk_y = row;
                if (square_terrain[plane][walk_y][walk_x] != TERRAIN_OCEAN) {  /* any land */
                    square_terrain[plane][walk_y][walk_x] = TERRAIN_DESERT;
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
        if (square_terrain[plane][y][x] == TERRAIN_FOREST) {
            square_terrain[plane][y][x] = TERRAIN_SWAMP;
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
                if (col >= MAP_WIDTH) col = col - MAP_WIDTH;
                if (row >= MAP_HEIGHT) row = row - MAP_HEIGHT;
                if (col < 0) col = col + MAP_WIDTH;
                if (row < 0) row = row + MAP_HEIGHT;
                walk_x = col;
                walk_y = row;
                if (square_terrain[plane][walk_y][walk_x] == TERRAIN_FOREST) {
                    square_terrain[plane][walk_y][walk_x] = TERRAIN_SWAMP;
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
    int col;

    for (row = 0; row < MAP_HEIGHT; row++) {
        for (col = 0; col < MAP_WIDTH; col++) {
            if (square_terrain[plane][row][col] != TERRAIN_OCEAN) {
                if (square_terrain[plane][row][col] > 3) {
                    if (square_terrain[plane][row][col] == 4 || square_terrain[plane][row][col] == 5) {
                        square_terrain[plane][row][col] = TERRAIN_HILLS;
                    } else {
                        square_terrain[plane][row][col] = TERRAIN_MOUNTAIN;
                    }
                } else if (square_terrain[plane][row][col] > 1) {
                    square_terrain[plane][row][col] = TERRAIN_FOREST;
                } else if (Roll_Die(4) == 1) {
                    square_terrain[plane][row][col] = TERRAIN_FOREST;
                } else {
                    square_terrain[plane][row][col] = TERRAIN_GRASSLANDS;
                }
            }
        }
    }
    for (col = 0; col < MAP_WIDTH; col++) {
        square_terrain[plane][0][col] = TERRAIN_TUNDRA;
        square_terrain[plane][39][col] = TERRAIN_TUNDRA;
        if (Roll_Die(4) == 1) {
            run_length = Roll_Die(4);
            for (i = 0; i < run_length && col + i < MAP_WIDTH; i++) {
                square_terrain[plane][1][col + i] = TERRAIN_TUNDRA;
            }
        }
        if (Roll_Die(4) == 1) {
            run_length = Roll_Die(4);
            for (i = 0; i < run_length && col + i < MAP_WIDTH; i++) {
                square_terrain[plane][38][col + i] = TERRAIN_TUNDRA;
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
    int row;

    for (row = 0; row < MAP_HEIGHT; row++)
        for (col = 0; col < MAP_WIDTH; col++)
            square_terrain[plane][row][col] = TERRAIN_OCEAN;
    for (row = 0; row < 5; row++)
        for (col = 0; col < 5; col++)
            seed_cells[row][col] = 0;
    seeds_left = 8;
    cell_width = 16;
    cell_height = 11;
    land_squares = 0;
    switch (land_size) {
    case LAND_SMALL:
        max_land_squares = 360;
        break;
    case LAND_MEDIUM:
        max_land_squares = 480;
        break;
    case LAND_LARGE:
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
            case LAND_SMALL:
                num_steps = Roll_Die(10) + 5;
                break;
            case LAND_MEDIUM:
                num_steps = Roll_Die(10) + 10;
                break;
            case LAND_LARGE:
                num_steps = Roll_Die(10) + 20;
                break;
            }
            /* each arm starts beside the seed, or on it for the fifth */
            x = seed_x + scatter_direction_dx[arm];
            y = seed_y + scatter_direction_dy[arm];
            for (step = 0; step < num_steps && land_squares <= max_land_squares; step++) {
                if (square_terrain[plane][y][x] == TERRAIN_OCEAN)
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
                /* off columns 2-57 or rows 4-35: choose again */
                if (next_x < 2) {
                    last_direction = -1;
                    goto again;
                }
                if (next_y < 4) {
                    last_direction = -1;
                    goto again;
                }
                if (next_x >= MAP_WIDTH - 2) {
                    last_direction = -1;
                    goto again;
                }
                if (next_y >= 36) {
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

    for (node = 0; node < NUM_ARCANUS_NODES; node++) {
    retry_arcanus:
        grid_x = node % 5 * 12;
        grid_y = node / 5 * 10;
        x = Roll_Die(24) + grid_x - 1;
        y = Roll_Die(20) + grid_y - 1;
        if (x >= MAP_WIDTH)
            x = x - MAP_WIDTH;
        if (y >= MAP_HEIGHT)
            y = y - MAP_HEIGHT;
        if (x < 0)
            x = x + MAP_WIDTH;
        if (y < 0)
            y = y + MAP_HEIGHT;
        /* off columns 3-56 or rows 2-36: one test with || compiles differently */
        if (x < 3)
            goto retry_arcanus;
        if (y < 2)
            goto retry_arcanus;
        if (x >= MAP_WIDTH - 3)
            goto retry_arcanus;
        if (y >= MAP_HEIGHT - 3)
            goto retry_arcanus;
        if (square_terrain[PLANE_ARCANUS][y][x] == TERRAIN_OCEAN && Roll_Die(40) != 1)  /* Ocean, 39 times in 40 */
            goto retry_arcanus;
        for (other = 0; other < node; other++)
            if (Wrapped_Distance(x, y, magic_nodes[other].x, magic_nodes[other].y, MAP_WIDTH) < 3)
                goto retry_arcanus;
        magic_nodes[node].x = x;
        magic_nodes[node].y = y;
        magic_nodes[node].plane = PLANE_ARCANUS;
        magic_nodes[node].flags = 0;
        magic_nodes[node].owner = PLAYER_NONE;
        magic_nodes[node].power = Roll_Die(6) + 4;
        Place_Node_Aura(magic_nodes[node].power, magic_nodes[node].aura_x, magic_nodes[node].aura_y, x, y);
        if (Node_Aura_Overlaps(node) == 1)
            goto retry_arcanus;
        Choose_Node_Realm(magic_nodes[node].power, magic_nodes[node].aura_x, magic_nodes[node].aura_y,
            magic_nodes[node].plane, &magic_nodes[node].type);
    }
    for (node = 16; node < NUM_NODES; node++) {
    retry_myrror:
        /* node - 20 is negative for the first four, whose places wrap round from the east */
        grid_x = (node - 20) % 5 * 12;
        grid_y = (node - 20) / 5 * 20;
        x = Roll_Die(24) + grid_x - 1;
        y = Roll_Die(40) + grid_y - 1;
        if (x >= MAP_WIDTH)
            x = x - MAP_WIDTH;
        if (y >= MAP_HEIGHT)
            y = y - MAP_HEIGHT;
        if (x < 0)
            x = x + MAP_WIDTH;
        if (y < 0)
            y = y + MAP_HEIGHT;
        if (x < 3)
            goto retry_myrror;
        if (y < 2)
            goto retry_myrror;
        if (x >= MAP_WIDTH - 3)
            goto retry_myrror;
        if (y >= MAP_HEIGHT - 3)
            goto retry_myrror;
        /* BUG: Myrror's nodes are kept off the squares that are Ocean on Arcanus, not on Myrror,
           so they may stand in Myrror's sea. The land test reads square_terrain[PLANE_ARCANUS], Arcanus's
           square, where Myrror's was meant. */
        if (square_terrain[PLANE_ARCANUS][y][x] == TERRAIN_OCEAN && Roll_Die(25) != 1)
            goto retry_myrror;
        for (other = 0; other < node; other++)
            if (magic_nodes[other].plane == PLANE_MYRROR &&
                Wrapped_Distance(x, y, magic_nodes[other].x, magic_nodes[other].y, MAP_WIDTH) < 3)
                goto retry_myrror;
        magic_nodes[node].x = x;
        magic_nodes[node].y = y;
        magic_nodes[node].plane = PLANE_MYRROR;
        magic_nodes[node].flags = 0;
        magic_nodes[node].owner = PLAYER_NONE;
        magic_nodes[node].power = Roll_Die(11) + 9;
        Place_Node_Aura(magic_nodes[node].power, magic_nodes[node].aura_x, magic_nodes[node].aura_y, x, y);
        if (Node_Aura_Overlaps(node) == 1)
            goto retry_myrror;
        Choose_Node_Realm(magic_nodes[node].power, magic_nodes[node].aura_x, magic_nodes[node].aura_y,
            magic_nodes[node].plane, &magic_nodes[node].type);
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
    int j;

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
            if (new_x <= 0 || new_y <= 0 || new_x >= MAP_WIDTH - 1 || new_y >= MAP_HEIGHT - 1) taken = 1;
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
            if (new_x <= 0 || new_y <= 0 || (char)new_x >= MAP_WIDTH - 1 || (char)new_y >= MAP_HEIGHT - 1) taken = 1;
        } while (taken == 1);
        aura_x[i] = new_x;
        aura_y[i] = new_y;
    }
}

/* Returns 1 if one of node node_idx's aura squares is also an aura square of an earlier node, of
   either plane, else 0. */
int far Node_Aura_Overlaps(int node_idx)
{
    int num_squares, aura_x[MAX_NODE_AURA], aura_y[MAX_NODE_AURA];
    int i, j, k;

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
void far Choose_Node_Realm(int num_squares, signed char far *aura_x, signed char far *aura_y, int plane,
    signed char far *node_type)
{
    int sorcery;
    int chaos;
    int nature;
    int i;

    /* BUG: the land round a node has no say in its realm. The aura's Ocean, Mountain or Desert, and
       Grasslands or Forest squares are counted, but plain rolls then overwrite the counts, where
       they were surely meant to be added to them. */
    sorcery = 0;
    chaos = 0;
    nature = 0;
    for (i = 0; i < num_squares; i++) {
        if (square_terrain[plane][aura_y[i]][aura_x[i]] == TERRAIN_OCEAN) sorcery++;
        if (square_terrain[plane][aura_y[i]][aura_x[i]] == TERRAIN_MOUNTAIN
            || square_terrain[plane][aura_y[i]][aura_x[i]] == TERRAIN_DESERT) chaos++;
        if (square_terrain[plane][aura_y[i]][aura_x[i]] == TERRAIN_GRASSLANDS
            || square_terrain[plane][aura_y[i]][aura_x[i]] == TERRAIN_FOREST) nature++;
    }
    sorcery = Roll_Die(25);
    chaos = Roll_Die(15);
    nature = Roll_Die(15);
    if (chaos > sorcery && chaos > nature) {
        square_terrain[plane][aura_y[0]][aura_x[0]] = TERRAIN_CHAOS_NODE;
        *node_type = 2;
        Set_Square_Landmass(plane, aura_x[0], aura_y[0]);
    } else if (sorcery > nature) {
        square_terrain[plane][aura_y[0]][aura_x[0]] = TERRAIN_SORCERY_NODE;
        *node_type = 0;
        Set_Square_Landmass(plane, aura_x[0], aura_y[0]);
    } else {
        square_terrain[plane][aura_y[0]][aura_x[0]] = TERRAIN_NATURE_NODE;
        *node_type = 1;
        Set_Square_Landmass(plane, aura_x[0], aura_y[0]);
    }
}

/* Puts land square (x, y) of the plane on a landmass: a new one if neither it nor any of its 8
   neighbors is on one, else the first found, into which every other landmass found is merged. */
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
        for (row = 0; row < MAP_HEIGHT; row++)
            for (col = 0; col < MAP_WIDTH; col++)
                if (square_landmass[plane][row][col] == merged) square_landmass[plane][row][col] = landmass;
    }
    square_landmass[plane][y][x] = landmass;
}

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
    for (i = 0; i < NUM_TOWERS; i++)
        Generate_Lair(i, PLANE_ARCANUS, tower_sites[i].x, tower_sites[i].y, 3, GUARDED_TOWER, Roll_Die(11) * 50 + 650);
    for (i = NUM_TOWERS; i < 2 * NUM_TOWERS; i++) {
        Far_Copy(&lair_sites[i], &lair_sites[i - NUM_TOWERS], sizeof(struct Lair_Site));
        lair_sites[i].plane = PLANE_MYRROR;
    }
    for (i = 0; i < NUM_NODES; i++) {
        level = (magic_nodes[i].power - 1) * game_magic / 2 / 6 + 1;
        if (level > 4)
            level = 4;
        if (level < 1)
            level = 1;
        Generate_Lair(i + FIRST_NODE_LAIR, magic_nodes[i].plane, magic_nodes[i].x, magic_nodes[i].y, level,
            magic_nodes[i].type + 1,
            magic_nodes[i].power * magic_nodes[i].power * (Roll_Die(11) + 4) * (game_magic + 1) / 2);
    }
    for (i = 0; i < num_strong_lairs; i++) {
    retry_strong:
        plane = Roll_Die(2) - 1;
        x = Roll_Die(54) + 2;
        y = Roll_Die(34) + 2;
        if (Square_Is_Ocean_Or_Shore(x, y, plane) == 1)
            goto retry_strong;
        for (j = 0; j < i + FIRST_RANDOM_LAIR; j++)
            if (Wrapped_Distance(x, y, lair_sites[j].x, lair_sites[j].y, MAP_WIDTH) < 2)
                goto retry_strong;
        if (plane == PLANE_ARCANUS)
            level = Roll_Die(29) * 50 + 50;
        else
            level = Roll_Die(24) * 100 + 100;
        Generate_Lair(i + FIRST_RANDOM_LAIR, plane, x, y, level, GUARDED_LAIR, level);
    }
    for (i = 0; i < NUM_WEAK_LAIRS; i++) {
    retry_weak:
        plane = Roll_Die(2) - 1;
        x = Roll_Die(54) + 2;
        y = Roll_Die(34) + 2;
        if (Square_Is_Ocean_Or_Shore(x, y, plane) == 1)
            goto retry_weak;
        for (j = 0; j < num_strong_lairs + i + FIRST_RANDOM_LAIR; j++)
            if (Wrapped_Distance(x, y, lair_sites[j].x, lair_sites[j].y, MAP_WIDTH) < 2)
                goto retry_weak;
        if (plane == PLANE_ARCANUS)
            level = Roll_Die(10) * 10;
        else
            level = Roll_Die(20) * 10;
        Generate_Lair(i + num_strong_lairs + FIRST_RANDOM_LAIR, plane, x, y, level, GUARDED_LAIR, level);
    }
    for (i = num_strong_lairs + (FIRST_RANDOM_LAIR + NUM_WEAK_LAIRS);
        i < num_strong_lairs + (FIRST_RANDOM_LAIR + NUM_WEAK_LAIRS + 3); i++)
        lair_sites[i].active = 0;
}

/* Sets up lair_sites record lair_idx at the square, for kind a
   GUARDED_ constant (a GUARDED_LAIR's type is random); picks up to two monster guards worth the budget,
   then treasure worth about as much.
   Changed in CP 1.60 (M780FIX): a tower's spell is lowered in rarity until its cost, less 100, fits
   the treasure left.
   Changed in CP 1.60 (M781FIX): a second spell in a treasure raises its rarity only when the
   treasure left pays the higher rarity's full cost, less the cost of the spell already there, and
   never past Very Rare. */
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
    case GUARDED_TOWER:
        lair_sites[lair_idx].type = LAIR_TOWER;
        break;
    case GUARDED_CHAOS_NODE:
        lair_sites[lair_idx].type = LAIR_CHAOS_NODE;
        break;
    case GUARDED_NATURE_NODE:
        lair_sites[lair_idx].type = LAIR_NATURE_NODE;
        break;
    case GUARDED_SORCERY_NODE:
        lair_sites[lair_idx].type = LAIR_SORCERY_NODE;
        break;
    case GUARDED_LAIR:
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
    if (kind == GUARDED_SORCERY_NODE) {
        guard_realm = RACE_SORCERY;
    } else if (kind == GUARDED_CHAOS_NODE) {
        guard_realm = RACE_CHAOS;
    } else if (kind == GUARDED_NATURE_NODE) {
        guard_realm = RACE_NATURE;
    } else if (kind == GUARDED_TOWER) {
        switch (Roll_Die(6) - 1) {
        case 0:
            guard_realm = RACE_DEATH;
            break;
        case 1:
            guard_realm = RACE_DEATH;
            break;
        case 2:
            guard_realm = RACE_CHAOS;
            break;
        case 3:
            guard_realm = RACE_LIFE;
            break;
        case 4:
            guard_realm = RACE_NATURE;
            break;
        case 5:
            guard_realm = RACE_SORCERY;
            break;
        }
    } else if (lair_sites[lair_idx].type == LAIR_ANCIENT_TEMPLE || lair_sites[lair_idx].type == LAIR_RUINS
        || lair_sites[lair_idx].type == LAIR_FALLEN_TEMPLE) {
        switch (Roll_Die(4) - 1) {
        case 0:
            guard_realm = RACE_DEATH;
            break;
        case 1:
            guard_realm = RACE_DEATH;
            break;
        case 2:
            guard_realm = RACE_DEATH;
            break;
        case 3:
            guard_realm = RACE_LIFE;
            break;
        }
    } else {
        /* BUG: every mysterious cave, dungeon, abandoned keep and monster lair is guarded by
           Nature creatures, never the Death or Chaos ones its roll gives. The cases have no
           breaks, so each falls through to the last, guard_realm RACE_NATURE. Fixed in CP 1.60. */
        switch (Roll_Die(5) - 1) {
        case 0:
            guard_realm = RACE_DEATH;
        case 1:
            guard_realm = RACE_DEATH;
        case 2:
            guard_realm = RACE_CHAOS;
        case 3:
            guard_realm = RACE_CHAOS;
        case 4:
            guard_realm = RACE_NATURE;
        }
    }
    /* the first guard: the dearest monster of the realm costing less than a random share of the budget */
    tries = 0;
    do {
        max_cost = budget / Roll_Die(4);
        best_cost = 0;
        best_type = -1;
        for (i = 150; i < NUM_UNIT_TYPES; i++) {
            if (unit_types[i].race == guard_realm && unit_types[i].transport_capacity == 0
                && unit_types[i].cost > best_cost && unit_types[i].cost < max_cost) {
                best_cost = unit_types[i].cost;
                best_type = i;
            }
        }
        tries++;
    } while (best_type == -1 && tries < 200);
    if (tries < 200) {
        lair_sites[lair_idx].guard1_unit_type = best_type;
        lair_sites[lair_idx].guard1_count = budget / unit_types[lair_sites[lair_idx].guard1_unit_type].cost;
        if (lair_sites[lair_idx].guard1_count > 1 && Roll_Die(2) == 1)
            lair_sites[lair_idx].guard1_count -= 1;
        if (lair_sites[lair_idx].guard1_count > 8)
            lair_sites[lair_idx].guard1_count = 8;
        budget -= unit_types[lair_sites[lair_idx].guard1_unit_type].cost * lair_sites[lair_idx].guard1_count;
    }
    /* the second guard, another monster of the realm, from what is left; at most 9 guards in all */
    tries = 0;
    if (lair_sites[lair_idx].guard1_count != 9 && lair_sites[lair_idx].guard1_count != 0) {
        do {
            max_cost = budget / Roll_Die(10 - lair_sites[lair_idx].guard1_count);
            best_cost = 0;
            best_type = -1;
            for (i = 150; i < NUM_UNIT_TYPES; i++) {
                if (unit_types[i].race == guard_realm && unit_types[i].transport_capacity == 0
                    && unit_types[i].cost > best_cost && unit_types[i].cost < max_cost
                    && lair_sites[lair_idx].guard1_unit_type != i) {
                    best_cost = unit_types[i].cost;
                    best_type = i;
                }
            }
            tries++;
        } while (best_type == -1 && tries < 200);
        if (tries < 200) {
            lair_sites[lair_idx].guard2_unit_type = best_type;
            lair_sites[lair_idx].guard2_count = budget
                / unit_types[lair_sites[lair_idx].guard2_unit_type].cost;
            if (lair_sites[lair_idx].guard1_count + lair_sites[lair_idx].guard2_count > MAX_STACK_UNITS)
                lair_sites[lair_idx].guard2_count = 9 - lair_sites[lair_idx].guard1_count;
        }
    }
    if (lair_sites[lair_idx].guard1_unit_type == 0)
        lair_sites[lair_idx].guard1_count = 0;
    if (lair_sites[lair_idx].guard2_unit_type == 0)
        lair_sites[lair_idx].guard2_count = 0;
    /* the treasure's worth: the first guards' cost and half the second's, scaled by difficulty and a
       random percent (more on Myrror) */
    treasure = unit_types[lair_sites[lair_idx].guard1_unit_type].cost * lair_sites[lair_idx].guard1_count
         + unit_types[lair_sites[lair_idx].guard2_unit_type].cost * lair_sites[lair_idx].guard2_count / 2;
    if (game_difficulty != DIFFICULTY_IMPOSSIBLE)
        treasure = ((long)treasure << 2) / (game_difficulty + 1);
    if (plane == PLANE_ARCANUS)
        treasure = (long)treasure * (Roll_Die(76) + 49) / 100;
    else
        treasure = (long)treasure * (Roll_Die(100) + 75) / 100;
    if (treasure < 50)
        treasure = 50;
    if (kind == GUARDED_TOWER) {
        roll = Roll_Die(4);
        treasure -= roll * roll * 50 - 100;
        lair_sites[lair_idx].spell_or_special = roll;
    }
    /* spends the worth on treasure drawn at random, until less than 50 is left: 2 in 15 gold, 2 in 15 mana, 5 in 15
       an item, 1 in 15 a prisoner, 3 in 15 a spell, 2 in 15 spell books or retorts. Gold and mana cost 200
       whatever they bring. */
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
                lair_sites[lair_idx].num_items += 1;
            }
            break;
        case 9:
            /* a prisoner hero, one at most */
            if (treasure >= 400 && lair_sites[lair_idx].flags == 0) {
                lair_sites[lair_idx].flags = LAIR_PRISONER;
                treasure -= 1000;
            }
            break;
        case 10:
        case 11:
        case 12:
            roll = Roll_Die(4);
            /* a spell, or a rarer one than before; a rarity costs its square times 50 */
            if (roll * roll * 50 <= treasure && lair_sites[lair_idx].spell_or_special < LAIR_VERY_RARE_SPELL) {
                treasure -= roll * roll * 50;
                lair_sites[lair_idx].spell_or_special += roll;
                if (lair_sites[lair_idx].spell_or_special > LAIR_VERY_RARE_SPELL)
                    lair_sites[lair_idx].spell_or_special = LAIR_VERY_RARE_SPELL;
            }
            break;
        case 13:
        case 14:
            roll = Roll_Die(4);
            if (roll == 1 && treasure >= 3000) {
                lair_sites[lair_idx].spell_or_special = LAIR_TWO_BOOKS_OR_RETORTS;
                treasure -= 3000;
            } else if (treasure >= 2000) {
                lair_sites[lair_idx].spell_or_special = LAIR_TWO_BOOKS_OR_RETORTS;
                treasure -= 3000;
            } else if (treasure >= 1000) {
                lair_sites[lair_idx].spell_or_special = LAIR_ONE_BOOK_OR_RETORT;
                treasure -= 3000;
            }
            break;
        }
    }
    /* spell books or retorts are the whole treasure */
    if (lair_sites[lair_idx].spell_or_special > LAIR_VERY_RARE_SPELL) {
        lair_sites[lair_idx].gold = 0;
        lair_sites[lair_idx].mana = 0;
        lair_sites[lair_idx].num_items = 0;
        lair_sites[lair_idx].flags = 0;
    }
}

/* Returns a random unit type of the race with melee and an upkeep of at most max_upkeep, the limit
   dropping every 10 tries after 50; 0 if 500 tries find none. Nothing calls it. */
int far Unused_Random_Unit_Type_Of_Race(int race, int max_upkeep)
{
    int unit_type;
    register int i, upkeep_limit;

    upkeep_limit = max_upkeep;
    for (i = 0; i < 500; i++) {
        unit_type = Roll_Die(197);
        if (unit_types[unit_type].race == race &&
            unit_types[unit_type].upkeep <= upkeep_limit &&
            unit_types[unit_type].melee != 0)
            return unit_type;
        /* LATENT BUG: the longer the search, the fewer unit types it would accept. upkeep_limit
           drops, not rises, every 10 failed tries after 50; nothing calls the routine. */
        if (i > 50 && i % 10 == 0 && upkeep_limit > 0)
            upkeep_limit--;
    }
    return 0;
}

/* On both planes puts each 0x134 Desert square on a neighboring landmass, then gives each plain Desert
   square the TERRTYPE edge tile for its non-Desert neighbors (0xA5 with none). */
void far Fit_Desert_Tiles(void)
{
    int plane;
    int mask;  /* one bit per non-Desert neighbor, clockwise from the northwest */
    int dx;
    int dy;
    int *terrain_types;  /* the TERRTYPE records; this uses the first, the Shore, Desert and Tundra one */
    int col, row;

    terrain_types = Near_Allocate_First(0xA00);
    Load_LBX_Records_To_Buffer("TERRTYPE", 0, terrain_types, 0, 5, 512);
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (row = 0; row < MAP_HEIGHT; row++) {
            for (col = 0; col < MAP_WIDTH; col++) {
                if (square_terrain[plane][row][col] == TERRAIN_LONE_DESERT) {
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
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (row = 0; row < MAP_HEIGHT; row++) {
            for (col = 0; col < MAP_WIDTH; col++) {
                if (square_terrain[plane][row][col] == TERRAIN_DESERT
                    || square_terrain[plane][row][col] == TERRAIN_DESERT_2
                    || square_terrain[plane][row][col] == TERRAIN_DESERT_3
                    || square_terrain[plane][row][col] == TERRAIN_DESERT_4
                    || square_terrain[plane][row][col] == TERRAIN_LONE_DESERT) {
                    mask = 0;
                    if (Is_Desert_Square(col - 1, row - 1, plane) == 0 && col - 1 >= 0 && row - 1 >= 0)
                        mask += NEIGHBOR_NW;
                    if (Is_Desert_Square(col, row - 1, plane) == 0 && row - 1 >= 0) mask += NEIGHBOR_N;
                    if (Is_Desert_Square(col + 1, row - 1, plane) == 0 && col + 1 < MAP_WIDTH
                        && row - 1 >= 0)
                        mask += NEIGHBOR_NE;
                    if (Is_Desert_Square(col + 1, row, plane) == 0 && col + 1 < MAP_WIDTH) mask += NEIGHBOR_E;
                    if (Is_Desert_Square(col + 1, row + 1, plane) == 0 && col + 1 < MAP_WIDTH
                        && row + 1 < MAP_HEIGHT)
                        mask += NEIGHBOR_SE;
                    if (Is_Desert_Square(col, row + 1, plane) == 0 && row + 1 < MAP_HEIGHT) mask += NEIGHBOR_S;
                    if (Is_Desert_Square(col - 1, row + 1, plane) == 0 && col - 1 >= 0
                        && row + 1 < MAP_HEIGHT)
                        mask += NEIGHBOR_SW;
                    if (Is_Desert_Square(col - 1, row, plane) == 0 && col - 1 >= 0) mask += NEIGHBOR_W;
                    if (mask > 0) {
                        square_terrain[plane][row][col] = terrain_types[mask] + TERRAIN_FIRST_DESERT_EDGE
                            - TERRAIN_FIRST_SHORE;
                    } else {
                        square_terrain[plane][row][col] = TERRAIN_DESERT;
                    }
                }
            }
        }
    }
}

/* On both planes gives Ocean squares their Shore tiles, then Mountain, Tundra and Hills squares their
   edge tiles, each by a mask of its eight neighbors and the TERRTYPE records. */
void far Fit_Shore_Mountain_Tundra_Hills(void)
{
    int col;
    int plane;
    int mask;        /* one bit per neighbor, clockwise from the northwest */
    int wrapped_col;
    int (*terrain_types)[256];  /* the TERRTYPE records: 0 Shore, Desert and Tundra, 1 Mountain and Hills */
    int row;

    /* Ocean and Tundra wrap the columns and Mountain and Hills do not; the tests of the row below
       check row < 40 where they mean row + 1 < 40, which matters only for the Tundra, since the
       bottom row is all Tundra */
    terrain_types = (int (*)[256])Near_Allocate_First(0xA00);
    Load_LBX_Records_To_Buffer("TERRTYPE", 0, terrain_types, 0, 5, 512);
    /* Ocean beside land becomes Shore */
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (row = 0; row < MAP_HEIGHT; row++) {
            for (col = 0; col < MAP_WIDTH; col++) {
                if (square_terrain[plane][row][col] == TERRAIN_OCEAN) {
                    mask = 0;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += MAP_WIDTH;
                    if (square_terrain[plane][row - 1][wrapped_col] >= TERRAIN_GRASSLANDS
                        && square_terrain[plane][row - 1][wrapped_col] <= TERRAIN_HILLS
                        && row - 1 >= 0) mask += NEIGHBOR_NW;
                    if (square_terrain[plane][row - 1][col] >= TERRAIN_GRASSLANDS
                        && square_terrain[plane][row - 1][col] <= TERRAIN_HILLS
                        && row - 1 >= 0) mask += NEIGHBOR_N;
                    wrapped_col = col + 1;
                    if (wrapped_col >= MAP_WIDTH) wrapped_col -= MAP_WIDTH;
                    if (square_terrain[plane][row - 1][wrapped_col] >= TERRAIN_GRASSLANDS
                        && square_terrain[plane][row - 1][wrapped_col] <= TERRAIN_HILLS
                        && row - 1 >= 0) mask += NEIGHBOR_NE;
                    wrapped_col = col + 1;
                    if (wrapped_col >= MAP_WIDTH) wrapped_col -= MAP_WIDTH;
                    if (square_terrain[plane][row][wrapped_col] >= TERRAIN_GRASSLANDS
                        && square_terrain[plane][row][wrapped_col] <= TERRAIN_HILLS) mask += NEIGHBOR_E;
                    wrapped_col = col + 1;
                    if (wrapped_col >= MAP_WIDTH) wrapped_col -= MAP_WIDTH;
                    if (square_terrain[plane][row + 1][wrapped_col] >= TERRAIN_GRASSLANDS
                        && square_terrain[plane][row + 1][wrapped_col] <= TERRAIN_HILLS
                        && row < MAP_HEIGHT) mask += NEIGHBOR_SE;
                    if (square_terrain[plane][row + 1][col] >= TERRAIN_GRASSLANDS
                        && square_terrain[plane][row + 1][col] <= TERRAIN_HILLS
                        && row < MAP_HEIGHT) mask += NEIGHBOR_S;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += MAP_WIDTH;
                    if (square_terrain[plane][row + 1][wrapped_col] >= TERRAIN_GRASSLANDS
                        && square_terrain[plane][row + 1][wrapped_col] <= TERRAIN_HILLS
                        && row < MAP_HEIGHT) mask += NEIGHBOR_SW;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += MAP_WIDTH;
                    if (square_terrain[plane][row][wrapped_col] >= TERRAIN_GRASSLANDS
                        && square_terrain[plane][row][wrapped_col] <= TERRAIN_HILLS) mask += NEIGHBOR_W;
                    if (mask > 0) square_terrain[plane][row][col] = terrain_types[0][mask];
                }
            }
        }
    }
    /* Mountains beside Mountains */
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (row = 0; row < MAP_HEIGHT; row++) {
            for (col = 0; col < MAP_WIDTH; col++) {
                if (square_terrain[plane][row][col] == TERRAIN_MOUNTAIN) {
                    mask = 0;
                    if ((square_terrain[plane][row - 1][col - 1] == TERRAIN_MOUNTAIN
                         || (square_terrain[plane][row - 1][col - 1] >= TERRAIN_FIRST_MOUNTAIN_EDGE
                             && square_terrain[plane][row - 1][col - 1] <= TERRAIN_LAST_MOUNTAIN_EDGE))
                        && col - 1 >= 0 && row - 1 >= 0) mask += NEIGHBOR_NW;
                    if ((square_terrain[plane][row - 1][col] == TERRAIN_MOUNTAIN
                         || (square_terrain[plane][row - 1][col] >= TERRAIN_FIRST_MOUNTAIN_EDGE
                             && square_terrain[plane][row - 1][col] <= TERRAIN_LAST_MOUNTAIN_EDGE))
                        && row - 1 >= 0) mask += NEIGHBOR_N;
                    if ((square_terrain[plane][row - 1][col + 1] == TERRAIN_MOUNTAIN
                         || (square_terrain[plane][row - 1][col + 1] >= TERRAIN_FIRST_MOUNTAIN_EDGE
                             && square_terrain[plane][row - 1][col + 1] <= TERRAIN_LAST_MOUNTAIN_EDGE))
                        && col + 1 < MAP_WIDTH && row - 1 >= 0) mask += NEIGHBOR_NE;
                    if ((square_terrain[plane][row][col + 1] == TERRAIN_MOUNTAIN
                         || (square_terrain[plane][row][col + 1] >= TERRAIN_FIRST_MOUNTAIN_EDGE
                             && square_terrain[plane][row][col + 1] <= TERRAIN_LAST_MOUNTAIN_EDGE))
                        && col + 1 < MAP_WIDTH) mask += NEIGHBOR_E;
                    if ((square_terrain[plane][row + 1][col + 1] == TERRAIN_MOUNTAIN
                         || (square_terrain[plane][row + 1][col + 1] >= TERRAIN_FIRST_MOUNTAIN_EDGE
                             && square_terrain[plane][row + 1][col + 1] <= TERRAIN_LAST_MOUNTAIN_EDGE))
                        && col + 1 < MAP_WIDTH && row < MAP_HEIGHT) mask += NEIGHBOR_SE;
                    if ((square_terrain[plane][row + 1][col] == TERRAIN_MOUNTAIN
                         || (square_terrain[plane][row + 1][col] >= TERRAIN_FIRST_MOUNTAIN_EDGE
                             && square_terrain[plane][row + 1][col] <= TERRAIN_LAST_MOUNTAIN_EDGE))
                        && row < MAP_HEIGHT) mask += NEIGHBOR_S;
                    if ((square_terrain[plane][row + 1][col - 1] == TERRAIN_MOUNTAIN
                         || (square_terrain[plane][row + 1][col - 1] >= TERRAIN_FIRST_MOUNTAIN_EDGE
                             && square_terrain[plane][row + 1][col - 1] <= TERRAIN_LAST_MOUNTAIN_EDGE))
                        && col - 1 >= 0 && row < MAP_HEIGHT) mask += NEIGHBOR_SW;
                    if ((square_terrain[plane][row][col - 1] == TERRAIN_MOUNTAIN
                         || (square_terrain[plane][row][col - 1] >= TERRAIN_FIRST_MOUNTAIN_EDGE
                             && square_terrain[plane][row][col - 1] <= TERRAIN_LAST_MOUNTAIN_EDGE))
                        && col - 1 >= 0) mask += NEIGHBOR_W;
                    if (mask > 0) square_terrain[plane][row][col] = terrain_types[1][mask];
                }
            }
        }
    }
    /* Tundra beside other terrain */
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (row = 0; row < MAP_HEIGHT; row++) {
            for (col = 0; col < MAP_WIDTH; col++) {
                if (square_terrain[plane][row][col] == TERRAIN_TUNDRA) {
                    /* BUG: Tundra in the bottom row may get south edges, toward Myrror's top row
                       where it has Desert (Arcanus) or toward nothing (Myrror), and Tundra in the
                       last column gets no edge toward the first. The south tests check row < 40
                       where row + 1 < 40 was meant, so they read row 40: Myrror's top row, or the
                       memory past Myrror's map; the east test checks col + 1 < 60, though the
                       column wraps. */
                    mask = 0;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += MAP_WIDTH;
                    if (square_terrain[plane][row - 1][wrapped_col] != TERRAIN_TUNDRA
                        && (square_terrain[plane][row - 1][wrapped_col] < TERRAIN_FIRST_TUNDRA_EDGE
                            || square_terrain[plane][row - 1][wrapped_col] > NUM_TERRAINS)
                        && row - 1 >= 0) mask += NEIGHBOR_NW;
                    if (square_terrain[plane][row - 1][col] != TERRAIN_TUNDRA
                        && (square_terrain[plane][row - 1][col] < TERRAIN_FIRST_TUNDRA_EDGE
                            || square_terrain[plane][row - 1][col] > NUM_TERRAINS)
                        && row - 1 >= 0) mask += NEIGHBOR_N;
                    wrapped_col = col + 1;
                    if (wrapped_col >= MAP_WIDTH) wrapped_col -= MAP_WIDTH;
                    if (square_terrain[plane][row - 1][wrapped_col] != TERRAIN_TUNDRA
                        && (square_terrain[plane][row - 1][wrapped_col] < TERRAIN_FIRST_TUNDRA_EDGE
                            || square_terrain[plane][row - 1][wrapped_col] > NUM_TERRAINS)
                        && row - 1 >= 0) mask += NEIGHBOR_NE;
                    wrapped_col = col + 1;
                    if (wrapped_col >= MAP_WIDTH) wrapped_col -= MAP_WIDTH;
                    if (square_terrain[plane][row][wrapped_col] != TERRAIN_TUNDRA
                        && (square_terrain[plane][row][wrapped_col] < TERRAIN_FIRST_TUNDRA_EDGE
                            || square_terrain[plane][row][wrapped_col] > NUM_TERRAINS)
                        && col + 1 < MAP_WIDTH) mask += NEIGHBOR_E;
                    wrapped_col = col + 1;
                    if (wrapped_col >= MAP_WIDTH) wrapped_col -= MAP_WIDTH;
                    if (square_terrain[plane][row + 1][wrapped_col] != TERRAIN_TUNDRA
                        && (square_terrain[plane][row + 1][wrapped_col] < TERRAIN_FIRST_TUNDRA_EDGE
                            || square_terrain[plane][row + 1][wrapped_col] > NUM_TERRAINS)
                        && row < MAP_HEIGHT) mask += NEIGHBOR_SE;
                    if (square_terrain[plane][row + 1][col] != TERRAIN_TUNDRA
                        && (square_terrain[plane][row + 1][col] < TERRAIN_FIRST_TUNDRA_EDGE
                            || square_terrain[plane][row + 1][col] > NUM_TERRAINS)
                        && row < MAP_HEIGHT) mask += NEIGHBOR_S;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += MAP_WIDTH;
                    if (square_terrain[plane][row + 1][wrapped_col] != TERRAIN_TUNDRA
                        && (square_terrain[plane][row + 1][wrapped_col] < TERRAIN_FIRST_TUNDRA_EDGE
                            || square_terrain[plane][row + 1][wrapped_col] > NUM_TERRAINS)
                        && row < MAP_HEIGHT) mask += NEIGHBOR_SW;
                    wrapped_col = col - 1;
                    if (wrapped_col < 0) wrapped_col += MAP_WIDTH;
                    if (square_terrain[plane][row][wrapped_col] != TERRAIN_TUNDRA
                        && (square_terrain[plane][row][wrapped_col] < TERRAIN_FIRST_TUNDRA_EDGE
                            || square_terrain[plane][row][wrapped_col] > NUM_TERRAINS)) mask += NEIGHBOR_W;
                    if (mask > 0)
                        square_terrain[plane][row][col] = terrain_types[0][mask] + TERRAIN_FIRST_TUNDRA_EDGE
                            - TERRAIN_FIRST_SHORE;
                }
            }
        }
    }
    /* Hills beside Hills */
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (row = 0; row < MAP_HEIGHT; row++) {
            for (col = 0; col < MAP_WIDTH; col++) {
                if (square_terrain[plane][row][col] == TERRAIN_HILLS) {
                    mask = 0;
                    if ((square_terrain[plane][row - 1][col - 1] == TERRAIN_HILLS
                         || (square_terrain[plane][row - 1][col - 1] >= TERRAIN_FIRST_HILLS_EDGE
                             && square_terrain[plane][row - 1][col - 1] <= TERRAIN_LAST_HILLS_EDGE))
                        && col - 1 >= 0 && row - 1 >= 0) mask += NEIGHBOR_NW;
                    if ((square_terrain[plane][row - 1][col] == TERRAIN_HILLS
                         || (square_terrain[plane][row - 1][col] >= TERRAIN_FIRST_HILLS_EDGE
                             && square_terrain[plane][row - 1][col] <= TERRAIN_LAST_HILLS_EDGE))
                        && row - 1 >= 0) mask += NEIGHBOR_N;
                    if ((square_terrain[plane][row - 1][col + 1] == TERRAIN_HILLS
                         || (square_terrain[plane][row - 1][col + 1] >= TERRAIN_FIRST_HILLS_EDGE
                             && square_terrain[plane][row - 1][col + 1] <= TERRAIN_LAST_HILLS_EDGE))
                        && col + 1 < MAP_WIDTH && row - 1 >= 0) mask += NEIGHBOR_NE;
                    if ((square_terrain[plane][row][col + 1] == TERRAIN_HILLS
                         || (square_terrain[plane][row][col + 1] >= TERRAIN_FIRST_HILLS_EDGE
                             && square_terrain[plane][row][col + 1] <= TERRAIN_LAST_HILLS_EDGE))
                        && col + 1 < MAP_WIDTH) mask += NEIGHBOR_E;
                    if ((square_terrain[plane][row + 1][col + 1] == TERRAIN_HILLS
                         || (square_terrain[plane][row + 1][col + 1] >= TERRAIN_FIRST_HILLS_EDGE
                             && square_terrain[plane][row + 1][col + 1] <= TERRAIN_LAST_HILLS_EDGE))
                        && col + 1 < MAP_WIDTH && row < MAP_HEIGHT) mask += NEIGHBOR_SE;
                    if ((square_terrain[plane][row + 1][col] == TERRAIN_HILLS
                         || (square_terrain[plane][row + 1][col] >= TERRAIN_FIRST_HILLS_EDGE
                             && square_terrain[plane][row + 1][col] <= TERRAIN_LAST_HILLS_EDGE))
                        && row < MAP_HEIGHT) mask += NEIGHBOR_S;
                    if ((square_terrain[plane][row + 1][col - 1] == TERRAIN_HILLS
                         || (square_terrain[plane][row + 1][col - 1] >= TERRAIN_FIRST_HILLS_EDGE
                             && square_terrain[plane][row + 1][col - 1] <= TERRAIN_LAST_HILLS_EDGE))
                        && col - 1 >= 0 && row < MAP_HEIGHT) mask += NEIGHBOR_SW;
                    if ((square_terrain[plane][row][col - 1] == TERRAIN_HILLS
                         || (square_terrain[plane][row][col - 1] >= TERRAIN_FIRST_HILLS_EDGE
                             && square_terrain[plane][row][col - 1] <= TERRAIN_LAST_HILLS_EDGE))
                        && col - 1 >= 0) mask += NEIGHBOR_W;
                    if (mask > 0)
                        square_terrain[plane][row][col] = terrain_types[1][mask] + TERRAIN_FIRST_HILLS_EDGE
                            - TERRAIN_FIRST_MOUNTAIN_EDGE;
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
 * Add_Land_Around_Island_Sites(plane): for each
 * inner square of square_terrain plane holding 0xA8-0xAA or a tower_sites site, whose 4 neighbors
 * all pass Square_Is_Ocean_Or_Shore, on a 2-in-3 roll tries 1-8 random offsets (-1..1 each way,
 * skipping sites and magic_nodes records) and turns the chosen square to 0xA2 (joining regions
 * with Set_Square_Landmass) when a 3x3 switch on dx+3*dy+1 accepts it (cases 1-9 suit offsets
 * 0..2, so only (1,0), (0,1) and, beside nonzero land, (-1,1) are ever accepted).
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
    Load_LBX_Records_To_Buffer("TERRTYPE", 0, terrain_types, 0, 5, 512);
    for (plane = 0; plane < NUM_PLANES; plane++) {
        for (row = 0; row < MAP_HEIGHT; row++) {
            for (col = 0; col < MAP_WIDTH; col++) {
                if (square_terrain[plane][row][col] == TERRAIN_GRASSLANDS) {
                    roll = Roll_Die(4);
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = TERRAIN_GRASSLANDS; break;
                    case 2: square_terrain[plane][row][col] = TERRAIN_GRASSLANDS_4; break;
                    case 3: square_terrain[plane][row][col] = TERRAIN_GRASSLANDS_2; break;
                    case 4: square_terrain[plane][row][col] = TERRAIN_GRASSLANDS_3; break;
                    }
                }
                if (square_terrain[plane][row][col] == TERRAIN_FOREST) {
                    roll = Roll_Die(3);
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = TERRAIN_FOREST; break;
                    case 2: square_terrain[plane][row][col] = TERRAIN_FOREST_2; break;
                    case 3: square_terrain[plane][row][col] = TERRAIN_FOREST_3; break;
                    }
                }
                if (square_terrain[plane][row][col] == TERRAIN_DESERT) {
                    roll = Roll_Die(4);
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = TERRAIN_DESERT; break;
                    case 2: square_terrain[plane][row][col] = TERRAIN_DESERT_2; break;
                    case 3: square_terrain[plane][row][col] = TERRAIN_DESERT_3; break;
                    case 4: square_terrain[plane][row][col] = TERRAIN_DESERT_4; break;
                    }
                }
                if (square_terrain[plane][row][col] == TERRAIN_SWAMP) {
                    roll = Roll_Die(3);
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = TERRAIN_SWAMP; break;
                    case 2: square_terrain[plane][row][col] = TERRAIN_SWAMP_2; break;
                    case 3: square_terrain[plane][row][col] = TERRAIN_SWAMP_3; break;
                    }
                }
                if (square_terrain[plane][row][col] == TERRAIN_TUNDRA) {
                    roll = Roll_Die(3);
                    /* BUG: Tundra keeps its plain tile 2 times in 3 and never gets TERRAIN_TUNDRA_3.
                       The cases are 1, 3 and 4 for a Roll_Die(3) of 1-3. Fixed in CP 1.60
                       (M799FIX). */
                    switch (roll) {
                    case 1: square_terrain[plane][row][col] = TERRAIN_TUNDRA; break;
                    case 3: square_terrain[plane][row][col] = TERRAIN_TUNDRA_2; break;
                    case 4: square_terrain[plane][row][col] = TERRAIN_TUNDRA_3; break;
                    }
                }
            }
        }
    }
}

/* Tries to lay one river on the plane: from a random inland square it walks, mostly in the one
   direction it starts in, to the sea or another river, then marks its squares TERRAIN_NEW_RIVER
   on square_terrain for Set_River_And_Mouth_Tiles to tile.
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
    int unused_steps[30];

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
    unused_steps[0] = direction;
    while (done == 0) {
        /* each step keeps the river's direction, or on a 1-in-2 roll any other but back */
        do {
            if (Roll_Die(2) > 1 || last_step == -1) {
                step = direction;
            } else {
            reroll:
                step = Roll_Die(4) - 1;
                if (opposite_direction[direction] == step) goto reroll;
            }
            unused_steps[length] = step;
            last_step = step;
            next_x = xs[length - 1] + map_direction_dx[step];
            next_y = ys[length - 1] + map_direction_dy[step];
            unused_last = step;
            tries++;
            if (tries > 30) return 0;
        } while (square_terrain_specials[plane][next_y][next_x] != 0 ||
            Is_Mountain_Square(next_x, next_y, plane) == 1 || Is_Hills_Square(next_x, next_y, plane) == 1 ||
            Node_At_Square(next_x, next_y, plane) == 1 || Is_Desert_Square(next_x, next_y, plane) == 1)
            ;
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
    if (Is_Shore_Without_River_Mouth(end_x, end_y - 1, plane) == 1) return 0;
    if (Is_Shore_Without_River_Mouth(end_x - 1, end_y, plane) == 1) return 0;
    if (Is_Shore_Without_River_Mouth(end_x, end_y, plane) == 1) return 0;
    if (Is_Shore_Without_River_Mouth(end_x + 1, end_y, plane) == 1) return 0;
    if (Is_Shore_Without_River_Mouth(end_x, end_y + 1, plane) == 1) return 0;
    for (i = 0; i < length; i++)
        square_terrain[plane][ys[i]][xs[i]] = TERRAIN_NEW_RIVER;
    return 1;
}

/* Gives every river square of the plane (Try_Lay_River's new ones marked TERRAIN_NEW_RIVER among them) a random
   one of its river_tiles by which of its neighbors are river or water, then turns each lake
   and shore tile (3-0x61) that a river meets into a River Mouth tile, and a lake that none meets
   into Desert. Where a mouth also turns a river neighbor into Grasslands, ending the
   river there, the scan goes back to the row above to tile the squares around it again. */
void far Set_River_And_Mouth_Tiles(int plane)
{
    int mask; /* SIDE_ constants */
    int tile;
    register int x;
    int y;

    for (y = 0; y < MAP_HEIGHT; y++) {
        for (x = 0; x < MAP_WIDTH; x++) {
            tile = square_terrain[plane][y][x];
            if (Is_River_Square(x, y, plane) == 1)
                tile = TERRAIN_NEW_RIVER;
            if (tile == TERRAIN_NEW_RIVER) {
                mask = 0;
                if (Square_Is_Ocean_Or_Shore(x, y - 1, plane) == 1 || Is_River_Square(x, y - 1, plane) == 1)
                    mask += SIDE_NORTH;
                if (Square_Is_Ocean_Or_Shore(x + 1, y, plane) == 1 || Is_River_Square(x + 1, y, plane) == 1)
                    mask += SIDE_EAST;
                if (Square_Is_Ocean_Or_Shore(x, y + 1, plane) == 1 || Is_River_Square(x, y + 1, plane) == 1)
                    mask += SIDE_SOUTH;
                if (Square_Is_Ocean_Or_Shore(x - 1, y, plane) == 1 || Is_River_Square(x - 1, y, plane) == 1)
                    mask += SIDE_WEST;
                square_terrain[plane][y][x] = river_tiles[mask][Roll_Die(4) - 1];
            }
            /* from here on, the river neighbors only */
            mask = 0;
            if (Is_River_Square(x, y - 1, plane) == 1) mask += SIDE_NORTH;
            if (Is_River_Square(x + 1, y, plane) == 1) mask += SIDE_EAST;
            if (Is_River_Square(x, y + 1, plane) == 1) mask += SIDE_SOUTH;
            if (Is_River_Square(x - 1, y, plane) == 1) mask += SIDE_WEST;
            if (tile == TERRAIN_LAKE) {
                switch (mask) {
                case 0:
                    square_terrain[plane][y][x] = TERRAIN_LONE_DESERT;
                    break;
                case SIDE_NORTH:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_NORTH;
                    break;
                case SIDE_EAST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_EAST;
                    break;
                case SIDE_NORTH | SIDE_EAST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_NORTH;
                    square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                    x--;
                    y--;
                    break;
                case SIDE_SOUTH:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_SOUTH;
                    break;
                case SIDE_NORTH | SIDE_SOUTH:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_NORTH;
                    square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                    x--;
                    y--;
                    break;
                case SIDE_EAST | SIDE_SOUTH:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_SOUTH;
                    square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                    x--;
                    y--;
                    break;
                case SIDE_NORTH | SIDE_EAST | SIDE_SOUTH:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_NORTH;
                    square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                    square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                    x--;
                    y--;
                    break;
                case SIDE_WEST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_WEST;
                    break;
                case SIDE_NORTH | SIDE_WEST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_NORTH;
                    square_terrain[plane][y][x - 1] = TERRAIN_GRASSLANDS;
                    x -= 2;
                    y--;
                    break;
                case SIDE_EAST | SIDE_WEST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_WEST;
                    square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                    x--;
                    y--;
                    break;
                case SIDE_NORTH | SIDE_EAST | SIDE_WEST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_NORTH;
                    square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                    square_terrain[plane][y][x - 1] = TERRAIN_GRASSLANDS;
                    x -= 2;
                    y--;
                    break;
                case SIDE_SOUTH | SIDE_WEST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_WEST;
                    square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                    x -= 2;
                    y--;
                    break;
                case SIDE_NORTH | SIDE_SOUTH | SIDE_WEST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_NORTH;
                    square_terrain[plane][y][x - 1] = TERRAIN_GRASSLANDS;
                    square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                    x -= 2;
                    y--;
                    break;
                case SIDE_EAST | SIDE_SOUTH | SIDE_WEST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_WEST;
                    square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                    square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                    x -= 2;
                    y--;
                    break;
                case SIDE_NORTH | SIDE_EAST | SIDE_SOUTH | SIDE_WEST:
                    square_terrain[plane][y][x] = TERRAIN_LAKE_MOUTH_NORTH;
                    square_terrain[plane][y][x - 1] = TERRAIN_GRASSLANDS;
                    square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                    square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                    x -= 2;
                    y--;
                    break;
                }
            /* shore tiles where a river can come in from one side only */
            } else if (tile < 0x1F) {
                switch (tile) {
                case 0x03:
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0xDA;
                    break;
                case 0x04:
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0xD9;
                    break;
                case 0x05:
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0xDB;
                    break;
                case 0x0A:
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0xE7;
                    break;
                case 0x0B:
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0xDC;
                    break;
                case 0x0C:
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0xDE;
                    break;
                case 0x10:
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0xE5;
                    break;
                case 0x11:
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0xE8;
                    break;
                case 0x13:
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0xE0;
                    break;
                case 0x14:
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0xDD;
                    break;
                case 0x15:
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0xE6;
                    break;
                case 0x16:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0xE4;
                    break;
                case 0x17:
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0xDF;
                    break;
                case 0x1C:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0xE3;
                    break;
                case 0x1D:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0xE1;
                    break;
                case 0x1E:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0xE2;
                    break;
                }
            /* shore corners, where rivers can come in from two sides */
            } else if (tile >= 0x22 && tile <= 0x32) {
                switch (tile) {
                case 0x22:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0x1E9;
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0x1D9;
                    if (mask == (SIDE_NORTH | SIDE_WEST)) square_terrain[plane][y][x] = 0xC9;
                    break;
                case 0x23:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0x1EA;
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0x1DA;
                    if (mask == (SIDE_NORTH | SIDE_WEST)) square_terrain[plane][y][x] = 0xCA;
                    break;
                case 0x24:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0x1EB;
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0x1DB;
                    if (mask == (SIDE_NORTH | SIDE_WEST)) square_terrain[plane][y][x] = 0xCB;
                    break;
                case 0x25:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0x1EC;
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0x1DC;
                    if (mask == (SIDE_NORTH | SIDE_WEST)) square_terrain[plane][y][x] = 0xCC;
                    break;
                case 0x26:
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0x1ED;
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0x1DD;
                    if (mask == (SIDE_EAST | SIDE_SOUTH)) square_terrain[plane][y][x] = 0xCD;
                    break;
                case 0x27:
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0x1EE;
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0x1DE;
                    if (mask == (SIDE_EAST | SIDE_SOUTH)) square_terrain[plane][y][x] = 0xCE;
                    break;
                case 0x28:
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0x1EF;
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0x1DF;
                    if (mask == (SIDE_EAST | SIDE_SOUTH)) square_terrain[plane][y][x] = 0xCF;
                    break;
                case 0x29:
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0x1F0;
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0x1E0;
                    if (mask == (SIDE_EAST | SIDE_SOUTH)) square_terrain[plane][y][x] = 0xD0;
                    break;
                case 0x2A:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0x1E1;
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0x1F1;
                    if (mask == (SIDE_NORTH | SIDE_EAST)) square_terrain[plane][y][x] = 0xD1;
                    break;
                case 0x2B:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0x1E2;
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0x1F2;
                    if (mask == (SIDE_NORTH | SIDE_EAST)) square_terrain[plane][y][x] = 0xD2;
                    break;
                case 0x2C:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0x1E3;
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0x1F3;
                    if (mask == (SIDE_NORTH | SIDE_EAST)) square_terrain[plane][y][x] = 0xD3;
                    break;
                case 0x2D:
                    if (mask == SIDE_NORTH) square_terrain[plane][y][x] = 0x1E4;
                    if (mask == SIDE_EAST) square_terrain[plane][y][x] = 0x1F4;
                    if (mask == (SIDE_NORTH | SIDE_EAST)) square_terrain[plane][y][x] = 0xD4;
                    break;
                case 0x2E:
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0x1E5;
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0x1F5;
                    if (mask == (SIDE_SOUTH | SIDE_WEST)) square_terrain[plane][y][x] = 0xD5;
                    break;
                case 0x2F:
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0x1E6;
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0x1F6;
                    if (mask == (SIDE_SOUTH | SIDE_WEST)) square_terrain[plane][y][x] = 0xD6;
                    break;
                case 0x30:
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0x1E7;
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0x1F7;
                    if (mask == (SIDE_SOUTH | SIDE_WEST)) square_terrain[plane][y][x] = 0xD7;
                    break;
                case 0x31:
                    if (mask == SIDE_SOUTH) square_terrain[plane][y][x] = 0x1E8;
                    if (mask == SIDE_WEST) square_terrain[plane][y][x] = 0x1F8;
                    if (mask == (SIDE_SOUTH | SIDE_WEST)) square_terrain[plane][y][x] = 0xD8;
                    break;
                }
            } else {
                /* shores facing north and south, then east and west */
                if (tile >= 0x32 && tile <= 0x41) {
                    if (mask == SIDE_NORTH) {
                        square_terrain[plane][y][x] = tile + 0x1E7;
                    } else if (mask == SIDE_SOUTH) {
                        square_terrain[plane][y][x] = tile + 0x1F7;
                    } else if (mask == (SIDE_NORTH | SIDE_SOUTH)) {
                        square_terrain[plane][y][x] = tile + 0x1E7;
                        square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                    }
                }
                if (tile >= 0x42 && tile <= 0x51) {
                    if (mask == SIDE_EAST) {
                        square_terrain[plane][y][x] = tile + 0x207;
                    } else if (mask == SIDE_WEST) {
                        square_terrain[plane][y][x] = tile + 0x1F7;
                    } else if (mask == (SIDE_EAST | SIDE_WEST)) {
                        square_terrain[plane][y][x] = tile + 0x1F7;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                    }
                }
                /* inlets with land on three sides: one river stays, the others end in Grasslands */
                if (tile == 0x52 || tile == 0x56 || tile == 0x5A || tile == 0x5E) {
                    switch (mask) {
                    case SIDE_EAST:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        break;
                    case SIDE_SOUTH:
                        square_terrain[plane][y][x] = tile + 0x172;
                        break;
                    case SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        break;
                    case SIDE_EAST | SIDE_SOUTH:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_EAST | SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_SOUTH | SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_EAST | SIDE_SOUTH | SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    }
                }
                if (tile == 0x53 || tile == 0x57 || tile == 0x5B || tile == 0x5F) {
                    switch (mask) {
                    case SIDE_NORTH:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        break;
                    case SIDE_SOUTH:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        break;
                    case SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x172;
                        break;
                    case SIDE_NORTH | SIDE_SOUTH:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_NORTH | SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x - 1] = TERRAIN_GRASSLANDS;
                        x -= 2;
                        y--;
                        break;
                    case SIDE_SOUTH | SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_NORTH | SIDE_SOUTH | SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x - 1] = TERRAIN_GRASSLANDS;
                        square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                        x -= 2;
                        y--;
                        break;
                    }
                }
                if (tile == 0x54 || tile == 0x58 || tile == 0x5C || tile == 0x60) {
                    switch (mask) {
                    case SIDE_NORTH:
                        square_terrain[plane][y][x] = tile + 0x172;
                        break;
                    case SIDE_EAST:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        break;
                    case SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        break;
                    case SIDE_NORTH | SIDE_EAST:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_NORTH | SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x - 1] = TERRAIN_GRASSLANDS;
                        x -= 2;
                        y--;
                        break;
                    case SIDE_EAST | SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_NORTH | SIDE_EAST | SIDE_WEST:
                        square_terrain[plane][y][x] = tile + 0x172;
                        square_terrain[plane][y][x - 1] = TERRAIN_GRASSLANDS;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        x -= 2;
                        y--;
                        break;
                    }
                }
                if (tile == 0x55 || tile == 0x59 || tile == 0x5D || tile == 0x61) {
                    switch (mask) {
                    case SIDE_NORTH:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        break;
                    case SIDE_EAST:
                        square_terrain[plane][y][x] = tile + 0x172;
                        break;
                    case SIDE_SOUTH:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        break;
                    case SIDE_NORTH | SIDE_EAST:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_NORTH | SIDE_SOUTH:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_EAST | SIDE_SOUTH:
                        square_terrain[plane][y][x] = tile + 0x1B7;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        x--;
                        y--;
                        break;
                    case SIDE_NORTH | SIDE_EAST | SIDE_SOUTH:
                        square_terrain[plane][y][x] = tile + 0x1A7;
                        square_terrain[plane][y][x + 1] = TERRAIN_GRASSLANDS;
                        square_terrain[plane][y + 1][x] = TERRAIN_GRASSLANDS;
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
    int n;

    tries = 0;
    /* on Arcanus the roll gives 0-8, so cases 9-12 never come up */
    for (n = 1; n < 200; n++) {
        if (plane == PLANE_ARCANUS) {
            switch (Roll_Die(9) - 1) {
            case 0:
                landmass_races[n] = RACE_BARBARIAN;
                break;
            case 1:
                landmass_races[n] = RACE_GNOLL;
                break;
            case 2:
                landmass_races[n] = RACE_HALFLING;
                break;
            case 3:
                landmass_races[n] = RACE_HIGH_MEN;
                break;
            case 4:
                landmass_races[n] = RACE_HIGH_MEN;
                break;
            case 5:
                landmass_races[n] = RACE_KLACKON;
                break;
            case 6:
                landmass_races[n] = RACE_LIZARDMAN;
                break;
            case 7:
                landmass_races[n] = RACE_NOMAD;
                break;
            case 8:
                landmass_races[n] = RACE_ORC;
                break;
            case 9:
                landmass_races[n] = RACE_BARBARIAN;
                break;
            case 10:
                landmass_races[n] = RACE_HIGH_MEN;
                break;
            case 11:
                landmass_races[n] = RACE_NOMAD;
                break;
            case 12:
                landmass_races[n] = RACE_HIGH_MEN;
                break;
            }
        } else {
            switch (Roll_Die(5) - 1) {
            case 0:
                landmass_races[n] = RACE_BEASTMEN;
                break;
            case 1:
                landmass_races[n] = RACE_DARK_ELF;
                break;
            case 2:
                landmass_races[n] = RACE_DRACONIAN;
                break;
            case 3:
                landmass_races[n] = RACE_DWARVEN;
                break;
            case 4:
                landmass_races[n] = RACE_TROLL;
                break;
            }
        }
    }
    for (n = 0; n < 15 && tries < 1000; n++) {
    retry:
        tries++;
        x = Roll_Die(54) + 3;
        y = Roll_Die(34) + 3;
        blocked = 0;
        if (square_terrain[plane][y][x] == TERRAIN_OCEAN)
            blocked = 1;
        if (square_terrain[plane][y][x] >= TERRAIN_FIRST_SHORE
            && square_terrain[plane][y][x] <= TERRAIN_LAST_SHORE)
            blocked = 1;
        /* BUG: no neutral city is founded less than 5 squares from where a wizard's fortress stands on
           the other plane either. Unlike the tests below, the fortress test does not compare
           wizard_fortresses[i].plane with plane. Fixed in CP 1.60. */
        for (i = 0; i < num_players; i++)
            if (Approximate_Distance(x, y, wizard_fortresses[i].x, wizard_fortresses[i].y) < 5)
                blocked = 1;
        for (i = 0; i < city_count; i++)
            if (city_list[i].plane == plane &&
                Wrapped_Distance(x, y, city_list[i].x, city_list[i].y, MAP_WIDTH) < 4)
                blocked = 1;
        for (i = 0; i < NUM_NODES; i++)
            if (magic_nodes[i].plane == plane &&
                Approximate_Distance(x, y, magic_nodes[i].x, magic_nodes[i].y) < 4)
                blocked = 1;
        for (i = 0; i < NUM_TOWERS; i++)
            if (Approximate_Distance(x, y, tower_sites[i].x, tower_sites[i].y) < 4)
                blocked = 1;
        for (i = 0; i < NUM_LAIR_SITES; i++)
            if (lair_sites[i].plane == plane &&
                Approximate_Distance(x, y, lair_sites[i].x, lair_sites[i].y) < 4)
                blocked = 1;
        if (tries < 1000 && blocked == 1)
            goto retry;
        if (tries >= 1000)
            return 0;
        forest = Is_Forest_Square(x, y, plane);
        if (plane == PLANE_ARCANUS) {
            switch (Roll_Die(9) - 1) {
            case 0:
                city_list[city_count].race = RACE_BARBARIAN;
                break;
            case 1:
                city_list[city_count].race = RACE_GNOLL;
                break;
            case 2:
                city_list[city_count].race = RACE_HALFLING;
                break;
            case 3:
                if (forest == 1)
                    city_list[city_count].race = RACE_HIGH_ELF;
                else
                    city_list[city_count].race = RACE_HIGH_MEN;
                break;
            case 4:
                city_list[city_count].race = RACE_HIGH_MEN;
                break;
            case 5:
                city_list[city_count].race = RACE_KLACKON;
                break;
            case 6:
                city_list[city_count].race = RACE_LIZARDMAN;
                break;
            case 7:
                city_list[city_count].race = RACE_NOMAD;
                break;
            case 8:
                city_list[city_count].race = RACE_ORC;
                break;
            case 9:
                city_list[city_count].race = RACE_BARBARIAN;
                break;
            case 10:
                city_list[city_count].race = RACE_HIGH_MEN;
                break;
            case 11:
                city_list[city_count].race = RACE_NOMAD;
                break;
            case 12:
                city_list[city_count].race = RACE_HIGH_MEN;
                break;
            }
        } else {
            switch (Roll_Die(5) - 1) {
            case 0:
                city_list[city_count].race = RACE_BEASTMEN;
                break;
            case 1:
                city_list[city_count].race = RACE_DARK_ELF;
                break;
            case 2:
                city_list[city_count].race = RACE_DRACONIAN;
                break;
            case 3:
                city_list[city_count].race = RACE_DWARVEN;
                break;
            case 4:
                city_list[city_count].race = RACE_TROLL;
                break;
            }
        }
        if (Roll_Die(4) > 1)
            city_list[city_count].race = landmass_races[square_landmass[plane][y][x]];
        city_list[city_count].x = x;
        city_list[city_count].y = y;
        city_list[city_count].plane = plane;
        city_list[city_count].owner = PLAYER_NEUTRAL;
        city_list[city_count].population = Roll_Die(4) + (game_difficulty + 1) / 3 + 1;
        if (game_difficulty > DIFFICULTY_NORMAL && Roll_Die(5) == 1)
            city_list[city_count].population = Roll_Die(10) + (game_difficulty + 1) / 3;
        /* BUG: a neutral city founded with 2 or 3 thousand people is called an Outpost, has no garrison, and
           vanishes from the map when a wizard takes it. The size is population / 4, not (population + 3) / 4 as
           everywhere else, so it is CITY_OUTPOST here, and the garrison below is a quarter of the population of
           each kind, none; Resolve_Group_Attack removes a captured city of that size. A city of 5 to 7, 9 to 11
           and so on likewise starts a size too small, until it grows. */
        city_list[city_count].size = city_list[city_count].population / 4;
        city_list[city_count].num_buildings = 0;
        /* no city spells */
        city_list[city_count].city_spells[CITY_SPELL_WALL_OF_DARKNESS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_WALL_OF_FIRE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CHAOS_RIFT] = 0;
        city_list[city_count].city_spells[CITY_SPELL_DARK_RITUALS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_EVIL_PRESENCE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CURSED_LANDS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_PESTILENCE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CLOUD_OF_SHADOW] = 0;
        city_list[city_count].city_spells[CITY_SPELL_ALTAR_OF_BATTLE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_FAMINE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_FLYING_FORTRESS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_DEATH_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CHAOS_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_LIFE_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_SORCERY_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_NATURE_WARD] = 0;
        city_list[city_count].city_spells[CITY_SPELL_NATURES_EYE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_EARTH_GATE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_STREAM_OF_LIFE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_GAIAS_BLESSING] = 0;
        city_list[city_count].city_spells[CITY_SPELL_INSPIRATIONS] = 0;
        city_list[city_count].city_spells[CITY_SPELL_PROSPERITY] = 0;
        city_list[city_count].city_spells[CITY_SPELL_ASTRAL_GATE] = 0;
        city_list[city_count].city_spells[CITY_SPELL_HEAVENLY_LIGHT] = 0;
        city_list[city_count].city_spells[CITY_SPELL_CONSECRATION] = 0;
        city_list[city_count].city_spells[CITY_SPELL_NIGHTSHADE] = 0;
        city_list[city_count].producing = PRODUCING_COMPUTER_CHOOSES;   /* the computer chooses */
        for (i = 0; i < NUM_BUILDINGS; i++)
            city_list[city_count].buildings[i] = NOT_BUILT;
        city_list[city_count].buildings[BUILDING_NONE] = REPLACED;
        /* the bigger the city, the more buildings: each case falls through to the smaller ones */
        switch (city_list[city_count].population) {
        case 14: case 15: case 16: case 17: case 18: case 19:
        case 20: case 21: case 22: case 23: case 24: case 25:
            city_list[city_count].buildings[BUILDING_SHRINE] = BUILT;
        case 13:
            city_list[city_count].buildings[BUILDING_ARMORERS_GUILD] = BUILT;
        case 12:
            city_list[city_count].buildings[BUILDING_FIGHTERS_GUILD] = BUILT;
        case 10:
        case 11:
            city_list[city_count].buildings[BUILDING_CITY_WALLS] = BUILT;
        case 8:
        case 9:
            city_list[city_count].buildings[BUILDING_STABLES] = BUILT;
        case 7:
            city_list[city_count].buildings[BUILDING_GRANARY] = BUILT;
        case 5:
        case 6:
            city_list[city_count].buildings[BUILDING_ARMORY] = BUILT;
        case 4:
            city_list[city_count].buildings[BUILDING_BUILDERS_HALL] = BUILT;
        case 3:
            city_list[city_count].buildings[BUILDING_SMITHY] = BUILT;
        case 2:
            city_list[city_count].buildings[BUILDING_BARRACKS] = BUILT;
        }
        for (forbidden = 0; forbidden
            < race_types[city_list[city_count].race].num_forbidden_buildings; forbidden++)
            city_list[city_count].buildings[race_types[city_list[city_count].race].forbidden_buildings[forbidden]] =
                NOT_BUILT;
        /* drop buildings whose prerequisites the city lacks, then mark those they replace */
        for (i = 1; i <= BUILDING_CITY_WALLS; i++) {
            if (city_list[city_count].buildings[i] == BUILT) {
                if (building_data[i].building_1_or_terrain > BUILDING_TERRAIN_NONE) {
                    /* LATENT BUG: a building that needs a terrain would be kept or dropped by what lies past the
                       city's buildings, not by the other building it needs. building_1_or_terrain is then the
                       terrain, not a building, and building_2 should be looked at. None of the buildings given
                       above needs a terrain. */
                    if (city_list[city_count].buildings[building_data[i].building_1_or_terrain] == NOT_BUILT)
                        city_list[city_count].buildings[i] = NOT_BUILT;
                } else if (city_list[city_count].buildings[building_data[i].building_1_or_terrain] == NOT_BUILT ||
                    city_list[city_count].buildings[building_data[i].building_2] == NOT_BUILT) {
                    city_list[city_count].buildings[i] = NOT_BUILT;
                }
            }
        }
        for (i = 1; i <= BUILDING_CITY_WALLS; i++) {
            if (building_data[i].replaces > 0 && city_list[city_count].buildings[i] == BUILT &&
                city_list[city_count].buildings[building_data[i].replaces] == BUILT)
                city_list[city_count].buildings[building_data[i].replaces] = REPLACED;
        }
        /* the garrison: of the race's normal units the city can build, but not settlers (Create Outpost),
           engineers or ships, the last whose ranged_attack_type is -1 or 100 up, and the last whose is 1-99 */
        melee_unit_type = 0;
        for (i = UNIT_BARBARIAN_SWORDSMEN; i < UNIT_MAGIC_SPIRIT; i++) {
            if (unit_types[i].race == (int)city_list[city_count].race
                && (unit_types[i].building_1_or_portrait == 0
                    || city_list[city_count].buildings[unit_types[i].building_1_or_portrait] == BUILT
                    || city_list[city_count].buildings[unit_types[i].building_1_or_portrait] == REPLACED)
                && (unit_types[i].building_2_or_slots == 0
                    || city_list[city_count].buildings[unit_types[i].building_2_or_slots] == BUILT
                    || city_list[city_count].buildings[unit_types[i].building_2_or_slots] == REPLACED)
                && (unit_types[i].abilities & ABILITY_CREATE_OUTPOST) == 0 && unit_types[i].construction == 0
                && unit_types[i].transport_capacity == 0
                && (unit_types[i].ranged_attack_type == RANGED_NONE
                    || unit_types[i].ranged_attack_type >= RANGED_THROWN))
                melee_unit_type = i;
        }
        ranged_unit_type = 0;
        for (i = UNIT_BARBARIAN_SWORDSMEN; i < UNIT_MAGIC_SPIRIT; i++) {
            if (unit_types[i].race == (int)city_list[city_count].race
                && (unit_types[i].building_1_or_portrait == 0
                    || city_list[city_count].buildings[unit_types[i].building_1_or_portrait] == BUILT
                    || city_list[city_count].buildings[unit_types[i].building_1_or_portrait] == REPLACED)
                && (unit_types[i].building_2_or_slots == 0
                    || city_list[city_count].buildings[unit_types[i].building_2_or_slots] == BUILT
                    || city_list[city_count].buildings[unit_types[i].building_2_or_slots] == REPLACED)
                && (unit_types[i].abilities & ABILITY_CREATE_OUTPOST) == 0 && unit_types[i].construction == 0
                && unit_types[i].transport_capacity == 0 && unit_types[i].ranged_attack_type > 0
                && unit_types[i].ranged_attack_type < RANGED_THROWN)
                ranged_unit_type = i;
        }
        /* a quarter of the population (at most 9) of each, the melee unit type in place of a missing ranged one */
        for (i = 0; i < city_list[city_count].population / 4 && i < MAX_STACK_UNITS; i++)
            Create_Unit(melee_unit_type, PLAYER_NEUTRAL, city_list[city_count].x, city_list[city_count].y,
                city_list[city_count].plane, city_count);
        if (ranged_unit_type == 0) {
            for (i = 0; i < city_list[city_count].population / 4 && i < MAX_STACK_UNITS; i++)
                Create_Unit(melee_unit_type, PLAYER_NEUTRAL, city_list[city_count].x,
                    city_list[city_count].y, city_list[city_count].plane, city_count);
        } else {
            for (i = 0; i < city_list[city_count].population / 4 && i < MAX_STACK_UNITS; i++)
                Create_Unit(ranged_unit_type, PLAYER_NEUTRAL, city_list[city_count].x,
                    city_list[city_count].y, city_list[city_count].plane, city_count);
        }
        Pick_City_Name(city_list[city_count].race, city_list[city_count].name);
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
    char *names;    /* the race's record: NUM_CITY_NAMES names */

    names = Near_Allocate_First(NUM_CITY_NAMES * CITY_NAME_SIZE);
    Load_LBX_Records_To_Buffer("CITYNAME", 0, names, race, 1, NUM_CITY_NAMES * CITY_NAME_SIZE);
    tries = 0;
retry:
    tries++;
    pick = Roll_Die(NUM_CITY_NAMES) - 1;
    for (city = 0; city < city_count; city++) {
        Far_String_Copy(other_name, 0, city_list[city].name);    /* segment 0: DS */
        if (stricmp(other_name, names + pick * CITY_NAME_SIZE) == 0) {
            if (tries < 200) {
                goto retry;
            } else {    /* the cities already passed are not checked again */
                Load_LBX_Records_To_Buffer("CITYNAME", 0, names, Roll_Die(NUM_RACES) - 1, 1,
                    NUM_CITY_NAMES * CITY_NAME_SIZE);
            }
        }
    }
    /* a far pointer of segment 0, which Far_String_Copy takes for DS */
    Far_String_Copy(city_name, names + pick * CITY_NAME_SIZE, 0);
}

/* Clears the plane's square_flags, then joins each two neutral cities of the plane on the same
   landmass and less than 11 apart with a road (enchanted on Myrror) along the straight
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

    for (y = 0; y < MAP_HEIGHT; y++)
        for (x = 0; x < MAP_WIDTH; x++)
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
            if (city_list[city1].owner != PLAYER_NEUTRAL)
                continue;
            if (city_list[city2].owner != PLAYER_NEUTRAL)
                continue;
            if (square_landmass[plane][city1_y][city1_x] != square_landmass[plane][city2_y][city2_x])
                continue;
            if (Approximate_Distance(city1_x, city1_y, city2_x, city2_y) >= 11)
                continue;
            path_length = Get_Wrapped_Line_Path(city1_x, city1_y, city2_x, city2_y, path_xs, path_ys, MAP_WIDTH);
            blocked = 0;
            /* the path's last square is the second city's */
            for (step = 0; step < path_length - 1 && blocked == 0; step++) {
                x = path_xs[step];
                y = path_ys[step];
                if (square_terrain[plane][y][x] >= TERRAIN_FIRST_SHORE
                    && square_terrain[plane][y][x] <= TERRAIN_LAST_SHORE)
                    blocked = 1;
                if (square_terrain[plane][y][x] == TERRAIN_OCEAN)
                    blocked = 1;
                if (square_terrain[plane][y][x] >= 0xD9 && square_terrain[plane][y][x] <= TERRAIN_LAST_RIVER_MOUTH)
                    blocked = 1;
                if (square_terrain[plane][y][x] >= TERRAIN_FIRST_RIVER_MOUTH_2
                    && square_terrain[plane][y][x] <= TERRAIN_OCEAN_2)
                    blocked = 1;
            }
            if (blocked != 0)
                continue;
            for (step = 0; step < path_length - 1; step++) {
                x = path_xs[step];
                y = path_ys[step];
                square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_ROAD;
                if (plane == PLANE_MYRROR)
                    square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_ENCHANTED_ROAD;
            }
        }
    }

    for (city = 0; city < city_count; city++) {
        square_flags[city_list[city].plane][city_list[city].y][city_list[city].x] =
            square_flags[city_list[city].plane][city_list[city].y][city_list[city].x] | SQUARE_ROAD;
        /* BUG: on Myrror the cities' squares get a plain road, not an enchanted one, and the last path
           square looked at gets the enchantment instead (or, if none was, x 60 and y 40, past the end of
           Myrror's square_flags). x and y still hold that path square, not the city's square. Fixed in
           CP 1.60. */
        if (plane == PLANE_MYRROR)
            square_flags[plane][y][x] = square_flags[plane][y][x] | SQUARE_ENCHANTED_ROAD;
    }
}

/* Builds the plane's two 12 x 8 block-exit maps of the kind Find_Block_Route searches: walking_block_exits from
   the walking costs (square_movement_costs layer 1), sailing_block_exits from the sailing costs (layer 5), 96
   bytes a plane. The game saves and loads them, but nothing uses them. */
void far Build_Plane_Block_Exits(int plane)
{
    Map_EMM_Data();     /* square_movement_costs lies in expanded memory */
    Build_Block_Exits(square_movement_costs[plane][MOVE_COST_WALKING][0],
        walking_block_exits + plane * 96);
    Build_Block_Exits(square_movement_costs[plane][MOVE_COST_SAILING][0],
        sailing_block_exits + plane * 96);
}

/* Clears the plane's terrain specials and square_flags, then at every 4th (Arcanus) or 3rd (Myrror)
   row and column picks a random square 1-8 (or 1-6) rows south and columns east of it. One holding
   no lair, tower or city, if Grasslands or (half the time) Forest, first becomes Mountain (3 in 7),
   Hills (3 in 7) or Swamp; then it gets the terrain special of its terrain: Wild Game in Forest,
   Nightshade in Swamp, an ore by Random_Mountain_Terrain_Special or Random_Hills_Terrain_Special in
   Mountain or Hills, Gems or crystals by Random_Desert_Terrain_Special in Desert. */
void far Place_Terrain_Specials(int plane)
{
    int i;
    int grid_x;
    int grid_y;
    int on_site;
    int on_city;
    int spacing;
    int x, y;

    for (y = 0; y < MAP_HEIGHT; y++)
        for (x = 0; x < MAP_WIDTH; x++) {
            square_terrain_specials[plane][y][x] = 0;
            square_flags[plane][y][x] = 0;
        }
    if (plane == PLANE_ARCANUS)
        spacing = 4;
    else
        spacing = 3;
    for (grid_y = 0; grid_y < MAP_HEIGHT; grid_y += spacing)
        for (grid_x = 0; grid_x < MAP_WIDTH; grid_x += spacing) {
            /* a quirk of the original: the square may lie past the map's bottom or east edge */
            y = grid_y + Roll_Die(spacing * 2);
            x = grid_x + Roll_Die(spacing * 2);
            on_city = 0;
            on_site = 0;
            for (i = 0; i < NUM_LAIR_SITES; i++)
                if (lair_sites[i].plane == plane && lair_sites[i].x == x && lair_sites[i].y == y)
                    on_site = 1;
            for (i = 0; i < NUM_TOWERS; i++)
                if (tower_sites[i].x == x && tower_sites[i].y == y)
                    on_site = 1;
            for (i = 0; i < city_count; i++)
                if (city_list[i].plane == plane && city_list[i].x == x && city_list[i].y == y)
                    on_city = 1;
            /* BUG: terrain specials, with the Mountain, Hills or Swamp they bring, land beside the map's
               edges and on the squares picked past them, which the lair, tower and city tests above
               never match: past the east edge, the next row's west end, where a city's or lair's square
               may turn Mountain, Hills or Swamp; past Arcanus's bottom, Myrror's top rows, whose terrain
               may change (Myrror's own pass then clears their specials); past Myrror's, the memory after
               its maps. || where && was meant makes the edge test always true. Fixed in CP 1.60. */
            if (square_terrain_specials[plane][y][x] == 0 && on_city == 0 && on_site == 0
                && (y > 2 || y < MAP_HEIGHT - 2 || x > 2 || x < MAP_WIDTH - 2)) {
                if (Is_Grasslands_Square(x, y, plane) == 1
                    || (Is_Forest_Square(x, y, plane) == 1 && Roll_Die(2) == 1)) {
                    switch (Roll_Die(7)) {
                    case 1:
                        square_terrain[plane][y][x] = TERRAIN_MOUNTAIN;
                        break;
                    case 2:
                        square_terrain[plane][y][x] = TERRAIN_MOUNTAIN;
                        break;
                    case 3:
                        square_terrain[plane][y][x] = TERRAIN_MOUNTAIN;
                        break;
                    case 4:
                        square_terrain[plane][y][x] = TERRAIN_HILLS;
                        break;
                    case 5:
                        square_terrain[plane][y][x] = TERRAIN_HILLS;
                        break;
                    case 6:
                        square_terrain[plane][y][x] = TERRAIN_HILLS;
                        break;
                    case 7:
                        square_terrain[plane][y][x] = TERRAIN_SWAMP;
                        break;
                    }
                }
                if (Is_Forest_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = SPECIAL_WILD_GAME;
                if (Is_Mountain_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = Random_Mountain_Terrain_Special(plane);
                if (Is_Hills_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = Random_Hills_Terrain_Special(plane);
                if (Is_Swamp_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = SPECIAL_NIGHTSHADE;
                if (Is_Desert_Square(x, y, plane) == 1)
                    square_terrain_specials[plane][y][x] = Random_Desert_Terrain_Special(plane);
            }
        }
}

/* Rolls the terrain special for a Desert square, Arcanus rolling 1-9, Myrror 6-10:
   5 Gems, 8 Quork Crystals, 9 Crysx Crystals. */
int far Random_Desert_Terrain_Special(int plane)
{
    int special = 0;
    int roll;

    if (plane == PLANE_ARCANUS)
        roll = Roll_Die(9);
    else
        roll = Roll_Die(5) + 5;
    switch (roll) {
    case 1: case 2: case 3: case 4: case 5: case 6:
        special = SPECIAL_GEMS;
        break;
    case 7: case 8: case 9:
        special = SPECIAL_QUORK_CRYSTALS;
        break;
    case 10:
        special = SPECIAL_CRYSX_CRYSTALS;
        break;
    }
    return special;
}

/* Rolls the terrain special for a Hills square, Arcanus rolling 1-18, Myrror 11-20:
   Iron Ore, Coal, Silver Ore, Gold Ore, Mithril Ore or Adamantium Ore. */
int far Random_Hills_Terrain_Special(int plane)
{
    int special = 0;
    int roll;

    if (plane == PLANE_ARCANUS)
        roll = Roll_Die(18);
    else
        roll = Roll_Die(10) + 10;
    switch (roll) {
    case 1: case 2: case 3: case 4: case 5:
        special = SPECIAL_IRON_ORE; break;
    case 6: case 7: case 8: special = SPECIAL_SILVER_ORE; break;
    case 9: case 10: special = SPECIAL_COAL; break;
    case 11: special = SPECIAL_IRON_ORE; break;
    case 12:
        special = SPECIAL_COAL; break;
    case 13:
        special = SPECIAL_SILVER_ORE; break;
    case 14: case 15: case 16: case 17:
        special = SPECIAL_GOLD_ORE; break;
    case 18: case 19:
        special = SPECIAL_MITHRIL_ORE; break;
    case 20:
        special = SPECIAL_ADAMANTIUM_ORE; break;
    }
    return special;
}

/* Rolls the terrain special for a Mountain square, Arcanus rolling 1-18, Myrror 11-20:
   Iron Ore, Coal, Silver Ore, Gold Ore, Mithril Ore or Adamantium Ore. */
int far Random_Mountain_Terrain_Special(int plane)
{
    int special = 0;
    int roll;

    if (plane == PLANE_ARCANUS)
        roll = Roll_Die(18);
    else
        roll = Roll_Die(10) + 10;
    switch (roll) {
    case 1: case 2: case 3:
        special = SPECIAL_IRON_ORE; break;
    case 4: case 5: special = SPECIAL_SILVER_ORE; break;
    case 6: case 7: case 8: case 9: special = SPECIAL_COAL; break;
    case 10: special = SPECIAL_GOLD_ORE; break;
    case 11: special = SPECIAL_IRON_ORE; break;
    case 12:
        special = SPECIAL_SILVER_ORE; break;
    case 13:
        special = SPECIAL_COAL; break;
    case 14: case 15:
        special = SPECIAL_GOLD_ORE; break;
    case 16: case 17: case 18:
        special = SPECIAL_MITHRIL_ORE; break;
    case 19: case 20:
        special = SPECIAL_ADAMANTIUM_ORE; break;
    }
    return special;
}

/* Leaves both planes unexplored but round the human player's fortress, a rounded patch: its square
   and the 4 beside it explored whole (15), the 4 diagonal squares but for their outer corner, and the
   ring beyond them in the corners they share with the patch (square_explored corners: 1 SW, 2 NW,
   4 NE, 8 SE). Squares off the map's edges are dropped, not wrapped. */
void far Explore_Starting_Area(void)
{
    int x, y;
    int plane, dx;

    for (plane = 0; plane < NUM_PLANES; plane++)
        for (y = 0; y < MAP_HEIGHT; y++)
            for (x = 0; x < MAP_WIDTH; x++)
                square_explored[plane][y][x] = 0;
    plane = wizard_fortresses[PLAYER_HUMAN].plane;
    x = wizard_fortresses[PLAYER_HUMAN].x;
    y = wizard_fortresses[PLAYER_HUMAN].y;
    for (dx = -1; dx <= 1; dx++)
        Set_Square_Explored(plane, x + dx, y, SQUARE_EXPLORED_FULLY);
    for (dx = -1; dx <= 1; dx++)
        Set_Square_Explored(plane, x + dx, y - 1, SQUARE_EXPLORED_FULLY);
    for (dx = -1; dx <= 1; dx++)
        Set_Square_Explored(plane, x + dx, y + 1, SQUARE_EXPLORED_FULLY);
    Set_Square_Explored(plane, x - 1, y - 2, EXPLORED_SE);
    Set_Square_Explored(plane, x, y - 2, EXPLORED_SOUTH);
    Set_Square_Explored(plane, x + 1, y - 2, EXPLORED_SW);
    Set_Square_Explored(plane, x - 1, y + 2, EXPLORED_NE);
    Set_Square_Explored(plane, x, y + 2, EXPLORED_NORTH);
    Set_Square_Explored(plane, x + 1, y + 2, EXPLORED_NW);
    Set_Square_Explored(plane, x - 2, y - 1, EXPLORED_SE);
    Set_Square_Explored(plane, x - 2, y, EXPLORED_EAST);
    Set_Square_Explored(plane, x - 2, y + 1, EXPLORED_NE);
    Set_Square_Explored(plane, x + 2, y - 1, EXPLORED_SW);
    Set_Square_Explored(plane, x + 2, y + 1, EXPLORED_NW);
    Set_Square_Explored(plane, x + 2, y, EXPLORED_WEST);
    Set_Square_Explored(plane, x - 1, y - 1, EXPLORED_ALL_BUT_NW);
    Set_Square_Explored(plane, x - 1, y + 1, EXPLORED_ALL_BUT_SW);
    Set_Square_Explored(plane, x + 1, y + 1, EXPLORED_ALL_BUT_SE);
    Set_Square_Explored(plane, x + 1, y - 1, EXPLORED_ALL_BUT_NE);
}

/* Sets square (x, y)'s square_explored value to corners, the mask of its explored corners (EXPLORED_
   constants), if the square is on the map. */
void far Set_Square_Explored(int plane, int x, int y, int corners)
{
    if (x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT)
        square_explored[plane][y][x] = corners;
}

/* Fills the plane's 6 square_movement_costs layers (MOVE_COST_ constants) from each square's
   terrain_move_costs (TERRSTAT) record; a road square costs 1 in layers 0-4 on Arcanus, 0 on Myrror (its
   roads all enchanted), and cannot be sailed (-1). */
void far Set_Square_Movement_Costs(int plane)
{
    int y;
    int tile;
    register int x;

    Map_EMM_Data();     /* square_movement_costs lies in expanded memory */
    for (y = 0; y < MAP_HEIGHT; y++) {
        for (x = 0; x < MAP_WIDTH; x++) {
            tile = square_terrain[plane][y][x];
            square_movement_costs[plane][MOVE_COST_WALKING][y][x] = terrain_move_costs[tile].walking_cost;
            square_movement_costs[plane][MOVE_COST_CAVALRY][y][x] = terrain_move_costs[tile].cavalry_cost;
            square_movement_costs[plane][MOVE_COST_FORESTER][y][x] = terrain_move_costs[tile].forester_cost;
            square_movement_costs[plane][MOVE_COST_MOUNTAINEER][y][x] = terrain_move_costs[tile].mountaineer_cost;
            square_movement_costs[plane][MOVE_COST_SWIMMING][y][x] = terrain_move_costs[tile].swimming_cost;
            square_movement_costs[plane][MOVE_COST_SAILING][y][x] = terrain_move_costs[tile].sailing_cost;
            if (square_flags[plane][y][x] & SQUARE_ROAD) {
                if (plane == PLANE_ARCANUS) {
                    square_movement_costs[plane][MOVE_COST_WALKING][y][x] = 1;
                    square_movement_costs[plane][MOVE_COST_CAVALRY][y][x] = 1;
                    square_movement_costs[plane][MOVE_COST_FORESTER][y][x] = 1;
                    square_movement_costs[plane][MOVE_COST_MOUNTAINEER][y][x] = 1;
                    square_movement_costs[plane][MOVE_COST_SWIMMING][y][x] = 1;
                } else {
                    square_movement_costs[plane][MOVE_COST_WALKING][y][x] = 0;
                    square_movement_costs[plane][MOVE_COST_CAVALRY][y][x] = 0;
                    square_movement_costs[plane][MOVE_COST_FORESTER][y][x] = 0;
                    square_movement_costs[plane][MOVE_COST_MOUNTAINEER][y][x] = 0;
                    square_movement_costs[plane][MOVE_COST_SWIMMING][y][x] = 0;
                }
                square_movement_costs[plane][MOVE_COST_SAILING][y][x] = -1;
            }
        }
    }
}

/* Returns 1 if the square is one of the Shore tiles 0x62-0xA1, which Set_River_And_Mouth_Tiles has
   no River Mouth tile for (it turns only 3-0x61), else 0; Try_Lay_River lays no river that ends on
   or beside one. */
int far Is_Shore_Without_River_Mouth(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile >= 0x62 && tile <= TERRAIN_LAST_SHORE)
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

/* Adds a unit of unit_type at square (x, y) of the plane for the owner (5 neutral), with magic weapons
   if the owner has Alchemy. With a home city (home_city >= 0: a capital, or the neutral city it
   guards), a Fighters Guild there makes it Regular and a War College Veteran, and Warlord raises its
   level, not its experience, one more (but see the BUG below). Returns 0 for unit type 0, else
   nothing. */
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
    unit_list[unit_count].movement = unit_types[unit_type].movement;
    unit_list[unit_count].unit_type = unit_type;
    unit_list[unit_count].hero_idx = -1;
    unit_list[unit_count].finished = 0;
    unit_list[unit_count].moves = unit_types[unit_type].movement;
    unit_list[unit_count].scouting = unit_types[unit_type].scouting;
    unit_list[unit_count].dest_x = 0;
    unit_list[unit_count].dest_y = 0;
    unit_list[unit_count].order = ORDER_NONE;
    unit_list[unit_count].level = LEVEL_RECRUIT;
    unit_list[unit_count].experience = 0;
    unit_list[unit_count].damage = 0;
    unit_list[unit_count].draw_priority = 0;
    unit_list[unit_count].enchantments = 0;
    unit_list[unit_count].move_blocked = 0;
    unit_list[unit_count].road_turns_left = NOT_BUILDING_ROAD;
    unit_list[unit_count].mutations = 0;
    if (wizard_records[owner].alchemy != 0) {
        unit_list[unit_count].mutations = WEAPON_MAGIC;
    }
    if (home_city >= 0) {
        /* BUG: a wizard's starting units and a neutral city's garrison may start Regular or Veteran,
           though no city at the start has a Fighters Guild or War College. The tests read
           city_list[city_idx], city_idx never set where home_city was meant, so they go by whatever
           city its stray value names. Fixed in CP 1.60 (M792FIX). */
        if (city_list[city_idx].buildings[BUILDING_FIGHTERS_GUILD] > REPLACED) {  /* Fighters Guild: Regular */
            unit_list[unit_count].experience = level_experience[LEVEL_REGULAR];
            unit_list[unit_count].level = LEVEL_REGULAR;
        }
        if (city_list[city_idx].buildings[BUILDING_WAR_COLLEGE] > REPLACED) {  /* War College: Veteran */
            unit_list[unit_count].experience = level_experience[LEVEL_VETERAN];
            unit_list[unit_count].level = LEVEL_VETERAN;
        }
        if (unit_list[unit_count].level > LEVEL_ELITE) {
            unit_list[unit_count].experience = level_experience[LEVEL_ELITE];
            unit_list[unit_count].level = LEVEL_ELITE;
        }
        if (wizard_records[owner].warlord > 0) {
            unit_list[unit_count].level += 1;
        }
    }
    unit_count++;
}

/* Turns about one in five open Ocean squares (tile 0) of both planes into the other open Ocean tile,
   0x259. Its second test, for Myrror's Ocean as the map's drawing numbers it (0x2FA, turned into
   0x2FA + 0x259), matches no square: square_terrain numbers both planes' tiles alike. */
void far Vary_Ocean_Squares(void)
{
    int plane, y;
    int x;

    /* BUG: Ocean squares in the westmost column turn into the other open Ocean tile 9 times in 25, not
       1 in 5. The loops' <= take in one row and one column past the map's edges: the extra column is
       the next row's first square, which so gets a second roll; Arcanus's extra row is Myrror's first,
       which holds no Ocean; Myrror's extra row lies past its maps, where words of 0 or 0x2FA, in the
       spare end of their block, the next block's header and Arcanus's walking_block_exits, may change,
       but nothing reads those. Fixed in CP 1.60. */
    for (plane = 0; plane < NUM_PLANES; plane++)
        for (y = 0; y <= MAP_HEIGHT; y++)
            for (x = 0; x <= MAP_WIDTH; x++) {
                if (square_terrain[plane][y][x] == TERRAIN_OCEAN && Roll_Die(5) == 1)
                    square_terrain[plane][y][x] = TERRAIN_OCEAN_2;
                if (square_terrain[plane][y][x] == NUM_TERRAINS && Roll_Die(5) == 1)
                    square_terrain[plane][y][x] = NUM_TERRAINS + TERRAIN_OCEAN_2;
            }
}

/*
 * Returns 1 if square (x, y) of the plane is ocean or shore, else 0: its square_terrain tile, mod
 * 0x2FA (one plane's tiles), in 0-0xA1 but for tile 1 (Grasslands), 0xC5-0xE8, 0x1C4-0x1D3 or
 * 0x1D9-0x259. x does not wrap round the map; world generation tests its squares with it.
 */
int far Square_Is_Ocean_Or_Shore(int x, int y, int plane)
{
    int tile;

    tile = square_terrain[plane][y][x] % NUM_TERRAINS;
    if (tile == TERRAIN_GRASSLANDS_5)
        return 0;
    if (tile < TERRAIN_GRASSLANDS)
        return 1;
    if (tile > TERRAIN_LAST_RIVER && tile < TERRAIN_FIRST_RIVER_2)
        return 1;
    if (tile > TERRAIN_LAST_DESERT_EDGE && tile < TERRAIN_FIRST_RIVER_3)
        return 1;
    if (tile > TERRAIN_LAST_RIVER_3 && tile < TERRAIN_FIRST_TUNDRA_EDGE)
        return 1;
    return 0;
}

/* Returns 1 if one of the 30 nodes stands on square (x, y) of the plane, else 0. */
int far Node_At_Square(int x, int y, int plane)
{
    int i;

    for (i = 0; i < NUM_NODES; i++)
        if (magic_nodes[i].x == x && magic_nodes[i].y == y && magic_nodes[i].plane == plane)
            return 1;
    return 0;
}

/* Returns 1 if one of the 6 towers, which stand on both planes, is on square (x, y), else 0. */
int far Tower_At_Square(int x, int y)
{
    int i;

    for (i = 0; i < NUM_TOWERS; i++)
        if (tower_sites[i].x == x && tower_sites[i].y == y)
            return 1;
    return 0;
}

/* Returns 1 if the square is Forest, else 0; unlike Square_Is_Forest, a
   Nature node does not count. */
int far Is_Forest_Square(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile == TERRAIN_FOREST || tile == TERRAIN_FOREST_2 || tile == TERRAIN_FOREST_3)
        return 1;
    return 0;
}

/* Returns 1 if the square is a River (Square_Is_River's tiles and the first River Mouth) or
   TERRAIN_NEW_RIVER, which Try_Lay_River marks a new river's squares with; else 0. That mark counts
   only as river tile 0xEE, itself mod NUM_TERRAINS: the test for it, after the mod, never holds. */
int far Is_River_Square(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile > TERRAIN_FOREST_3 && tile < TERRAIN_LAKE_MOUTH_NORTH)
        return 1;
    if (tile > TERRAIN_LAST_RIVER_MOUTH && tile < TERRAIN_FIRST_MOUNTAIN_EDGE)
        return 1;
    if (tile > TERRAIN_LAST_RIVER_MOUTH_2 && tile < TERRAIN_FIRST_RIVER_MOUTH_3)
        return 1;
    if (tile == TERRAIN_NEW_RIVER)
        return 1;
    return 0;
}

/* Returns 1 if the square is one of the ocean or shore tiles 0xC9-0xE8, 0x1C4-0x1D3 or 0x1D9-0x258,
   else 0; no routine calls it. */
int far Unused_Shore_Test(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile > TERRAIN_LAKE_MOUTH_SOUTH && tile < TERRAIN_FIRST_RIVER_2)
        return 1;
    if (tile > TERRAIN_LAST_DESERT_EDGE && tile < TERRAIN_FIRST_RIVER_3)
        return 1;
    if (tile > TERRAIN_LAST_RIVER_3 && tile < TERRAIN_OCEAN_2)
        return 1;
    return 0;
}

/* Returns 1 if the square is one of the ocean or shore tiles 2-0xA1, 0xC9-0xE8, 0x1C4-0x1D3 or
   0x1D9-0x258 (Square_Is_Ocean_Or_Shore's less 0, 0xC5-0xC8 and 0x259), else 0; no routine calls it. */
int far Unused_Ocean_Or_Shore_Test(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile > 1 && tile < TERRAIN_GRASSLANDS)
        return 1;
    if (tile > TERRAIN_LAKE_MOUTH_SOUTH && tile < TERRAIN_FIRST_RIVER_2)
        return 1;
    if (tile > TERRAIN_LAST_DESERT_EDGE && tile < TERRAIN_FIRST_RIVER_3)
        return 1;
    if (tile > TERRAIN_LAST_RIVER_3 && tile < TERRAIN_OCEAN_2)
        return 1;
    return 0;
}

/* Returns 1 if the square is Mountain, else 0; unlike Square_Is_Mountain,
   a Chaos node or Volcano does not count. */
int far Is_Mountain_Square(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile == TERRAIN_MOUNTAIN || (tile > TERRAIN_LAST_RIVER_2 && tile < TERRAIN_FIRST_HILLS_EDGE))
        return 1;
    return 0;
}

/* Returns 1 if the square is Hills, else 0. */
int far Is_Hills_Square(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile == TERRAIN_HILLS || (tile > TERRAIN_LAST_MOUNTAIN_EDGE && tile < TERRAIN_FIRST_DESERT_EDGE))
        return 1;
    return 0;
}

/* Returns 1 if the square is Swamp, else 0. */
int far Is_Swamp_Square(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile == TERRAIN_SWAMP_2 || tile == TERRAIN_SWAMP_3 || tile == TERRAIN_SWAMP)
        return 1;
    return 0;
}

/* Returns 1 if the square is Desert, else 0. */
int far Is_Desert_Square(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile == TERRAIN_DESERT || tile == TERRAIN_DESERT_2 || tile == TERRAIN_DESERT_3
        || tile == TERRAIN_DESERT_4 || (tile > TERRAIN_LAST_HILLS_EDGE && tile < TERRAIN_FIRST_RIVER_MOUTH_2))
        return 1;
    return 0;
}

/* Returns 1 if the square is Grasslands (any of its five tiles), else 0; unlike
   Square_Is_Grasslands, a Sorcery node does not count. */
int far Is_Grasslands_Square(int x, int y, int plane)
{
    int tile = square_terrain[plane][y][x] % NUM_TERRAINS;

    if (tile == TERRAIN_GRASSLANDS || tile == TERRAIN_GRASSLANDS_2 || tile == TERRAIN_GRASSLANDS_3
        || tile == TERRAIN_GRASSLANDS_4 || tile == TERRAIN_GRASSLANDS_5)
        return 1;
    return 0;
}

/* Returns the square's food in halves, by its terrain: 3 Grasslands, 1 Forest, Hills and Shore, 4
   River (the first run of River Mouths among them) and Sorcery and Nature nodes, 0 open Ocean and
   the rest. */
int far Square_Food_In_Halves(int x, int y, int plane)
{
    int half_food;
    int tile;

    half_food = 0;
    tile = square_terrain[plane][y][x];
    if (tile == TERRAIN_OCEAN)
        return 0;
    if (tile >= TERRAIN_OCEAN_2)       /* open Ocean, Tundra */
        return 0;
    else if (tile == TERRAIN_GRASSLANDS_5)
        half_food = 3;
    else if (tile < TERRAIN_GRASSLANDS)    /* shore */
        half_food = 1;
    else if (tile > TERRAIN_LAST_RIVER_3)   /* shore */
        half_food = 1;
    else if (tile > TERRAIN_LAST_RIVER_MOUTH_2)
        half_food = 4;
    else if (tile > TERRAIN_LAST_DESERT_EDGE)   /* shore */
        half_food = 1;
    else if (tile > TERRAIN_LAST_HILLS_EDGE)   /* Desert */
        return 0;
    else if (tile > TERRAIN_LAST_MOUNTAIN_EDGE)   /* Hills */
        half_food = 1;
    else if (tile > TERRAIN_LAST_RIVER_2)   /* Mountain */
        return 0;
    else if (tile > TERRAIN_FOREST_3)    /* River, and River Mouth 0xC5-0xE8 */
        half_food = 4;
    else switch (tile) {
    case TERRAIN_GRASSLANDS: case TERRAIN_GRASSLANDS_2: case TERRAIN_GRASSLANDS_3:
    case TERRAIN_GRASSLANDS_4:
        half_food = 3;
        break;
    case TERRAIN_FOREST: case TERRAIN_FOREST_2: case TERRAIN_FOREST_3:
        half_food = 1;
        break;
    case TERRAIN_MOUNTAIN:
        half_food = 0;
        break;
    case TERRAIN_DESERT: case TERRAIN_DESERT_2: case TERRAIN_DESERT_3: case TERRAIN_DESERT_4:
        half_food = 0;
        break;
    case TERRAIN_SWAMP: case TERRAIN_SWAMP_2: case TERRAIN_SWAMP_3:
        half_food = 0;
        break;
    case TERRAIN_TUNDRA: case TERRAIN_TUNDRA_2: case TERRAIN_TUNDRA_3:
        half_food = 0;
        break;
    case TERRAIN_SORCERY_NODE:
        half_food = 4;
        break;
    case TERRAIN_NATURE_NODE:
        half_food = 4;
        break;
    case TERRAIN_CHAOS_NODE:
        half_food = 0;
        break;
    case TERRAIN_VOLCANO:
        half_food = 0;
        break;
    case TERRAIN_HILLS:
        half_food = 1;
        break;
    }
    return half_food;
}

/* Returns the food of the city area around square (x, y) of the plane, in whole units, from each
   square's Square_Food_In_Halves (Grasslands 3, Forest 1, River 4); rates a wizard's fortress site. */
int far Get_City_Area_Food(int x, int y, int plane)
{
    int num_squares, xs[MAX_AREA_SQUARES], ys[MAX_AREA_SQUARES];
    int half_food, i;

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
    int num_squares, dx, dy, col;

    num_squares = 0;
    for (dy = -2; dy <= 2; dy++) {
        row = y + dy;
        if (row >= 0 && row < MAP_HEIGHT) {
            first_dx = -2;
            last_dx = 2;
            if (dy == -2 || dy == 2) {
                first_dx = -1;
                last_dx = 1;
            }
            for (dx = first_dx; dx <= last_dx; dx++) {
                col = x + dx;
                if (col < 0) col += MAP_WIDTH;
                if (col >= MAP_WIDTH) col -= MAP_WIDTH;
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

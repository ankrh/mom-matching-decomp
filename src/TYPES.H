/* MoM 1.31's constants and record layouts, which GLOBALS.H includes first. A field keeps one type
   throughout; one that nothing reads has a name beginning unused_. */
#ifndef TYPES_H
#define TYPES_H

#define NUM_BOOK_REALMS  5     /* the realms with spell books: all but Arcane */
#define NUM_BOOK_VARIANTS 11  /* the books a row of them can show */

/* One TERRSTAT record per terrain square picture: the cost of entering it for each movement
   mode, in half movement points (a road on Arcanus costs 1); -1 cannot be entered. */
struct Terrain_Move_Cost {
    char cavalry_cost;
    char walking_cost;
    char forester_cost;
    char mountaineer_cost;
    char swimming_cost;
    char sailing_cost;
};
/* Bits of a map square's square_flags (its low three bits hold a volcano's owner + 1). */
#define SQUARE_ROAD            0x08
#define SQUARE_ENCHANTED_ROAD  0x10  /* with SQUARE_ROAD: an enchanted road, costing no movement */
#define SQUARE_CORRUPTION      0x20
/* Bits of a map square's square_terrain_specials (its low four bits hold a mineral). */
#define SPECIAL_WILD_GAME_OVERLAY 0x10  /* with SPECIAL_WILD_GAME: a second picture drawn over it; nothing sets it */
#define SPECIAL_WILD_GAME  0x40
#define SPECIAL_NIGHTSHADE 0x80
/* Bit of a tile's first byte in terrain_picture_table (its low seven bits hold its first EMS page). */
#define TERRAIN_PICTURE_ANIMATED 0x80  /* an animated tile: its 4 frames follow one another, terrain_frame
                                          picking one */
/* Bits of an ai_square_threats entry. */
#define AI_THREAT_STRENGTH 0x3FFF  /* the strength of others there / 10 */
#define AI_THREAT_AT_PEACE 0x4000  /* a unit there is of a wizard the player is not hostile to */
#define AI_THREAT_SITE     0x8000  /* a city, lair or node stands on the square */
/* Bits of a 5 x 5 block's byte in a 12 x 8 block-exit map (walking_block_exits, sailing_block_exits):
   an exit lets a path cross from the block into its neighbor; an open edge has a passable square
   beside one of the neighbor's. */
#define BLOCK_EXIT_NORTH 0x01
#define BLOCK_EXIT_EAST  0x02
#define BLOCK_EXIT_SOUTH 0x04
#define BLOCK_EXIT_WEST  0x08
#define BLOCK_EDGE_NORTH 0x10
#define BLOCK_EDGE_EAST  0x20
#define BLOCK_EDGE_SOUTH 0x40
#define BLOCK_EDGE_WEST  0x80
struct Credits_Line { char *role; char *name; };
/* A hero's starting stats, one per hero unit type, from which Init_Hero_Stats fills hero_stats. */
struct Hero_Template {
    int random_abilities;     /* how many random hero ability picks */
    int random_ability_kind;  /* a PICKS_ constant */
    long abilities;           /* hero ability flags before the picks, bits as in Hero_Stats */
    int caster;               /* Caster rank before the picks, 0 none */
    int spell_1;              /* spell_data indices, 0 none */
    int spell_2;
    int spell_3;
    int spell_4;
};
struct Item_Power_Record {                /* an ITEMPOW.LBX record */
    char name[18];
    int item_types;                   /* bit n set: allowed on item type n (Sword .. Plate Mail) */
    int cost;                   /* mana; doubled for a Misc item's bonus */
    signed char group;           /* powers sharing it exclude each other, POWER_GROUP_FREE excepted; a bonus's names it
                                    ("of Strength") */
    char realm;                   /* whose spell books it needs: the index of a wizard's spell_books */
    signed char spell_books;           /* spell books the power needs */
    long power_bit;                  /* the power's bit in an item's powers */
};
struct Item_Data {
    char name[30];
    int picture;                          /* ITEMS.LBX entry; also picks a Misc item's kind */
    signed char slot;                     /* an ITEM_SLOT_ constant */
    signed char type;                     /* ITEM_ constants */
    int cost;                             /* <= 0: record unused */
    signed char attack, to_hit, defense;
    signed char movement;                 /* in whole moves; doubled when copied to an Item_Record */
    signed char resistance, spell_skill, spell_save;
    unsigned char spell;                  /* spell_data index, 0 none */
    signed char charges;
    long powers;
    signed char required_spell_books[NUM_BOOK_REALMS];  /* by realm: Nature, Sorcery, Chaos, Life, Death */
    signed char artifact;                 /* 1 if a power costs over 200: Create Artifact's, not Enchant Item's */
};
/* A preset wizard: name, realm book counts, special ability (-1 for none). */
struct Preset_Wizard {
    char name[10];
    int spell_books[NUM_BOOK_REALMS];  /* by PRESET_ constants */
    int retort;          /* a RETORT_ constant; -1 none */
};
/* Terrain: square_terrain's tiles, the pictures of TERRAIN.LBX. Myrror's tiles follow Arcanus's NUM_TERRAINS
   in the pictures and colors; square_terrain numbers both planes' alike. The numbered names are more
   pictures of the same terrain. */
#define TERRAIN_OCEAN            0
#define TERRAIN_OCEAN_2          0x259
#define TERRAIN_GRASSLANDS       0x0A2
#define TERRAIN_GRASSLANDS_2     0x0AC
#define TERRAIN_GRASSLANDS_3     0x0AD
#define TERRAIN_GRASSLANDS_4     0x0B4
#define TERRAIN_GRASSLANDS_5     1  /* no routine puts it on a square */
#define TERRAIN_FOREST           0x0A3
#define TERRAIN_FOREST_2         0x0B7
#define TERRAIN_FOREST_3         0x0B8
#define TERRAIN_MOUNTAIN         0x0A4
#define TERRAIN_HILLS            0x0AB
#define TERRAIN_DESERT           0x0A5
#define TERRAIN_DESERT_2         0x0AE
#define TERRAIN_DESERT_3         0x0AF
#define TERRAIN_DESERT_4         0x0B0
#define TERRAIN_LONE_DESERT      0x134  /* a Desert square with none beside it */
#define TERRAIN_SWAMP            0x0A6
#define TERRAIN_SWAMP_2          0x0B1
#define TERRAIN_SWAMP_3          0x0B2
#define TERRAIN_TUNDRA           0x0A7
#define TERRAIN_TUNDRA_2         0x0B5
#define TERRAIN_TUNDRA_3         0x0B6
#define TERRAIN_VOLCANO          0x0B3
#define TERRAIN_SORCERY_NODE     0x0A8
#define TERRAIN_NATURE_NODE      0x0A9
#define TERRAIN_CHAOS_NODE       0x0AA
#define TERRAIN_LAKE             0x012  /* a one-square lake: ocean with land on every side */
#define TERRAIN_LAKE_MOUTH_WEST  0x0C5  /* a lake with a river on that side */
#define TERRAIN_LAKE_MOUTH_NORTH 0x0C6
#define TERRAIN_LAKE_MOUTH_EAST  0x0C7
#define TERRAIN_LAKE_MOUTH_SOUTH 0x0C8
#define TERRAIN_NEW_RIVER        1000  /* marks a river being laid, before it gets its tile */
/* Runs of terrain tiles: each by which of the eight squares around it have other terrain (an EDGE)
   or land, and by the sides its rivers leave on. */
#define TERRAIN_FIRST_SHORE         2
#define TERRAIN_LAST_SHORE          0x0A1
#define TERRAIN_FIRST_RIVER         0x0B9
#define TERRAIN_LAST_RIVER          0x0C4
#define TERRAIN_FIRST_RIVER_MOUTH   0x0C5
#define TERRAIN_LAST_RIVER_MOUTH    0x0E8
#define TERRAIN_FIRST_RIVER_2       0x0E9
#define TERRAIN_LAST_RIVER_2        0x102
#define TERRAIN_FIRST_MOUNTAIN_EDGE 0x103
#define TERRAIN_LAST_MOUNTAIN_EDGE  0x112
#define TERRAIN_FIRST_HILLS_EDGE    0x113
#define TERRAIN_LAST_HILLS_EDGE     0x123
#define TERRAIN_FIRST_DESERT_EDGE   0x124
#define TERRAIN_LAST_DESERT_EDGE    0x1C3
#define TERRAIN_FIRST_RIVER_MOUTH_2 0x1C4
#define TERRAIN_LAST_RIVER_MOUTH_2  0x1D3
#define TERRAIN_FIRST_RIVER_3       0x1D4
#define TERRAIN_LAST_RIVER_3        0x1D8
#define TERRAIN_FIRST_RIVER_MOUTH_3 0x1D9
#define TERRAIN_LAST_RIVER_MOUTH_3  0x258
#define TERRAIN_FIRST_TUNDRA_EDGE   0x25A
#define TERRAIN_LAST_TUNDRA_EDGE    0x2F9
#define NUM_TERRAINS                762  /* one plane's */
/* Random events; EVENTS.LBX holds the picture of event n at entry n - 1. */
#define EVENT_NONE                (-1)
#define EVENT_METEOR              1
#define EVENT_THE_GIFT            2
#define EVENT_DISJUNCTION         3
#define EVENT_DIPLOMATIC_MARRIAGE 4
#define EVENT_EARTHQUAKE          5
#define EVENT_PIRATES             6
#define EVENT_PLAGUE              7
#define EVENT_REBELLION           8
#define EVENT_DONATION            9
#define EVENT_DEPLETION           10
#define EVENT_NEW_MINE            11
#define EVENT_POPULATION_BOOM     12
#define EVENT_GOOD_MOON           13
#define EVENT_BAD_MOON            14
#define EVENT_RED_CONJUNCTION     15
#define EVENT_GREEN_CONJUNCTION   16
#define EVENT_BLUE_CONJUNCTION    17
#define EVENT_MANA_SHORT          18
#define NUM_EVENTS                18
/* The state of a random event (the _status fields of Random_Events). */
#define EVENT_STATUS_NONE    0
#define EVENT_STATUS_NEW     1  /* struck this turn */
#define EVENT_STATUS_LASTING 2
#define EVENT_STATUS_OFF     3  /* random events are switched off */
/* The message shown for a random event: its record among the event's 7 in EVENTMSG.LBX. */
#define EVENT_MESSAGE_HUMAN_PLAYER 0
#define EVENT_MESSAGE_ENDED        1
#define EVENT_MESSAGE_EVERY_WIZARD 3
#define EVENT_MESSAGE_OTHER_WIZARD 4
/* event_player when an event strikes every wizard. */
#define EVENT_PLAYER_ALL 99
/* Difficulty. */
#define DIFFICULTY_INTRO      0
#define DIFFICULTY_EASY       1
#define DIFFICULTY_NORMAL     2
#define DIFFICULTY_HARD       3
#define DIFFICULTY_IMPOSSIBLE 4
#define NUM_DIFFICULTIES      5
/* Land size. */
#define LAND_SMALL  0
#define LAND_MEDIUM 1
#define LAND_LARGE  2
/* Magic intensity. */
#define MAGIC_WEAK     0
#define MAGIC_NORMAL   1
#define MAGIC_POWERFUL 2
/* Minerals: the low four bits of a square's terrain special. */
#define SPECIAL_IRON_ORE       1
#define SPECIAL_COAL           2
#define SPECIAL_SILVER_ORE     3
#define SPECIAL_GOLD_ORE       4
#define SPECIAL_GEMS           5
#define SPECIAL_MITHRIL_ORE    6
#define SPECIAL_ADAMANTIUM_ORE 7
#define SPECIAL_QUORK_CRYSTALS 8
#define SPECIAL_CRYSX_CRYSTALS 9
#define SPECIAL_MINERAL_MASK   0x0F
/* The classes Terrain_Class sorts terrain into, to fit a square's tile to its neighbors. */
#define TERRAIN_CLASS_NONE     0  /* a node, a volcano or off the map */
#define TERRAIN_CLASS_WATER    1  /* ocean or shore */
#define TERRAIN_CLASS_LAND     2  /* any other land, rivers too */
#define TERRAIN_CLASS_DESERT   3
#define TERRAIN_CLASS_HILLS    4
#define TERRAIN_CLASS_MOUNTAIN 5
#define TERRAIN_CLASS_TUNDRA   6
/* The surveyor's terrains. */
#define SURVEY_OCEAN       0
#define SURVEY_GRASSLANDS  1
#define SURVEY_FOREST      2
#define SURVEY_MOUNTAIN    3
#define SURVEY_DESERT      4
#define SURVEY_SWAMP       5
#define SURVEY_TUNDRA      6
#define SURVEY_SHORE       7
#define SURVEY_RIVER_MOUTH 8
#define SURVEY_HILLS       10
#define SURVEY_PLAINS      11
#define SURVEY_RIVER       12
#define SURVEY_VOLCANO     13
/* What the surveyor finds on a square besides a terrain special: these plus the site's number. */
#define SURVEY_LAIR      100  /* plus the lair's type */
#define SURVEY_NODE      200  /* plus its index in magic_nodes */
#define SURVEY_CITY      300  /* plus its index in city_list */
#define SURVEY_CORRUPTED 1000  /* plus SQUARE_CORRUPTION and the city's code */
/* Why a city cannot be built on a square (City_Site_Problem). */
#define SITE_PROBLEM_NONE      0
#define SITE_PROBLEM_WATER     1
#define SITE_PROBLEM_LAIR      2
#define SITE_PROBLEM_TOWER     3
#define SITE_PROBLEM_NODE      4
#define SITE_PROBLEM_CITY_NEAR 5  /* less than 3 squares away */
/* Diplomacy messages: entries of DIPLOMSG.LBX. */
#define MESSAGE_NONE                        0
#define MESSAGE_THANKS_FOR_TRIBUTE          1
#define MESSAGE_OFFERS_GOLD_FOR_WAR         2
#define MESSAGE_THANKS_FOR_SPELL_TRIBUTE    3
#define MESSAGE_TREATY_BROKEN               5
#define MESSAGE_WARNS_OF_TROOPS             7  /* at peace; 7 to 14 name what angers the wizard */
#define MESSAGE_WARNS_OF_ATTACKED_TROOPS    8
#define MESSAGE_WARNS_OF_ATTACKED_CITY      9
#define MESSAGE_WARNS_OF_SPELL_OF_MASTERY   10
#define MESSAGE_WARNS_OF_SUMMONING          11
#define MESSAGE_WARNS_OF_GLOBAL_ENCHANTMENT 12
#define MESSAGE_WARNS_OF_CITY_SPELL         13
#define MESSAGE_WARNS_OF_EXPANSION          14
#define MESSAGE_GREETING                    15  /* plus the wizard's personality */
#define MESSAGE_ENDS_TREATY                 30
#define MESSAGE_DECLARES_WAR                39
#define MESSAGE_DECLARES_WAR_FROM_BOREDOM   40
#define MESSAGE_DECLARES_WAR_TIRED_OF_PEACE 41
#define MESSAGE_GREETS_WARMLY               42
#define MESSAGE_GREETS_GRUDGINGLY           43
#define MESSAGE_REFUSES_AUDIENCE            44
#define MESSAGE_PROPOSES_WIZARD_PACT        45
#define MESSAGE_PROPOSES_ALLIANCE           46
#define MESSAGE_ASKS_TO_TURN_ON_WIZARD      47
#define MESSAGE_PROPOSES_SPELL_EXCHANGE     48
#define MESSAGE_PROPOSES_PEACE              49
#define MESSAGE_BEGS_FOR_PEACE              50
#define MESSAGE_AGREES_TO_WIZARD_PACT       51
#define MESSAGE_AGREES_TO_ALLIANCE          52
#define MESSAGE_AGREES_TO_PEACE             53
#define MESSAGE_THANKS_FOR_SPELL            54
#define MESSAGE_BREAKS_ALLIANCE             55
#define MESSAGE_GOES_TO_WAR                 56
#define MESSAGE_NOT_INTERESTED              57
#define MESSAGE_REFUSES_OVER_BROKEN_TREATY  58  /* 58 to 66 name the grievance */
#define MESSAGE_REFUSES_OVER_EXPANSION      66
#define MESSAGE_IGNORES_THREAT              67
#define MESSAGE_YIELDS_GOLD                 69
#define MESSAGE_YIELDS_SPELL                70
#define MESSAGE_TIRED_OF_TALKING            71
#define MESSAGE_WANTS_NO_SPELL              72
#define MESSAGE_TROOPS_NEAR_CITY            73
/* What the diplomacy screen does (diplomacy_mode). */
#define DIPLOMACY_MENU     0  /* the human player chooses what to propose */
#define DIPLOMACY_REFUSED  1  /* the wizard refuses to talk */
#define DIPLOMACY_PROPOSAL 2  /* the wizard makes a proposal */
#define DIPLOMACY_MESSAGE  6  /* the wizard only says something */
/* What a computer wizard proposes to the human player. */
#define PROPOSAL_NONE           0
#define PROPOSAL_WIZARD_PACT    1
#define PROPOSAL_ALLIANCE       2
#define PROPOSAL_SPELL_EXCHANGE 5
/* The game's screens (cur_screen). */
#define SCREEN_CITY          0
#define SCREEN_LOAD_SAVE     1
#define SCREEN_ARMY_LIST     2
#define SCREEN_CITY_LIST     3
#define SCREEN_QUIT          4
#define SCREEN_MAIN          5
#define SCREEN_MAGIC         6
#define SCREEN_ROAD_BUILDING 7
#define SCREEN_BUILD         8
#define SCREEN_HERO_ITEMS    9
#define SCREEN_NEXT_TURN     10
#define SCREEN_SPELL_BOOK    12
#define SCREEN_ADVISOR       14
#define SCREEN_DIPLOMACY     15
/* How the next screen appears (screen_transition). */
#define TRANSITION_NONE         0
#define TRANSITION_WIPE         1
#define TRANSITION_FADE_IN      2
#define TRANSITION_DISSOLVE     3
#define TRANSITION_ZOOM         4
#define TRANSITION_PALETTE_ONLY 5
#define TRANSITION_DUE          1   /* in MAGIC.EXE, which knows no kinds: a fade in is due */
/* What a combat is fought for (combat_target_type). */
#define COMBAT_TARGET_NONE  (-1)
#define COMBAT_TARGET_UNITS 0  /* units in the open */
#define COMBAT_TARGET_CITY  1
#define COMBAT_TARGET_LAIR  5
/* What an overland spell is cast at (spell_target_kind). */
#define TARGET_FRIENDLY_UNIT  0
#define TARGET_FRIENDLY_GROUP 1
#define TARGET_ENEMY_UNIT     2
#define TARGET_ENEMY_GROUP    3
#define TARGET_SQUARE         4
#define TARGET_FRIENDLY_CITY  5
#define TARGET_ENEMY_CITY     6
#define TARGET_NODE           7
/* What stands on the combat map (Combat_Map's structure). */
#define STRUCTURE_NONE           0
#define STRUCTURE_OUTPOST        1
#define STRUCTURE_CITY           2
#define STRUCTURE_FORTRESS_CITY  3
#define STRUCTURE_RUINS          4
#define STRUCTURE_TOWER          5
#define STRUCTURE_CAVE           6
#define STRUCTURE_ANCIENT_TEMPLE 7
#define STRUCTURE_ABANDONED_KEEP 8
#define STRUCTURE_SORCERY_NODE   9
#define STRUCTURE_CHAOS_NODE     10
#define STRUCTURE_NATURE_NODE    11
#define STRUCTURE_FALLEN_TEMPLE  12
/* Where a combat is fought, when its map is built. */
#define COMBAT_SITE_OPEN          0
#define COMBAT_SITE_OUTPOST       1
#define COMBAT_SITE_CITY          2
#define COMBAT_SITE_FORTRESS_CITY 3
#define COMBAT_SITE_LAIR          4  /* plus the lair's type */
/* What the main screen's special button orders (special_action). */
#define SPECIAL_ACTION_NONE       (-1)
#define SPECIAL_ACTION_BUILD_ROAD 0
#define SPECIAL_ACTION_OUTPOST    1
#define SPECIAL_ACTION_PURIFY     2
#define SPECIAL_ACTION_MELD       9
/* A plane's map. */
#define MAP_WIDTH      60
#define MAP_HEIGHT     40
#define MAP_VIEW_WIDTH  12   /* the main screen's map view, in squares */
#define MAP_VIEW_HEIGHT 10
#define MAP_VIEW_TOP    20   /* its first pixel row, below the menu bar */
#define MAP_SQUARE_WIDTH  20 /* of the map view, in pixels */
#define MAP_SQUARE_HEIGHT 18
#define MINIMAP_LEFT    251  /* the main screen's minimap, in pixels, one to a square */
#define MINIMAP_TOP     21
#define MINIMAP_WIDTH   58
#define MINIMAP_HEIGHT  30
#define CITY_MAP_SQUARES 5   /* the city screen's map, wide and high */
#define NUM_LANDMASSES 60  /* those the computer wizards plan for, 0 the sea */
/* Limits of the game's tables. */
#define MAX_UNITS        1000
#define MAX_UNITS_FOR_COMPUTER 950  /* above it the computer wizards add none */
#define MAX_UNITS_FOR_ALL 980  /* above it only combats and lairs add any */
#define MAX_CITIES       100
#define MAX_BATTLE_UNITS 36
#define MAX_FIGURE_PICTURES 18 /* figure_pictures: pictures of battle units held at a time */
#define MAX_REPORT_ITEMS 20  /* of each kind, in the turn report */
#define MAX_EMM_HANDLES  40  /* LBX files held in EMM */
#define MAX_STACK_UNITS  9   /* on one square */
#define MAX_HIRED_HEROES 6   /* of each wizard */
#define MAX_AI_GROUPS    80  /* the computer's, while it plans */
#define MAX_AI_ENEMY_GROUPS 240  /* likewise */
#define MAX_AI_PICKUPS   15  /* points where its transports pick units up */
#define MAX_CITY_POPULATION 25 /* in thousands */
#define ROAD_CONNECTION_BYTES 13 /* a bit for each city */
#define NUM_WALL_SECTIONS 14 /* of a Wall of Fire or Darkness in combat */
#define MAX_AREA_SQUARES 25  /* room for the 21 squares of a city's area */
#define MAX_AI_TARGETS   25  /* the computer's, at a time */
#define BARRING_WARDS    180 /* in path_x, by realm: 1 where that realm's Spell Ward bars a group */
#define MAX_OPPONENTS    4   /* the wizards the player can meet */
#define MAX_MAINTENANCE_ROWS 17  /* of the breakdown of a city's building maintenance, before "More" */
#define FIRST_GAME_YEAR  1400
#define MONTHS_PER_YEAR  12  /* a turn is a month */
#define DIPLOMSG_VARIANTS 15  /* DIPLOMSG.LBX's records of each message */
#define WALL_SPELL_FIRE     1  /* bits of Build_Combat_Map's wall_spells */
#define WALL_SPELL_DARKNESS 2
#define MAX_RELATIONS    100   /* Harmony; Hate is -MAX_RELATIONS */
#define MIN_INTEREST     (-200)  /* of a wizard in a treaty, an exchange or peace */
#define MAX_TREATY_INTEREST 120
#define MAX_PEACE_INTEREST  200
#define WAR_PEACE_INTEREST  (-130)  /* in peace, as a war begins */
#define ABILITIES_PER_PAGE 8       /* of the unit view */
#define HERO_FIRST_PAGE_ABILITIES 4  /* below a hero's items */
#define MAX_POPUP_POWERS 5    /* of an item, in its popup */
#define WALKING_STEPS    8    /* of animation, from one combat square to the next */
#define NO_MOVES_FOUND   1000 /* more moves than any unit has: the least of a group before its first unit */
/* How a battle unit's hit figures are drawn in a melee (melee_animation). */
#define MELEE_ANIMATION_NONE     0
#define MELEE_ANIMATION_ATTACKER 1
#define MELEE_ANIMATION_DEFENDER 2
/* What Battle_Unit_Defense finds the unit has against the attack. */
#define IMMUNE_NO              0
#define IMMUNE_NORMAL_WEAPONS  1
#define IMMUNE_YES             2
/* The picture drawn over a battle unit for a spell on it (combat_spell_pictures). */
#define SPELL_PICTURE_NONE       (-1)
#define SPELL_PICTURE_VERTIGO    0
#define SPELL_PICTURE_CONFUSION  1
#define SPELL_PICTURE_WHIRLWIND  2
#define SPELL_PICTURE_MIND_STORM 3
#define SPELL_PICTURE_SHATTER    4
#define SPELL_PICTURE_WEAKNESS   5
#define SPELL_PICTURE_MIND_TWIST 6
#define SPELL_PICTURE_WEB        7
#define NUM_SPELL_PICTURES       8
#define MAX_CACHED_STEPS 35  /* of a path in path_cache */
#define MAX_CACHED_PATHS 140 /* in path_cache */
#define MAX_VORTEXES     10
#define MAX_REALM_BOOKS  11  /* spell books of one realm */
#define NUM_RESEARCH_CHOICES 8 /* spells offered for research at a time */
#define SPELLS_PER_PAGE  6   /* of the spell book */
#define SPELLS_PER_RESEARCH_PAGE 4  /* of the Apprentice and research book */
#define NUM_ITEM_TYPES   10
#define NUM_DAMAGE_KINDS 3    /* DAMAGE_ constants */
#define NUM_VAULT_ITEMS  4    /* a wizard's vault holds */
#define NUM_FACINGS      8
#define NUM_MISSILE_PICTURES 15 /* rows of missile_pictures */
#define NUM_COMBAT_STAT_ICONS 18
#define NUM_RELATION_LEVELS 11 /* of relations, Hate to Harmony, each with its name and pictures */
#define MAX_MENU_OPTIONS 7    /* on the diplomacy screen */
#define NUM_SETTINGS_OPTIONS 18 /* the on and off ones in one run of the settings */
#define MAX_CASTABLE_SPELLS 92 /* in a computer wizard\'s list of combat spells */
#define NUM_HERO_ITEMS   3    /* a hero can carry */
#define NUM_HERO_SPELLS  4    /* a hero can know */
#define MAX_ITEM_CHARGES 4    /* of the spell in an item */
#define NUM_CITY_NAMES   20   /* of each race, in CITYNAME.LBX */
#define CITY_NAME_SIZE   14
#define NUM_BREAKDOWN_ROWS 15 /* of a city resource, one per source */
#define NUM_HERO_ABILITIES 23 /* of the tables of abilities a unit's view lists */
#define NUM_LISTED_ABILITIES 15
#define NUM_LISTED_IMMUNITIES 10
#define NUM_SPELL_ABILITIES 8
#define NUM_ATTACK_FLAGS 11
#define NUM_CHAOS_CHANNEL_ABILITIES 3
#define NUM_RANGED_ATTACK_ABILITIES 6
#define NUM_LISTED_COMBAT_SPELLS 15
#define NUM_ITEM_ENCHANTMENTS 21
#define MAX_LISTED_ABILITIES 40  /* in a unit's view */
#define ARMY_LIST_ROWS   6    /* of groups, shown at a time */
#define CITY_LIST_ROWS   9    /* shown at a time */
#define CITY_LIST_SPELLS 8    /* the cities screen shows of a city */
#define MAX_BUILD_CHOICES 20  /* of units and buildings a city may produce */
#define MAX_UNIT_BUILD_CHOICES 12
#define MAX_CITY_VIEW_AREAS 72 /* to click in the city view */
#define MAX_LISTED_ENCHANTMENTS 96 /* the magic screen has room for, all wizards' together */
#define MAGIC_SCREEN_ENCHANTMENTS 18 /* it shows at a time */
#define MAX_LANDMASS_SQUARES 1600 /* a plane's, in the computer players' lists */
#define CITY_SPELL_ROWS  6    /* of a city's spells, shown at a time */
#define NUM_ARCANIAN_RACES 9    /* the races a new game offers without Myrran */
#define NUM_MYRRAN_RACES   5
#define NUM_RACES        14  /* of townsfolk */
#define NUM_PERSONALITIES 6
#define NUM_OBJECTIVES   5
#define NUM_PLAYERS      6   /* five wizards and the neutral player */
#define NUM_PLANES       2
#define NUM_NODES        30
#define NUM_ARCANUS_NODES 16  /* the first ones; the rest are on Myrror */
#define NUM_TOWERS       6
#define NUM_LAIR_SITES   102
#define FIRST_NODE_LAIR  12  /* among the lair sites: after the towers of both planes */
#define FIRST_RANDOM_LAIR 42 /* after the nodes */
#define NUM_WEAK_LAIRS   32  /* the last of the random lairs */
#define MAX_NODE_AURA    20  /* squares */
#define UNIT_RECORDS     1009 /* in unit_list, MAX_UNITS and spare */
#define ITEM_RECORDS     138  /* in item_list, 132 items and spare */
#define MAX_ITEMS        132
#define SCRATCH_ITEM     136  /* item_list's record for random and premade items; SCRATCH_ITEM - player
                                 for the item a computer wizard makes */
#define DESIGNED_ITEM    137  /* the one the player is designing */
#define NUM_ITEM_PICTURES 116
#define NUM_PREMADE_ITEMS 250 /* ITEMDATA.LBX's */
#define MAX_GOLD         30000
#define MAX_MANA         30000
#define TREASURY_LIMIT   32000 /* of gold or mana while a turn's income is added, before the cut to MAX_GOLD
                                  and MAX_MANA */
#define ITEM_NAME_WIDTH  26    /* characters the item name field takes */
#define LISTED_POWER_ENTRIES 54 /* of the new item screen's powers, gaps included */
#define EDITOR_POWER_ENTRIES 68 /* of ITEMMAKE.EXE's */
#define EDITOR_POWER_ROWS 12   /* its third column shows at a time */
#define SPELL_LIST_ROWS  14    /* of spells to embed in an item, in each of a page's two columns */
#define EDITOR_SPELL_LIST_ROWS 13 /* in ITEMMAKE.EXE */
#define SCREEN_WIDTH     320
#define SCREEN_HEIGHT    200
#define NUM_COLORS       256
#define TREASURE_RETORT  100  /* plus the retort, among the realms of the books a lair holds */
#define POWER_STILL_LISTED 100  /* added to a chosen item power while the powers are listed anew */
#define UNITS1_PICTURES  120  /* unit types whose pictures are in UNITS1.LBX, the rest in UNITS2.LBX */
#define NEAR_BUFFER_SIZE 0x1130
#define NEAR_TEXT_SIZE   0x100  /* the near buffer's start, kept for message text */
#define EMM_PAGE_SIZE    0x4000
#define HISTORIAN_TURNS  288 /* turns the Historian's graph holds */
/* The battlefield's size in squares, [y][x]. */
#define COMBAT_MAP_WIDTH  21
#define COMBAT_MAP_HEIGHT 22

/* The combat spells' caster: a battle unit's index, or this plus the player's number for a wizard. */
#define CASTER_WIZARD 20

#define COST_IMPASSABLE 0xFF  /* move cost of a square the unit cannot enter; path cost of one not reached */

/* A combat target or combat_grid square that is no battle unit: a city wall to attack, or a spell's
   target when it is cast on a square or on none. */
#define HEALED_BY_HEALER 66  /* in unit_heal_divisors: the mark of a unit a Healer tended this turn */
#define NOT_A_UNIT 99

/* The way a battle unit or a missile faces on the screen. */
#define FACING_UP         0
#define FACING_UP_RIGHT   1
#define FACING_RIGHT      2
#define FACING_DOWN_RIGHT 3
#define FACING_DOWN       4
#define FACING_DOWN_LEFT  5
#define FACING_LEFT       6
#define FACING_UP_LEFT    7

/* What is done to a battle unit's picture as it is drawn. */
#define PICTURE_EFFECT_NONE        0
#define PICTURE_EFFECT_GRAY        1  /* Black Sleep */
#define PICTURE_EFFECT_UNUSED_TINT 2
#define PICTURE_EFFECT_WARPED      3  /* a red tint: Warp Creature */
#define PICTURE_EFFECT_SILHOUETTE  4  /* an invisible unit the player can see */
#define PICTURE_EFFECT_HIDDEN      5  /* an invisible unit the player cannot */

/* The combat report's heading: how the combat ended for the human player. */
#define COMBAT_REPORT_WON            1
#define COMBAT_REPORT_LOST           2
#define COMBAT_REPORT_FLED           3
#define COMBAT_REPORT_OUT_OF_TURNS   4
#define COMBAT_REPORT_ENEMY_FLED     5
#define COMBAT_REPORT_WON_2          6
#define COMBAT_REPORT_LOST_2         7
#define COMBAT_REPORT_CITY_CONQUERED 12
/* What monsters did with a city they took, for the combat report. */
#define RAIDED_CITY_LEFT      666
#define RAIDED_CITY_UNDECIDED 667  /* the report then decides it */
#define RAIDED_CITY_RUINED    668
/* Apply_Mana_Leak's side when both sides leak; else it is a wizard. */
#define LEAKING_BOTH_SIDES 666

/* How a computer wizard means to treat another wizard. */
#define HOSTILITY_NONE        0
#define HOSTILITY_HOSTILE     2
#define HOSTILITY_WAR         3
#define HOSTILITY_ALL_OUT_WAR 4

/* Why a unit in the turn report was disbanded. */
#define DISBANDED_NO_FOOD  0
#define DISBANDED_NO_GOLD  1
#define DISBANDED_NO_MANA  2
#define DISBANDED_FOR_ROOM 3
#define DISBANDED_DROWNED  4  /* the unit carrying it was destroyed */

#define SPELLS_PER_REALM 40  /* spell n of a realm is spell realm * 40 + n */
#define SPELLS_PER_RARITY 10 /* common, uncommon, rare and very rare, in this order */
#define NUM_RARITIES     4

/* An entry of map_view_squares from this up is a city; below it, a unit. */
#define MAP_VIEW_CITY 1000  /* plus its index in city_list */
#define MAP_VIEW_NODE 1100  /* plus its index in magic_nodes */
/* The nearest thing found so far, when none is: farther than any distance on the map. */
#define NO_DISTANCE 1000
/* A control that is not on the screen. */
#define NO_CONTROL (-1000)
/* The game's key codes, which Read_Game_Key turns keystrokes into; other keys keep their ASCII code. */
#define GAME_KEY_LEFT      0x01
#define GAME_KEY_RIGHT     0x02
#define GAME_KEY_UP        0x03
#define GAME_KEY_DOWN      0x04
#define GAME_KEY_PGUP      0x05
#define GAME_KEY_PGDN      0x06
#define GAME_KEY_HOME      0x07
#define GAME_KEY_END       0x08
#define GAME_KEY_INS       0x09
#define GAME_KEY_DEL       0x0A
#define GAME_KEY_BACKSPACE 0x0B
#define GAME_KEY_ENTER     0x0C
#define GAME_KEY_TAB       0x0D
#define GAME_KEY_KEYPAD_9  0x19
#define GAME_KEY_KEYPAD_7  0x1A
#define GAME_KEY_ESC       0x1B
#define GAME_KEY_KEYPAD_1  0x1C
#define GAME_KEY_KEYPAD_3  0x1D
#define GAME_KEY_KEYPAD_5  0x1E
#define GAME_KEY_F11       '\x91'
#define GAME_KEY_F12       '\x92'

/* The same keys as the strings that hotkeys are given by. */
#define HOTKEY_LEFT      "\x01"
#define HOTKEY_RIGHT     "\x02"
#define HOTKEY_UP        "\x03"
#define HOTKEY_DOWN      "\x04"
#define HOTKEY_PGUP      "\x05"
#define HOTKEY_PGDN      "\x06"
#define HOTKEY_F1        "\x0E"
#define HOTKEY_F2        "\x0F"
#define HOTKEY_F3        "\x10"
#define HOTKEY_F4        "\x11"
#define HOTKEY_F5        "\x12"
#define HOTKEY_F6        "\x13"
#define HOTKEY_F7        "\x14"
#define HOTKEY_F8        "\x15"
#define HOTKEY_F9        "\x16"
#define HOTKEY_F10       "\x17"
#define HOTKEY_KEYPAD_9  "\x19"
#define HOTKEY_KEYPAD_7  "\x1A"
#define HOTKEY_ESC       "\x1B"
#define HOTKEY_KEYPAD_1  "\x1C"
#define HOTKEY_KEYPAD_3  "\x1D"

/* Where Move_Group_One_Square moves a group, by the numeric keypad's keys. */
#define KEYPAD_SOUTHWEST 1
#define KEYPAD_SOUTH     2
#define KEYPAD_SOUTHEAST 3
#define KEYPAD_WEST      4
#define KEYPAD_EAST      6
#define KEYPAD_NORTHWEST 7
#define KEYPAD_NORTH     8
#define KEYPAD_NORTHEAST 9
/* Mouse pointers (Mouse_Region's cursor). */
#define CURSOR_NONE            0
#define CURSOR_HAND            1
#define CURSOR_SPELL           2
#define CURSOR_NOT_ALLOWED     3
#define CURSOR_RANGED_ATTACK   4
#define CURSOR_MELEE_ATTACK    5
#define CURSOR_WAIT            6
#define CURSOR_MOVE            7
#define CURSOR_SPELL_ANIMATION 9  /* the first of 5 frames */
/* Pieces of music: entries of MUSIC.LBX. */
#define MUSIC_SPELL              0  /* plus the realm: Arcane, Chaos, Death, Life, Nature, Sorcery */
#define MUSIC_CITY_CURSE         6  /* likewise */
#define MUSIC_SPELL_OF_MASTERY   12
#define MUSIC_SUMMONING          13  /* plus the spell's rarity */
#define MUSIC_SPELL_FAILURE      17
#define MUSIC_GLOBAL_ENCHANTMENT 19  /* plus the enchantment */
#define MUSIC_NEW_SPELL          40
#define MUSIC_WIZARD_PLEASED     41  /* plus twice the portrait */
#define MUSIC_WIZARD_ANGRY       42  /* likewise */
#define MUSIC_WIZARD_COMBAT      71  /* the first of the 2 for each portrait */
#define MUSIC_BACKGROUND_GOOD    99
#define MUSIC_BACKGROUND_NEUTRAL 100
#define MUSIC_BACKGROUND_BAD     101
#define MUSIC_COMBAT             102  /* the first of 2, against neutrals */
#define MUSIC_MAIN_MENU          104
#define MUSIC_SITE_DISCOVERY     105
#define MUSIC_GOOD_EVENT         106
#define MUSIC_NEW_OUTPOST        107
#define MUSIC_BUILDING_FINISHED  108
#define MUSIC_VICTORY            109
#define MUSIC_DEFEAT             110
#define MUSIC_MASTERY_DEFEAT     111
#define MUSIC_INTRO              112
#define MUSIC_BAD_EVENT          114
#define MUSIC_LEVEL_UP           115
/* Sounds: entries of SOUNDFX.LBX. */
#define SOUND_INTRO_SPEECH_1   115
#define SOUND_INTRO_SPEECH_2   4
#define SOUND_INTRO_SPEECH_3   116
#define SOUND_INTRO_SPEECH_4   1
#define SOUND_INTRO_SPEECH_5   118
#define SOUND_INTRO_SPEECH_6   3
#define SOUND_WARNING          0
#define SOUND_BUTTON_CLICK     2
#define SOUND_VORTEX           7
#define SOUND_TELEPORT         11
#define SOUND_TUNNELING        12
#define SOUND_ROCK             15
#define SOUND_CANNON           16
#define SOUND_BOW              17
#define SOUND_SLING            18
#define SOUND_LIGHTNING        19
#define SOUND_FIREBALL         20
#define SOUND_ILLUSION         21
#define SOUND_DEATH_BOLT       22
#define SOUND_ICE_BOLT         23
#define SOUND_HOLY             24
#define SOUND_DARK_ELF         25
#define SOUND_SPRITE           26
#define SOUND_LIGHTNING_BOLT   27
#define SOUND_FEMALE_SCREAM    34
#define SOUND_MALE_SCREAM      35
#define SOUND_SILENCE          106  /* played to stop another */
#define SOUND_COMBAT_SUMMONING 107
/* The sound cards by INSTALL's codes, as CONFIG.MOM has them (Sound_Config). */
#define CARD_NONE           0
#define CARD_PC_SPEAKER     1
#define CARD_ADLIB          0x10
#define CARD_SOUND_BLASTER  0x12
#define CARD_SB_PRO_EARLY   0x18
#define CARD_PRO_AUDIO      0x19  /* Pro Audio Spectrum */
#define CARD_SB_PRO_LATER   0x20
#define CARD_PRO_AUDIO_PLUS 0x21  /* Pro Audio Spectrum Plus or 16 */
#define CARD_ADLIB_GOLD     0x22  /* not in INSTALL's menu */
#define CARD_MT32           0x30  /* Roland MT-32 */
#define CARD_LAPC1          0x31  /* Roland LAPC-1 or CM-32L */
#define CARD_GENERAL_MIDI   0x38
/* The sound drivers: driver n's music part is SNDDRV.LBX entry 2n - 2 and its digitized sound part entry 2n - 1. */
#define DRIVER_NONE           0
#define DRIVER_PC_SPEAKER     1  /* plays no music */
#define DRIVER_ADLIB          2
#define DRIVER_SOUND_BLASTER  3
#define DRIVER_SB_PRO_EARLY   4
#define DRIVER_SB_PRO_LATER   5
#define DRIVER_PRO_AUDIO      6
#define DRIVER_PRO_AUDIO_PLUS 7
#define DRIVER_ADLIB_GOLD     8
#define DRIVER_MT32           9
#define DRIVER_GENERAL_MIDI   10
/* The BLASTER variable's card types (T). */
#define BLASTER_1         1  /* Sound Blaster 1.0 or 1.5 */
#define BLASTER_PRO_EARLY 2
#define BLASTER_2         3  /* Sound Blaster 2.0 */
#define BLASTER_PRO_LATER 4  /* Sound Blaster Pro 2, and later cards */
/* What the sound drivers play (sound_mode, playback_mode). */
#define PLAY_NOTHING          0
#define PLAY_SOUNDS           1  /* digitized sound only */
#define PLAY_MUSIC_AND_SOUNDS 2
/* A piece of music's state, from AIL_sequence_status. */
#define SEQUENCE_PLAYING 1
#define SEQUENCE_DONE    2
/* Why the game quits over sound (Quit_With_Sound_Error). */
#define SOUND_ERROR_NO_BLASTER       0  /* no BLASTER variable */
#define SOUND_ERROR_MUSIC_DRIVER     1
#define SOUND_ERROR_DIGI_DRIVER      2
#define SOUND_ERROR_NOT_XMIDI_DRIVER 3
#define SOUND_ERROR_NOT_DSP_DRIVER   4
#define SOUND_ERROR_MUSIC_SETTINGS   5  /* no music card at INSTALL's settings or the driver's */
#define SOUND_ERROR_NO_MUSIC_CARD    6
#define SOUND_ERROR_DIGI_SETTINGS    7
#define SOUND_ERROR_NO_DIGI_CARD     8
#define SOUND_ERROR_NOT_SOUND_FILE   9
#define SOUND_ERROR_NO_MUSIC_DATA    10
#define SOUND_ERROR_SEQUENCE         11
#define SOUND_ERROR_TIMBRE           12
#define SOUND_ERROR_NO_SOUND_DATA    13
#define SOUND_ERROR_ENTRY_TYPE       14
#define SOUND_ERROR_NOT_SOUND_FILE_2 15  /* as SOUND_ERROR_NOT_SOUND_FILE, playing sounds only */
#define SOUND_ERROR_NO_SOUND_DATA_2  16
/* Why the game quits over an LBX file (Quit_With_LBX_Error). */
#define LBX_ERROR_NOT_FOUND               1
#define LBX_ERROR_CORRUPTED               2
#define LBX_ERROR_LOW_MEMORY              3
#define LBX_ERROR_SPACE_CORRUPTED         4
#define LBX_ERROR_SPACE_TOO_SMALL         5
#define LBX_ERROR_NOT_LBX                 7
#define LBX_ERROR_NO_ENTRY                8
#define LBX_ERROR_RECORD_SIZE             9
#define LBX_ERROR_NO_RECORD               10
#define LBX_ERROR_EMM_RELOAD              11
#define LBX_ERROR_LOW_EMM                 12
#define LBX_ERROR_NOT_PICTURES            13
#define LBX_ERROR_UNUSED_LOW_RESERVED_EMM 14
#define LBX_ERROR_LOW_RESERVED_EMM        15
#define LBX_ERROR_FRAME_TOO_LARGE         16
/* Why the game quits over memory (Allocation_Error). */
#define MEMORY_ERROR_LOW_MEMORY      1
#define MEMORY_ERROR_SPACE_TOO_SMALL 2
#define MEMORY_ERROR_SPACE_CORRUPTED 3
#define MEMORY_ERROR_LOW_EMM         4
/* Where an LBX entry is loaded. */
#define LOAD_ALLOCATE 0  /* into new memory */
#define LOAD_TO_SPACE 1  /* to a space's start, over what it held */
#define LOAD_APPEND   2  /* after the blocks a space already holds */
/* What AIL_describe_driver gives as a driver's type. */
#define XMIDI_DRIVER 3
#define DSP_DRIVER   2  /* digitized sound */
/* What a sound entry of an LBX file holds. */
#define ENTRY_MUSIC 1  /* XMIDI */
#define ENTRY_SOUND 2  /* VOC */
/* What controls the pointer (input_mode). */
#define INPUT_KEYBOARD   0
#define INPUT_MOUSE      1
#define INPUT_KEYBOARD_2 2
/* The city screen's resource breakdowns (Run_Resource_Breakdown). */
#define BREAKDOWN_FOOD_EATEN   0
#define BREAKDOWN_FOOD_SURPLUS 1
#define BREAKDOWN_PRODUCTION   2
#define BREAKDOWN_MAINTENANCE  3
#define BREAKDOWN_GOLD         4
#define BREAKDOWN_POWER        5
#define BREAKDOWN_RESEARCH     6
#define NUM_BREAKDOWNS         7
/* The rows of each breakdown, in the order of their labels in LISTDAT.LBX. */
#define FOOD_ROW_FARMERS               0
#define FOOD_ROW_ANIMISTS_GUILD        1
#define FOOD_ROW_GRANARY               2
#define FOOD_ROW_FARMERS_MARKET        3
#define FOOD_ROW_FORESTERS_GUILD       4
#define FOOD_ROW_WILD_GAME             5
#define FOOD_ROW_GAIAS_BLESSING        6
#define FOOD_ROW_FAMINE                7  /* a loss */
#define PRODUCTION_ROW_WORKERS         0
#define PRODUCTION_ROW_FARMERS         1  /* half a point each */
#define PRODUCTION_ROW_TERRAIN         2
#define PRODUCTION_ROW_SAWMILL         3
#define PRODUCTION_ROW_FORESTERS_GUILD 4
#define PRODUCTION_ROW_MINERS_GUILD    5
#define PRODUCTION_ROW_MECHANICIANS_GUILD 6
#define PRODUCTION_ROW_GAIAS_BLESSING  7
#define PRODUCTION_ROW_INSPIRATIONS    8
#define PRODUCTION_ROW_CURSED_LANDS    9  /* a loss */
#define GOLD_ROW_TAXES                 0  /* doubled for Dwarven */
#define GOLD_ROW_TRADE_GOODS           1
#define GOLD_ROW_SILVER_ORE            2
#define GOLD_ROW_GOLD_ORE              3
#define GOLD_ROW_GEMS                  4
#define GOLD_ROW_MINERS_GUILD          5
#define GOLD_ROW_ROADS_AND_SHORE       6  /* and a river; +50% for Nomad */
#define GOLD_ROW_MARKETPLACE           7
#define GOLD_ROW_BANK                  8
#define GOLD_ROW_MERCHANTS_GUILD       9
#define GOLD_ROW_PROSPERITY            10
#define POWER_ROW_FORTRESS             0  /* its owner's spell books, +5 on Myrror */
#define POWER_ROW_RACE                 1  /* of the townsfolk's magical races */
#define POWER_ROW_SHRINE               2
#define POWER_ROW_TEMPLE               3
#define POWER_ROW_PARTHENON            4
#define POWER_ROW_CATHEDRAL            5
#define POWER_ROW_ALCHEMISTS_GUILD     6
#define POWER_ROW_WIZARDS_GUILD        7  /* its upkeep, drawn as a minus */
#define POWER_ROW_MITHRIL_ORE          8
#define POWER_ROW_ADAMANTIUM_ORE       9
#define POWER_ROW_QUORK_CRYSTALS       10
#define POWER_ROW_CRYSX_CRYSTALS       11
#define POWER_ROW_MINERS_GUILD         12
#define POWER_ROW_DARK_RITUALS         13
#define POWER_ROW_EVIL_PRESENCE        14  /* a loss */
#define RESEARCH_ROW_LIBRARY           0
#define RESEARCH_ROW_SAGES_GUILD       1
#define RESEARCH_ROW_UNIVERSITY        2
#define RESEARCH_ROW_WIZARDS_GUILD     3
/* What a hero's item slot holds, and where an item goes. */
#define ITEM_SLOT_SWORD          1  /* sword, mace or axe */
#define ITEM_SLOT_BOW            2  /* those or a bow */
#define ITEM_SLOT_SWORD_OR_STAVE 3  /* sword, mace, axe, staff or wand */
#define ITEM_SLOT_STAVE          4  /* staff or wand */
#define ITEM_SLOT_ARMOR          5  /* shield, chain mail or plate mail */
#define ITEM_SLOT_MISC           6
/* A unit's weapons, in the MUTATION_WEAPON bits of its mutations. */
#define WEAPON_NORMAL     0
#define WEAPON_MAGIC      1
#define WEAPON_MITHRIL    2
#define WEAPON_ADAMANTIUM 3
/* A battle unit's weapon_quality. */
#define QUALITY_NORMAL     0
#define QUALITY_ENCHANTED  1  /* of a hero or fantastic creature, or enchanted */
#define QUALITY_MAGIC      2
#define QUALITY_MITHRIL    3
#define QUALITY_ADAMANTIUM 4
/* What a confused battle unit does this turn (confusion). */
#define CONFUSED_MOVES_AT_RANDOM 1
#define CONFUSED_CHANGES_SIDE    2
/* The combat map's squares within a city's walls, and those of the walls' gate. */
#define CITY_MIN_X 5
#define CITY_MAX_X 8
#define CITY_MIN_Y 10
#define CITY_MAX_Y 13
#define CITY_SQUARES 4  /* the block's width and height */
/* The square the site's building stands on: a fortress, outpost, node or lair. */
#define STRUCTURE_X 6
#define STRUCTURE_Y 11
#define COMBAT_RIGHT_HALF_X 11  /* the first column of the battlefield's right half */
#define COMBAT_HOUSE_PICTURES 5 /* in each house set */
#define CITY_GATE_X 8
#define CITY_GATE_Y 12
/* The wizards' portraits, and the preset_wizards of that look. */
#define PORTRAIT_MERLIN 0
#define PORTRAIT_RAVEN  1
#define PORTRAIT_SHAREE 2
#define PORTRAIT_LO_PAN 3
#define PORTRAIT_JAFAR  4
#define PORTRAIT_OBERIC 5
#define PORTRAIT_RJAK   6
#define PORTRAIT_SSSRA  7
#define PORTRAIT_TAURON 8
#define PORTRAIT_FREYA  9
#define PORTRAIT_HORUS  10
#define PORTRAIT_ARIEL  11
#define PORTRAIT_TLALOC 12
#define PORTRAIT_KALI   13
#define PORTRAIT_CUSTOM 14
#define NUM_PORTRAITS   14
#define PORTRAIT_ROWS   7    /* of the Select Wizard screen, in two columns */
#define PORTRAIT_FRAMES 24   /* in which a wizard appears for diplomacy */
/* The players' banners. */
#define BANNER_BLUE    0
#define BANNER_GREEN   1
#define BANNER_PURPLE  2
#define BANNER_RED     3
#define BANNER_YELLOW  4
#define BANNER_NEUTRAL 5
#define NUM_BANNERS    5
/* A Preset_Wizard's spell_books, not in the REALM_ order. */
#define PRESET_LIFE    0
#define PRESET_SORCERY 1
#define PRESET_NATURE  2
#define PRESET_DEATH   3
#define PRESET_CHAOS   4
/* The spell book's sections, when it is not ordered by realm. */
#define SECTION_SPECIAL     0
#define SECTION_SUMMONING   1
#define SECTION_ENCHANTMENT 2
#define SECTION_CITY        3
#define SECTION_UNIT        4
#define SECTION_COMBAT      5
#define SECTION_ANY         (-1)  /* any section or realm */
/* Where a spell may be cast. The first three both overland, at five times the cost, and in combat. */
#define ELIGIBILITY_COMBAT_ONLY   (-1)  /* and -2 */
#define ELIGIBILITY_BOTH          0
#define ELIGIBILITY_OVERLAND_ONLY 1
#define ELIGIBILITY_PROTECTION    2     /* the resistance, immunity and flight enchantments */
#define ELIGIBILITY_COMBAT_WALL   3     /* Wall of Fire and Wall of Darkness */
#define ELIGIBILITY_SAME_COST     4     /* both, at one cost: Word of Recall, Disenchant Area and True */
#define ELIGIBILITY_NOT_IN_BOOKS  5     /* listed neither overland nor in combat: Spell of Return */
/* A building's lot in the city view, in squares wide by high. */
#define SHAPE_2X2 0
#define SHAPE_3X2 1
#define SHAPE_2X3 2
#define SHAPE_3X3 3
#define SHAPE_FORTRESS 4
/* What Call Chaos does to a unit. */
#define CHAOS_EFFECT_NONE           0
#define CHAOS_EFFECT_HEALING        1
#define CHAOS_EFFECT_CHAOS_CHANNELS 2
#define CHAOS_EFFECT_WARP_CREATURE  3
#define CHAOS_EFFECT_FIRE_BOLT      4
#define CHAOS_EFFECT_WARP_LIGHTNING 5
#define CHAOS_EFFECT_DOOM_BOLT      6
#define CHAOS_EFFECT_DISINTEGRATE   7
#define NUM_CHAOS_EFFECTS           8
/* How text is aligned. */
#define ALIGN_LEFT    0
#define ALIGN_RIGHT   1
#define ALIGN_CENTER  2
#define ALIGN_JUSTIFY 3
/* An empty combat_grid square, to the active battle unit. */
#define GRID_REACHABLE    (-1)
#define GRID_OUT_OF_REACH (-2)
/* How a hero comes to the player (hero_offer_type). */
#define OFFER_FOR_HIRE 0
#define OFFER_SUMMONED 1
#define OFFER_PRISONER 2
#define OFFER_CHAMPION 3
#define HERO_LEVEL_GONE (-20)  /* a hero in play, or gone for good (hero_stats level) */
/* A lair's spell_or_special: 0 none, 1 to LAIR_VERY_RARE_SPELL a spell of that rarity. */
#define LAIR_VERY_RARE_SPELL      4
#define LAIR_ONE_BOOK_OR_RETORT   5
#define LAIR_TWO_BOOKS_OR_RETORTS 6
#define LAIR_NOT_ENTERED        99  /* Enter_Lair: the player chose to stay out */
/* What becomes of a wizard whose fortress falls (Banish_Wizard). */
#define BANISHED              0
#define BANISHED_AND_RESIGNED 1
#define BANISHED_FOR_GOOD     99  /* too weak to return */
/* MAGIC.EXE's new-game screens. */
#define NEW_GAME_CANCELLED (-1)
#define NEW_GAME_OPTIONS   0
#define NEW_GAME_WIZARD    1
#define NEW_GAME_PICTURE   2
#define NEW_GAME_NAME      3
#define NEW_GAME_PICKS     4
#define NEW_GAME_SPELLS    5
#define NEW_GAME_RACE      6
#define NEW_GAME_BANNER    7
#define NEW_GAME_DONE      99
/* What is wrong with a custom wizard's picks (pick_error). */
#define PICK_ERROR_NONE           0
#define PICK_ERROR_PICKS_LEFT     1  /* not all the picks are made */
#define PICK_ERROR_TOO_MANY       2  /* retorts, or spells of a rarity */
#define PICK_ERROR_REQUIREMENTS   3  /* a retort's are not met */
#define PICK_ERROR_LIFE_AND_DEATH 4  /* no wizard has books of both */
#define PICK_ERROR_NO_PICKS       5
#define PICK_ERROR_RETORT_COST    6  /* the retort needs more picks */
/* The main menu's choices. */
#define MENU_NONE         (-1)
#define MENU_CONTINUE     0
#define MENU_LOAD         1
#define MENU_NEW_GAME     2
#define MENU_QUIT         3
#define MENU_HALL_OF_FAME 4
/* What the spell book is open for (spell_book_mode). */
#define SPELL_BOOK_RESEARCH 0  /* choosing the next spell to research */
#define SPELL_BOOK_VIEW     1
#define SPELL_BOOK_BROWSE   2  /* with arrows to turn the pages */
/* Which spells a spell book lists. */
#define SPELLS_OVERLAND 0  /* known, and may be cast overland */
#define SPELLS_COMBAT   1  /* known, and may be cast in combat */
#define SPELLS_ALL      2  /* known or learnable */
/* A wizard's greeting (greeting_state). */
#define GREETING_NOT_MET 0
#define GREETING_DUE     1
#define GREETING_DONE    2
/* How a Combat_Draw_Entry is drawn (kind). */
#define DRAW_STILL     0
#define DRAW_FIGURE    1
#define DRAW_SPELL     2  /* cycles by combat_spell_frame */
#define DRAW_MISSILE   3  /* cycles by missile_frame */
#define DRAW_RECOLORED 4  /* a recolored decoration */
/* The path a group moves by (path_mode). */
#define PATH_CHEAPEST   0
#define PATH_ROAD       2  /* the road being built */
#define PATH_CHEAPEST_2 3  /* never used */
/* The active group when it does not blink (group_blink_frame). */
#define BLINK_STEADY (-1)
#define BLINK_HIDDEN (-2)
/* Whether a group may change planes where it stands (Check_Planar_Travel). */
#define PLANAR_TRAVEL_ALLOWED (-1)
#define PLANAR_TRAVEL_BARRED  (-2)
#define PLANAR_TRAVEL_SEALED  99    /* Change_Planes: by Planar Seal */
/* The settings screen, to the load screen that opens it (settings_screen_state). */
#define SETTINGS_SCREEN_NOT_USED (-1)
#define SETTINGS_SCREEN_OPENED   2
#define SETTINGS_SCREEN_CLOSED   3
/* A race's houses (house_type). */
#define HOUSES_NORMAL 0
#define HOUSES_TREES  1
#define HOUSES_HUTS   2
#define COMBAT_HOUSES_HUTS  1  /* and in the order of combat_house_pictures */
#define COMBAT_HOUSES_TREES 2
/* The random abilities a hero type draws from (random_ability_kind). */
#define PICKS_FIGHTER 0
#define PICKS_MAGE    1
#define PICKS_ANY     2
/* ability_icon_pictures: the unit view's ability icons, from SPECIAL.LBX and SPECIAL2. The tables of abilities give
   the others beside their names. */
#define ITEM_POWER_ICON_MERGING 18  /* of item_power_pictures */
#define ICON_TELEPORTING    0
#define ICON_FORESTER       1
#define ICON_MOUNTAINEER    2
#define ICON_ITEM           3  /* under a hero's item */
#define ICON_PATHFINDING    20
#define ICON_CONSTRUCTION   36
#define ICON_SCOUTING       37
#define ICON_CASTER         55
#define ICON_FIRST_LEVEL    102  /* one per level from Recruit */
#define ICON_FIRST_SPECIAL2 111  /* the first of SPECIAL2.LBX */
#define ICON_STASIS         115
#define ICON_UNDEAD         120
#define ICON_TO_HIT_BONUS   125
#define ICON_TO_HIT_PENALTY 126
#define ICON_AMMO           136
#define ICON_SUMMON_DEMONS  139

/* The icons of a unit's stats: stat_icon_pictures, bonus_stat_icon_pictures, combat_stat_icons and, up to THROWN,
   active_unit_attack_icons. */
#define STAT_ICON_MELEE        0  /* a sword of ordinary quality */
#define STAT_ICON_MAGICAL      1  /* a magical ranged attack */
#define STAT_ICON_MITHRIL      2
#define STAT_ICON_MAGIC_WEAPON 3
#define STAT_ICON_ADAMANTIUM   4
#define STAT_ICON_BOW          5
#define STAT_ICON_ROCK         6
#define STAT_ICON_BREATH       7  /* breath or gaze */
#define STAT_ICON_THROWN       8
#define STAT_ICON_DEFENSE      9
#define STAT_ICON_HITS         10
#define STAT_ICON_WALKING      11
#define STAT_ICON_FLYING       12
#define STAT_ICON_SWIMMING     13
#define STAT_ICON_RESISTANCE   14
#define STAT_ICON_WHITE_MEDAL  15  /* the medals only in combat_stat_icons */
#define STAT_ICON_GOLD_MEDAL   16
#define STAT_ICON_RED_MEDAL    17
/* build_screen_caller: the screen that opened the build screen. */
#define BUILD_SCREEN_FROM_CITY_LIST 1
#define BUILD_SCREEN_FROM_CITY      2
/* opponent_wizards on the magic screen, when not a player's number. */
#define OPPONENT_NOT_MET  (-1)
#define OPPONENT_DEFEATED (-2)
/* What Cast_Combat_Spell returns. */
#define CAST_IMPOSSIBLE 0  /* no spell can be cast */
#define CAST_NOTHING    1
#define CAST_DONE       2  /* cast or fizzled */
/* What Show_Combat_Cast_Warning says. */
#define CAST_WARNING_ONCE_PER_TURN 1
#define CAST_WARNING_NO_SPELL      2
/* Roll_Attack_Damage's attack_mode. */
#define ATTACK_MELEE            0
#define ATTACK_THROWN_OR_BREATH 1  /* a gaze too */
#define ATTACK_RANGED           2
/* How a battle unit is hidden from an attacker. */
#define HIDDEN_NOT              0
#define HIDDEN_INVISIBLE        1
#define HIDDEN_WALL_OF_DARKNESS 2
/* notice_style: a notice box's frame. */
#define NOTICE_BLUE  0
#define NOTICE_RED   1
#define NOTICE_GREEN 2  /* beside the notice_realm picture */
#define NOTICE_BROWN 3
/* A hero's item slots, building_2_or_slots of its unit type. */
#define HERO_SLOTS_SWORD          0  /* sword, armor, misc */
#define HERO_SLOTS_BOW            1  /* bow, armor, misc */
#define HERO_SLOTS_SWORD_OR_STAVE 2  /* sword or stave, armor, misc */
#define HERO_SLOTS_STAVE          3  /* stave, misc, misc */
/* Where an item is on the hero item screen, when not a hero 0-5. */
#define ITEM_AT_VAULT       6
#define ITEM_AT_FOUND_PLACE 7  /* the square it was found on */
#define MAX_PENDING_ITEMS   6  /* new items the hero item screen takes at once */
#define ITEM_TELEPORT_MANA  20 /* mana to move an item between heroes who are apart */
/* The kinds of hero Pick_Random_Hero picks from. */
#define HERO_KIND_ANY      0  /* but the Chosen */
#define HERO_KIND_ORDINARY 1
#define HERO_KIND_CHAMPION 2
/* effect.w of the spells cast on a wizard. */
#define WIZARD_EFFECT_SPELL_BLAST     0
#define WIZARD_EFFECT_CRUEL_UNMINDING 1
#define WIZARD_EFFECT_DRAIN_POWER     2
#define WIZARD_EFFECT_SUBVERSION      3
/* How the wizard's lab turns the spell book's page. */
#define PAGE_TURN_BACK        0
#define PAGE_TURN_FORWARD     1
#define PAGE_TURN_TO_RESEARCH 666
/* wizard_screen_mode, also the number of buttons in the right column. */
#define WIZARD_SCREEN_NAMED   0  /* a preset wizard, once named */
#define WIZARD_SCREEN_PICTURE 7  /* Select Picture, for a custom wizard */
#define WIZARD_SCREEN_SELECT  8  /* Select Wizard, with Custom */
#define HOME_CITY_NONE     (-1)
#define HOME_CITY_NO_LIMIT 2000  /* Add_Unit: a combat's summoned unit or a lair's guard, let past the unit limits */
#define OWNER_RECALLED     100   /* a unit recalled to the summoning circle during the combat, until it ends */
#define TARGET_CANCELLED   999   /* a combat spell's target: the player cancelled the spell */
#define CITY_SPELL_NATURAL 10    /* the caster listed for a city's Nightshade */
#define PLANE_BOTH         2
#define SQUARE_EXPLORED_FULLY 0x0F  /* square_explored: all four corners */
#define POWER_GROUP_FREE    9    /* a group whose powers do not exclude each other */
#define NUM_SAVE_SLOTS     8     /* the player's */
#define NUM_HALL_OF_FAME   10
#define AUTOSAVE_SLOT      8     /* SAVE9.GAM */
/* What a computer wizard adds power to. */
#define SHARE_MANA     0
#define SHARE_SKILL    1
#define SHARE_RESEARCH 2
/* The game's messages, by their record in MESSAGE.LBX. */
#define TEXT_ITEM_FOUR_POWERS_ONLY        0
#define TEXT_ITEM_HAS_NO_POWERS           1
#define TEXT_ITEM_CHOOSE_SPELL            2
#define TEXT_INVISIBLE_AT_RANGE           3
#define TEXT_WALL_OF_DARKNESS_BLOCKS      4
#define TEXT_TRIUMPHANT                   5
#define TEXT_DEFEATED                     6
#define TEXT_FORCES_RETREATED             7
#define TEXT_RETREAT_EXHAUSTED            8
#define TEXT_OPPONENT_FLED                9
#define TEXT_MONSTERS_RAMPAGE             10
#define TEXT_LAST_PEOPLE_STAY             11
#define TEXT_ASK_PLANAR_SEAL              12
#define TEXT_ASK_NO_HERO_SLOT             13
#define TEXT_ASK_NO_GLOBALS               14
#define TEXT_ASK_NO_CONTACT               15
#define TEXT_ASK_GLOBAL_ALREADY_CAST      16
#define TEXT_HOLY_ARMS_IN_EFFECT          17
#define TEXT_CITY_SPELLS_DISPELLED        18
#define TEXT_UNIT_SPELLS_DISPELLED        19
#define TEXT_STASIS_DISPELLED             20
#define TEXT_SUMMONS_FAILS                21
#define TEXT_IRON_SKIN_ALREADY            22
#define TEXT_ELEMENTAL_ARMOR_ALREADY      23
#define TEXT_MAGIC_IMMUNITY_ALREADY       24
#define TEXT_CIRCLE_ALREADY_HERE          25
#define TEXT_EVIL_PRESENCE_NO_EFFECT      26
#define TEXT_NO_CONTACT                   27
#define TEXT_NOTHING_TO_DISPEL            28
#define TEXT_CHANNEL_NORMAL_UNITS_ONLY    29
#define TEXT_NODE_ALREADY_WARPED          30
#define TEXT_NODE_HAS_NO_OWNER            31
#define TEXT_NODE_IS_YOURS                32
#define TEXT_FORTRESS_ALREADY_HERE        33
#define TEXT_NODE_NOT_CHANGED             34
#define TEXT_TERRAIN_NOT_CHANGED          35
#define TEXT_VOLCANO_IN_WATER             36
#define TEXT_VOLCANO_IN_MOUNTAINS         37
#define TEXT_VOLCANO_IN_HILLS             38
#define TEXT_VOLCANO_ON_NODE              39
#define TEXT_NOTHING_TO_TRANSMUTE         40
#define TEXT_NODE_NOT_CORRUPTED           41
#define TEXT_ALREADY_CORRUPTED            42
#define TEXT_WATER_NOT_CORRUPTED          43
#define TEXT_COMPLETELY_WARDED            44
#define TEXT_COMBAT_GLOBALS_DISPELLED     45
#define TEXT_COMBAT_CITY_SPELLS_DISPELLED 46
#define TEXT_SUMMON_HERO_NO_ROOM          47
#define TEXT_SUMMON_HERO_NO_ANSWER        48
#define TEXT_INCARNATION_NO_ROOM          49
#define TEXT_TOO_MANY_UNITS               50
#define TEXT_INCARNATION_ONLY_ONE         51
#define TEXT_NO_DEAD_HEROES               52
#define TEXT_RESURRECTION_NO_ROOM         53
#define TEXT_PLANAR_SEAL_STOPS_SHIFT      54
#define TEXT_SHIFT_INTO_WATER             55
#define TEXT_SHIFT_INTO_COMBAT            56
#define TEXT_SHIFT_NO_ROOM                57
#define TEXT_ISLAND_NOT_IN_WATER          58
#define TEXT_ISLAND_ENEMY_UNITS           59
#define TEXT_ISLAND_NO_ROOM               60
#define TEXT_LYCANTHROPY_NOT_HEROES       62
#define TEXT_LYCANTHROPY_NOT_SUMMONED     63
#define TEXT_LYCANTHROPY_NOT_CHANGED      64
#define TEXT_WALL_ALREADY_HERE            65
#define TEXT_PRODUCTION_TOO_MANY_UNITS    66
#define TEXT_HERO_DIED_ITEMS              67
#define TEXT_BLAST_NO_MANA                68
#define TEXT_NORMAL_UNITS_NOT_AFFECTED    69
#define TEXT_STAR_FIRES_TARGETS           70
#define TEXT_WEB_NOT_NON_CORPOREAL        71
#define TEXT_WARP_WOOD_TARGETS            72
#define TEXT_IMMUNE_TO_SORCERY            73
#define TEXT_DEATH_NOT_HEALED             74
#define TEXT_TEN_VORTEXES_ONLY            76
#define TEXT_BATTLE_AT_CIRCLE             77
#define TEXT_NO_HEROES_TO_RECALL          78
#define TEXT_NO_CHAOS_OR_DEATH_UNITS      79
#define TEXT_NO_DEAD_TO_ANIMATE           80
#define TEXT_NO_DEAD_TO_RAISE             81
#define TEXT_ALREADY_IN_EFFECT            82
#define TEXT_NO_NORMAL_UNITS              83
#define TEXT_NINE_IN_COMBAT_ONLY          84
#define TEXT_RECALL_WHILE_BANISHED        85
#define TEXT_VOLCANO_ON_RIVER             86
#define TEXT_ABILITY_ALREADY              87
#define TEXT_INVISIBLE_UNIT_THERE         88
#define TEXT_EMPTY                        90   /* a record without text */
#define MESSAGE_RECORD_SIZE 150
#define TEXT_RECORD_SIZE    200     /* a text of BUILDESC, LISTDAT, EVENTMSG or DIPLOMSG */
#define SPELL_DESCRIPTION_SIZE 110  /* a text of DESC */
#define HERO_NAME_SIZE      13      /* a name of NAMES */
/* Help texts: records of HELP.LBX entry 2, whose first 213 are the spells', by SPELL_ constant. */
#define HELP_NONE                    (-1)
#define HELP_ON_DONE                 223
#define HELP_ON_PATROL               224
#define HELP_ON_WAIT                 225
#define HELP_ON_BUILD                226
#define HELP_ON_PURIFY               227
#define HELP_ON_MELD                 228
#define HELP_ON_NEXT_TURN            229
#define HELP_ON_GOLD_INCOME          233
#define HELP_ON_FOOD_RESERVE         234
#define HELP_ON_MANA_INCOME          235
#define HELP_ON_MOVES                236  /* the selected units' Moves left */
#define HELP_ON_EMPTY_HERO_SLOT      243
#define HELP_ON_UP_ARROW             244
#define HELP_ON_DOWN_ARROW           245
#define HELP_ON_WIZARD_GEM           262
#define HELP_ON_SHATTERED_GEM        263
#define HELP_ON_GLOBAL_ENCHANTMENTS  270
#define HELP_ON_RELATIONS            271
#define HELP_ON_FIRST_TOWNSFOLK      279
#define HELP_ON_CITY_FOOD            295
#define HELP_ON_CITY_PRODUCTION      296
#define HELP_ON_CITY_GOLD            297
#define HELP_ON_CITY_POWER           299
#define HELP_ON_CITY_RESEARCH        300
#define HELP_ON_CITY_ENCHANTMENTS    301
#define HELP_ON_CITY_SCAPE_BUILDINGS 303
#define HELP_ON_BUILDING_OPTIONS     374
#define HELP_ON_UNIT_OPTIONS         375
#define HELP_ON_BUILDING_DESCRIPTION 378
#define HELP_ON_BUILDING_ALLOWS      379
#define HELP_ON_BUILDING_MAINTENANCE 380
#define HELP_ON_UNIT_MOVES           382
#define HELP_ON_UNIT_MELEE           383
#define HELP_ON_UNIT_RANGE           387
#define HELP_ON_UNIT_ARMOR           393
#define HELP_ON_UNIT_RESISTANCE      394
#define HELP_ON_UNIT_HITS            395
#define HELP_ON_UNIT_UPKEEP          496
#define HELP_ON_CITY_SCAPE           501
#define HELP_ON_CITY_GARRISON        502
#define HELP_ON_UNIT_LIST            503
#define HELP_ON_OUTPOST_SIZE         504
#define HELP_ON_FIRST_LEVEL          527
#define HELP_ON_FIRST_HERO_LEVEL     533
#define HELP_ON_QUIVER               542
#define HELP_ON_TO_HIT_BONUS         543
#define HELP_ON_TO_HIT_PENALTY       544
#define HELP_ON_CONSTRUCTION         545
#define HELP_ON_SCOUTING             546
#define HELP_ON_MERGING              547
#define HELP_ON_TELEPORTING          548
#define HELP_ON_PATHFINDING          549
#define HELP_ON_MOUNTAINEER          550
#define HELP_ON_FORESTER             551
#define HELP_ON_SUMMON_DEMONS        552
#define HELP_ON_UNDEAD               553
#define HELP_ON_STASIS               554
#define HELP_ON_CASTER               555
#define HELP_ON_FIRST_EMPTY_ITEM_SLOT 577  /* in the unit view, by ITEM_SLOT_ constant - 1 */
#define HELP_ON_FIRST_ITEM_SLOT      583
#define HELP_ON_DISPELS_NON_SORCERY  612
#define HELP_ON_DISPELS_NON_CHAOS    613
#define HELP_ON_DISPELS_NON_NATURE   614
#define HELP_ON_SORCERY_NODE_AURA    615
#define HELP_ON_CHAOS_NODE_AURA      616
#define HELP_ON_NATURE_NODE_AURA     617
#define HELP_ON_CLOUD_OF_DARKNESS    618
#define HELP_ON_HOLY_LIGHT           619
#define HELP_ON_CHAOS_SURGE          620
#define HELP_ON_ETERNAL_NIGHT        621
#define HELP_ON_CRUSADE              622
#define HELP_ON_HOLY_ARMS            623
#define HELP_ON_CHARM_OF_LIFE        624
#define HELP_ON_ZOMBIE_MASTERY       625
#define HELP_ON_CONTINUE             628
#define HELP_ON_LOAD_GAME            629
#define HELP_ON_NEW_GAME             630
#define HELP_ON_QUIT_TO_DOS          631
#define HELP_ON_SPELL_OF_RETURN      657
#define HELP_ON_CUSTOM_WIZARD        673
#define HELP_ON_ALCHEMY              693
#define HELP_ON_WARLORD              694
#define HELP_ON_CHANNELER            695
#define HELP_ON_ARCHMAGE             696
#define HELP_ON_ARTIFICER            697
#define HELP_ON_CONJURER             698
#define HELP_ON_SAGE_MASTER          699
#define HELP_ON_MYRRAN               700
#define HELP_ON_DIVINE_POWER         701
#define HELP_ON_FAMOUS               702
#define HELP_ON_RUNEMASTER           703
#define HELP_ON_CHARISMATIC          704
#define HELP_ON_CHAOS_MASTERY        705
#define HELP_ON_NATURE_MASTERY       706
#define HELP_ON_SORCERY_MASTERY      707
#define HELP_ON_INFERNAL_POWER       708
#define HELP_ON_MANA_FOCUSING        709
#define HELP_ON_NODE_MASTERY         710
#define HELP_ON_TRADE_GOODS          714
#define HELP_ON_SUMMONING_CIRCLE     749
#define HELP_ON_TREATIES             756
#define HELP_ON_NOT_CASTING          761
#define HELP_ON_FAME                 765
#define HELP_ON_NIGHTSHADE           766
#define HELP_ON_PLAGUE               768  /* on the city screen */
#define HELP_ON_POPULATION_BOOM      769  /* on the city screen */
#define HELP_ON_FIRST_EVENT          770
#define HELP_ON_FIRST_PERSONALITY    782
#define HELP_ON_FIRST_OBJECTIVE      788
#define HELP_ON_WIZARD_PACT          793
#define HELP_ON_ALLIANCE             794
#define HELP_ON_NO_REPORT            795
#define HELP_ON_HALL_OF_FAME         798
/* The kinds of site Generate_Lair makes. */
#define GUARDED_TOWER        0
#define GUARDED_SORCERY_NODE 1
#define GUARDED_NATURE_NODE  2
#define GUARDED_CHAOS_NODE   3
#define GUARDED_LAIR         4
/* notice_draw_mode. */
#define NOTICE_WAITS           0  /* shows the notice until input */
#define NOTICE_DRAWS           1  /* draws it once and returns */
#define NOTICE_DRAWS_OVER_PAGE 2  /* copies the shown page first, for a notice over a moving screen */
#define NOT_BUILDING_ROAD  (-1)      /* road_turns_left */
#define ROAD_CANCELLED     99        /* road_turns_left; nothing sets it */
#define CONTROL_OUTSIDE    (-10000)  /* returned for a clipped control wholly outside the window */
#define TARGET_NO_DETOUR   (-666)    /* AI_Move_Battle_Unit: no target, and no way round the walls either */
#define COST_ITEM_SPELL    22222     /* the spell book's cost for a spell cast from an item's charges */
/* A unit's experience level, a normal unit's then a hero's. */
#define LEVEL_RECRUIT     0
#define LEVEL_REGULAR     1
#define LEVEL_VETERAN     2
#define LEVEL_ELITE       3
#define LEVEL_ULTRA_ELITE 4
#define LEVEL_CHAMPION    5
#define HERO_LEVEL_HERO       0
#define HERO_LEVEL_MYRMIDON   1
#define HERO_LEVEL_CAPTAIN    2
#define HERO_LEVEL_COMMANDER  3
#define HERO_LEVEL_CHAMPION   4
#define HERO_LEVEL_LORD       5
#define HERO_LEVEL_GRAND_LORD 6
#define HERO_LEVEL_SUPER_HERO 7
#define HERO_LEVEL_DEMI_GOD   8
#define NUM_LEVELS            6
#define NUM_HERO_LEVELS       9
/* What Run_Summoning_Screen shows in place of a unit type. */
#define SUMMONED_ITEM            (-1)
#define SUMMONED_HERO            (-2)
#define SUMMONED_HEROINE         (-3)
#define SUMMONED_CHAMPION        (-20)
#define SUMMONED_FEMALE_CHAMPION (-30)
/* What a unit view's entry is in place of an enchantment that may be turned off. */
#define LISTED_ABILITY   (-1L)   /* an ability, an experience level or a lasting enchantment */
#define LISTED_ITEM_SLOT (-99L)  /* a hero's item slot */
#define LISTED_NONE      (-1000L)  /* in shown_ability_enchantments: a place with no ability */
#define SEQUENCE_NONE    (-2)    /* music_sequence: no music loaded */
#define RELATIONS_MESSAGE_ONLY (-10000)  /* Change_Relations: only queues the message */
#define RAISED_BY_ITEM    10     /* Find_Undead_Creator, in place of a unit type: a hero's Vampiric item */
/* Offsets, for the Far_Peek_ and Far_Poke_ routines, into the records that are held by segment. A space of
   paragraphs that files are loaded into (FARMEM.ASM): */
#define SPACE_HDR_SIGNATURE_1 4
#define SPACE_HDR_SIGNATURE_2 6
#define SPACE_HDR_SIZE        8   /* in blocks */
#define SPACE_HDR_USED        10  /* blocks used, the header's own included */
#define SPACE_HDR_MARK        14  /* blocks used when Mark_Space last marked it */
#define SPACE_SIGNATURE_1     0x12FA
#define SPACE_SIGNATURE_2     0x4ECF
/* A bitmap (BITMAP.ASM); a picture has the same first two words. */
#define BMP_WIDTH      0
#define BMP_HEIGHT     2
#define BMP_MARK       4
#define BMP_FRAME      6
#define BMP_REMAP_FLAG 8
#define BMP_PIXELS     16
#define BMP_MARK_VALUE 0xDE0A
/* A picture: struct Picture_Header's fields. */
#define PIC_NEXT_FRAME  4
#define PIC_NUM_FRAMES  6
#define PIC_LOOP_FRAME  8
#define PIC_EMM_HANDLE  10
#define PIC_EMM_PAGE    11
#define PIC_EMM_OFFSET  12
#define PIC_HAS_PALETTE 14
#define PIC_FULL_FRAMES 16
/* The bytes of a picture frame's pixels. */
#define PIC_EMPTY_COLUMN 0xFF    /* a column's first byte: the column has no pixels */
#define PIC_RUN_BYTES    0x7FFF  /* else its first two, high byte first: the bytes of its runs, bit 15 set
                                    for repeat codes */
#define PIC_REPEAT       0xE0    /* in a column with repeat codes, this byte and up is one */
#define PIC_REPEAT_COUNT 0x1F    /* a repeat code's repeats less one */
#define PIC_REMAP        0xE8    /* this color and up remaps the pixel beneath, by table color - PIC_REMAP */
#define BRIGHT_UNUSED    0xFF    /* Get_Bitmap_Color_Brightness: a color the bitmap does not use */
/* The current font, at the start of fonts_seg (FONT.ASM). */
#define FONT_COLORS         0x00  /* the current colors, a color set */
#define FONT_HEIGHT         0x10
#define FONT_STYLE          0x12
#define FONT_COLOR_BLOCK    0x13  /* the color block in use */
#define FONT_COLOR_BLOCKS   0x14  /* color blocks 0-2, a color set each */
#define FONT_LINE_ADVANCE   0x44  /* height + line gap */
#define FONT_LINE_GAP       0x46
#define FONT_CHAR_GAP       0x48
#define FONT_WIDTHS         0x4A  /* a byte for each of FONT_CHARS characters */
#define FONT_GLYPHS         0xAA  /* the offset of each character's glyph */
/* The tables of the eight fonts after it, which Set_Font copies from. */
#define FONTS_HEIGHTS       0x16A
#define FONTS_CHAR_GAPS     0x17A
#define FONTS_LINE_GAPS     0x18A
#define FONTS_WIDTHS        0x19A
#define FONTS_GLYPHS        0x49A
#define FONT_FIRST_CHAR     0x20  /* the first character a font holds */
#define FONT_END_CHAR       0x7E  /* the first that the routines do not draw or measure */
#define FONT_CHARS          0x60
#define COLOR_SETS          16    /* the palette's color sets, at color_sets_seg */
#define COLOR_SET_CUSTOM    15    /* the one Set_Font_Colors fills with the caller's colors */
#define COLOR_SET_BYTES     16    /* the DAC entry of each of a glyph's 16 color indices */
/* FONT_STYLE: which copies of the text, in the shadow color, are drawn before it. */
#define FONT_PLAIN          0
#define FONT_SHADOW_DOWN    1  /* one pixel down-right */
#define FONT_SHADOW_UP      2  /* one pixel up-left */
#define FONT_SHADOW_HEAVY   3  /* two pixels down-right */
#define FONT_OUTLINE        4  /* one pixel all round */
#define FONT_OUTLINE_HEAVY  5  /* the outline and two pixels down-right */
/* An LBX file's header, and a sound entry's. */
#define LBX_NUM_ENTRIES     0
#define LBX_SIGNATURE_AT    2
#define LBX_SIGNATURE       0xFEAD
#define SOUND_SIGNATURE_AT  0
#define SOUND_TYPE_AT       2
#define SOUND_FORMATTED_AT  4   /* SOUND_FORMATTED once its VOC data has been formatted */
#define SOUND_FORMATTED     0xDEAD
#define SOUND_SIGNATURE     0xDEAF
/* What Create_Random_Item may give. */
#define ANY_ITEM 0
#define NO_ARTIFACT   1
#define ONLY_ARTIFACT 2
/* How Remove_Unit takes a unit out of the game; the Chosen always as REMOVE_DISMISSED. */
#define REMOVE_KILLED    0  /* a hero is dead, its item slots only emptied */
#define REMOVE_DISMISSED 1  /* a hero's items are destroyed, and it can be hired again at its level */
#define REMOVE_FOR_GOOD  2  /* a hero never comes back */
/* What Draw_Rectangle_Effect does to the rectangle. */
#define RECTANGLE_UNCHANGED       0
#define RECTANGLE_FILL            1  /* in a color */
#define RECTANGLE_DARKEN          3
#define RECTANGLE_VERTICAL_BANDS  5
#define RECTANGLE_DIAGONAL_CYCLE  7
#define RECTANGLE_TWO_COLOR_NOISE 13
#define RECTANGLE_REMAP           15  /* through a color remap table */
#define RECTANGLE_GRAYSCALE       16  /* from a color on */
/* How Draw_Unit_With_Banner and Draw_Unit_Picture draw a unit. */
#define DRAW_UNIT_UNSELECTED 0  /* in the group panel */
#define DRAW_UNIT_SELECTED   1  /* in it, or the human player's in a list or city */
#define DRAW_UNIT_ON_MAP     2
#define DRAW_UNIT_OF_OTHER   3  /* another wizard's in a list */
/* square_explored: the square's explored corners. */
#define EXPLORED_SW 0x01
#define EXPLORED_NW 0x02
#define EXPLORED_NE 0x04
#define EXPLORED_SE 0x08
#define EXPLORED_WEST       0x03
#define EXPLORED_NORTH      0x06
#define EXPLORED_EAST       0x0C
#define EXPLORED_SOUTH      0x09
#define EXPLORED_ALL_BUT_SW 0x0E
#define EXPLORED_ALL_BUT_NW 0x0D
#define EXPLORED_ALL_BUT_NE 0x0B
#define EXPLORED_ALL_BUT_SE 0x07
#define EXPLORED_SW_NE      0x05
#define EXPLORED_NW_SE      0x0A
/* A spell's rarity. */
#define RARITY_COMMON    0
#define RARITY_UNCOMMON  1
#define RARITY_RARE      2
#define RARITY_VERY_RARE 3
/* The records of ITEMPOW.LBX, by the first of each kind. */
#define ITEM_POWER_ATTACK      0  /* +1 to +6 */
#define ITEM_POWER_DEFENSE     6  /* +1 to +6 */
#define ITEM_POWER_TO_HIT      12  /* +1 to +3 */
#define ITEM_POWER_MOVEMENT    15  /* +1 to +4 */
#define ITEM_POWER_RESISTANCE  19  /* +1 to +6 */
#define ITEM_POWER_SPELL_SKILL 25  /* +5 to +20 */
#define ITEM_POWER_SPELL_SAVE  29  /* -1 to -4 */
#define ITEM_POWER_SPELLS      33  /* the enchantments of a POWER_ bit, which need spell books */
#define ITEM_POWER_CHARGES     65  /* the power that embeds a spell */
#define NUM_ITEM_POWERS       66
#define ITEM_POWER_RECORDS    67  /* in ITEMPOW.LBX */
#define NO_ITEM_POWER         (-2)  /* an empty place among the chosen powers */
#define POWER_LIST_GAP        (-1)  /* a gap between groups in the listed powers */
#define MAX_ITEM_POWERS       4  /* of one item */
#define NUM_UNIT_ENCHANTMENTS 32  /* ENCHANTMENT_ bits */
/* The blocks the map is divided into for finding paths. */
#define PATH_BLOCK_SIZE  5  /* squares, wide and high */
#define PATH_BLOCKS_WIDE 12
#define PATH_BLOCKS_HIGH 8
#define NUM_PATH_BLOCKS  96
#define PATH_WINDOW_SIZE 15  /* squares: the 3 by 3 blocks round one */
/* The places in ai_spell_weights of the spells a computer wizard chooses among: one list for each AI_SPELL_KIND_. */
/* Summonings (AI_Pick_Summoning_Spell) */
#define AI_PICK_WAR_BEARS       1
#define AI_PICK_SPRITES         2
#define AI_PICK_GIANT_SPIDERS   3
#define AI_PICK_BASILISK        4
#define AI_PICK_STONE_GIANT     5
#define AI_PICK_GORGONS         6
#define AI_PICK_BEHEMOTH        7
#define AI_PICK_COLOSSUS        8
#define AI_PICK_GREAT_WYRM      9
#define AI_PICK_FLOATING_ISLAND 10
#define AI_PICK_STORM_GIANT     11
#define AI_PICK_DJINN           12
#define AI_PICK_SKY_DRAKE       13
#define AI_PICK_HELL_HOUNDS     14
#define AI_PICK_GARGOYLES       15
#define AI_PICK_DOOM_BAT        16
#define AI_PICK_CHAOS_SPAWN     17
#define AI_PICK_FIRE_GIANT      18
#define AI_PICK_CHIMERAS        19
#define AI_PICK_EFREET          20
#define AI_PICK_HYDRA           21
#define AI_PICK_GREAT_DRAKE     22
#define AI_PICK_UNICORNS        23
#define AI_PICK_ANGEL           24
#define AI_PICK_ARCH_ANGEL      25
#define AI_PICK_LIFE_UNUSED     26  /* among the Life creatures; nothing gives it a weight */
#define AI_PICK_SKELETONS       27
#define AI_PICK_GHOULS          28
#define AI_PICK_NIGHT_STALKER   29
#define AI_PICK_WRAITHS         31
#define AI_PICK_SHADOW_DEMONS   32
#define AI_PICK_DEATH_KNIGHTS   33
#define AI_PICK_DEMON_LORD      34
#define AI_PICK_RESURRECTION    35
#define AI_PICK_GUARDIAN_SPIRIT 36
#define AI_PICK_MAGIC_SPIRIT    37
#define AI_PICK_ENCHANT_ITEM    38
#define AI_PICK_CREATE_ARTIFACT 39
#define AI_PICK_INCARNATION     40
#define AI_PICK_SUMMON_CHAMPION 41
#define AI_PICK_SUMMON_HERO     42
#define AI_PICK_COCKATRICES     43
/* Spells for its own units, and Enchant Road (AI_Pick_Unit_Spell) */
#define AI_PICK_RESIST_ELEMENTS 1
#define AI_PICK_STONE_SKIN      2
#define AI_PICK_ELEMENTAL_ARMOR 3
#define AI_PICK_IRON_SKIN       4
#define AI_PICK_REGENERATION    5
#define AI_PICK_RESIST_MAGIC    6
#define AI_PICK_BLUR            7
#define AI_PICK_MAGIC_IMMUNITY  9
#define AI_PICK_FLAME_BLADE     10
#define AI_PICK_ELDRITCH_WEAPON 11
#define AI_PICK_IMMOLATION      12
#define AI_PICK_HOLY_WEAPON     13
#define AI_PICK_BLESS           14
#define AI_PICK_HOLY_ARMOR      15
#define AI_PICK_HEROISM         16
#define AI_PICK_TRUE_SIGHT      17
#define AI_PICK_INVULNERABILITY 18
#define AI_PICK_LIONHEART       19
#define AI_PICK_RIGHTEOUSNESS   20
#define AI_PICK_CLOAK_OF_FEAR   21
#define AI_PICK_WRAITH_FORM     23
#define AI_PICK_WATER_WALKING   24
#define AI_PICK_PATH_FINDING    25
#define AI_PICK_ENTANGLE        26
#define AI_PICK_FLIGHT          27
#define AI_PICK_WIND_WALKING    28
#define AI_PICK_ENDURANCE       29
#define AI_PICK_PLANE_SHIFT     30
#define AI_PICK_PLANAR_TRAVEL   31
#define AI_PICK_NATURES_CURES   32
#define AI_PICK_ENCHANT_ROAD    33
#define AI_PICK_SPELL_LOCK      34
#define AI_PICK_INVISIBILITY    35
#define AI_PICK_CHAOS_CHANNELS  36
#define AI_PICK_LYCANTHROPY     37
#define AI_PICK_BLACK_CHANNELS  38
#define AI_PICK_GUARDIAN_WIND   39
#define AI_PICK_GIANT_STRENGTH  40
/* Enchantments that hinder other realms (AI_Pick_Opposing_Enchantment) */
#define AI_PICK_NATURES_WRATH 1
#define AI_PICK_LIFE_FORCE    2
#define AI_PICK_TRANQUILITY   3
#define AI_PICK_EVIL_OMENS    4
/* Other Enchantments (AI_Pick_Enchantment) */
#define AI_PICK_HERB_MASTERY      1
#define AI_PICK_WIND_MASTERY      2
#define AI_PICK_AURA_OF_MAJESTY   3
#define AI_PICK_GREAT_UNSUMMONING 4
#define AI_PICK_SUPPRESS_MAGIC    5
#define AI_PICK_SPELL_BINDING     6
#define AI_PICK_GREAT_WASTING     7
#define AI_PICK_CHAOS_SURGE       8
#define AI_PICK_DOOM_MASTERY      9
#define AI_PICK_METEOR_STORM      10
#define AI_PICK_ARMAGEDDON        11
#define AI_PICK_JUST_CAUSE        12
#define AI_PICK_PLANAR_SEAL       13
#define AI_PICK_HOLY_ARMS         14
#define AI_PICK_CHARM_OF_LIFE     15
#define AI_PICK_CRUSADE           16
#define AI_PICK_ETERNAL_NIGHT     17
#define AI_PICK_DEATH_WISH        18
#define AI_PICK_ZOMBIE_MASTERY    19
#define AI_PICK_AWARENESS         20
/* Spells against another wizard (AI_Pick_Hostile_Spell) */
#define AI_PICK_ICE_STORM       1
#define AI_PICK_EARTHQUAKE      2
#define AI_PICK_SPELL_BLAST     3
#define AI_PICK_STASIS          4
#define AI_PICK_TIME_STOP       5
#define AI_PICK_CORRUPTION      6
#define AI_PICK_FIRE_STORM      7
#define AI_PICK_RAISE_VOLCANO   8
#define AI_PICK_CHAOS_RIFT      10
#define AI_PICK_CALL_THE_VOID   11
#define AI_PICK_FAMINE          12
#define AI_PICK_WARP_NODE       13
#define AI_PICK_BLACK_WIND      14
#define AI_PICK_DRAIN_POWER     15
#define AI_PICK_EVIL_PRESENCE   16
#define AI_PICK_SUBVERSION      17
#define AI_PICK_PESTILENCE      18
#define AI_PICK_CURSED_LANDS    19
#define AI_PICK_CRUEL_UNMINDING 20
/* Spells for its own cities and lands (AI_Pick_City_Spell) */
#define AI_PICK_WALL_OF_STONE    1
#define AI_PICK_TRANSMUTE        2
#define AI_PICK_CHANGE_TERRAIN   3
#define AI_PICK_MOVE_FORTRESS    5
#define AI_PICK_EARTH_GATE       6
#define AI_PICK_GAIAS_BLESSING   7
#define AI_PICK_FLYING_FORTRESS  8
#define AI_PICK_WALL_OF_FIRE     9
#define AI_PICK_HEAVENLY_LIGHT   10
#define AI_PICK_STREAM_OF_LIFE   11
#define AI_PICK_INSPIRATIONS     12
#define AI_PICK_PROSPERITY       13
#define AI_PICK_ASTRAL_GATE      14
#define AI_PICK_DARK_RITUALS     15
#define AI_PICK_CLOUD_OF_SHADOW  16
#define AI_PICK_SPELL_WARD       17
#define AI_PICK_CONSECRATION     18
#define AI_PICK_WALL_OF_DARKNESS 19
#define AI_PICK_ALTAR_OF_BATTLE  20
#define NUM_AI_PICKS 50  /* places in ai_spell_weights */
/* A square's neighbors in the masks that pick its river and river mouth tiles. */
#define SIDE_NORTH 0x01
#define SIDE_EAST  0x02
#define SIDE_SOUTH 0x04
#define SIDE_WEST  0x08
/* A square's neighbors in the masks that pick its edge tiles (TERRTYPE.LBX). */
#define NEIGHBOR_NW 0x01
#define NEIGHBOR_N  0x02
#define NEIGHBOR_NE 0x04
#define NEIGHBOR_E  0x08
#define NEIGHBOR_SE 0x10
#define NEIGHBOR_S  0x20
#define NEIGHBOR_SW 0x40
#define NEIGHBOR_W  0x80
/* Directions: indexes of direction_dx, map_direction_dx and the like. */
#define DIRECTION_SOUTH 0
#define DIRECTION_WEST  1
#define DIRECTION_NORTH 2
#define DIRECTION_EAST  3
/* The 3x3 squares around a battle's, in Lay_Combat_Roads's road_flags and Lay_Combat_River's river_flags. */
#define AROUND_NORTH_WEST 0
#define AROUND_NORTH      1
#define AROUND_NORTH_EAST 2
#define AROUND_WEST       3
#define AROUND_MIDDLE     4  /* the battle's own square */
#define AROUND_EAST       5
#define AROUND_SOUTH_WEST 6
#define AROUND_SOUTH      7
#define AROUND_SOUTH_EAST 8
#define NUM_AROUND        9
/* Smooth_Explored_Edges: the neighbor a rule tests. */
#define RULE_EAST  0
#define RULE_SOUTH 1
#define RULE_WEST  2
/* The advisors, in the order of the keys F1 to F9. */
#define ADVISOR_ASK           (-1)  /* which one is chosen from a list */
#define ADVISOR_SURVEYOR      0
#define ADVISOR_CARTOGRAPHER  1
#define ADVISOR_APPRENTICE    2
#define ADVISOR_HISTORIAN     3
#define ADVISOR_ASTROLOGER    4
#define ADVISOR_CHANCELLOR    5
#define ADVISOR_TAX_COLLECTOR 6
#define ADVISOR_GRAND_VIZIER  7
#define ADVISOR_MIRROR        8
/* The choices of the diplomacy screen's menu. */
#define TALK_PROPOSE_TREATY  0
#define TALK_THREATEN        1
#define TALK_OFFER_TRIBUTE   2
#define TALK_EXCHANGE_SPELLS 3
#define TALK_GOOD_BYE        4
/* The choices of its Propose Treaty menu. */
#define PROPOSE_WIZARD_PACT    0
#define PROPOSE_ALLIANCE       1
#define PROPOSE_PEACE          2
#define PROPOSE_WAR            3
#define PROPOSE_BREAK_ALLIANCE 4
#define PROPOSE_FORGET_IT      5
/* The choices of its Threaten/Break Treaty menu. */
#define THREATEN_BREAK_PACT     0
#define THREATEN_BREAK_ALLIANCE 1
#define THREATEN_TO_ATTACK      2
#define THREATEN_FORGET_IT      3
/* notice_color_cycle: the colors a notice cycles while it shows. */
#define NOTICE_CYCLE_NONE      0
#define NOTICE_CYCLE_11_COLORS 1  /* from color 0xF4 */
#define NOTICE_CYCLE_8_COLORS  2  /* from color 0xF7 */
/* The squares drawn on the combat screen. */
#define COMBAT_SCREEN_ROWS    22  /* half a square apart */
#define COMBAT_SCREEN_COLUMNS 11
/* Check_Plane_Shift's results. */
#define PLANE_SHIFT_ALLOWED 0
#define PLANE_SHIFT_WATER   1  /* the group cannot cross the water there */
#define PLANE_SHIFT_ENEMIES 2
#define PLANE_SHIFT_NO_ROOM 3
/* The kinds of damage in combat; the one a unit took most of decides how it died. */
#define DAMAGE_NORMAL        0
#define DAMAGE_RAISES_UNDEAD 1
#define DAMAGE_IRREVERSIBLE  2  /* the unit cannot be raised */
/* The mouse buttons of a click, as the mouse driver gives them. */
#define CLICK_NONE  0
#define CLICK_LEFT  1
#define CLICK_RIGHT 2
#define CLICK_BOTH  3
/* The columns of ai_difficulty_percent: what the difficulty scales for the computer. */
#define AI_PERCENT_POPULATION_GROWTH 0
#define AI_PERCENT_OUTPOST_GROWTH    1  /* its chance to grow */
#define AI_PERCENT_PRODUCTION        2
#define AI_PERCENT_GOLD              3
#define AI_PERCENT_POWER             4
#define AI_PERCENT_RESEARCH          5
#define AI_PERCENT_FOOD              6
#define AI_PERCENT_UPKEEP            7  /* and maintenance */
#define NUM_AI_PERCENTS             8
/* The text codes: characters in a text that direct how it is drawn. */
#define TEXT_COLOR_BLOCK_0   0x01
#define TEXT_COLOR_BLOCK_1   0x02  /* on or off */
#define TEXT_COLOR_BLOCK_2   0x03  /* on or off */
#define TEXT_COLOR_BLOCK_1_2 0x04  /* the same as 0x02 */
#define TEXT_NEW_LINE        0x0D
#define TEXT_NEW_LINE_2      0x14  /* the same */
#define TEXT_END             0x15  /* Wrap_Text puts it for the space it breaks a line at */
#define TEXT_TAB             0x19  /* to the line's start plus the next byte */
#define TEXT_TAB_2           0x1D  /* the same */
/* A text field's font_style. */
#define TEXT_FIELD_PLAIN       0
#define TEXT_FIELD_SHADOW_UP   1
#define TEXT_FIELD_SHADOW_DOWN (-1)
/* A text entry's cursor_style. */
#define ENTRY_CURSOR_BLOCK     0  /* rising */
#define ENTRY_CURSOR_UNDERLINE 1
/* The retorts' places on the picks screen, in three columns of six (retort_screen_order). */
#define RETORT_PLACE_ALCHEMY         0
#define RETORT_PLACE_WARLORD         1
#define RETORT_PLACE_CHANNELER       2
#define RETORT_PLACE_ARCHMAGE        3
#define RETORT_PLACE_ARTIFICER       4
#define RETORT_PLACE_CONJURER        5
#define RETORT_PLACE_SAGE_MASTER     6
#define RETORT_PLACE_MYRRAN          7
#define RETORT_PLACE_DIVINE_POWER    8
#define RETORT_PLACE_FAMOUS          9
#define RETORT_PLACE_RUNEMASTER      10
#define RETORT_PLACE_CHARISMATIC     11
#define RETORT_PLACE_CHAOS_MASTERY   12
#define RETORT_PLACE_NATURE_MASTERY  13
#define RETORT_PLACE_SORCERY_MASTERY 14
#define RETORT_PLACE_INFERNAL_POWER  15
#define RETORT_PLACE_MANA_FOCUSING   16
#define RETORT_PLACE_NODE_MASTERY    17
/* The picks screen's spell book sliders, from the top (new_game_controls). */
#define BOOK_SLIDER_LIFE    0
#define BOOK_SLIDER_DEATH   1
#define BOOK_SLIDER_CHAOS   2
#define BOOK_SLIDER_NATURE  3
#define BOOK_SLIDER_SORCERY 4
#define SLIDER_PIXELS_PER_BOOK 8
#define RETORT_ROWS         6   /* of the custom wizard screen's retorts, in three columns */
/* A wizard's picks, and how they are spent. */
#define NUM_PICKS              11
#define MAX_PICKED_RETORTS     6
#define NUM_TWO_PICK_RETORTS   5
#define BOOK_PICTURES          3   /* of each realm, in the PRESET_ order (new_game_book_pictures) */
#define NUM_STARTING_SPELLS    13  /* most of a realm: 10 common, 2 uncommon, 1 rare */
#define FIRST_RARE_PICK        12  /* of them, after the commons and uncommons */
#define MAX_UNCOMMON_PICKS     2
/* The help regions of each screen: entries of HLPENTRY.LBX. */
#define HELP_SPELL_BOOK       0
#define HELP_MAIN_SCREEN      1
#define HELP_ARMY_LIST        2
#define HELP_HERO_ITEMS       3
#define HELP_CITY_LIST        4
#define HELP_MAGIC_SCREEN     5
#define HELP_CITY_SCREEN      6
#define HELP_MIRROR           7
#define HELP_CARTOGRAPHER     8
#define HELP_HISTORIAN        9
#define HELP_ASTROLOGER       10
#define HELP_ALCHEMY          11
#define HELP_BUILD_SCREEN     12
#define HELP_UNIT_VIEW        13
#define HELP_ENEMY_CITY       14
#define HELP_LEVEL            15
#define HELP_OUTPOST          17
#define HELP_CASTING          18
#define HELP_ROAD_BUILDING    19
#define HELP_SURVEYOR         20
#define HELP_COMBAT           21
#define HELP_COMBAT_UNIT_VIEW 22
#define HELP_HIRING           23
#define HELP_RESEARCH         24
#define HELP_MAIN_MENU        25
#define HELP_LOAD_SCREEN      26
#define HELP_SAVE_SCREEN      27
#define HELP_OPTIONS          29
#define HELP_BANNER           30
#define HELP_PORTRAIT         31
#define HELP_WIZARD           32
#define HELP_CUSTOM_PICKS     33
#define HELP_SETTINGS         34
#define HELP_RACE             35
#define HELP_STARTING_SPELLS  36
#define HELP_TARGET_WIZARD    37
#define HELP_TAX_COLLECTOR    38
#define HELP_ADVISOR          39
#define HELP_FINAL_SCORE      40
/* How a computer wizard answers a proposal of the player's. */
#define ANSWER_REFUSES         0
#define ANSWER_WANTS_SPELL     1  /* as an incentive; gold if there is none to ask for */
#define ANSWER_WANTS_GOLD      2  /* likewise; a spell if the player has too little */
#define ANSWER_ACCEPTS         3
#define ANSWER_PLAYER_DECLINES 1  /* once the incentive is asked for: the player will not pay it */

/* The interest a proposal weighs and uses up. */
#define INTEREST_TREATY   0
#define INTEREST_PEACE    2
#define INTEREST_EXCHANGE 3

/* The codes in DIPLOMSG.LBX's texts, which Build_Diplomacy_Message replaces. */
#define DIPLOMSG_PLAYER           0x80  /* the human player's name */
#define DIPLOMSG_SPEAKER          0x81  /* the speaking wizard's name */
#define DIPLOMSG_SUBJECT_WIZARD   0x82  /* the wizard the message is about */
#define DIPLOMSG_CITY             0x83  /* the city's name */
#define DIPLOMSG_CITY_SIZE        0x84  /* the city's size: hamlet, village and so on */
#define DIPLOMSG_WAR_TARGET       0x85  /* the wizard the speaker asks the player to war on */
#define DIPLOMSG_PROPOSED_ENEMY   0x87  /* the wizard in proposed_enemy */
#define DIPLOMSG_GOLD             0x88  /* the number in proposed_gold */
#define DIPLOMSG_WANTED_SPELL     0x89  /* the player's spell the speaker wants in an exchange */
#define DIPLOMSG_GOLD_OFFER       0x8A  /* the same with " gold" */
#define DIPLOMSG_BROKEN_TREATY    0x8B  /* the treaty last broken */
#define DIPLOMSG_SUBJECT_SPELL    0x8C  /* the spell the message is about */
#define DIPLOMSG_SUBJECT_UNIT     0x8D  /* the unit type the message is about */
#define DIPLOMSG_A_OR_AN          0x8E  /* "a" or "an", for that unit type's name */
#define DIPLOMSG_TREATY           0x8F  /* the treaty the speaker has with the player */
#define DIPLOMSG_YEAR             0x90  /* the year */
#define DIPLOMSG_REPLY_SPELL      0x91  /* the spell the player gave as tribute, or the speaker cedes to a threat */
#define DIPLOMSG_ASKED_WAR_TARGET 0x92  /* the wizard the player asks the speaker to war on */
#define DIPLOMSG_REQUESTED_TARGET 0x93  /* the wizard of the speaker's war request, or of the player's
                                           request to break an alliance */
#define DIPLOMSG_REPLY_GOLD       0x94  /* the gold the speaker pays to buy off a threat */

/* The codes in EVENTMSG.LBX's texts, which Build_Event_Message replaces. */
#define EVENTMSG_CITY                0x80  /* the event's city: its name */
#define EVENTMSG_OTHER_CITY          0x81  /* the city in event_value (Diplomatic Marriage's): its name */
#define EVENTMSG_OTHER_CITY_SIZE     0x82
#define EVENTMSG_VALUE               0x83  /* the number in event_value */
#define EVENTMSG_MINERAL             0x89
#define EVENTMSG_ITEM                0x8A
#define EVENTMSG_CITY_SIZE           0x8B
#define EVENTMSG_WIZARD              0x8C  /* the wizard struck */
#define EVENTMSG_UNITS_LOST          0x8F  /* a number or "no"; so the next two */
#define EVENTMSG_POPULATION_LOST     0x90
#define EVENTMSG_BUILDINGS_DESTROYED 0x91
#define EVENTMSG_UNITS_PLURAL        0x93  /* "s" unless one unit was lost */
#define EVENTMSG_BUILDINGS_PLURAL    0x94  /* the same for the buildings */

/* The kinds of overland spell a computer wizard chooses among (AI_Pick_Spell_Kind). */
#define AI_SPELL_KIND_NONE                 0
#define AI_SPELL_KIND_SUMMONING            1
#define AI_SPELL_KIND_UNIT                 2  /* on its own units */
#define AI_SPELL_KIND_CITY                 3  /* on its own cities and lands */
#define AI_SPELL_KIND_DISENCHANT           4
#define AI_SPELL_KIND_DISJUNCTION          5
#define AI_SPELL_KIND_SUMMONING_CIRCLE     6
#define AI_SPELL_KIND_HOSTILE              7  /* against its target wizard */
#define AI_SPELL_KIND_OPPOSING_ENCHANTMENT 8  /* global enchantments that hinder other realms */
#define AI_SPELL_KIND_ENCHANTMENT          9  /* its other global enchantments */
#define AI_SPELL_KIND_SPELL_OF_MASTERY     10
#define NUM_AI_SPELL_KINDS                 11

/* The computer wizards' grouping of spells: Spell_Data ai_group. Where a group is numbered, 1 to 4 run
   from its weakest spells to its strongest. Groups the code never names are left out. */
#define SPELL_GROUP_NONE                 0  /* never chosen */
#define SPELL_GROUP_DISPEL_1             1
#define SPELL_GROUP_COMBAT_ATTACK_1      5  /* direct damage and curses in combat */
#define SPELL_GROUP_MOVEMENT_1           6  /* and what helps units cross the map */
#define SPELL_GROUP_UNIT_STRENGTH_1      7
#define SPELL_GROUP_CITY_1               8
#define SPELL_GROUP_OVERLAND_ATTACK_1    9  /* no spell is in it */
#define SPELL_GROUP_UNIT_PROTECTION_1    10
#define SPELL_GROUP_COMBAT_SPECIAL_1     12  /* Disrupt; 2: Raise Dead, Mana Leak; 3: Haste; 4: Animate Dead */
#define SPELL_GROUP_CITY_CURSE_1         14
#define SPELL_GROUP_COMBAT_SUMMONING_1   16
#define SPELL_GROUP_COMBAT_ENCHANTMENT_1 17
#define SPELL_GROUP_HEALING              18
#define SPELL_GROUP_SPELL_LOCK           19
#define SPELL_GROUP_DISPEL_2             20  /* Dispel Magic True */
#define SPELL_GROUP_COMBAT_ATTACK_2      24
#define SPELL_GROUP_MOVEMENT_2           25
#define SPELL_GROUP_UNIT_STRENGTH_2      26
#define SPELL_GROUP_CITY_2               27  /* no spell is in it */
#define SPELL_GROUP_OVERLAND_ATTACK_2    28  /* Ice Storm, Fire Storm, Black Wind */
#define SPELL_GROUP_UNIT_PROTECTION_2    29
#define SPELL_GROUP_COMBAT_SPECIAL_2     31
#define SPELL_GROUP_CITY_CURSE_2         33
#define SPELL_GROUP_COMBAT_SUMMONING_2   35
#define SPELL_GROUP_COMBAT_ENCHANTMENT_2 36
#define SPELL_GROUP_CHANGE_TERRAIN       37  /* and Transmute */
#define SPELL_GROUP_AGAINST_WIZARD       38  /* Spell Blast, Drain Power, Subversion, Cruel Unminding */
#define SPELL_GROUP_STASIS               39
#define SPELL_GROUP_WARP_NODE            41
#define SPELL_GROUP_DISPEL_3             43  /* no spell is in it */
#define SPELL_GROUP_COMBAT_ATTACK_3      47
#define SPELL_GROUP_MOVEMENT_3           48
#define SPELL_GROUP_UNIT_STRENGTH_3      50  /* no spell is in it */
#define SPELL_GROUP_CITY_3               51
#define SPELL_GROUP_OVERLAND_ATTACK_3    52
#define SPELL_GROUP_UNIT_PROTECTION_3    53
#define SPELL_GROUP_COMBAT_SPECIAL_3     55
#define SPELL_GROUP_CITY_CURSE_3         57
#define SPELL_GROUP_COMBAT_SUMMONING_3   59
#define SPELL_GROUP_COMBAT_ENCHANTMENT_3 60
#define SPELL_GROUP_CITY_WARD            66  /* Spell Ward and Consecration */
#define SPELL_GROUP_COMBAT_ATTACK_4      70
#define SPELL_GROUP_MOVEMENT_4           71
#define SPELL_GROUP_UNIT_STRENGTH_4      72  /* no spell is in it */
#define SPELL_GROUP_CITY_4               73
#define SPELL_GROUP_OVERLAND_ATTACK_4    74  /* no spell is in it */
#define SPELL_GROUP_UNIT_PROTECTION_4    75
#define SPELL_GROUP_COMBAT_SPECIAL_4     77
#define SPELL_GROUP_CITY_CURSE_4         79
#define SPELL_GROUP_COMBAT_SUMMONING_4   81  /* no spell is in it */
#define SPELL_GROUP_COMBAT_ENCHANTMENT_4 82
#define SPELL_GROUP_GREAT_UNSUMMONING    83
#define SPELL_GROUP_TIME_STOP            84
#define SPELL_GROUP_DEATH_WISH           86
#define SPELL_GROUP_SPELL_OF_MASTERY     90
#define NUM_SPELL_GROUPS                 92

/* A mouse region: the cursor shown while the pointer is in a screen rectangle (Set_Mouse_Regions). */
struct Mouse_Region {
    int cursor;          /* shape number, from 1; 0 for none */
    int hotspot;         /* pixels from the shape's top-left to the point it marks, in x and in y */
    int x1, y1, x2, y2;  /* the rectangle in screen pixels, edges included */
};
/* A unit type: its bytes from offset 2 on are copied whole into a Battle_Unit (Load_Battle_Unit). */
struct Unit_Type {
    char *name;
    signed char melee;
    signed char range;
    signed char ranged_attack_type;        /* RANGED_ constants */
    char unused_5;
    signed char to_hit;
    signed char defense;
    signed char resistance;
    char movement;                         /* in half moves */
    int cost;
    signed char upkeep;
    char race;                             /* RACE_ constants */
    unsigned char building_1_or_portrait;  /* first building needed (0 none); a hero's PORTRAIT.LBX entry */
    unsigned char building_2_or_slots;     /* second building needed (0 none); a hero's item slots, 0-3
                                              (Set_Hero_Item_Slots) */
    int picture;                           /* its UNITS1/UNITS2.LBX entry, loaded at start */
    signed char hit_points;
    char scouting;
    signed char transport_capacity;
    signed char figures;
    signed char construction;
    unsigned char ability_strength;
    signed char movement_flags;
    int immunities;                        /* Lucky and each immunity (immunity_table), Summon Demons
                                              0x1800, Caster 0x6000; 0x8000 prefixes the race_types
                                              adjective */
    signed char spell_abilities;
    int abilities;
    int attack_flags;
    unsigned char sounds;                  /* high nibble SOUNDFX move sound, low nibble CMBTSND attack sound */
};
/* Bits of a unit type's (and a battle unit's) abilities. */
#define ABILITY_FANTASTIC 0x0001  /* a fantastic unit, summoned by a spell: it costs mana, not gold or food */
#define ABILITY_PLANE_SHIFT 0x0004
#define ABILITY_HEALER 0x0010  /* heals the units on its square a fifth of their hit points each turn */
#define ABILITY_CREATE_OUTPOST 0x0020
#define ABILITY_CREATE_UNDEAD 0x0080
#define ABILITY_WIND_WALKING 0x1000
#define ABILITY_REGENERATION 0x2000
#define ABILITY_MELD_WITH_NODE 0x0400
#define ABILITY_PURIFY 0x4000
/* Bits of a unit type's spell_abilities (spell_ability_table). */
#define ABILITY_FIREBALL_SPELL  0x02
#define ABILITY_DOOM_BOLT_SPELL 0x04
#define ABILITY_IMMOLATION      0x08
#define ABILITY_CAUSE_FEAR_SPELL 0x20
/* An ability the unit view and build screen list: its name, its bit, its picture and its help
   entry (List_Unit_Abilities, List_Unit_Type_Abilities). */
struct Unit_Ability {
    char *name;
    int flag;               /* the ability's bit in the unit type's word its table is tested against */
    unsigned char picture;  /* index into ability_icon_pictures, the SPECIAL.LBX pictures */
    int help_entry;         /* HELP.LBX entry */
};
struct Hero_Ability {
    long flag;              /* the ability's bit in hero_stats abilities */
    unsigned char picture;  /* index into ability_icon_pictures, the SPECIAL.LBX pictures */
    int help_entry;         /* HELP.LBX entry */
};
/* A Thrown, Breath or Gaze ability, listed when a battle unit's ranged_attack_type matches. */
struct Ranged_Attack_Ability {
    char *name;
    signed char ranged_attack_type;  /* RANGED_THROWN and up */
    unsigned char picture;           /* index into ability_icon_pictures, the SPECIAL.LBX pictures */
    int help_entry;                  /* HELP.LBX entry */
};
/* One of the three Chaos Channels effects, listed when its bit is set in a unit's mutations. */
struct Chaos_Channel_Ability {
    char *name;
    unsigned char flag;     /* the effect's bit in unit_list mutations (4, 8 or 0x10) */
    unsigned char picture;  /* index into ability_icon_pictures, the SPECIAL.LBX pictures */
    int help_entry;         /* HELP.LBX entry */
};
/* A unit enchantment, curse or item enchantment the unit view lists: its spell's name, flag bit, picture,
   help entry. */
struct Unit_Spell {
    char *name;
    long flag;              /* the spell's bit in unit_list enchantments, or the battle unit's combat_spells
                               or item_enchantments */
    unsigned char picture;  /* index into ability_icon_pictures, or into item_power_pictures in the item
                               enchantments' table */
    int help_entry;         /* HELP.LBX entry */
};
/* The list List_Unit_Abilities and List_Unit_Type_Abilities fill for the unit view and build
   screen: per entry its text, its unit enchantment, its picture and its help entry. */
struct Ability_List {
    char names[MAX_LISTED_ABILITIES][30];
    long enchantments[MAX_LISTED_ABILITIES];  /* the unit enchantment's bit (dispellable), or a LISTED_ constant */
    int pictures[MAX_LISTED_ABILITIES];
    int help_entries[MAX_LISTED_ABILITIES];   /* HELP.LBX entry; a hero's item: its item_list index;
                                                 negated for an empty hero item slot */
};
/* A picture's header: width, height, current frame, frame count, loop frame, EMS handle (0 when
   in memory) and page, offset in that page, palette record's offset, then two bytes saying how
   its frames are drawn; the frame offsets follow from 0x12. The routines copy only its first 16 bytes and
   read the last two from the picture itself (Draw_Picture, Draw_Picture_To_Bitmap). */
struct Picture_Header {
    int width, height;
    int next_frame;      /* the frame drawn next, from 0 */
    int num_frames;
    int loop_frame;      /* the frame drawing goes back to after the last */
    char emm_handle;     /* EMS handle holding the picture's data; 0 when in conventional memory */
    char emm_page;       /* EMS logical page where the data starts */
    int emm_offset;      /* the data's offset in that page */
    int palette_offset;  /* offset of the palette record from the header; 0 if none */
    char full_frames;           /* nonzero if each frame is whole; 0 if each draws only its changes over the
                                   frame before */
    char remap_colors;           /* nonzero if the frames use remap colors (0xE8 and up) */
};
struct Enemy_Group {
    char x, y, plane;
    signed char landmass;   /* square_landmass land region of its square, as Ai_Group's; nothing sets it */
    unsigned strength;  /* sum of its units' AI combat values; transports, settlers and engineers add 0 */
};
/* One of the AI wizard's own groups, the units on one map square (AI_Survey_Cities_And_Groups). */
struct Ai_Group {
    char x, y, plane;
    unsigned char flags;
    int strength;         /* sum of its units' ratings (Unit_Rating); -1 once given orders */
    char transport_room;  /* transport capacity left after its units that cannot cross water; 8 if one
                             passes Unit_Has_Wind_Walking */
    char num_units;
    char landmass;        /* square_landmass land region of its square */
    char group_order;     /* ORDER_BUILD_ROAD, ORDER_GO_TO or ORDER_AI_WAIT */
};
/* Bits of an Ai_Group's flags (AI_Survey_Cities_And_Groups). */
#define AI_GROUP_TRANSPORT      0x01  /* a unit has transport capacity */
#define AI_GROUP_CONSTRUCTION   0x02  /* a unit has Construction (engineers) */
#define AI_GROUP_PURIFY         0x04  /* a unit can Purify */
#define AI_GROUP_CROSSES_WATER  0x08  /* every unit flies or crosses water */
#define AI_GROUP_WIND_WALKING   0x10  /* a unit with Wind Walking carries the group over water */
#define AI_GROUP_HERO_OR_SHIP   0x20  /* a unit type below 40: a hero, a ship, the Catapult or Barbarian Spearmen */
#define AI_GROUP_MELD_WITH_NODE 0x40  /* a unit can Meld With Node */
#define AI_GROUP_CREATE_OUTPOST 0x80  /* a unit can Create Outpost; for the neutral player, also a fantastic unit */
/* Realms of magic: the index of spell_books and spell_status, and a spell's realm. */
#define REALM_NONE    (-1)
#define REALM_NATURE  0
#define REALM_SORCERY 1
#define REALM_CHAOS   2
#define REALM_LIFE    3
#define REALM_DEATH   4
#define REALM_ARCANE  5
#define NUM_REALMS    6
/* A wizard's special abilities, in the order of Wizard_Record's fields. */
#define RETORT_ALCHEMY         0
#define RETORT_WARLORD         1
#define RETORT_CHAOS_MASTERY   2
#define RETORT_NATURE_MASTERY  3
#define RETORT_SORCERY_MASTERY 4
#define RETORT_INFERNAL_POWER  5
#define RETORT_DIVINE_POWER    6
#define RETORT_SAGE_MASTER     7
#define RETORT_CHANNELER       8
#define RETORT_MYRRAN          9
#define RETORT_ARCHMAGE        10
#define RETORT_MANA_FOCUSING   11
#define RETORT_NODE_MASTERY    12
#define RETORT_FAMOUS          13
#define RETORT_RUNEMASTER      14
#define RETORT_CONJURER        15
#define RETORT_CHARISMATIC     16
#define RETORT_ARTIFICER       17
#define NUM_RETORTS            18
/* What a city yields, as the city screen's rows and the resource pictures are ordered. */
#define RESOURCE_FOOD         0
#define RESOURCE_PRODUCTION   1
#define RESOURCE_GOLD         2
#define RESOURCE_POWER        3
#define RESOURCE_RESEARCH     4
#define RESOURCE_GOLD_DEFICIT 5  /* resource_ten_pictures only */
#define NUM_RESOURCES         5
/* Pictures of spell_screen_pictures after the realms' bar segments: the scroll or book and its page arrows. */
#define SPELL_SCREEN_SCROLL       6
#define SPELL_SCREEN_SCROLL_RIGHT 8
#define SPELL_SCREEN_SCROLL_LEFT  9
#define SPELL_SCREEN_BOOK_RIGHT   10
#define SPELL_SCREEN_BOOK_LEFT    11
/* The rows of realm_glow_colors and realm_glow_colors, the realms in the order of their
   names. */
#define GLOW_NONE    (-1)
#define GLOW_CHAOS   0
#define GLOW_DEATH   1
#define GLOW_LIFE    2
#define GLOW_NATURE  3
#define GLOW_SORCERY 4
/* Races of cities and units; a fantastic unit's race is its realm. */
#define RACE_BARBARIAN 0
#define RACE_BEASTMEN  1
#define RACE_DARK_ELF  2
#define RACE_DRACONIAN 3
#define RACE_DWARVEN   4
#define RACE_GNOLL     5
#define RACE_HALFLING  6
#define RACE_HIGH_ELF  7
#define RACE_HIGH_MEN  8
#define RACE_KLACKON   9
#define RACE_LIZARDMAN 10
#define RACE_NOMAD     11
#define RACE_ORC       12
#define RACE_TROLL     13
#define RACE_NONE      14  /* the ships and the Catapult */
#define RACE_ARCANE    15
#define RACE_NATURE    16
#define RACE_SORCERY   17
#define RACE_CHAOS     18
#define RACE_LIFE      19
#define RACE_DEATH     20
/* Owners that are no wizard; a wizard's number is its index in wizard_records, 0 the human
   player. */
#define PLAYER_HUMAN   0
#define PLAYER_NONE    (-1)  /* nobody; for a unit, one that is gone */
#define PLAYER_NEUTRAL 5  /* the neutral cities, raiders and rampaging monsters */
#define PLAYER_UNOWNED 6  /* in combat: the side of a lair's guards, whom nobody owns */
/* Planes. */
#define PLANE_ARCANUS 0
#define PLANE_MYRROR  1
#define PLANE_COMBAT_SUMMON 9  /* a unit summoned in combat, gone with it */
/* A computer wizard's personality. */
#define PERSONALITY_MANIACAL   0
#define PERSONALITY_RUTHLESS   1
#define PERSONALITY_AGGRESSIVE 2
#define PERSONALITY_CHAOTIC    3
#define PERSONALITY_LAWFUL     4
#define PERSONALITY_PEACEFUL   5
/* A computer wizard's objective. */
#define OBJECTIVE_PRAGMATIST    0
#define OBJECTIVE_MILITARIST    1
#define OBJECTIVE_THEURGIST     2
#define OBJECTIVE_PERFECTIONIST 3
#define OBJECTIVE_EXPANSIONIST  4

/* What a city can produce, as a computer player's objective weighs it: Building_Type's category,
   or for a unit one of the last two. */
#define BUILD_CATEGORY_NONE       0  /* Trade Goods, Housing */
#define BUILD_CATEGORY_COMMERCE   1  /* Marketplace, Bank, Merchants' Guild, Maritime Guild */
#define BUILD_CATEGORY_RELIGION   2  /* Shrine to Cathedral */
#define BUILD_CATEGORY_LEARNING   3  /* Library to Wizards' Guild, Alchemists' Guild */
#define BUILD_CATEGORY_MILITARY   4  /* Barracks to War College, Smithy, Stables, City Walls and the like */
#define BUILD_CATEGORY_PRODUCTION 5  /* Sawmill, Foresters' Guild, Builders' Hall, Miners' Guild */
#define BUILD_CATEGORY_FOOD       6  /* Granary, Farmers' Market, Animists' Guild */
#define BUILD_CATEGORY_SHIPS      7  /* Ship Wrights' Guild, Ship Yard */
#define BUILD_CATEGORY_UNITS      8  /* fighting units */
#define BUILD_CATEGORY_EXPANSION  9  /* settlers and engineers */
#define NUM_BUILD_CATEGORIES      10
/* Treaties, by how one wizard stands to another. */
#define TREATY_NONE        0
#define TREATY_WIZARD_PACT 1
#define TREATY_ALLIANCE    2
#define TREATY_WAR         3
#define TREATY_FINAL_WAR   4  /* war without end */
/* Buildings: the index of a city's buildings and of building_data, its record in BUILDDAT.LBX. */
#define BUILDING_NONE               0
#define BUILDING_TRADE_GOODS        1
#define BUILDING_HOUSING            2
#define BUILDING_BARRACKS           3
#define BUILDING_ARMORY             4
#define BUILDING_FIGHTERS_GUILD     5
#define BUILDING_ARMORERS_GUILD     6
#define BUILDING_WAR_COLLEGE        7
#define BUILDING_SMITHY             8
#define BUILDING_STABLES            9
#define BUILDING_ANIMISTS_GUILD     10
#define BUILDING_FANTASTIC_STABLE   11
#define BUILDING_SHIP_WRIGHTS_GUILD 12
#define BUILDING_SHIP_YARD          13
#define BUILDING_MARITIME_GUILD     14
#define BUILDING_SAWMILL            15
#define BUILDING_LIBRARY            16
#define BUILDING_SAGES_GUILD        17
#define BUILDING_ORACLE             18
#define BUILDING_ALCHEMISTS_GUILD   19
#define BUILDING_UNIVERSITY         20
#define BUILDING_WIZARDS_GUILD      21
#define BUILDING_SHRINE             22
#define BUILDING_TEMPLE             23
#define BUILDING_PARTHENON          24
#define BUILDING_CATHEDRAL          25
#define BUILDING_MARKETPLACE        26
#define BUILDING_BANK               27
#define BUILDING_MERCHANTS_GUILD    28
#define BUILDING_GRANARY            29
#define BUILDING_FARMERS_MARKET     30
#define BUILDING_FORESTERS_GUILD    31
#define BUILDING_BUILDERS_HALL      32
#define BUILDING_MECHANICIANS_GUILD 33
#define BUILDING_MINERS_GUILD       34
#define BUILDING_CITY_WALLS         35
#define NUM_BUILDINGS               36
/* What stands in the city view beside the buildings, numbered after them. */
#define NUM_CITY_SIZES           6    /* outpost to capital, first in city_size_names; the features follow */
#define FEATURE_SUMMONING_CIRCLE 100
#define FEATURE_EARTH_GATE       101
#define FEATURE_STREAM_OF_LIFE   102
#define FEATURE_ASTRAL_GATE      103
#define FEATURE_FORTRESS         104
#define FEATURE_DARK_RITUALS     105
#define FEATURE_ALTAR_OF_BATTLE  106
/* The other values of a cell of city_view_grid. */
#define CITY_VIEW_EMPTY      0
#define CITY_VIEW_LOT        1
#define CITY_VIEW_HOUSE      2
#define CITY_VIEW_OFF_GROUND (-1)
#define CITY_VIEW_ROAD       (-2)
#define CITY_VIEW_TREE       (-3)
#define CITY_VIEW_ROCK       (-4)
#define CITY_VIEW_KEPT_ROAD  (-5)  /* a road beside a lot, kept when the roads are thinned out */
/* The size of city_view_grid. */
#define CITY_VIEW_ROWS    15
#define CITY_VIEW_COLUMNS 23
/* The terrain a building needs, in building_1_or_terrain in place of a building. */
#define BUILDING_TERRAIN_NONE       100  /* the terrains are above it */
#define BUILDING_TERRAIN_FOREST     101
#define BUILDING_TERRAIN_GRASSLANDS 104
#define BUILDING_TERRAIN_WATER      110
#define BUILDING_TERRAIN_HILLS      200  /* or Mountain */
/* The state of each of a city's buildings. */
#define NOT_BUILT (-1)
#define REPLACED  0  /* by a building that does more, such as a Shrine by a Temple */
#define BUILT     1
#define SOLD      2  /* sold or destroyed this turn */
/* What a city is producing, where it is not a building. */
#define PRODUCING_COMPUTER_CHOOSES (-4)  /* the computer is to choose */
#define PRODUCING_UNIT             100  /* plus the unit type */
/* City spells: the index of a city's city_spells and a battle's city_enchantments. */
#define CITY_SPELL_WALL_OF_FIRE     0
#define CITY_SPELL_CHAOS_RIFT       1
#define CITY_SPELL_DARK_RITUALS     2
#define CITY_SPELL_EVIL_PRESENCE    3
#define CITY_SPELL_CURSED_LANDS     4
#define CITY_SPELL_PESTILENCE       5
#define CITY_SPELL_CLOUD_OF_SHADOW  6
#define CITY_SPELL_FAMINE           7
#define CITY_SPELL_FLYING_FORTRESS  8
#define CITY_SPELL_NATURE_WARD      9
#define CITY_SPELL_SORCERY_WARD     10
#define CITY_SPELL_CHAOS_WARD       11
#define CITY_SPELL_LIFE_WARD        12
#define CITY_SPELL_DEATH_WARD       13
#define CITY_SPELL_NATURES_EYE      14
#define CITY_SPELL_EARTH_GATE       15
#define CITY_SPELL_STREAM_OF_LIFE   16
#define CITY_SPELL_GAIAS_BLESSING   17
#define CITY_SPELL_INSPIRATIONS     18
#define CITY_SPELL_PROSPERITY       19
#define CITY_SPELL_ASTRAL_GATE      20
#define CITY_SPELL_HEAVENLY_LIGHT   21
#define CITY_SPELL_CONSECRATION     22
#define CITY_SPELL_WALL_OF_DARKNESS 23
#define CITY_SPELL_ALTAR_OF_BATTLE  24
#define CITY_SPELL_NIGHTSHADE       25  /* no spell: the Nightshade in its area */
#define NUM_CITY_SPELLS             26
/* Global enchantments: the index of a wizard's enchantments. */
#define GLOBAL_ETERNAL_NIGHT    0
#define GLOBAL_EVIL_OMENS       1
#define GLOBAL_ZOMBIE_MASTERY   2
#define GLOBAL_AURA_OF_MAJESTY  3
#define GLOBAL_WIND_MASTERY     4
#define GLOBAL_SUPPRESS_MAGIC   5
#define GLOBAL_TIME_STOP        6
#define GLOBAL_NATURE_AWARENESS 7
#define GLOBAL_NATURES_WRATH    8
#define GLOBAL_HERB_MASTERY     9
#define GLOBAL_CHAOS_SURGE      10
#define GLOBAL_DOOM_MASTERY     11
#define GLOBAL_GREAT_WASTING    12
#define GLOBAL_METEOR_STORM     13
#define GLOBAL_ARMAGEDDON       14
#define GLOBAL_TRANQUILITY      15
#define GLOBAL_LIFE_FORCE       16
#define GLOBAL_CRUSADE          17
#define GLOBAL_JUST_CAUSE       18
#define GLOBAL_HOLY_ARMS        19
#define GLOBAL_PLANAR_SEAL      20
#define GLOBAL_CHARM_OF_LIFE    21
#define GLOBAL_DETECT_MAGIC     22
#define GLOBAL_AWARENESS        23
#define NUM_GLOBAL_ENCHANTMENTS 24
/* Combat enchantments: the index of combat_wide_enchantments of the attacker's; the defender's is the
   next. */
#define COMBAT_WIDE_TRUE_LIGHT        0
#define COMBAT_WIDE_DARKNESS          2
#define COMBAT_WIDE_WARP_REALITY      4
#define COMBAT_WIDE_BLACK_PRAYER      6
#define COMBAT_WIDE_WRACK             8
#define COMBAT_WIDE_METAL_FIRES       10
#define COMBAT_WIDE_PRAYER            12
#define COMBAT_WIDE_HIGH_PRAYER       14
#define COMBAT_WIDE_TERROR            16
#define COMBAT_WIDE_CALL_LIGHTNING    18
#define COMBAT_WIDE_COUNTER_MAGIC     20
#define COMBAT_WIDE_MASS_INVISIBILITY 22
#define COMBAT_WIDE_ENTANGLE          24
#define COMBAT_WIDE_MANA_LEAK         26
#define COMBAT_WIDE_BLUR              28
#define NUM_COMBAT_WIDE               30
/* City sizes. */
#define CITY_OUTPOST 0
#define CITY_HAMLET  1
#define CITY_VILLAGE 2
#define CITY_TOWN    3
#define CITY_CITY    4
#define CITY_CAPITAL 5
/* An overland unit's orders. */
#define ORDER_NONE       0
#define ORDER_PATROL     1
#define ORDER_BUILD_ROAD 2
#define ORDER_GO_TO      3
#define ORDER_DONE       4
#define ORDER_WAIT       5
#define ORDER_CASTING    6  /* 7 too */
#define ORDER_PURIFY     8
#define ORDER_MELD       9
#define ORDER_SETTLE     10
#define ORDER_AI_WAIT    11
#define ORDER_MOVE       16
#define ORDER_UNUSED_100 100  /* Select_Next_Unit passes over such a unit; nothing gives this order */
#define ORDER_PURIFIED   111  /* its square is purified; the order ends this turn */
/* A battle unit's status. */
#define BATTLE_ACTIVE      0
#define BATTLE_RECALLED    1  /* to its wizard's summoning circle */
#define BATTLE_FLED        2
#define BATTLE_SITTING_OUT 3  /* takes no part, such as a ship in a city combat */
#define BATTLE_DEAD        4
#define BATTLE_UNDEAD      5  /* killed by damage that raises undead */
#define BATTLE_GONE        6  /* destroyed beyond raising */
/* Ranged attack types; the 20s are missiles and the 30s magical attacks. */
#define RANGED_NONE             (-1)
#define MELEE_ATTACK            0    /* where an attack type may also be a melee attack */
#define RANGED_ROCK             10
#define RANGED_CANNON           11  /* no unit has it */
#define RANGED_BOW              20
#define RANGED_SLING            21
#define RANGED_MISSILE_22       22  /* no unit has it */
#define RANGED_LIGHTNING        30
#define RANGED_FIREBALL         31
#define RANGED_ILLUSION         32
#define RANGED_DEATH_BOLT       33
#define RANGED_ICE_BOLT         34
#define RANGED_HOLY             35
#define RANGED_DARK_ELF         36
#define RANGED_SPRITE           37
#define RANGED_NATURE           38
#define RANGED_THROWN           100
#define RANGED_FIRE_BREATH      101
#define RANGED_LIGHTNING_BREATH 102
#define RANGED_STONING_GAZE     103
#define RANGED_DOOM_GAZE        104
#define RANGED_DEATH_GAZE       105
#define RANGED_KIND_ROCKS       1  /* the kinds: a ranged attack type / 10 */
#define RANGED_KIND_MISSILES    2
#define RANGED_KIND_MAGIC       3
/* The missiles of ranged attacks: rows of missile_pictures. */
#define MISSILE_LIGHTNING  0
#define MISSILE_BOW        1
#define MISSILE_FIREBALL   2
#define MISSILE_ILLUSION   3
#define MISSILE_ROCK       4
#define MISSILE_SLING      5
#define MISSILE_DEATH_BOLT 6
#define MISSILE_ICE_BOLT   7
#define MISSILE_HOLY       9
#define MISSILE_DARK_ELF   10
#define MISSILE_SPRITE     11
#define MISSILE_CANNON     14
/* Item types. */
#define ITEM_SWORD      0
#define ITEM_MACE       1
#define ITEM_AXE        2
#define ITEM_BOW        3
#define ITEM_STAFF      4
#define ITEM_WAND       5
#define ITEM_MISC       6
#define ITEM_SHIELD     7
#define ITEM_CHAIN_MAIL 8
#define ITEM_PLATE_MAIL 9
/* Types of lair_sites. */
#define LAIR_TOWER           0
#define LAIR_CHAOS_NODE      1
#define LAIR_NATURE_NODE     2
#define LAIR_SORCERY_NODE    3
#define LAIR_MYSTERIOUS_CAVE 4
#define LAIR_DUNGEON         5
#define LAIR_ANCIENT_TEMPLE  6
#define LAIR_ABANDONED_KEEP  7
#define LAIR_MONSTER_LAIR    8
#define LAIR_RUINS           9
#define LAIR_FALLEN_TEMPLE   10
/* Types of magic_nodes. */
#define NODE_SORCERY 0
#define NODE_NATURE  1
#define NODE_CHAOS   2
/* Types of control_table. */
#define CONTROL_BUTTON         0
#define CONTROL_TOGGLE         1
#define CONTROL_LATCHING       2
#define CONTROL_RADIO          3
#define CONTROL_TEXT_ENTRY     4
#define CONTROL_PICTURE_AREA   5
#define CONTROL_SLIDER         6
#define CONTROL_CLICK_AREA     7
#define CONTROL_KEY_STRING     8
#define CONTROL_SET_VALUE_AREA 9
#define CONTROL_LIST_ENTRY     10
#define CONTROL_TEXT_FIELD     11
#define CONTROL_GRID           12
/* Unit types: the index of unit_types. The heroes come first, the fantastic units last. */
#define UNIT_HERO_DWARF              0
#define UNIT_HERO_BARBARIAN          1
#define UNIT_HERO_SAGE               2
#define UNIT_HERO_DERVISH            3
#define UNIT_HERO_BEASTMASTER        4
#define UNIT_HERO_BARD               5
#define UNIT_HERO_ORC_WARRIOR        6
#define UNIT_HERO_HEALER             7
#define UNIT_HERO_HUNTRESS           8
#define UNIT_HERO_THIEF              9
#define UNIT_HERO_DRUID              10
#define UNIT_HERO_WAR_MONK           11
#define UNIT_HERO_WARRIOR_MAGE       12
#define UNIT_HERO_MAGICIAN           13
#define UNIT_HERO_ASSASSIN           14
#define UNIT_HERO_WIND_MAGE          15
#define UNIT_HERO_RANGER             16
#define UNIT_HERO_DRACONIAN          17
#define UNIT_HERO_WITCH              18
#define UNIT_HERO_GOLDEN_ONE         19
#define UNIT_HERO_NINJA              20
#define UNIT_HERO_ROGUE              21
#define UNIT_HERO_AMAZON             22
#define UNIT_HERO_WARLOCK            23
#define UNIT_HERO_UNKNOWN            24
#define UNIT_HERO_ILLUSIONIST        25
#define UNIT_HERO_SWORDSMAN          26
#define UNIT_HERO_PRIESTESS          27
#define UNIT_HERO_PALADIN            28
#define UNIT_HERO_BLACK_KNIGHT       29
#define UNIT_HERO_ELVEN_ARCHER       30
#define UNIT_HERO_KNIGHT             31
#define UNIT_HERO_NECROMANCER        32
#define UNIT_HERO_CHAOS_WARRIOR      33
#define UNIT_HERO_CHOSEN             34
#define UNIT_TRIREME                 35
#define UNIT_GALLEY                  36
#define UNIT_CATAPULT                37
#define UNIT_WARSHIP                 38
#define UNIT_BARBARIAN_SPEARMEN      39
#define UNIT_BARBARIAN_SWORDSMEN     40
#define UNIT_BARBARIAN_BOWMEN        41
#define UNIT_BARBARIAN_CAVALRY       42
#define UNIT_BARBARIAN_SHAMAN        43
#define UNIT_BARBARIAN_SETTLERS      44
#define UNIT_BARBARIAN_BERSERKERS    45
#define UNIT_BEASTMEN_SPEARMEN       46
#define UNIT_BEASTMEN_SWORDSMEN      47
#define UNIT_BEASTMEN_HALBERDIERS    48
#define UNIT_BEASTMEN_BOWMEN         49
#define UNIT_BEASTMEN_PRIESTS        50
#define UNIT_BEASTMEN_MAGICIANS      51
#define UNIT_BEASTMEN_ENGINEERS      52
#define UNIT_BEASTMEN_SETTLERS       53
#define UNIT_BEASTMEN_CENTAURS       54
#define UNIT_BEASTMEN_MANTICORES     55
#define UNIT_BEASTMEN_MINOTAURS      56
#define UNIT_DARK_ELF_SPEARMEN       57
#define UNIT_DARK_ELF_SWORDSMEN      58
#define UNIT_DARK_ELF_HALBERDIERS    59
#define UNIT_DARK_ELF_CAVALRY        60
#define UNIT_DARK_ELF_PRIESTS        61
#define UNIT_DARK_ELF_SETTLERS       62
#define UNIT_DARK_ELF_NIGHTBLADES    63
#define UNIT_DARK_ELF_WARLOCKS       64
#define UNIT_DARK_ELF_NIGHTMARES     65
#define UNIT_DRACONIAN_SPEARMEN      66
#define UNIT_DRACONIAN_SWORDSMEN     67
#define UNIT_DRACONIAN_HALBERDIERS   68
#define UNIT_DRACONIAN_BOWMEN        69
#define UNIT_DRACONIAN_SHAMAN        70
#define UNIT_DRACONIAN_MAGICIANS     71
#define UNIT_DRACONIAN_ENGINEERS     72
#define UNIT_DRACONIAN_SETTLERS      73
#define UNIT_DRACONIAN_DOOM_DRAKES   74
#define UNIT_DRACONIAN_AIR_SHIP      75
#define UNIT_DWARVEN_SWORDSMEN       76
#define UNIT_DWARVEN_HALBERDIERS     77
#define UNIT_DWARVEN_ENGINEERS       78
#define UNIT_DWARVEN_HAMMERHANDS     79
#define UNIT_DWARVEN_STEAM_CANNON    80
#define UNIT_DWARVEN_GOLEM           81
#define UNIT_DWARVEN_SETTLERS        82
#define UNIT_GNOLL_SPEARMEN          83
#define UNIT_GNOLL_SWORDSMEN         84
#define UNIT_GNOLL_HALBERDIERS       85
#define UNIT_GNOLL_BOWMEN            86
#define UNIT_GNOLL_SETTLERS          87
#define UNIT_GNOLL_WOLF_RIDERS       88
#define UNIT_HALFLING_SPEARMEN       89
#define UNIT_HALFLING_SWORDSMEN      90
#define UNIT_HALFLING_BOWMEN         91
#define UNIT_HALFLING_SHAMAN         92
#define UNIT_HALFLING_SETTLERS       93
#define UNIT_HALFLING_SLINGERS       94
#define UNIT_HIGH_ELF_SPEARMEN       95
#define UNIT_HIGH_ELF_SWORDSMEN      96
#define UNIT_HIGH_ELF_HALBERDIERS    97
#define UNIT_HIGH_ELF_CAVALRY        98
#define UNIT_HIGH_ELF_MAGICIANS      99
#define UNIT_HIGH_ELF_SETTLERS       100
#define UNIT_HIGH_ELF_LONGBOWMEN     101
#define UNIT_HIGH_ELF_ELVEN_LORDS    102
#define UNIT_HIGH_ELF_PEGASAI        103
#define UNIT_HIGH_MEN_SPEARMEN       104
#define UNIT_HIGH_MEN_SWORDSMEN      105
#define UNIT_HIGH_MEN_BOWMEN         106
#define UNIT_HIGH_MEN_CAVALRY        107
#define UNIT_HIGH_MEN_PRIESTS        108
#define UNIT_HIGH_MEN_MAGICIANS      109
#define UNIT_HIGH_MEN_ENGINEERS      110
#define UNIT_HIGH_MEN_SETTLERS       111
#define UNIT_HIGH_MEN_PIKEMEN        112
#define UNIT_HIGH_MEN_PALADINS       113
#define UNIT_KLACKON_SPEARMEN        114
#define UNIT_KLACKON_SWORDSMEN       115
#define UNIT_KLACKON_HALBERDIERS     116
#define UNIT_KLACKON_ENGINEERS       117
#define UNIT_KLACKON_SETTLERS        118
#define UNIT_KLACKON_STAG_BEETLE     119
#define UNIT_LIZARDMAN_SPEARMEN      120
#define UNIT_LIZARDMAN_SWORDSMEN     121
#define UNIT_LIZARDMAN_HALBERDIERS   122
#define UNIT_LIZARDMAN_JAVELINEERS   123
#define UNIT_LIZARDMAN_SHAMAN        124
#define UNIT_LIZARDMAN_SETTLERS      125
#define UNIT_LIZARDMAN_DRAGON_TURTLE 126
#define UNIT_NOMAD_SPEARMEN          127
#define UNIT_NOMAD_SWORDSMEN         128
#define UNIT_NOMAD_BOWMEN            129
#define UNIT_NOMAD_PRIESTS           130
#define UNIT_NOMAD_MAGICIANS         131
#define UNIT_NOMAD_SETTLERS          132
#define UNIT_NOMAD_HORSEBOWMEN       133
#define UNIT_NOMAD_PIKEMEN           134
#define UNIT_NOMAD_RANGERS           135
#define UNIT_NOMAD_GRIFFINS          136
#define UNIT_ORC_SPEARMEN            137
#define UNIT_ORC_SWORDSMEN           138
#define UNIT_ORC_HALBERDIERS         139
#define UNIT_ORC_BOWMEN              140
#define UNIT_ORC_CAVALRY             141
#define UNIT_ORC_SHAMAN              142
#define UNIT_ORC_MAGICIANS           143
#define UNIT_ORC_ENGINEERS           144
#define UNIT_ORC_SETTLERS            145
#define UNIT_ORC_WYVERN_RIDERS       146
#define UNIT_TROLL_SPEARMEN          147
#define UNIT_TROLL_SWORDSMEN         148
#define UNIT_TROLL_HALBERDIERS       149
#define UNIT_TROLL_SHAMAN            150
#define UNIT_TROLL_SETTLERS          151
#define UNIT_TROLL_WAR_TROLLS        152
#define UNIT_TROLL_WAR_MAMMOTHS      153
#define UNIT_MAGIC_SPIRIT            154
#define UNIT_HELL_HOUNDS             155
#define UNIT_GARGOYLES               156
#define UNIT_FIRE_GIANT              157
#define UNIT_FIRE_ELEMENTAL          158
#define UNIT_CHAOS_SPAWN             159
#define UNIT_CHIMERA                 160
#define UNIT_DOOM_BAT                161
#define UNIT_EFREET                  162
#define UNIT_HYDRA                   163
#define UNIT_GREAT_DRAKE             164
#define UNIT_SKELETONS               165
#define UNIT_GHOULS                  166
#define UNIT_NIGHT_STALKER           167
#define UNIT_WEREWOLVES              168
#define UNIT_DEMON                   169
#define UNIT_WRAITHS                 170
#define UNIT_SHADOW_DEMONS           171
#define UNIT_DEATH_KNIGHTS           172
#define UNIT_DEMON_LORD              173
#define UNIT_ZOMBIES                 174
#define UNIT_UNICORNS                175
#define UNIT_GUARDIAN_SPIRIT         176
#define UNIT_ANGEL                   177
#define UNIT_ARCH_ANGEL              178
#define UNIT_WAR_BEARS               179
#define UNIT_SPRITES                 180
#define UNIT_COCKATRICES             181
#define UNIT_BASILISK                182
#define UNIT_GIANT_SPIDERS           183
#define UNIT_STONE_GIANT             184
#define UNIT_COLOSSUS                185
#define UNIT_GORGONS                 186
#define UNIT_EARTH_ELEMENTAL         187
#define UNIT_BEHEMOTH                188
#define UNIT_GREAT_WYRM              189
#define UNIT_FLOATING_ISLAND         190
#define UNIT_PHANTOM_BEAST           191
#define UNIT_PHANTOM_WARRIORS        192
#define UNIT_STORM_GIANT             193
#define UNIT_AIR_ELEMENTAL           194
#define UNIT_DJINN                   195
#define UNIT_SKY_DRAKE               196
#define UNIT_NAGAS                   197
#define NUM_HERO_TYPES               35
#define NUM_ORDINARY_HEROES          24  /* the Dwarf to the Warlock; the champions follow, and last the Chosen */
#define NUM_CHAMPIONS                10
#define NUM_UNIT_TYPES               198
/* How a spell acts: Spell_Data type. From SPELL_TYPE_VARIABLE up the caster may add power to the spell. */
#define SPELL_TYPE_SUMMONING               0  /* a creature, to the overland map or a combat */
#define SPELL_TYPE_UNIT_ENCHANTMENT        1
#define SPELL_TYPE_CITY_ENCHANTMENT        2  /* on the caster's own city */
#define SPELL_TYPE_CITY_CURSE              3  /* on an enemy's city */
#define SPELL_TYPE_DAMAGE                  4
#define SPELL_TYPE_SPECIAL                 5  /* each has a routine of its own */
#define SPELL_TYPE_AGAINST_WIZARD          6
#define SPELL_TYPE_GLOBAL_ENCHANTMENT      9
#define SPELL_TYPE_COMBAT_ENCHANTMENT      10  /* on a combat, as Prayer */
#define SPELL_TYPE_ITEM_CREATION           11
#define SPELL_TYPE_DESTRUCTION             12  /* a unit that fails to resist is destroyed */
#define SPELL_TYPE_CURSE                   13  /* on an enemy unit that fails to resist */
#define SPELL_TYPE_UNRESISTED_CURSE        14  /* on an enemy unit, which cannot resist */
#define SPELL_TYPE_NORMAL_UNIT_ENCHANTMENT 15  /* not on fantastic units */
#define SPELL_TYPE_NORMAL_UNIT_CURSE       16  /* not on fantastic units */
#define SPELL_TYPE_VARIABLE                17
#define SPELL_TYPE_VARIABLE_AGAINST_WIZARD 17  /* no spell has it */
#define SPELL_TYPE_DISPEL_MAGIC            18
#define SPELL_TYPE_DISENCHANT              19
#define SPELL_TYPE_DISJUNCTION             20
#define SPELL_TYPE_COUNTER_MAGIC           21
#define SPELL_TYPE_VARIABLE_DAMAGE         22
#define SPELL_TYPE_VARIABLE_DESTRUCTION    23
/* Whether a wizard knows a spell: Wizard_Record spell_status. */
#define SPELL_STATUS_UNKNOWN         0  /* and not in its spell books */
#define SPELL_STATUS_LEARNABLE       1
#define SPELL_STATUS_KNOWN           2
#define SPELL_STATUS_RESEARCH_CHOICE 3  /* learnable, and among those offered for research */
/* What a combat spell may be aimed at: spell_target_mode. Those below SPELL_AIM_ENEMY aim at a square. */
#define SPELL_AIM_EMPTY_SQUARE 1
#define SPELL_AIM_SQUARE       2  /* empty or with any unit */
#define SPELL_AIM_CITY_WALL    3  /* a standing section */
#define SPELL_AIM_RIGHT_HALF   4  /* an empty square there, the human player attacking */
#define SPELL_AIM_LEFT_HALF    5  /* the same, defending */
#define SPELL_AIM_ENEMY        10
#define SPELL_AIM_NORMAL_ENEMY 11  /* not a fantastic unit */
#define SPELL_AIM_OWN          20
#define SPELL_AIM_NORMAL_OWN   21
#define SPELL_AIM_HERO         23
#define SPELL_AIM_ANY_UNIT     30  /* or a Magic Vortex */
/* Where a combat is fought, for the rules: combat_terrain. */
#define COMBAT_TERRAIN_LAND         0
#define COMBAT_TERRAIN_CITY         1  /* in strategic combat only */
#define COMBAT_TERRAIN_SORCERY_NODE 2
#define COMBAT_TERRAIN_NATURE_NODE  3
#define COMBAT_TERRAIN_CHAOS_NODE   4
#define COMBAT_TERRAIN_WATER        6
/* The land a combat map is made of and drawn with: terrain_kind. */
#define BATTLEFIELD_WATER      0
#define BATTLEFIELD_GRASSLANDS 1  /* also Swamp and River */
#define BATTLEFIELD_HILLS      2
#define BATTLEFIELD_DESERT     3
#define BATTLEFIELD_MOUNTAIN   4
#define BATTLEFIELD_TUNDRA     5
#define BATTLEFIELD_FOREST     6
/* A combat map square's terrain. */
#define COMBAT_SQUARE_OPEN     0
#define COMBAT_SQUARE_ROUGH    1
#define COMBAT_SQUARE_GROUND_2 2  /* open ground of another look */
#define COMBAT_SQUARE_RIVER    3
#define COMBAT_SQUARE_OCEAN    4
#define COMBAT_SQUARE_CLOUD    5
/* A section of the City Walls: Combat_Map wall_sections. */
#define WALL_SECTION_NONE     0
#define WALL_SECTION_STANDING 1
#define WALL_SECTION_BROKEN   2
/* The wall a combat spell raises: wall_rise_kind. */
#define WALL_RISE_CITY_WALLS 0  /* Wall of Stone */
#define WALL_RISE_FIRE       1
#define WALL_RISE_DARKNESS   2
/* How a battle unit moves (Get_Move_Kind, Get_Teleporting_Or_Merging). */
#define MOVE_KIND_WALKING     1
#define MOVE_KIND_FLYING      2
#define MOVE_KIND_UNUSED      3
#define MOVE_KIND_SAILING     4
#define MOVE_KIND_SWIMMING    5  /* by land or water */
#define MOVE_KIND_TELEPORTING 6
#define MOVE_KIND_MERGING     7
/* What a unit view shows: unit_view_mode. */
#define UNIT_VIEW_BUILD    0  /* a city's build choice */
#define UNIT_VIEW_OVERLAND 1  /* with Ok and Dismiss */
#define UNIT_VIEW_COMBAT   2  /* without buttons */
/* A road's direction from its square: the index of map_road_pictures and map_enchanted_road_pictures. */
#define MAP_ROAD_NORTH      0
#define MAP_ROAD_NORTH_EAST 1
#define MAP_ROAD_EAST       2
#define MAP_ROAD_SOUTH_EAST 3
#define MAP_ROAD_SOUTH      4
#define MAP_ROAD_SOUTH_WEST 5
#define MAP_ROAD_WEST       6
#define MAP_ROAD_NORTH_WEST 7

/* The icons a unit's or group's ways of moving are shown by: the index of move_icon_pictures. */
#define MOVE_ICON_SAILING       0
#define MOVE_ICON_SWIMMING      1  /* also a group mixing flying and swimming units */
#define MOVE_ICON_MOUNTAINEER   2
#define MOVE_ICON_FORESTER      3
#define MOVE_ICON_FLYING        4
#define MOVE_ICON_PATH_FINDING  5  /* also Non Corporeal and Wraith Form */
#define MOVE_ICON_PLANAR_TRAVEL 6  /* Planar Travel or Plane Shift */
#define MOVE_ICON_WIND_WALKING  7  /* MAIN.LBX 37, which nothing shows */
#define MOVE_ICON_WALKING       8  /* no other way of moving */
/* The ways of moving a group of units has: indexes of move_types, 1 where it has the way. */
#define MOVE_TYPE_CAVALRY       0  /* always cleared */
#define MOVE_TYPE_FORESTER      1
#define MOVE_TYPE_MOUNTAINEER   2
#define MOVE_TYPE_SWIMMING      3
#define MOVE_TYPE_SAILING       4
#define MOVE_TYPE_FLYING        5
#define MOVE_TYPE_PLANAR_TRAVEL 6
#define NUM_GROUP_MOVE_TYPES    6  /* that Get_Group_Move_Types sets, all but planar travel */
/* The layers of square_movement_costs. */
#define MOVE_COST_CAVALRY     0
#define MOVE_COST_WALKING     1
#define MOVE_COST_FORESTER    2
#define MOVE_COST_MOUNTAINEER 3
#define MOVE_COST_SWIMMING    4
#define MOVE_COST_SAILING     5
#define NUM_MOVE_COSTS          6

/* The effects the combat info window shows with a picture: the index of combat_effect_pictures. */
#define COMBAT_EFFECT_CRUSADE             0
#define COMBAT_EFFECT_HOLY_ARMS           1
#define COMBAT_EFFECT_HOLY_LIGHT          2  /* Heavenly Light */
#define COMBAT_EFFECT_CHARM_OF_LIFE       3
#define COMBAT_EFFECT_CHAOS_SURGE         4
#define COMBAT_EFFECT_DISPELS_NON_CHAOS   5
#define COMBAT_EFFECT_CHAOS_NODE_AURA     6
#define COMBAT_EFFECT_ETERNAL_NIGHT       7
#define COMBAT_EFFECT_CLOUD_OF_DARKNESS   8  /* Cloud of Shadow */
#define COMBAT_EFFECT_ZOMBIE_MASTERY      9
#define COMBAT_EFFECT_DISPELS_NON_NATURE  10
#define COMBAT_EFFECT_NATURE_NODE_AURA    11
#define COMBAT_EFFECT_DISPELS_NON_SORCERY 12
#define COMBAT_EFFECT_SORCERY_NODE_AURA   13
#define NUM_COMBAT_EFFECTS                14

/* What a computer wizard means to do on a landmass: Ai_Landmass_Plan status. */
#define LANDMASS_HELD       1  /* its own cities */
#define LANDMASS_CONTESTED  2  /* its own cities and others' */
#define LANDMASS_TO_SETTLE  3  /* no city of its own */
#define LANDMASS_AVOID      4
#define LANDMASS_STAGING    5  /* where its attack gathers */
#define LANDMASS_NO_TARGETS 6
/* What a computer wizard's group of units is doing: ai_group_types. */
#define GROUP_TYPE_IDLE         0  /* left alone */
#define GROUP_TYPE_IN_THE_FIELD 1
#define GROUP_TYPE_GARRISON     3  /* on a square that needs guarding */
#define GROUP_TYPE_FORTRESS     4  /* at its own fortress */
/* What a computer wizard favors: Wizard_Record ai_mode, set by AI_Set_Mode. */
#define AI_MODE_NONE           0
#define AI_MODE_RESEARCH       1  /* it knows few spells */
#define AI_MODE_SKILL          2  /* its casting skill is low */
#define AI_MODE_LOW_UPKEEP     3  /* its upkeep is below the human player's */
#define AI_MODE_WAR            4
#define AI_MODE_HOSTILE_SPELLS 5  /* it may use Spell Blast, Drain Power or Cruel Unminding */
/* A battle unit's action: what it is to do this turn. The computer's units take those from
   ACTION_MELEE to ACTION_WEB. */
#define ACTION_NONE             0
#define ACTION_DONE             4
#define ACTION_WAIT             5
#define ACTION_MELEE            100
#define ACTION_SHOOT            101  /* closing in once out of shots */
#define ACTION_STEP_AND_SHOOT   102  /* one step nearer the target first */
#define ACTION_ADVANCE_TO_FRONT 103  /* toward the target, no further than its side has come */
#define ACTION_DOOM_BOLT        104
#define ACTION_FIREBALL         105
#define ACTION_HEALING          106
#define ACTION_ITEM_SPELL       107  /* its hero's item's spell */
#define ACTION_CAST             108
#define ACTION_SUMMON_DEMONS    109
#define ACTION_WEB              110
#define ACTION_FLEE             150
#define ACTION_NO_CAST          333  /* in AI_Set_Battle_Unit_Target's order only: attack, but cast no spell */
/* Spell numbers: a spell's index in spell_data, its record in SPELLDAT.LBX. */
#define SPELL_NONE              0
#define SPELL_EARTH_TO_MUD      1
#define SPELL_RESIST_ELEMENTS   2
#define SPELL_WALL_OF_STONE     3
#define SPELL_GIANT_STRENGTH    4
#define SPELL_WEB               5
#define SPELL_WAR_BEARS         6
#define SPELL_STONE_SKIN        7
#define SPELL_WATER_WALKING     8
#define SPELL_SPRITES           9
#define SPELL_EARTH_LORE        10
#define SPELL_CRACKS_CALL       11
#define SPELL_NATURES_EYE       12
#define SPELL_ICE_BOLT          13
#define SPELL_GIANT_SPIDERS     14
#define SPELL_CHANGE_TERRAIN    15
#define SPELL_PATH_FINDING      16
#define SPELL_COCKATRICES       17
#define SPELL_TRANSMUTE         18
#define SPELL_NATURES_CURES     19
#define SPELL_BASILISK          20
#define SPELL_ELEMENTAL_ARMOR   21
#define SPELL_PETRIFY           22
#define SPELL_STONE_GIANT       23
#define SPELL_IRON_SKIN         24
#define SPELL_ICE_STORM         25
#define SPELL_EARTHQUAKE        26
#define SPELL_GORGONS           27
#define SPELL_MOVE_FORTRESS     28
#define SPELL_GAIAS_BLESSING    29
#define SPELL_EARTH_ELEMENTAL   30
#define SPELL_REGENERATION      31
#define SPELL_BEHEMOTH          32
#define SPELL_ENTANGLE          33
#define SPELL_NATURE_AWARENESS  34
#define SPELL_CALL_LIGHTNING    35
#define SPELL_COLOSSUS          36
#define SPELL_EARTH_GATE        37
#define SPELL_HERB_MASTERY      38
#define SPELL_GREAT_WYRM        39
#define SPELL_NATURES_WRATH     40
#define SPELL_RESIST_MAGIC      41
#define SPELL_DISPEL_MAGIC_TRUE 42
#define SPELL_FLOATING_ISLAND   43
#define SPELL_GUARDIAN_WIND     44
#define SPELL_PHANTOM_WARRIORS  45
#define SPELL_CONFUSION         46
#define SPELL_WORD_OF_RECALL    47
#define SPELL_COUNTER_MAGIC     48
#define SPELL_NAGAS             49
#define SPELL_PSIONIC_BLAST     50
#define SPELL_BLUR              51
#define SPELL_DISENCHANT_TRUE   52
#define SPELL_VERTIGO           53
#define SPELL_SPELL_LOCK        54
#define SPELL_ENCHANT_ROAD      55
#define SPELL_FLIGHT            56
#define SPELL_WIND_MASTERY      57
#define SPELL_SPELL_BLAST       58
#define SPELL_AURA_OF_MAJESTY   59
#define SPELL_PHANTOM_BEAST     60
#define SPELL_DISJUNCTION_TRUE  61
#define SPELL_INVISIBILITY      62
#define SPELL_WIND_WALKING      63
#define SPELL_BANISH            64
#define SPELL_STORM_GIANT       65
#define SPELL_AIR_ELEMENTAL     66
#define SPELL_MIND_STORM        67
#define SPELL_STASIS            68
#define SPELL_MAGIC_IMMUNITY    69
#define SPELL_HASTE             70
#define SPELL_DJINN             71
#define SPELL_SPELL_WARD        72
#define SPELL_CREATURE_BINDING  73
#define SPELL_MASS_INVISIBILITY 74
#define SPELL_GREAT_UNSUMMONING 75
#define SPELL_SPELL_BINDING     76
#define SPELL_FLYING_FORTRESS   77
#define SPELL_SKY_DRAKE         78
#define SPELL_SUPPRESS_MAGIC    79
#define SPELL_TIME_STOP         80
#define SPELL_WARP_WOOD         81
#define SPELL_DISRUPT           82
#define SPELL_FIRE_BOLT         83
#define SPELL_HELL_HOUNDS       84
#define SPELL_CORRUPTION        85
#define SPELL_ELDRITCH_WEAPON   86
#define SPELL_WALL_OF_FIRE      87
#define SPELL_SHATTER           88
#define SPELL_WARP_CREATURE     89
#define SPELL_FIRE_ELEMENTAL    90
#define SPELL_LIGHTNING_BOLT    91
#define SPELL_FIRE_GIANT        92
#define SPELL_CHAOS_CHANNELS    93
#define SPELL_FLAME_BLADE       94
#define SPELL_GARGOYLES         95
#define SPELL_FIREBALL          96
#define SPELL_DOOM_BAT          97
#define SPELL_RAISE_VOLCANO     98
#define SPELL_IMMOLATION        99
#define SPELL_CHIMERAS          100
#define SPELL_WARP_LIGHTNING    101
#define SPELL_METAL_FIRES       102
#define SPELL_CHAOS_SPAWN       103
#define SPELL_DOOM_BOLT         104
#define SPELL_MAGIC_VORTEX      105
#define SPELL_EFREET            106
#define SPELL_FIRE_STORM        107
#define SPELL_WARP_REALITY      108
#define SPELL_FLAME_STRIKE      109
#define SPELL_CHAOS_RIFT        110
#define SPELL_HYDRA             111
#define SPELL_DISINTEGRATE      112
#define SPELL_METEOR_STORM      113
#define SPELL_GREAT_WASTING     114
#define SPELL_CALL_CHAOS        115
#define SPELL_CHAOS_SURGE       116
#define SPELL_DOOM_MASTERY      117
#define SPELL_GREAT_DRAKE       118
#define SPELL_CALL_THE_VOID     119
#define SPELL_ARMAGEDDON        120
#define SPELL_BLESS             121
#define SPELL_STAR_FIRES        122
#define SPELL_ENDURANCE         123
#define SPELL_HOLY_WEAPON       124
#define SPELL_HEALING           125
#define SPELL_HOLY_ARMOR        126
#define SPELL_JUST_CAUSE        127
#define SPELL_TRUE_LIGHT        128
#define SPELL_GUARDIAN_SPIRIT   129
#define SPELL_HEROISM           130
#define SPELL_TRUE_SIGHT        131
#define SPELL_PLANE_SHIFT       132
#define SPELL_RESURRECTION      133
#define SPELL_DISPEL_EVIL       134
#define SPELL_PLANAR_SEAL       135
#define SPELL_UNICORNS          136
#define SPELL_RAISE_DEAD        137
#define SPELL_PLANAR_TRAVEL     138
#define SPELL_HEAVENLY_LIGHT    139
#define SPELL_PRAYER            140
#define SPELL_LIONHEART         141
#define SPELL_INCARNATION       142
#define SPELL_INVULNERABILITY   143
#define SPELL_RIGHTEOUSNESS     144
#define SPELL_PROSPERITY        145
#define SPELL_ALTAR_OF_BATTLE   146
#define SPELL_ANGEL             147
#define SPELL_STREAM_OF_LIFE    148
#define SPELL_MASS_HEALING      149
#define SPELL_HOLY_WORD         150
#define SPELL_HIGH_PRAYER       151
#define SPELL_INSPIRATIONS      152
#define SPELL_ASTRAL_GATE       153
#define SPELL_HOLY_ARMS         154
#define SPELL_CONSECRATION      155
#define SPELL_LIFE_FORCE        156
#define SPELL_TRANQUILITY       157
#define SPELL_CRUSADE           158
#define SPELL_ARCH_ANGEL        159
#define SPELL_CHARM_OF_LIFE     160
#define SPELL_SKELETONS         161
#define SPELL_WEAKNESS          162
#define SPELL_DARK_RITUALS      163
#define SPELL_CLOAK_OF_FEAR     164
#define SPELL_BLACK_SLEEP       165
#define SPELL_GHOULS            166
#define SPELL_LIFE_DRAIN        167
#define SPELL_TERROR            168
#define SPELL_DARKNESS          169
#define SPELL_MANA_LEAK         170
#define SPELL_DRAIN_POWER       171
#define SPELL_POSSESSION        172
#define SPELL_LYCANTHROPY       173
#define SPELL_BLACK_PRAYER      174
#define SPELL_BLACK_CHANNELS    175
#define SPELL_NIGHT_STALKER     176
#define SPELL_SUBVERSION        177
#define SPELL_WALL_OF_DARKNESS  178
#define SPELL_BERSERK           179
#define SPELL_SHADOW_DEMONS     180
#define SPELL_WRAITH_FORM       181
#define SPELL_WRACK             182
#define SPELL_EVIL_PRESENCE     183
#define SPELL_WRAITHS           184
#define SPELL_CLOUD_OF_SHADOW   185
#define SPELL_WARP_NODE         186
#define SPELL_BLACK_WIND        187
#define SPELL_ZOMBIE_MASTERY    188
#define SPELL_FAMINE            189
#define SPELL_CURSED_LANDS      190
#define SPELL_CRUEL_UNMINDING   191
#define SPELL_WORD_OF_DEATH     192
#define SPELL_DEATH_KNIGHTS     193
#define SPELL_DEATH_SPELL       194
#define SPELL_ANIMATE_DEAD      195
#define SPELL_PESTILENCE        196
#define SPELL_ETERNAL_NIGHT     197
#define SPELL_EVIL_OMENS        198
#define SPELL_DEATH_WISH        199
#define SPELL_DEMON_LORD        200
#define SPELL_MAGIC_SPIRIT      201
#define SPELL_DISPEL_MAGIC      202
#define SPELL_SUMMONING_CIRCLE  203
#define SPELL_DISENCHANT_AREA   204
#define SPELL_RECALL_HERO       205
#define SPELL_DETECT_MAGIC      206
#define SPELL_ENCHANT_ITEM      207
#define SPELL_SUMMON_HERO       208
#define SPELL_AWARENESS         209
#define SPELL_DISJUNCTION       210
#define SPELL_CREATE_ARTIFACT   211
#define SPELL_SUMMON_CHAMPION   212
#define SPELL_SPELL_OF_MASTERY  213
#define SPELL_SPELL_OF_RETURN   214
#define NUM_SPELLS              215  /* with SPELL_NONE */
struct Spell_Data {
    char name[19];
    char ai_group;                         /* a SPELL_GROUP_ constant */
    char unused_14;
    char type;                             /* SPELL_TYPE_ constants */
    char section;                          /* a SECTION_ constant */
    char realm;                            /* REALM_ constants */
    char eligibility;                      /* where it may be cast: ELIGIBILITY_ */
    int cost;                              /* mana */
    unsigned research_cost;
    char sound;                            /* SOUNDFX.LBX entry; -n: NEWSOUND.LBX entry n */
    union {
        long l;
        int w;
        unsigned char b;
        struct {
            unsigned char strength;        /* a damage spell's attack strength */
            unsigned char immunity_flags;  /* the battle-unit immunities that resist its damage */
            int attack_flags;              /* bits as for a battle unit's attacks */
        } s;
    } effect;
};
struct Item_Record {
    char name[30];
    int picture;           /* image index; also picks a Misc item's kind */
    signed char slot;      /* an ITEM_SLOT_ constant */
    signed char type;      /* ITEM_ constants */
    int cost;              /* <= 0: record unused */
    signed char attack;
    signed char to_hit;
    signed char defense;
    signed char movement;  /* in half moves */
    signed char resistance;
    signed char spell_skill;
    signed char spell_save;
    unsigned char spell;   /* spell_data index, 0 none */
    signed char charges;
    long powers;
};
/* Bits of an item's powers (item_powers). */
#define POWER_VAMPIRIC 0x00000001L
#define POWER_GUARDIAN_WIND 0x00000002L
#define POWER_LIGHTNING 0x00000004L  /* armor piercing */
#define POWER_CLOAK_OF_FEAR 0x00000008L
#define POWER_DESTRUCTION 0x00000010L
#define POWER_WRAITH_FORM 0x00000020L
#define POWER_REGENERATION 0x00000040L
#define POWER_PATH_FINDING 0x00000080L
#define POWER_WATER_WALKING 0x00000100L  /* the wearer has Water Walking */
#define POWER_RESIST_ELEMENTS 0x00000200L
#define POWER_ELEMENTAL_ARMOR 0x00000400L
#define POWER_CHAOS 0x00000800L  /* ignores armor; the popup calls it Doom */
#define POWER_STONING 0x00001000L
#define POWER_ENDURANCE 0x00002000L  /* the wearer has Endurance */
#define POWER_HASTE 0x00004000L
#define POWER_INVISIBILITY 0x00008000L
#define POWER_DEATH 0x00010000L
#define POWER_FLIGHT 0x00020000L  /* the wearer has Flight */
#define POWER_RESIST_MAGIC 0x00040000L
#define POWER_MAGIC_IMMUNITY 0x00080000L
#define POWER_FLAMING 0x00100000L
#define POWER_HOLY_AVENGER 0x00200000L
#define POWER_TRUE_SIGHT 0x00400000L
#define POWER_PHANTASMAL 0x00800000L
#define POWER_POWER_DRAIN 0x01000000L
#define POWER_BLESS 0x02000000L
#define POWER_LIONHEART 0x04000000L
#define POWER_GIANT_STRENGTH 0x08000000L
#define POWER_PLANAR_TRAVEL 0x10000000L
#define POWER_MERGING 0x20000000L
#define POWER_RIGHTEOUSNESS 0x40000000L
#define POWER_INVULNERABILITY 0x80000000L
struct Battle_Unit {
    signed char melee;
    signed char range;
    signed char ranged_attack_type;  /* RANGED_ constants */
    signed char ammo;
    signed char to_hit;
    signed char defense;
    signed char resistance;
    signed char moves;
    int cost;
    signed char upkeep;
    signed char race;
    unsigned char portrait;
    signed char figures;
    int figure_pictures_idx;
    signed char hit_points;
    signed char scouting;
    signed char transport_capacity;
    signed char max_figures;
    signed char construction;
    signed char ability_strength;
    signed char movement_flags;
    unsigned immunities;
    signed char spell_abilities;
    int abilities;
    int attack_flags;
    char unused_20[2];
    int combat_spells;
    signed char melee_to_hit;
    signed char ranged_to_hit;
    signed char to_block;
    signed char weapon_quality;
    int melee_attack_flags;
    int ranged_attack_flags;
    unsigned long item_enchantments;
    int unit_idx;
    signed char extra_hit_points;
    signed char web_hit_points;
    signed char status;
    signed char owner;
    unsigned char damage[NUM_DAMAGE_KINDS];
    signed char front_figure_damage;
    unsigned long combat_enchantments;
    signed char times_attacked;
    unsigned char caster;
    unsigned char mana;
    signed char charges;
    signed char poison_strength;
    signed char target_idx;
    int x;
    int y;
    int facing_x;
    int facing_y;
    int move_step;
    int figures_hit;
    int enchantment_outline;
    int moving;
    int action;            /* ACTION_ constants */
    unsigned char confusion;
    int hit_severity;
    int unused_5A;
    int always_animated;
    int melee_animation;
    int picture_effect;    /* PICTURE_EFFECT_ constants */
    int animated_moving;
    signed char melee_bonus;
    signed char range_bonus;
    signed char defense_bonus;
    signed char resistance_bonus;
    signed char hit_points_bonus;
    signed char melee_penalty;
    signed char range_penalty;
    signed char defense_penalty;
    signed char resistance_penalty;
};
/* Battle_Unit movement_flags bits */
#define ABILITY_CAVALRY             0x01  /* mounted, and every hero but the Huntress; nothing but its icon,
                                             the walking one, asks for it */
#define ABILITY_SAILING             0x02  /* a ship */
#define ABILITY_SWIMMING            0x04  /* crosses water and land */
#define ABILITY_FLYING              0x08
#define ABILITY_TELEPORTING         0x10
#define ABILITY_FORESTER            0x20
#define ABILITY_MOUNTAINEER         0x40
#define ABILITY_MERGING             0x80
/* Battle_Unit immunities bits */
#define ABILITY_FIRE_IMMUNITY       0x0001
#define ABILITY_STONING_IMMUNITY    0x0002
#define ABILITY_MISSILES_IMMUNITY   0x0004
#define ABILITY_ILLUSIONS_IMMUNITY  0x0008
#define ABILITY_COLD_IMMUNITY       0x0010
#define ABILITY_MAGIC_IMMUNITY      0x0020
#define ABILITY_DEATH_IMMUNITY      0x0040
#define ABILITY_POISON_IMMUNITY     0x0080
#define ABILITY_WEAPON_IMMUNITY     0x0100  /* normal weapons' attacks face a defense of at least 10 */
#define ABILITY_FLYING_ANIMATION    0x0200  /* its figures show their animation as they move, and all the
                                               time while it flies */
#define ABILITY_LUCKY               0x0400  /* +1 To Hit, To Block and resistance */
#define ABILITY_CASTER_20           0x2000  /* Caster: 20 mana for spells in combat */
#define ABILITY_CASTER_40           0x4000  /* Caster: 40 mana for spells in combat */
#define ABILITY_SUMMON_DEMONS       0x1800  /* Summon Demons: its uses left, ABILITY_SUMMON_DEMONS_USE each */
#define ABILITY_SUMMON_DEMONS_USE   0x0800
#define ABILITY_RACE_IN_NAME        0x8000  /* named with its race first, as Barbarian Spearmen */
/* Battle_Unit spell_abilities bits; the rest as a unit type's */
#define ABILITY_HEALING_SPELL       0x01
#define ABILITY_WEB_SPELL           0x10
#define ABILITY_RESISTANCE_TO_ALL   0x40  /* its side's units get ability_strength more resistance */
#define ABILITY_HOLY_BONUS          0x80  /* its side's units get ability_strength more melee, defense and resistance */
/* Battle_Unit abilities bits */
#define ABILITY_LARGE_SHIELD        0x0002  /* +2 defense against all but melee */
#define ABILITY_WALL_CRUSHER        0x0008  /* attacks and breaks the City Walls */
#define ABILITY_INVISIBILITY        0x0040
#define ABILITY_LONG_RANGE          0x0100  /* its shots lose at most 1 To Hit with distance */
#define ABILITY_LAND_CORRUPTION     0x0200
#define ABILITY_NON_CORPOREAL       0x0800
#define ABILITY_NEGATE_FIRST_STRIKE 0x8000
/* Battle_Unit attack_flags bits, and those of a damage spell's record (Spell_Data effect) */
#define ABILITY_ARMOR_PIERCING      0x0001  /* the target's defense is halved */
#define ABILITY_FIRST_STRIKE        0x0002  /* strikes before the defender's counter attack */
#define ABILITY_POISON              0x0004
#define ABILITY_LIFE_STEAL          0x0008
#define ABILITY_AUTOMATIC_DAMAGE    0x0010  /* every point of strength hits, and none is blocked */
#define ABILITY_DESTRUCTION         0x0020
#define ABILITY_ILLUSION            0x0040  /* attacks the target cannot block */
#define ABILITY_STONING_TOUCH       0x0080
#define ABILITY_DEATH_TOUCH         0x0200
#define ABILITY_POWER_DRAIN         0x0400
#define ABILITY_DISPEL_EVIL         0x0800  /* each figure of a Chaos or Death creature it hits resists or
                                               is destroyed */
#define ATTACK_EACH_FIGURE          0x1000  /* a spell: one hit on each figure, as Fireball */
#define ATTACK_NO_CARRY_OVER        0x2000  /* a hit kills one figure at most */
#define ABILITY_ELDRITCH_WEAPON     0x4000  /* the target's To Block is one less */
#define ATTACK_WEAKENING_HITS       0x8000  /* a spell: one hit per point of strength, each a point weaker,
                                               as Warp Lightning */
/* Battle_Unit combat_spells bits */
#define COMBAT_SPELL_VERTIGO           0x0001
#define COMBAT_SPELL_CONFUSION         0x0002
#define COMBAT_SPELL_WHIRLWIND         0x0004  /* no spell sets it */
#define COMBAT_SPELL_MIND_STORM        0x0008
#define COMBAT_SPELL_SHATTER           0x0010
#define COMBAT_SPELL_WEAKNESS          0x0020
#define COMBAT_SPELL_WARP_MELEE        0x0080  /* Warp Creature: melee halved */
#define COMBAT_SPELL_WARP_DEFENSE      0x0100  /* Warp Creature: defense halved */
#define COMBAT_SPELL_WARP_RESISTANCE   0x0200  /* Warp Creature: resistance 0 */
#define COMBAT_SPELL_MIND_TWIST        0x0400  /* -1 To Hit and resistance; no spell sets it */
#define COMBAT_SPELL_BLACK_SLEEP       0x0040
#define COMBAT_SPELL_HASTE             0x0800
#define COMBAT_SPELL_WEB               0x1000
#define COMBAT_SPELL_CREATURE_BINDING  0x2000
#define COMBAT_SPELL_POSSESSION        0x4000
/* Combat map tiles: the first of each kind; below COMBAT_TILE_OCEAN they are still ground. */
#define COMBAT_TILE_OCEAN 48
#define COMBAT_TILE_CLOUD 52  /* under a Flying Fortress */
#define COMBAT_TILE_RIVER 56
struct Combat_Map {
    int tiles[COMBAT_MAP_HEIGHT][COMBAT_MAP_WIDTH];                    /* [y][x] tile picture: COMBAT_TILE_ constants */
    unsigned char terrain[COMBAT_MAP_HEIGHT][COMBAT_MAP_WIDTH];        /* [y][x] COMBAT_SQUARE_ constants */
    /* [y][x] COMBAT_ROAD_ bits: a road's pieces, or Floating Island */
    unsigned char roads[COMBAT_MAP_HEIGHT][COMBAT_MAP_WIDTH];
    unsigned char walking_costs[COMBAT_MAP_HEIGHT][COMBAT_MAP_WIDTH];  /* [y][x] walking cost, 0xFF impassable */
    unsigned char flying_costs[COMBAT_MAP_HEIGHT][COMBAT_MAP_WIDTH];   /* [y][x] flying cost, 0xFF off the map */
    /* [y][x] the walking costs again, for a move kind (3) no unit has */
    unsigned char unused_walking_costs[COMBAT_MAP_HEIGHT][COMBAT_MAP_WIDTH];
    unsigned char sailing_costs[COMBAT_MAP_HEIGHT][COMBAT_MAP_WIDTH];  /* [y][x] sailing cost, 0xFF impassable */
    int num_decorations;
    int decoration_x[100];                /* screen x */
    int decoration_y[100];                /* screen y */
    int decoration_kinds[100];            /* 0-4: CMBGRASS-like file entries 48-52 */
    int num_features;
    int feature_x[100];                   /* screen x */
    int feature_y[100];                   /* screen y */
    int feature_pictures[100];            /* CMBGRASS-like file entries 53-57 */
    unsigned char mud[COMBAT_MAP_HEIGHT][COMBAT_MAP_WIDTH];            /* [y][x] 1 where Earth to Mud was cast */
    int structure;                     /* a STRUCTURE_ constant */
    int num_houses;
    int house_x[16];                      /* square x */
    int house_y[16];                      /* square y */
    int house_pictures[16];
    int city_walls;                       /* 1 if City Walls or Wall of Stone stand */
    int wall_sections[CITY_SQUARES][CITY_SQUARES];  /* [y - CITY_MIN_Y][x - CITY_MIN_X] WALL_SECTION_ constants */
    int wall_of_fire;
    int wall_of_darkness;
    int plane;
    signed char city_enchantments[NUM_CITY_SPELLS];    /* the city's, owner + 1 or 0 */
    char unused_1598[96];
};
/* Combat_Map.roads bits. A road square's pieces join it to the neighboring road squares, north
   being y - 1 and west x - 1; a Floating Island's squares have COMBAT_ROAD_FLOATING_ISLAND. */
#define COMBAT_ROAD_FIRST_STYLE     0x01  /* a road drawn with the first 7 of its 14 road_pictures, else the other 7 */
#define COMBAT_ROAD_ISLAND_PICTURE  0x01  /* with COMBAT_ROAD_FLOATING_ISLAND: the square its picture is drawn from */
#define COMBAT_ROAD_WEST_EAST       0x02
#define COMBAT_ROAD_NORTH_SOUTH     0x04
#define COMBAT_ROAD_NORTH_WEST      0x08
#define COMBAT_ROAD_NORTH_EAST      0x10
#define COMBAT_ROAD_SOUTH_EAST      0x20
#define COMBAT_ROAD_SOUTH_WEST      0x40
#define COMBAT_ROAD_FLOATING_ISLAND 0x80
/* ai_wall_flags bits: the walls of the combat map (Combat_Map city_walls, wall_of_fire,
   wall_of_darkness) the computer fights by this turn */
#define AI_WALLS_CITY_WALLS         0x01
#define AI_WALLS_WALL_OF_FIRE       0x02
#define AI_WALLS_WALL_OF_DARKNESS   0x04
struct Destroyed_Building {
    char city;
    int building;
};
struct Disbanded_Unit {
    int unit_type;
    char reason;  /* DISBANDED_ constants */
};
struct Killed_Unit {
    int unit_type;
    char city;            /* city_list index, -1 none */
    unsigned char spell;  /* spell_data index */
};
struct Race_Type {
    char *name;
    int num_forbidden_buildings;
    int forbidden_buildings[7];  /* building_data indices */
    int outpost_growth;          /* percent added to an outpost's chance to grow */
    int population_growth;       /* added to a city's growth points, -2 .. +2 */
    int house_type;              /* a HOUSES_ constant */
};
struct City_Data {
    char name[14];                           /* a "CITYNAME" name, which Pick_City_Name gives it */
    char race;
    char x, y, plane, owner;                 /* the last is a wizard index or PLAYER_NEUTRAL */
    char size;                               /* CITY_OUTPOST .. CITY_CAPITAL */
    signed char population;                  /* in thousands; 0 for an outpost */
    signed char farmers;
    char sold_building;                      /* 1 once a building is sold this turn */
    int population_tens;                     /* tens of people beyond the thousands; 100 adds a thousand */
    char known_to_wizards;                   /* one bit per wizard that knows of the city */
    int producing;                           /* BUILDING_ constant, PRODUCING_UNIT + unit type, or
                                                PRODUCING_COMPUTER_CHOOSES */
    char num_buildings;
    signed char buildings[NUM_BUILDINGS];               /* per building: NOT_BUILT, REPLACED, BUILT or SOLD */
    signed char city_spells[NUM_CITY_SPELLS];           /* per city spell: 0 none, else its caster's wizard index + 1 */
    unsigned char production;                /* per turn */
    int production_accumulated;              /* toward the building or unit under way */
    unsigned char gold;                      /* per turn */
    unsigned char maintenance;               /* per turn, the upkeep of what is built */
    unsigned char power;                     /* per turn */
    unsigned char research;                  /* per turn */
    unsigned char food;                      /* per turn */
    char road_connections[ROAD_CONNECTION_BYTES];               /* one bit per city joined to this one by road */
};
struct Path_Map {
    char move_cost[MAP_HEIGHT][MAP_WIDTH];  /* cost of entering each square; -1: cannot be entered */
    char total_cost[MAP_HEIGHT][MAP_WIDTH]; /* cost of the cheapest path to each square found so far */
    int prev_square[MAP_WIDTH * MAP_HEIGHT];   /* y * 60 + x of the square before each on its cheapest path;
                                                  its own when none */
    int path_squares[256];    /* the squares of the path being followed back, from its end */
};
struct Lair_Site {
    char x;
    char y;
    char plane;                  /* PLANE_ constants */
    char active;                 /* 1 standing, 0 cleared */
    signed char type;                   /* LAIR_ constants */
    unsigned char guard1_unit_type;
    unsigned char guard1_count;  /* low 4 bits left, high 4 bits at the start */
    unsigned char guard2_unit_type;
    unsigned char guard2_count;  /* low 4 bits left, high 4 bits at the start */
    int gold;
    int mana;
    char spell_or_special;                          /* see LAIR_VERY_RARE_SPELL */
    char flags;                          /* LAIR_BIT_ constants */
    char num_items;
    int item_value_1;            /* the item values are indexed from here */
    int item_value_2;
    int item_value_3;
};
/* Bits of a lair's flags. */
#define LAIR_PRISONER 0x01  /* a hero held prisoner, who asks to join */
/* The same flags by bit number, for Far_Set_Bit and Far_Test_Bit. */
#define LAIR_BIT_PRISONER       0
#define LAIR_BIT_GUARD1_SCOUTED 1  /* the player came to the lair */
#define LAIR_BIT_GUARD2_SCOUTED 2  /* the player fought there */
struct Tower_Site {
    signed char x, y;
    signed char owner;  /* wizard who cleared it, or PLAYER_NONE */
    char unused_3;
};
struct Fortress_Site {
    char x;
    char y;
    char plane;   /* PLANE_ constants */
    char active;  /* 1 standing, 0 fallen or none */
};
struct Magic_Node {
    signed char x;
    signed char y;
    signed char plane;
    signed char owner;                /* PLAYER_NONE for none */
    signed char power;                /* number of aura squares: 5-10 Arcanus, 10-20 Myrror */
    signed char aura_x[MAX_NODE_AURA];           /* map column of each aura square, the first the node's own */
    signed char aura_y[MAX_NODE_AURA];           /* map row of each aura square */
    signed char type;                 /* NODE_ constants */
    signed char flags;
    char unused_2F;
};
/* Bits of a Magic_Node's flags */
#define NODE_WARPED 0x01  /* under Warp Node */
#define NODE_GUARDIAN_SPIRIT 0x02  /* melded by a Guardian Spirit, not a Magic Spirit */
/* A unit on the overland map (Add_Unit adds one). */
struct Overland_Unit {
    char x, y, plane, owner;
    char movement;         /* in halves of a move */
    unsigned char unit_type;
    signed char hero_idx;  /* index into its wizard's six heroes, -1 for none */
    char finished;         /* 1 when the unit's turn is over */
    char moves;            /* in halves of a move, left this turn */
    char dest_x, dest_y;   /* ORDER_PURIFY and ORDER_AI_WAIT of the AI reuse the first as a turn count */
    char order;          /* ORDER_ constants */
    char level;
    int experience;
    unsigned char move_blocked;             /* 1 when it could not leave its square on a go to or move order; cleared
                                      each computer turn */
    char damage;           /* hit points lost, over all its figures */
    char draw_priority;    /* unit shown on its square: melee + range, +50 transports, -1 hidden */
    int in_tower;          /* 1 when it stands at a tower, on both planes */
    char scouting;
    signed char mutations;   /* bits 0-1 weapon quality, 4/8/0x10 Chaos Channels, 0x20 undead,
                           0x40/0x80 stasis */
    long enchantments;     /* ENCHANTMENT_ bits */
    char road_turns_left;  /* turns left building a road; 99, which nothing sets, also ends it */
    char road_from_x;
    char road_from_y;
};
/* Bits of an Overland_Unit's mutations */
#define MUTATION_WEAPON 0x03             /* a WEAPON_ constant */
#define MUTATION_DEMON_SKIN 0x04         /* Chaos Channels: +3 defense */
#define MUTATION_DEMON_WINGS 0x08        /* Chaos Channels: flying */
#define MUTATION_FIRE_BREATH 0x10        /* Chaos Channels: Fire Breath 2 */
#define MUTATION_UNDEAD 0x20
#define MUTATION_STASIS_FIRST_TURN 0x40  /* Stasis, in the turn it was cast */
#define MUTATION_STASIS 0x80             /* Stasis, later turns: the unit rolls each turn to go free */
/* Unit enchantments: bits of Overland_Unit enchantments, and of a battle unit's combat_enchantments
   and item_enchantments */
#define ENCHANTMENT_IMMOLATION       0x00000001L
#define ENCHANTMENT_GUARDIAN_WIND    0x00000002L
#define ENCHANTMENT_BERSERK          0x00000004L
#define ENCHANTMENT_CLOAK_OF_FEAR    0x00000008L
#define ENCHANTMENT_BLACK_CHANNELS   0x00000010L
#define ENCHANTMENT_WRAITH_FORM      0x00000020L
#define ENCHANTMENT_REGENERATION     0x00000040L
#define ENCHANTMENT_PATH_FINDING     0x00000080L
#define ENCHANTMENT_WATER_WALKING    0x00000100L
#define ENCHANTMENT_RESIST_ELEMENTS  0x00000200L
#define ENCHANTMENT_ELEMENTAL_ARMOR  0x00000400L
#define ENCHANTMENT_STONE_SKIN       0x00000800L
#define ENCHANTMENT_IRON_SKIN        0x00001000L
#define ENCHANTMENT_ENDURANCE        0x00002000L
#define ENCHANTMENT_SPELL_LOCK       0x00004000L
#define ENCHANTMENT_INVISIBILITY     0x00008000L
#define ENCHANTMENT_WIND_WALKING     0x00010000L
#define ENCHANTMENT_FLIGHT           0x00020000L
#define ENCHANTMENT_RESIST_MAGIC     0x00040000L
#define ENCHANTMENT_MAGIC_IMMUNITY   0x00080000L
#define ENCHANTMENT_FLAME_BLADE      0x00100000L
#define ENCHANTMENT_ELDRITCH_WEAPON  0x00200000L
#define ENCHANTMENT_TRUE_SIGHT       0x00400000L
#define ENCHANTMENT_HOLY_WEAPON      0x00800000L
#define ENCHANTMENT_HEROISM          0x01000000L
#define ENCHANTMENT_BLESS            0x02000000L
#define ENCHANTMENT_LIONHEART        0x04000000L
#define ENCHANTMENT_GIANT_STRENGTH   0x08000000L
#define ENCHANTMENT_PLANAR_TRAVEL    0x10000000L
#define ENCHANTMENT_HOLY_ARMOR       0x20000000L
#define ENCHANTMENT_RIGHTEOUSNESS    0x40000000L
#define ENCHANTMENT_INVULNERABILITY  0x80000000L
/* Bit numbers of two of them. */
#define ENCHANTMENT_BIT_FLIGHT  17
#define ENCHANTMENT_BIT_HEROISM 24
struct Player_Hero {
    char name[14];
    int experience;
};
struct Hero_Stats {
    int level;              /* >= 0 for hire at that value, -(value + 1) dead, -20 hired or gone */
    long abilities;
    signed char caster;     /* Caster rank, 0 none */
    signed char spells[NUM_HERO_SPELLS];  /* spell_data indices, 0 none */
};
/* Bits of a hero's abilities (Hero_Stats, Hero_Template); a SUPER_ bit is the ability's stronger
   form, which the unit view marks with "}". */
#define HERO_LEADERSHIP         0x00000001L
#define HERO_SUPER_LEADERSHIP   0x00000002L
#define HERO_LEGENDARY          0x00000008L
#define HERO_SUPER_LEGENDARY    0x00000010L
#define HERO_BLADEMASTER        0x00000040L
#define HERO_SUPER_BLADEMASTER  0x00000080L
#define HERO_ARMSMASTER         0x00000200L
#define HERO_SUPER_ARMSMASTER   0x00000400L
#define HERO_CONSTITUTION       0x00001000L
#define HERO_SUPER_CONSTITUTION 0x00002000L
#define HERO_MIGHT              0x00008000L
#define HERO_SUPER_MIGHT        0x00010000L
#define HERO_ARCANE_POWER       0x00040000L
#define HERO_SUPER_ARCANE_POWER 0x00080000L
#define HERO_SAGE               0x00200000L
#define HERO_SUPER_SAGE         0x00400000L
#define HERO_PRAYERMASTER       0x01000000L
#define HERO_SUPER_PRAYERMASTER 0x02000000L
#define HERO_SUPER_AGILITY      0x04000000L
#define HERO_LUCKY              0x08000000L
#define HERO_CHARMED            0x10000000L
#define HERO_NOBLE 0x20000000L  /* Noble: 10 gold a turn, and no gold upkeep */
#define HERO_FEMALE 0x40000000L /* a heroine: summoned with MONSTER.LBX's female picture */
#define HERO_AGILITY            0x80000000L
struct Wizard_Hero {
    int unit_idx;       /* unit_list index, -1 for an empty place */
    char name[14];
    int items[NUM_HERO_ITEMS];  /* item_list indices, -1 for an empty slot */
    int item_slots[3];  /* ITEM_SLOT_ constants */
};
struct Wizard_Record {
    signed char portrait;
    char name[20];
    char capital_race;
    signed char banner;
    int personality;                  /* PERSONALITY_ constants */
    int objective;                    /* OBJECTIVE_ constants */
    char unused_1C[6];
    int spell_of_mastery_research;    /* research points; lowered by half of each spell learned */
    int fame;
    int power;
    int volcanoes;
    char research_percent;            /* percent of the magic income; the three shares add to 100 */
    signed char mana_percent;
    signed char skill_percent;
    int summoning_circle_x;
    int summoning_circle_y;
    int summoning_circle_plane;
    int research_spells[NUM_RESEARCH_CHOICES];           /* spell numbers, 0 for an empty choice */
    char unused_44[4];
    int average_unit_cost;
    char unused_4A[2];
    int combat_skill_left;
    int casting_cost_left;
    int casting_cost;
    int casting_spell;                /* spell number; 0xD6 Spell of Return while banished */
    int skill_left;
    int skill;
    int tax_rate;                     /* 0..6: 0 to 3 GP per population in steps of .5 */
    int spell_books[NUM_BOOK_REALMS]; /* by realm: Nature, Sorcery, Chaos, Life, Death */
    signed char alchemy;
    char warlord;
    signed char chaos_mastery;
    signed char nature_mastery;
    signed char sorcery_mastery;
    char infernal_power;
    char divine_power;
    signed char sage_master;
    signed char channeler;
    signed char myrran;
    signed char archmage;
    signed char mana_focusing;
    signed char node_mastery;
    signed char famous;
    signed char runemaster;
    signed char conjurer;
    signed char charismatic;
    signed char artificer;
    struct Wizard_Hero heroes[MAX_HIRED_HEROES];
    char unused_11E[2];
    int vault_items[NUM_VAULT_ITEMS]; /* item numbers, -1 for an empty slot */
    char contacted[NUM_PLAYERS];                /* per wizard: 1 once met */
    int treaty_interest[NUM_PLAYERS];           /* per wizard, MIN_INTEREST to MAX_TREATY_INTEREST */
    int peace_interest[NUM_PLAYERS];            /* per wizard, MIN_INTEREST to MAX_PEACE_INTEREST */
    int exchange_interest[NUM_PLAYERS];         /* per wizard */
    signed char relations[NUM_PLAYERS];         /* per wizard, Hate, -MAX_RELATIONS, to Harmony, MAX_RELATIONS */
    signed char treaty[NUM_PLAYERS];            /* per wizard: TREATY_ constants */
    int diplomacy_reaction[NUM_PLAYERS];        /* per wizard: the change of mood behind the pending message */
    char diplomacy_message[NUM_PLAYERS];        /* per wizard: the message the wizard opens with, a MESSAGE_ constant */
    int diplomacy_subject[NUM_PLAYERS];         /* per wizard: wizard, spell or unit type the message names */
    char diplomacy_city[NUM_PLAYERS];           /* per wizard: city the message names */
    signed char base_relations[NUM_PLAYERS];    /* per wizard: the mood (-100..100) drifts toward it */
    signed char greeting_state[NUM_PLAYERS];    /* per wizard: GREETING_ constants */
    signed char broken_treaty[NUM_PLAYERS];     /* per wizard: the TREATY_WIZARD_PACT or TREATY_ALLIANCE last broken */
    int proposed_enemy[NUM_PLAYERS];                     /* per wizard: the wizard named by DIPLOMSG_PROPOSED_ENEMY;
                                                  the game only clears it */
    signed char hidden_relations[NUM_PLAYERS];  /* per wizard: added to the mood in every diplomacy roll */
    signed char break_alliance_target[NUM_PLAYERS];
    signed char reply_message[NUM_PLAYERS];
    int tribute_spell[NUM_PLAYERS];
    char incentive_spell[NUM_PLAYERS];
    int exchange_spell_wanted[NUM_PLAYERS];
    int exchange_spells[NUM_PLAYERS][6];
    char num_exchange_spells[NUM_PLAYERS];
    int incentive_gold[NUM_PLAYERS];
    signed char war_request_target[NUM_PLAYERS];
    char unused_230[12];
    int proposed_gold[NUM_PLAYERS];                     /* per wizard: the gold DIPLOMSG_GOLD and DIPLOMSG_GOLD_OFFER
                                                 name; the game never sets it */
    char pending_proposal[NUM_PLAYERS];                    /* per wizard: nonzero queues MESSAGE_OFFERS_GOLD_FOR_WAR
                                                    (Choose_Diplomacy_Messages); cleared with proposed_enemy
                                                    at turn's end; the game never sets it */
    signed char threats[NUM_PLAYERS];
    char border_warnings[NUM_PLAYERS];          /* per wizard: 0, 1 warned, 2 warned twice; then the pact or
                                                   alliance breaks */
    unsigned research_left;           /* research points left on the spell being researched */
    int mana;
    long skill_points;
    int researching_spell;            /* spell number; negative once learned until a new one is chosen */
    char spell_status[NUM_REALMS][SPELLS_PER_REALM];         /* by realm and spell: SPELL_STATUS_ constants */
    char banished_wizards[2];                   /* a bit (Near_Set_Bit) for each wizard the human banished
                                                   or defeated */
    int gold;
    char unused_358[2];
    int astrologer_magic_power;
    int astrologer_spell_research;
    int astrologer_army_strength;
    int population_rating;            /* population of the wizard's cities / 10 */
    unsigned char historian[HISTORIAN_TURNS];              /* one score per turn, 0..160, drawn as the
                                                              Historian graph */
    signed char enchantments[NUM_GLOBAL_ENCHANTMENTS];
    int ai_mode;                      /* AI_MODE_ constants, chosen again every 16..25 turns (AI_Set_Mode) */
    char unused_49C[2];
    int hostility[NUM_PLAYERS];                 /* per wizard: HOSTILITY_ constants */
    int hostility_timer;              /* turns */
    int ai_mode_timer;                /* turns */
    int power_distribution_timer;     /* turns */
    signed char peace_turns[NUM_PLAYERS];       /* per wizard: turns left without declaring war */
    int unused_4B6, unused_4B8;
    int target_wizard_idx;            /* index into the list of hostile wizards, -1 none */
    int unused_4BC;
    char unused_4BE[6];
    int primary_realm;                /* realm with the most spell books */
    int secondary_realm;              /* realm with the next most */
};
struct Random_Events {
    int last_event_turn;       /* turn of the last event; 50 in a new game */
    int meteor_status;         /* an EVENT_STATUS_ constant; each _status alike */
    int meteor_player;
    int meteor_city;           /* city_list index */
    int gift_status;
    int gift_player;
    int gift_item;             /* item index */
    int disjunction_status;
    int marriage_status;
    int marriage_player;
    int marriage_city;         /* the neutral city that joins */
    int marriage_player_city;  /* a city of the event's player */
    int earthquake_status;
    int earthquake_player;
    int earthquake_city;
    int pirates_status;
    int pirates_player;
    int pirates_gold;
    int plague_status;
    int plague_player;
    int plague_city;
    int plague_duration;       /* turns it has lasted; each _duration alike */
    int rebellion_status;
    int rebellion_player;
    int rebellion_city;
    int donation_status;
    int donation_player;
    int donation_gold;
    int depletion_status;
    int depletion_player;
    int depletion_city;
    int new_mine_status;
    int new_mine_city;
    int new_mine_player;
    int population_boom_status;
    int population_boom_city;
    int population_boom_player;
    int population_boom_duration;
    int good_moon_status;
    int good_moon_duration;
    int bad_moon_status;
    int bad_moon_duration;
    int red_conjunction_status;
    int red_conjunction_duration;
    int green_conjunction_status;
    int green_conjunction_duration;
    int blue_conjunction_status;
    int blue_conjunction_duration;
    int mana_short_status;
    int mana_short_duration;
};
struct Spell_Book_Page {
    char title[16];
    int spells[SPELLS_PER_PAGE];  /* spell numbers; negative: not yet known */
    signed char num_spells;
};
struct Combat_Effect {
    int picture;     /* COMPIX.LBX image; -1 for an empty slot */
    int help_entry;  /* record of HELP.LBX entry 2 to show */
    char name[26];
};
struct Building_Type {
    char name[20];
    int building_1_or_terrain;  /* first building needed (0 none), or a BUILDING_TERRAIN_ constant */
    int building_2;             /* second building needed (0 none) */
    int replaces;               /* building it takes the place of, -1 none */
    char unused_1A[6];
    int maintenance;            /* gold per turn, stored negative */
    char unused_22[6];
    int unused_28;
    char unused_2A[2];
    int cost;                   /* production; sells for a third */
    char unused_2E[2];
    int shape;                  /* lot in the city view: 0 2x2, 1 3 wide by 2, 2 2 wide by 3, 3 3x3 */
    int category;               /* a BUILD_CATEGORY_ constant */
};
/* A clickable area of a building in the city view, edges included. */
struct City_View_Area {
    int building;  /* a BUILDING_ constant, or a FEATURE_ one, named after the city sizes in city_size_names */
    int x1;
    int y1;
    int x2;
    int y2;
    int label_x;   /* middle of the name label */
    int label_y;   /* top of the name label */
};
/* A city production report shown to the human player at turn's end: a completed building, or
   an item the city can no longer produce. */
struct Production_Report {
    signed char city;  /* city_list index; -1 once reported */
    int producing;     /* the building completed, or minus the item no longer producible */
};
/* A help region: a screen rectangle, in pixels and edges included, whose help (Show_Help) is
   shown when it is clicked for help (Show_Help_At_Pointer); HLPENTRY.LBX holds lists of them. */
struct Help_Region {
    int help_entry;  /* record of HELP.LBX entry 2 to show; -1 for none */
    int x1;
    int y1;
    int x2;
    int y2;
};
/* Game_Settings: the game's settings, its save slots and the Hall of Fame, which MAGIC.SET holds. The
   first 18 are the settings screen's options, 1 for on. */
struct Game_Settings {
    int sound_effects;
    int background_music;
    int event_music;
    int unused_city_spell_events;
    int unused_overland_spell_events;
    int unused_summoning_events;
    int end_of_turn_summary;
    int raze_city;
    int random_events_enabled;
    int end_of_turn_wait;
    int strategic_combat_only;
    int auto_unit_information;
    int enemy_moves;
    int enemy_spells;
    int spell_book_ordering;
    int spell_animations;
    int show_node_owners;
    int expanding_help;
    int sound_mode;                    /* PLAY_ constants */
    int input_mode;                    /* INPUT_ constants */
    int setup_difficulty;              /* the choices for the next new game: DIFFICULTY_ constants */
    int setup_opponents;               /* 1 to 4 */
    int setup_land_size;               /* LAND_ constants */
    int setup_magic;                   /* MAGIC_ constants */
    int save_slot_used[8];             /* 1 if SAVEn.GAM holds a game */
    char save_game_names[NUM_SAVE_SLOTS][20];
    int movement_animations;
    char hall_of_fame_names[NUM_HALL_OF_FAME][20];
    int hall_of_fame_scores[NUM_HALL_OF_FAME];
    int hall_of_fame_races[NUM_HALL_OF_FAME];
};
/* Sound_Config: the sound cards INSTALL found or was told of, which CONFIG.MOM holds. A driver is
   a CARD_ constant. */
struct Sound_Config {
    int music_io;      /* I/O port */
    int music_driver;
    int music_irq;
    int digi_io;
    int digi_driver;
    int digi_irq;
    int digi_dma;
    char unused_rest[4];
};
/* Message_Header: a diplomacy message's record in DIPLOMSG.LBX entry 0. */
struct Message_Header {
    int music;         /* which of the wizard's music to play, as Play_Diplomacy_Music takes it */
    int mood;          /* the portrait_mood to show */
    int num_variants;  /* texts to choose from */
};
struct Combat_Vortex {
    int x;
    int y;
    int prev_x;      /* the square it last left; while moving, the one it moves to */
    int prev_y;
    int move_frame;  /* 0-7, eighths of the way to the square it moves to */
    int owner;       /* the casting wizard's index */
};
struct Combat_Missile {
    int start_x;
    int start_y;
    int target_x;
    int target_y;
    int picture;   /* row of CMBMAGIC pictures, by the shooter's ranged attack type */
    int progress;  /* percent of the way from start to target, 10 to 100 */
    int facing;    /* 0-7, the way it flies, from the start-to-target angle */
};
struct Combat_Draw_Entry {
    int x;
    int y;
    int picture;       /* for a unit figure, its figure_pictures index */
    int frame;         /* for a unit figure, 1 while it walks, instead */
    int anchor_y;      /* pixels up from the point to the image's top */
    int anchor_x;      /* pixels left from the point to the image's left edge */
    int kind;          /* a DRAW_ constant */
    int owner;
    int facing;        /* 0-7, from the start to the target tile */
    int enchantment_outline;
    int moving;
    int hit_frame;     /* step of the hit_pictures hit animation: below 0 not begun, 3 figure gone */
    int hit_severity;  /* hit_pictures index, 0 none */
    long sort_key;     /* draw order, from the tile and in-tile position */
};
/* A control of the current screen: a clickable or keyable area, edges included. u holds what the
   control's type needs, a struct for each type but the click area, which needs nothing. */
struct Control {
    int x1;
    int y1;
    int x2;
    int y2;
    int type;   /* CONTROL_ constants */
    int help_entry;      /* record of HELP.LBX entry 2 to show; -1 for none */
    int font;
    int color_set;
    int highlight_mode;  /* list entries: Draw_Rectangle_Effect's mode for the selected entry's box */
    int enabled;         /* list entries: nonzero if it can be selected; other types always can */
    int color_set_2;     /* list entries: the color set of one that cannot be selected */
    union {
        struct {                    /* CONTROL_BUTTON, _TOGGLE, _LATCHING and _RADIO */
            char *label;            /* centered on it in its font */
            int value;              /* radio: stored at *variable when highlighted; pressed while it is there */
            int *variable;          /* toggle: flipped between 0 and 1; latching: set to 1 */
            int full_frames;        /* 0: the pressed frame only draws its changes, so the first goes under */
            int unused;
            int picture;            /* its first frame drawn up, its second pressed */
        } button;
        struct {                    /* CONTROL_TEXT_ENTRY */
            char *text;
            int unused;
            int background;         /* fill color behind the text, 0 for none */
            int right_align;        /* nonzero: drawn right-aligned */
            int cursor_style;       /* ENTRY_CURSOR_ constants */
            int max_len;
            char *cursor_colors;    /* the cursor's color on each line */
        } text_entry;
        struct {                    /* CONTROL_PICTURE_AREA */
            int unused[5];
            int picture;            /* gives its size; never drawn */
        } picture_area;
        struct {                    /* CONTROL_SLIDER */
            int min_value;          /* the value is kept within min_value..max_value */
            int max_value;
            int value_seg;          /* the value is the far int at value_seg:value */
            int range_min;          /* the values the slider's ends stand for */
            int range_max;
            int vertical;           /* 0 if wider than high, else 1 */
            int *value;
        } slider;
        struct {                    /* CONTROL_KEY_STRING */
            char *keys;
            int typed;              /* the keys typed so far: the index of the one it waits for */
            int length;
        } key_string;
        struct {                    /* CONTROL_SET_VALUE_AREA */
            int return_value;       /* what Get_Input returns when it is picked */
            int value;              /* stored at *variable when it is highlighted or hovered */
            int *variable;
        } set_value;
        struct {                    /* CONTROL_LIST_ENTRY */
            char *text;
            int value;              /* shown selected while *selection holds it */
            int *selection;
            int highlight_arg1;     /* Draw_Rectangle_Effect's arguments for the selected entry's box */
            int highlight_arg2;
            int highlight_arg3;
            int highlight_arg4;
        } list_entry;
        struct {                    /* CONTROL_TEXT_FIELD */
            char *text;
            int active_picture;     /* drawn under the field while typed into, 0 none */
            int background;         /* fill color behind the text, 0 for none */
            int unused[2];
            int max_len;
            int font_style;         /* TEXT_FIELD_ constants */
        } text_field;
        struct {                    /* CONTROL_GRID */
            int unused;
            int cell_width;
            int cell_height;
            int *col;               /* where a click stores the cell's column and row */
            int *row;
        } grid;
    } u;
    char hotkey;        /* upper-cased key that picks it; 0 for none */
};
struct Emm_Handle {
    char name[9];
    char reserved;  /* 0 an LBX file kept across programs; 1 counted against the EMM reserve, freed before exec */
    int handle;
};
struct Item_Power {
    char *name;
    char *description;        /* e.g. ", life draining" */
    unsigned long power_bit;  /* the power's bit in an item's powers */
};
struct Ai_Landmass_Plan {                 /* one per plane and player: by landmass, its target square and state */
    signed char target_x[NUM_LANDMASSES];
    signed char target_y[NUM_LANDMASSES];
    signed char status[NUM_LANDMASSES];      /* LANDMASS_ constants */
};
struct Path_Cache_Entry {
    int start_x;                       /* -1: record free */
    int start_y, dest_x, dest_y, plane;
    int num_steps;
    signed char step_x[MAX_CACHED_STEPS];            /* each step after the start, to the destination */
    signed char step_y[MAX_CACHED_STEPS];
    signed char step_move_cost[MAX_CACHED_STEPS];    /* moves each step costs */
};
struct Defeat_Frame {
    int x;              /* screen column of the picture's top left */
    int y;              /* screen row of the picture's top left */
    int angle;          /* rotation, degrees */
    signed char scale;  /* size, percent */
};
/* One unit of the group on the selected map square (Build_Group_At_Square). */
struct Group_Unit {
    int unit;      /* index into unit_list */
    int selected;  /* 1 moves with the group, 0 stays */
};
/* One record of HELP.LBX entry 2: an item of help, which Show_Help shows with those chained after it. */
struct Help_Record {
    char title[30];          /* drawn beside the picture */
    char picture_lbx[14];    /* LBX file of its picture; "" none */
    int picture_entry;       /* entry of the picture in that LBX */
    int next_record;         /* record shown after it: -1 the following one, 0 none */
    char text[1000];         /* wrapped below the title, 180 pixels wide; "" none */
};
struct Starting_Spells {
    int nature_common_spells[10];        /* spell numbers, 0 none */
    int nature_uncommon_rare_spells[3];  /* 2 uncommon, then 1 rare */
    int sorcery_common_spells[10];
    int sorcery_uncommon_rare_spells[3];
    int chaos_common_spells[10];
    int chaos_uncommon_rare_spells[3];
    int life_common_spells[10];
    int life_uncommon_rare_spells[3];
    int death_common_spells[10];
    int death_uncommon_rare_spells[3];
};
struct Timbre_Entry {
    char patch;
    char bank;    /* -1 ends the index */
    long offset;  /* file position of the timbre's data */
};
struct Driver_Description {
    int api_version;             /* the AIL API version the driver needs, times 100: 210 is 2.10 */
    int driver_type;             /* XMIDI_DRIVER or DSP_DRIVER */
    char data_suffix[8];         /* 4 bytes, ended by 0; then the far address of its device names */
    int io_port;                 /* -1 none */
    int irq;                     /* -1 none */
    int dma_channel;             /* -1 none */
    int drq;                     /* -1 none */
};

#endif

/* MoM 1.31's record layouts, which GLOBALS.H includes first. A table's struct is named for its
   lowest known DS offset; fields are named for their offsets and keep one type throughout. */
#ifndef TYPES_H
#define TYPES_H

/* One TERRSTAT record per terrain square picture: the cost of entering it for each movement
   mode, in half movement points (a road on Arcanus costs 1); -1 cannot be entered. */
struct Terrain_Move_Cost { char f_0, walking_cost, forester_cost, mountaineer_cost, swimming_cost, sailing_cost; };
/* Bits of a map square's square_flags (its low three bits hold a volcano's owner + 1). */
#define SQUARE_ROAD            0x08
#define SQUARE_ENCHANTED_ROAD  0x10  /* with SQUARE_ROAD: an enchanted road, costing no movement */
#define SQUARE_CORRUPTION      0x20
/* Bits of a map square's square_terrain_specials (its low four bits hold a mineral). */
#define SPECIAL_WILD_GAME_OVERLAY 0x10  /* with SPECIAL_WILD_GAME: a second picture drawn over it; nothing sets it */
#define SPECIAL_WILD_GAME  0x40
#define SPECIAL_NIGHTSHADE 0x80
/* Bit of a tile's first byte in terrain_picture_table (its low seven bits hold its first EMS page). */
#define TERRAIN_PICTURE_ANIMATED 0x80  /* an animated tile: its 4 frames follow one another, terrain_frame picking one */
/* Bits of an ai_square_threats entry (its low 14 bits hold others' strength there / 10). */
#define AI_THREAT_AT_PEACE 0x4000  /* a unit there is of a wizard the player is not hostile to */
#define AI_THREAT_SITE     0x8000  /* a city, lair or node stands on the square */
/* Bits of a 5 x 5 block's byte in a 12 x 8 block-exit map (walking_block_exits, sailing_block_exits):
   an exit lets a path cross from the block into its neighbour; an open edge has a passable square
   beside one of the neighbour's. */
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
    int random_ability_kind;  /* kind of those picks: 0 fighter, 1 mage, 2 any */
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
    signed char group;           /* powers sharing it exclude each other, 9 excepted; a bonus's names it ("of Strength") */
    char realm;                   /* whose spell books it needs: the index of a wizard's spell_books */
    signed char spell_books;           /* spell books the power needs */
    char pad19;
    long power_bit;                  /* the power's bit in an item's powers */
};
struct Item_Data {
    char name[30];
    int picture;                          /* ITEMS.LBX entry; also picks a Misc item's kind */
    signed char slot;                     /* 1 sword, 2 bow, 4 stave, 5 armor, 6 misc */
    signed char type;                     /* 0 sword ... 6 misc, 7 shield, 8 chain mail, 9 plate mail */
    int cost;                             /* <= 0: record unused */
    signed char attack, to_hit, defense;
    signed char movement;                 /* in whole moves; doubled when copied to an Item_Record */
    signed char resistance, spell_skill, spell_save;
    unsigned char spell;                  /* spell_data index, 0 none */
    signed char charges;
    char pad2D;
    long powers;
    signed char required_spell_books[5];  /* by realm: Nature, Sorcery, Chaos, Life, Death */
    signed char artifact;                 /* 1 if a power costs over 200: Create Artifact's, not Enchant Item's */
};
/* A SPELLDAT.LBX record as the item maker reads it (Spell_Data's layout). */
struct Spelldat_Record {
    char name[24];
    signed char eligibility;  /* where it may be cast; below 1 it may be embedded in an item */
    char pad19;
    int cost;                 /* mana */
    char pad1C[8];
};
/* A preset wizard: name, realm book counts, special ability (-1 for none). */
struct Preset_Wizard {
    char name[10];
    int spell_books[5];  /* by realm: Life, Sorcery, Nature, Death, Chaos */
    int retort;          /* index in magic_exe_retort_names; -1 none */
};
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
    signed char ranged_attack_type;        /* -1 none, 10 rock, 20s missiles, 30s magical, 100-105 Thrown, Fire Breath, Lightning, Stoning, Doom, Death Gaze */
    char pad5;
    signed char to_hit;
    signed char defense;
    signed char resistance;
    char movement;                         /* in half moves */
    int cost;
    signed char upkeep;
    char race;                             /* 0-13 the races, 14 none, 15 Arcane, 16 Nature, 17 Sorcery, 18 Chaos, 19 Life, 20 Death */
    unsigned char building_1_or_portrait;  /* first building needed (0 none); a hero's PORTRAIT.LBX entry */
    unsigned char building_2_or_slots;     /* second building needed (0 none); a hero's item slots, 0-3 (Set_Hero_Item_Slots) */
    int picture;                           /* its UNITS1/UNITS2.LBX entry, loaded at start */
    signed char hit_points;
    char scouting;
    signed char transport_capacity;
    signed char figures;
    signed char construction;
    unsigned char ability_strength;
    unsigned char movement_flags;
    char pad19;
    int immunities;                        /* Lucky and each immunity (immunity_table), Summon Demons 0x1800, Caster 0x6000; 0x8000 prefixes the race_types adjective */
    signed char spell_abilities;
    char pad1D;
    int abilities;
    int attack_flags;
    unsigned char sounds;                  /* high nibble SOUNDFX move sound, low nibble CMBTSND attack sound */
    char pad23;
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
    char pad5;
    int help_entry;         /* HELP.LBX entry */
};
struct Hero_Ability {
    long flag;              /* the ability's bit in hero_stats abilities */
    unsigned char picture;  /* index into ability_icon_pictures, the SPECIAL.LBX pictures */
    char pad5;
    int help_entry;         /* HELP.LBX entry */
};
/* A Thrown, Breath or Gaze ability, listed when a battle unit's ranged_attack_type matches. */
struct Ranged_Attack_Ability {
    char *name;
    signed char ranged_attack_type;  /* 100-105: Thrown, Fire Breath, Lightning, Stoning, Doom, Death Gaze */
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
/* A unit enchantment, curse or item enchantment the unit view lists: its spell's name, flag bit, picture, help entry. */
struct Unit_Spell {
    char *name;
    long flag;              /* the spell's bit in unit_list enchantments, or the battle unit's combat_spells or item_enchantments */
    unsigned char picture;  /* index into ability_icon_pictures, the SPECIAL.LBX pictures; 69 more in the item enchantments' table */
    char pad7;
    int help_entry;         /* HELP.LBX entry */
};
/* The list List_Unit_Abilities and List_Unit_Type_Abilities fill for the unit view and build
   screen: per entry its text, its unit enchantment, its picture and its help entry. */
struct Ability_List {
    char names[40][30];
    long enchantments[40];  /* the unit enchantment's bit (dispellable); -1 other, -99 item or slot */
    int pictures[40];
    int help_entries[40];   /* HELP.LBX entry; a hero's item: its item_list index; negated for an empty hero item slot */
};
/* A picture's header: width, height, current frame, frame count, loop frame, EMS handle (0 when
   in memory) and page, offset in that page, palette record's offset, then two bytes saying how
   its frames are drawn; the frame offsets follow from 12h. The routines copy only its first 16 bytes and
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
    char full_frames;           /* nonzero if each frame is whole; 0 if each draws only its changes over the frame before */
    char remap_colors;           /* nonzero if the frames use remap colours (E8h and up) */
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
    char transport_room;  /* transport capacity left after its units that cannot cross water; 8 if one passes Unit_Has_Wind_Walking */
    char num_units;
    char landmass;        /* square_landmass land region of its square */
    char group_order;     /* an Overland_Unit order: 2 build road, 3 go to, 11 AI wait */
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
struct Spell_Data {
    char pad0[0x13];
    char ai_group;                         /* the AI's grouping of spells (0..90); 0 never chosen */
    char pad14;
    char type;                             /* how it acts: 0 summoning, 11 item creation, ... */
    char section;                          /* the spell book's grouping (0..5) */
    char realm;                            /* 0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death, 5 Arcane */
    char eligibility;                      /* where it may be cast: 1 not in combat, 5 neither list */
    char pad19;
    int cost;                              /* mana */
    unsigned research_cost;
    char sound;                            /* SOUNDFX.LBX entry; -n: NEWSOUND.LBX entry n */
    char pad1F;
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
    char pad0[0x1E];
    int picture;           /* image index; also picks a Misc item's kind */
    signed char slot;      /* 1 sword, 2 bow, 4 stave, 5 armor, 6 misc */
    signed char type;      /* 0 sword ... 6 misc, 7 shield, 8 chain mail, 9 plate mail */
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
    char pad2D;
    unsigned long powers;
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
    signed char ranged_attack_type;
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
    unsigned char movement_flags;
    char pad17;
    unsigned immunities;
    unsigned char spell_abilities;
    char pad1B;
    int abilities;
    int attack_flags;
    char pad20[0x22 - 0x20];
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
    unsigned char damage[3];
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
    int action;
    unsigned char confusion;
    char pad57;
    int hit_severity;
    int unused_5A;
    int always_animated;
    int melee_animation;
    int picture_effect;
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
    char pad6D;
};
/* Battle_Unit movement_flags bits */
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
#define ABILITY_FLYING_ANIMATION    0x0200  /* its figures show their animation as they move, and all the time while it flies */
#define ABILITY_LUCKY               0x0400  /* +1 To Hit, To Block and resistance */
#define ABILITY_CASTER_20           0x2000  /* Caster: 20 mana for spells in combat */
#define ABILITY_CASTER_40           0x4000  /* Caster: 40 mana for spells in combat */
#define ABILITY_SUMMON_DEMONS       0x1800  /* Summon Demons: its uses left, 0x800 each */
/* Battle_Unit spell_abilities bits; the rest as a unit type's */
#define ABILITY_HEALING_SPELL       0x01
#define ABILITY_WEB_SPELL           0x10
#define ABILITY_RESISTANCE_TO_ALL   0x40  /* its side's units get ability_strength more resistance */
#define ABILITY_HOLY_BONUS          0x80  /* its side's units get ability_strength more melee, defense and resistance */
#define ABILITY_RACE_IN_NAME        0x8000  /* named with its race first, as Barbarian Spearmen */
/* Battle_Unit abilities bits */
#define ABILITY_LARGE_SHIELD        0x0002  /* +2 defense against all but melee */
#define ABILITY_WALL_CRUSHER        0x0008  /* attacks and breaks the City Walls */
#define ABILITY_INVISIBILITY        0x0040
#define ABILITY_LONG_RANGE          0x0100  /* its shots lose at most 1 To Hit with distance */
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
#define ABILITY_DISPEL_EVIL         0x0800  /* each figure of a Chaos or Death creature it hits resists or is destroyed */
#define ATTACK_EACH_FIGURE          0x1000  /* a spell: one hit on each figure, as Fireball */
#define ATTACK_NO_CARRY_OVER        0x2000  /* a hit kills one figure at most */
#define ABILITY_ELDRITCH_WEAPON     0x4000  /* the target's To Block is one less */
#define ATTACK_WEAKENING_HITS       0x8000  /* a spell: one hit per point of strength, each a point weaker, as Warp Lightning */
/* Battle_Unit combat_spells bits */
#define COMBAT_SPELL_VERTIGO           0x0001
#define COMBAT_SPELL_CONFUSION         0x0002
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
struct Combat_Map {
    int tiles[22][21];                    /* [y][x] tile picture: < 0x30 still, 0x38.. river */
    unsigned char terrain[22][21];        /* [y][x] 0 open, 1 and 2 rough ground, 3 river, 4 ocean */
    unsigned char roads[22][21];          /* [y][x] COMBAT_ROAD_ bits: a road's pieces, or Floating Island */
    unsigned char walking_costs[22][21];  /* [y][x] walking cost, 0xFF impassable */
    unsigned char flying_costs[22][21];   /* [y][x] flying cost, 0xFF off the map */
    unsigned char unused_walking_costs[22][21];          /* [y][x] the walking costs again, for a move kind (3) no unit has */
    unsigned char sailing_costs[22][21];  /* [y][x] sailing cost, 0xFF impassable */
    int num_decorations;
    int decoration_x[100];                /* screen x */
    int decoration_y[100];                /* screen y */
    int decoration_kinds[100];            /* 0-4: CMBGRASS-like file entries 48-52 */
    int num_features;
    int feature_x[100];                   /* screen x */
    int feature_y[100];                   /* screen y */
    int feature_pictures[100];            /* CMBGRASS-like file entries 53-57 */
    unsigned char mud[22][21];            /* [y][x] 1 where Earth to Mud was cast */
    int structure;                     /* 0 none, 1 outpost, 2 city, 3 city with fortress,
                                       4 dungeon or ruins, 5 tower, 6 cave or monster lair,
                                       7 ancient temple, 8 abandoned keep, 9 sorcery node,
                                       10 chaos node, 11 nature node, 12 fallen temple */
    int num_houses;
    int house_x[16];                      /* square x */
    int house_y[16];                      /* square y */
    int house_pictures[16];
    int city_walls;                       /* 1 if City Walls or Wall of Stone stand */
    int wall_sections[4][4];              /* [y - 10][x - 5] 0 none, 1 standing, 2 broken */
    int wall_of_fire;
    int wall_of_darkness;
    int plane;
    signed char city_enchantments[26];    /* the city's, owner + 1 or 0 */
    char pad1598[0x15F8 - 0x1598];
};
/* Combat_Map.roads bits. A road square's pieces join it to the neighbouring road squares, north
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
    char pad1;
    int building;
};
struct Disbanded_Unit {
    int unit_type;
    char reason;  /* 0 lack of food, 1 lack of gold, 2 lack of mana, 3 no room for new units, 4 drowned */
    char pad3;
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
    int house_type;              /* 0 normal houses, 1 tree houses, 2 mud huts */
};
struct City_Data {
    char name[0x0E];                         /* a "CITYNAME" name, which Pick_City_Name gives it */
    char race;
    char x, y, plane, owner;                 /* the last is a wizard index, 5 neutral */
    char size;                               /* 0 outpost .. 5 capital */
    signed char population;                  /* in thousands; 0 for an outpost */
    signed char farmers;
    char sold_building;                      /* 1 once a building is sold this turn */
    char pad17;
    int population_tens;                     /* tens of people beyond the thousands; 100 adds a thousand */
    char known_to_wizards;                   /* one bit per wizard that knows of the city */
    char pad1B;
    int producing;                           /* building index, unit type + 100, or -4 for the computer to choose */
    char num_buildings;
    signed char buildings[0x43 - 0x1F];      /* per building: -1 none, 0 replaced, 1 built, 2 sold this turn */
    unsigned char city_spells[0x5D - 0x43];  /* per city spell: 0 none, else its caster's wizard index + 1 */
    unsigned char production;                /* per turn */
    int production_accumulated;              /* toward the building or unit under way */
    unsigned char gold;                      /* per turn */
    unsigned char maintenance;               /* per turn, the upkeep of what is built */
    unsigned char power;                     /* per turn */
    unsigned char research;                  /* per turn */
    unsigned char food;                      /* per turn */
    char road_connections[0x72 - 0x65];      /* one bit per city joined to this one by road */
};
struct Path_Map {
    char move_cost[40][60];  /* cost of entering each square; -1: cannot be entered */
    char pad960[0x12C0 - 0x960];
    int prev_square[2400];   /* y * 60 + x of the square before each on its cheapest path; its own when none */
};
struct Lair_Site {
    char x;
    char y;
    char plane;                  /* 0 Arcanus, 1 Myrror */
    char active;                 /* 1 standing, 0 cleared */
    signed char type;                   /* 0 tower, 1-3 chaos/nature/sorcery node, 4 mysterious cave,
                                           5 dungeon, 6 ancient temple, 7 abandoned keep,
                                           8 monster lair, 9 ruins, 10 fallen temple */
    unsigned char guard1_unit_type;
    unsigned char guard1_count;  /* low 4 bits left, high 4 bits at the start */
    unsigned char guard2_unit_type;
    unsigned char guard2_count;  /* low 4 bits left, high 4 bits at the start */
    char pad9;
    int gold;
    int mana;
    char spell_or_special;                          /* 0 none, 1-4 a spell of that rarity, 5 one spell book
                                           or retort, 6 two */
    char flags;                          /* bit 0 prisoner, bits 1-2 first and second guards
                                           scouted */
    char num_items;
    char pad11;
    int item_value_1;            /* the item values are indexed from here */
    int item_value_2;
    int item_value_3;
};
/* Bits of a lair's flags. */
#define LAIR_PRISONER 0x01  /* a hero held prisoner, who asks to join */
struct Tower_Site {
    signed char x, y;
    signed char owner;  /* wizard who cleared it, -1 none */
    char pad3;
};
struct Fortress_Site {
    char x;
    char y;
    char plane;   /* 0 Arcanus, 1 Myrror */
    char active;  /* 1 standing, 0 fallen or none */
};
struct Magic_Node {
    signed char x;
    signed char y;
    signed char plane;
    signed char owner;                /* -1 none */
    signed char power;                /* number of aura squares: 5-10 Arcanus, 10-20 Myrror */
    signed char aura_x[0x19 - 0x05];  /* map column of each aura square, the first the node's own */
    signed char aura_y[0x2D - 0x19];  /* map row of each aura square */
    signed char type;                 /* 0 sorcery, 1 nature, 2 chaos */
    signed char flags;
    char pad2F;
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
    char dest_x, dest_y;   /* AI orders 8 and 11 reuse the first as a turn count */
    char order;          /* 0 none, 1 patrol, 2 build road, 3 go to, 4 done, 5 wait, 6/7 casting,
                           8 purify, 9 meld, 10 settle, 11 AI wait, 16 move, 0x6F purified */
    char level;
    char padD;
    int experience;
    char move_blocked;             /* 1 when it could not leave its square on a go to or move order; cleared each computer turn */
    char damage;           /* hit points lost, over all its figures */
    char draw_priority;    /* unit shown on its square: melee + range, +50 transports, -1 hidden */
    char pad13;
    int in_tower;          /* 1 when it stands at a tower, on both planes */
    char scouting;
    signed char mutations;   /* bits 0-1 weapon quality, 4/8/0x10 Chaos Channels, 0x20 undead,
                           0x40/0x80 stasis */
    long enchantments;     /* ENCHANTMENT_ bits */
    char road_turns_left;  /* turns left building a road, -1 none */
    char road_from_x;
    char road_from_y;
    char pad1F;
};
/* Bits of an Overland_Unit's mutations */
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
struct Player_Hero {
    char pad0[0x0E];
    int experience;
};
struct Hero_Stats {
    int level;              /* >= 0 for hire at that value, -(value + 1) dead, -20 hired or gone */
    long abilities;
    signed char caster;     /* Caster rank, 0 none */
    signed char spells[4];  /* spell_data indices, 0 none */
    char padB;
};
/* Bits of a hero's abilities (Hero_Stats, Hero_Template); a SUPER_ bit is the ability's stronger
   form, which the unit view marks with super_ability_mark. */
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
    int items[3];       /* item_list indices, -1 for an empty slot */
    int item_slots[3];  /* per slot: 1 sword, 2 bow, 3 sword or stave, 4 stave, 5 armor, 6 misc */
};
struct Wizard_Record {
    signed char portrait;
    char name[20];
    char capital_race;
    signed char banner;
    char pad17;
    int personality;                  /* 0 Maniacal, 1 Ruthless, 2 Aggressive, 3 Chaotic, 4 Lawful, 5 Peaceful */
    int objective;                    /* 0 Pragmatist, 1 Militarist, 2 Theurgist, 3 Perfectionist, 4 Expansionist */
    char pad1C[0x22 - 0x1C];
    int spell_of_mastery_research;    /* research points; lowered by half of each spell learned */
    int fame;
    int power;
    int volcanoes;
    char research_percent;            /* percent of the magic income; the three shares add to 100 */
    signed char mana_percent;
    signed char skill_percent;
    char pad2D;
    int summoning_circle_x;
    int summoning_circle_y;
    int summoning_circle_plane;
    int research_spells[8];           /* spell numbers, 0 for an empty choice */
    char pad44[0x48 - 0x44];
    int average_unit_cost;
    char pad4A[0x4C - 0x4A];
    int combat_skill_left;
    int casting_cost_left;
    int casting_cost;
    int casting_spell;                /* spell number; 0xD6 Spell of Return while banished */
    int skill_left;
    int skill;
    int tax_rate;                     /* 0..6: 0 to 3 GP per population in steps of .5 */
    int spell_books[5];               /* by realm: Nature, Sorcery, Chaos, Life, Death */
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
    struct Wizard_Hero heroes[6];
    char pad11E[2];
    int vault_items[4];               /* item numbers, -1 for an empty slot */
    char contacted[6];                /* per wizard: 1 once met */
    int treaty_interest[6];           /* per wizard, -200..120 */
    int peace_interest[6];            /* per wizard, -200..200 */
    int exchange_interest[6];         /* per wizard */
    signed char relations[6];         /* per wizard, -100 (Hate) to 100 (Harmony) */
    signed char treaty[6];            /* per wizard: 0 none, 1 wizard pact, 2 alliance, 3 war, 4 final war */
    int diplomacy_reaction[6];        /* per wizard: the change of mood behind the pending message */
    char diplomacy_message[6];        /* per wizard: DIPLOMSG entry the wizard opens with, 0 none */
    int diplomacy_subject[6];         /* per wizard: wizard, spell or unit type the message names */
    char diplomacy_city[6];           /* per wizard: city the message names */
    signed char base_relations[6];    /* per wizard: the mood (-100..100) drifts toward it */
    signed char greeting_state[6];    /* per wizard: 0 not met, 1 met (greeting due), 2 greeted */
    signed char broken_treaty[6];     /* per wizard: the pact (1) or alliance (2) last broken */
    int proposed_enemy[6];                     /* per wizard: the wizard named by a message's code 135; the game only clears it */
    signed char hidden_relations[6];  /* per wizard: added to the mood in every diplomacy roll */
    signed char break_alliance_target[6];
    signed char reply_message[6];
    int tribute_spell[6];
    char incentive_spell[6];
    int exchange_spell_wanted[6];
    int exchange_spells[6][6];
    char num_exchange_spells[6];
    int incentive_gold[6];
    signed char war_request_target[6];
    char pad230[0x23C - 0x230];
    int proposed_gold[6];                     /* per wizard: the gold a message's codes 136 and 138 name; the game never sets it */
    char pending_proposal[6];                    /* per wizard: nonzero queues proposal message 2 (Choose_Diplomacy_Messages); cleared with proposed_enemy at turn's end; the game never sets it */
    signed char threats[6];
    char border_warnings[6];          /* per wizard: 0, 1 warned, 2 warned twice; then the pact or alliance breaks */
    unsigned research_left;           /* research points left on the spell being researched */
    int mana;
    long skill_points;
    int researching_spell;            /* spell number; negative once learned until a new one is chosen */
    char spell_status[6][40];         /* by realm and spell: 0 unknown, 1 or 3 learnable, 2 known */
    char banished_wizards[0x356 - 0x354];       /* a bit (Near_Set_Bit) for each wizard the human banished or defeated */
    int gold;
    char pad358[0x35A - 0x358];
    int astrologer_magic_power;
    int astrologer_spell_research;
    int astrologer_army_strength;
    int population_rating;            /* population of the wizard's cities / 10 */
    char historian[0x120];            /* one score per turn, 0..160, drawn as the Historian graph */
    signed char enchantments[24];
    int ai_mode;                      /* 0..5, chosen again every 16..25 turns (AI_Set_Mode) */
    char pad49C[0x49E - 0x49C];
    int hostility[6];                 /* per wizard: 0 none, 2 hostile, 3 war, 4 more so */
    int hostility_timer;              /* turns */
    int ai_mode_timer;                /* turns */
    int power_distribution_timer;     /* turns */
    signed char peace_turns[6];       /* per wizard: turns left without declaring war */
    int unused_4B6, unused_4B8;
    int target_wizard_idx;            /* index into the list of hostile wizards, -1 none */
    int unused_4BC;
    char pad4BE[0x4C4 - 0x4BE];
    int primary_realm;                /* realm with the most spell books, 0 Nature .. 4 Death */
    int secondary_realm;              /* realm with the next most */
};
struct Random_Events {
    int last_event_turn;       /* turn of the last event; 50 in a new game */
    int meteor_status;         /* 0 none, 1 new this turn, 2 lasting, 3 events off; each _status alike */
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
    int mana_short_duration;   /* the record is 100 bytes, as the save game writes it */
};
struct Spell_Book_Page {
    char title[0x10];
    int spells[6];  /* spell numbers; negative: not yet known */
    signed char num_spells;
    char pad1D;
};
struct Combat_Effect {
    int picture;     /* COMPIX.LBX image; -1 for an empty slot */
    int help_entry;  /* record of HELP.LBX entry 2 to show */
    char name[0x1A];
};
struct Building_Type {
    char pad0[0x14];
    int building_1_or_terrain;  /* first building needed (0 none); over 100, a terrain the city must have near it */
    int building_2;             /* second building needed (0 none) */
    int replaces;               /* building it takes the place of, -1 none */
    char pad1A[0x20 - 0x1A];
    int maintenance;            /* gold per turn, stored negative */
    char pad22[0x28 - 0x22];
    int unused_28;
    char pad2A[0x2C - 0x2A];
    int cost;                   /* production; sells for a third */
    char pad2E[0x30 - 0x2E];
    int shape;                  /* lot in the city view: 0 2x2, 1 3 wide by 2, 2 2 wide by 3, 3 3x3 */
    int category;               /* 0-9: the computer players' build weight (ai_building_category_weight) and objective bonus (ai_building_objective_bonus) */
};
/* A clickable area of a building in the city view, edges included. */
struct City_View_Area {
    int building;  /* building_data index, or 100 and up for a feature named by city_size_names[value - 94] */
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
    char pad1;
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
    int kind;          /* 0 still, 1 unit figure, 2 cycling (combat_spell_frame), 3 missile (missile_frame), 4 recoloured decoration */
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
    int type;   /* 0 button, 1 toggle button, 2 latching button, 3 radio button, 4 text entry,
                   5 picture area, 6 slider, 7 click area, 8 key string, 9 set value area,
                   10 list entry, 11 text field, 12 grid */
    int help_entry;      /* record of HELP.LBX entry 2 to show; -1 for none */
    int font;
    int color_set;
    int highlight_mode;  /* list entries: Draw_Rectangle_Effect's mode for the selected entry's box */
    int enabled;         /* list entries: nonzero if it can be selected; other types always can */
    int color_set_2;     /* list entries: the colour set of one that cannot be selected */
    union {
        struct {                    /* types 0 to 3 */
            char *label;            /* centred on it in its font */
            int value;              /* 3: stored at *variable when highlighted; pressed while it is there */
            int *variable;          /* 1: flipped between 0 and 1; 2: set to 1 */
            int full_frames;        /* 0: the pressed frame only draws its changes, so the first goes under */
            int unused;
            int picture;            /* its first frame drawn up, its second pressed */
        } button;
        struct {                    /* type 4 */
            char *text;
            int unused;
            int background;         /* fill colour behind the text, 0 for none */
            int right_align;        /* nonzero: drawn right-aligned */
            int cursor_style;       /* 0 rising block, 1 underline */
            int max_len;
            char *cursor_colors;    /* the cursor's colour on each line */
        } text_entry;
        struct {                    /* type 5 */
            int unused[5];
            int picture;            /* gives its size; never drawn */
        } picture_area;
        struct {                    /* type 6 */
            int min_value;          /* the value is kept within min_value..max_value */
            int max_value;
            int value_seg;          /* the value is the far int at value_seg:value */
            int range_min;          /* the values the slider's ends stand for */
            int range_max;
            int vertical;           /* 0 if wider than high, else 1 */
            int *value;
        } slider;
        struct {                    /* type 8 */
            char *keys;
            int typed;              /* the keys typed so far: the index of the one it waits for */
            int length;
        } key_string;
        struct {                    /* type 9 */
            int return_value;       /* what Get_Input returns when it is picked */
            int value;              /* stored at *variable when it is highlighted or hovered */
            int *variable;
        } set_value;
        struct {                    /* type 10 */
            char *text;
            int value;              /* shown selected while *selection holds it */
            int *selection;
            int highlight_arg1;     /* Draw_Rectangle_Effect's arguments for the selected entry's box */
            int highlight_arg2;
            int highlight_arg3;
            int highlight_arg4;
        } list_entry;
        struct {                    /* type 11 */
            char *text;
            int active_picture;     /* drawn under the field while typed into, 0 none */
            int background;         /* fill colour behind the text, 0 for none */
            int unused[2];
            int max_len;
            int font_style;         /* 1 shadow up, -1 shadow down, else plain */
        } text_field;
        struct {                    /* type 12 */
            int unused;
            int cell_width;
            int cell_height;
            int *col;               /* where a click stores the cell's column and row */
            int *row;
        } grid;
    } u;
    char hotkey;        /* upper-cased key that picks it; 0 for none */
    char pad25[0x26 - 0x25];
};
struct Emm_Handle {
    char name[9];
    char reserved;  /* 0 an LBX file kept across programs; 1 counted against the EMM reserve, freed before exec */
    int handle;
};
struct Magic_Exe_Race_Type {
    char *name;
    int num_forbidden_buildings;
    int forbidden_buildings[10];  /* building indices; [7] .. [9] hold race_types' outpost_growth, population_growth, house_type */
};
struct Item_Power {
    char *name;
    char *description;        /* e.g. ", life draining" */
    unsigned long power_bit;  /* the power's bit in an item's powers */
};
struct Ai_Landmass_Plan {                 /* one per plane; each player's 180 bytes at player * 180: target x, y and AI state of 60 landmasses */
    signed char target_x[60];
    signed char target_y[60];
    signed char status[780];      /* 1 own cities, held; 2 own cities, contested; 3 none, to settle; 4 avoid; 5 staging target; 6 no targets */
};
struct Path_Cache_Entry {
    int start_x;                       /* -1: record free */
    int start_y, dest_x, dest_y, plane;
    int num_steps;
    signed char step_x[0x23];          /* each step after the start, to the destination */
    signed char step_y[0x23];
    signed char step_move_cost[0x23];  /* moves each step costs */
};
struct Defeat_Frame {
    int x;              /* screen column of the picture's top left */
    int y;              /* screen row of the picture's top left */
    int angle;          /* rotation, degrees */
    signed char scale;  /* size, percent */
    char pad7;
};
/* One unit of the group on the selected map square (Build_Group_At_Square). */
struct Group_Unit {
    int unit;      /* index into unit_list */
    int selected;  /* 1 moves with the group, 0 stays */
};
/* One record of HELP.LBX entry 2: an item of help, which Show_Help shows with those chained after it. */
struct Help_Record {
    char title[0x1E];        /* drawn beside the picture */
    char picture_lbx[0x0E];  /* LBX file of its picture; "" none */
    int picture_entry;       /* entry of the picture in that LBX */
    int next_record;         /* record shown after it: -1 the following one, 0 none */
    char text[0x3E8];        /* wrapped below the title, 180 pixels wide; "" none */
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
    int driver_type;             /* 2 digitised sound (DSP), 3 XMIDI music */
    char data_suffix[0x0C - 4];  /* 4 bytes, ended by 0; then the far address of its device names */
    int io_port;                 /* -1 none */
    int irq;                     /* -1 none */
    int dma_channel;             /* -1 none */
    int drq;                     /* -1 none */
};

#endif

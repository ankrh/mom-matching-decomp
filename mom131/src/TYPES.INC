; The record layouts of TYPES.H, for the assembly (INCLUDE TYPES.INC): a STRUC per struct,
; each field named for its struct and its C name, and an EQU per #define of a number.
; Made by tools/matching/structs_dos.py from TYPES.H; do not edit it, run that instead.
; What each record and field holds is in TYPES.H.

SQUARE_ROAD             EQU     0008h
SQUARE_ENCHANTED_ROAD   EQU     0010h
SQUARE_CORRUPTION       EQU     0020h
SPECIAL_WILD_GAME_OVERLAY EQU     0010h
SPECIAL_WILD_GAME       EQU     0040h
SPECIAL_NIGHTSHADE      EQU     0080h
TERRAIN_PICTURE_ANIMATED EQU     0080h
AI_THREAT_AT_PEACE      EQU     4000h
AI_THREAT_SITE          EQU     8000h
BLOCK_EXIT_NORTH        EQU     0001h
BLOCK_EXIT_EAST         EQU     0002h
BLOCK_EXIT_SOUTH        EQU     0004h
BLOCK_EXIT_WEST         EQU     0008h
BLOCK_EDGE_NORTH        EQU     0010h
BLOCK_EDGE_EAST         EQU     0020h
BLOCK_EDGE_SOUTH        EQU     0040h
BLOCK_EDGE_WEST         EQU     0080h
ABILITY_FANTASTIC       EQU     0001h
ABILITY_PLANE_SHIFT     EQU     0004h
ABILITY_HEALER          EQU     0010h
ABILITY_CREATE_OUTPOST  EQU     0020h
ABILITY_CREATE_UNDEAD   EQU     0080h
ABILITY_WIND_WALKING    EQU     1000h
ABILITY_REGENERATION    EQU     2000h
ABILITY_MELD_WITH_NODE  EQU     0400h
ABILITY_PURIFY          EQU     4000h
ABILITY_FIREBALL_SPELL  EQU     0002h
ABILITY_DOOM_BOLT_SPELL EQU     0004h
ABILITY_IMMOLATION      EQU     0008h
ABILITY_CAUSE_FEAR_SPELL EQU     0020h
AI_GROUP_TRANSPORT      EQU     0001h
AI_GROUP_CONSTRUCTION   EQU     0002h
AI_GROUP_PURIFY         EQU     0004h
AI_GROUP_CROSSES_WATER  EQU     0008h
AI_GROUP_WIND_WALKING   EQU     0010h
AI_GROUP_HERO_OR_SHIP   EQU     0020h
AI_GROUP_MELD_WITH_NODE EQU     0040h
AI_GROUP_CREATE_OUTPOST EQU     0080h
SPELL_NONE              EQU     0000h
SPELL_EARTH_TO_MUD      EQU     0001h
SPELL_RESIST_ELEMENTS   EQU     0002h
SPELL_WALL_OF_STONE     EQU     0003h
SPELL_GIANT_STRENGTH    EQU     0004h
SPELL_WEB               EQU     0005h
SPELL_WAR_BEARS         EQU     0006h
SPELL_STONE_SKIN        EQU     0007h
SPELL_WATER_WALKING     EQU     0008h
SPELL_SPRITES           EQU     0009h
SPELL_EARTH_LORE        EQU     000Ah
SPELL_CRACKS_CALL       EQU     000Bh
SPELL_NATURES_EYE       EQU     000Ch
SPELL_ICE_BOLT          EQU     000Dh
SPELL_GIANT_SPIDERS     EQU     000Eh
SPELL_CHANGE_TERRAIN    EQU     000Fh
SPELL_PATH_FINDING      EQU     0010h
SPELL_COCKATRICES       EQU     0011h
SPELL_TRANSMUTE         EQU     0012h
SPELL_NATURES_CURES     EQU     0013h
SPELL_BASILISK          EQU     0014h
SPELL_ELEMENTAL_ARMOR   EQU     0015h
SPELL_PETRIFY           EQU     0016h
SPELL_STONE_GIANT       EQU     0017h
SPELL_IRON_SKIN         EQU     0018h
SPELL_ICE_STORM         EQU     0019h
SPELL_EARTHQUAKE        EQU     001Ah
SPELL_GORGONS           EQU     001Bh
SPELL_MOVE_FORTRESS     EQU     001Ch
SPELL_GAIAS_BLESSING    EQU     001Dh
SPELL_EARTH_ELEMENTAL   EQU     001Eh
SPELL_REGENERATION      EQU     001Fh
SPELL_BEHEMOTH          EQU     0020h
SPELL_ENTANGLE          EQU     0021h
SPELL_NATURE_AWARENESS  EQU     0022h
SPELL_CALL_LIGHTNING    EQU     0023h
SPELL_COLOSSUS          EQU     0024h
SPELL_EARTH_GATE        EQU     0025h
SPELL_HERB_MASTERY      EQU     0026h
SPELL_GREAT_WYRM        EQU     0027h
SPELL_NATURES_WRATH     EQU     0028h
SPELL_RESIST_MAGIC      EQU     0029h
SPELL_DISPEL_MAGIC_TRUE EQU     002Ah
SPELL_FLOATING_ISLAND   EQU     002Bh
SPELL_GUARDIAN_WIND     EQU     002Ch
SPELL_PHANTOM_WARRIORS  EQU     002Dh
SPELL_CONFUSION         EQU     002Eh
SPELL_WORD_OF_RECALL    EQU     002Fh
SPELL_COUNTER_MAGIC     EQU     0030h
SPELL_NAGAS             EQU     0031h
SPELL_PSIONIC_BLAST     EQU     0032h
SPELL_BLUR              EQU     0033h
SPELL_DISENCHANT_TRUE   EQU     0034h
SPELL_VERTIGO           EQU     0035h
SPELL_SPELL_LOCK        EQU     0036h
SPELL_ENCHANT_ROAD      EQU     0037h
SPELL_FLIGHT            EQU     0038h
SPELL_WIND_MASTERY      EQU     0039h
SPELL_SPELL_BLAST       EQU     003Ah
SPELL_AURA_OF_MAJESTY   EQU     003Bh
SPELL_PHANTOM_BEAST     EQU     003Ch
SPELL_DISJUNCTION_TRUE  EQU     003Dh
SPELL_INVISIBILITY      EQU     003Eh
SPELL_WIND_WALKING      EQU     003Fh
SPELL_BANISH            EQU     0040h
SPELL_STORM_GIANT       EQU     0041h
SPELL_AIR_ELEMENTAL     EQU     0042h
SPELL_MIND_STORM        EQU     0043h
SPELL_STASIS            EQU     0044h
SPELL_MAGIC_IMMUNITY    EQU     0045h
SPELL_HASTE             EQU     0046h
SPELL_DJINN             EQU     0047h
SPELL_SPELL_WARD        EQU     0048h
SPELL_CREATURE_BINDING  EQU     0049h
SPELL_MASS_INVISIBILITY EQU     004Ah
SPELL_GREAT_UNSUMMONING EQU     004Bh
SPELL_SPELL_BINDING     EQU     004Ch
SPELL_FLYING_FORTRESS   EQU     004Dh
SPELL_SKY_DRAKE         EQU     004Eh
SPELL_SUPPRESS_MAGIC    EQU     004Fh
SPELL_TIME_STOP         EQU     0050h
SPELL_WARP_WOOD         EQU     0051h
SPELL_DISRUPT           EQU     0052h
SPELL_FIRE_BOLT         EQU     0053h
SPELL_HELL_HOUNDS       EQU     0054h
SPELL_CORRUPTION        EQU     0055h
SPELL_ELDRITCH_WEAPON   EQU     0056h
SPELL_WALL_OF_FIRE      EQU     0057h
SPELL_SHATTER           EQU     0058h
SPELL_WARP_CREATURE     EQU     0059h
SPELL_FIRE_ELEMENTAL    EQU     005Ah
SPELL_LIGHTNING_BOLT    EQU     005Bh
SPELL_FIRE_GIANT        EQU     005Ch
SPELL_CHAOS_CHANNELS    EQU     005Dh
SPELL_FLAME_BLADE       EQU     005Eh
SPELL_GARGOYLES         EQU     005Fh
SPELL_FIREBALL          EQU     0060h
SPELL_DOOM_BAT          EQU     0061h
SPELL_RAISE_VOLCANO     EQU     0062h
SPELL_IMMOLATION        EQU     0063h
SPELL_CHIMERAS          EQU     0064h
SPELL_WARP_LIGHTNING    EQU     0065h
SPELL_METAL_FIRES       EQU     0066h
SPELL_CHAOS_SPAWN       EQU     0067h
SPELL_DOOM_BOLT         EQU     0068h
SPELL_MAGIC_VORTEX      EQU     0069h
SPELL_EFREET            EQU     006Ah
SPELL_FIRE_STORM        EQU     006Bh
SPELL_WARP_REALITY      EQU     006Ch
SPELL_FLAME_STRIKE      EQU     006Dh
SPELL_CHAOS_RIFT        EQU     006Eh
SPELL_HYDRA             EQU     006Fh
SPELL_DISINTEGRATE      EQU     0070h
SPELL_METEOR_STORM      EQU     0071h
SPELL_GREAT_WASTING     EQU     0072h
SPELL_CALL_CHAOS        EQU     0073h
SPELL_CHAOS_SURGE       EQU     0074h
SPELL_DOOM_MASTERY      EQU     0075h
SPELL_GREAT_DRAKE       EQU     0076h
SPELL_CALL_THE_VOID     EQU     0077h
SPELL_ARMAGEDDON        EQU     0078h
SPELL_BLESS             EQU     0079h
SPELL_STAR_FIRES        EQU     007Ah
SPELL_ENDURANCE         EQU     007Bh
SPELL_HOLY_WEAPON       EQU     007Ch
SPELL_HEALING           EQU     007Dh
SPELL_HOLY_ARMOR        EQU     007Eh
SPELL_JUST_CAUSE        EQU     007Fh
SPELL_TRUE_LIGHT        EQU     0080h
SPELL_GUARDIAN_SPIRIT   EQU     0081h
SPELL_HEROISM           EQU     0082h
SPELL_TRUE_SIGHT        EQU     0083h
SPELL_PLANE_SHIFT       EQU     0084h
SPELL_RESURRECTION      EQU     0085h
SPELL_DISPEL_EVIL       EQU     0086h
SPELL_PLANAR_SEAL       EQU     0087h
SPELL_UNICORNS          EQU     0088h
SPELL_RAISE_DEAD        EQU     0089h
SPELL_PLANAR_TRAVEL     EQU     008Ah
SPELL_HEAVENLY_LIGHT    EQU     008Bh
SPELL_PRAYER            EQU     008Ch
SPELL_LIONHEART         EQU     008Dh
SPELL_INCARNATION       EQU     008Eh
SPELL_INVULNERABILITY   EQU     008Fh
SPELL_RIGHTEOUSNESS     EQU     0090h
SPELL_PROSPERITY        EQU     0091h
SPELL_ALTAR_OF_BATTLE   EQU     0092h
SPELL_ANGEL             EQU     0093h
SPELL_STREAM_OF_LIFE    EQU     0094h
SPELL_MASS_HEALING      EQU     0095h
SPELL_HOLY_WORD         EQU     0096h
SPELL_HIGH_PRAYER       EQU     0097h
SPELL_INSPIRATIONS      EQU     0098h
SPELL_ASTRAL_GATE       EQU     0099h
SPELL_HOLY_ARMS         EQU     009Ah
SPELL_CONSECRATION      EQU     009Bh
SPELL_LIFE_FORCE        EQU     009Ch
SPELL_TRANQUILITY       EQU     009Dh
SPELL_CRUSADE           EQU     009Eh
SPELL_ARCH_ANGEL        EQU     009Fh
SPELL_CHARM_OF_LIFE     EQU     00A0h
SPELL_SKELETONS         EQU     00A1h
SPELL_WEAKNESS          EQU     00A2h
SPELL_DARK_RITUALS      EQU     00A3h
SPELL_CLOAK_OF_FEAR     EQU     00A4h
SPELL_BLACK_SLEEP       EQU     00A5h
SPELL_GHOULS            EQU     00A6h
SPELL_LIFE_DRAIN        EQU     00A7h
SPELL_TERROR            EQU     00A8h
SPELL_DARKNESS          EQU     00A9h
SPELL_MANA_LEAK         EQU     00AAh
SPELL_DRAIN_POWER       EQU     00ABh
SPELL_POSSESSION        EQU     00ACh
SPELL_LYCANTHROPY       EQU     00ADh
SPELL_BLACK_PRAYER      EQU     00AEh
SPELL_BLACK_CHANNELS    EQU     00AFh
SPELL_NIGHT_STALKER     EQU     00B0h
SPELL_SUBVERSION        EQU     00B1h
SPELL_WALL_OF_DARKNESS  EQU     00B2h
SPELL_BERSERK           EQU     00B3h
SPELL_SHADOW_DEMONS     EQU     00B4h
SPELL_WRAITH_FORM       EQU     00B5h
SPELL_WRACK             EQU     00B6h
SPELL_EVIL_PRESENCE     EQU     00B7h
SPELL_WRAITHS           EQU     00B8h
SPELL_CLOUD_OF_SHADOW   EQU     00B9h
SPELL_WARP_NODE         EQU     00BAh
SPELL_BLACK_WIND        EQU     00BBh
SPELL_ZOMBIE_MASTERY    EQU     00BCh
SPELL_FAMINE            EQU     00BDh
SPELL_CURSED_LANDS      EQU     00BEh
SPELL_CRUEL_UNMINDING   EQU     00BFh
SPELL_WORD_OF_DEATH     EQU     00C0h
SPELL_DEATH_KNIGHTS     EQU     00C1h
SPELL_DEATH_SPELL       EQU     00C2h
SPELL_ANIMATE_DEAD      EQU     00C3h
SPELL_PESTILENCE        EQU     00C4h
SPELL_ETERNAL_NIGHT     EQU     00C5h
SPELL_EVIL_OMENS        EQU     00C6h
SPELL_DEATH_WISH        EQU     00C7h
SPELL_DEMON_LORD        EQU     00C8h
SPELL_MAGIC_SPIRIT      EQU     00C9h
SPELL_DISPEL_MAGIC      EQU     00CAh
SPELL_SUMMONING_CIRCLE  EQU     00CBh
SPELL_DISENCHANT_AREA   EQU     00CCh
SPELL_RECALL_HERO       EQU     00CDh
SPELL_DETECT_MAGIC      EQU     00CEh
SPELL_ENCHANT_ITEM      EQU     00CFh
SPELL_SUMMON_HERO       EQU     00D0h
SPELL_AWARENESS         EQU     00D1h
SPELL_DISJUNCTION       EQU     00D2h
SPELL_CREATE_ARTIFACT   EQU     00D3h
SPELL_SUMMON_CHAMPION   EQU     00D4h
SPELL_SPELL_OF_MASTERY  EQU     00D5h
SPELL_SPELL_OF_RETURN   EQU     00D6h
POWER_VAMPIRIC          EQU     0001h
POWER_GUARDIAN_WIND     EQU     0002h
POWER_LIGHTNING         EQU     0004h
POWER_CLOAK_OF_FEAR     EQU     0008h
POWER_DESTRUCTION       EQU     0010h
POWER_WRAITH_FORM       EQU     0020h
POWER_REGENERATION      EQU     0040h
POWER_PATH_FINDING      EQU     0080h
POWER_WATER_WALKING     EQU     0100h
POWER_RESIST_ELEMENTS   EQU     0200h
POWER_ELEMENTAL_ARMOR   EQU     0400h
POWER_CHAOS             EQU     0800h
POWER_STONING           EQU     1000h
POWER_ENDURANCE         EQU     2000h
POWER_HASTE             EQU     4000h
POWER_INVISIBILITY      EQU     8000h
POWER_DEATH             EQU     00010000h
POWER_FLIGHT            EQU     00020000h
POWER_RESIST_MAGIC      EQU     00040000h
POWER_MAGIC_IMMUNITY    EQU     00080000h
POWER_FLAMING           EQU     00100000h
POWER_HOLY_AVENGER      EQU     00200000h
POWER_TRUE_SIGHT        EQU     00400000h
POWER_PHANTASMAL        EQU     00800000h
POWER_POWER_DRAIN       EQU     01000000h
POWER_BLESS             EQU     02000000h
POWER_LIONHEART         EQU     04000000h
POWER_GIANT_STRENGTH    EQU     08000000h
POWER_PLANAR_TRAVEL     EQU     10000000h
POWER_MERGING           EQU     20000000h
POWER_RIGHTEOUSNESS     EQU     40000000h
POWER_INVULNERABILITY   EQU     80000000h
ABILITY_SAILING         EQU     0002h
ABILITY_SWIMMING        EQU     0004h
ABILITY_FLYING          EQU     0008h
ABILITY_TELEPORTING     EQU     0010h
ABILITY_FORESTER        EQU     0020h
ABILITY_MOUNTAINEER     EQU     0040h
ABILITY_MERGING         EQU     0080h
ABILITY_FIRE_IMMUNITY   EQU     0001h
ABILITY_STONING_IMMUNITY EQU     0002h
ABILITY_MISSILES_IMMUNITY EQU     0004h
ABILITY_ILLUSIONS_IMMUNITY EQU     0008h
ABILITY_COLD_IMMUNITY   EQU     0010h
ABILITY_MAGIC_IMMUNITY  EQU     0020h
ABILITY_DEATH_IMMUNITY  EQU     0040h
ABILITY_POISON_IMMUNITY EQU     0080h
ABILITY_WEAPON_IMMUNITY EQU     0100h
ABILITY_FLYING_ANIMATION EQU     0200h
ABILITY_LUCKY           EQU     0400h
ABILITY_CASTER_20       EQU     2000h
ABILITY_CASTER_40       EQU     4000h
ABILITY_SUMMON_DEMONS   EQU     1800h
ABILITY_HEALING_SPELL   EQU     0001h
ABILITY_WEB_SPELL       EQU     0010h
ABILITY_RESISTANCE_TO_ALL EQU     0040h
ABILITY_HOLY_BONUS      EQU     0080h
ABILITY_RACE_IN_NAME    EQU     8000h
ABILITY_LARGE_SHIELD    EQU     0002h
ABILITY_WALL_CRUSHER    EQU     0008h
ABILITY_INVISIBILITY    EQU     0040h
ABILITY_LONG_RANGE      EQU     0100h
ABILITY_NON_CORPOREAL   EQU     0800h
ABILITY_NEGATE_FIRST_STRIKE EQU     8000h
ABILITY_ARMOR_PIERCING  EQU     0001h
ABILITY_FIRST_STRIKE    EQU     0002h
ABILITY_POISON          EQU     0004h
ABILITY_LIFE_STEAL      EQU     0008h
ABILITY_AUTOMATIC_DAMAGE EQU     0010h
ABILITY_DESTRUCTION     EQU     0020h
ABILITY_ILLUSION        EQU     0040h
ABILITY_STONING_TOUCH   EQU     0080h
ABILITY_DEATH_TOUCH     EQU     0200h
ABILITY_POWER_DRAIN     EQU     0400h
ABILITY_DISPEL_EVIL     EQU     0800h
ATTACK_EACH_FIGURE      EQU     1000h
ATTACK_NO_CARRY_OVER    EQU     2000h
ABILITY_ELDRITCH_WEAPON EQU     4000h
ATTACK_WEAKENING_HITS   EQU     8000h
COMBAT_SPELL_VERTIGO    EQU     0001h
COMBAT_SPELL_CONFUSION  EQU     0002h
COMBAT_SPELL_MIND_STORM EQU     0008h
COMBAT_SPELL_SHATTER    EQU     0010h
COMBAT_SPELL_WEAKNESS   EQU     0020h
COMBAT_SPELL_WARP_MELEE EQU     0080h
COMBAT_SPELL_WARP_DEFENSE EQU     0100h
COMBAT_SPELL_WARP_RESISTANCE EQU     0200h
COMBAT_SPELL_MIND_TWIST EQU     0400h
COMBAT_SPELL_BLACK_SLEEP EQU     0040h
COMBAT_SPELL_HASTE      EQU     0800h
COMBAT_SPELL_WEB        EQU     1000h
COMBAT_SPELL_CREATURE_BINDING EQU     2000h
COMBAT_SPELL_POSSESSION EQU     4000h
COMBAT_ROAD_FIRST_STYLE EQU     0001h
COMBAT_ROAD_ISLAND_PICTURE EQU     0001h
COMBAT_ROAD_WEST_EAST   EQU     0002h
COMBAT_ROAD_NORTH_SOUTH EQU     0004h
COMBAT_ROAD_NORTH_WEST  EQU     0008h
COMBAT_ROAD_NORTH_EAST  EQU     0010h
COMBAT_ROAD_SOUTH_EAST  EQU     0020h
COMBAT_ROAD_SOUTH_WEST  EQU     0040h
COMBAT_ROAD_FLOATING_ISLAND EQU     0080h
AI_WALLS_CITY_WALLS     EQU     0001h
AI_WALLS_WALL_OF_FIRE   EQU     0002h
AI_WALLS_WALL_OF_DARKNESS EQU     0004h
LAIR_PRISONER           EQU     0001h
NODE_WARPED             EQU     0001h
NODE_GUARDIAN_SPIRIT    EQU     0002h
MUTATION_DEMON_SKIN     EQU     0004h
MUTATION_DEMON_WINGS    EQU     0008h
MUTATION_FIRE_BREATH    EQU     0010h
MUTATION_UNDEAD         EQU     0020h
MUTATION_STASIS_FIRST_TURN EQU     0040h
MUTATION_STASIS         EQU     0080h
ENCHANTMENT_IMMOLATION  EQU     0001h
ENCHANTMENT_GUARDIAN_WIND EQU     0002h
ENCHANTMENT_BERSERK     EQU     0004h
ENCHANTMENT_CLOAK_OF_FEAR EQU     0008h
ENCHANTMENT_BLACK_CHANNELS EQU     0010h
ENCHANTMENT_WRAITH_FORM EQU     0020h
ENCHANTMENT_REGENERATION EQU     0040h
ENCHANTMENT_PATH_FINDING EQU     0080h
ENCHANTMENT_WATER_WALKING EQU     0100h
ENCHANTMENT_RESIST_ELEMENTS EQU     0200h
ENCHANTMENT_ELEMENTAL_ARMOR EQU     0400h
ENCHANTMENT_STONE_SKIN  EQU     0800h
ENCHANTMENT_IRON_SKIN   EQU     1000h
ENCHANTMENT_ENDURANCE   EQU     2000h
ENCHANTMENT_SPELL_LOCK  EQU     4000h
ENCHANTMENT_INVISIBILITY EQU     8000h
ENCHANTMENT_WIND_WALKING EQU     00010000h
ENCHANTMENT_FLIGHT      EQU     00020000h
ENCHANTMENT_RESIST_MAGIC EQU     00040000h
ENCHANTMENT_MAGIC_IMMUNITY EQU     00080000h
ENCHANTMENT_FLAME_BLADE EQU     00100000h
ENCHANTMENT_ELDRITCH_WEAPON EQU     00200000h
ENCHANTMENT_TRUE_SIGHT  EQU     00400000h
ENCHANTMENT_HOLY_WEAPON EQU     00800000h
ENCHANTMENT_HEROISM     EQU     01000000h
ENCHANTMENT_BLESS       EQU     02000000h
ENCHANTMENT_LIONHEART   EQU     04000000h
ENCHANTMENT_GIANT_STRENGTH EQU     08000000h
ENCHANTMENT_PLANAR_TRAVEL EQU     10000000h
ENCHANTMENT_HOLY_ARMOR  EQU     20000000h
ENCHANTMENT_RIGHTEOUSNESS EQU     40000000h
ENCHANTMENT_INVULNERABILITY EQU     80000000h
HERO_LEADERSHIP         EQU     0001h
HERO_SUPER_LEADERSHIP   EQU     0002h
HERO_LEGENDARY          EQU     0008h
HERO_SUPER_LEGENDARY    EQU     0010h
HERO_BLADEMASTER        EQU     0040h
HERO_SUPER_BLADEMASTER  EQU     0080h
HERO_ARMSMASTER         EQU     0200h
HERO_SUPER_ARMSMASTER   EQU     0400h
HERO_CONSTITUTION       EQU     1000h
HERO_SUPER_CONSTITUTION EQU     2000h
HERO_MIGHT              EQU     8000h
HERO_SUPER_MIGHT        EQU     00010000h
HERO_ARCANE_POWER       EQU     00040000h
HERO_SUPER_ARCANE_POWER EQU     00080000h
HERO_SAGE               EQU     00200000h
HERO_SUPER_SAGE         EQU     00400000h
HERO_PRAYERMASTER       EQU     01000000h
HERO_SUPER_PRAYERMASTER EQU     02000000h
HERO_SUPER_AGILITY      EQU     04000000h
HERO_LUCKY              EQU     08000000h
HERO_CHARMED            EQU     10000000h
HERO_NOBLE              EQU     20000000h
HERO_FEMALE             EQU     40000000h
HERO_AGILITY            EQU     80000000h

Terrain_Move_Cost       STRUC
Terrain_Move_Cost_f_0   db      ?
Terrain_Move_Cost_walking_cost db      ?
Terrain_Move_Cost_forester_cost db      ?
Terrain_Move_Cost_mountaineer_cost db      ?
Terrain_Move_Cost_swimming_cost db      ?
Terrain_Move_Cost_sailing_cost db      ?
Terrain_Move_Cost       ENDS

Credits_Line            STRUC
Credits_Line_role       dw      ?
Credits_Line_name       dw      ?
Credits_Line            ENDS

Hero_Template           STRUC
Hero_Template_random_abilities dw      ?
Hero_Template_random_ability_kind dw      ?
Hero_Template_abilities dd      ?
Hero_Template_caster    dw      ?
Hero_Template_spell_1   dw      ?
Hero_Template_spell_2   dw      ?
Hero_Template_spell_3   dw      ?
Hero_Template_spell_4   dw      ?
Hero_Template           ENDS

Item_Power_Record       STRUC
Item_Power_Record_name  db      18 dup (?)
Item_Power_Record_item_types dw      ?
Item_Power_Record_cost  dw      ?
Item_Power_Record_group db      ?
Item_Power_Record_realm db      ?
Item_Power_Record_spell_books db      ?
Item_Power_Record_pad19 db      ?
Item_Power_Record_power_bit dd      ?
Item_Power_Record       ENDS

Item_Data               STRUC
Item_Data_name          db      30 dup (?)
Item_Data_picture       dw      ?
Item_Data_slot          db      ?
Item_Data_type          db      ?
Item_Data_cost          dw      ?
Item_Data_attack        db      ?
Item_Data_to_hit        db      ?
Item_Data_defense       db      ?
Item_Data_movement      db      ?
Item_Data_resistance    db      ?
Item_Data_spell_skill   db      ?
Item_Data_spell_save    db      ?
Item_Data_spell         db      ?
Item_Data_charges       db      ?
Item_Data_pad2D         db      ?
Item_Data_powers        dd      ?
Item_Data_required_spell_books db      5 dup (?)
Item_Data_artifact      db      ?
Item_Data               ENDS

Spelldat_Record         STRUC
Spelldat_Record_name    db      24 dup (?)
Spelldat_Record_eligibility db      ?
Spelldat_Record_pad19   db      ?
Spelldat_Record_cost    dw      ?
Spelldat_Record_pad1C   db      8 dup (?)
Spelldat_Record         ENDS

Preset_Wizard           STRUC
Preset_Wizard_name      db      10 dup (?)
Preset_Wizard_spell_books dw      5 dup (?)
Preset_Wizard_retort    dw      ?
Preset_Wizard           ENDS

Mouse_Region            STRUC
Mouse_Region_cursor     dw      ?
Mouse_Region_hotspot    dw      ?
Mouse_Region_x1         dw      ?
Mouse_Region_y1         dw      ?
Mouse_Region_x2         dw      ?
Mouse_Region_y2         dw      ?
Mouse_Region            ENDS

Unit_Type               STRUC
Unit_Type_name          dw      ?
Unit_Type_melee         db      ?
Unit_Type_range         db      ?
Unit_Type_ranged_attack_type db      ?
Unit_Type_pad5          db      ?
Unit_Type_to_hit        db      ?
Unit_Type_defense       db      ?
Unit_Type_resistance    db      ?
Unit_Type_movement      db      ?
Unit_Type_cost          dw      ?
Unit_Type_upkeep        db      ?
Unit_Type_race          db      ?
Unit_Type_building_1_or_portrait db      ?
Unit_Type_building_2_or_slots db      ?
Unit_Type_picture       dw      ?
Unit_Type_hit_points    db      ?
Unit_Type_scouting      db      ?
Unit_Type_transport_capacity db      ?
Unit_Type_figures       db      ?
Unit_Type_construction  db      ?
Unit_Type_ability_strength db      ?
Unit_Type_movement_flags db      ?
Unit_Type_pad19         db      ?
Unit_Type_immunities    dw      ?
Unit_Type_spell_abilities db      ?
Unit_Type_pad1D         db      ?
Unit_Type_abilities     dw      ?
Unit_Type_attack_flags  dw      ?
Unit_Type_sounds        db      ?
Unit_Type_pad23         db      ?
Unit_Type               ENDS

Unit_Ability            STRUC
Unit_Ability_name       dw      ?
Unit_Ability_flag       dw      ?
Unit_Ability_picture    db      ?
Unit_Ability_pad5       db      ?
Unit_Ability_help_entry dw      ?
Unit_Ability            ENDS

Hero_Ability            STRUC
Hero_Ability_flag       dd      ?
Hero_Ability_picture    db      ?
Hero_Ability_pad5       db      ?
Hero_Ability_help_entry dw      ?
Hero_Ability            ENDS

Ranged_Attack_Ability   STRUC
Ranged_Attack_Ability_name dw      ?
Ranged_Attack_Ability_ranged_attack_type db      ?
Ranged_Attack_Ability_picture db      ?
Ranged_Attack_Ability_help_entry dw      ?
Ranged_Attack_Ability   ENDS

Chaos_Channel_Ability   STRUC
Chaos_Channel_Ability_name dw      ?
Chaos_Channel_Ability_flag db      ?
Chaos_Channel_Ability_picture db      ?
Chaos_Channel_Ability_help_entry dw      ?
Chaos_Channel_Ability   ENDS

Unit_Spell              STRUC
Unit_Spell_name         dw      ?
Unit_Spell_flag         dd      ?
Unit_Spell_picture      db      ?
Unit_Spell_pad7         db      ?
Unit_Spell_help_entry   dw      ?
Unit_Spell              ENDS

Ability_List            STRUC
Ability_List_names      db      1200 dup (?)
Ability_List_enchantments dd      40 dup (?)
Ability_List_pictures   dw      40 dup (?)
Ability_List_help_entries dw      40 dup (?)
Ability_List            ENDS

Picture_Header          STRUC
Picture_Header_width    dw      ?
Picture_Header_height   dw      ?
Picture_Header_next_frame dw      ?
Picture_Header_num_frames dw      ?
Picture_Header_loop_frame dw      ?
Picture_Header_emm_handle db      ?
Picture_Header_emm_page db      ?
Picture_Header_emm_offset dw      ?
Picture_Header_palette_offset dw      ?
Picture_Header_full_frames db      ?
Picture_Header_remap_colors db      ?
Picture_Header          ENDS

Enemy_Group             STRUC
Enemy_Group_x           db      ?
Enemy_Group_y           db      ?
Enemy_Group_plane       db      ?
Enemy_Group_landmass    db      ?
Enemy_Group_strength    dw      ?
Enemy_Group             ENDS

Ai_Group                STRUC
Ai_Group_x              db      ?
Ai_Group_y              db      ?
Ai_Group_plane          db      ?
Ai_Group_flags          db      ?
Ai_Group_strength       dw      ?
Ai_Group_transport_room db      ?
Ai_Group_num_units      db      ?
Ai_Group_landmass       db      ?
Ai_Group_group_order    db      ?
Ai_Group                ENDS

Spell_Data              STRUC
Spell_Data_pad0         db      19 dup (?)
Spell_Data_ai_group     db      ?
Spell_Data_pad14        db      ?
Spell_Data_type         db      ?
Spell_Data_section      db      ?
Spell_Data_realm        db      ?
Spell_Data_eligibility  db      ?
Spell_Data_pad19        db      ?
Spell_Data_cost         dw      ?
Spell_Data_research_cost dw      ?
Spell_Data_sound        db      ?
Spell_Data_pad1F        db      ?
                        UNION
Spell_Data_effect_l     dd      ?
Spell_Data_effect_w     dw      ?
Spell_Data_effect_b     db      ?
                        STRUC
Spell_Data_effect_s_strength db      ?
Spell_Data_effect_s_immunity_flags db      ?
Spell_Data_effect_s_attack_flags dw      ?
                        ENDS
                        ENDS
Spell_Data              ENDS

Item_Record             STRUC
Item_Record_pad0        db      30 dup (?)
Item_Record_picture     dw      ?
Item_Record_slot        db      ?
Item_Record_type        db      ?
Item_Record_cost        dw      ?
Item_Record_attack      db      ?
Item_Record_to_hit      db      ?
Item_Record_defense     db      ?
Item_Record_movement    db      ?
Item_Record_resistance  db      ?
Item_Record_spell_skill db      ?
Item_Record_spell_save  db      ?
Item_Record_spell       db      ?
Item_Record_charges     db      ?
Item_Record_pad2D       db      ?
Item_Record_powers      dd      ?
Item_Record             ENDS

Battle_Unit             STRUC
Battle_Unit_melee       db      ?
Battle_Unit_range       db      ?
Battle_Unit_ranged_attack_type db      ?
Battle_Unit_ammo        db      ?
Battle_Unit_to_hit      db      ?
Battle_Unit_defense     db      ?
Battle_Unit_resistance  db      ?
Battle_Unit_moves       db      ?
Battle_Unit_cost        dw      ?
Battle_Unit_upkeep      db      ?
Battle_Unit_race        db      ?
Battle_Unit_portrait    db      ?
Battle_Unit_figures     db      ?
Battle_Unit_figure_pictures_idx dw      ?
Battle_Unit_hit_points  db      ?
Battle_Unit_scouting    db      ?
Battle_Unit_transport_capacity db      ?
Battle_Unit_max_figures db      ?
Battle_Unit_construction db      ?
Battle_Unit_ability_strength db      ?
Battle_Unit_movement_flags db      ?
Battle_Unit_pad17       db      ?
Battle_Unit_immunities  dw      ?
Battle_Unit_spell_abilities db      ?
Battle_Unit_pad1B       db      ?
Battle_Unit_abilities   dw      ?
Battle_Unit_attack_flags dw      ?
Battle_Unit_pad20       db      2 dup (?)
Battle_Unit_combat_spells dw      ?
Battle_Unit_melee_to_hit db      ?
Battle_Unit_ranged_to_hit db      ?
Battle_Unit_to_block    db      ?
Battle_Unit_weapon_quality db      ?
Battle_Unit_melee_attack_flags dw      ?
Battle_Unit_ranged_attack_flags dw      ?
Battle_Unit_item_enchantments dd      ?
Battle_Unit_unit_idx    dw      ?
Battle_Unit_extra_hit_points db      ?
Battle_Unit_web_hit_points db      ?
Battle_Unit_status      db      ?
Battle_Unit_owner       db      ?
Battle_Unit_damage      db      3 dup (?)
Battle_Unit_front_figure_damage db      ?
Battle_Unit_combat_enchantments dd      ?
Battle_Unit_times_attacked db      ?
Battle_Unit_caster      db      ?
Battle_Unit_mana        db      ?
Battle_Unit_charges     db      ?
Battle_Unit_poison_strength db      ?
Battle_Unit_target_idx  db      ?
Battle_Unit_x           dw      ?
Battle_Unit_y           dw      ?
Battle_Unit_facing_x    dw      ?
Battle_Unit_facing_y    dw      ?
Battle_Unit_move_step   dw      ?
Battle_Unit_figures_hit dw      ?
Battle_Unit_enchantment_outline dw      ?
Battle_Unit_moving      dw      ?
Battle_Unit_action      dw      ?
Battle_Unit_confusion   db      ?
Battle_Unit_pad57       db      ?
Battle_Unit_hit_severity dw      ?
Battle_Unit_unused_5A   dw      ?
Battle_Unit_always_animated dw      ?
Battle_Unit_melee_animation dw      ?
Battle_Unit_picture_effect dw      ?
Battle_Unit_animated_moving dw      ?
Battle_Unit_melee_bonus db      ?
Battle_Unit_range_bonus db      ?
Battle_Unit_defense_bonus db      ?
Battle_Unit_resistance_bonus db      ?
Battle_Unit_hit_points_bonus db      ?
Battle_Unit_melee_penalty db      ?
Battle_Unit_range_penalty db      ?
Battle_Unit_defense_penalty db      ?
Battle_Unit_resistance_penalty db      ?
Battle_Unit_pad6D       db      ?
Battle_Unit             ENDS

Combat_Map              STRUC
Combat_Map_tiles        dw      462 dup (?)
Combat_Map_terrain      db      462 dup (?)
Combat_Map_roads        db      462 dup (?)
Combat_Map_walking_costs db      462 dup (?)
Combat_Map_flying_costs db      462 dup (?)
Combat_Map_unused_walking_costs db      462 dup (?)
Combat_Map_sailing_costs db      462 dup (?)
Combat_Map_num_decorations dw      ?
Combat_Map_decoration_x dw      100 dup (?)
Combat_Map_decoration_y dw      100 dup (?)
Combat_Map_decoration_kinds dw      100 dup (?)
Combat_Map_num_features dw      ?
Combat_Map_feature_x    dw      100 dup (?)
Combat_Map_feature_y    dw      100 dup (?)
Combat_Map_feature_pictures dw      100 dup (?)
Combat_Map_mud          db      462 dup (?)
Combat_Map_structure    dw      ?
Combat_Map_num_houses   dw      ?
Combat_Map_house_x      dw      16 dup (?)
Combat_Map_house_y      dw      16 dup (?)
Combat_Map_house_pictures dw      16 dup (?)
Combat_Map_city_walls   dw      ?
Combat_Map_wall_sections dw      16 dup (?)
Combat_Map_wall_of_fire dw      ?
Combat_Map_wall_of_darkness dw      ?
Combat_Map_plane        dw      ?
Combat_Map_city_enchantments db      26 dup (?)
Combat_Map_pad1598      db      96 dup (?)
Combat_Map              ENDS

Destroyed_Building      STRUC
Destroyed_Building_city db      ?
Destroyed_Building_pad1 db      ?
Destroyed_Building_building dw      ?
Destroyed_Building      ENDS

Disbanded_Unit          STRUC
Disbanded_Unit_unit_type dw      ?
Disbanded_Unit_reason   db      ?
Disbanded_Unit_pad3     db      ?
Disbanded_Unit          ENDS

Killed_Unit             STRUC
Killed_Unit_unit_type   dw      ?
Killed_Unit_city        db      ?
Killed_Unit_spell       db      ?
Killed_Unit             ENDS

Race_Type               STRUC
Race_Type_name          dw      ?
Race_Type_num_forbidden_buildings dw      ?
Race_Type_forbidden_buildings dw      7 dup (?)
Race_Type_outpost_growth dw      ?
Race_Type_population_growth dw      ?
Race_Type_house_type    dw      ?
Race_Type               ENDS

City_Data               STRUC
City_Data_name          db      14 dup (?)
City_Data_race          db      ?
City_Data_x             db      ?
City_Data_y             db      ?
City_Data_plane         db      ?
City_Data_owner         db      ?
City_Data_size          db      ?
City_Data_population    db      ?
City_Data_farmers       db      ?
City_Data_sold_building db      ?
City_Data_pad17         db      ?
City_Data_population_tens dw      ?
City_Data_known_to_wizards db      ?
City_Data_pad1B         db      ?
City_Data_producing     dw      ?
City_Data_num_buildings db      ?
City_Data_buildings     db      36 dup (?)
City_Data_city_spells   db      26 dup (?)
City_Data_production    db      ?
City_Data_production_accumulated dw      ?
City_Data_gold          db      ?
City_Data_maintenance   db      ?
City_Data_power         db      ?
City_Data_research      db      ?
City_Data_food          db      ?
City_Data_road_connections db      13 dup (?)
City_Data               ENDS

Path_Map                STRUC
Path_Map_move_cost      db      2400 dup (?)
Path_Map_pad960         db      2400 dup (?)
Path_Map_prev_square    dw      2400 dup (?)
Path_Map                ENDS

Lair_Site               STRUC
Lair_Site_x             db      ?
Lair_Site_y             db      ?
Lair_Site_plane         db      ?
Lair_Site_active        db      ?
Lair_Site_type          db      ?
Lair_Site_guard1_unit_type db      ?
Lair_Site_guard1_count  db      ?
Lair_Site_guard2_unit_type db      ?
Lair_Site_guard2_count  db      ?
Lair_Site_pad9          db      ?
Lair_Site_gold          dw      ?
Lair_Site_mana          dw      ?
Lair_Site_spell_or_special db      ?
Lair_Site_flags         db      ?
Lair_Site_num_items     db      ?
Lair_Site_pad11         db      ?
Lair_Site_item_value_1  dw      ?
Lair_Site_item_value_2  dw      ?
Lair_Site_item_value_3  dw      ?
Lair_Site               ENDS

Tower_Site              STRUC
Tower_Site_x            db      ?
Tower_Site_y            db      ?
Tower_Site_owner        db      ?
Tower_Site_pad3         db      ?
Tower_Site              ENDS

Fortress_Site           STRUC
Fortress_Site_x         db      ?
Fortress_Site_y         db      ?
Fortress_Site_plane     db      ?
Fortress_Site_active    db      ?
Fortress_Site           ENDS

Magic_Node              STRUC
Magic_Node_x            db      ?
Magic_Node_y            db      ?
Magic_Node_plane        db      ?
Magic_Node_owner        db      ?
Magic_Node_power        db      ?
Magic_Node_aura_x       db      20 dup (?)
Magic_Node_aura_y       db      20 dup (?)
Magic_Node_type         db      ?
Magic_Node_flags        db      ?
Magic_Node_pad2F        db      ?
Magic_Node              ENDS

Overland_Unit           STRUC
Overland_Unit_x         db      ?
Overland_Unit_y         db      ?
Overland_Unit_plane     db      ?
Overland_Unit_owner     db      ?
Overland_Unit_movement  db      ?
Overland_Unit_unit_type db      ?
Overland_Unit_hero_idx  db      ?
Overland_Unit_finished  db      ?
Overland_Unit_moves     db      ?
Overland_Unit_dest_x    db      ?
Overland_Unit_dest_y    db      ?
Overland_Unit_order     db      ?
Overland_Unit_level     db      ?
Overland_Unit_padD      db      ?
Overland_Unit_experience dw      ?
Overland_Unit_move_blocked db      ?
Overland_Unit_damage    db      ?
Overland_Unit_draw_priority db      ?
Overland_Unit_pad13     db      ?
Overland_Unit_in_tower  dw      ?
Overland_Unit_scouting  db      ?
Overland_Unit_mutations db      ?
Overland_Unit_enchantments dd      ?
Overland_Unit_road_turns_left db      ?
Overland_Unit_road_from_x db      ?
Overland_Unit_road_from_y db      ?
Overland_Unit_pad1F     db      ?
Overland_Unit           ENDS

Player_Hero             STRUC
Player_Hero_pad0        db      14 dup (?)
Player_Hero_experience  dw      ?
Player_Hero             ENDS

Hero_Stats              STRUC
Hero_Stats_level        dw      ?
Hero_Stats_abilities    dd      ?
Hero_Stats_caster       db      ?
Hero_Stats_spells       db      4 dup (?)
Hero_Stats_padB         db      ?
Hero_Stats              ENDS

Wizard_Hero             STRUC
Wizard_Hero_unit_idx    dw      ?
Wizard_Hero_name        db      14 dup (?)
Wizard_Hero_items       dw      3 dup (?)
Wizard_Hero_item_slots  dw      3 dup (?)
Wizard_Hero             ENDS

Wizard_Record           STRUC
Wizard_Record_portrait  db      ?
Wizard_Record_name      db      20 dup (?)
Wizard_Record_capital_race db      ?
Wizard_Record_banner    db      ?
Wizard_Record_pad17     db      ?
Wizard_Record_personality dw      ?
Wizard_Record_objective dw      ?
Wizard_Record_pad1C     db      6 dup (?)
Wizard_Record_spell_of_mastery_research dw      ?
Wizard_Record_fame      dw      ?
Wizard_Record_power     dw      ?
Wizard_Record_volcanoes dw      ?
Wizard_Record_research_percent db      ?
Wizard_Record_mana_percent db      ?
Wizard_Record_skill_percent db      ?
Wizard_Record_pad2D     db      ?
Wizard_Record_summoning_circle_x dw      ?
Wizard_Record_summoning_circle_y dw      ?
Wizard_Record_summoning_circle_plane dw      ?
Wizard_Record_research_spells dw      8 dup (?)
Wizard_Record_pad44     db      4 dup (?)
Wizard_Record_average_unit_cost dw      ?
Wizard_Record_pad4A     db      2 dup (?)
Wizard_Record_combat_skill_left dw      ?
Wizard_Record_casting_cost_left dw      ?
Wizard_Record_casting_cost dw      ?
Wizard_Record_casting_spell dw      ?
Wizard_Record_skill_left dw      ?
Wizard_Record_skill     dw      ?
Wizard_Record_tax_rate  dw      ?
Wizard_Record_spell_books dw      5 dup (?)
Wizard_Record_alchemy   db      ?
Wizard_Record_warlord   db      ?
Wizard_Record_chaos_mastery db      ?
Wizard_Record_nature_mastery db      ?
Wizard_Record_sorcery_mastery db      ?
Wizard_Record_infernal_power db      ?
Wizard_Record_divine_power db      ?
Wizard_Record_sage_master db      ?
Wizard_Record_channeler db      ?
Wizard_Record_myrran    db      ?
Wizard_Record_archmage  db      ?
Wizard_Record_mana_focusing db      ?
Wizard_Record_node_mastery db      ?
Wizard_Record_famous    db      ?
Wizard_Record_runemaster db      ?
Wizard_Record_conjurer  db      ?
Wizard_Record_charismatic db      ?
Wizard_Record_artificer db      ?
Wizard_Record_heroes    Wizard_Hero 6 dup (<>)
Wizard_Record_pad11E    db      2 dup (?)
Wizard_Record_vault_items dw      4 dup (?)
Wizard_Record_contacted db      6 dup (?)
Wizard_Record_treaty_interest dw      6 dup (?)
Wizard_Record_peace_interest dw      6 dup (?)
Wizard_Record_exchange_interest dw      6 dup (?)
Wizard_Record_relations db      6 dup (?)
Wizard_Record_treaty    db      6 dup (?)
Wizard_Record_diplomacy_reaction dw      6 dup (?)
Wizard_Record_diplomacy_message db      6 dup (?)
Wizard_Record_diplomacy_subject dw      6 dup (?)
Wizard_Record_diplomacy_city db      6 dup (?)
Wizard_Record_base_relations db      6 dup (?)
Wizard_Record_greeting_state db      6 dup (?)
Wizard_Record_broken_treaty db      6 dup (?)
Wizard_Record_proposed_enemy dw      6 dup (?)
Wizard_Record_hidden_relations db      6 dup (?)
Wizard_Record_break_alliance_target db      6 dup (?)
Wizard_Record_reply_message db      6 dup (?)
Wizard_Record_tribute_spell dw      6 dup (?)
Wizard_Record_incentive_spell db      6 dup (?)
Wizard_Record_exchange_spell_wanted dw      6 dup (?)
Wizard_Record_exchange_spells dw      36 dup (?)
Wizard_Record_num_exchange_spells db      6 dup (?)
Wizard_Record_incentive_gold dw      6 dup (?)
Wizard_Record_war_request_target db      6 dup (?)
Wizard_Record_pad230    db      12 dup (?)
Wizard_Record_proposed_gold dw      6 dup (?)
Wizard_Record_pending_proposal db      6 dup (?)
Wizard_Record_threats   db      6 dup (?)
Wizard_Record_border_warnings db      6 dup (?)
Wizard_Record_research_left dw      ?
Wizard_Record_mana      dw      ?
Wizard_Record_skill_points dd      ?
Wizard_Record_researching_spell dw      ?
Wizard_Record_spell_status db      240 dup (?)
Wizard_Record_banished_wizards db      2 dup (?)
Wizard_Record_gold      dw      ?
Wizard_Record_pad358    db      2 dup (?)
Wizard_Record_astrologer_magic_power dw      ?
Wizard_Record_astrologer_spell_research dw      ?
Wizard_Record_astrologer_army_strength dw      ?
Wizard_Record_population_rating dw      ?
Wizard_Record_historian db      288 dup (?)
Wizard_Record_enchantments db      24 dup (?)
Wizard_Record_ai_mode   dw      ?
Wizard_Record_pad49C    db      2 dup (?)
Wizard_Record_hostility dw      6 dup (?)
Wizard_Record_hostility_timer dw      ?
Wizard_Record_ai_mode_timer dw      ?
Wizard_Record_power_distribution_timer dw      ?
Wizard_Record_peace_turns db      6 dup (?)
Wizard_Record_unused_4B6 dw      ?
Wizard_Record_unused_4B8 dw      ?
Wizard_Record_target_wizard_idx dw      ?
Wizard_Record_unused_4BC dw      ?
Wizard_Record_pad4BE    db      6 dup (?)
Wizard_Record_primary_realm dw      ?
Wizard_Record_secondary_realm dw      ?
Wizard_Record           ENDS

Random_Events           STRUC
Random_Events_last_event_turn dw      ?
Random_Events_meteor_status dw      ?
Random_Events_meteor_player dw      ?
Random_Events_meteor_city dw      ?
Random_Events_gift_status dw      ?
Random_Events_gift_player dw      ?
Random_Events_gift_item dw      ?
Random_Events_disjunction_status dw      ?
Random_Events_marriage_status dw      ?
Random_Events_marriage_player dw      ?
Random_Events_marriage_city dw      ?
Random_Events_marriage_player_city dw      ?
Random_Events_earthquake_status dw      ?
Random_Events_earthquake_player dw      ?
Random_Events_earthquake_city dw      ?
Random_Events_pirates_status dw      ?
Random_Events_pirates_player dw      ?
Random_Events_pirates_gold dw      ?
Random_Events_plague_status dw      ?
Random_Events_plague_player dw      ?
Random_Events_plague_city dw      ?
Random_Events_plague_duration dw      ?
Random_Events_rebellion_status dw      ?
Random_Events_rebellion_player dw      ?
Random_Events_rebellion_city dw      ?
Random_Events_donation_status dw      ?
Random_Events_donation_player dw      ?
Random_Events_donation_gold dw      ?
Random_Events_depletion_status dw      ?
Random_Events_depletion_player dw      ?
Random_Events_depletion_city dw      ?
Random_Events_new_mine_status dw      ?
Random_Events_new_mine_city dw      ?
Random_Events_new_mine_player dw      ?
Random_Events_population_boom_status dw      ?
Random_Events_population_boom_city dw      ?
Random_Events_population_boom_player dw      ?
Random_Events_population_boom_duration dw      ?
Random_Events_good_moon_status dw      ?
Random_Events_good_moon_duration dw      ?
Random_Events_bad_moon_status dw      ?
Random_Events_bad_moon_duration dw      ?
Random_Events_red_conjunction_status dw      ?
Random_Events_red_conjunction_duration dw      ?
Random_Events_green_conjunction_status dw      ?
Random_Events_green_conjunction_duration dw      ?
Random_Events_blue_conjunction_status dw      ?
Random_Events_blue_conjunction_duration dw      ?
Random_Events_mana_short_status dw      ?
Random_Events_mana_short_duration dw      ?
Random_Events           ENDS

Spell_Book_Page         STRUC
Spell_Book_Page_title   db      16 dup (?)
Spell_Book_Page_spells  dw      6 dup (?)
Spell_Book_Page_num_spells db      ?
Spell_Book_Page_pad1D   db      ?
Spell_Book_Page         ENDS

Combat_Effect           STRUC
Combat_Effect_picture   dw      ?
Combat_Effect_help_entry dw      ?
Combat_Effect_name      db      26 dup (?)
Combat_Effect           ENDS

Building_Type           STRUC
Building_Type_pad0      db      20 dup (?)
Building_Type_building_1_or_terrain dw      ?
Building_Type_building_2 dw      ?
Building_Type_replaces  dw      ?
Building_Type_pad1A     db      6 dup (?)
Building_Type_maintenance dw      ?
Building_Type_pad22     db      6 dup (?)
Building_Type_unused_28 dw      ?
Building_Type_pad2A     db      2 dup (?)
Building_Type_cost      dw      ?
Building_Type_pad2E     db      2 dup (?)
Building_Type_shape     dw      ?
Building_Type_category  dw      ?
Building_Type           ENDS

City_View_Area          STRUC
City_View_Area_building dw      ?
City_View_Area_x1       dw      ?
City_View_Area_y1       dw      ?
City_View_Area_x2       dw      ?
City_View_Area_y2       dw      ?
City_View_Area_label_x  dw      ?
City_View_Area_label_y  dw      ?
City_View_Area          ENDS

Production_Report       STRUC
Production_Report_city  db      ?
Production_Report_pad1  db      ?
Production_Report_producing dw      ?
Production_Report       ENDS

Help_Region             STRUC
Help_Region_help_entry  dw      ?
Help_Region_x1          dw      ?
Help_Region_y1          dw      ?
Help_Region_x2          dw      ?
Help_Region_y2          dw      ?
Help_Region             ENDS

Combat_Vortex           STRUC
Combat_Vortex_x         dw      ?
Combat_Vortex_y         dw      ?
Combat_Vortex_prev_x    dw      ?
Combat_Vortex_prev_y    dw      ?
Combat_Vortex_move_frame dw      ?
Combat_Vortex_owner     dw      ?
Combat_Vortex           ENDS

Combat_Missile          STRUC
Combat_Missile_start_x  dw      ?
Combat_Missile_start_y  dw      ?
Combat_Missile_target_x dw      ?
Combat_Missile_target_y dw      ?
Combat_Missile_picture  dw      ?
Combat_Missile_progress dw      ?
Combat_Missile_facing   dw      ?
Combat_Missile          ENDS

Combat_Draw_Entry       STRUC
Combat_Draw_Entry_x     dw      ?
Combat_Draw_Entry_y     dw      ?
Combat_Draw_Entry_picture dw      ?
Combat_Draw_Entry_frame dw      ?
Combat_Draw_Entry_anchor_y dw      ?
Combat_Draw_Entry_anchor_x dw      ?
Combat_Draw_Entry_kind  dw      ?
Combat_Draw_Entry_owner dw      ?
Combat_Draw_Entry_facing dw      ?
Combat_Draw_Entry_enchantment_outline dw      ?
Combat_Draw_Entry_moving dw      ?
Combat_Draw_Entry_hit_frame dw      ?
Combat_Draw_Entry_hit_severity dw      ?
Combat_Draw_Entry_sort_key dd      ?
Combat_Draw_Entry       ENDS

Control                 STRUC
Control_x1              dw      ?
Control_y1              dw      ?
Control_x2              dw      ?
Control_y2              dw      ?
Control_type            dw      ?
Control_help_entry      dw      ?
Control_font            dw      ?
Control_color_set       dw      ?
Control_highlight_mode  dw      ?
Control_enabled         dw      ?
Control_color_set_2     dw      ?
                        UNION
                        STRUC
Control_u_button_label  dw      ?
Control_u_button_value  dw      ?
Control_u_button_variable dw      ?
Control_u_button_full_frames dw      ?
Control_u_button_unused dw      ?
Control_u_button_picture dw      ?
                        ENDS
                        STRUC
Control_u_text_entry_text dw      ?
Control_u_text_entry_unused dw      ?
Control_u_text_entry_background dw      ?
Control_u_text_entry_right_align dw      ?
Control_u_text_entry_cursor_style dw      ?
Control_u_text_entry_max_len dw      ?
Control_u_text_entry_cursor_colors dw      ?
                        ENDS
                        STRUC
Control_u_picture_area_unused dw      5 dup (?)
Control_u_picture_area_picture dw      ?
                        ENDS
                        STRUC
Control_u_slider_min_value dw      ?
Control_u_slider_max_value dw      ?
Control_u_slider_value_seg dw      ?
Control_u_slider_range_min dw      ?
Control_u_slider_range_max dw      ?
Control_u_slider_vertical dw      ?
Control_u_slider_value  dw      ?
                        ENDS
                        STRUC
Control_u_key_string_keys dw      ?
Control_u_key_string_typed dw      ?
Control_u_key_string_length dw      ?
                        ENDS
                        STRUC
Control_u_set_value_return_value dw      ?
Control_u_set_value_value dw      ?
Control_u_set_value_variable dw      ?
                        ENDS
                        STRUC
Control_u_list_entry_text dw      ?
Control_u_list_entry_value dw      ?
Control_u_list_entry_selection dw      ?
Control_u_list_entry_highlight_arg1 dw      ?
Control_u_list_entry_highlight_arg2 dw      ?
Control_u_list_entry_highlight_arg3 dw      ?
Control_u_list_entry_highlight_arg4 dw      ?
                        ENDS
                        STRUC
Control_u_text_field_text dw      ?
Control_u_text_field_active_picture dw      ?
Control_u_text_field_background dw      ?
Control_u_text_field_unused dw      2 dup (?)
Control_u_text_field_max_len dw      ?
Control_u_text_field_font_style dw      ?
                        ENDS
                        STRUC
Control_u_grid_unused   dw      ?
Control_u_grid_cell_width dw      ?
Control_u_grid_cell_height dw      ?
Control_u_grid_col      dw      ?
Control_u_grid_row      dw      ?
                        ENDS
                        ENDS
Control_hotkey          db      ?
Control_pad25           db      1 dup (?)
Control                 ENDS

Emm_Handle              STRUC
Emm_Handle_name         db      9 dup (?)
Emm_Handle_reserved     db      ?
Emm_Handle_handle       dw      ?
Emm_Handle              ENDS

Magic_Exe_Race_Type     STRUC
Magic_Exe_Race_Type_name dw      ?
Magic_Exe_Race_Type_num_forbidden_buildings dw      ?
Magic_Exe_Race_Type_forbidden_buildings dw      10 dup (?)
Magic_Exe_Race_Type     ENDS

Item_Power              STRUC
Item_Power_name         dw      ?
Item_Power_description  dw      ?
Item_Power_power_bit    dd      ?
Item_Power              ENDS

Ai_Landmass_Plan        STRUC
Ai_Landmass_Plan_target_x db      60 dup (?)
Ai_Landmass_Plan_target_y db      60 dup (?)
Ai_Landmass_Plan_status db      780 dup (?)
Ai_Landmass_Plan        ENDS

Path_Cache_Entry        STRUC
Path_Cache_Entry_start_x dw      ?
Path_Cache_Entry_start_y dw      ?
Path_Cache_Entry_dest_x dw      ?
Path_Cache_Entry_dest_y dw      ?
Path_Cache_Entry_plane  dw      ?
Path_Cache_Entry_num_steps dw      ?
Path_Cache_Entry_step_x db      35 dup (?)
Path_Cache_Entry_step_y db      35 dup (?)
Path_Cache_Entry_step_move_cost db      35 dup (?)
                        db      ?
Path_Cache_Entry        ENDS

Defeat_Frame            STRUC
Defeat_Frame_x          dw      ?
Defeat_Frame_y          dw      ?
Defeat_Frame_angle      dw      ?
Defeat_Frame_scale      db      ?
Defeat_Frame_pad7       db      ?
Defeat_Frame            ENDS

Group_Unit              STRUC
Group_Unit_unit         dw      ?
Group_Unit_selected     dw      ?
Group_Unit              ENDS

Help_Record             STRUC
Help_Record_title       db      30 dup (?)
Help_Record_picture_lbx db      14 dup (?)
Help_Record_picture_entry dw      ?
Help_Record_next_record dw      ?
Help_Record_text        db      1000 dup (?)
Help_Record             ENDS

Starting_Spells         STRUC
Starting_Spells_nature_common_spells dw      10 dup (?)
Starting_Spells_nature_uncommon_rare_spells dw      3 dup (?)
Starting_Spells_sorcery_common_spells dw      10 dup (?)
Starting_Spells_sorcery_uncommon_rare_spells dw      3 dup (?)
Starting_Spells_chaos_common_spells dw      10 dup (?)
Starting_Spells_chaos_uncommon_rare_spells dw      3 dup (?)
Starting_Spells_life_common_spells dw      10 dup (?)
Starting_Spells_life_uncommon_rare_spells dw      3 dup (?)
Starting_Spells_death_common_spells dw      10 dup (?)
Starting_Spells_death_uncommon_rare_spells dw      3 dup (?)
Starting_Spells         ENDS

Timbre_Entry            STRUC
Timbre_Entry_patch      db      ?
Timbre_Entry_bank       db      ?
Timbre_Entry_offset     dd      ?
Timbre_Entry            ENDS

Driver_Description      STRUC
Driver_Description_api_version dw      ?
Driver_Description_driver_type dw      ?
Driver_Description_data_suffix db      8 dup (?)
Driver_Description_io_port dw      ?
Driver_Description_irq  dw      ?
Driver_Description_dma_channel dw      ?
Driver_Description_drq  dw      ?
Driver_Description      ENDS

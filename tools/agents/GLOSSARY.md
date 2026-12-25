# Glossary

Master of Magic's terms as the game spells them, in its strings and its LBX records, with
MoMwiki's word noted where it differs. Names in the source follow it (AGENTS.md: Names).

**Identifier form.** Each word of the term begins with a capital, and the words are joined by `_`;
apostrophes go, a hyphen joins like a space, and an acronym stays in capitals: Nature's Eye
is `Natures_Eye`, Demi-God `Demi_God`, LBX `LBX`. It is Simtex's own form: the game's
messages name `Allocate_Space()` and `Allocate_Next_Block()`.

- Routines and record types (`struct`) use the form as it stands: `Cast_Natures_Eye`,
  `struct Unit`.
- Variables and record fields use it in lower case: `natures_eye`, `hit_points`, `lbx`.
- `#define` and `enum` constants use it in upper case after the prefix their section gives:
  `SPELL_NATURES_EYE`, `UNIT_SKY_DRAKE`. The prefix tells apart a term found in two lists, such
  as Sky Drake the spell and the unit.
- The game's terms are written out in full. Only generic words take a C programmer's usual short
  forms (`num`, `max`, `cur`, `idx`, `ptr`, `len`, `buf`).
- Where the game spells one thing two ways, the identifier follows the thing's own record (a
  spell's SPELLDAT.LBX name, a unit's name in the unit table) and the other spelling is noted;
  a misspelt record is corrected and noted.
- A term with no game string takes MoMwiki's word, marked as such.

## The world

Constants: `PLANE_`, `MAP_` (a plane's size), `TERRAIN_`, `TERRAIN_CLASS_` (how tiles fit together), `SPECIAL_`, `LAIR_`, `NODE_`, `SURVEY_` (what the Surveyor names), `SITE_PROBLEM_` (why no city can be built), `SQUARE_` (a square's flags), `EXPLORED_` (the explored corners of a square), `NEIGHBOR_` and `SIDE_` (a square's neighbors and sides), `DIRECTION_` (a step's), `GUARDED_` (kinds of guarded site), `ROAD_`, `PATH_` and `BLOCK_` (the map's path blocks).

| Term | Identifier | Note |
|---|---|---|
| Plane | `Plane` | Arcanus or Myrror |
| Arcanus | `Arcanus` |  |
| Myrror | `Myrror` |  |
| Turn | `Turn` | one month of overland play |
| Year | `Year` |  |
| Overland | `Overland` | the world map and its turns, as against combat |
| Square | `Square` | one tile of a plane's map (MoMwiki: tile) |
| Ocean | `Ocean` |  |
| Shore | `Shore` |  |
| Grasslands | `Grasslands` |  |
| Forest | `Forest` |  |
| Mountain | `Mountain` |  |
| Hills | `Hills` |  |
| Desert | `Desert` |  |
| Swamp | `Swamp` |  |
| Tundra | `Tundra` |  |
| River | `River` |  |
| River Mouth | `River_Mouth` |  |
| Volcano | `Volcano` |  |
| Terrain special | `Terrain_Special` | a mineral or other bonus on a square (MoMwiki's word; also Mineral) |
| Iron Ore | `Iron_Ore` |  |
| Coal | `Coal` |  |
| Silver Ore | `Silver_Ore` |  |
| Gold Ore | `Gold_Ore` |  |
| Gems | `Gems` |  |
| Mithril Ore | `Mithril_Ore` |  |
| Adamantium Ore | `Adamantium_Ore` |  |
| Quork Crystals | `Quork_Crystals` |  |
| Crysx Crystals | `Crysx_Crystals` |  |
| Wild Game | `Wild_Game` |  |
| Nightshade | `Nightshade` |  |
| Road | `Road` | Enchant Road makes an enchanted one |
| Corruption | `Corruption` | land spoiled by Corruption or Land Corruption; Purify ends it |
| Node | `Node` | a Chaos, Nature or Sorcery node; also a lair |
| Chaos Node | `Chaos_Node` |  |
| Nature Node | `Nature_Node` |  |
| Sorcery Node | `Sorcery_Node` |  |
| Aura | `Node_Aura` | the squares round a node that give its owner power |
| Meld | `Meld` | a unit with Meld With Node taking a node for its wizard |
| Warped | `Warped` | a node under Warp Node |
| Lair | `Lair` | a site guarded by monsters, with treasure (MoMwiki: Encounter Zone); the game also says monster lair |
| Tower | `Tower` | a lair standing on both planes, a passage between them (MoMwiki: Tower of Wizardry) |
| Mysterious Cave | `Cave` |  |
| Dungeon | `Dungeon` |  |
| Ancient Temple | `Ancient_Temple` |  |
| Abandoned Keep | `Abandoned_Keep` |  |
| Ancient Ruins | `Ancient_Ruins` |  |
| Fallen Temple | `Fallen_Temple` |  |
| Ruins | `Ruins` | also what a destroyed city leaves |
| Treasure | `Treasure` | what a lair yields (MoMwiki); the game says "you have found" |
| Prisoner | `Prisoner` | a hero freed from a lair, who asks to join |

## Wizards

Constants: `PLAYER_` (the human player, and owners that are no wizard), `PORTRAIT_`, `RETORT_`, `REALM_` (see Spells), `PERSONALITY_`, `OBJECTIVE_`, `ADVISOR_`, `BANNER_`, `PRESET_` (a ready-made wizard's spell books), `WIZARD_EFFECT_` (what a spell does to a wizard), `SHARE_` (of power), `OPPONENT_`, `BANISHED_`; for the computer wizards `AI_MODE_`, `LANDMASS_` (plans for a landmass), `GROUP_TYPE_`, `HOSTILITY_`, `AI_PERCENT_` (difficulty's bonuses), `AI_THREAT_`.

| Term | Identifier | Note |
|---|---|---|
| Wizard | `Wizard` | a player, human or computer |
| Custom | `Custom` | a wizard the player makes instead of a portrait's |
| Merlin | `Merlin` |  |
| Raven | `Raven` |  |
| Sharee | `Sharee` |  |
| Lo Pan | `Lo_Pan` |  |
| Jafar | `Jafar` |  |
| Oberic | `Oberic` |  |
| Rjak | `Rjak` |  |
| Sss'ra | `Sssra` |  |
| Tauron | `Tauron` |  |
| Freya | `Freya` |  |
| Horus | `Horus` |  |
| Ariel | `Ariel` |  |
| Tlaloc | `Tlaloc` |  |
| Kali | `Kali` |  |
| Portrait | `Portrait` | the wizard's picture, one of the fourteen above |
| Banner | `Banner` | the wizard's color on flags and units |
| Spell book | `Spell_Book` | the game also says book (MoMwiki: Spellbook) |
| Pick | `Pick` | one choice at wizard creation: a spell book or part of a retort's cost |
| Retort | `Retort` | a wizard's special ability; the game also says special |
| Fortress | `Fortress` | the wizard's seat, in the capital |
| Summoning Circle | `Summoning_Circle` | where summoned units appear |
| Fame | `Fame` | wins heroes and mercenaries; Famous adds to it |
| Mana | `Mana` | the store of magic spent on spells; also mana crystals |
| Power | `Power` | magic power, income split among mana, research and skill (game: Magic Power, Power Base) |
| Power distribution | `Power_Distribution` | how power is split among mana, research and skill |
| Casting skill | `Skill` | mana a wizard may spend on casting per turn (game: Skill, Casting Skill, Spell Casting Skill) |
| Research | `Research` | points toward learning a spell (RP) |
| Alchemy | `Alchemy` | converting gold and mana; also a retort |
| Banished | `Banished` | a wizard whose fortress fell, casting the Spell of Return |
| Spell of Mastery | `Spell_Of_Mastery` | casting it wins the game |
| Score | `Score` | Final Score, Hall of Fame |

Retorts, in the game's order:

| Term | Identifier | Note |
|---|---|---|
| Alchemy | `Alchemy` |  |
| Warlord | `Warlord` |  |
| Chaos Mastery | `Chaos_Mastery` |  |
| Nature Mastery | `Nature_Mastery` |  |
| Sorcery Mastery | `Sorcery_Mastery` |  |
| Infernal Power | `Infernal_Power` |  |
| Divine Power | `Divine_Power` |  |
| Sage Master | `Sage_Master` |  |
| Channeler | `Channeler` |  |
| Myrran | `Myrran` | the wizard starts on Myrror |
| Archmage | `Archmage` |  |
| Mana Focusing | `Mana_Focusing` |  |
| Node Mastery | `Node_Mastery` |  |
| Famous | `Famous` |  |
| Runemaster | `Runemaster` |  |
| Conjurer | `Conjurer` |  |
| Charismatic | `Charismatic` |  |
| Artificer | `Artificer` |  |

Computer wizards' personality and objective:

| Term | Identifier | Note |
|---|---|---|
| Maniacal | `Maniacal` |  |
| Ruthless | `Ruthless` |  |
| Aggressive | `Aggressive` |  |
| Chaotic | `Chaotic` |  |
| Lawful | `Lawful` |  |
| Peaceful | `Peaceful` | a personality; also a relation |
| Pragmatist | `Pragmatist` |  |
| Militarist | `Militarist` |  |
| Theurgist | `Theurgist` |  |
| Perfectionist | `Perfectionist` |  |
| Expansionist | `Expansionist` |  |

Advisors (F1 to F9):

| Term | Identifier | Note |
|---|---|---|
| Surveyor | `Surveyor` |  |
| Cartographer | `Cartographer` |  |
| Apprentice | `Apprentice` |  |
| Historian | `Historian` |  |
| Astrologer | `Astrologer` |  |
| Chancellor | `Chancellor` |  |
| Tax Collector | `Tax_Collector` |  |
| Grand Vizier | `Grand_Vizier` |  |
| Mirror | `Mirror` | the wizard's own statistics |

## Diplomacy

Constants: `TREATY_`, `MESSAGE_` (DIPLOMSG.LBX entries), `PROPOSAL_`, `DIPLOMACY_` (what the diplomacy screen does), `ANSWER_` (to a proposal), `INTEREST_`, `DIPLOMSG_` (codes in the messages' texts), `TALK_`, `PROPOSE_` and `THREATEN_` (choices of the player's menus), `GREETING_`.

| Term | Identifier | Note |
|---|---|---|
| Treaty | `Treaty` | none, wizard pact or alliance |
| No Treaty | `No_Treaty` |  |
| Wizard Pact | `Wizard_Pact` |  |
| Alliance | `Alliance` |  |
| War | `War` | declared war |
| Peace Treaty | `Peace_Treaty` | ends a war for a time |
| Tribute | `Tribute` |  |
| Exchange Spells | `Exchange_Spells` | a spell trade |
| Relations | `Relations` | one wizard's mood toward another, Hate to Harmony |
| Hate | `Hate` |  |
| Troubled | `Troubled` |  |
| Tense | `Tense` |  |
| Restless | `Restless` |  |
| Unease | `Unease` |  |
| Neutral | `Neutral` |  |
| Relaxed | `Relaxed` |  |
| Calm | `Calm` |  |
| Peaceful | `Peaceful` | a relation; also a personality |
| Friendly | `Friendly` |  |
| Harmony | `Harmony` |  |

## Cities

Constants: `CITY_` (sizes), `BUILDING_`, `BUILD_CATEGORY_` (what a building is for, to the computer players), `FEATURE_` (what else stands in the city view); a building is `NOT_BUILT`, `REPLACED`, `BUILT` or `SOLD`; `PRODUCING_`, `RESOURCE_`, `BREAKDOWN_` (the parts of a resource's income), `FOOD_ROW_`, `PRODUCTION_ROW_`, `GOLD_ROW_`, `POWER_ROW_` and `RESEARCH_ROW_` (the rows of each), `HOUSES_`, `SHAPE_` (the city view's lots), `RAIDED_CITY_`.

| Term | Identifier | Note |
|---|---|---|
| City | `City` | any settlement, of whatever size (MoMwiki: Town) |
| Outpost | `Outpost` | the smallest; Create Outpost founds one |
| Hamlet | `Hamlet` |  |
| Village | `Village` |  |
| Town | `Town` | a size, not the general word |
| City (size) | `City` | the size between town and capital; as a constant `CITY_CITY` |
| Capital | `Capital` |  |
| Population | `Population` | in thousands; the game shows it as Pop |
| Townsfolk | `Townsfolk` | a city's people as farmers, workers and rebels |
| Farmers | `Farmers` |  |
| Workers | `Workers` |  |
| Rebels | `Rebels` |  |
| Unrest | `Unrest` | the share of townsfolk that are rebels |
| Food | `Food` |  |
| Production | `Production` | the game also shows Prd |
| Gold | `Gold` |  |
| Tax | `Tax` | gold per townsfolk, Tax Per Population |
| Maintenance | `Maintenance` | a building's gold each turn (Building Maintenance); for units see Upkeep |
| Producing | `Producing` | what the city is building |
| Building | `Building` |  |
| Garrison | `Garrison` |  |
| Sell | `Sell` | selling back a building, once per turn |
| Buy | `Buy` | paying gold to finish what the city is producing |
| Raze | `Raze` | destroying a conquered city, Raze City |
| Grand Vizier | `Grand_Vizier` | the setting that lets the computer choose a city's buildings |

Buildings, in BUILDDAT.LBX's order. The game writes the guilds with an apostrophe in its help and lists, without one in BUILDDAT.LBX; both give the same identifier.

| Term | Identifier | Note |
|---|---|---|
| Trade Goods | `Trade_Goods` | converts production to gold |
| Housing | `Housing` | raises population growth |
| Barracks | `Barracks` |  |
| Armory | `Armory` |  |
| Fighters Guild | `Fighters_Guild` |  |
| Armorers Guild | `Armorers_Guild` |  |
| War College | `War_College` |  |
| Smithy | `Smithy` |  |
| Stables | `Stables` |  |
| Animists Guild | `Animists_Guild` |  |
| Fantastic Stable | `Fantastic_Stable` |  |
| Ship Wrights Guild | `Ship_Wrights_Guild` |  |
| Ship Yard | `Ship_Yard` | the help says Shipyard |
| Maritime Guild | `Maritime_Guild` |  |
| Sawmill | `Sawmill` |  |
| Library | `Library` |  |
| Sages Guild | `Sages_Guild` |  |
| Oracle | `Oracle` |  |
| Alchemists Guild | `Alchemists_Guild` |  |
| University | `University` |  |
| Wizards Guild | `Wizards_Guild` |  |
| Shrine | `Shrine` |  |
| Temple | `Temple` |  |
| Parthenon | `Parthenon` |  |
| Cathedral | `Cathedral` |  |
| Marketplace | `Marketplace` |  |
| Bank | `Bank` |  |
| Merchants Guild | `Merchants_Guild` |  |
| Granary | `Granary` |  |
| Farmers Market | `Farmers_Market` |  |
| Foresters Guild | `Foresters_Guild` |  |
| Builders Hall | `Builders_Hall` |  |
| Mechanicians Guild | `Mechanicians_Guild` |  |
| Miners Guild | `Miners_Guild` |  |
| City Walls | `City_Walls` | also the walls in city combat |

## Units

Constants: `UNIT_` (unit types, a hero's `UNIT_HERO_`), `RACE_`, `LEVEL_`, `ABILITY_` (unit abilities), `HERO_` (hero abilities), `ORDER_`, `SPECIAL_ACTION_` (the main screen's special button), `BATTLE_` (a battle unit's status), `RANGED_` (ranged attack types), `MISSILE_` (their missiles' pictures), `ACTION_` (what a battle unit is to do this turn), `UNIT_VIEW_` (what a unit view shows), `WEAPON_` and `QUALITY_` (what a unit's weapons are made of), `MUTATION_`, `ATTACK_`, `MELEE_ATTACK`, `MOVE_TYPE_`, `MOVE_ICON_`, `ICON_` and `STAT_ICON_`, `PLANAR_TRAVEL_`, `DISBANDED_` (why), `REMOVE_` (how), `OFFER_` (of a hero or mercenaries), `PICKS_` (the kinds of abilities a hero may get), `SUMMONED_`, `MOVE_COST_` (the kinds of movement each square's cost is kept for), `AI_GROUP_` (what a computer wizard's group holds).

| Term | Identifier | Note |
|---|---|---|
| Unit | `Unit` | one counter on the map: one or more figures of one unit type |
| Unit type | `Unit_Type` | what UNITS1.LBX, UNITS2.LBX and the unit table describe |
| Figure | `Figure` | one soldier or creature of a unit |
| Group | `Group` | the units on one map square, moving together (MoMwiki: stack); the game also says army |
| Army | `Army` | a wizard's units together, as in the Army List |
| Normal unit | `Normal_Unit` | one a city builds |
| Fantastic unit | `Fantastic_Unit` | one a spell summons; the game also says summoned |
| Hero | `Hero` | a unique unit with a name, items and hero abilities |
| Mercenary | `Mercenary` | a normal unit offered for hire |
| Champion | `Champion` | a hero summoned by Summon Champion; also an experience level |
| Hire | `Hire` | taking on a hero or mercenary for gold |
| Dismiss | `Dismiss` | letting a hero go |
| Disband | `Disband` | removing a normal unit |
| Upkeep | `Upkeep` | a unit's gold, food or mana each turn |
| Experience | `Experience` | points toward the next level |
| Melee | `Melee` | melee attack strength (MoMwiki: Melee Attack) |
| Range | `Range` | ranged attack strength, not a distance (MoMwiki: Ranged Attack) |
| Defense | `Defense` | the unit view says Armor (MoMwiki: Defense) |
| Resistance | `Resistance` | the unit view says Resist |
| Hit Points | `Hit_Points` | per figure; the unit view says Hits |
| Movement | `Movement` | movement allowance per turn; the unit view says Moves |
| Moves | `Moves` | movement points left this turn |
| To Hit | `To_Hit` | the chance one point of attack strength hits |
| Ammo | `Ammo` | ranged or thrown shots left in a combat |
| Rock | `Rock` | a ranged attack's missile, as Catapults throw |
| Arrow | `Arrow` |  |
| Bullet | `Bullet` |  |
| Magic weapon | `Magic_Weapon` | a normal unit's weapon from an Alchemist's Guild or Alchemy |
| Mithril Weapon | `Mithril_Weapon` |  |
| Adamantium Weapon | `Adamantium_Weapon` |  |
| Patrol | `Patrol` | the order to stay and guard |
| Done | `Done` | the order to end a unit's turn |
| Wait | `Wait` | the order to move a unit later |

Experience levels. Normal units go from Recruit to Ultra Elite (Champion when fantastic); heroes go from Hero to Demi-God, Champion being their fifth.

| Term | Identifier | Note |
|---|---|---|
| Recruit | `Recruit` |  |
| Regular | `Regular` |  |
| Veteran | `Veteran` |  |
| Elite | `Elite` |  |
| Ultra Elite | `Ultra_Elite` |  |
| Champion | `Champion` | a level of both lists |
| Hero | `Hero` |  |
| Myrmidon | `Myrmidon` |  |
| Captain | `Captain` |  |
| Commander | `Commander` |  |
| Lord | `Lord` |  |
| Grand Lord | `Grand_Lord` |  |
| Super Hero | `Super_Hero` |  |
| Demi-God | `Demi_God` |  |

Races, in the game's order. The identifier is the adjective the game prints before a unit's name; the race names it lists are noted.

| Term | Identifier | Note |
|---|---|---|
| Barbarian | `Barbarian` | Barbarians |
| Beastmen | `Beastmen` |  |
| Dark Elf | `Dark_Elf` | Dark Elves |
| Draconian | `Draconian` | Draconians |
| Dwarven | `Dwarven` | Dwarves; the help says Dwarf |
| Gnoll | `Gnoll` | Gnolls |
| Halfling | `Halfling` | Halflings |
| High Elf | `High_Elf` | High Elves |
| High Men | `High_Men` |  |
| Klackon | `Klackon` | Klackons |
| Lizardman | `Lizardman` | Lizardmen |
| Nomad | `Nomad` | Nomads |
| Orc | `Orc` | Orcs |
| Troll | `Troll` | Trolls |
| Arcanian | `Arcanian` | a race of Arcanus |
| Myrran | `Myrran` | a race of Myrror; also a retort |

Normal units. A race's unit is named with its race first, as the game prints it: `Barbarian_Spearmen`, `Dwarven_Golem`; ships and catapults have no race.

| Term | Identifier | Note |
|---|---|---|
| Trireme | `Trireme` |  |
| Galley | `Galley` |  |
| Catapult | `Catapult` |  |
| Warship | `Warship` |  |
| Spearmen | `Spearmen` | several races |
| Swordsmen | `Swordsmen` | several races |
| Bowmen | `Bowmen` | several races |
| Cavalry | `Cavalry` | several races |
| Shaman | `Shaman` | several races |
| Settlers | `Settlers` | several races; found cities |
| Halberdiers | `Halberdiers` | several races |
| Priests | `Priests` | several races |
| Magicians | `Magicians` | several races |
| Engineers | `Engineers` | several races; build roads |
| Berserkers | `Berserkers` | Barbarian |
| Centaurs | `Centaurs` | Beastmen |
| Manticores | `Manticores` | Beastmen |
| Minotaurs | `Minotaurs` | Beastmen |
| Nightblades | `Nightblades` | Dark Elf |
| Warlocks | `Warlocks` | Dark Elf |
| Nightmares | `Nightmares` | Dark Elf |
| Doom Drakes | `Doom_Drakes` | Draconian |
| Air Ship | `Air_Ship` | Draconian |
| Hammerhands | `Hammerhands` | Dwarven |
| Steam Cannon | `Steam_Cannon` | Dwarven |
| Golem | `Golem` | Dwarven |
| Wolf Riders | `Wolf_Riders` | Gnoll |
| Slingers | `Slingers` | Halfling |
| Longbowmen | `Longbowmen` | High Elf |
| Elven Lords | `Elven_Lords` | High Elf |
| Pegasai | `Pegasai` | High Elf |
| Pikemen | `Pikemen` | High Men |
| Paladins | `Paladins` | High Men |
| Stag Beetle | `Stag_Beetle` | Klackon |
| Javelineers | `Javelineers` | Lizardman |
| Dragon Turtle | `Dragon_Turtle` | Lizardman |
| Horsebowmen | `Horsebowmen` | Nomad |
| Rangers | `Rangers` | Nomad |
| Griffins | `Griffins` | Nomad |
| Wyvern Riders | `Wyvern_Riders` | Orc |
| War Trolls | `War_Trolls` | Troll |
| War Mammoths | `War_Mammoths` | Troll |

Fantastic units, by realm. Some share a name with the spell that summons them; the constant's prefix tells them apart.

| Term | Identifier | Note |
|---|---|---|
| Magic Spirit | `Magic_Spirit` | Arcane |
| Hell Hounds | `Hell_Hounds` | Chaos |
| Gargoyles | `Gargoyles` | Chaos |
| Fire Giant | `Fire_Giant` | Chaos |
| Fire Elemental | `Fire_Elemental` | Chaos |
| Chaos Spawn | `Chaos_Spawn` | Chaos |
| Chimera | `Chimera` | Chaos; the spell is Chimeras |
| Doom Bat | `Doom_Bat` | Chaos |
| Efreet | `Efreet` | Chaos |
| Hydra | `Hydra` | Chaos |
| Great Drake | `Great_Drake` | Chaos |
| Skeletons | `Skeletons` | Death |
| Ghouls | `Ghouls` | Death |
| Night Stalker | `Night_Stalker` | Death |
| Werewolves | `Werewolves` | Death; from Lycanthropy |
| Demon | `Demon` | Death; from Summon Demons |
| Wraiths | `Wraiths` | Death |
| Shadow Demons | `Shadow_Demons` | Death |
| Death Knights | `Death_Knights` | Death |
| Demon Lord | `Demon_Lord` | Death |
| Zombies | `Zombies` | Death; raised undead |
| Unicorns | `Unicorns` | Life |
| Guardian Spirit | `Guardian_Spirit` | Life |
| Angel | `Angel` | Life |
| Arch Angel | `Arch_Angel` | Life; the help says Archangel |
| War Bears | `War_Bears` | Nature |
| Sprites | `Sprites` | Nature |
| Cockatrices | `Cockatrices` | Nature |
| Basilisk | `Basilisk` | Nature |
| Giant Spiders | `Giant_Spiders` | Nature |
| Stone Giant | `Stone_Giant` | Nature |
| Colossus | `Colossus` | Nature |
| Gorgons | `Gorgons` | Nature |
| Earth Elemental | `Earth_Elemental` | Nature |
| Behemoth | `Behemoth` | Nature |
| Great Wyrm | `Great_Wyrm` | Nature |
| Floating Island | `Floating_Island` | Sorcery |
| Phantom Beast | `Phantom_Beast` | Sorcery |
| Phantom Warriors | `Phantom_Warriors` | Sorcery |
| Storm Giant | `Storm_Giant` | Sorcery |
| Air Elemental | `Air_Elemental` | Sorcery |
| Djinn | `Djinn` | Sorcery |
| Sky Drake | `Sky_Drake` | Sorcery |
| Nagas | `Nagas` | Sorcery |

Unit abilities, as the unit view names them. An ability that a spell gives is named for the spell (see Spells); a unit enchantment's identifier is its spell's.

| Term | Identifier | Note |
|---|---|---|
| Large Shield | `Large_Shield` |  |
| Plane Shift | `Plane_Shift` |  |
| Wall Crusher | `Wall_Crusher` |  |
| Healer | `Healer` | an ability; also a hero |
| Create Outpost | `Create_Outpost` |  |
| Invisibility | `Invisibility` | the spell record says Invisiblity |
| Create Undead | `Create_Undead` |  |
| Long Range | `Long_Range` |  |
| Land Corruption | `Land_Corruption` |  |
| Meld With Node | `Meld_With_Node` |  |
| Non Corporeal | `Non_Corporeal` | MoMwiki: Non-Corporeal |
| Wind Walking | `Wind_Walking` |  |
| Regeneration | `Regeneration` | the unit view says Regenerate for the spell's enchantment |
| Purify | `Purify` |  |
| Negate First Strike | `Negate_First_Strike` |  |
| First Strike | `First_Strike` |  |
| Lucky | `Lucky` |  |
| Poison Immunity | `Poison_Immunity` |  |
| Fire Immunity | `Fire_Immunity` |  |
| Stoning Immunity | `Stoning_Immunity` |  |
| Weapon Immunity | `Weapon_Immunity` |  |
| Missiles Immunity | `Missiles_Immunity` | MoMwiki: Missile Immunity |
| Illusions Immunity | `Illusions_Immunity` |  |
| Cold Immunity | `Cold_Immunity` |  |
| Magic Immunity | `Magic_Immunity` |  |
| Death Immunity | `Death_Immunity` |  |
| Healing Spell | `Healing_Spell` | casts Healing once per combat |
| Fire Ball Spell | `Fireball_Spell` | the spell is Fireball |
| Doombolt Spell | `Doom_Bolt_Spell` | the spell is Doom Bolt |
| Immolation | `Immolation` |  |
| Cause Fear Spell | `Cause_Fear_Spell` | MoMwiki: Cause Fear |
| Web Spell | `Web_Spell` |  |
| Resistance To All | `Resistance_To_All` |  |
| Holy Bonus | `Holy_Bonus` |  |
| Armor Piercing | `Armor_Piercing` |  |
| Poison | `Poison` |  |
| Life Steal | `Life_Steal` |  |
| Automatic Damage | `Automatic_Damage` |  |
| Destruction | `Destruction` |  |
| Illusion | `Illusion` | attacks the target cannot block |
| Stoning Touch | `Stoning_Touch` |  |
| Death Touch | `Death_Touch` |  |
| Power Drain | `Power_Drain` |  |
| Dispel Evil | `Dispel_Evil` |  |
| Chaos Channel | `Chaos_Channel` |  |
| Thrown | `Thrown` |  |
| Fire Breath | `Fire_Breath` |  |
| Lightning Breath | `Lightning_Breath` | the unit view says Lightning |
| Stoning Gaze | `Stoning_Gaze` |  |
| Doom Gaze | `Doom_Gaze` |  |
| Death Gaze | `Death_Gaze` |  |
| Construction | `Construction` | builds roads |
| Scouting | `Scouting` |  |
| Teleporting | `Teleporting` |  |
| Path Finding | `Path_Finding` | also Pathfinding in the game |
| Mountaineer | `Mountaineer` |  |
| Forester | `Forester` |  |
| Summon Demons | `Summon_Demons` |  |
| Stasis | `Stasis` | the spell's effect on a unit |
| Caster | `Caster` | mana the unit may spend on spells in combat |
| Merging | `Merging` | moves as if by Merging (an item power) |

Hero abilities:

| Term | Identifier | Note |
|---|---|---|
| Leadership | `Leadership` |  |
| Legendary | `Legendary` |  |
| Blademaster | `Blademaster` |  |
| Armsmaster | `Armsmaster` |  |
| Constitution | `Constitution` |  |
| Might | `Might` |  |
| Arcane Power | `Arcane_Power` |  |
| Sage | `Sage` | a hero ability; also a hero |
| Prayermaster | `Prayermaster` |  |
| Agility | `Agility` |  |
| Charmed | `Charmed` |  |
| Noble | `Noble` |  |

Heroes. The game names a hero's unit type for its kind and gives it a name from NAMES.LBX, noted; the identifier is the kind.

| Term | Identifier | Note |
|---|---|---|
| Dwarf | `Dwarf` | Brax |
| Barbarian | `Barbarian` | Gunther |
| Sage | `Sage` | Zaldron |
| Dervish | `Dervish` | B'Shan |
| Beastmaster | `Beastmaster` | Rakir |
| Bard | `Bard` | Valana |
| Orc Warrior | `Orc_Warrior` | Bahgtru |
| Healer | `Healer` | Serena |
| Huntress | `Huntress` | Shuri |
| Thief | `Thief` | Theria |
| Druid | `Druid` | Greyfairer |
| War Monk | `War_Monk` | Taki |
| Warrior Mage | `Warrior_Mage` | Reywind |
| Magician | `Magician` | Malleus |
| Assassin | `Assassin` | Tumu |
| Wind Mage | `Wind_Mage` | Jaer |
| Ranger | `Ranger` | Marcus |
| Draconian | `Draconian` | Fang |
| Witch | `Witch` | Morgana |
| Golden One | `Golden_One` | Aureus |
| Ninja | `Ninja` | Shin Bo |
| Rogue | `Rogue` | Spyder |
| Amazon | `Amazon` | Shalla |
| Warlock | `Warlock` | Yramrag |
| Unknown | `Unknown` | Mystic X |
| Illusionist | `Illusionist` | Aerie |
| Swordsman | `Swordsman` | Deth Stryke |
| Priestess | `Priestess` | Elana |
| Paladin | `Paladin` | Roland |
| Black Knight | `Black_Knight` | Mortu |
| Elven Archer | `Elven_Archer` | Alorra |
| Knight | `Knight` | Sir Harold; its string is the tail of Black Knight's |
| Necromancer | `Necromancer` | Ravashack |
| Chaos Warrior | `Chaos_Warrior` | Warrax |
| Chosen | `Chosen` | Torin |

## Spells

Constants: `REALM_`, `RARITY_`, `SPELL_`, `SPELL_TYPE_` (how a spell acts), `ENCHANTMENT_` (on a unit; `ENCHANTMENT_BIT_` its bit number), `CITY_SPELL_`, `GLOBAL_` (a wizard's enchantments), `TARGET_` (what an overland spell is cast at), `SPELL_AIM_` (what a combat spell is aimed at), `SPELL_STATUS_` (whether a wizard knows it), `SPELL_GROUP_` and `AI_SPELL_KIND_` (how the computer wizards sort spells), `COMBAT_WIDE_`, `GLOW_` (realms in the glow colors' order), `SECTION_` (of the spell book), `ELIGIBILITY_` (where a spell may be cast), `SPELLS_`, `SPELL_BOOK_`, `CAST_` (what came of casting), `CHAOS_EFFECT_`, `CONFUSED_`, `COMBAT_SPELL_` (a spell on a battle unit for the battle) and `SPELL_PICTURE_` (its picture over the unit), `WALL_SPELL_`, `PAGE_TURN_`, `AI_PICK_` (the spells the computer picks among).

| Term | Identifier | Note |
|---|---|---|
| Realm | `Realm` | a school of magic: the five colors and Arcane |
| Life | `Life` |  |
| Death | `Death` |  |
| Chaos | `Chaos` |  |
| Nature | `Nature` |  |
| Sorcery | `Sorcery` |  |
| Arcane | `Arcane` | spells every wizard may learn |
| Rarity | `Rarity` | a realm's spells come in four ranks |
| Common | `Common` |  |
| Uncommon | `Uncommon` |  |
| Rare | `Rare` |  |
| Very Rare | `Very_Rare` |  |
| Summoning | `Summoning` | a spell that brings a fantastic unit |
| Special | `Special` | a spell of no other kind (game: Special Spells) |
| City spell | `City_Spell` | a city enchantment or curse |
| Enchantment | `Enchantment` | a global one, lasting until dispelled (MoMwiki: Global Enchantment) |
| Unit spell | `Unit_Spell` | a unit enchantment or curse |
| Combat spell | `Combat_Spell` | one cast only in combat |
| Casting cost | `Cost` | mana a spell takes |
| Upkeep | `Upkeep` | an enchantment's mana each turn, as for units |
| Research cost | `Research_Cost` | research points a spell takes to learn |
| Dispel | `Dispel` | ending another wizard's spell |
| Spell Ward | `Spell_Ward` | a city enchantment barring one realm |
| Fizzle | `Fizzle` | a spell failing, as under Counter Magic |

Spells, by realm in SPELLDAT.LBX's order. The game misspells one; its record's spelling is noted.

### Nature

| Term | Identifier | Note |
|---|---|---|
| Earth to Mud | `Earth_To_Mud` |  |
| Resist Elements | `Resist_Elements` |  |
| Wall of Stone | `Wall_Of_Stone` |  |
| Giant Strength | `Giant_Strength` |  |
| Web | `Web` |  |
| War Bears | `War_Bears` |  |
| Stone Skin | `Stone_Skin` |  |
| Water Walking | `Water_Walking` |  |
| Sprites | `Sprites` |  |
| Earth Lore | `Earth_Lore` |  |
| Cracks Call | `Cracks_Call` |  |
| Nature's Eye | `Natures_Eye` |  |
| Ice Bolt | `Ice_Bolt` |  |
| Giant Spiders | `Giant_Spiders` |  |
| Change Terrain | `Change_Terrain` |  |
| Path Finding | `Path_Finding` | the item power says Pathfinding |
| Cockatrices | `Cockatrices` |  |
| Transmute | `Transmute` |  |
| Nature's Cures | `Natures_Cures` |  |
| Basilisk | `Basilisk` |  |
| Elemental Armor | `Elemental_Armor` |  |
| Petrify | `Petrify` |  |
| Stone Giant | `Stone_Giant` |  |
| Iron Skin | `Iron_Skin` |  |
| Ice Storm | `Ice_Storm` |  |
| Earthquake | `Earthquake` |  |
| Gorgons | `Gorgons` |  |
| Move Fortress | `Move_Fortress` |  |
| Gaia's Blessing | `Gaias_Blessing` |  |
| Earth Elemental | `Earth_Elemental` |  |
| Regeneration | `Regeneration` |  |
| Behemoth | `Behemoth` |  |
| Entangle | `Entangle` |  |
| Nature Awareness | `Nature_Awareness` | the help says Nature's Awareness |
| Call Lightning | `Call_Lightning` |  |
| Colossus | `Colossus` |  |
| Earth Gate | `Earth_Gate` |  |
| Herb Mastery | `Herb_Mastery` |  |
| Great Wyrm | `Great_Wyrm` |  |
| Nature's Wrath | `Natures_Wrath` |  |

### Sorcery

| Term | Identifier | Note |
|---|---|---|
| Resist Magic | `Resist_Magic` |  |
| Dispel Magic True | `Dispel_Magic_True` | the stronger Dispel Magic |
| Floating Island | `Floating_Island` |  |
| Guardian Wind | `Guardian_Wind` |  |
| Phantom Warriors | `Phantom_Warriors` |  |
| Confusion | `Confusion` |  |
| Word of Recall | `Word_Of_Recall` |  |
| Counter Magic | `Counter_Magic` |  |
| Nagas | `Nagas` |  |
| Psionic Blast | `Psionic_Blast` |  |
| Blur | `Blur` |  |
| Disenchant True | `Disenchant_True` | the stronger Disenchant Area |
| Vertigo | `Vertigo` |  |
| Spell Lock | `Spell_Lock` |  |
| Enchant Road | `Enchant_Road` |  |
| Flight | `Flight` |  |
| Wind Mastery | `Wind_Mastery` |  |
| Spell Blast | `Spell_Blast` |  |
| Aura of Majesty | `Aura_Of_Majesty` |  |
| Phantom Beast | `Phantom_Beast` |  |
| Disjunction True | `Disjunction_True` | the stronger Disjunction |
| Invisibility | `Invisibility` | the record says Invisiblity |
| Wind Walking | `Wind_Walking` |  |
| Banish | `Banish` |  |
| Storm Giant | `Storm_Giant` |  |
| Air Elemental | `Air_Elemental` |  |
| Mind Storm | `Mind_Storm` |  |
| Stasis | `Stasis` |  |
| Magic Immunity | `Magic_Immunity` |  |
| Haste | `Haste` |  |
| Djinn | `Djinn` |  |
| Spell Ward | `Spell_Ward` |  |
| Creature Binding | `Creature_Binding` |  |
| Mass Invisibility | `Mass_Invisibility` |  |
| Great Unsummoning | `Great_Unsummoning` |  |
| Spell Binding | `Spell_Binding` |  |
| Flying Fortress | `Flying_Fortress` |  |
| Sky Drake | `Sky_Drake` |  |
| Suppress Magic | `Suppress_Magic` |  |
| Time Stop | `Time_Stop` |  |

### Chaos

| Term | Identifier | Note |
|---|---|---|
| Warp Wood | `Warp_Wood` |  |
| Disrupt | `Disrupt` |  |
| Fire Bolt | `Fire_Bolt` |  |
| Hell Hounds | `Hell_Hounds` |  |
| Corruption | `Corruption` |  |
| Eldritch Weapon | `Eldritch_Weapon` |  |
| Wall of Fire | `Wall_Of_Fire` |  |
| Shatter | `Shatter` |  |
| Warp Creature | `Warp_Creature` |  |
| Fire Elemental | `Fire_Elemental` |  |
| Lightning Bolt | `Lightning_Bolt` |  |
| Fire Giant | `Fire_Giant` |  |
| Chaos Channels | `Chaos_Channels` |  |
| Flame Blade | `Flame_Blade` |  |
| Gargoyles | `Gargoyles` |  |
| Fireball | `Fireball` | the unit ability says Fire Ball |
| Doom Bat | `Doom_Bat` |  |
| Raise Volcano | `Raise_Volcano` |  |
| Immolation | `Immolation` |  |
| Chimeras | `Chimeras` | the unit is Chimera |
| Warp Lightning | `Warp_Lightning` |  |
| Metal Fires | `Metal_Fires` |  |
| Chaos Spawn | `Chaos_Spawn` |  |
| Doom Bolt | `Doom_Bolt` |  |
| Magic Vortex | `Magic_Vortex` |  |
| Efreet | `Efreet` |  |
| Fire Storm | `Fire_Storm` |  |
| Warp Reality | `Warp_Reality` |  |
| Flame Strike | `Flame_Strike` |  |
| Chaos Rift | `Chaos_Rift` |  |
| Hydra | `Hydra` |  |
| Disintegrate | `Disintegrate` |  |
| Meteor Storm | `Meteor_Storm` |  |
| Great Wasting | `Great_Wasting` |  |
| Call Chaos | `Call_Chaos` |  |
| Chaos Surge | `Chaos_Surge` |  |
| Doom Mastery | `Doom_Mastery` |  |
| Great Drake | `Great_Drake` |  |
| Call the Void | `Call_The_Void` |  |
| Armageddon | `Armageddon` | the help says Armagedon |

### Life

| Term | Identifier | Note |
|---|---|---|
| Bless | `Bless` |  |
| Star Fires | `Star_Fires` |  |
| Endurance | `Endurance` |  |
| Holy Weapon | `Holy_Weapon` |  |
| Healing | `Healing` |  |
| Holy Armor | `Holy_Armor` |  |
| Just Cause | `Just_Cause` |  |
| True Light | `True_Light` |  |
| Guardian Spirit | `Guardian_Spirit` |  |
| Heroism | `Heroism` |  |
| True Sight | `True_Sight` |  |
| Plane Shift | `Plane_Shift` |  |
| Resurrection | `Resurrection` |  |
| Dispel Evil | `Dispel_Evil` |  |
| Planar Seal | `Planar_Seal` |  |
| Unicorns | `Unicorns` |  |
| Raise Dead | `Raise_Dead` |  |
| Planar Travel | `Planar_Travel` |  |
| Heavenly Light | `Heavenly_Light` |  |
| Prayer | `Prayer` |  |
| Lionheart | `Lionheart` | the unit view and item power say Lion Heart |
| Incarnation | `Incarnation` |  |
| Invulnerability | `Invulnerability` |  |
| Righteousness | `Righteousness` |  |
| Prosperity | `Prosperity` |  |
| Altar of Battle | `Altar_Of_Battle` |  |
| Angel | `Angel` |  |
| Stream of Life | `Stream_Of_Life` |  |
| Mass Healing | `Mass_Healing` |  |
| Holy Word | `Holy_Word` |  |
| High Prayer | `High_Prayer` |  |
| Inspirations | `Inspirations` |  |
| Astral Gate | `Astral_Gate` |  |
| Holy Arms | `Holy_Arms` |  |
| Consecration | `Consecration` |  |
| Life Force | `Life_Force` |  |
| Tranquility | `Tranquility` |  |
| Crusade | `Crusade` |  |
| Arch Angel | `Arch_Angel` | the help says Archangel |
| Charm of Life | `Charm_Of_Life` |  |

### Death

| Term | Identifier | Note |
|---|---|---|
| Skeletons | `Skeletons` |  |
| Weakness | `Weakness` |  |
| Dark Rituals | `Dark_Rituals` |  |
| Cloak of Fear | `Cloak_Of_Fear` |  |
| Black Sleep | `Black_Sleep` |  |
| Ghouls | `Ghouls` |  |
| Life Drain | `Life_Drain` |  |
| Terror | `Terror` |  |
| Darkness | `Darkness` |  |
| Mana Leak | `Mana_Leak` |  |
| Drain Power | `Drain_Power` |  |
| Possession | `Possession` | the unit view says Posession |
| Lycanthropy | `Lycanthropy` |  |
| Black Prayer | `Black_Prayer` |  |
| Black Channels | `Black_Channels` |  |
| Night Stalker | `Night_Stalker` |  |
| Subversion | `Subversion` |  |
| Wall of Darkness | `Wall_Of_Darkness` |  |
| Berserk | `Berserk` |  |
| Shadow Demons | `Shadow_Demons` |  |
| Wraith Form | `Wraith_Form` | the item power says Wraithform |
| Wrack | `Wrack` |  |
| Evil Presence | `Evil_Presence` |  |
| Wraiths | `Wraiths` |  |
| Cloud of Shadow | `Cloud_Of_Shadow` |  |
| Warp Node | `Warp_Node` |  |
| Black Wind | `Black_Wind` |  |
| Zombie Mastery | `Zombie_Mastery` |  |
| Famine | `Famine` |  |
| Cursed Lands | `Cursed_Lands` |  |
| Cruel Unminding | `Cruel_Unminding` |  |
| Word of Death | `Word_Of_Death` |  |
| Death Knights | `Death_Knights` |  |
| Death Spell | `Death_Spell` |  |
| Animate Dead | `Animate_Dead` |  |
| Pestilence | `Pestilence` |  |
| Eternal Night | `Eternal_Night` |  |
| Evil Omens | `Evil_Omens` |  |
| Death Wish | `Death_Wish` |  |
| Demon Lord | `Demon_Lord` |  |

### Arcane

| Term | Identifier | Note |
|---|---|---|
| Magic Spirit | `Magic_Spirit` |  |
| Dispel Magic | `Dispel_Magic` |  |
| Summoning Circle | `Summoning_Circle` |  |
| Disenchant Area | `Disenchant_Area` |  |
| Recall Hero | `Recall_Hero` |  |
| Detect Magic | `Detect_Magic` |  |
| Enchant Item | `Enchant_Item` |  |
| Summon Hero | `Summon_Hero` |  |
| Awareness | `Awareness` |  |
| Disjunction | `Disjunction` |  |
| Create Artifact | `Create_Artifact` |  |
| Summon Champion | `Summon_Champion` |  |
| Spell of Mastery | `Spell_Of_Mastery` | casting it wins the game |
| Spell of Return | `Spell_Of_Return` | a banished wizard's way back |

## Items

Constants: `ITEM_` (item types), `ITEM_SLOT_`, `POWER_` (item powers).

| Term | Identifier | Note |
|---|---|---|
| Item | `Item` | a magic item, made by Enchant Item or Create Artifact or found |
| Sword | `Sword` |  |
| Mace | `Mace` |  |
| Axe | `Axe` |  |
| Bow | `Bow` |  |
| Staff | `Staff` |  |
| Wand | `Wand` |  |
| Misc | `Misc` | a miscellaneous item: Amulet, Ring, Cloak, Gauntlet, Helm or Orb |
| Amulet | `Amulet` |  |
| Ring | `Ring` |  |
| Cloak | `Cloak` |  |
| Gauntlet | `Gauntlet` |  |
| Helm | `Helm` |  |
| Orb | `Orb` |  |
| Shield | `Shield` |  |
| Chain Mail | `Chain_Mail` |  |
| Plate Mail | `Plate_Mail` |  |
| Slot | `Slot` | a hero's place for an item: sword, bow, stave, armor, miscellaneous |
| Stave | `Stave` | a slot for a staff or wand (game: Stave Slot) |
| Item power | `Item_Power` | what an item gives, from ITEMPOW.LBX |
| Charges | `Charges` | casts of a spell held in a staff or wand (Spell Charges) |
| Attack | `Attack` | an item's bonus to melee and ranged; also +n Attack |
| Spell Skill | `Spell_Skill` | an item's bonus to a hero's casting |
| Spell Save | `Spell_Save` | an item's penalty to resisting its wearer's spells |

Item powers that are not a bonus to Attack, Defense, To Hit, Movement, Resistance, Spell Skill or Spell Save; most act as the spell of their name:

| Term | Identifier | Note |
|---|---|---|
| Flaming | `Flaming` | +3 attack |
| Lightning | `Lightning` | armor piercing |
| Chaos | `Chaos` | the unit view says Doom: ignores armor |
| Destruction | `Destruction` | resist or be disintegrated |
| Vampiric | `Vampiric` |  |
| Death | `Death` | save at -3 or die |
| Power Drain | `Power_Drain` | target loses 2-20 mana |
| Holy Avenger | `Holy_Avenger` | as Bless and Dispel Evil |
| True Sight | `True_Sight` |  |
| Resist Elements | `Resist_Elements` |  |
| Elemental Armor | `Elemental_Armor` |  |
| Giant Strength | `Giant_Strength` |  |
| Stoning | `Stoning` |  |
| Phantasmal | `Phantasmal` | ignores armor and illusion attacks |
| Guardian Wind | `Guardian_Wind` |  |
| Haste | `Haste` |  |
| Resist Magic | `Resist_Magic` |  |
| Magic Immunity | `Magic_Immunity` |  |
| Wraith Form | `Wraith_Form` | ITEMPOW.LBX says Wraithform |
| Cloak of Fear | `Cloak_Of_Fear` |  |
| Bless | `Bless` |  |
| Righteousness | `Righteousness` |  |
| Invulnerability | `Invulnerability` |  |
| Endurance | `Endurance` |  |
| Planar Travel | `Planar_Travel` |  |
| Lionheart | `Lionheart` | ITEMPOW.LBX says Lion Heart |
| Water Walking | `Water_Walking` |  |
| Regeneration | `Regeneration` |  |
| Path Finding | `Path_Finding` | ITEMPOW.LBX says Pathfinding |
| Merging | `Merging` |  |
| Flight | `Flight` |  |
| Invisibility | `Invisibility` |  |

## Combat

Constants: `COMBAT_TARGET_` (what is attacked), `COMBAT_SITE_` (where), `COMBAT_TERRAIN_` (the place, for the rules), `BATTLEFIELD_` (the land its map is made of), `COMBAT_SQUARE_` (a square of that map), `STRUCTURE_` (what stands on the battlefield), `WALL_SECTION_`, `WALL_RISE_` (the wall a spell raises), `AROUND_` (the overland squares around the battle's), `MOVE_KIND_`, `COMBAT_MAP_`, `CITY_GATE_`, `COMBAT_EFFECT_`, `COMBAT_REPORT_`, `DAMAGE_`, `FACING_`, `HIDDEN_`, `GRID_` (squares a unit can reach), `COMBAT_HOUSES_` (a city's kind of houses), `PICTURE_EFFECT_` (what is done to a unit's picture), `MELEE_ANIMATION_`, `IMMUNE_`, `AI_WALLS_` (a city's walls, to the computer's units).

| Term | Identifier | Note |
|---|---|---|
| Combat | `Combat` | a battle, fought on its own map |
| Attacker | `Attacker` |  |
| Defender | `Defender` |  |
| Melee attack | `Melee_Attack` | the exchange of blows; Melee is the strength |
| Ranged attack | `Ranged_Attack` | a shot from afar; Range is the strength |
| Counter attack | `Counter_Attack` | the defender striking back in melee (MoMwiki; no game string) |
| First Strike | `First_Strike` | the attacker striking first in melee |
| Thrown | `Thrown` | a short-range attack made before melee |
| Breath | `Breath` | Fire Breath or Lightning Breath, made before melee |
| Gaze | `Gaze` | Stoning, Doom or Death Gaze |
| Touch | `Touch` | Stoning or Death Touch, Poison and the like, made with an attack |
| Fear | `Fear` | Cause Fear; figures that fail to resist do not attack |
| Damage | `Damage` | hits taken; Automatic Damage and Doom damage ignore defense |
| To Block | `To_Block` | the chance one point of defense stops a hit |
| Resist | `Resist` | a roll against Resistance to escape an effect |
| Magical attack | `Magical_Attack` | a ranged attack of magic (the help's word) |
| Flee | `Flee` | leaving combat, losing some units |
| Auto | `Auto` | letting the computer fight |
| Strategic combat | `Strategic_Combat` | resolving combat without the combat map |
| City Walls | `City_Walls` | the building; also Wall of Stone, Wall of Fire, Wall of Darkness |
| Counter Magic | `Counter_Magic` | the combat spell that can make others fizzle |
| Magic Vortex | `Vortex` | the moving vortex the spell makes |
| Raise | `Raise` | making an undead unit of a fallen one (Raise Dead, Animate Dead) |

## Random events

Constants: `EVENT_`, `EVENT_STATUS_`, `EVENT_MESSAGE_`, `EVENTMSG_` (codes in the messages' texts).

| Term | Identifier | Note |
|---|---|---|
| Meteor | `Meteor` | Great Meteor on MoMwiki |
| The Gift | `The_Gift` |  |
| Disjunction | `Disjunction` |  |
| Diplomatic Marriage | `Diplomatic_Marriage` |  |
| Earthquake | `Earthquake` |  |
| Pirates | `Pirates` |  |
| Plague | `Plague` |  |
| Rebellion | `Rebellion` |  |
| Donation | `Donation` |  |
| Depletion | `Depletion` |  |
| New Mine | `New_Mine` |  |
| Population Boom | `Population_Boom` |  |
| Good Moon | `Good_Moon` |  |
| Bad Moon | `Bad_Moon` |  |
| Red Conjunction | `Red_Conjunction` |  |
| Green Conjunction | `Green_Conjunction` |  |
| Blue Conjunction | `Blue_Conjunction` |  |
| Mana Short | `Mana_Short` |  |

## Game setup and settings

Constants: `DIFFICULTY_`, `LAND_`, `MAGIC_`; making a new game `NEW_GAME_`, `WIZARD_SCREEN_`, `RETORT_PLACE_` and `BOOK_SLIDER_` (the picks screen), `PICK_ERROR_`; the main menu `MENU_`. The settings are fields of MAGIC.SET.

| Term | Identifier | Note |
|---|---|---|
| Intro | `Intro` | the lowest difficulty; then Easy to Impossible |
| Easy | `Easy` |  |
| Normal | `Normal` |  |
| Hard | `Hard` |  |
| Impossible | `Impossible` |  |
| Opponents | `Opponents` | one to four |
| Land Size | `Land_Size` | Small, Medium or Large |
| Magic | `Magic` | magic intensity: Weak, Normal or Powerful |
| Sound Effects | `Sound_Effects` |  |
| Background Music | `Background_Music` |  |
| Event Music | `Event_Music` |  |
| City Spell Events | `City_Spell_Events` |  |
| Overland Spell Events | `Overland_Spell_Events` |  |
| Summoning Events | `Summoning_Events` |  |
| End of Turn Summary | `End_Of_Turn_Summary` |  |
| End of Turn Wait | `End_Of_Turn_Wait` |  |
| Random Events | `Random_Events` |  |
| Enemy Moves | `Enemy_Moves` |  |
| Enemy Spells | `Enemy_Spells` |  |
| Spell Book Ordering | `Spell_Book_Ordering` |  |
| Spell Animations | `Spell_Animations` |  |
| Show Node Owners | `Show_Node_Owners` |  |
| Expanding Help | `Expanding_Help` |  |
| Movement Animations | `Movement_Animations` |  |
| Auto Unit Information | `Auto_Unit_Information` |  |
| Strategic Combat Only | `Strategic_Combat_Only` |  |
| Raze City | `Raze_City` |  |

## Engine

Constants: `SCREEN_`, `TRANSITION_`, `GAME_KEY_`, `HOTKEY_` (the same keys as strings), `KEYPAD_` (the directions of its keys), `CURSOR_`, `HELP_` (HLPENTRY.LBX entries), `MUSIC_` (MUSIC.LBX), `SOUND_` (SOUNDFX.LBX), `TEXT_` (MESSAGE.LBX records; also the codes in a text), `PIC_`, `BMP_`, `FONT_` and `FONTS_` (offsets in a picture, a bitmap and the fonts), `COLOR_SET_`, `CONTROL_` (kinds of control), `CLICK_`, `INPUT_`, `ALIGN_`, `DRAW_`, `RECTANGLE_`, `NOTICE_`; for memory and LBX files `LOAD_`, `ENTRY_`, `SPACE_`, `LBX_ERROR_` and `MEMORY_ERROR_`; for the sound setup `PLAY_`, `CARD_`, `DRIVER_`, `BLASTER_`. Counts begin `NUM_`, limits `MAX_`.

Simtex's own words for its engine, from the game's messages.

| Term | Identifier | Note |
|---|---|---|
| LBX | `LBX` | an archive of entries, NAME.LBX |
| Entry | `Entry` | one item of an LBX file |
| Record | `Record` | one row of a data entry; records have a record size |
| Picture | `Picture` | an image entry |
| Frame | `Frame` | one image of an animation |
| Animation | `Animation` |  |
| Font | `Font` |  |
| EMM | `EMM` | expanded memory; also Reserved EMM |
| Block | `Block` | a run of memory, as Allocate_Next_Block gives |
| Space | `Space` | an allocation, as Allocate_Space gives |
| Sound file | `Sound` | a digitized sound |
| Music | `Music` | an XMIDI piece |
| Digi driver | `Digi_Driver` | the digitized-sound driver |
| Help | `Help` | the help text for a control, HELP.LBX |

/* Spells, and what the lasting ones cost to keep up. */
int spell_music;
int spell_sound;  /* -1 when none is loaded (sound effects off) */
int spell_animation;
struct Spell_Data far *spell_data;
int time_stop_player;  /* 0 none, else the player index + 1 of the wizard whose Time Stop is in effect */

char *city_spell_names[NUM_CITY_SPELLS] = {"Wall of Fire", "Chaos Rift", "Dark Rituals", "Evil Presence",
    "Cursed Lands",
    "Pestilence", "Cloud of Shadow", "Famine", "Flying", "Nature Ward", "Sorcery Ward", "Chaos Ward",
    "Life Ward", "Death Ward", "Nature's Eye", "Earth Gate", "Stream of Life", "Gaia's Blessing",
    "Inspirations", "Prosperity", "Astral Gate", "Heavenly Light", "Consecration", "Wall of Darkness",
    "Altar of Battle", "Nightshade"};
/* mana per turn, by bit of a unit's enchantments */
int unit_enchantment_upkeep[32] = {2, 2, 0, 1, 1, 3, 10, 1, 1, 1, 5, 1, 5, 1, 1, 10, 10, 3, 1, 5, 2, 1, 2,
    1, 2, 1, 4, 1, 5, 2, 2, 5};
/* mana per turn, by city_spells entry */
int city_spell_upkeep[NUM_CITY_SPELLS] = {2, 10, 0, 4, 2, 5, 3, 5, 25, 5, 5, 5, 5, 5, 1, 5, 8, 3, 2, 2, 5, 2, 8, 5, 5,
    0};
/* mana per turn, by GLOBAL_ constants */
int enchantment_upkeep[NUM_GLOBAL_ENCHANTMENTS] =
    {15, 10, 40, 5, 5, 50, 200, 7, 10, 10, 40, 15, 20, 10, 40, 10, 10, 10, 3, 10,
    5, 10, 3, 3};

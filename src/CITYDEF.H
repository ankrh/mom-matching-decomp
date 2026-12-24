/* Buildings, and the pictures of the city view. */
struct Building_Type far *building_data;
int myrror_city_backdrop_picture;  /* frame city_ground_frame */
int myrror_city_hills_picture;
int myrror_city_mountain_picture;
int myrror_city_plains_picture;  /* with no Mountain or Hills beside the city */
int myrror_heavenly_light_picture;
int myrror_cloud_of_shadow_picture;
int myrror_chaos_rift_picture;
int arcanus_city_plains_picture;  /* with no Mountain or Hills beside the city */
int myrror_city_ocean_picture;
int myrror_city_river_picture;
int arcanus_city_backdrop_picture;  /* frame city_ground_frame in the city view, 0 in the small view */
int small_flying_fortress_picture;
int small_gaias_blessing_picture;
/* CITYSCAP 89, loaded with the small city spell pictures; nothing draws it */
int unused_living_lands_picture;
int small_cursed_lands_picture;
int arcanus_city_river_picture;
int arcanus_city_ocean_picture;
int arcanus_city_hills_picture;
int arcanus_city_mountain_picture;
int arcanus_cloud_of_shadow_picture;
int arcanus_heavenly_light_picture;
int arcanus_chaos_rift_picture;
int small_famine_picture;
int death_ward_picture;
int chaos_ward_picture;
int nature_ward_picture;
int life_ward_picture;
int sorcery_ward_picture;
int natures_eye_picture;
int inspirations_picture;
int prosperity_picture;
int consecration_picture;
int wall_of_fire_picture;
char unused_9348[2];
int wall_of_darkness_picture;
int city_ground_picture;  /* frame 0 Cursed Lands, 1 Flying Fortress, 2 Famine, 3 Gaia's Blessing, 4 none */
int city_house_pictures[3][5];  /* [house_type][] */
int city_tree_pictures[3];
int city_rock_pictures[3];
int summoning_circle_picture;
int earth_gate_picture;
int stream_of_life_picture;
int astral_gate_picture;
int dark_rituals_picture;
int evil_presence_picture;
int altar_of_battle_picture;
int city_walls_picture;
int fortress_picture;
int building_pictures[40];  /* by building type; 36 trade goods, 37 + house_type housing */
int unit_land_backdrop;
int num_city_view_areas;
struct City_View_Area far *city_view_areas;

/* 0-5 the city sizes, 6-12 the city features of city_view_areas buildings 100-106 */
char *city_size_names[13] = {"Outpost", "Hamlet", "Village", "Town", "City", "Capital", "Summoning Circle",
    "Earth Gate", "Stream Of Life", "Astral Gate", "Fortress", "Dark Rituals", "Altar of Battle"};
int unused_0170[11][2] = {
    {140, 0},
    {130, 5},
    {120, 10},
    {110, 15},
    {100, 20},
    {90, 25},
    {80, 30},
    {70, 35},
    {60, 40},
    {50, 45},
    {40, 50}
};

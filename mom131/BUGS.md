# Bugs of Master of Magic (mom131)

Made by `tools/matching/overview_dos.py` from the comments in the source that begin `BUG:` or `LATENT BUG:`: change those, not this file. A bug shows in the game; a latent bug is wrong code that nothing the game does sets off.

## Bugs (25)

- [`Draw_City_View_Grid`](ROUTINES.md#draw_city_view_grid) in `SC60E0.C`: tests cell, still the last grid cell (a road), not City Walls (35), so new City Walls never dissolve in
- [`AI_Balance_Gold_And_Mana`](ROUTINES.md#ai_balance_gold_and_mana) in `SCAAF0.C`: sets mana to the gold instead of adding it, so the mana it had is lost
- [`Draw_Zoom_Beam`](ROUTINES.md#draw_zoom_beam) in `SCF300.C`: the third line draws the left side again where the top side belongs, so the beam has no top edge
- [`Draw_Zoom_Beam`](ROUTINES.md#draw_zoom_beam) in `SCF300.C`: top and bottom go by the left edges, which misplaces them (and divides by zero if the left edges are equal), and the third line is a dot where the bottom side belongs
- [`Draw_Zoom_Beam`](ROUTINES.md#draw_zoom_beam) in `SCF300.C`: right works out to x itself instead of the left edge, so the top and bottom sides are dots and only the right side is drawn
- [`Draw_Combat_Map`](ROUTINES.md#draw_combat_map) in `SD5A00.C`: Combat_Square_To_Screen puts the node's square 14 pixels right of x, and undoing the offsets does not bring x back, so on a sorcery or chaos node a road or a spell's animation on square (6, 11) is drawn 14 pixels too far right.
- [`Scatter_Combat_Decorations`](ROUTINES.md#scatter_combat_decorations) in `SD89F0.C`: tests the cluster's square, always on the grid, not the decoration's, up to 3 squares from it: one at (21, 11), off the grid, is checked against square (0, 12) and drawn at the screen's bottom right corner.
- [`Place_Combat_Terrain_Features`](ROUTINES.md#place_combat_terrain_features) in `SD89F0.C`: the bracket closes after the first square, so only (8, 10) is kept free for a city's walls alone: (8, 11-13) and (5-7, 13) get no feature on any battlefield.
- [`AI_Pick_Warp_Node_Target`](ROUTINES.md#ai_pick_warp_node_target) in `SDC440.C`: takes the roll, 1 to ai_num_hostile_wizards, as a wizard number instead of ai_hostile_wizards[roll - 1] (as AI_Pick_Wizard_Spell_Target does), so the computer may aim Warp Node at a wizard it is at peace with, or at its own nodes.
- [`AI_Pick_Warp_Node_Target`](ROUTINES.md#ai_pick_warp_node_target) in `SDC440.C`: takes only nodes already warped (f_2E bit 1, which Warp Node sets and the human player's own casting refuses), so the computer's Warp Node never warps a fresh node.
- [`AI_Pick_Floating_Island_Square`](ROUTINES.md#ai_pick_floating_island_square) in `SDC440.C`: x +- r is not wrapped round the map and y +- r is not kept within it, so from a city near the map's edge the test reads squares of another row or plane and may place the island off the map (x below 0 or above 59, y outside 0-39).
- [`AI_Pick_Disenchant_Square`](ROUTINES.md#ai_pick_disenchant_square) in `SDC440.C`: reads unit_list at best_city, which is -1 here, not at best_unit, so the square comes from the bytes before the first unit and the Disenchant is cast at a square that has nothing to do with the unit chosen.
- [`AI_Pick_Enemy_Land_Square`](ROUTINES.md#ai_pick_enemy_land_square) in `SDC440.C`: plane, not best_plane: the plane of the last city tried, so when a later, more valuable city on the other plane gave no square, the spell lands on the other plane.
- [`AI_Give_Unit_Orders`](ROUTINES.md#ai_give_unit_orders) in `SE51D0.C`: `plane` is not yet set here, so only weak cities on whatever plane the stack leaves in it halt the groups beside them, and none if it holds neither 0 nor 1
- [`AI_Send_Settlers`](ROUTINES.md#ai_send_settlers) in `SE51D0.C`: survey_plane is never set, so the site is surveyed on whatever plane the stack holds, not `plane`: the settlers' choice of site goes by the wrong map
- [`AI_Replan_Landmass`](ROUTINES.md#ai_replan_landmass) in `SE51D0.C`: the landmass number is matched on each unit's own plane, so the player's units on the other plane's landmass of that number lose their orders too
- [`AI_Replan_Landmass`](ROUTINES.md#ai_replan_landmass) in `SE51D0.C`: `plane` is overwritten with each city's plane here and each unit's plane below, so the rest rates and retargets the landmass of this number on the plane of the last unit in the list (often the wrong one), counting cities and units of both planes' landmasses
- [`AI_Replan_Landmass`](ROUTINES.md#ai_replan_landmass) in `SE51D0.C`: the sums of the cities' x and y are not cleared first (AI_Update_Landmass_Plans clears them), so each city's column counts toward the player's strength and its row toward the enemy's
- [`AI_Replan_Landmass`](ROUTINES.md#ai_replan_landmass) in `SE51D0.C`: with no target landmass on the plane (0, the sea, has no coastal squares) the count is 0 and this divides by zero, ending the game with a divide error
- [`Set_Load_Save_Screen_Help`](ROUTINES.md#set_load_save_screen_help) in `SEBF00.C`: passes the entry number, 27, as the region count instead of 6: the 21 records after the screen's own are left over from an earlier screen's help, so right-clicking where one of those lay shows that screen's help text on the load/save screen.
- [`AI_Update_Landmass_Plans`](ROUTINES.md#ai_update_landmass_plans) in `SEDF90.C`: plane is 2 here, left over from the loop above, so this reads past the two planes' ai_square_threats into city_area_squares: which units keep their orders depends on unrelated bytes, not on the threat at their destination.
- [`AI_Update_Landmass_Plans`](ROUTINES.md#ai_update_landmass_plans) in `SEDF90.C`: status was cleared above and now counts the player's cities, so this test for 6 (no targets) only catches a landmass with exactly six of the player's cities and no other units, which then stays 6 instead of becoming held.
- [`AI_Update_Landmass_Plans`](ROUTINES.md#ai_update_landmass_plans) in `SEDF90.C`: threatened is still 1 when a threatened landmass forced this rebuild, and then no square is looked at: the wizard is left with no new landmass to settle.
- [`AI_Update_Landmass_Plans`](ROUTINES.md#ai_update_landmass_plans) in `SEDF90.C`: center_x, center_y are not set yet (they hold whatever the stack held), so the landmass chosen is nearest no square in particular.
- [`AI_Set_Mode`](ROUTINES.md#ai_set_mode) in `SF2EF0.C`: the second test compares the wizard's spell count with itself and is never true; it likely meant the human's (as the skill test below), so falling behind the human in spells known never makes a computer wizard turn to research (mode 1)

## Latent bugs (4)

- [`Lay_Combat_River`](ROUTINES.md#lay_combat_river) in `SD89F0.C`: starts on row 20, the bottom edge, so the walk south ends at its first step south: the river is a few squares, most off the battlefield's diamond, not one across it. Only a river flag, which FUN_D89F0 never sets, would set it off.
- [`Set_Combat_Map_Tiles`](ROUTINES.md#set_combat_map_tiles) in `SD89F0.C`: a river square with river on one side only, such as the first one Lay_Combat_River lays, gets no tile and shows whatever the last battle left there.
- [`AI_Pick_Enemy_Flat_Land_Square`](ROUTINES.md#ai_pick_enemy_flat_land_square) in `SDC440.C`: plane, not best_plane, as in AI_Pick_Enemy_Land_Square; a caller would get the plane of the last city tried, not of the square found.
- [`AI_Send_Settlers`](ROUTINES.md#ai_send_settlers) in `SE51D0.C`: every group holds at least the unit that made it, so this test is never true and the settlers are never held back for it

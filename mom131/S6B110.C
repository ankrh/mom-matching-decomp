/*
   FUN_6B110: runs a battle: sets up the combat screen, loops on the player's input (map clicks,
   buttons, unit info) until a side wins or flees, then reports the outcome; returns 1 if the
   side in g_C586 won.
 */
#include "MOM.H"
int g_C406;
int g_C408;
char g_C40A[14];
int g_C418;
int g_C41A;
int g_C41C;
int g_C41E;
int g_C420;
int g_C422;
int g_C424;
int g_C426;
int g_C428;
int g_C42A;
int g_C42C;
int g_C42E;
int g_C430;
int g_C432;
int g_C434;
int g_C436;
int g_C438;
int g_C43A;
int g_C43C;
int g_C43E;
int g_C440[15];
int g_C45E[15];
int g_C47C;
int g_C47E;
int g_C480;
int g_C482;
int g_C484;
int g_C486[15][2];
int g_C4C2[15][2];
int g_C4FE[15];
int g_C51C;
int g_C51E;
int g_C520;
struct Mouse_Region *combat_mouse_region;
signed char *g_C524[22];
int g_C550[19];
int g_C576;
int g_C578;
int g_C57A;
int g_C57C;
int g_C57E;
int g_C580;
int g_C582;
int g_C584;
int g_C586;
int g_C588;
int g_C58A;
int g_50AC[15][2] = {{0, 0x258}, {1, 0x259}, {2, 0x25A}, {3, 0x25B}, {4, 0x25C}, {5, 0x25D}, {6, 0x25E}, {7, 0x25F}, {8, 0x260}, {9, 0x261}, {10, 0x262}, {11, 0x263}, {12, 0x278}, {13, 0x2FF}, {14, 0x31D}};

int far FUN_6B110(int p06, int p08, int *p0A, int p0C, int p0E, int p10, int p12, int p14,
    int p16)
{
    int key;
    int done;
    int redraw;
    int h08;
    int x;
    int y;
    int hMap;
    int col;
    int row;
    int h14;
    int h16;
    int h18;
    int h1A;
    int h1C;
    int h1E;
    int h20;
    int h22;
    long savedL;
    int saved;
    int sel;
    int h2C;
    int winner;
    int fled;
    int n32;
    int outcome;
    int i;
    int unit;

    ai_idle_turns = 0;
    g_C408 = 0;
    if (combat_target_type == 1 && p08 != 5) g_C408 = 1;
    opponent_fled = 0;
    fled = 0;
    FUN_22515();
    FUN_1E9D3();
    FUN_06E38();
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_225C1();
    screen_transition = 0;
    if (combat_target_type == 1) {
        FUN_08211(g_C40A, 0, &city_list[combat_target_idx]);
    }
    FUN_F2B08();
    FUN_7AB77();
    g_C480 = p0E;
    g_C47E = p10;
    g_C47C = p12;
    g_C586 = p06;
    g_C584 = p08;
    FUN_3A681();
    FUN_D89F0(p0E, p10, p12);
    n32 = FUN_75D93(p0C, p0A);
    FUN_1E9D3();
    FUN_22515();
    FUN_224B9(FUN_767A0, 1);
    g_C43C = 0;
    g_C43A = 0;
    g_C520 = FUN_9E8C0(p0E, p10, p12, 0);
    FUN_744A0();
    FUN_7A46B();
    g_C51E = 0;
    g_C51C = 0;
    g_C438 = 1;
    num_combat_effects = FUN_7A36B();
    FUN_9A8AB(g_C520);
    FUN_DBB1E();
    g_C41A = FUN_08266("SOUNDFX", 0x6A, world_data_space);
    if (g_C43E != 5) {
        g_C41C = FUN_08283("MUSIC", wizard_records[g_C43E].portrait * 2 + FUN_0FFA8(2) + 70, world_data_space);
    } else {
        i = FUN_0FFA8(2) + 101;
        g_C41C = FUN_08283("MUSIC", i, world_data_space);
    }
    if (background_music == 1) FUN_2467B(g_C41C);
    g_C406 = 0;
    ai_defend_walls = 1;
    g_C58A = -1;
    FUN_0F4C8();
    FUN_138DC(combat_panel_picture);
    FUN_0F818();
    FUN_0F4D3(0xC6, 0, 0, 0, 0x37, 0, 0, 8);
    FUN_0F3BB(0, 0xF3);
    FUN_0F29D();
    FUN_6D18C(g_C586 == human_player ? 0 : g_C588 - n32);
    active_tile_shown = 0;
    mouse_tile_shown = 0;
    g_C79C = 1;
    FUN_767A0();
    FUN_06DC3();
    g_C418 = 0;
    done = 0;
    combat_turn_started = 1;
    g_C432 = 0;
    FUN_6C5C7();
    g_C406 = 0;
    FUN_6D18C(g_C586 == human_player ? 0 : g_C588 - n32);
    active_tile_shown = 0;
    mouse_tile_shown = 0;
    g_C79C = 1;
    FUN_767A0();
    FUN_06DC3();
    g_C430 = 0;
    if (g_C584 == g_C434) {
        FUN_7464F(g_C584);
        FUN_6C5C7();
        g_C430 = 1;
    }
    winner = FUN_7B750();
    if (winner != -1) done = -1;
    g_C51E = 0;
    if (g_C586 == human_player) {
        FUN_7A80A(human_player);
    } else {
        FUN_6D18C(g_C588 - n32);
    }
    FUN_767A0();
    FUN_06DC3();
    FUN_6D3EE();
    FUN_1FC82(3);
    FUN_744A0();
    FUN_1A147();
    FUN_7B617();
    g_C79C = 1;
    while (done == 0) {
        FUN_224B9(FUN_767A0, 1);
        FUN_07246();
        FUN_1E9D3();
        if (g_C432 == 1) {
            h2C = FUN_1DCC9(0, 0, 0x13F, 0xC7, "\033", -1);
            key = FUN_1FC38();
            if (key == h2C) {
                FUN_071FF();
                g_C432 = 0;
                g_C430 = 0;
                g_C79C = 1;
                FUN_74699();
                FUN_76505();
                g_C79C = 1;
                g_C406 = 0;
            } else {
                FUN_74699();
            }
            winner = FUN_7B750();
            if (winner != -1) {
                done = -1;
                key = -1;
            }
        } else {
            if ((battle_units[g_C582].moves > 0 && (battle_units[g_C582].mana >= 3
                    || FUN_7458C(g_C582) == 1 || battle_units[g_C582].charges > 0)) || g_C438 == 1) {
                h14 = FUN_1DB79(0x90, 0xA8, "", g_C580, "S", -1);
            } else {
                h14 = -1000;
            }
            h16 = FUN_1DB79(0xAA, 0xA8, "", g_C57E, "W", -1);
            h18 = FUN_1DB79(0xAA, 0xBC, "", g_C57C, "D", -1);
            if (num_combat_effects > 0) {
                h1E = FUN_1DB79(0x90, 0xB2, "", g_C576, "U", -1);
            } else {
                h1E = -1000;
            }
            h1A = FUN_1DB79(0xAA, 0xB2, "", g_C57A, "A", -1);
            h1C = FUN_1DB79(0x90, 0xBC, "", g_C578, "F", -1);
            h22 = FUN_1DCC9(0x53, 0xAD, 0x74, 0xC6, "", -1);
            FUN_75A81();
            h08 = FUN_1DCC9(0, 0xA4, 0x13F, 0xC7, "\033", -1);
            hMap = FUN_1E187(0, 0, 1, 1, 0x13F, 0xA4, &x, &y, -1);
            h20 = FUN_1DF57(" ");
            key = FUN_1FC38();
            if (key == h1A) {
                FUN_071FF();
                FUN_181FC(1, &standard_mouse_regions[0]);
                active_tile_shown = 0;
                mouse_tile_shown = 0;
                g_C432 = 1 - g_C432;
                g_C51E = 0;
                FUN_1E9D3();
                key = 0;
                FUN_7464F(g_C436);
                winner = FUN_7B750();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if ((battle_units[g_C582].moves < 1 && battle_units[g_C582].action != 4)
                    || battle_units[g_C582].status > 0) {
                battle_units[g_C582].moving = 0;
                battle_units[g_C582].moves = 0;
                battle_units[g_C582].action = 4;
                if ((battle_units[g_C582].combat_spells & 2) && battle_units[g_C582].confusion == 2) {
                    if (battle_units[g_C582].owner == g_C586) {
                        battle_units[g_C582].owner = g_C584;
                    } else {
                        battle_units[g_C582].owner = g_C586;
                    }
                }
                FUN_7A80A(human_player);
                FUN_6D3EE();
                key = -1;
                redraw = 1;
                g_C79C = 1;
                winner = FUN_7B750();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (battle_units[g_C582].confusion == 1 && battle_units[g_C582].moves > 0) {
                FUN_7AAD8(g_C582);
                FUN_7A80A(human_player);
                FUN_6D3EE();
                key = -1;
                redraw = 1;
                g_C79C = 1;
                winner = FUN_7B750();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            for (i = 0; i < g_C482 && i < 4 && g_C482 > 4; i++) {
                if (g_C45E[i] == key) {
                    FUN_071FF();
                    g_C43C += 4;
                    if (g_C43C > 8) g_C43C = 0;
                    g_C79C = 1;
                    break;
                }
            }
            for (i = 0; i < g_C484 && i < 4 && g_C484 > 4; i++) {
                if (g_C440[i] == key) {
                    FUN_071FF();
                    g_C43A += 4;
                    if (g_C43A > 8) g_C43A = 0;
                    g_C79C = 1;
                    break;
                }
            }
            if (key == h1C) {
                g_C406 = 0;
                FUN_071FF();
                FUN_181FC(1, &standard_mouse_regions[0]);
                if (FUN_CF300("Do you wish to flee?") == 1) {
                    for (i = 0; i < g_C588; i++) {
                        if (battle_units[i].owner == g_C436) {
                            battle_units[i].action = 150;
                            if (battle_units[i].status == 0 || battle_units[i].status == 3) {
                                battle_units[i].status = 2;
                            }
                        }
                    }
                    winner = g_C434;
                    fled = 1;
                    done = -1;
                }
                FUN_6D3EE();
                redraw = 1;
            }
            if (key == hMap) {
                g_C406 = 0;
                mouse_tile_x = FUN_DB9DC(x + 4, y + 4);
                mouse_tile_y = FUN_DBA05(x + 4, y + 4);
                FUN_6D1AB(g_C582, mouse_tile_x, mouse_tile_y);
                for (i = 0; i < g_C588; i++) FUN_7BE3B(i);
                FUN_6D3EE();
                g_C79C = 1;
                winner = FUN_7B750();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (key == -hMap) {
                col = FUN_DB9DC(x + 4, y + 4);
                row = FUN_DBA05(x + 4, y + 4);
                unit = g_C524[row][col];
                if (unit >= 0 && battle_units[unit].status == 0) {
                    if (battle_units[unit].owner == human_player) {
                        if (g_C582 == unit) {
                            FUN_071FF();
                            FUN_1A147();
                            FUN_181FC(1, &standard_mouse_regions[0]);
                            saved = battle_units[unit].moves;
                            battle_units[unit].moves = FUN_9F12D(unit);
                            savedL = unit_list[battle_units[unit].unit_idx].enchantments;
                            unit_list[battle_units[unit].unit_idx].enchantments =
                                battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
                            FUN_10336(battle_unit, &battle_units[unit], 0x6E);
                            FUN_52040(0x3D, 6, 0x59, 0xAE, 0x75, 0xC2, 2, battle_units[unit].unit_idx);
                            battle_units[unit].moves = saved;
                            unit_list[battle_units[unit].unit_idx].enchantments = savedL;
                            FUN_7AF70();
                            FUN_6D3EE();
                            FUN_224B9(FUN_767A0, 1);
                            FUN_744A0();
                            FUN_F2840();
                            FUN_1A147();
                            FUN_7B617();
                            g_C79C = 1;
                        } else {
                            FUN_6D18C(unit);
                            FUN_6D3EE();
                            g_C79C = 1;
                        }
                    } else {
                        FUN_071FF();
                        FUN_1A147();
                        FUN_181FC(1, &standard_mouse_regions[0]);
                        saved = battle_units[unit].moves;
                        battle_units[unit].moves = FUN_9F12D(unit);
                        savedL = unit_list[battle_units[unit].unit_idx].enchantments;
                        unit_list[battle_units[unit].unit_idx].enchantments =
                            battle_units[unit].combat_enchantments | unit_list[battle_units[unit].unit_idx].enchantments;
                        FUN_10336(battle_unit, &battle_units[unit], 0x6E);
                        FUN_52040(0x3D, 6, 0x59, 0xAE, 0x75, 0xC2, 2, battle_units[unit].unit_idx);
                        battle_units[unit].moves = saved;
                        unit_list[battle_units[unit].unit_idx].enchantments = savedL;
                        FUN_7AF70();
                        FUN_6D3EE();
                        FUN_224B9(FUN_767A0, 1);
                        FUN_744A0();
                        FUN_F2840();
                        FUN_1A147();
                        FUN_7B617();
                        g_C79C = 1;
                    }
                }
            }
            if (key == h14) {
                FUN_071FF();
                redraw = 1;
                FUN_1A147();
                if (battle_units[g_C582].moves > 0 && (battle_units[g_C582].mana >= 3
                        || FUN_7458C(g_C582) == 1 || battle_units[g_C582].charges > 0)) {
                    FUN_7AFEE(g_C582);
                } else if (g_C438 == 1) {
                    sel = ((int (far *)(int, int, int, int))FUN_831CB)(human_player + 20, g_C480,
                        g_C47E, g_C47C);
                    switch (sel) {
                    case 0:
                        FUN_7AAAE(2);
                        break;
                    case 1:
                        break;
                    case 2:
                        g_C438 = 0;
                        g_C406 = 0;
                        break;
                    }
                } else {
                    FUN_7AAAE(1);
                }
                redraw = 1;
                FUN_224B9(FUN_767A0, 1);
                FUN_6D3EE();
                FUN_744A0();
                FUN_F2840();
                FUN_1A147();
                FUN_7B617();
                g_C79C = 1;
                winner = FUN_7B750();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (key == h16) {
                g_C406 = 0;
                FUN_071FF();
                battle_units[g_C582].action = 5;
                FUN_7A80A(human_player);
                FUN_6D3EE();
                g_C79C = 1;
            }
            if (key == h1E) {
                g_C406 = 0;
                FUN_071FF();
                FUN_1A147();
                FUN_799B0();
                FUN_7AF70();
                FUN_224B9(FUN_767A0, 1);
                FUN_6D3EE();
                FUN_744A0();
                FUN_F2840();
                FUN_1A147();
                FUN_7B617();
                g_C79C = 1;
            }
            if (key == h18 || key == h20) {
                g_C406 = 0;
                FUN_071FF();
                battle_units[g_C582].action = 4;
                battle_units[g_C582].moves = 0;
                FUN_7A80A(human_player);
                FUN_6D3EE();
                if (g_C51E == 1) redraw = 1;
                g_C79C = 1;
                winner = FUN_7B750();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (key == -h22) {
                FUN_071FF();
                FUN_1A147();
                saved = battle_units[g_C582].moves;
                battle_units[g_C582].moves = FUN_9F12D(g_C582);
                savedL = unit_list[battle_units[g_C582].unit_idx].enchantments;
                unit_list[battle_units[g_C582].unit_idx].enchantments =
                    battle_units[g_C582].combat_enchantments | unit_list[battle_units[g_C582].unit_idx].enchantments;
                FUN_10336(battle_unit, &battle_units[g_C582], 0x6E);
                FUN_52040(0x3D, 6, 0x59, 0xAE, 0x75, 0xC2, 2, battle_units[g_C582].unit_idx);
                battle_units[g_C582].moves = saved;
                unit_list[battle_units[g_C582].unit_idx].enchantments = savedL;
                FUN_7AF70();
                FUN_6D3EE();
                FUN_224B9(FUN_767A0, 1);
                FUN_F2840();
                FUN_744A0();
                FUN_1A147();
                FUN_7B617();
                g_C79C = 1;
            }
            if (battle_units[g_C582].owner != g_C436) {
                g_C51E = 1;
                g_C406 = 0;
            }
            if (done == 0 && g_C51E == 1 && g_C406 == 0) {
                g_C51E = 0;
                FUN_74699();
                FUN_7A80A(human_player);
                FUN_6D3EE();
                key = -1;
                redraw = 1;
                g_C79C = 1;
                winner = FUN_7B750();
                if (winner != -1) {
                    done = -1;
                    key = 0;
                }
            }
            if (done == 0 && redraw == 0) {
                FUN_767A0();
                FUN_755BB();
                FUN_06DC3();
                FUN_0726C(1);
            }
            redraw = 0;
        }
    }
    FUN_1A147();
    FUN_0F3DE(0, 0xFF);
    FUN_0F3BB(0, 0xDF);
    FUN_0F29D();
    FUN_0F4C8();
    FUN_1E9D3();
    FUN_22515();
    FUN_181FC(1, &standard_mouse_regions[0]);
    FUN_127E3();
    FUN_129A0();
    if (opponent_fled == 1) {
        outcome = 5;
    } else if (winner == human_player) {
        outcome = 1;
    } else if (fled == 1) {
        outcome = 3;
    } else if (g_C51C > 50) {
        outcome = 4;
    } else {
        outcome = 2;
    }
    FUN_129E3();
    FUN_1291A();
    FUN_24A57();
    FUN_DBAA0();
    FUN_3A631();
    FUN_07246();
    FUN_0726C(1);
    FUN_45064();
    FUN_9BCE0(winner, p14, p16, outcome);
    if (winner == g_C586) {
        return 1;
    } else {
        return 0;
    }
}

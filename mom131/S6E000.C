/*
 * FUN_6F0F9: draws the victory animation and timed text, then advances g_C5C8.
 * FUN_6E80F: draws the conquest animation for g_C5C8, plays its sound when needed, draws text_buf, and advances the frame.
 * FUN_6F78B: draws g_C5D0 and g_C5CA, configures text drawing, draws text_buf, and advances g_C5C8.
 * FUN_6F66A: displays the Spell of Return casting animation until a key press or 40 frames pass.
 * FUN_6F3F4: updates display state, draws the indexed defeat_frames entry if its index is below 27, and advances g_C5C8 and g_C5BC.
 * FUN_6EDAF: returns 1 if no entries from 1 to num_players-1 have f_03 equal to 1 or occur in city_list's f_12 fields; otherwise returns 0.
 * FUN_6ED67: draws g_C5CE, g_C5D2 unless g_C5C2 is 5, and g_C5D0 at fixed positions.
 * FUN_6ED16: unless g_C5C2 is 5 (then returns 0), draws g_C5D4, calls FUN_15C35, and draws g_C5D2 and g_C5D0.
 * FUN_6E9EA: unless g_C5C2 is 5 (then returns 0), draws g_C5CE, g_C5D2 and g_C5D0 like FUN_6E90E, calls FUN_1291A, then loads the WIZLAB and CONQUEST images for the wizards g_C5C4 and g_C5C2 and, if sound_effects is 1, the SOUNDFX sound 0x22 or 0x23 picked by g_C5C4's wizard.
 * FUN_6EBC1(mode): unless g_C5C2 is 5 (then returns 0), with mode 1 draws g_C5D4 at (0x45, 0x4B) and g_C5CC at (0xB1, 0x3E); otherwise draws g_C5CC, sets its frame to its FUN_13DA9 count - 1, and draws g_C5CA at (0x42, 0x10) 1 to 4 times by its FUN_13DA9 count (after FUN_13D2C(g_C5CA, 0) for counts 1-3); then draws g_C5D2 and g_C5D0 via FUN_13A01.
 * FUN_6E3DC(winner, loser): unless only the winner is 5 (then returns 0), plays the conquest scene: builds the "<loser> banishes/defeats <winner>" or "Raiders destroy <winner> fortress." text in text_buf, loads the WIZLAB/CONQUEST images and MUSIC, animates via FUN_6E80F until a key or g_C5C8 passes 30, then restores the screen.
 * FUN_6E000(loser, winner, city): eliminates wizard loser (unless they still hold 2+ cities and FUN_6F48A declines): gives city to winner, clears loser's city marks, units, magic_nodes entries, f_482 and diplomacy (f_128/f_158), hands half of loser's f_356/f_25C to winner, plays the FUN_6E3DC scene, and ends the game via FUN_6F208 (player lost) or FUN_6EE2F (all rivals gone) then FUN_076FA("MAGIC.EXE", "JENNY", "", "").
 * FUN_6EE2F(player): plays the victory scene: reloads city_list, draws the WIN background and the portrait picked by player's wizard, loads the WIN images into g_C5BE/g_C5C0, calls FUN_15BC0("WIN", 2) and (if background_music is 1) MUSIC 0x6D, animates via FUN_6F0F9 until a key or g_C5C8 passes 90, then restores the screen.
 * FUN_6F208(player): plays the defeat scene: loads the LOSE image picked by player's wizard into g_C5BE, a g_998E buffer into g_C5BA, FUN_15BC0("LOSE", 0) and (if background_music is 1) MUSIC 0x6E, animates via FUN_6F3F4 until a key or g_C5C8 passes 45, then restores the screen.
 * FUN_6F48A(player, winner): sets player's f_52 to 0xD6 and f_4E/f_50 via FUN_9807C; a non-human player with FUN_9801A + FUN_BDED6 below 40 or f_25C below 1 returns 99; otherwise clears wizard_fortresses f_03, gives winner 5 f_24, halves player's f_25C and gives it via FUN_404EC, plays the FUN_6E3DC scene, sours relations (FUN_65F71 -20) with the rest, then asks the human player whether to resign ("There are at least N turns remaining...") and returns the answer, or for another non-raider player casts the Spell Of Return (FUN_6F66A, FUN_A3D26) and returns 0.
 * FUN_6E90E: draws g_C5D4 at (0x45, 0x4B) via FUN_13913, then with FUN_0B250 set to the full screen draws g_C5CE, g_C5D2 (unless g_C5C2 is 5) and g_C5D0 via FUN_13A01 at positions that shift with g_C5C8.
 */
#include "MOM.H"
int g_C58C;
int g_C58E;
int g_C590;
int g_C592;
int g_C594;
int g_C596;
int g_C598;
int g_C59A;
int g_C59C;
int g_C59E;
int g_C5A0;
int g_C5A2;
int g_C5A4;
int g_C5A6;
int g_C5A8[9];
int g_C5BA;
int g_C5BC;
int g_C5BE;
int g_C5C0;
int g_C5C2;
int g_C5C4;
int g_C5C6;
int g_C5C8;
int g_C5CA;
int g_C5CC;
int g_C5CE;
int g_C5D0;
int g_C5D2;
int g_C5D4;
struct Defeat_Frame defeat_frames[27] = {{0, 90, 0, 100, 0}, {12, 73, 10, 100, 0}, {25, 57, 20, 100, 0}, {32, 45, 30, 100, 0}, {40, 29, 40, 100, 0}, {42, 15, 50, 100, 0}, {55, 3, 60, 100, 0}, {77, -4, 70, 100, 0}, {119, -10, 80, 95, 0}, {147, -8, 90, 90, 0}, {170, -5, 100, 85, 0}, {190, 7, 110, 80, 0}, {212, 19, 120, 75, 0}, {218, 40, 130, 70, 0}, {227, 59, 140, 65, 0}, {217, 79, 150, 60, 0}, {212, 97, 160, 55, 0}, {196, 106, 170, 50, 0}, {179, 113, 180, 45, 0}, {160, 109, 190, 40, 0}, {145, 105, 200, 35, 0}, {135, 100, 210, 30, 0}, {130, 94, 220, 25, 0}, {135, 87, 230, 20, 0}, {147, 87, 240, 15, 0}, {152, 89, 250, 10, 0}, {159, 98, 0x104, 5, 0}};
void far FUN_6E000(int loser, int winner, int city)
{
    int k;
    int n;
    signed char *q;
    signed char far *p;
    int count;
    int r;
    int units[9];
    register int i;

    count = 0;
    for (i = 0; i < g_BD94 && count < 2; i++) {
        if (city_list[i].owner == loser) {
            count++;
        }
    }
    r = 0;
    if (count > 1) {
        r = FUN_6F48A(loser, winner);
    }
    if (count >= 2 && r < 1) {
        return;
    }
    if (city != -1) {
        city_list[city].owner = winner;
    }
    wizard_fortresses[loser].active = 0;
    wizard_records[winner].fame += 5;
    for (i = 0; i < g_BD94; i++) {
        p = (signed char far *)city_list[i].city_spells;
        for (k = 0; k < 26; k++) {
            if (p[k] > 0 && p[k] - 1 == loser) {
                p[k] = 0;
            }
        }
        if (city_list[i].owner == loser) {
            FUN_4533A(i, &n, units);
            for (k = 0; k < n; k++) {
                if (unit_list[units[k]].owner == loser) {
                    if (unit_types[unit_list[units[k]].unit_type].abilities & 1) {
                        FUN_96984(units[k], 1);
                    } else if (unit_list[units[k]].hero_idx != -1) {
                        FUN_96984(units[k], 1);
                    } else {
                        unit_list[units[k]].owner = 5;
                    }
                }
            }
            if (city_list[i].owner != g_BD8C) {
                city_list[i].owner = 5;
            }
        }
    }
    for (i = 0; i < 30; i++) {
        if (magic_nodes[i].owner == loser) {
            magic_nodes[i].owner = -1;
            magic_nodes[i].f_2E = 0;
        }
    }
    FUN_40478(winner, wizard_records[loser].gold / 2);
    FUN_404EC(winner, wizard_records[loser].mana / 2);
    for (i = 0; i < g_BD92; i++) {
        if (unit_list[i].owner == loser) {
            FUN_96984(i, 1);
        }
    }
    q = wizard_records[loser].enchantments;
    for (i = 0; i < 24; i++) {
        q[i] = 0;
    }
    if (r != 1) {
        FUN_6E3DC(loser, winner);
    }
    for (i = 0; i < num_players; i++) {
        wizard_records[i].treaty[loser] = 0;
        wizard_records[loser].treaty[i] = 0;
        wizard_records[i].contacted[loser] = 0;
        wizard_records[loser].contacted[i] = 0;
        if (i != loser && i != winner) {
            FUN_65F71(-40, winner, i, 7, 0, 0);
        }
    }
    FUN_A3D26(winner, loser);
    if (loser == g_BD8C) {
        FUN_6F208(loser);
        FUN_7CDC0();
        FUN_07241();
        FUN_076FA("MAGIC.EXE", "JENNY", "", "");
    } else if (FUN_6EDAF() == 1) {
        FUN_6EE2F(g_BD8C);
        FUN_7CDC0();
        FUN_07241();
        FUN_076FA("MAGIC.EXE", "JENNY", "", "");
    }
}

int far FUN_6E3DC(int winner, int loser)
{
    int done;
    int b;
    int a;
    int h;
    int count;
    char buf[4];
    register int i;

    strcpy(buf, " ");
    if (loser != 5 && winner == 5) {
        return 0;
    }
    if (loser == g_BD8C) {
        FUN_10468(winner, wizard_records[g_BD8C].pad354);
    }
    g_C5C4 = winner;
    g_C5C2 = loser;
    FUN_24A57();
    FUN_181FC(1, &standard_mouse_regions[1]);
    FUN_1E9D3();
    FUN_06E38();
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_225C1();
    count = 0;
    for (i = 0; i < g_BD94 && count < 2; i++) {
        if (city_list[i].owner == g_C5C4) {
            count++;
        }
    }
    FUN_0F19E(3, -1);
    FUN_0F818();
    FUN_1278A();
    i = FUN_08266("WIZLAB", 0x13, g_998E);
    FUN_13913(0, 0, i);
    FUN_1291A();
    FUN_129A0();
    text_buf = FUN_07AD2(100);
    text_part_buf = FUN_07B09(100);
    if (g_C5C2 != 5) {
        strcpy(text_buf, wizard_records[loser].name);
        strcat(text_buf, buf);
        if (count > 1) {
            strcat(text_buf, "banishes");
        } else {
            strcat(text_buf, "defeats");
        }
        strcat(text_buf, buf);
        strcat(text_buf, wizard_records[winner].name);
    } else {
        strcpy(text_buf, "Raiders");
        strcat(text_buf, buf);
        strcat(text_buf, "destroy");
        strcat(text_buf, buf);
        strcpy(text_part_buf, wizard_records[winner].name);
        if (count > 1) {
            FUN_40624(text_part_buf);
            strcat(text_buf, text_part_buf);
            strcat(text_buf, buf);
            strcat(text_buf, "fortress");
        } else {
            strcat(text_buf, text_part_buf);
        }
        strcat(text_buf, ".");
    }
    g_C5D4 = FUN_08266("WIZLAB", wizard_records[winner].portrait, g_998E);
    g_C5D2 = FUN_08283("CONQUEST", wizard_records[loser].portrait, g_998E);
    g_C5D0 = FUN_08283("CONQUEST", 0xE, g_998E);
    g_C5CE = FUN_08283("CONQUEST", 0xF, g_998E);
    FUN_15BC0("CONQUEST", 0x11);
    if (background_music == 1) {
        i = 0x6D;
        if (winner == g_BD8C) {
            i = 0x6E;
        }
        h = FUN_08266("MUSIC", i, g_9390);
        FUN_2467B(h);
    }
    FUN_224B9(FUN_6E80F, 6);
    g_C5C8 = 0;
    done = 0;
    for (i = 0; i < 3; i++) {
        FUN_07246();
        FUN_6E80F();
        g_C5C8 = 0;
        FUN_06DC3();
        FUN_0726C(5);
    }
    g_C5C8 = 0;
    FUN_1FC82(3);
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        a = FUN_1DCC9(0, 0, 0x13F, 0xC7, "\033", -1);
        b = FUN_1FC38();
        if (b == a) {
            done = -1;
        }
        if (g_C5C8 > 30) {
            done = -1;
        }
        if (done == 0) {
            FUN_6E80F();
            FUN_06DC3();
            FUN_0726C(5);
        }
    }
    FUN_24A57();
    FUN_1E9D3();
    FUN_0B2A7();
    FUN_1E9D3();
    FUN_22515();
    FUN_06E38();
    FUN_0F19E(0, -1);
    FUN_0F4C8();
    FUN_0F3DE(0, 0xFF);
    FUN_0F3BB(0, 0xDF);
    FUN_0F29D();
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_225C1();
    FUN_181FC(1, &standard_mouse_regions[0]);
    FUN_45064();
}

void far FUN_6E80F(void)
{
    FUN_1278A();
    FUN_0B2A7();
    FUN_1295D();
    if (g_C5C8 == 0) {
        FUN_13913(0x45, 0x4B, g_C5D4);
    }
    if (g_C5C8 > 0) {
        if (g_C5C8 < 7) {
            FUN_6E90E();
        } else {
            if (g_C5C8 == 7) {
                FUN_6E9EA();
            }
            if (g_C5C8 < 11) {
                FUN_6EBC1(1);
            } else if (g_C5C8 < 19) {
                if (g_C5C2 != 5 && g_C5C8 == 11 && sound_effects == 1) {
                    FUN_2467B(g_C5C6);
                }
                FUN_6ED16();
            } else if (g_C5C8 < 23) {
                FUN_6EBC1(0);
            }
        }
    }
    if (g_C5C8 > 6 && g_C5C2 == 5) {
        FUN_13913(0x45, 0x4B, g_C5D4);
        FUN_6ED67();
    }
    FUN_0C602(5, 5, 0, 0);
    FUN_0C62F(1);
    FUN_0CA11(0xA0, 6, text_buf);
    g_C5C8++;
}

void far FUN_6E90E(void)
{
    int x;
    int y;

    FUN_13913(0x45, 0x4B, g_C5D4);
    FUN_0B250(0, 0, 0x13F, 0xC7);
    x = 0x42 - (g_C5C8 - 1) * 11;
    y = -(g_C5C8 + 5);
    FUN_13A01(x + 0xFC, y + 0x58, g_C5CE);
    if (g_C5C2 != 5) {
        x = 0x5A - (g_C5C8 - 1) * 15;
        y = 0x4E - (g_C5C8 - 1) * 13;
        FUN_13A01(x + 0xD0, y + 0x3C, g_C5D2);
    }
    x = 0x1E - (g_C5C8 - 1) * 5;
    y = 0x3C - (g_C5C8 - 1) * 10;
    FUN_13A01(x + 0x64, y + 0x78, g_C5D0);
}

int far FUN_6E9EA(void)
{
    int x;
    int y;
    int sound;

    if (g_C5C2 == 5) {
        return 0;
    }
    FUN_0B250(0, 0, 0x13F, 0xC7);
    x = 0x42 - (g_C5C8 - 1) * 11;
    y = -(g_C5C8 + 5);
    FUN_13A01(x + 0xFC, y + 0x58, g_C5CE);
    x = 0x5A - (g_C5C8 - 1) * 15;
    y = 0x4E - (g_C5C8 - 1) * 13;
    FUN_13A01(x + 0xD0, y + 0x3C, g_C5D2);
    x = 0x1E - (g_C5C8 - 1) * 5;
    y = 0x3C - (g_C5C8 - 1) * 10;
    FUN_13A01(x + 0x64, y + 0x78, g_C5D0);
    FUN_1291A();
    g_C5D4 = FUN_08266("WIZLAB", wizard_records[g_C5C4].portrait, g_998E);
    g_C5D2 = FUN_08283("CONQUEST", wizard_records[g_C5C2].portrait + 0x21, g_998E);
    g_C5CA = FUN_08283("CONQUEST", wizard_records[g_C5C4].portrait + 0x12, g_998E);
    g_C5CC = FUN_08283("CONQUEST", 0x10, g_998E);
    g_C5D0 = FUN_08283("CONQUEST", 0x20, g_998E);
    if (sound_effects == 1) {
        switch (wizard_records[g_C5C4].portrait) {
        case 2:
        case 9:
        case 11:
        case 13:
            sound = 0x22;
            break;
        default:
            sound = 0x23;
            break;
        }
        g_C5C6 = FUN_08283("SOUNDFX", sound, g_998E);
    }
}

int far FUN_6EBC1(int mode)
{
    int frames;
    int n;

    if (g_C5C2 == 5) {
        return 0;
    }
    frames = FUN_13DBE(g_C5CC);
    n = FUN_13DA9(g_C5CC);
    if (mode == 1) {
        FUN_13913(0x45, 0x4B, g_C5D4);
        FUN_13913(0xB1, 0x3E, g_C5CC);
    } else {
        FUN_13913(0xB1, 0x3E, g_C5CC);
        FUN_13D2C(g_C5CC, n - 1);
        n = FUN_13DA9(g_C5CA);
        switch (n) {
        case 0:
            FUN_13913(0x42, 0x10, g_C5CA);
            break;
        case 1:
            FUN_13D2C(g_C5CA, 0);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            break;
        case 2:
            FUN_13D2C(g_C5CA, 0);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            break;
        case 3:
            FUN_13D2C(g_C5CA, 0);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            FUN_13913(0x42, 0x10, g_C5CA);
            break;
        }
    }
    FUN_13A01(0xD0, 0x3C, g_C5D2);
    FUN_13A01(0x64, 0x78, g_C5D0);
}

int far FUN_6ED16(void)
{
    if (g_C5C2 == 5) {
        return 0;
    }
    FUN_13913(0x45, 0x4B, g_C5D4);
    FUN_15C35();
    FUN_13A01(0xD0, 0x3C, g_C5D2);
    FUN_13A01(0x64, 0x78, g_C5D0);
}

void far FUN_6ED67(void)
{
    FUN_13A01(0xFC, 0x58, g_C5CE);
    if (g_C5C2 != 5) {
        FUN_13A01(0xD0, 0x3C, g_C5D2);
    }
    FUN_13A01(0x64, 0x78, g_C5D0);
}

int far FUN_6EDAF(void)
{
    int j;
    int n;
    register int i;
    register int count;

    count = 0;
    for (i = 1; i < num_players; i++) {
        if (wizard_fortresses[i].active == 1) {
            count++;
        } else {
            n = 0;
            for (j = 0; j < g_BD94 && n < 2; j++) {
                if (city_list[j].owner == i) {
                    n++;
                }
            }
            if (n > 0) {
                count++;
            }
        }
    }
    if (count == 0) {
        return 1;
    } else {
        return 0;
    }
}

void far FUN_6EE2F(int player)
{
    int done;
    int b;
    int a;
    int h;
    register int n;
    register int pic;

    FUN_DBB1E();
    city_list = (struct City_Data far *)FUN_07F20(FUN_07D1E(g_9D20, 0x2CA));
    FUN_24A57();
    FUN_181FC(1, &standard_mouse_regions[1]);
    FUN_1E9D3();
    FUN_06E38();
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_225C1();
    FUN_0F19E(5, -1);
    FUN_0F818();
    FUN_1278A();
    pic = FUN_08266("WIN", 0, g_998E);
    FUN_13913(0, 0, pic);
    switch (wizard_records[player].portrait) {
    case 1:
        n = 0x14;
        break;
    case 2:
        n = 0x13;
        break;
    case 5:
        n = 0x15;
        break;
    case 7:
        n = 0x16;
        break;
    case 9:
    case 11:
    case 13:
        n = 0x12;
        break;
    default:
        n = 0x11;
        break;
    }
    pic = FUN_08266("WIN", n, g_998E);
    FUN_13913(0x16, 0x8F, pic);
    FUN_1291A();
    FUN_129A0();
    g_C5BE = FUN_08266("WIN", wizard_records[player].portrait + 3, g_998E);
    g_C5C0 = FUN_08266("WIN", 1, g_9D20);
    FUN_15BC0("WIN", 2);
    if (background_music == 1) {
        pic = 0x6D;
        h = FUN_08266("MUSIC", pic, g_9390);
        FUN_2467B(h);
    }
    FUN_224B9(FUN_6F0F9, 4);
    done = 0;
    g_C5C8 = 0;
    FUN_1FC82(3);
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        a = FUN_1DCC9(0, 0, 0x13F, 0xC7, "\033", -1);
        b = FUN_1FC38();
        if (b == a) {
            done = -1;
        }
        if (g_C5C8 > 90) {
            done = -1;
        }
        if (done == 0) {
            FUN_6F0F9();
            FUN_06DC3();
            FUN_0726C(4);
        }
    }
    FUN_24A57();
    FUN_1E9D3();
    FUN_0B2A7();
    FUN_1E9D3();
    FUN_22515();
    FUN_06E38();
    FUN_0F19E(0, -1);
    FUN_0F4C8();
    FUN_0F3DE(0, 0xFF);
    FUN_0F3BB(0, 0xDF);
    FUN_0F29D();
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_225C1();
    FUN_181FC(1, &standard_mouse_regions[0]);
    FUN_45064();
    FUN_DBAA0();
}

void far FUN_6F0F9(void)
{
    int n;
    char buf[4];
    register int i;

    strcpy(buf, " ");
    FUN_1278A();
    FUN_0B2A7();
    FUN_1295D();
    n = FUN_13DA9(g_C5BE);
    FUN_13D2C(g_C5BE, 0);
    for (i = 0; i <= n; i++) {
        FUN_13913(0x5D, 2, g_C5BE);
    }
    FUN_13913(0, 0, g_C5C0);
    FUN_15C35();
    FUN_0C602(5, 5, 0, 0);
    FUN_0C62F(0);
    if (g_C5C8 < 15) {
        strcpy(text_buf, "Having conquered both the");
    } else if (g_C5C8 < 30) {
        strcpy(text_buf, "world of Arcanus and Myrror,");
    } else if (g_C5C8 < 45) {
        strcpy(text_buf, "I and only I, remain the one");
    } else if (g_C5C8 < 60) {
        strcpy(text_buf, "and true Master of Magic.");
    }
    FUN_0CA11(0xA0, 0xB4, text_buf);
    g_C5C8++;
}

void far FUN_6F208(int player)
{
    int b;
    int a;
    int h;
    register int done;

    FUN_24A57();
    FUN_181FC(1, &standard_mouse_regions[1]);
    FUN_1E9D3();
    FUN_06E38();
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_225C1();
    FUN_0F19E(6, -1);
    FUN_0F818();
    FUN_1278A();
    g_C5BC = 0;
    g_C5BE = FUN_08266("LOSE", wizard_records[player].portrait + 1, g_998E);
    g_C5BA = FUN_07E1C(g_998E, 0x190);
    FUN_15BC0("LOSE", 0);
    if (background_music == 1) {
        h = FUN_08266("MUSIC", 0x6E, g_9390);
        FUN_2467B(h);
    }
    FUN_224B9(FUN_6F3F4, 4);
    done = 0;
    g_C5C8 = 0;
    FUN_1FC82(3);
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        a = FUN_1DCC9(0, 0, 0x13F, 0xC7, "", -1);
        b = FUN_1FC38();
        if (b == a) {
            done = -1;
        }
        if (g_C5C8 > 45) {
            done = -1;
        }
        if (done == 0) {
            FUN_6F3F4();
            FUN_06DC3();
            FUN_0726C(4);
        }
    }
    FUN_24A57();
    FUN_1E9D3();
    FUN_0B2A7();
    FUN_1E9D3();
    FUN_22515();
    FUN_06E38();
    FUN_0F19E(0, -1);
    FUN_0F4C8();
    FUN_0F3DE(0, 0xFF);
    FUN_0F3BB(0, 0xDF);
    FUN_0F29D();
    FUN_1278A();
    FUN_0B9E0(0, 0, 0x13F, 0xC7, 0);
    FUN_225C1();
    FUN_181FC(1, &standard_mouse_regions[0]);
    FUN_45064();
}

void far FUN_6F3F4(void)
{
    int x;
    int y;

    FUN_1278A();
    FUN_15C35();
    if (g_C5BC < 27) {
        x = defeat_frames[g_C5BC].x;
        y = defeat_frames[g_C5BC].y;
        FUN_13BBB(g_C5BE, g_C5BA);
        FUN_15AE7(g_C5BA, defeat_frames[g_C5BC].scale, defeat_frames[g_C5BC].scale);
        FUN_13DFC(x, y, defeat_frames[g_C5BC].angle, g_C5BA);
    }
    g_C5C8++;
    g_C5BC++;
}

int far FUN_6F48A(int player, int winner)
{
    int i;
    int r;
    int turns;
    char buf[4];
    char num[50];

    strcpy(buf, " ");
    wizard_records[player].casting_spell = 0xD6;
    wizard_records[player].casting_cost_left = FUN_9807C(player, 0xD6, 0);
    wizard_records[player].casting_cost = FUN_9807C(player, 0xD6, 0);
    turns = wizard_records[player].casting_cost_left / wizard_records[player].skill;
    if (player != g_BD8C) {
        if (FUN_9801A(player) + FUN_BDED6(player) < 40 || wizard_records[player].mana < 1) {
            return 99;
        }
    }
    wizard_fortresses[player].active = 0;
    wizard_records[winner].fame += 5;
    wizard_records[player].mana = wizard_records[player].mana / 2;
    FUN_404EC(winner, wizard_records[player].mana);
    FUN_6E3DC(player, winner);
    for (i = 0; i < num_players; i++) {
        if (i != player && i != winner) {
            FUN_65F71(-20, winner, i, 7, 0, 0);
        }
    }
    r = 0;
    FUN_4A5D0();
    FUN_B16B3();
    FUN_127E3();
    if (player == g_BD8C) {
        itoa(turns, num, 10);
        strcpy(g_C7FC, "There are at least ");
        strcat(g_C7FC, num);
        strcat(g_C7FC, " turns remaining until you may return. Do you wish to resign?");
        r = FUN_CF300(g_C7FC);
    } else if (player != 5) {
        FUN_1291A();
        FUN_6F66A(player);
        FUN_A3D26(winner, player);
    }
    return r;
}

void far FUN_6F66A(int player)
{
    int b;
    int a;
    char buf[4];
    register int done;

    strcpy(buf, " ");
    text_buf = FUN_07AD2(100);
    strcpy(text_buf, wizard_records[player].name);
    strcat(text_buf, " begins casting the Spell Of Return.");
    g_C5CA = FUN_08266("VORTEX", 0, g_998E);
    g_C5D0 = FUN_08283("CMBTFX", 0x1B, g_998E);
    FUN_224B9(FUN_6F78B, 6);
    g_C5C8 = 0;
    done = 0;
    g_C5C8 = 0;
    FUN_1FC82(3);
    while (done == 0) {
        FUN_07246();
        FUN_1E9D3();
        a = FUN_1DCC9(0, 0, 0x13F, 0xC7, "\033", -1);
        b = FUN_1FC38();
        if (b == a) done = -1;
        if (g_C5C8 > 40) done = -1;
        if (done == 0) {
            FUN_6F78B();
            FUN_06DC3();
            FUN_0726C(5);
        }
    }
    FUN_1E9D3();
    FUN_0B2A7();
    FUN_1E9D3();
    FUN_22515();
}

void far FUN_6F78B(void)
{
    register int x = 0x33;
    register int y = 0x1c;

    FUN_1278A();
    FUN_1295D();
    FUN_13913(x, y, g_C5D0);
    FUN_13913(x + 8, y + 8, g_C5CA);
    FUN_0C62F(0x10);
    FUN_0C54E(4, 4, 0, 0);
    FUN_0C701(0xbe);
    FUN_0E3D1(x + 7, y + 0x72, 0xa5, text_buf, 2);
    g_C5C8++;
}


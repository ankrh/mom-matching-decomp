/*
   FUN_B6960: loads a screen's pictures from the g_6C4A/g_6C53 files (background, a picture by
   record a's f_03 or a's special value, one by wizard_records[b].f_00), draws it and shows it.
   FUN_B6AFF: draws that screen's pictures (g_CA38 raised by animation_frame while it is below 30) and
   prints a caption by g_CA2C: a unit type's name with g_6C5B, or one of three fixed texts.
   FUN_B6C92: plays item b + 13 of the g_6C94 file, sets that screen up for a and c and redraws
   it for 130 or 40 frames (by spell_animations) or until the key FUN_1DCC9 set up is pressed.
   FUN_B6DD9: draws picture 73 of the g_6C9A file and two captions: g_0156's text by
   city_list[g_CA50].f_13 with that record's name, and wizard_records[b]'s name (or g_6CA8) with spell_data[a]'s.
   FUN_B6F75: draws FUN_C60EB's picture for g_CA50, then labels each city_view_areas entry whose g_BF90
   value is g_CA2C: a g_0156 text (f_00 >= 100), or building_data[f_00], with g_6CBA first if
   city_list[g_CA50].f_1F[f_00] is 2.
   FUN_B7148: shows spell b cast on city a by player c: picks g_CA52's picture by the spell, draws
   the FUN_B6DD9/FUN_B6F75 screen, returns 0 if spell_animations is 0, else calls FUN_D1167 at city a's map
   position and redraws 8 frames, or for spell 0x1A 30 frames offset by FUN_0FFA8(i) / 5.
   FUN_B73AF: shows that screen for city a (FUN_B1D29(b) first unless b is 0x1A), sets a click
   area per city_view_areas entry into g_BF90 and redraws it with g_CA2C = FUN_1BDB9() for up to 250
   frames or until a key.
   FUN_B753F: loads pictures for unit type a and record b: g_6CC4 by wizard_records[b].f_00, g_6CCC 18,
   two 0x302 buffers, then by g_CA12/spell_animations the g_6CD5 picture f_20 + 15 (23/24/41 for 199/75/209)
   or g_6CDC 1, and g_6CD5 54 or 55, passed to FUN_13D92 except when g_CA12 < 10.
   FUN_B76DE: unless g_CA4C is 1, draws that unit screen's frame by stage g_CA12 (if spell_animations), with
   a caption g_6CE5 or wizard_records[g_CA50]'s name + g_6D03, and from g_CA12 34 spell_data[cur_spell]'s name.
   FUN_B79D0: plays the g_6C94 item for unit type b (40, or its f_20 + 19), loads FUN_B753F's
   pictures for b and record a and draws FUN_B76DE's screen for 120 stages (reloading at 10/20/30)
   or until the key FUN_1DCC9 set up is pressed.
   FUN_B7BA5: draws a four-slot panel (g_6D10 picture 72 if a is 0x3A, else 0), one g_6D1F
   picture per wizard_records record by f_00 * 5 + f_16, or g_6D19 6/51 by wizard_fortresses[i + 1].f_03, then FUN_08C3F.
   FUN_B7D85: labels that panel's slots with g_35A4's relation text for wizard_records[i + 1] (or, when
   cur_spell is 0x3A, unit spell_data[f_52]'s name and f_50 - f_4E), then prints the caption g_6D33 +
   spell_data[cur_spell]'s name, or wizard_records[g_CA50]'s name + a text by that unit's f_20 and g_CA12.
   FUN_B8101: lets the player pick a slot of that panel for unit a (0x3A costs f_50 - f_4E of
   wizard_records[0].f_25C, the slot's negated key calls FUN_56D20), then by a's f_20 applies it and animates g_9130 there.
 */
#include "MOM.H"
int g_CA32;
int g_CA34;
int g_CA36;
int g_CA38;
int g_CA3A;
int g_CA3C;
int g_CA3E;
int g_CA40;
int g_CA42;
int g_CA44;
char g_CA46[6];
int g_CA4C;
int g_CA4E;
int g_CA50;
int g_CA52;
char g_6C4A[8] = "Spellscr";
char g_6C52[1] = {0};
char g_6C53[8] = "Monster";
char g_6C5B[10] = " Summoned";
char g_6C65[15] = "Item Enchanted";
char g_6C74[14] = "Hero Summoned";
char g_6C82[18] = "Champion Summoned";
char g_6C94[6] = "Music";
char g_6C9A[9] = "spellscr";
char g_6CA3[5] = " of ";
char g_6CA8[10] = "You cast ";
char g_6CB2[8] = " casts ";
char g_6CBA[10] = "Destroyed";
char g_6CC4[8] = "moodwiz";
char g_6CCC[9] = "BACKGRND";
char g_6CD5[7] = "Specfx";
char g_6CDC[9] = "Diplomac";
char g_6CE5[30] = "You have completed casting...";
char g_6D03[13] = " has cast...";
char g_6D10[9] = "SPELLSCR";
char g_6D19[6] = "MAGIC";
char g_6D1F[7] = "Lilwiz";
char g_6D26[9] = "hlpentry";
char g_6D2F[4] = " MP";
char g_6D33[21] = "Choose target for a ";
char g_6D48[7] = " spell";
char g_6D4F[24] = " has been spell blasted";
char g_6D67[8] = " loses ";
char g_6D6F[27] = " points of casting ability";

void far FUN_B6960(int a, int b)
{
    int pic;
    int handle;

    if (a < 0) {
        pic = 15;
    } else {
        pic = unit_types[a].race;
    }
    pic = pic + 46;
    FUN_07CC2(g_998E);
    g_CA3C = FUN_08283(g_6C4A, 9, g_998E);
    handle = FUN_08283(g_6C4A, pic, g_998E);
    FUN_138DC(handle);
    FUN_1278A();
    FUN_44927();
    FUN_13913(30, 42, g_CA3C);
    FUN_1291A();
    FUN_07CF0(g_998E);
    FUN_07CC2(g_998E);
    g_CA3E = FUN_08283(g_6C4A, 10, g_998E);
    g_CA3A = FUN_08283(g_6C4A, 11, g_998E);
    if (a > 0) {
        g_CA38 = FUN_08283(g_6C53, a - spell_data[201].f_20.w, g_998E);
    } else {
        if (a == -1) {
            g_CA38 = FUN_08283(g_6C53, 46, g_998E);
        }
        if (a == -2 || a == -20) {
            g_CA38 = FUN_08283(g_6C53, 45, g_998E);
        }
        if (a == -3 || a == -30) {
            g_CA38 = FUN_08283(g_6C53, 44, g_998E);
        }
    }
    casting_wizard_picture = FUN_08283(g_6C4A, wizard_records[b].portrait + 46, g_998E);
    handle = FUN_08283(g_6C4A, pic, g_998E);
    FUN_138DC(handle);
    FUN_0F818();
}

void far FUN_B6AFF(void)
{
    register int x;
    register int y;

    x = 30;
    y = 42;
    FUN_1295D();
    FUN_0B250(x + 7, y + 8, 319, 199);
    FUN_13A01(x + 8, y + 3, casting_wizard_picture);
    FUN_13913(x + 55, y + 54, g_CA3E);
    FUN_0B250(0, 0, 319, y + 105);
    if (animation_frame < 30 && spell_animations == 1 && g_CA50 == 0) {
        FUN_13A01(x + 76, y + 110 - animation_frame * 3, g_CA38);
    } else {
        FUN_13A01(x + 76, y + 18, g_CA38);
    }
    FUN_13913(x + 64, y + 80, g_CA3A);
    FUN_0C62F(16);
    FUN_0C54E(4, 4, 0, 0);
    FUN_0C701(190);
    if (g_CA2C > 0) {
        strcpy(g_C7FC, unit_types[spell_data[wizard_records[g_CA50].casting_spell].f_20.w].name);
        strcat(g_C7FC, g_6C5B);
    } else if (g_CA2C == -1) {
        strcpy(g_C7FC, g_6C65);
    } else if (g_CA2C > -10) {
        strcpy(g_C7FC, g_6C74);
    } else {
        strcpy(g_C7FC, g_6C82);
    }
    FUN_0CA11(x + 90, y + 117, g_C7FC);
}

void far FUN_B6C92(int a, int b, int c)
{
    int done_key;
    int key;
    int limit;

    FUN_24A57();
    g_9134 = FUN_08266(g_6C94,b + 13, g_9390);
    if (background_music == 1) {
        FUN_2467B(g_9134);
    }
    animation_frame = 0;
    g_CA50 = c;
    g_CA2C = a;
    FUN_4A5D0();
    FUN_B16B3();
    FUN_B6960(a, c);
    FUN_224B9(FUN_B6AFF, 2);
    screen_transition = 3;
    FUN_1E9D3();
    done_key = FUN_1DCC9(0, 0, 319, 199, g_6C52, -1);
    if (spell_animations == 1) {
        limit = 130;
    } else {
        limit = 40;
    }
    g_CA4C = 0;
    for (animation_frame = 0; animation_frame < limit && g_CA4C == 0; animation_frame++) {
        FUN_07246();
        key = FUN_1FC38();
        if (key == done_key) {
            g_CA4C = 1;
        }
        FUN_1278A();
        FUN_B6AFF();
        FUN_06DC3();
        FUN_0726C(2);
        screen_transition = 0;
    }
    FUN_22515();
    FUN_B16CC();
    FUN_24A57();
    FUN_07CF0(g_998E);
    FUN_45064();
    FUN_181FC(1, c == 0 ? &standard_mouse_regions[0] : &standard_mouse_regions[2]);
}

void far FUN_B6DD9(int a, int b)
{
    char name[26];

    FUN_127E3();
    g_946C = FUN_08266(g_6C9A, 73, g_998E);
    FUN_1278A();
    FUN_13913(53, 38, g_946C);
    FUN_0C62F(17);
    FUN_0C54E(5, 5, 0, 0);
    strcpy(g_C7FC, g_0156[city_list[g_CA50].size]);
    strcat(g_C7FC, g_6CA3);
    FUN_08211(name, 0, &city_list[g_CA50]);
    strcat(g_C7FC, name);
    FUN_0CA11(160, 44, g_C7FC);
    FUN_0C62F(17);
    FUN_0C54E(4, 4, 0, 0);
    FUN_0C701(24);
    if (b == 0) {
        strcpy(g_C7FC, g_6CA8);
    } else {
        strcpy(g_C7FC, wizard_records[b].name);
        strcat(g_C7FC, g_6CB2);
    }
    FUN_08211(name, 0, &spell_data[a]);
    strcat(g_C7FC, name);
    FUN_0CA11(160, 164, g_C7FC);
    FUN_1291A();
    FUN_07AAB();
    g_BF90 = FUN_07AD2(144);
}

void far FUN_B6F75(void)
{
    int x;
    int y;
    int i;

    x = 53;
    y = 38;
    FUN_1295D();
    FUN_C60EB(g_CA50, x + 5, y + 27, g_CA52, g_CA52);
    for (i = 0; i < g_BF8E; i++) {
        if (((int *)g_BF90)[i] == g_CA2C) {
            FUN_0C5D5(1, 0, 0, 0);
            FUN_0C701(8);
            if (city_view_areas[i].building >= 100) {
                FUN_0CA11(city_view_areas[i].label_x, city_view_areas[i].label_y, g_0156[city_view_areas[i].building - 94]);
            } else if (city_list[g_CA50].buildings[city_view_areas[i].building] == 2) {
                FUN_0C5D5(1, 2, 0, 0);
                FUN_0C701(166);
                FUN_0CA11(city_view_areas[i].label_x, city_view_areas[i].label_y, g_6CBA);
                FUN_0C88F(city_view_areas[i].label_x, city_view_areas[i].label_y + 6, &building_data[city_view_areas[i].building]);
            } else {
                FUN_0C88F(city_view_areas[i].label_x, city_view_areas[i].label_y, &building_data[city_view_areas[i].building]);
            }
        }
    }
}

int far FUN_B7148(int a, int b, int c)
{
    int x;
    int y;
    int n;
    register int i;

    FUN_24A57();
    if (spell_data[b].type == 3) {
        n = 6;
    } else {
        n = 0;
    }
    FUN_B1904(b, n);
    if (background_music == 1) {
        FUN_2467B(g_9134);
    }
    g_CA4E = 1;
    g_CA50 = a;
    g_CA2C = -1000;
    switch (b) {
    case 0x1c:
    case 0xd6:
        g_CA52 = 0x68;
        break;
    case 0x25:
        g_CA52 = 0x65;
        break;
    case 0x94:
        g_CA52 = 0x66;
        break;
    case 0x99:
        g_CA52 = 0x67;
        break;
    case 0xcb:
        g_CA52 = 0x64;
        break;
    case 0xa3:
        g_CA52 = 0x69;
        break;
    case 0x92:
        g_CA52 = 0x6a;
        break;
    default:
        g_CA52 = 0;
        break;
    }
    FUN_B6DD9(b, c);
    FUN_07DE7(g_998E);
    FUN_224B9(FUN_B6F75, 2);
    g_CA4E = 0;
    FUN_1278A();
    FUN_B6F75();
    FUN_129A0();
    g_CA4E = 1;
    FUN_1278A();
    FUN_B6F75();
    g_CA4E = 0;
    if (spell_animations == 0) {
        return 0;
    } else {
        x = city_list[a].x;
        y = city_list[a].y;
        FUN_50C2C(g_BD8A, g_BD88, &x, &y);
        FUN_D1167(0x35, 0x26, 0x10c, 0xa2, x, y, x + 0x14, y + 0x12, 0);
        FUN_1278A();
        FUN_129E3();
        FUN_1291A();
        FUN_06DC3();
        if (b == 0x1a) {
            FUN_B1D29(b);
            FUN_1278A();
            FUN_B6F75();
            FUN_1291A();
            if (g_9132 != -1) {
                FUN_2467B(g_9132);
            }
            for (i = 35; i > 5; i--) {
                FUN_124D9(FUN_0FFA8(i) / 5, FUN_0FFA8(i) / 5);
                FUN_06DC3();
            }
            FUN_1278A();
            FUN_B6F75();
            FUN_06DC3();
            g_9132 = -1;
        } else {
            for (i = 0; i < 8; i++) {
                FUN_1278A();
                FUN_B6F75();
                FUN_06DC3();
            }
        }
    }
    FUN_07AB6();
    FUN_1E9D3();
    FUN_22515();
    FUN_C60E0();
}

void far FUN_B73AF(int a, int b, int c)
{
    int key;
    int x1;
    int x2;
    int y1;
    int y2;
    register int i;

    g_CA50 = a;
    if (b != 0x1a) {
        FUN_07DE7(g_998E);
        FUN_B1D29(b);
    }
    g_CA52 = 0;
    screen_transition = 3;
    FUN_1278A();
    FUN_B6F75();
    FUN_06DC3();
    if (b != 0x1a && g_9132 > -1) {
        FUN_2467B(g_9132);
    }
    FUN_224B9(FUN_B6F75, 2);
    FUN_1E9D3();
    g_BF8E = 0;
    for (i = 0; i < num_city_view_areas; i++) {
        x1 = city_view_areas[i].x1;
        y1 = city_view_areas[i].y1;
        x2 = city_view_areas[i].x2;
        y2 = city_view_areas[i].y2;
        ((int *)g_BF90)[g_BF8E] = FUN_1DCC9(x1, y1, x2, y2, g_6C52, -1);
        g_BF8E++;
    }
    key = FUN_1DCC9(0, 0, 319, 199, g_6C52, -1);
    for (i = 0; i < 250 && FUN_1FC38() == 0; i++) {
        g_CA2C = FUN_1BDB9();
        FUN_07246();
        FUN_1278A();
        FUN_B6F75();
        FUN_06DC3();
        FUN_0726C(2);
    }
    FUN_07AB6();
    FUN_07CF0(g_998E);
    FUN_1E9D3();
    FUN_24A57();
    FUN_45064();
    FUN_22515();
    FUN_4A5D0();
    FUN_B16CC();
}

void far FUN_B753F(int a, int b)
{
    register int pic;
    register int unit;

    unit = a;
    g_CA44 = FUN_08283(g_6CC4, wizard_records[b].portrait, g_998E);
    g_9918 = FUN_08283(g_6CCC, 18, g_998E);
    if (unit == 199) {
        pic = 23;
    } else if (unit == 75) {
        pic = 24;
    } else if (unit == 209) {
        pic = 41;
    } else {
        pic = spell_data[unit].f_20.w;
    }
    g_CA34 = FUN_07E1C(g_998E, 0x302);
    g_CA36 = FUN_07E1C(g_998E, 0x302);
    if (g_CA12 == 20 || spell_animations == 0) {
        g_9130 = FUN_08283(g_6CD5, pic + 15, g_998E);
        g_CA28 = FUN_08283(g_6CD5, 54, g_998E);
        FUN_13D92(g_CA28);
    } else if (g_CA12 == 30) {
        g_9130 = FUN_08283(g_6CD5, pic + 15, g_998E);
        g_CA28 = FUN_08283(g_6CD5, 55, g_998E);
        FUN_13D92(g_CA28);
    } else if (g_CA12 < 10) {
        background_picture = FUN_08283(g_6CDC, 1, g_998E);
        g_CA28 = FUN_08283(g_6CD5, 54, g_998E);
    } else if (g_CA12 < 20) {
        background_picture = FUN_08283(g_6CDC, 1, g_998E);
        g_CA28 = FUN_08283(g_6CD5, 55, g_998E);
        FUN_13D92(g_CA28);
    }
}

void far FUN_B76DE(void)
{
    register int x;
    register int y;

    x = 58;
    y = 28;
    if (g_CA4C == 1) {
        return;
    }
    FUN_44927();
    FUN_0C62F(0);
    FUN_0C5D5(5, 0, 0, 0);
    if (spell_animations == 1) {
        if (g_CA12 < 34) {
            if (g_CA50 == 0) {
                strcpy(g_C7FC, g_6CE5);
            } else {
                strcpy(g_C7FC, wizard_records[g_CA50].name);
                strcat(g_C7FC, g_6D03);
            }
            FUN_0CA11(x + 62, y + 133, g_C7FC);
        }
        if (g_CA12 < 14) {
            FUN_13D92(g_CA44);
            FUN_13913(x + 12, y + 12, g_CA44);
            FUN_13BBB(g_CA28, g_CA34);
            FUN_13BBB(background_picture, g_CA36);
            FUN_155A0(0, 0, g_CA36, g_CA34);
            FUN_152D2(x + 12, y + 12, g_CA36);
            FUN_13913(x, y, g_9918);
        } else if (g_CA12 < 20) {
            FUN_13913(x + 12, y + 12, background_picture);
            FUN_13D92(g_CA44);
            FUN_13913(x + 12, y + 12, g_CA44);
            FUN_13913(x, y, g_9918);
        } else if (g_CA12 < 34) {
            FUN_13913(x + 10, y + 8, g_9130);
            FUN_13BBB(g_CA28, g_CA34);
            FUN_13D92(g_CA44);
            FUN_13BBB(g_CA44, g_CA36);
            FUN_155A0(0, 0, g_CA36, g_CA34);
            FUN_152D2(x + 12, y + 12, g_CA36);
            FUN_13913(x, y, g_9918);
        } else {
            FUN_13913(x, y, g_9918);
            FUN_13913(x + 10, y + 8, g_9130);
            FUN_0C88F(x + 62, y + 133, &spell_data[cur_spell]);
        }
    } else {
        if (g_CA50 == 0) {
            strcpy(g_C7FC, g_6CE5);
        } else {
            strcpy(g_C7FC, wizard_records[g_CA50].name);
            strcat(g_C7FC, g_6D03);
        }
        FUN_0CA11(x + 62, y + 133, g_C7FC);
        FUN_13913(x, y, g_9918);
        FUN_13913(x + 10, y + 8, g_9130);
        FUN_0C88F(x + 62, y + 153, &spell_data[cur_spell]);
    }
}

void far FUN_B79D0(int a, int b)
{
    int key;
    int done_key;
    int pic;

    FUN_24A57();
    if (b == 199) {
        pic = 23;
    } else if (b == 75) {
        pic = 24;
    } else {
        pic = spell_data[b].f_20.w;
    }
    if (pic > 21) {
        g_9134 = FUN_08266(g_6C94, 40, g_9390);
    } else {
        g_9134 = FUN_08266(g_6C94, pic + 19, g_9390);
    }
    if (background_music == 1) {
        FUN_2467B(g_9134);
    }
    g_CA12 = 0;
    g_CA50 = a;
    cur_spell = b;
    FUN_07DE7(g_998E);
    FUN_4A5D0();
    FUN_07CC2(g_998E);
    FUN_B753F(b, a);
    FUN_1E9D3();
    done_key = FUN_1DCC9(0, 0, 319, 199, g_6C52, -1);
    FUN_224B9(FUN_B76DE, 2);
    g_CA4C = 0;
    for (g_CA12 = 0; g_CA12 < 120 && g_CA4C == 0; g_CA12++) {
        key = abs(FUN_1FC38());
        if (key == done_key) {
            g_CA4C = 1;
        }
        if (g_CA4C == 1) {
            continue;
        }
        if (g_CA12 == 10) {
            FUN_07CF0(g_998E);
            FUN_07CC2(g_998E);
            FUN_B753F(b, a);
        } else if (g_CA12 == 20) {
            FUN_07CF0(g_998E);
            FUN_07CC2(g_998E);
            FUN_B753F(b, a);
        } else if (g_CA12 == 30) {
            FUN_07CF0(g_998E);
            FUN_07CC2(g_998E);
            FUN_B753F(b, a);
        }
        if (g_CA12 == 34) {
            screen_transition = 3;
        }
        FUN_1278A();
        FUN_B76DE();
        FUN_06DC3();
    }
    FUN_07CF0(g_998E);
    FUN_24A57();
    FUN_45064();
    FUN_B16CC();
}

void far FUN_B7BA5(int a)
{
    int x;
    int y;
    int px;
    int py;
    register int i;
    register int n;

    x = 50;
    y = 20;
    FUN_4A5D0();
    if (a != 0x3a) {
        g_CA32 = FUN_08283(g_6D10, 0, g_998E);
    } else {
        g_CA32 = FUN_08283(g_6D10, 0x48, g_998E);
    }
    cancel_button = FUN_08283(g_6C4A, 0x47, g_998E);
    g_95C0 = FUN_08283(g_6D19, 6, g_998E);
    g_95C2 = FUN_08283(g_6D19, 0x33, g_998E);
    for (n = 1; n < num_players; n++) {
        g_958E[n] = FUN_08283(g_6D1F, wizard_records[n].portrait * 5 + wizard_records[n].banner, g_998E);
    }
    FUN_1278A();
    FUN_44927();
    FUN_13913(x - 5, y - 10, g_CA32);
    ((void (far *)(int, int, int, int))FUN_0DE88)(0, 3, 0, 0);
    FUN_0C701(0xf9);
    for (i = 0; i < 4; i++) {
        px = x + i % 2 * 0x4d + 0x13;
        py = y + i / 2 * 0x3d + 0x1b;
        if (wizard_records[0].contacted[i + 1] == 1 && wizard_fortresses[i + 1].active == 1) {
            FUN_13913(px, py, g_958E[i + 1]);
        } else if (wizard_fortresses[i + 1].active == 1) {
            FUN_13913(px, py, g_95C0);
        } else {
            FUN_13913(px, py - 1, g_95C2);
        }
    }
    FUN_1291A();
    FUN_12778();
    FUN_08C3F(g_6D26, 0x25, (char *)help_regions, 0, 7, 10);
}

void far FUN_B7D85(void)
{
    register int x;
    register int y;
    int i;
    int px;
    int py;
    char colors[6];
    char num[6];
    int rel;
    char text[20];

    x = 50;
    y = 20;
    colors[0] = 0xf9;
    for (i = 1; i < 6; i++) {
        colors[i] = i + 0xb1;
    }
    FUN_1295D();
    ((void (far *)(int, int, int, int))FUN_0DE88)(0, 3, 0, 0);
    FUN_0C701(0xf9);
    for (i = 0; i < 4; i++) {
        px = x + i % 2 * 0x4d + 0x13;
        py = y + i / 2 * 0x3d + 0x1b;
        if (wizard_records[0].contacted[i + 1] == 1 && wizard_fortresses[i + 1].active == 1) {
            if (cur_spell != 0x3a) {
                rel = (wizard_records[i + 1].relations[g_BD8C] + 100) / 20;
                FUN_0CA11(px + 0x15, py + 0x31, g_35A4[rel]);
            } else {
                if (opponent_wizards[i] == g_CA2C) {
                    FUN_0C62F(0xfe);
                    FUN_0C6BD(4, colors);
                    itoa(wizard_records[i + 1].casting_cost - wizard_records[i + 1].casting_cost_left, text, 10);
                    strcat(text, g_6D2F);
                    FUN_0CA11(x + 0x27, y + 0x95, text);
                }
                ((void (far *)(int, int, int, int))FUN_0DE88)(0, 3, 0, 0);
                FUN_0C701(0xf9);
                FUN_0C88F(px + 0x15, py + 0x31, &spell_data[wizard_records[i + 1].casting_spell]);
            }
        }
    }
    FUN_0C62F(0x97);
    FUN_0C6BD(4, colors);
    FUN_0C54E(4, 0xf, 0, 0);
    FUN_0C63A(1);
    if (g_CA4E == 1) {
        strcpy(g_C7FC, g_6D33);
        FUN_08211(text, 0, &spell_data[cur_spell]);
        strcat(g_C7FC, text);
        strcat(g_C7FC, g_6D48);
    } else {
        strcpy(g_C7FC, wizard_records[g_CA50].name);
        switch (spell_data[cur_spell].f_20.w) {
        case 0:
            strcat(g_C7FC, g_6D4F);
            break;
        case 1:
            strcat(g_C7FC, g_6D67);
            itoa(g_CA12, num, 10);
            strcat(g_C7FC, num);
            strcat(g_C7FC, g_6D6F);
            break;
        case 2:
            strcat(g_C7FC, g_6D67);
            itoa(g_CA12, num, 10);
            strcat(g_C7FC, num);
            strcat(g_C7FC, " points of mana");
            break;
        case 3:
            strcat(g_C7FC, g_C7FC[strlen(g_C7FC) - 1] == 's' ? "' " : "'s ");
            strcat(g_C7FC, " relations have been subverted");
            break;
        }
    }
    FUN_0E3D1(x + 5, y - 1, 0x90, g_C7FC, 2);
}

int far FUN_B8101(int a)
{
    int x;
    int y;
    int key;
    int px;
    int py;
    int done_key;
    int cost;
    int done;
    register int i;
    register int target;

    done = 0;
    x = 50;
    y = 20;
    cur_spell = a;
    g_CA4E = 1;
    FUN_B7BA5(a);
    FUN_224B9(FUN_B7D85, 2);
    FUN_1E9D3();
    for (i = 0; i < 4; i++) {
        opponent_wizards[i] = FUN_1DCC9(x + i % 2 * 0x4d + 0x11, y + i / 2 * 0x3d + 0x1b,
                              x + i % 2 * 0x4d + 0x3e, y + i / 2 * 0x3d + 0x48, g_6C52, -1);
    }
    if (a != 0x3a) {
        done_key = FUN_1DB79(x + 0x28, y + 0x91, g_6C52, cancel_button, "\033", -1);
        help_regions[1].help_entry = -1;
        help_regions[2].help_entry = -1;
        for (i = 0; i < 4; i++) {
            help_regions[i + 3].help_entry = 0x10f;
        }
    } else {
        done_key = FUN_1DB79(x + 0x4e, y + 0x91, g_6C52, cancel_button, "\033", -1);
        help_regions[0].help_entry = -1;
        for (i = 0; i < 4; i++) {
            if (wizard_records[i + 1].casting_spell == 0) {
                help_regions[i + 3].help_entry = 0x2f9;
            } else {
                help_regions[i + 3].help_entry = wizard_records[i + 1].casting_spell;
            }
        }
    }
    FUN_1A130(help_regions, 7);
    g_CA4C = 0;
    while (g_CA4C == 0) {
        key = FUN_1FC38();
        g_CA2C = FUN_1BDB9();
        if (key == done_key) {
            g_CA4C = 1;
            done = 1;
        }
        for (i = 0; i < 4; i++) {
            if (opponent_wizards[i] == key && wizard_records[0].contacted[i + 1] == 1 && wizard_fortresses[i + 1].active == 1) {
                FUN_071FF();
                target = i + 1;
                if (a == 0x3a) {
                    cost = wizard_records[target].casting_cost - wizard_records[target].casting_cost_left;
                    if (cost > wizard_records[0].mana) {
                        FUN_08C3F("message", 0, g_C7FC, 0x44, 1, 0x96);
                        FUN_CF622(g_C7FC);
                    } else {
                        g_CA4C = 1;
                    }
                } else {
                    g_CA4C = 1;
                }
            }
            if (-opponent_wizards[i] == key && wizard_records[0].contacted[i + 1] == 1 && wizard_fortresses[i + 1].active == 1) {
                FUN_071FF();
                target = i + 1;
                FUN_56D20(target, x + i % 2 * 0x4d + 0x11, y + i / 2 * 0x3d + 0x1b,
                          x + i % 2 * 0x4d + 0x3e, y + i / 2 * 0x3d + 0x48);
                FUN_B7BA5(a);
                FUN_224B9(FUN_B7D85, 2);
                FUN_1E9D3();
                for (i = 0; i < 4; i++) {
                    opponent_wizards[i] = FUN_1DCC9(x + i % 2 * 0x4d + 0x11, y + i / 2 * 0x3d + 0x1b,
                                          x + i % 2 * 0x4d + 0x3e, y + i / 2 * 0x3d + 0x48, g_6C52, -1);
                }
                if (a != 0x3a) {
                    done_key = FUN_1DB79(x + 0x28, y + 0x91, g_6C52, cancel_button, "\033", -1);
                    help_regions[1].help_entry = -1;
                    help_regions[2].help_entry = -1;
                    for (i = 0; i < 4; i++) {
                        help_regions[i + 3].help_entry = 0x10f;
                    }
                } else {
                    done_key = FUN_1DB79(x + 0x4e, y + 0x91, g_6C52, cancel_button, "\033", -1);
                    help_regions[0].help_entry = -1;
                    for (i = 0; i < 4; i++) {
                        if (wizard_records[i + 1].casting_spell == 0) {
                            help_regions[i + 3].help_entry = 0x2f9;
                        } else {
                            help_regions[i + 3].help_entry = wizard_records[i + 1].casting_spell;
                        }
                    }
                }
                FUN_1A130(help_regions, 7);
            }
        }
        if (g_CA4C == 0) {
            FUN_1278A();
            FUN_B7D85();
            FUN_06DC3();
        }
    }
    if (done == 0) {
        g_CA50 = target;
        px = x + (target - 1) % 2 * 0x4d + 0xa;
        py = y + (target - 1) / 2 * 0x3d + 0x15;
        FUN_07DE7(g_998E);
        FUN_B1A03(a);
        FUN_B1D29(a);
        if (g_9132 != -1) {
            FUN_2467B(g_9132);
        }
        FUN_1E9D3();
        done_key = FUN_1DCC9(0, 0, 0x13f, 0xc7, g_6C52, -1);
        switch (spell_data[a].f_20.w) {
        case 0:
            cost = wizard_records[target].casting_cost - wizard_records[target].casting_cost_left;
            if (cost <= wizard_records[0].mana) {
                wizard_records[0].mana -= cost;
                if (wizard_records[target].casting_spell != 0xd6) {
                    wizard_records[target].casting_spell = 0;
                    wizard_records[target].casting_cost_left = 0;
                    wizard_records[target].casting_cost = 0;
                } else {
                    wizard_records[target].casting_cost_left = FUN_9807C(target, 0xd6, 0);
                }
            }
            break;
        case 1:
            g_CA12 = FUN_A4010(target);
            break;
        case 2:
            g_CA12 = FUN_A6DBA(target);
            break;
        case 3:
            FUN_A8E11(target);
            break;
        }
        for (i = 0; i < 0x2d && FUN_1FC38() != done_key; i++) {
            FUN_07246();
            FUN_1278A();
            if (i == 12) {
                g_CA4E = 0;
            }
            FUN_B7D85();
            if (i < 0x24) {
                if (i % 6 == 0) {
                    FUN_13D92(g_9130);
                }
                FUN_13913(px, py, g_9130);
            }
            FUN_06DC3();
            FUN_0726C(2);
        }
    }
    FUN_B16CC();
    ((void (far *)(void))FUN_07CF0)();
    FUN_22515();
    FUN_1A147();
    return target;
}

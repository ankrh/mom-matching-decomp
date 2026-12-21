/*
   FUN_56D20: opens wizard a's mirror page (zooming it out of x1,y1-x2,y2 for another wizard) and
   redraws it each frame until its click area is hit.
   FUN_56E4C: draws a wizard's mirror page (name, relations, treaty, personality, objective,
   gold, mana, fame, retorts and heroes) and sets the help areas for each line.
   FUN_576CB: allocates the mirror's buffers, loads the wizard's portrait and the spellbook
   images, and builds the row of book images from the wizard's spell books per realm.
 */
#include "MOM.H"
int g_C254;
int *g_C256;
int g_C258;
int g_C25A;
int g_C25C;
char *g_35A4[16] = {"Hate", "Troubled", "Tense", "Restless", "Unease", "Neutral", "Relaxed", "Calm", "Peaceful", "Friendly", "Harmony", "No Treaty", "Wizard Pact", "Alliance", "War", "Final War"};

void far FUN_56D20(int wizard, int x1, int y1, int x2, int y2)
{
    int key;
    int done_key;
    register int done;

    g_C254 = wizard;
    FUN_1E9D3();
    FUN_1278A();
    FUN_127E3();
    FUN_1291A();
    FUN_06DC3();
    FUN_576CB();
    FUN_1A147();
    FUN_95E3B();
    FUN_22515();
    FUN_224B9(FUN_56E4C, 1);
    FUN_7B352();
    g_C25A = 0x4B;
    g_C258 = 2;
    if (g_C254 != g_BD8C) {
        FUN_1278A();
        FUN_56E4C();
        FUN_D1167(g_C25A, g_C258, g_C25A + 0xB3, g_C258 + 0xC3, x1, y1, x2, y2, 1);
    }
    FUN_1FC82(1);
    done = 0;
    while (!done) {
        FUN_07246();
        FUN_1E9D3();
        done_key = FUN_1DCC9(0, 0, 0x13F, 0xC7, "\x1b", -1);
        key = FUN_1FC38();
        if (key == done_key) {
            FUN_071FF();
            done = -1;
        }
        if (!done) {
            FUN_1295D();
            FUN_56E4C();
            FUN_06DC3();
            FUN_0726C(1);
        }
    }
    FUN_1A147();
    FUN_1E9D3();
    FUN_22515();
    screen_transition = 3;
}
void far FUN_56E4C(void)
{
    int i;
    int unused;
    int left;
    int hero;
    signed char *retorts;
    int fame;
    char colors[6];
    int relation;
    int y;
    int width;
    int x0;
    char space[4];
    signed char list[18];
    int helps[18];
    register int count;
    register int x;

    strcpy(space, " ");
    helps[0] = 0x2B5;
    helps[1] = 0x2B6;
    helps[2] = 0x2C1;
    helps[3] = 0x2C2;
    helps[4] = 0x2C3;
    helps[5] = 0x2C4;
    helps[6] = 0x2BD;
    helps[7] = 0x2BB;
    helps[8] = 0x2B7;
    helps[9] = 0x2BC;
    helps[10] = 0x2B8;
    helps[11] = 0x2C5;
    helps[12] = 0x2C6;
    helps[13] = 0x2BE;
    helps[14] = 0x2BF;
    helps[15] = 0x2BA;
    helps[16] = 0x2C0;
    helps[17] = 0x2B9;
    if (g_C254 != g_BD8C)
        FUN_D1503();
    FUN_1278A();
    FUN_13913(g_C25A, g_C258, g_956E);
    FUN_13913(g_C25A + 11, g_C258 + 11, g_958E[0]);
    FUN_0C62F(0xEA);
    colors[0] = 0x96;
    for (i = 1; i < 6; i++)
        colors[i] = i + 0xB1;
    FUN_0C6BD(4, colors);
    FUN_0C54E(4, 15, 0, 0);
    FUN_0CA11(g_C25A + 0x72, g_C258 + 11, wizard_records[g_C254].name);
    help_regions[14].help_entry = -1;
    help_regions[15].help_entry = -1;
    help_regions[16].help_entry = -1;
    help_regions[17].help_entry = -1;
    if (g_C254 != g_BD8C) {
        relation = (wizard_records[g_C254].relations[g_BD8C] + 100) / 20;
        FUN_0C54E(1, 15, 0, 0);
        strcpy(text_buf, "Relations:");
        strcat(text_buf, space);
        strcat(text_buf, g_35A4[relation]);
        FUN_0CC63(g_C25A + 0x3B, g_C258 + 0x19, text_buf);
        help_regions[14].help_entry = 0x10F;
        help_regions[14].x1 = g_C25A + 0x3B;
        help_regions[14].y1 = g_C258 + 0x19;
        help_regions[14].x2 = g_C25A + 0x9F;
        help_regions[14].y2 = g_C258 + 0x20;
        strcpy(text_buf, "Treaties:");
        strcat(text_buf, space);
        strcat(text_buf, g_35A4[wizard_records[g_C254].treaty[g_BD8C] + 11]);
        FUN_0CC63(g_C25A + 0x3B, g_C258 + 0x21, text_buf);
        help_regions[15].help_entry = -1;
        if (wizard_records[g_C254].treaty[g_BD8C] == 1)
            help_regions[15].help_entry = 0x319;
        if (wizard_records[g_C254].treaty[g_BD8C] == 2)
            help_regions[15].help_entry = 0x31A;
        help_regions[15].x1 = g_C25A + 0x3B;
        help_regions[15].y1 = g_C258 + 0x21;
        help_regions[15].x2 = g_C25A + 0x9F;
        help_regions[15].y2 = g_C258 + 0x28;
        strcpy(text_buf, "Personality:");
        strcat(text_buf, space);
        strcat(text_buf, (char *)g_1F8C[wizard_records[g_C254].personality + 24]);
        FUN_0CC63(g_C25A + 0x3B, g_C258 + 0x29, text_buf);
        help_regions[16].help_entry = wizard_records[g_C254].personality + 0x30E;
        help_regions[16].x1 = g_C25A + 0x3B;
        help_regions[16].y1 = g_C258 + 0x29;
        help_regions[16].x2 = g_C25A + 0x9F;
        help_regions[16].y2 = g_C258 + 0x30;
        strcpy(text_buf, "Objective:");
        strcat(text_buf, space);
        strcat(text_buf, (char *)g_1FC8[wizard_records[g_C254].objective + 6]);
        FUN_0CC63(g_C25A + 0x3B, g_C258 + 0x31, text_buf);
        help_regions[17].help_entry = wizard_records[g_C254].objective + 0x314;
        help_regions[17].x1 = g_C25A + 0x3B;
        help_regions[17].y1 = g_C258 + 0x31;
        help_regions[17].x2 = g_C25A + 0x9F;
        help_regions[17].y2 = g_C258 + 0x38;
    }
    FUN_0C54E(1, 15, 0, 0);
    FUN_0CA4C(g_C25A + 0x1F, g_C258 + 0x4B, wizard_records[g_C254].gold);
    FUN_0CA4C(g_C25A + 0x9F, g_C258 + 0x4B, wizard_records[g_C254].mana);
    FUN_0C54E(0, 15, 0, 0);
    FUN_0CC63(g_C25A + 0x22, g_C258 + 0x4B, "GP");
    FUN_0CC63(g_C25A + 0xA2, g_C258 + 0x4B, "MP");
    i = g_C25C * 8 / 2;
    left = g_C25A + (90 - i);
    for (i = 0; i < g_C25C; i++)
        FUN_13913(left + i * 8, g_C258 + 0x42, g_C256[i]);
    help_regions[7].help_entry = -1;
    fame = FUN_9744E(g_C254);
    if (fame > 0) {
        help_regions[7].help_entry = 0x2FD;
        FUN_0C54E(2, 15, 0, 0);
        FUN_0CA4C(g_C25A + 0x4F, g_C258 + 0x60, fame);
        FUN_0CC63(g_C25A + 0x55, g_C258 + 0x60, "Fame");
    }
    help_regions[8].help_entry = -1;
    help_regions[9].help_entry = -1;
    help_regions[10].help_entry = -1;
    help_regions[11].help_entry = -1;
    help_regions[12].help_entry = -1;
    help_regions[13].help_entry = -1;
    strcpy(text_buf, "");
    count = 0;
    retorts = &wizard_records[g_C254].alchemy;
    for (i = 0; i < 18; i++) {
        if (retorts[i] == 1)
            list[count++] = i;
    }
    if (count > 0) {
        FUN_0C62F(0xEA);
        FUN_0C54E(1, 15, 0, 0);
        FUN_0C662(1);
        strcpy(text_buf, "");
        x0 = g_C25A + 13;
        x = x0;
        y = g_C258 + 0x6F;
        if (count > 5)
            y = y - 2;
        unused = 0;
        for (i = 0; i < count; i++) {
            strcpy(text_buf, g_0130[list[i]]);
            if (i + 1 != count) {
                strcat(text_buf, i + 2 == count ? (strcat(text_buf, space), "and") : ",");
                strcat(text_buf, space);
            }
            width = FUN_0E26A(text_buf);
            if (x + width > x0 + 0x9B) {
                x = x0;
                y += 7;
            }
            FUN_0CC63(x, y, text_buf);
            help_regions[i + 8].x1 = x;
            help_regions[i + 8].y1 = y;
            help_regions[i + 8].x2 = x + width;
            help_regions[i + 8].y2 = y + 5;
            help_regions[i + 8].help_entry = helps[list[i]];
            x = x + width + 1;
            strcpy(text_buf, "");
        }
        FUN_0CC63(x, y, ".");
    }
    FUN_0C54E(2, 15, 0, 0);
    FUN_0CC63(g_C25A + 0x4A, g_C258 + 0x83, "Heroes");
    FUN_0C54E(1, 15, 0, 0);
    count = 0;
    for (i = 0; i < 6; i++) {
        hero = wizard_records[g_C254].heroes[i].unit_idx;
        if (hero > -1 && unit_list[hero].owner != -1) {
            strcpy(text_buf, wizard_records[g_C254].heroes[i].name);
            strcat(text_buf, space);
            strcat(text_buf, "The");
            strcat(text_buf, space);
            strcat(text_buf, unit_types[unit_list[hero].unit_type].name);
            FUN_0CC63(g_C25A + 13, g_C258 + count * 8 + 0x8E, text_buf);
            count++;
        }
    }
}

void far FUN_576CB(void)
{
    int k;
    int base;
    register int i;
    register int realm;

    text_buf = FUN_07AD2(100);
    text_part_buf = FUN_07B09(20);
    g_C256 = FUN_07B09(40);
    g_958E[0] = FUN_08266("LILWIZ", wizard_records[g_C254].portrait * 5 + wizard_records[g_C254].banner, g_998E);
    for (i = 0; i < 18; i++)
        g_954A[i] = FUN_08283("MAGIC", i + 0x21, g_998E);
    for (i = 0; i < 15; i++)
        treaty_pictures[i] = FUN_08283("MAGIC", i + 0x3C, g_998E);
    g_C25C = 0;
    for (realm = 0; realm < 5; realm++) {
        base = realm * 3;
        k = 0;
        for (i = 0; i < wizard_records[g_C254].spell_books[realm]; i++) {
            g_C256[g_C25C] = g_954A[base + k];
            k = (k + 1) % 3;
            g_C25C++;
        }
    }
}


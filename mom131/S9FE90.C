/*
   FUN_9FE90: runs the settings screen: loads its LOAD.LBX images and MAGIC.SET (or defaults), toggles options on click until Esc or OK (OK saves MAGIC.SET).
   FUN_A0248: draws the settings screen: the on/off marks of each option and the option labels.
   FUN_A06B7: loads or initializes settings, validates options and clears player names when needed.
   FUN_A07DE: initializes settings and clears player names and associated arrays.
   FUN_A08C3: loads 21 help records from hlpentry.lbx entry 34 into help_regions and registers them.
 */
#include "MOM.H"
int g_C980;
char g_C982[4];
int g_C986[3];
int g_C98C[3];
int g_C992[3];
int *g_C998;
int g_C99A;
int g_C99C[8];
int g_C9AC;
int g_C9AE;
int g_C9B0;
int g_C9B2;
int g_C9B4;
int g_C9B6;
int g_C9B8;
int g_C9BA;
int g_C9BC;
int g_C9BE;
int g_C9C0;
int g_C9C2;
int g_C9C4;
int g_C9C6;
int g_C9C8;
int g_C9CA;
struct Mouse_Region load_screen_mouse_region = {1, 0, 0, 0, 0x13F, 199};
int g_60E0 = -1;
void far FUN_9FE90(void)
{
    int done;
    int key;
    int esc;
    int drawn;
    int fh;
    int ok;
    int fields[18];
    int ys[13] = { 0x35, 0x40, 0x4B, 0x66, 0x71, 0x7C, 0x87, 0x99, 0x92, 0x9D, 0xA7, 0xA3, 0xAE };
    char buf[30];
    int i;
    int j;

    g_C9CA = FUN_08266("LOAD.LBX", 11, g_998E);
    g_C9C4 = FUN_08283("LOAD.LBX", 4, g_998E);
    for (i = 0; i < 3; i++)
        g_C992[i] = FUN_08283("LOAD.LBX", i + 13, g_998E);
    for (i = 0; i < 3; i++)
        g_C98C[i] = FUN_08283("LOAD.LBX", i + 16, g_998E);
    for (i = 0; i < 2; i++)
        g_C986[i] = FUN_08283("LOAD.LBX", i + 19, g_998E);
    if (FUN_074B0("MAGIC.SET", buf) == 0) {
        FUN_A07DE();
    } else {
        fh = fopen("MAGIC.SET", "rb");
        fread(&sound_effects, 0x1D2, 1, fh);
        fclose(fh);
    }
    g_C998 = &sound_effects;
    FUN_181FC(1, &load_screen_mouse_region);
    FUN_1E9D3();
    esc = FUN_1DF57("\033");
    g_C9B0 = FUN_1DCC9(0x109, 0xAF, 0x132, 0xBD, "O", -1);
    for (i = 0; i < 8; i++) {
        j = i;
        if (j == 7)
            j = 8;
        fields[i] = FUN_1DCC9(0x1F, ys[j], 0xAF, ys[j] + 9, "", -1);
    }
    fields[8] = FUN_1DCC9(0x1F, ys[11], 0xAF, ys[11] + 9, "", -1);
    fields[9] = FUN_1DCC9(0x1F, ys[12], 0xAF, ys[12] + 9, "", -1);
    for (i = 0; i < 8; i++) {
        j = i;
        if (i > 5)
            j++;
        if (i > 1)
            j++;
        fields[i + 10] = FUN_1DCC9(0xC0, ys[j], 0x136, ys[j] + 9, "", -1);
    }
    ok = FUN_1DCC9(0xC0, 0x4A, 0x136, 0x53, "", -1);
    done = 0;
    drawn = 0;
    g_C9B8 = 0;
    FUN_224B9(FUN_A0248, 1);
    FUN_A08C3();
    while (done == 0) {
        key = FUN_1FC38();
        FUN_07246();
        if (key == esc)
            done = 1;
        if (key == g_C9B0) {
            fh = fopen("MAGIC.SET", "wb");
            fwrite(&sound_effects, 0x1D2, 1, fh);
            fclose(fh);
            done = 1;
        }
        for (i = 0; i < 18; i++) {
            if (fields[i] == key) {
                if (g_C998[i] == 0)
                    g_C998[i] = 1;
                else
                    g_C998[i] = 0;
            }
            if (key == fields[14]) {
                g_944C = 0;
                g_944A = 0;
                g_9448 = 0;
            }
        }
        if (key == ok)
            movement_animations = 1 - movement_animations;
        if (done == 0) {
            FUN_A0248();
            FUN_225C1();
            if (drawn == 0) {
                FUN_127E3();
                drawn = 1;
            }
            FUN_0726C(1);
        }
    }
    FUN_22515();
    FUN_1A147();
    if (g_60E0 == 2)
        g_9990 = 1;
    g_60E0 = 3;
}

void far FUN_A0248(void)
{
    int cur;
    char colors[4] = { 0x62, 0x62, 0x62, 0x62 };
    int i;
    int n;

    cur = FUN_1A2DA();
    FUN_13913(0, 0, g_C9CA);
    FUN_0B9E0(0x109, 0xAF, 0x132, 0xBD, 0);
    ((void (far *)(int, int, int))FUN_0C54E)(2, 2, 0x2D);
    n = 0;
    for (i = 0; i < 3; i++) {
        if (g_C998[i] == 0)
            FUN_13913(0x1F, i * 11 + 0x34, g_C98C[n % 3]);
        else
            FUN_13913(0x1F, i * 11 + 0x34, g_C992[n % 3]);
        n++;
    }
    for (i = 0; i < 5; i++) {
        if (g_C998[i + 3] == 0)
            FUN_13913(0x1F, i * 11 + 0x65, g_C98C[n % 3]);
        else
            FUN_13913(0x1F, i * 11 + 0x65, g_C992[n % 3]);
        n++;
    }
    if (g_C998[8] == 0)
        FUN_13913(0x1F, 0xA3, g_C98C[n % 3]);
    else
        FUN_13913(0x1F, 0xA3, g_C992[n % 3]);
    n++;
    if (g_C998[9] == 0)
        FUN_13913(0x1F, 0xAE, g_C98C[n % 3]);
    else
        FUN_13913(0x1F, 0xAE, g_C992[n % 3]);
    n++;
    for (i = 0; i < 2; i++) {
        if (g_C998[i + 10] == 0)
            FUN_13913(0xC0, i * 11 + 0x34, g_C98C[n % 3]);
        else
            FUN_13913(0xC0, i * 11 + 0x34, g_C992[n % 3]);
        n++;
    }
    for (i = 0; i < 6; i++) {
        if (g_C998[i + 12] == 0)
            FUN_13913(0xC0, i * 11 + 0x65, g_C98C[n % 3]);
        else
            FUN_13913(0xC0, i * 11 + 0x65, g_C992[n % 3]);
        n++;
    }
    if (movement_animations == 0)
        FUN_13913(0xC0, 0x4A, g_C98C[0]);
    else
        FUN_13913(0xC0, 0x4A, g_C992[0]);
    if (cur == g_C9B0)
        FUN_13913(0x10B, 0xB1, g_C9C4);
    else
        FUN_13913(0x10A, 0xB0, g_C9C4);
    FUN_0CC63(0x2F, 0x36, "Sound Effects");
    FUN_0CC63(0x2F, 0x41, "Background Music");
    FUN_0CC63(0x2F, 0x4C, "Event Music");
    FUN_0CC63(0x2F, 0x67, "City Spell Events");
    FUN_0CC63(0x2F, 0x72, "Overland Spell Events");
    FUN_0CC63(0x2F, 0x7D, "Summoning Events");
    FUN_0CC63(0x2F, 0x88, "End of Turn Summary");
    FUN_0CC63(0x2F, 0x93, "Raze City");
    FUN_0CC63(0x2F, 0xA5, "Random Events");
    FUN_0CC63(0x2F, 0xB0, "End of Turn Wait");
    FUN_0CC63(0xD0, 0x36, "Strategic Combat Only");
    FUN_0CC63(0xD0, 0x41, "Auto Unit Information");
    FUN_0CC63(0xD0, 0x4C, "Movement Animations");
    FUN_0CC63(0xD0, 0x67, "Enemy Moves");
    FUN_0CC63(0xD0, 0x72, "Enemy Spells");
    FUN_0CC63(0xD0, 0x7D, "Spell Book Ordering");
    FUN_0CC63(0xD0, 0x88, "Spell Animations");
    FUN_0CC63(0xD0, 0x93, "Show Node Owners");
    FUN_0CC63(0xD0, 0x9E, "Expanding Help");
    FUN_0C6BD(3, colors);
    ((void (far *)(int, int, int))FUN_0C54E)(3, 0xF, 0x2D);
    FUN_0CC63(0x1F, 0x2A, "Sound and Music");
    FUN_0CC63(0x1F, 0x5C, "Messages");
    FUN_0CC63(0xC0, 0x2A, "Combat");
    FUN_0CC63(0xC0, 0x5C, "Display");
}

void far FUN_A06B7(void)
{
    char buf[30];
    int fh;
    int i;

    if (FUN_074B0("MAGIC.SET", buf) == 0 || FUN_07396("MAGIC.SET") != 0x1D2L) {
        FUN_A07DE();
        fh = fopen("MAGIC.SET", "wb");
        fwrite(&sound_effects, 0x1D2, 1, fh);
    } else {
        fh = fopen("MAGIC.SET", "rb");
        fread(&sound_effects, 0x1D2, 1, fh);
    }
    fclose(fh);
    if (movement_animations > 1) movement_animations = 1;
    if (movement_animations < 0) movement_animations = 1;
    if (raze_city > 1) raze_city = 1;
    if (raze_city < 0) raze_city = 1;
    if (hall_of_fame_scores[0] == 0) {
        for (i = 0; i < 10; i++) {
            hall_of_fame_scores[i] = 0;
            hall_of_fame_races[i] = 0;
            strcpy(hall_of_fame_names[i], "");
        }
        fh = fopen("MAGIC.SET", "wb");
        fwrite(&sound_effects, 0x1D2, 1, fh);
        fclose(fh);
    }
}

void far FUN_A07DE(void)
{
    int i;
    sound_effects = 1;
    background_music = 1;
    event_music = 1;
    enemy_moves = 1;
    enemy_spells = 1;
    random_events_enabled = 1;
    end_of_turn_wait = 1;
    end_of_turn_summary = 1;
    raze_city = 1;
    spell_book_ordering = 1;
    strategic_combat_only = 0;
    spell_animations = 1;
    city_spell_events = 1;
    overland_spell_events = 1;
    summoning_events = 1;
    auto_unit_information = 1;
    show_node_owners = 1;
    g_BDC0 = 1;
    movement_animations = 1;
    setup_difficulty = 0;
    setup_opponents = 4;
    setup_magic = 1;
    setup_land_size = 1;
    input_mode = 1;
    sound_mode = 2;
    for (i = 0; i < 8; i++)
        save_slot_used[i] = 0;
    for (i = 0; i < 10; i++) {
        hall_of_fame_scores[i] = 0;
        hall_of_fame_races[i] = 0;
        strcpy(hall_of_fame_names[i], "");
    }
}

void far FUN_A08C3(void)
{
    FUN_08C3F("hlpentry.lbx", 0x22, (char *)help_regions, 0, 21, 10);
    FUN_1A130(help_regions, 21);
}


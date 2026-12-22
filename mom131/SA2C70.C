/*
 * FUN_A2C70: fills player p1's empty f_34 slots (8) with random entries from FUN_A2EBF's list (marking each 3 in f_264), else with 0xD5 when none is left and none was there; sorts them with FUN_A3846, picks f_262 if unset and sets f_25A from it; returns the count of filled slots.
 * FUN_A2EBF: lists into p2 (count in g_C926) the 1-based indices of player p1's f_264 entries set to 1, rows 0-4 keeping only the first group of ten with any set, then row 5's first 12 up to its group break.
 * FUN_A2F89: picks a random row of player p1 (row 5, or one whose f_5A entry is positive) and searches it, in groups chosen by p2 and the row's f_5A value, for an f_264 entry not equal to 2; returns row*40+index+1, or 0 if none is found.
 * FUN_A34FB: for spell p2 cast by player p1, calls FUN_65F71 on every other player with a per-spell amount divided by p3 (some spells only if that player's f_5A entries are set).
 * FUN_A312E: returns the spell cost adjusted for the player's realm level and spell status, or -1 if unavailable.
 * FUN_A3252: picks up to ten random spells known by player p2 but not player p1, subject to realm availability and a minimum cost.
 * FUN_A33CE: applies a spell-specific adjustment through FUN_65F71 for the owner of unit p3.
 * FUN_A3846: insertion-sorts player p1's first p2 f_34 spells by ascending cost (spell_data f_1C divided by a per-realm value b + b*Spell_Research_Bonus/100 from Distribute_Power, undivided where that is 0).
 * FUN_A3B11: raises player p1's f_5A[p2] (unless it is already 10) after marking random unset f_264[p2] entries 1 in each group of ten, as many per group as a per-level quota gives; then calls FUN_A2C70.
 * FUN_A3CFC: applies FUN_BE765 to player p1's spells 0xCF and 0xD3 with flag 0.
 * FUN_A3D26: returns 0 if either player is 5; otherwise gives player p1 up to 2 random nonzero spells from FUN_A3252(p1, p2, 0, list) via FUN_BE765 and, for player 0, shows a "You found a ... spell in the ruins." message (or "You find no new spells") with FUN_D0CC4; spell names go through an uninitialized char local, as in the original.
 */
#include "MOM.H"
int far FUN_A2C70(int p1)
{
    int n;
    int k;
    int count;
    int row;
    int col;
    int flag;
    int *list;
    int i;

    n = 8;
    g_C926 = 0;
    count = 0;
    flag = 0;
    list = FUN_07AD2(200);
    FUN_A2EBF(p1, list);
    if (wizard_records[p1].spell_status[5][12] == 2) {
        flag = 1;
    } else {
        for (i = 0; i < n; i++) {
            if (wizard_records[p1].research_spells[i] > 0) {
                count++;
                if (wizard_records[p1].research_spells[i] == 0xD5) {
                    flag = 1;
                }
            }
        }
    }
    while (count < n && g_C926 > 0) {
        k = FUN_0FFA8(g_C926) - 1;
        count++;
        for (i = 0; i < n; i++) {
            if (wizard_records[p1].research_spells[i] == 0) {
                wizard_records[p1].research_spells[i] = list[k];
                col = (list[k] - 1) % 40;
                row = (list[k] - 1) / 40;
                wizard_records[p1].spell_status[row][col] = 3;
                FUN_A2EBF(p1, list);
                break;
            }
        }
    }
    count = 0;
    for (i = 0; i < n; i++) {
        if (wizard_records[p1].research_spells[i] > 0) {
            count++;
        }
    }
    if (count < n && g_C926 == 0 && flag == 0) {
        for (i = 0; i < n; i++) {
            if (wizard_records[p1].research_spells[i] == 0) {
                wizard_records[p1].research_spells[i] = 0xD5;
                break;
            }
        }
    }
    FUN_A3846(p1, count);
    if (wizard_records[p1].researching_spell == 0 && count > 0 && game_turn > 1) {
        if (p1 == 0) {
            FUN_95103();
        } else {
            FUN_DC440(p1);
        }
        if (wizard_records[p1].researching_spell == 0xD5) {
            wizard_records[p1].research_left = wizard_records[p1].spell_of_mastery_research;
        } else {
            wizard_records[p1].research_left = spell_data[wizard_records[p1].researching_spell].research_cost;
        }
    }
    return count;
}

void far FUN_A2EBF(int p1, int *p2)
{
    int row;
    int found;
    int col;
    int first;

    g_C926 = 0;
    for (row = 0; row <= 4; row++) {
        found = 0;
        for (col = 0; col < 40; col++) {
            if (found == 0) {
                first = col / 10;
            }
            if (col / 10 > first) {
                break;
            }
            if (wizard_records[p1].spell_status[row][col] == 1) {
                p2[g_C926] = row * 40 + col + 1;
                g_C926++;
                found = 1;
            }
        }
    }
    found = 0;
    for (col = 0; col < 12; col++) {
        if (found == 1 && (col == 3 || col == 8)) {
            break;
        }
        if (wizard_records[p1].spell_status[5][col] == 1) {
            p2[g_C926] = col + 201;
            g_C926++;
            found = 1;
        }
    }
}

int far FUN_A2F89(int p1, int p2)
{
    int k;
    int res;
    int count;
    int r;
    int found;
    int mod;
    int open[6];
    int i;
    int j;

    count = 0;
    found = 0;
    for (i = 0; i < 6; i++) {
        if (i == 6 || wizard_records[p1].spell_books[i] > 0) {
            count++;
            open[i] = 0;
        } else {
            open[i] = 1;
        }
    }
    while (count > 0 && found == 0) {
        r = FUN_0FFA8(count);
        for (i = 0, j = 0; r != i; j++) {
            if (open[j] == 0)
                i++;
        }
        j--;
        if (j == 5)
            mod = 3;
        else if (wizard_records[p1].spell_books[j] == 1)
            mod = 2;
        else if (wizard_records[p1].spell_books[j] == 2)
            mod = 3;
        else
            mod = 4;
        for (k = 0; k < 4 && found == 0; k++) {
            r = FUN_0FFA8(10) - 1;
            for (i = 0; i < 10 && found == 0; i++) {
                if (j == 5)
                    res = FUN_0FFA8(11) - 1;
                else
                    res = (r + i) % 10 + (p2 + k - 1) % mod * 10;
                if (wizard_records[p1].spell_status[j][res] != 2) {
                    found = 1;
                    res = j * 40 + res + 1;
                }
            }
        }
        open[j] = 0;
        count--;
    }
    if (found == 0)
        res = 0;
    return res;
}

int far FUN_A312E(int p1, int p2)
{
    register int cost = spell_data[p2].research_cost;
    register int realm = spell_data[p2].realm;
    int index = (p2 - 1) % 40;

    if (realm != 5 && wizard_records[p1].spell_books[realm] == 0)
        return -1;
    if (realm != 5 && wizard_records[p1].spell_books[realm] == 1 && index > 19)
        return -1;
    if (realm != 5 && wizard_records[p1].spell_books[realm] == 2 && index > 29)
        return -1;
    if (wizard_records[p1].spell_status[realm][index] == 2)
        return 0;
    if (wizard_records[p1].spell_status[realm][index] == 3)
        cost = cost - cost / 10;
    if (wizard_records[p1].spell_status[realm][index] == 0)
        cost = cost + cost / 2;
    return cost;
}

int far FUN_A3252(int p1, int p2, int p3, unsigned char * p4)
{
    int i, cost, count, val, index, pick;
    unsigned char list[60];
    register int realm;
    register int n;

    for (i = 0; i < 10; i++) p4[i] = 0;
    n = 0;
    for (i = 1; i < 214; i++) {
        realm = spell_data[i].realm;
        index = (i - 1) % 40;
        if (realm != 5 && (wizard_records[p1].spell_books[realm] == 0 || wizard_records[p2].spell_books[realm] == 0)) {
            i += 39;
            continue;
        }
        if (wizard_records[p2].spell_status[realm][index] != 2 || wizard_records[p1].spell_status[realm][index] == 2)
            continue;
        list[n++] = i;
    }
    count = 0;
    if (n > 0) {
        for (i = 0; i < 100 && count < 10; i++) {
            pick = FUN_0FFA8(n) - 1;
            val = list[pick];
            list[pick] = 0;
            if (val == 0) continue;
            cost = FUN_A312E(p1, val);
            if (cost < p3) continue;
            realm = spell_data[val].realm;
            index = (val - 1) % 40;
            p4[count++] = val;
        }
    }
    return count;
}

void far FUN_A33CE(int p1, int p2, int p3)
{
    register int spell = p2;
    register int unit = p3;
    switch (spell) {
    case 0x6e: FUN_65F71(-5, p1, city_list[unit].owner, 13, unit, spell); break;
    case 0xb7: FUN_65F71(-5, p1, city_list[unit].owner, 13, unit, spell); break;
    case 0xbe: FUN_65F71(-5, p1, city_list[unit].owner, 13, unit, spell); break;
    case 0xc4: FUN_65F71(-8, p1, city_list[unit].owner, 13, unit, spell); break;
    case 0xbd: FUN_65F71(-5, p1, city_list[unit].owner, 13, unit, spell); break;
    case 0x1a: FUN_65F71(-9, p1, city_list[unit].owner, 13, unit, spell); break;
    case 0x77: FUN_65F71(-20, p1, city_list[unit].owner, 13, unit, spell); break;
    case 0x55: FUN_65F71(-25, p1, city_list[unit].owner, 13, unit, spell); break;
    case 0x62: FUN_65F71(-50, p1, city_list[unit].owner, 13, unit, spell); break;
    }
}

void far FUN_A34FB(int p1, int p2, int p3)
{
    int i;

    for (i = 0; i < num_players; i++) {
        if (i == p1) {
            continue;
        }
        if (p2 == 0xD5) {
            FUN_65F71(-50 / p3, p1, i, 10, 0, p2);
        }
        if (p2 == 0xC5) {
            FUN_65F71(-12 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0xC6 && (wizard_records[i].spell_books[3] > 0 || wizard_records[i].spell_books[0] > 0)) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0xBC) {
            FUN_65F71(-14 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x3B) {
            FUN_65F71(10 / p3, p1, i, 0, 0, p2);
        }
        if (p2 == 0x39) {
            FUN_65F71(-4 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x4F) {
            FUN_65F71(-25 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x50) {
            FUN_65F71(0 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x22) {
            FUN_65F71(0 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x28 && (wizard_records[i].spell_books[2] > 0 || wizard_records[i].spell_books[4] > 0)) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x26) {
            FUN_65F71(0 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x74 && wizard_records[i].spell_books[2] == 0) {
            FUN_65F71(-10 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x75) {
            FUN_65F71(-8 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x72) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x71) {
            FUN_65F71(-15 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x78) {
            FUN_65F71(-25 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x9D && wizard_records[i].spell_books[2] > 0) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x9C && wizard_records[i].spell_books[4] > 0) {
            FUN_65F71(-20 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x9E) {
            FUN_65F71(-10 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x7F) {
            FUN_65F71(0 / p3, p1, i, 12, 0, p2);
        }
        if (p2 == 0x9A) {
            FUN_65F71(-5 / p3, p1, i, 12, 0, p2);
        }
    }
}

void far FUN_A3846(int p1, int p2)
{
    int i;
    int a;
    int b;
    int cur;
    int k;
    int v1;
    int v2;
    int arr[6];
    int j;

    Compute_Wizards_Power();
    Distribute_Power(&a, &a, &b, p1);
    for (i = 0; i < 6; i++) {
        a = Spell_Research_Bonus(p1, i * 40 + 1);
        arr[i] = b + (long)b * a / 100;
    }
    for (k = 1; k < p2; k++) {
        cur = wizard_records[p1].research_spells[k];
        j = k - 1;
        v1 = (arr[spell_data[wizard_records[p1].research_spells[j]].realm] == 0) ? spell_data[wizard_records[p1].research_spells[j]].research_cost : spell_data[wizard_records[p1].research_spells[j]].research_cost / arr[spell_data[wizard_records[p1].research_spells[j]].realm];
        v2 = (arr[spell_data[cur].realm] == 0) ? spell_data[cur].research_cost : spell_data[cur].research_cost / arr[spell_data[cur].realm];
        while (j > -1 && v1 > v2) {
            wizard_records[p1].research_spells[j + 1] = wizard_records[p1].research_spells[j];
            j--;
            if (j > -1) {
                v1 = (arr[spell_data[wizard_records[p1].research_spells[j]].realm] == 0) ? spell_data[wizard_records[p1].research_spells[j]].research_cost : spell_data[wizard_records[p1].research_spells[j]].research_cost / arr[spell_data[wizard_records[p1].research_spells[j]].realm];
            }
        }
        wizard_records[p1].research_spells[j + 1] = cur;
    }
}

void far FUN_A3B11(int p1, int p2)
{
    int j;
    int level;
    int pick;
    int quota[10][4];
    int list[10];
    int i;
    int n;

    quota[0][0] = 3; quota[0][1] = 1; quota[0][2] = 0; quota[0][3] = 0;
    quota[1][0] = 2; quota[1][1] = 1; quota[1][2] = 1; quota[1][3] = 1;
    quota[2][0] = 1; quota[2][1] = 1; quota[2][2] = 1; quota[2][3] = 1;
    quota[3][0] = 1; quota[3][1] = 1; quota[3][2] = 1; quota[3][3] = 1;
    quota[4][0] = 1; quota[4][1] = 1; quota[4][2] = 1; quota[4][3] = 1;
    quota[5][0] = 1; quota[5][1] = 1; quota[5][2] = 1; quota[5][3] = 1;
    quota[6][0] = 1; quota[6][1] = 2; quota[6][2] = 1; quota[6][3] = 1;
    quota[7][0] = 0; quota[7][1] = 2; quota[7][2] = 1; quota[7][3] = 1;
    quota[8][0] = 0; quota[8][1] = 0; quota[8][2] = 2; quota[8][3] = 1;
    quota[9][0] = 0; quota[9][1] = 0; quota[9][2] = 2; quota[9][3] = 1;
    level = wizard_records[p1].spell_books[p2];
    if (level != 10) {
        for (i = 0; i < 4; i++) {
            n = 0;
            for (j = 0; j < 10; j++) {
                if (wizard_records[p1].spell_status[p2][j + i * 10] == 0) {
                    list[n] = j + i * 10;
                    n++;
                }
            }
            while (n > 0 && quota[level][i] > 0) {
                pick = FUN_0FFA8(n) - 1;
                wizard_records[p1].spell_status[p2][list[pick]] = 1;
                Near_Delete_Record(pick, (char *)list, 2, n);
                n--;
                quota[level][i]--;
            }
        }
    }
    wizard_records[p1].spell_books[p2]++;
    FUN_A2C70(p1);
}

void far FUN_A3CFC(int p1)
{
    FUN_BE765(p1, 0xCF, 0);
    FUN_BE765(p1, 0xD3, 0);
}

int far FUN_A3D26(int p1, int p2)
{
    int count;
    int val;
    int found[4];
    char name;
    int msg;
    int k;
    unsigned char list[60];
    int i;

    if (p1 == 5 || p2 == 5) {
        return 0;
    }
    count = FUN_A3252(p1, p2, 0, list);
    i = 0;
    while (i < count && i < 2) {
        k = FUN_0FFA8(count) - 1;
        val = list[k];
        if (val != 0) {
            FUN_BE765(p1, val, 0);
            list[k] = 0;
            found[i] = val;
            i++;
        }
    }
    if (p1 == 0) {
        FUN_4A5D0();
        FUN_B16B3();
        FUN_127E3();
        Save_Back_Page_To_Page_2();
        switch (i) {
        case 0:
            strcpy(message_buffer, "You find no new spells in the ruins.");
            break;
        case 1:
            strcpy(message_buffer, "You found a ");
            Far_String_Copy(name, 0, &spell_data[found[0]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell in the ruins.");
            break;
        case 2:
            strcpy(message_buffer, "You found a ");
            Far_String_Copy(name, 0, &spell_data[found[0]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell and a ");
            Far_String_Copy(name, 0, &spell_data[found[1]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell in the ruins.");
            break;
        case 3:
            strcpy(message_buffer, "You found a ");
            Far_String_Copy(name, 0, &spell_data[found[0]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell, a ");
            Far_String_Copy(name, 0, &spell_data[found[1]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell and a ");
            Far_String_Copy(name, 0, &spell_data[found[2]]);
            strcat(message_buffer, (char *)name);
            strcat(message_buffer, " spell in the ruins.");
            break;
        }
        msg = FUN_08283("Spellscr", 0x3C, screen_space);
        FUN_D0CC4(0, 0x28, 2, message_buffer, 0, msg, 0, 9, 0, 0, 0, 1, 0);
    }
}


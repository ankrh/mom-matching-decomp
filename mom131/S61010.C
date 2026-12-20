/*
 * FUN_6118C: loads event message record (g_C2E6-1)*7+g_C2E8 of EVENTMSG into g_C2EC and expands its 0x80-0x94 codes (names from g_9CBC/g_9136/g_9ECA records, numbers, "no", " thousand", plural "s") into g_C2EE.
 */
#include "MOM.H"
void far FUN_61010(void)
{
    "MUSIC";
    "EVENTS";
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_6118C(void)
{
    char num[30];
    int rec;
    int out;
    int in;

    out = 0;
    rec = (g_C2E6 - 1) * 7 + g_C2E8;
    FUN_08C3F("EVENTMSG", 0, g_C2EC, rec, 1, 200);
    for (in = 0; in < 200 && g_C2EC[in] != 0; in++) {
        g_C2EE[out] = g_C2EC[in];
        switch ((unsigned char)g_C2EE[out]) {
        case 0x80:
            FUN_08211(g_C2EE + out, 0, (struct s_912C far *)&g_9CBC[g_C2E4]);
            out = FUN_06699(g_C2EE);
            break;
        case 0x8B:
            FUN_06637(g_C2EE + out, g_0156[g_9CBC[g_C2E4].f_13]);
            out = FUN_06699(g_C2EE);
            break;
        case 0x81:
            FUN_08211(g_C2EE + out, 0, (struct s_912C far *)&g_9CBC[g_C2E2]);
            out = FUN_06699(g_C2EE);
            break;
        case 0x82:
            FUN_06637(g_C2EE + out, g_0156[g_9CBC[g_C2E2].f_13]);
            out = FUN_06699(g_C2EE);
            break;
        case 0x8C:
            FUN_06637(g_C2EE + out, g_9ECA[g_C2DE].f_01);
            out = FUN_06699(g_C2EE);
            break;
        case 0x83:
            g_C2EE[out] = 0;
            FUN_05CD0(g_C2E2, num, 10);
            FUN_065FE(g_C2EE, num);
            out = FUN_06699(g_C2EE);
            break;
        case 0x89:
            g_C2EE[out] = 0;
            FUN_065FE(g_C2EE, g_4A34[g_C2E2]);
            out = FUN_06699(g_C2EE);
            break;
        case 0x8A:
            FUN_08211(g_C2EE + out, 0, (struct s_912C far *)&g_9136[g_C2E2]);
            out = FUN_06699(g_C2EE);
            break;
        case 0x8F:
            if (g_C2DA > 0) {
                g_C2EE[out] = 0;
                FUN_05CD0(g_C2DA, num, 10);
                FUN_065FE(g_C2EE, num);
                out = FUN_06699(g_C2EE);
            } else {
                g_C2EE[out] = 0;
                FUN_065FE(g_C2EE, "no");
                out = FUN_06699(g_C2EE);
            }
            break;
        case 0x90:
            if (g_C2D8 > 0) {
                g_C2EE[out] = 0;
                FUN_05CD0(g_C2D8, num, 10);
                FUN_065FE(g_C2EE, num);
                FUN_065FE(g_C2EE, " thousand");
                out = FUN_06699(g_C2EE);
            } else {
                g_C2EE[out] = 0;
                FUN_065FE(g_C2EE, "no");
                out = FUN_06699(g_C2EE);
            }
            break;
        case 0x91:
            if (g_C2DC > 0) {
                g_C2EE[out] = 0;
                FUN_05CD0(g_C2DC, num, 10);
                FUN_065FE(g_C2EE, num);
                out = FUN_06699(g_C2EE);
            } else {
                g_C2EE[out] = 0;
                FUN_065FE(g_C2EE, "no");
                out = FUN_06699(g_C2EE);
            }
            break;
        case 0x93:
            if (g_C2DA != 1) {
                g_C2EE[out] = 0;
                FUN_065FE(g_C2EE, "s");
                out = FUN_06699(g_C2EE);
            } else {
                out++;
            }
            break;
        case 0x94:
            if (g_C2DC != 1) {
                g_C2EE[out] = 0;
                FUN_065FE(g_C2EE, "s");
                out = FUN_06699(g_C2EE);
            } else {
                out++;
            }
            break;
        default:
            out++;
            break;
        }
    }
    g_C2EE[out] = 0;
}

void far FUN_61475(void)
{
    __emit__(PAD256);
    __emit__(PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void far FUN_615C4(void)
{
    __emit__(PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, PAD16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}


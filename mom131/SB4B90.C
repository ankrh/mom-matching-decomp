/*
   FUN_B4B90: builds a list of labels, one per g_9EC6 entry in list[0..count-1] (its name, then
   g_6B4A and the g_019C name), with g_6B4F after them; shows it with FUN_CF89D (at most 6 rows,
   with a flag set when count is over 6), redraws the screen and returns the list entry picked.
   FUN_B4CDD: calls FUN_4A5D0 and FUN_07CC2(g_998E), sets g_CA36 from FUN_07E1C, loads entries
   5, 3, 4 and 0x2A of file g_6B6B into g_CA26, g_CA42, g_CA40 and g_CA30, then calls FUN_0F4C8.
 */
#include "MOM.H"

int far FUN_B4B90(int count, int *list)
{
    int pick;
    int n;
    int more;
    char *labels[31];
    char (*buf)[40];
    int i;

    buf = FUN_07AD2(0x4D8);
    for (i = 0; i < count; i++) {
        FUN_08211(buf[i], 0, (struct s_912C far *)&g_9EC6[list[i]]);
        FUN_065FE(buf[i], g_6B4A);
        FUN_065FE(buf[i], g_019C[list[i]].f_00);
        labels[i] = buf[i];
    }
    FUN_06637(buf[i], g_6B4F);
    labels[i] = buf[i];
    if (count > 6) {
        n = 6;
        more = 1;
    } else {
        n = count;
        more = 0;
    }
    pick = FUN_CF89D(n, labels, more, g_6B50);
    FUN_1E9D3();
    FUN_4A5D0();
    FUN_1278A();
    FUN_44927();
    FUN_06DC3();
    FUN_224B9(0x43, 0x1C8, 2);
    return list[pick];
}

void far FUN_B4CDD(void)
{
    FUN_4A5D0();
    FUN_07CC2(g_998E);
    g_CA36 = FUN_07E1C(g_998E, 0x28);
    g_CA26 = FUN_08283(g_6B6B, 5, g_998E);
    g_CA42 = FUN_08283(g_6B6B, 3, g_998E);
    g_CA40 = FUN_08283(g_6B6B, 4, g_998E);
    g_CA30 = FUN_08283(g_6B6B, 0x2A, g_998E);
    FUN_0F4C8();
}

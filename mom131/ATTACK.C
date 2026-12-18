/* FUN_9AD04: battle unit a attacks unit b, or the tile (x, y) when b is 99, and pays the attack's
   cost. FUN_9B590: scores unit b as a melee (f 0) or ranged (f 1) target for unit a. */
struct s_922A {
    signed char f_00, f_01, f_02, f_03, f_04, f_05;
    char pad6;
    signed char f_07;
    char pad8[0x16 - 8];
    unsigned char f_16;
    char pad17;
    unsigned f_18;
    char pad1A[2];
    int f_1C;
    int f_1E;
    char pad20[2];
    int f_22;
    signed char f_24, f_25, f_26;
    char pad27;
    int f_28;
    int f_2A;
    char pad2C[4];
    int f_30;
    char pad32[3];
    signed char f_35;
    char pad36[8];
    unsigned char f_3E;
    char pad3F;
    unsigned char f_40;
    char pad41[2];
    signed char f_43;
    int f_44, f_46, f_48, f_4A;
    char pad4C[0x6E - 0x4C];
};

struct s_9EC2 {
    char pad0[6];
    signed char f_06;
    char pad7[0x20 - 7];
};

struct s_9274 {
    char pad0[0x14F2];
    int f_14F2;
    char pad14F4[0x1558 - 0x14F4];
    int f_1558[20][4];
};

extern struct s_922A far *g_922A;
extern struct s_9EC2 far *g_9EC2;
extern struct s_9274 far *g_9274;
extern int g_C8B0;
extern int g_C8B4;
extern int g_C432;
extern int g_C584;
extern int g_C586;
extern char g_5E9E[];
extern char g_C7FC[];

extern int far FUN_02CC8(int a);
extern void far FUN_06DC3(void);
extern void far FUN_08C3F(char *s, int a, char *b, int c, int d, int e);
extern int far FUN_0FFA8(int faces);
extern void far FUN_1278A(void);
extern void far FUN_767A0(void);
extern void far FUN_86989(int a, int b, int c, int d, int e);
extern void far FUN_86E69(int a, int b, int c, int d, int e, int f);
extern int far FUN_87036(int a, int b, int *c, int d);
extern void far FUN_87389(int a, int *b);
extern int far FUN_876C0(int a, int b);
extern int far FUN_9EFE3(int a);
extern int far FUN_9F046(int a, int b);
extern int far FUN_9F12D(int a);
extern void far FUN_CF622(char *b);

int far FUN_9B50C(int a, int b);
int far FUN_9BB03(int a);

/* Placeholders for the segment's routines that are not matched yet. */
int far FUN_99150(int a, int f) { return 0; }

void far FUN_99292(int a, int b, int *c, int *d, int e, int f)
{
}

int far FUN_9A587(int a, int b, int c, int d, int e) { return 0; }
int far FUN_9A79E(int a, int b) { return 0; }

int far FUN_9AD04(int a, int b, int x, int y)
{
    int i, sA, sB;
    int arrB[3], arrA[3];
    int r2, r1, flag;

    if (g_922A[a].f_35)
        g_C8B0 = -1;
    if (b != 99) {
        x = g_922A[b].f_44;
        y = g_922A[b].f_46;
        r1 = FUN_876C0(a, b);
        r2 = FUN_9B50C(a, b);
        if (r2 > 1) {
            if (r1 != 0) {
                if (r1 == 1) {
                    if (g_922A[a].f_35 == 0 && g_C432 == 0) {
                        FUN_08C3F(g_5E9E, 0, g_C7FC, 3, 1, 0x96);
                        FUN_CF622(g_C7FC);
                    }
                    return 0;
                }
                if (r1 == 2) {
                    if (g_922A[a].f_35 == 0 && g_C432 == 0) {
                        FUN_08C3F(g_5E9E, 0, g_C7FC, 4, 1, 0x96);
                        FUN_CF622(g_C7FC);
                    }
                    return 0;
                }
            } else
                r2 = 1;
        } else {
            if (g_922A[a].f_01 > g_922A[a].f_00 / 2 && FUN_9BB03(a)) {
                if ((g_922A[a].f_02 / 10 == 2 && (g_922A[b].f_18 & 4)) ||
                    (g_922A[a].f_02 / 10 == 3 && (g_922A[b].f_18 & 0x20)))
                    r2 = 0;
                else
                    r2 = 1;
            } else
                r2 = 0;
        }
        if (r1 > 0)
            r2 = 0;
        g_922A[a].f_48 = g_922A[b].f_44;
        g_922A[a].f_4A = g_922A[b].f_46;
        FUN_99292(a, b, arrB, arrA, r2, 1);
        g_922A[b].f_3E = g_922A[b].f_3E + 1;
        sA = 0;
        sB = 0;
        for (i = 0; i < 3; i++) {
            sA += arrA[i];
            sB += arrB[i];
        }
        if (r2 == 1) {
            FUN_86989(a, b, sB, x, y);
            g_922A[a].f_07 = g_922A[a].f_07 - 20;
            if (g_922A[a].f_07 < 0)
                g_922A[a].f_07 = 0;
            if ((g_9EC2[g_922A[a].f_30].f_06 > -1 || (g_922A[a].f_18 & 0x6000)) &&
                g_922A[a].f_02 / 10 == 3) {
                if (g_922A[a].f_40 > 3)
                    g_922A[a].f_40 = g_922A[a].f_40 - 3;
                else
                    g_922A[a].f_40 = 0;
                if (g_922A[a].f_40 < 3) {
                    g_922A[a].f_02 = -1;
                    g_922A[a].f_01 = 0;
                }
            } else {
                g_922A[a].f_03 = g_922A[a].f_03 - 1;
                if (g_922A[a].f_03 <= 0) {
                    g_922A[a].f_02 = -1;
                    g_922A[a].f_01 = 0;
                }
            }
        } else {
            FUN_86E69(a, b, sA, sB, g_922A[b].f_44, g_922A[b].f_46);
            g_922A[a].f_07 = g_922A[a].f_07 - (FUN_9F12D(a) + 1) / 2;
            if (g_922A[a].f_07 < 0)
                g_922A[a].f_07 = 0;
        }
        FUN_87389(b, arrB);
        FUN_87389(a, arrA);
    }
    flag = 0;
    if ((g_922A[a].f_1C & 8) && g_922A[a].f_35 != g_C584 && FUN_9F046(x, y)) {
        if (b == 99) {
            if (FUN_02CC8(g_922A[a].f_44 - x) > 1 || FUN_02CC8(g_922A[a].f_46 - y) > 1) {
                if (FUN_0FFA8(100) <= 25)
                    flag = 1;
                FUN_86989(a, b, sB, x, y);
                g_922A[a].f_07 = g_922A[a].f_07 - 20;
                if (g_9EC2[g_922A[a].f_30].f_06 > -1 && g_922A[a].f_02 / 10 == 3) {
                    if (g_922A[a].f_40 > 3)
                        g_922A[a].f_40 = g_922A[a].f_40 - 3;
                    else
                        g_922A[a].f_40 = 0;
                    if (g_922A[a].f_40 < 5) {
                        g_922A[a].f_02 = -1;
                        g_922A[a].f_01 = 0;
                    }
                } else {
                    g_922A[a].f_03 = g_922A[a].f_03 - 1;
                    if (g_922A[a].f_03 <= 0) {
                        g_922A[a].f_02 = -1;
                        g_922A[a].f_01 = 0;
                    }
                }
            } else {
                if (FUN_0FFA8(100) <= 50)
                    flag = 1;
                FUN_86E69(a, b, sA, sB, x, y);
                g_922A[a].f_07 = g_922A[a].f_07 - (FUN_9F12D(a) + 1) / 2;
            }
        } else {
            if (FUN_02CC8(g_922A[a].f_44 - x) > 1 || FUN_02CC8(g_922A[a].f_46 - y) > 1) {
                if (FUN_0FFA8(100) <= 25)
                    flag = 1;
            } else {
                if (FUN_0FFA8(100) <= 50)
                    flag = 1;
            }
        }
        if (flag)
            g_9274->f_1558[y - 10][x - 5] = 2;
    }
    FUN_1278A();
    FUN_767A0();
    FUN_06DC3();
}

/* Placeholder. */
int far FUN_9B50C(int a, int b) { return 0; }

int far FUN_9B590(int a, int b, int f)
{
  int v2, v4, r = -100, v8, v10, vc, ve, w28, v12, v14, v16;
  int loc[3];

  if ((g_922A[b].f_16 & 8) && (g_922A[a].f_16 & 8) == 0 && g_922A[a].f_02 == -1)
    return -200;

  v8 = g_922A[b].f_01 > g_922A[b].f_00 ? g_922A[b].f_01 : g_922A[b].f_00;
  v12 = g_922A[a].f_1E;
  v16 = g_922A[a].f_04;

  if (f) {
    v14 = FUN_99150(a, f);
    v12 = v12 | g_922A[a].f_2A;
    v2 = g_922A[a].f_01;
    ve = FUN_9A79E(g_922A[a].f_02, a);
    vc = g_922A[a].f_02;
    v16 += g_922A[a].f_25;
    if (g_922A[a].f_02 / 10 != 3) {
      v10 = FUN_9B50C(a, b) / 3;
      if ((g_922A[a].f_1C & 0x100) && v10 > 0) v10 = 1;
      v16 -= v10;
    }
  } else {
    v14 = FUN_99150(a, f);
    v12 = v12 | g_922A[a].f_28;
    w28 = g_922A[a].f_28;
    v16 += g_922A[a].f_24 - g_922A[b].f_26;
    v2 = g_922A[a].f_00;
    ve = FUN_9A79E(0, a);
    vc = 0;
  }

  v4 = FUN_9A587(b, vc, v14, v12, ve);
  r = v2 - v4;

  if (FUN_9BB03(b))
    r += g_922A[b].f_01 / 3 + 2;

  if ((g_922A[b].f_22 & 2) > 0)
    r -= 10;

  if (g_9274->f_14F2 >= 9 && r > 0 && a < 40 && g_922A[a].f_35 == g_C584 && (g_922A[b].f_1C & 0x400))
    r += 3;
  else if (r > 0 && a < 40 && g_922A[a].f_05 / 2 > v8)
    r -= 10;

  if (g_922A[a].f_43 == b)
    r += 10;

  if ((g_C8B4 & 1) && f == 0 && g_922A[a].f_35 == g_C586 && (g_922A[a].f_16 & 8) == 0
      && (g_922A[a].f_1C & 0x800) == 0 && (g_922A[a].f_16 & 0x10) == 0 && (g_922A[a].f_16 & 0x80) == 0) {
    if (FUN_9F046(g_922A[b].f_44, g_922A[b].f_46) > 0) {
      if (g_922A[b].f_44 != 8 || g_922A[b].f_46 != 12)
        r = -20;
      else
        r += 5;
    }
    if (g_922A[b].f_44 == 6 || g_922A[b].f_44 == 7) {
      if (g_922A[b].f_46 == 11 || g_922A[b].f_46 == 12)
        r = -20;
    }
  }

  if ((g_C8B4 & 2) && f == 0 && g_922A[a].f_35 == g_C586 && (g_922A[a].f_16 & 8) == 0
      && (g_922A[a].f_16 & 0x10) == 0 && (g_922A[a].f_16 & 0x80) == 0
      && FUN_9EFE3(b) == 1 && FUN_9EFE3(a) == 0) {
    FUN_87036(0x60, a, loc, 0);
    if (loc[0] > 1)
      r = -20;
  }

  if (f == 1 && (g_922A[b].f_22 & 0x40))
    r += 20;

  if (f == 0 && FUN_9B50C(a, b) * 2 <= g_922A[a].f_07) {
    if (g_922A[b].f_22 & 0x40)
      r += 20;
    r += 25;
  }

  return r;
}

/* Placeholder. */
int far FUN_9BB03(int a) { return 0; }

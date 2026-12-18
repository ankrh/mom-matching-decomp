/* MoM 1.31's shared declarations: the record layouts, globals and routine prototypes every
   source file includes. A table's struct is named for its lowest known DS offset; fields are
   named for their offsets and keep one type throughout. */

/* Records */

struct s_01B4 {
    unsigned char f_00;
    char pad1;
    int f_02;
    char f_04;
    char pad5;
    int f_06;
    char pad8[0x24 - 8];
};

struct s_912C {
    char pad0[0x15];
    char f_15;
    char pad16;
    char f_17;
    char pad18[2];
    int f_1A;
    char pad1C[4];
    union { long l; int w; } f_20;
};

struct s_9136 {
    char pad0[0x2B];
    unsigned char f_2B;
    char pad2C[0x32 - 0x2C];
};

struct s_922A {
    signed char f_00, f_01, f_02, f_03, f_04, f_05;
    char pad6;
    signed char f_07;
    char pad8[0x0E - 8];
    int f_0E;
    char pad10[0x16 - 0x10];
    unsigned char f_16;
    char pad17;
    unsigned f_18;
    unsigned char f_1A;
    char pad1B;
    int f_1C;
    int f_1E;
    char pad20[2];
    int f_22;
    signed char f_24, f_25, f_26;
    char pad27;
    int f_28;
    int f_2A;
    unsigned long f_2C;
    int f_30;
    char pad32[3];
    signed char f_35;
    char pad36[0x3A - 0x36];
    unsigned long f_3A;
    unsigned char f_3E;
    char pad3F;
    unsigned char f_40;
    signed char f_41;
    char pad42;
    signed char f_43;
    int f_44, f_46, f_48, f_4A;
    char pad4C[2];
    int f_4E;
    char pad50[0x54 - 0x50];
    int f_54;
    char pad56[2];
    int f_58;
    char pad5A[0x6E - 0x5A];
};

struct s_9274 {
    char pad0[0x14F2];
    int f_14F2;
    char pad14F4[0x1558 - 0x14F4];
    int f_1558[20][4];
};

struct s_9CBC {
    char pad0[0x0F];
    char f_0F, f_10, f_11, f_12;
    char pad13[0x43 - 0x13];
    unsigned char f_43[0x72 - 0x43];
};

struct s_9CC0 {
    char pad0[4];
    signed char f_04;
    char pad5[0x18 - 5];
};

struct s_9CC8 {
    char f_00, f_01, f_02, f_03;
};

struct s_9EC2 {
    char f_00, f_01, f_02, f_03, f_04;
    unsigned char f_05;
    signed char f_06;
    char f_07, f_08;
    char pad9[3];
    char f_0C;
    char padD;
    int f_0E;
    char pad10[0x17 - 0x10];
    unsigned char f_17;
    long f_18;
    char pad1C[0x20 - 0x1C];
};

struct s_9EF8_58 {
    int f_00;
    char pad2[0x1C - 2];
};

struct s_9EF8 {
    int f_00, f_02, f_04;
    char pad6[0x1E - 6];
    int f_1E, f_20, f_22, f_24;
    char pad26[0x34 - 0x26];
    int f_34;
    char pad36;
    char f_37;
    char pad38[0x42 - 0x38];
    char f_42;
    char pad43;
    char f_44;
    char pad45[0x58 - 0x45];
    struct s_9EF8_58 f_58[16];
    char pad218[0x22E - 0x218];
    int f_22E;
    char pad230[0x454 - 0x230];
    unsigned char f_454[5];
    char f_459;
    char pad45A[2];
    char f_45C;
    char pad45D[0x463 - 0x45D];
    char f_463, f_464, f_465;
    char pad466[0x46A - 0x466];
    char f_46A;
    char pad46B[0x4C8 - 0x46B];
};

/* Globals, by DS offset */

extern struct s_01B4 g_01B4[];
extern int g_1D74[];
extern char g_5E9E[];
extern unsigned long g_7846;
extern int g_912A;
extern struct s_912C far *g_912C;
extern struct s_9136 far *g_9136;
extern struct s_922A far *g_922A;
extern signed char far *g_922E;
extern struct s_9274 far *g_9274;
extern int g_998E;
extern int g_9990;
extern int g_9C8E;
extern char (far *g_9CB0)[40][60];
extern struct s_9CBC far *g_9CBC;
extern struct s_9CC0 far *g_9CC0;
extern struct s_9CC8 far *g_9CC8;
extern struct s_9EC2 far *g_9EC2;
extern struct s_9EF8 g_9EF8[];
extern char g_9FF2[];
extern int g_BD82;
extern int g_BD84;
extern int g_BD86;
extern int g_BD92;
extern int g_BD94;
extern int g_BD9C;
extern int g_BDB8;
extern int g_C424;
extern int g_C426;
extern int g_C42A;
extern int g_C42C;
extern int g_C42E;
extern int g_C432;
extern int g_C438;
extern int g_C576;
extern int g_C578;
extern int g_C57A;
extern int g_C57C;
extern int g_C57E;
extern int g_C580;
extern int g_C582;
extern int g_C584;
extern int g_C586;
extern char g_C7FC[];
extern int g_C7C6;
extern int g_C8AC;
extern int g_C8B0;
extern int g_C8B4;
extern int g_C9F0;
extern int g_CA16;

/* Routines, by file offset */

int far FUN_02CC8(int);
void far FUN_065FE(char *, char *);
void far FUN_06637(char *, char *);
void far FUN_06DC3(void);
void far FUN_07689(char *);
void far FUN_07CC2(int);
void far FUN_07CF0(int);
void far FUN_08211(char *, int, struct s_912C far *);
void far FUN_08C3F(char *, int, char *, int, int, int);
int far FUN_0FFA8(int);
void far FUN_10038(char *);
void far FUN_1278A(void);
void far FUN_127E3(void);
void far FUN_13913(int, int, int);
void far FUN_13D2C(int, int);
void far FUN_450AA(void);
void far FUN_45B1F(int, int, int, int);
void far FUN_4A5D0(void);
int far FUN_50200(int, int *, int *, int *, int *, int *, char *);
void far FUN_58D6D(int, int *);
void far FUN_5C048(int);
int far FUN_635C8(int);
void far FUN_65F71(int, int, int, int, int, int);
int far FUN_6D9A2(int, int, int);
void far FUN_744A0(void);
int far FUN_7458C(int);
int far FUN_762FB(int);
int far FUN_76350(int, int);
int far FUN_7645F(int, int);
void far FUN_767A0(void);
void far FUN_7DAF0(int, int, int *);
int far FUN_80330(int, int, int *, int *);
void far FUN_81DBE(int, int, int, int, int, int, int);
void far FUN_83180(void);
int far FUN_831CB(int);
int far FUN_83F12(int, int *);
int far FUN_846C8(int);
int far FUN_84EAD(int);
int far FUN_85BF7(int, int *, int *);
void far FUN_86989(int, int, int, int, int);
void far FUN_86E69(int, int, int, int, int, int);
int far FUN_87036(int, int, int *, int);
void far FUN_87389(int, int *);
int far FUN_876C0(int, int);
void far FUN_87BAA(int);
int far FUN_8D70B(int);
int far FUN_9122D(int);
int far FUN_9761F(int);
void far FUN_979A2(int);
void far FUN_97B30(int, int, int, int, int, int);
int far FUN_9807C(int, int, int);
int far FUN_98189(int, int);
int far FUN_986BD(int);
int far FUN_99150(int, int);
void far FUN_99292(int, int, int *, int *, int, int);
int far FUN_9A587(int, int, int, int, int);
int far FUN_9A79E(int, int);
int far FUN_9AD04(int, int, int, int);
int far FUN_9B50C(int, int);
int far FUN_9B590(int, int, int);
int far FUN_9BB03(int);
void far FUN_9EFB5(int);
int far FUN_9EFE3(int);
int far FUN_9F046(int, int);
int far FUN_9F12D(int);
void far FUN_A33CE(int, int, int);
void far FUN_A34FB(int, int, int);
void far FUN_A4010(int);
void far FUN_A40CE(int, int);
int far FUN_A471B(int);
int far FUN_A4AEA(int, int, int, int);
int far FUN_A4EEE(int);
int far FUN_A5052(int);
int far FUN_A52C7(int);
int far FUN_A5602(int);
int far FUN_A57CE(int);
int far FUN_A5B60(int);
void far FUN_A6061(int);
int far FUN_A6741(int);
int far FUN_A697D(int);
int far FUN_A6BD1(int);
void far FUN_A6DBA(int);
int far FUN_A6E16(int);
int far FUN_A6F8F(int);
int far FUN_A70B8(int);
int far FUN_A7607(int);
int far FUN_A7AA2(int);
int far FUN_A8017(int);
int far FUN_A8518(int);
int far FUN_A8690(int);
int far FUN_A889C(int);
void far FUN_A8C53(int);
void far FUN_A8CC9(int);
void far FUN_A8E11(int);
void far FUN_A8ECE(int);
int far FUN_AB9F0(int, int);
int far FUN_ABC11(int);
int far FUN_AC5A0(int);
int far FUN_ACA3D(int);
void far FUN_AD52E(int);
int far FUN_AD83C(int);
int far FUN_ADA97(int);
void far FUN_ADCA5(int);
void far FUN_AE73A(int, int, int, char *);
int far FUN_AEA76(int, int, int, int);
void far FUN_B16B3(void);
void far FUN_B16E5(int, int, int, char *);
void far FUN_B1A03(int);
void far FUN_B1D29(int);
void far FUN_B1D9F(int, int, int);
int far FUN_B207C(int, int, int);
int far FUN_B20F4(int, int, int, int, int);
int far FUN_B28AD(int, int, int);
int far FUN_B29D4(int);
int far FUN_B48EE(int);
int far FUN_B54BD(int, int, int);
int far FUN_B5DC0(int, int);
void far FUN_B6C92(int, int, int);
void far FUN_B7148(int, int, int);
void far FUN_B73AF(int, int, int);
void far FUN_B79D0(int, int);
int far FUN_B8101(int);
void far FUN_B94AC(int);
int far FUN_B9B60(int);
void far FUN_BBB4E(void);
void far FUN_CF622(char *);
void far FUN_CF636(char *);
int far FUN_E0F89(int, int *, int, int);
int far FUN_E1330(int, int *, int, int);
int far FUN_E1BB3(int *, int *, int, int);
int far FUN_E25A2(int, int *, int *, int *, int, int);
int far FUN_E36FC(int *, int, int);
void far FUN_F2840(void);
int far FUN_F2D72(int, int);

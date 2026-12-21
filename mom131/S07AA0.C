/* FUN_07AAB: saves the current buffer size in g_D498.
   FUN_07AB6: restores the saved buffer size from g_D498.
   FUN_07AC1: resets the current and saved buffer sizes to 0x100.
   FUN_07AD2: sets buffer sizes, checks the limit and returns the buffer at g_D49A + 0x100.
   FUN_07B09: reserves space in the buffer, checks the limit and returns its start.
   FUN_07B45: reports a near allocation too large by the given number of bytes through FUN_07689.
   FUN_07B8F: allocates paragraphs, initializes their header and returns the usable segment.
   FUN_07C2E: allocates paragraphs plus one, records the pointer and returns its segment plus one.
   FUN_07C78: allocates paragraphs plus one, records the pointer and returns its segment plus one.
   FUN_07CC2: copies the value at index 10 to index 14 for the given argument.
   FUN_07CF0: copies the value at index 14 to index 10 for the given argument.
   FUN_07D1E: checks space and initializes a new block header after the given segment.
   FUN_07DE7: reads index 8 and sets index 10 to 1 for the given argument.
   FUN_07E1C: checks space and initializes a new block header at the current position.
   FUN_07EED: returns the value at index 8 minus the value at index 10 for the given argument.
   FUN_07F20: returns a far pointer with the given segment and offset zero.
   FUN_07F43: combines a segment word and offset word into a long value.
   FUN_07F72: sets g_E5CC to the argument minus one and g_E5CA to 4, then passes both to FUN_04711.
   FUN_07F93: builds a memory-allocation error message for the given error kind and amount and reports it through FUN_07689.
 */
#include "MOM.H"
unsigned g_D498;
char g_D49A[100];
char g_D4FE[20];
char g_D512[30];
char g_D530[4250];
int g_E5CA;
int g_E5CC;
char g_7278[4] = {0, 0, 0, 0};
unsigned g_727C = 0x100;
void far FUN_07AAB(void)
{
    g_D498 = g_727C;
}

void far FUN_07AB6(void)
{
    g_727C = g_D498;
}

void far FUN_07AC1(void)
{
    g_727C = 0x100;
    g_D498 = 0x100;
}

void *far FUN_07AD2(int p1)
{
    register unsigned size = p1;
    if (size > 0x1030)
        FUN_07B45(size - 0x1130 + 0x100);
    g_727C = size + 0x100;
    g_D498 = size + 0x100;
    return (void *)((unsigned)g_D49A + 0x100);
}

void *far FUN_07B09(int p1)
{
    register unsigned size = p1;
    unsigned old;
    if (size > 0x1130 - g_727C)
        FUN_07B45(size - 0x1130 + g_727C);
    old = g_727C;
    g_727C += size;
    return (void *)((unsigned)g_D49A + old);
}

void far FUN_07B45(int p1)
{
    FUN_06637(g_D49A, "Near Allocation too large by ");
    FUN_05CD0(p1, g_D4FE, 10);
    FUN_065FE(g_D49A, g_D4FE);
    /* the original passes only the suffix here (the code pushes one argument) */
    ((void far (*)(char *))FUN_065FE)(" bytes");
    FUN_07689(g_D49A);
}

int far FUN_07B8F(int p1)
{
    register int size = p1;
    volatile int result;
    *(void far **)&g_E5CA = FUN_0481B(((unsigned long)(unsigned)size << 4) + 16);
    if (*(void far **)&g_E5CA == 0)
        FUN_07F93(1, size);
    result = g_E5CC + 1;
    FUN_07A7D(result, 4, 0x12fa);
    FUN_07A7D(result, 6, 0x4ecf);
    FUN_07A7D(result, 8, size);
    FUN_07A7D(result, 10, 1);
    FUN_07795();
    return result;
}

int far FUN_07C2E(int p1)
{
    int result;
    *(void far **)&g_E5CA = FUN_0481B(((unsigned long)(unsigned)p1 << 4) + 16);
    if (*(void far **)&g_E5CA == 0)
        return 0;
    result = g_E5CC + 1;
    FUN_07795();
    return result;
}

int far FUN_07C78(unsigned p1)
{
    int result;
    *(void far **)&g_E5CA = FUN_0481B(((unsigned long)p1 << 4) + 16);
    if (*(void far **)&g_E5CA == 0)
        return 0;
    result = g_E5CC + 1;
    FUN_07795();
    return result;
}

void far FUN_07CC2(int p1)
{
    register int value = p1;
    int result;
    result = FUN_07A3D(value, 10);
    FUN_07A7D(value, 14, result);
}

void far FUN_07CF0(int p1)
{
    register int value = p1;
    int result;
    result = FUN_07A3D(value, 14);
    FUN_07A7D(value, 10, result);
}

int far FUN_07D1E(int p1, int p2)
{
    register unsigned size = p2;
    register int next;
    unsigned available;
    size = size + 1;
    next = p1 + 1;
    available = FUN_07A3D(p1, 8);
    if (!FUN_07A02(p1))
        FUN_07F93(3, size);
    if (available < size)
        FUN_07F93(2, size - available);
    FUN_07A7D(p1, 10, size + 1);
    FUN_07A7D(next, 4, 0x12fa);
    FUN_07A7D(next, 6, 0x4ecf);
    FUN_07A7D(next, 8, size - 1);
    FUN_07A7D(next, 10, 1);
    FUN_07A7D(next, 14, 1);
    return next + 1;
}

void far FUN_07DE7(int p1)
{
    register int value = p1;
    int result, next;
    next = value + 1;
    result = FUN_07A3D(value, 8);
    FUN_07A7D(value, 10, 1);
}

int far FUN_07E1C(int p1, int p2)
{
    register int value = p1;
    register unsigned size = p2;
    int next;
    size = size + 1;
    if (!FUN_07A02(value))
        FUN_07F93(3, size);
    if (FUN_07EED(value) < size)
        FUN_07F93(2, size - FUN_07EED(value));
    next = FUN_07A3D(value, 10) + value;
    FUN_07A7D(value, 10, FUN_07A3D(value, 10) + size);
    FUN_07A7D(next, 4, 0x12fa);
    FUN_07A7D(next, 6, 0x4ecf);
    FUN_07A7D(next, 8, size - 1);
    FUN_07A7D(next, 10, 1);
    return next + 1;
}

unsigned far FUN_07EED(int p1)
{
    register int value = p1;
    unsigned result;
    result = FUN_07A3D(value, 8) - FUN_07A3D(value, 10);
    return result;
}

int far *far FUN_07F20(int p1)
{
    union {
        int far *pointer;
        struct { unsigned offset_word, segment_word; } words;
    } result;
    int segment = p1;
    result.words.segment_word = segment;
    result.words.offset_word = 0;
    return result.pointer;
}

unsigned long far FUN_07F43(unsigned p1, unsigned p2)
{
    unsigned long result;
    unsigned segment = p1;
    unsigned offset_word = p2;
    result = ((unsigned long)segment << 16) + offset_word;
    return result;
}

void far FUN_07F72(int p1)
{
    g_E5CC = p1 - 1;
    g_E5CA = 4;
    FUN_04711(g_E5CA, g_E5CC);
}

void far FUN_07F93(int p1, int p2)
{
    register int amount = p2;
    char message[120];
    char number[20];
    if (FUN_1130D()) {
        FUN_06637(message, "Insufficient memory. You need at least ");
        FUN_05CD0(g_E5CE, number, 10);
        FUN_065FE(message, number);
        FUN_065FE(message, "K free. Try removing all TSR's.");
        FUN_07689(message);
    }
    switch (p1) {
    case 1:
        FUN_06637(message, "Dynamic allocation too small for Allocate_Space()");
        FUN_05CD0(amount, number, 10);
        FUN_065FE(message, " of ");
        FUN_065FE(message, number);
        FUN_065FE(message, " blocks");
        break;
    case 2:
        FUN_06637(message, "Failed to reload");
        FUN_065FE(message, " Allocate_Next_Block()");
        FUN_065FE(message, ": Short by ");
        FUN_05CD0(amount, number, 10);
        FUN_065FE(message, number);
        FUN_065FE(message, " blocks");
        break;
    case 3:
        FUN_06637(message, "Allocation space has been corrupted for");
        FUN_05CD0(amount, number, 10);
        FUN_065FE(message, " Allocate_Next_Block()");
        FUN_065FE(message, " of ");
        FUN_065FE(message, number);
        FUN_065FE(message, " blocks");
        break;
    case 4:
        FUN_06637(message, "Failed to reload");
        FUN_065FE(message, " (EMM) ");
        FUN_065FE(message, " Allocate_Next_Block()");
        FUN_065FE(message, ": Short by ");
        FUN_05CD0(amount, number, 10);
        FUN_065FE(message, number);
        FUN_065FE(message, " blocks");
        break;
    }
    FUN_07689(message);
}


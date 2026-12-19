/* FUN_0FFA8(faces): nine steps of a 32-bit LFSR, the nine bits taken as a word mod faces, plus 1.
   FUN_10038(s): upper-cases a string in place, ASCII letters only. */
#include "MOM.H"

int far FUN_0FFA8(int faces)
{
    int value;
    int bits;
    if (faces == 0)
        FUN_07689("RND no 0's");
    bits = 0;
    /* Assembly: the 32-bit shift register (ASSEMBLY.md). */
    asm push si
    asm push di
    asm mov si, word ptr g_7846
    asm mov di, word ptr g_7846+2
    asm mov cx, 9
next:
    asm mov ax, si
    asm mov bx, si
    asm mov dx, di
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm rcr bx, 1
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm rcr bx, 1
    asm shr dx, 1
    asm rcr bx, 1
    asm xor ax, bx
    asm shr dx, 1
    asm xor al, dh
    asm mov dx, ax
    asm shr dx, 1
    asm rcl word ptr bits, 1
    asm shr ax, 1
    asm rcr di, 1
    asm rcr si, 1
    asm loop next
    asm cmp si, 0
    asm jne store
    asm cmp di, 0
    asm jne store
    asm mov si, 0x30BE
store:
    asm mov word ptr g_7846, si
    asm mov word ptr g_7846+2, di
    asm pop di
    asm pop si
    value = bits % faces + 1;
    return value;
}

void far FUN_10038(char *s)
{
    int i;
    for (i = 0; s[i] != 0; i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] += 'A' - 'a';
}

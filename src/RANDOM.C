/* Random(faces): nine steps of a 32-bit LFSR, the nine bits taken as a word mod faces, plus 1. */
extern unsigned long random_seed;
void far FUN_07689(char *msg);

int far Random(int faces)
{
    int value;
    int bits;
    if (faces == 0)
        FUN_07689("RND no 0's");
    bits = 0;
    asm push si
    asm push di
    asm mov si, word ptr random_seed
    asm mov di, word ptr random_seed+2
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
    asm mov word ptr random_seed, si
    asm mov word ptr random_seed+2, di
    asm pop di
    asm pop si
    value = bits % faces + 1;
    return value;
}

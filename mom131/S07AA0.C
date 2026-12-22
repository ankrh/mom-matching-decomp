/* Near_Allocate_Mark: marks how far the near buffer is used.
   Near_Allocate_Undo: frees the near allocations made since the mark.
   Near_Allocate_Reset: frees every near allocation.
   FUN_07AD2: sets buffer sizes, checks the limit and returns the buffer at near_buffer + 0x100.
   FUN_07B09: reserves space in the buffer, checks the limit and returns its start.
   FUN_07B45: reports a near allocation too large by the given number of bytes through FUN_07689.
   FUN_07B8F: allocates paragraphs, initializes their header and returns the usable segment.
   FUN_07C2E: allocates paragraphs plus one, records the pointer and returns its segment plus one.
   FUN_07C78: allocates paragraphs plus one, records the pointer and returns its segment plus one.
   Mark_Space: marks how many blocks of a space are used.
   Undo_Space_To_Mark: frees the blocks allocated from a space since the mark.
   FUN_07D1E: checks space and initializes a new block header after the given segment.
   Reset_Space: frees every block allocated from a space.
   FUN_07E1C: checks space and initializes a new block header at the current position.
   Space_Free_Blocks: returns how many blocks of a space are free.
   Segment_To_Far_Pointer: returns a far pointer to the start of a segment.
   Make_Far_Address: returns the far address segment:offset as a long.
   Release_Space: frees a space given by its segment.
   FUN_07F93: builds a memory-allocation error message for the given error kind and amount and reports it through FUN_07689.
 */
#include <dos.h>
#include "MOM.H"
unsigned near_buffer_saved_used;
char near_buffer[100];
char near_number_text[20];
char near_number_text2[30];
char near_number_text3[4250];
void far *last_far_alloc;
char g_7278[4] = {0, 0, 0, 0};
unsigned near_buffer_used = 0x100;
/* Marks how far the near buffer is used, for Near_Allocate_Undo to return to. */
void far Near_Allocate_Mark(void)
{
    near_buffer_saved_used = near_buffer_used;
}

/* Frees every near allocation made since the mark (set by Near_Allocate_Mark or FUN_07AD2). */
void far Near_Allocate_Undo(void)
{
    near_buffer_used = near_buffer_saved_used;
}

/* Frees every near allocation and the mark; the near buffer's first 0x100 bytes stay reserved. */
void far Near_Allocate_Reset(void)
{
    near_buffer_used = 0x100;
    near_buffer_saved_used = 0x100;
}

void *far FUN_07AD2(int p1)
{
    register unsigned size = p1;
    if (size > 0x1030)
        FUN_07B45(size - 0x1130 + 0x100);
    near_buffer_used = size + 0x100;
    near_buffer_saved_used = size + 0x100;
    return (void *)((unsigned)near_buffer + 0x100);
}

void *far FUN_07B09(int p1)
{
    register unsigned size = p1;
    unsigned old;
    if (size > 0x1130 - near_buffer_used)
        FUN_07B45(size - 0x1130 + near_buffer_used);
    old = near_buffer_used;
    near_buffer_used += size;
    return (void *)((unsigned)near_buffer + old);
}

void far FUN_07B45(int p1)
{
    strcpy(near_buffer, "Near Allocation too large by ");
    itoa(p1, near_number_text, 10);
    strcat(near_buffer, near_number_text);
    /* the original passes only the suffix here (the code pushes one argument) */
    ((void far (*)(char *))strcat)(" bytes");
    FUN_07689(near_buffer);
}

int far FUN_07B8F(int p1)
{
    register int size = p1;
    volatile int result;
    last_far_alloc = farmalloc(((unsigned long)(unsigned)size << 4) + 16);
    if (last_far_alloc == 0)
        FUN_07F93(1, size);
    result = FP_SEG(last_far_alloc) + 1;
    Far_Poke_Word(result, 4, 0x12fa);
    Far_Poke_Word(result, 6, 0x4ecf);
    Far_Poke_Word(result, 8, size);
    Far_Poke_Word(result, 10, 1);
    Update_Worst_Free();
    return result;
}

int far FUN_07C2E(int p1)
{
    int result;
    last_far_alloc = farmalloc(((unsigned long)(unsigned)p1 << 4) + 16);
    if (last_far_alloc == 0)
        return 0;
    result = FP_SEG(last_far_alloc) + 1;
    Update_Worst_Free();
    return result;
}

int far FUN_07C78(unsigned p1)
{
    int result;
    last_far_alloc = farmalloc(((unsigned long)p1 << 4) + 16);
    if (last_far_alloc == 0)
        return 0;
    result = FP_SEG(last_far_alloc) + 1;
    Update_Worst_Free();
    return result;
}

/* Marks how many blocks of the space (its header word 10) are used, in its header word 14,
   for Undo_Space_To_Mark to return to. */
void far Mark_Space(register unsigned space)
{
    int used;  /* the code passes the word through a local */
    used = Far_Peek_Word(space, 10);
    Far_Poke_Word(space, 14, used);
}

/* Frees the blocks allocated from the space since Mark_Space marked it. */
void far Undo_Space_To_Mark(register unsigned space)
{
    int mark;  /* the code passes the word through a local */
    mark = Far_Peek_Word(space, 14);
    Far_Poke_Word(space, 10, mark);
}

int far FUN_07D1E(int p1, int p2)
{
    register unsigned size = p2;
    register int next;
    unsigned available;
    size = size + 1;
    next = p1 + 1;
    available = Far_Peek_Word(p1, 8);
    if (!Check_Space_Signature(p1))
        FUN_07F93(3, size);
    if (available < size)
        FUN_07F93(2, size - available);
    Far_Poke_Word(p1, 10, size + 1);
    Far_Poke_Word(next, 4, 0x12fa);
    Far_Poke_Word(next, 6, 0x4ecf);
    Far_Poke_Word(next, 8, size - 1);
    Far_Poke_Word(next, 10, 1);
    Far_Poke_Word(next, 14, 1);
    return next + 1;
}

/* Frees every block allocated from the space: only its header block stays used. The mark stays. */
void far Reset_Space(register unsigned space)
{
    unsigned size, first_block;  /* computed and never used: the original's code does both */
    first_block = space + 1;
    size = Far_Peek_Word(space, 8);
    Far_Poke_Word(space, 10, 1);
}

int far FUN_07E1C(int p1, int p2)
{
    register int value = p1;
    register unsigned size = p2;
    int next;
    size = size + 1;
    if (!Check_Space_Signature(value))
        FUN_07F93(3, size);
    if (Space_Free_Blocks(value) < size)
        FUN_07F93(2, size - Space_Free_Blocks(value));
    next = Far_Peek_Word(value, 10) + value;
    Far_Poke_Word(value, 10, Far_Peek_Word(value, 10) + size);
    Far_Poke_Word(next, 4, 0x12fa);
    Far_Poke_Word(next, 6, 0x4ecf);
    Far_Poke_Word(next, 8, size - 1);
    Far_Poke_Word(next, 10, 1);
    return next + 1;
}

/* Returns how many blocks (paragraphs) of the space are still free: its size less those used. */
unsigned far Space_Free_Blocks(register unsigned space)
{
    unsigned free_blocks;  /* the result goes through a local in the code */
    free_blocks = Far_Peek_Word(space, 8) - Far_Peek_Word(space, 10);
    return free_blocks;
}

/* Returns a far pointer to the start of a space or block given by its segment. */
int far *far Segment_To_Far_Pointer(int segment)
{
    union {
        int far *pointer;
        struct { unsigned offset_word, segment_word; } words;
    } result;
    int seg = segment;  /* the copy is the original's: the code passes the segment through a local */
    result.words.segment_word = seg;
    result.words.offset_word = 0;
    return result.pointer;
}

/* Returns the far address segment:offset as a long. */
unsigned long far Make_Far_Address(unsigned segment, unsigned offset)
{
    unsigned long result;
    unsigned seg = segment;  /* the copies are the original's: the code passes both through locals */
    unsigned off = offset;
    result = ((unsigned long)seg << 16) + off;
    return result;
}

/* Frees a space that FUN_07B8F, FUN_07C2E or FUN_07C78 allocated, given by its segment:
   farmalloc's block starts a paragraph before it, at offset 4. */
void far Release_Space(int segment)
{
    last_far_alloc = MK_FP(segment - 1, 4);
    farfree(last_far_alloc);
}

void far FUN_07F93(int p1, int p2)
{
    register int amount = p2;
    char message[120];
    char number[20];
    if (Is_Debug_Disabled()) {
        strcpy(message, "Insufficient memory. You need at least ");
        itoa(required_free_memory, number, 10);
        strcat(message, number);
        strcat(message, "K free. Try removing all TSR's.");
        FUN_07689(message);
    }
    switch (p1) {
    case 1:
        strcpy(message, "Dynamic allocation too small for Allocate_Space()");
        itoa(amount, number, 10);
        strcat(message, " of ");
        strcat(message, number);
        strcat(message, " blocks");
        break;
    case 2:
        strcpy(message, "Failed to reload");
        strcat(message, " Allocate_Next_Block()");
        strcat(message, ": Short by ");
        itoa(amount, number, 10);
        strcat(message, number);
        strcat(message, " blocks");
        break;
    case 3:
        strcpy(message, "Allocation space has been corrupted for");
        itoa(amount, number, 10);
        strcat(message, " Allocate_Next_Block()");
        strcat(message, " of ");
        strcat(message, number);
        strcat(message, " blocks");
        break;
    case 4:
        strcpy(message, "Failed to reload");
        strcat(message, " (EMM) ");
        strcat(message, " Allocate_Next_Block()");
        strcat(message, ": Short by ");
        itoa(amount, number, 10);
        strcat(message, number);
        strcat(message, " blocks");
        break;
    }
    FUN_07689(message);
}


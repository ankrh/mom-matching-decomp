/*
 * Memory allocation: the near buffer, handed out in order and freed back to a mark, and spaces from
 * the far heap, whose blocks are allocated the same way.
 */
#include <dos.h>
#include "GLOBALS.H"
unsigned near_buffer_saved_used; /* the mark Near_Allocate_Undo frees back to */
char near_buffer[100];
char near_number_text[20];
char near_number_text2[30];
char near_number_text3[4250];
void far *last_far_alloc;
char unused_alloc_bytes[4] = {0};
unsigned near_buffer_used = NEAR_TEXT_SIZE; /* bytes from its start */

/* Marks how far the near buffer is used, for Near_Allocate_Undo to return to. */
void far Near_Allocate_Mark(void)
{
    near_buffer_saved_used = near_buffer_used;
}

/* Frees every near allocation made since the mark (set by Near_Allocate_Mark or Near_Allocate_First). */
void far Near_Allocate_Undo(void)
{
    near_buffer_used = near_buffer_saved_used;
}

/* Frees every near allocation and the mark; the near buffer's first 0x100 bytes stay reserved. */
void far Near_Allocate_Reset(void)
{
    near_buffer_used = NEAR_TEXT_SIZE;
    near_buffer_saved_used = NEAR_TEXT_SIZE;
}

/* Frees every near allocation and allocates the first, of size bytes, just past the near buffer's
   reserved 0x100 bytes (of its 0x1130); marks the end of it for Near_Allocate_Undo. */
void *far Near_Allocate_First(unsigned size)
{
    if (size > NEAR_BUFFER_SIZE - NEAR_TEXT_SIZE)
        Near_Allocation_Error(size - NEAR_BUFFER_SIZE + NEAR_TEXT_SIZE);
    near_buffer_used = size + NEAR_TEXT_SIZE;
    near_buffer_saved_used = size + NEAR_TEXT_SIZE;
    return (void *)((unsigned)near_buffer + NEAR_TEXT_SIZE);
}

/* Allocates the next size bytes of the near buffer and returns them. */
void *far Near_Allocate_Next(unsigned size)
{
    unsigned start;

    if (size > NEAR_BUFFER_SIZE - near_buffer_used)
        Near_Allocation_Error(size - NEAR_BUFFER_SIZE + near_buffer_used);
    start = near_buffer_used;
    near_buffer_used += size;
    return (void *)((unsigned)near_buffer + start);
}

/* Quits with "Near Allocation too large by" the given number of bytes. */
void far Near_Allocation_Error(int excess_bytes)
{
    strcpy(near_buffer, "Near Allocation too large by ");
    itoa(excess_bytes, near_number_text, 10);
    strcat(near_buffer, near_number_text);
    /* LATENT BUG: the quit message would lack its closing " bytes", and a stray string would be
       copied over the data just past the " bytes" text. strcat is given only " bytes", so it
       appends to it the string a stale stack word points at; no near allocation the game makes
       is too large, so the game never quits here. */
    strcat(" bytes");
    Quit_With_Message(near_buffer);
}

/* Allocates a space of num_blocks blocks (paragraphs) from the far heap, quitting if there is not
   enough memory; writes its header (signature, size, one block used) and returns its segment. */
int far Allocate_Far_Space(unsigned num_blocks)
{
    volatile int space;  /* volatile: the code keeps the segment in a stack slot */
    last_far_alloc = farmalloc(((unsigned long)num_blocks << 4) + 16);
    if (last_far_alloc == 0)
        Allocation_Error(MEMORY_ERROR_LOW_MEMORY, num_blocks);
    space = FP_SEG(last_far_alloc) + 1;
    Far_Poke_Word(space, SPACE_HDR_SIGNATURE_1, 0x12FA);
    Far_Poke_Word(space, SPACE_HDR_SIGNATURE_2, 0x4ECF);
    Far_Poke_Word(space, SPACE_HDR_SIZE, num_blocks);
    Far_Poke_Word(space, SPACE_HDR_USED, 1);
    Update_Worst_Free();
    return space;
}

/* Allocates a space of num_blocks paragraphs with no space header (the LBX loaders' header buffer);
   returns its segment, or 0 if there is not enough memory. */
int far Allocate_Space_No_Header(unsigned num_blocks)
{
    int segment;

    last_far_alloc = farmalloc(((unsigned long)num_blocks << 4) + 16);
    if (last_far_alloc == 0)
        return 0;
    segment = FP_SEG(last_far_alloc) + 1;
    Update_Worst_Free();
    return segment;
}

/* Allocates a space of num_blocks paragraphs with no space header, for an LBX entry being loaded;
   returns its segment, or 0 if there is not enough memory. */
int far Allocate_Entry_Space(unsigned num_blocks)
{
    int segment;

    last_far_alloc = farmalloc(((unsigned long)num_blocks << 4) + 16);
    if (last_far_alloc == 0)
        return 0;
    segment = FP_SEG(last_far_alloc) + 1;
    Update_Worst_Free();
    return segment;
}

/* Marks how many blocks of the space (its header word 10) are used, in its header word 14,
   for Undo_Space_To_Mark to return to. */
void far Mark_Space(unsigned space)
{
    int used;  /* the code passes the word through a local */

    used = Far_Peek_Word(space, SPACE_HDR_USED);
    Far_Poke_Word(space, SPACE_HDR_MARK, used);
}

/* Frees the blocks allocated from the space since Mark_Space marked it. */
void far Undo_Space_To_Mark(unsigned space)
{
    int mark;  /* the code passes the word through a local */

    mark = Far_Peek_Word(space, SPACE_HDR_MARK);
    Far_Poke_Word(space, SPACE_HDR_USED, mark);
}

/* Frees every block of the space and allocates its first, of num_blocks blocks after a header of
   its own, quitting if the space is corrupted or too small; returns the block's segment. */
int far Allocate_First_Space_Block(unsigned space, unsigned num_blocks)
{
    register unsigned blocks = num_blocks;  /* copied, then counted up: the code does both */
    unsigned block;
    unsigned space_size;

    blocks = blocks + 1;  /* now with the block's header */
    block = space + 1;
    space_size = Far_Peek_Word(space, SPACE_HDR_SIZE);
    if (!Check_Space_Signature(space))
        Allocation_Error(MEMORY_ERROR_SPACE_CORRUPTED, blocks);
    /* LATENT BUG: a first block one paragraph too large for its space would pass, and would run
       16 bytes past the space's end into the next allocation. The test compares space_size with
       blocks, leaving out the space's own header block; every space the game allocates a first
       block from is far larger than what it asks of it. */
    if (space_size < blocks)
        Allocation_Error(MEMORY_ERROR_SPACE_TOO_SMALL, blocks - space_size);
    Far_Poke_Word(space, SPACE_HDR_USED, blocks + 1);
    Far_Poke_Word(block, SPACE_HDR_SIGNATURE_1, 0x12FA);
    Far_Poke_Word(block, SPACE_HDR_SIGNATURE_2, 0x4ECF);
    Far_Poke_Word(block, SPACE_HDR_SIZE, blocks - 1);
    Far_Poke_Word(block, SPACE_HDR_USED, 1);
    Far_Poke_Word(block, SPACE_HDR_MARK, 1);
    return block + 1;
}

/* Frees every block allocated from the space: only its header block stays used. The mark stays. */
void far Reset_Space(unsigned space)
{
    unsigned unused_size, unused_first_block;

    unused_first_block = space + 1;
    unused_size = Far_Peek_Word(space, SPACE_HDR_SIZE);
    Far_Poke_Word(space, SPACE_HDR_USED, 1);
}

/* Allocates the space's next free num_blocks blocks after a header of their own, quitting if the
   space is corrupted or too small; returns the block's segment. */
int far Allocate_Next_Space_Block(unsigned space_seg, unsigned num_blocks)
{
    register unsigned space = space_seg;  /* both copied: the code needs space in SI */
    unsigned blocks = num_blocks;  /* copied, then counted up: the code does both */
    unsigned block;

    blocks = blocks + 1;  /* now with the block's header */
    if (!Check_Space_Signature(space))
        Allocation_Error(MEMORY_ERROR_SPACE_CORRUPTED, blocks);
    if (Space_Free_Blocks(space) < blocks)
        Allocation_Error(MEMORY_ERROR_SPACE_TOO_SMALL, blocks - Space_Free_Blocks(space));
    block = Far_Peek_Word(space, SPACE_HDR_USED) + space;
    Far_Poke_Word(space, SPACE_HDR_USED, Far_Peek_Word(space, SPACE_HDR_USED) + blocks);
    Far_Poke_Word(block, SPACE_HDR_SIGNATURE_1, 0x12FA);
    Far_Poke_Word(block, SPACE_HDR_SIGNATURE_2, 0x4ECF);
    Far_Poke_Word(block, SPACE_HDR_SIZE, blocks - 1);
    Far_Poke_Word(block, SPACE_HDR_USED, 1);
    return block + 1;
}

/* Returns how many blocks (paragraphs) of the space are still free: its size less those used. */
unsigned far Space_Free_Blocks(unsigned space)
{
    unsigned free_blocks;  /* the result goes through a local in the code */

    free_blocks = Far_Peek_Word(space, SPACE_HDR_SIZE) - Far_Peek_Word(space, SPACE_HDR_USED);
    return free_blocks;
}

/* Returns a far pointer to the start of a space or block given by its segment. */
void far *far Segment_To_Far_Pointer(int segment)
{
    void far *result;  /* the pointer goes through a local in the code */
    int seg = segment;  /* the copy is the original's: the code passes the segment through a local */

    result = MK_FP(seg, 0);
    return result;
}

/* Returns the far address segment:offset as a long. */
unsigned long far Unused_Make_Far_Address(unsigned segment, unsigned offset)
{
    unsigned long result;
    unsigned seg = segment;  /* the copies are the original's: the code passes both through locals */
    unsigned off = offset;

    result = ((unsigned long)seg << 16) + off;
    return result;
}

/* Frees a space that Allocate_Far_Space, Allocate_Space_No_Header or Allocate_Entry_Space allocated,
   given by its segment (farmalloc's block starts a paragraph before it, at offset 4). */
void far Unused_Release_Space(int segment)
{
    last_far_alloc = MK_FP(segment - 1, 4);
    farfree(last_far_alloc);
}

/* Quits with a memory allocation error: kind is a MEMORY_ERROR_ constant, amount the
   blocks a space was short by; without debug, "Insufficient memory". */
void far Allocation_Error(int kind, int amount)
{
    char message[120];
    char number[20];

    if (Is_Debug_Disabled()) {
        strcpy(message, "Insufficient memory. You need at least ");
        itoa(required_free_memory, number, 10);
        strcat(message, number);
        strcat(message, "K free. Try removing all TSR's.");
        Quit_With_Message(message);
    }
    switch (kind) {
    case MEMORY_ERROR_LOW_MEMORY:
        strcpy(message, "Dynamic allocation too small for Allocate_Space()");
        itoa(amount, number, 10);
        strcat(message, " of ");
        strcat(message, number);
        strcat(message, " blocks");
        break;
    case MEMORY_ERROR_SPACE_TOO_SMALL:
        strcpy(message, "Failed to reload");
        strcat(message, " Allocate_Next_Block()");
        strcat(message, ": Short by ");
        itoa(amount, number, 10);
        strcat(message, number);
        strcat(message, " blocks");
        break;
    case MEMORY_ERROR_SPACE_CORRUPTED:
        strcpy(message, "Allocation space has been corrupted for");
        itoa(amount, number, 10);
        strcat(message, " Allocate_Next_Block()");
        strcat(message, " of ");
        strcat(message, number);
        strcat(message, " blocks");
        break;
    case MEMORY_ERROR_LOW_EMM:
        strcpy(message, "Failed to reload");
        strcat(message, " (EMM) ");
        strcat(message, " Allocate_Next_Block()");
        strcat(message, ": Short by ");
        itoa(amount, number, 10);
        strcat(message, number);
        strcat(message, " blocks");
        break;
    }
    Quit_With_Message(message);
}

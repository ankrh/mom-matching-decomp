/*
 * Loading LBX files: whole entries, or records of a data entry, into new memory, a space or the near
 * buffer, from expanded memory where the file is loaded there; and the messages for what can go wrong.
 */
#include "GLOBALS.H"
int required_free_memory;  /* in K */
int lbx_num_entries;
int lbx_second_header;  /* 1 if the open LBX's header was read at offset 0x200, 0 if at 0 */
int lbx_header_seg;  /* segment of the open LBX's header, its first 512 bytes */
char lbx_open_name[16];
int lbx_header_allocated = 0; /* 1: the header buffer has been allocated */
int lbx_file_handle = -1;  /* -1 when no LBX is open */
int lbx_header_mode = 0;  /* 2 makes every LBX load read the first header (at 0); never set, so always 0 */
/* directory prefixed to NAME.LBX when it does not open as is; "" for none, and so always, since
   nothing calls Unused_Set_LBX_Fallback_Path */
char lbx_fallback_path[50] = {0};

/* Loads an LBX entry into newly allocated memory; returns its segment. */
int far Load_LBX_Entry(char *name, int entry)
{
    Load_LBX_Entry_By_Mode(name, entry, 0, LOAD_ALLOCATE, 0);  /* result stays in AX: no return */
}

/* Loads an LBX entry into the start of the given space, replacing what it held; returns the
   entry's segment. */
int far Load_LBX_Entry_Into_Space(char *name, int entry, unsigned space)
{
    /* result stays in AX: no return, no jmp to the epilogue */
    Load_LBX_Entry_By_Mode(name, entry, space, LOAD_TO_SPACE, 0);
}

/* Loads an LBX entry into the given space after the blocks it already uses; returns the entry's
   segment. */
int far Append_LBX_Entry_To_Space(char *name, int entry, unsigned space)
{
    /* result stays in AX: no return, no jmp to the epilogue */
    Load_LBX_Entry_By_Mode(name, entry, space, LOAD_APPEND, 0);
}

/* Loads count records, from record first, of an LBX data entry into newly allocated memory;
   returns its segment. */
int far Load_LBX_Records(char *name, int entry, unsigned first, unsigned count, unsigned record_size)
{
    /* result stays in AX: no return */
    Load_LBX_Records_By_Mode(name, entry, 0, LOAD_ALLOCATE, first, count, record_size);
}

/* Loads count records, from record first, of an LBX data entry into the start of the given space,
   replacing what it held; returns the records' segment.
   Changed in CP 1.60 (M797FIX): in MAGIC.EXE its bytes hold part of the new-game screens' new
   book-picture code. */
int far Unused_Load_Records_Into_Space(char *name, int entry, unsigned space, unsigned first, unsigned count,
                  unsigned record_size)
{
    /* result stays in AX: no return */
    Load_LBX_Records_By_Mode(name, entry, space, LOAD_TO_SPACE, first, count, record_size);
}

/* Loads count records, from record first, of an LBX data entry into the given space after the
   blocks it already uses; returns the records' segment.
   Changed in CP 1.60 (M797FIX): in MAGIC.EXE its bytes hold part of the new-game screens' new
   book-picture code. */
int far Unused_Append_Records_To_Space(char *name, int entry, unsigned space, unsigned first, unsigned count,
                  unsigned record_size)
{
    /* result stays in AX: no return */
    Load_LBX_Records_By_Mode(name, entry, space, LOAD_APPEND, first, count, record_size);
}

/* Loads an LBX entry counted in the file's second header (at 0x200) into newly allocated memory;
   returns its segment. */
int far Unused_Load_Header2_LBX_Entry(char *name, int entry)
{
    Load_LBX_Entry_By_Mode(name, entry, 0, LOAD_ALLOCATE, 1);  /* result stays in AX: no return */
}

/* Loads an LBX entry counted in the file's second header into the start of the given space,
   replacing what it held; returns the entry's segment. */
int far Unused_Load_Header2_Into_Space(char *name, int entry, unsigned space)
{
    /* result stays in AX: no return, no jmp to the epilogue */
    Load_LBX_Entry_By_Mode(name, entry, space, LOAD_TO_SPACE, 1);
}

/* Loads an LBX entry counted in the file's second header into the given space after the blocks
   it already uses; returns the entry's segment. */
int far Unused_Append_Header2_To_Space(char *name, int entry, unsigned space)
{
    /* result stays in AX: no return, no jmp to the epilogue */
    Load_LBX_Entry_By_Mode(name, entry, space, LOAD_APPEND, 1);
}

/*
 * Loads an LBX entry, from EMM if it is loaded there: mode, a LOAD_ constant, says where in memory,
 * space being the space for all but LOAD_ALLOCATE. The entry is counted in the file's
 * second header (at 0x200) when second_header is set and lbx_header_mode is not 2. Quits on any error;
 * returns the entry's segment.
 */
int far Load_LBX_Entry_By_Mode(char *name, int entry, unsigned space, int mode, int second_header)
{
    int segment;
    int header_offset;
    int use_second_header;
    unsigned num_blocks;
    int read_segment;
    unsigned read_size;
    long header_pos;
    long entry_start;
    long entry_end;
    long num_bytes;
    char file_name[20];
    char path[60];

    if (entry < 0) {
        Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
    }
    if (lbx_header_allocated == 0) {
        lbx_header_allocated = 1;
        lbx_header_seg = Allocate_Space_No_Header(32);
    }
    Normalize_LBX_Name(name);
    if (second_header == 0 || lbx_header_mode == 2) {
        use_second_header = 0;
    } else {
        use_second_header = 1;
    }
    segment = Load_EMM_LBX_Entry(name, entry, space, mode, use_second_header);
    if (segment == 0) {
        if (lbx_file_handle == -1 || stricmp(name, lbx_open_name) != 0
            || lbx_second_header != use_second_header) {
            lbx_second_header = use_second_header;
            if (lbx_file_handle != -1) {
                LBX_Close(lbx_file_handle);
            }
            strcpy(lbx_open_name, name);
            strcpy(file_name, name);
            strcat(file_name, ".LBX");
            lbx_file_handle = LBX_Open(file_name);
            if (lbx_file_handle == 0) {
                if (lbx_fallback_path[0] == 0) {
                    Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
                }
                strcpy(path, lbx_fallback_path);
                strcat(path, file_name);
                lbx_file_handle = LBX_Open(path);
                if (lbx_file_handle == 0) {
                    Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
                }
            }
            if (lbx_second_header) {
                header_pos = 0x200;
            } else {
                header_pos = 0;
            }
            if (!LBX_Seek(header_pos, lbx_file_handle)) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            } else {
                LBX_Read_Segment(lbx_header_seg, 0x200, lbx_file_handle);
            }
            if (Far_Peek_Word(lbx_header_seg, LBX_SIGNATURE_AT) != LBX_SIGNATURE) {
                Quit_With_LBX_Error(name, LBX_ERROR_NOT_LBX, entry);
            }
            lbx_num_entries = Far_Peek_Word(lbx_header_seg, LBX_NUM_ENTRIES);
        }
        if (entry >= lbx_num_entries) {
            Quit_With_LBX_Error(name, LBX_ERROR_NO_ENTRY, entry);
        }
        /* the header's table of entry offsets starts at byte 8 */
        header_offset = entry * 4 + 8;
        entry_start = Far_Peek_Dword(lbx_header_seg, header_offset);
        entry_end = Far_Peek_Dword(lbx_header_seg, header_offset + 4);
        num_bytes = entry_end - entry_start;
        if (!LBX_Seek(entry_start, lbx_file_handle)) {
            Quit_With_LBX_Error(lbx_open_name, LBX_ERROR_CORRUPTED, entry);
        }
        num_blocks = num_bytes / 16 + 1;
        switch (mode) {
        case LOAD_ALLOCATE:
            segment = Allocate_Entry_Space(num_blocks);
            if (segment == 0) {
                Quit_With_LBX_Error(name, LBX_ERROR_LOW_MEMORY, entry);
            }
            break;
        case LOAD_TO_SPACE:
            if (!Check_Space_Signature(space)) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            }
            /* space header word 8: its size in blocks; word 10: the blocks it uses */
            if (Far_Peek_Word(space, SPACE_HDR_SIZE) - 1 < num_blocks) {
                /* LATENT BUG: an entry too large for the space it is loaded into would quit with
                   "was not properly allocated or has been corrupted", not "Allocation too small by
                   N pages". Quit_With_LBX_Error is passed LBX_ERROR_SPACE_CORRUPTED, which does not show the
                   shortfall passed with it, where Load_Reserved_EMM_Picture passes
                   LBX_ERROR_SPACE_TOO_SMALL; every space the game loads an entry into is large enough for it. */
                Quit_With_LBX_Error(name, LBX_ERROR_SPACE_CORRUPTED, entry,
                    num_blocks - Far_Peek_Word(space, SPACE_HDR_SIZE) + 1);
            }
            segment = space + 1;
            Far_Poke_Word(space, SPACE_HDR_USED, num_blocks + 1);
            break;
        case LOAD_APPEND:
            if (!Check_Space_Signature(space)) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            }
            if (Space_Free_Blocks(space) < num_blocks) {
                Quit_With_LBX_Error(name, LBX_ERROR_SPACE_TOO_SMALL, entry, num_blocks - Space_Free_Blocks(space));
            }
            segment = space + Far_Peek_Word(space, SPACE_HDR_USED);
            Far_Poke_Word(space, SPACE_HDR_USED, num_blocks + Far_Peek_Word(space, SPACE_HDR_USED));
            break;
        }
        /* read in 32K pieces, 0x800 paragraphs apart */
        read_segment = segment;
        read_size = 0x8000;
        while (num_bytes >= 0x8000L) {
            num_bytes -= 0x8000L;
            if (LBX_Read_Segment(read_segment, read_size, lbx_file_handle) == 0) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            }
            read_segment += 0x800;
        }
        if (num_bytes > 0) {
            read_size = num_bytes;
            if (LBX_Read_Segment(read_segment, read_size, lbx_file_handle) == 0) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            }
        }
    }
    Update_Worst_Free();
    return segment;
}

/*
 * Loads count records, from record first, of an LBX data entry, from EMM if it is loaded there:
 * mode, a LOAD_ constant, says where in memory, space being the space for all but LOAD_ALLOCATE. Quits on
 * any error, among them a record size other than the entry's and records past its end; returns the records' segment.
 */
int far Load_LBX_Records_By_Mode(char *name, int entry, unsigned space, int mode, unsigned first, unsigned count,
                  unsigned record_size)
{
    int segment;
    int header_offset;
    int second_header;
    unsigned num_records;
    unsigned num_blocks;
    int read_segment;
    unsigned read_size;
    unsigned file_record_size;
    long header_pos;
    long entry_start;
    long entry_end;
    long num_bytes;
    char file_name[20];
    char path[80];

    if (entry < 0) {
        Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
    }
    if (lbx_header_allocated == 0) {
        lbx_header_allocated = 1;
        lbx_header_seg = Allocate_Space_No_Header(32);
    }
    Normalize_LBX_Name(name);
    segment = Load_EMM_LBX_Records(name, entry, space, mode, first, count, record_size);
    second_header = 0;  /* always the header at 0, as in Load_LBX_Entry_By_Mode */
    if (segment == 0) {
        if (lbx_file_handle == -1 || stricmp(name, lbx_open_name) != 0
            || lbx_second_header != second_header) {
            lbx_second_header = second_header;
            if (lbx_file_handle != -1) {
                LBX_Close(lbx_file_handle);
            }
            strcpy(lbx_open_name, name);
            strcpy(file_name, name);
            strcat(file_name, ".LBX");
            lbx_file_handle = LBX_Open(file_name);
            if (lbx_file_handle == 0) {
                if (lbx_fallback_path[0] == 0) {
                    Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
                }
                strcpy(path, lbx_fallback_path);
                strcat(path, file_name);
                lbx_file_handle = LBX_Open(path);
                if (lbx_file_handle == 0) {
                    Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
                }
            }
            if (lbx_file_handle == 0) {  /* checked again, as in the original */
                Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
            }
            header_pos = 0;
            if (!LBX_Seek(header_pos, lbx_file_handle)) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            } else {
                LBX_Read_Segment(lbx_header_seg, 0x200, lbx_file_handle);
            }
            if (Far_Peek_Word(lbx_header_seg, LBX_SIGNATURE_AT) != LBX_SIGNATURE) {
                Quit_With_LBX_Error(name, LBX_ERROR_NOT_LBX, entry);
            }
            lbx_num_entries = Far_Peek_Word(lbx_header_seg, LBX_NUM_ENTRIES);
        }
        if (entry >= lbx_num_entries) {
            Quit_With_LBX_Error(name, LBX_ERROR_NO_ENTRY, entry);
        }
        /* the header's table of entry offsets starts at byte 8 */
        header_offset = entry * 4 + 8;
        entry_start = Far_Peek_Dword(lbx_header_seg, header_offset);
        entry_end = Far_Peek_Dword(lbx_header_seg, header_offset + 4);
        num_bytes = entry_end - entry_start;
        if (!LBX_Seek(entry_start, lbx_file_handle)) {
            Quit_With_LBX_Error(lbx_open_name, LBX_ERROR_CORRUPTED, entry);
        }
        /* a data entry starts with its number of records and their size */
        LBX_Read_Buffer(&num_records, 2, lbx_file_handle);
        LBX_Read_Buffer(&file_record_size, 2, lbx_file_handle);
        if (file_record_size == 0 || record_size != file_record_size) {
            Quit_With_LBX_Error(lbx_open_name, LBX_ERROR_RECORD_SIZE, entry);
        }
        if (first + count > num_records) {
            Quit_With_LBX_Error(lbx_open_name, LBX_ERROR_NO_RECORD, entry);
        }
        entry_start += (long)first * file_record_size + 4;
        if (!LBX_Seek(entry_start, lbx_file_handle)) {
            Quit_With_LBX_Error(lbx_open_name, LBX_ERROR_CORRUPTED, entry);
        }
        num_bytes = (long)count * file_record_size;
        num_blocks = num_bytes / 16 + 1;
        switch (mode) {
        case LOAD_ALLOCATE:
            segment = Allocate_Entry_Space(num_blocks);
            if (segment == 0) {
                Quit_With_LBX_Error(name, LBX_ERROR_LOW_MEMORY, entry);
            }
            break;
        case LOAD_TO_SPACE:
            if (!Check_Space_Signature(space)) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            }
            /* space header word 8: its size in blocks; word 10: the blocks it uses */
            if (Far_Peek_Word(space, SPACE_HDR_SIZE) - 1 < num_blocks) {
                /* LATENT BUG: records too large for the space they are loaded into would quit with
                   "was not properly allocated or has been corrupted", not "Allocation too small by
                   N pages". Quit_With_LBX_Error is passed LBX_ERROR_SPACE_CORRUPTED, which does not show the
                   shortfall passed with it, where Load_Reserved_EMM_Picture passes LBX_ERROR_SPACE_TOO_SMALL; only
                   Unused_Load_Records_Into_Space, which nothing calls, passes LOAD_TO_SPACE. */
                Quit_With_LBX_Error(name, LBX_ERROR_SPACE_CORRUPTED, entry,
                    num_blocks - Far_Peek_Word(space, SPACE_HDR_SIZE) + 1);
            }
            segment = space + 1;
            Far_Poke_Word(space, SPACE_HDR_USED, num_blocks + 1);
            break;
        case LOAD_APPEND:
            if (!Check_Space_Signature(space)) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            }
            if (Space_Free_Blocks(space) < num_blocks) {
                Quit_With_LBX_Error(name, LBX_ERROR_SPACE_TOO_SMALL, entry, num_blocks - Space_Free_Blocks(space));
            }
            segment = space + Far_Peek_Word(space, SPACE_HDR_USED);
            Far_Poke_Word(space, SPACE_HDR_USED, num_blocks + Far_Peek_Word(space, SPACE_HDR_USED));
            break;
        }
        /* read in 32K pieces, 0x800 paragraphs apart */
        read_segment = segment;
        read_size = 0x8000;
        while (num_bytes >= 0x8000L) {
            num_bytes -= 0x8000L;
            if (LBX_Read_Segment(read_segment, read_size, lbx_file_handle) == 0) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            }
            read_segment += 0x800;
        }
        if (num_bytes > 0) {
            read_size = num_bytes;
            if (LBX_Read_Segment(read_segment, read_size, lbx_file_handle) == 0) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            }
        }
    }
    Update_Worst_Free();
    return segment;
}

/*
 * Reads records first..first+count-1 of an LBX entry into the given near buffer (their size taken
 * modulo 60000), from EMM if Read_EMM_LBX_Records has them; quits via Quit_With_LBX_Error on any error.
 */
void far Load_LBX_Records_To_Buffer(char *name, int entry, void *buffer, int first, int count, int record_size)
{
    int emm_result;
    int header_offset;
    int second_header;
    unsigned num_records;
    unsigned num_bytes;
    unsigned file_record_size;
    long header_pos;
    long entry_start;
    long entry_end;
    long entry_size;
    char file_name[20];
    char path[80];

    if (entry < 0) {
        Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
    }
    if (lbx_header_allocated == 0) {
        lbx_header_allocated = 1;
        lbx_header_seg = Allocate_Space_No_Header(32);
    }
    Normalize_LBX_Name(name);
    emm_result = Read_EMM_LBX_Records(name, entry, buffer, first, count, record_size);
    second_header = 0;  /* always the header at 0, as in Load_LBX_Entry_By_Mode */
    if (emm_result == 0) {
        if (lbx_file_handle == -1 || stricmp(name, lbx_open_name) != 0
            || lbx_second_header != second_header) {
            lbx_second_header = second_header;
            if (lbx_file_handle != -1) {
                LBX_Close(lbx_file_handle);
            }
            strcpy(lbx_open_name, name);
            strcpy(file_name, name);
            strcat(file_name, ".LBX");
            lbx_file_handle = LBX_Open(file_name);
            if (lbx_file_handle == 0) {
                if (lbx_fallback_path[0] == 0) {
                    Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
                }
                strcpy(path, lbx_fallback_path);
                strcat(path, file_name);
                lbx_file_handle = LBX_Open(path);
                if (lbx_file_handle == 0) {
                    Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
                }
            }
            header_pos = 0;
            if (!LBX_Seek(header_pos, lbx_file_handle)) {
                Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
            } else {
                LBX_Read_Segment(lbx_header_seg, 0x200, lbx_file_handle);
            }
            if (Far_Peek_Word(lbx_header_seg, LBX_SIGNATURE_AT) != LBX_SIGNATURE) {
                Quit_With_LBX_Error(name, LBX_ERROR_NOT_LBX, entry);
            }
            lbx_num_entries = Far_Peek_Word(lbx_header_seg, LBX_NUM_ENTRIES);
        }
        if (entry >= lbx_num_entries) {
            Quit_With_LBX_Error(name, LBX_ERROR_NO_ENTRY, entry);
        }
        /* the header's table of entry offsets starts at byte 8 */
        header_offset = entry * 4 + 8;
        entry_start = Far_Peek_Dword(lbx_header_seg, header_offset);
        entry_end = Far_Peek_Dword(lbx_header_seg, header_offset + 4);
        entry_size = entry_end - entry_start;
        if (!LBX_Seek(entry_start, lbx_file_handle)) {
            Quit_With_LBX_Error(lbx_open_name, LBX_ERROR_CORRUPTED, entry);
        }
        LBX_Read_Buffer(&num_records, 2, lbx_file_handle);
        LBX_Read_Buffer(&file_record_size, 2, lbx_file_handle);
        if (file_record_size == 0 || record_size != file_record_size) {
            Quit_With_LBX_Error(lbx_open_name, LBX_ERROR_RECORD_SIZE, entry);
        }
        if (first + count > num_records) {
            Quit_With_LBX_Error(lbx_open_name, LBX_ERROR_NO_RECORD, entry);
        }
        entry_start += (long)first * file_record_size + 4;
        if (!LBX_Seek(entry_start, lbx_file_handle)) {
            Quit_With_LBX_Error(lbx_open_name, LBX_ERROR_CORRUPTED, entry);
        }
        entry_size = (long)count * file_record_size;
        /* LATENT BUG: records of 60000 bytes or more would be read only in part, or not at all,
           with no error. num_bytes is entry_size modulo 60000, not capped at it, so only the bytes
           past the last multiple of 60000 are read; every caller reads a few thousand at most. */
        num_bytes = entry_size % 60000L;
        if (!LBX_Read_Buffer(buffer, num_bytes, lbx_file_handle)) {
            Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
        }
    }
    Update_Worst_Free();
}

/*
 * Opens NAME.LBX unless it is already open (reading the second header, at 0x200, when
 * second_header is set and lbx_header_mode is not 2), gives an entry's file offset and size, and returns
 * the file handle.
 */
int far Open_LBX_Entry(char *name, int entry, long *entry_start, long *entry_size, int second_header)
{
    int use_second_header;
    int header_offset;
    long entry_end;
    long header_pos;
    char file_name[20];
    char path[80];

    if (entry < 0) {
        Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
    }
    if (lbx_header_allocated == 0) {
        lbx_header_allocated = 1;
        lbx_header_seg = Allocate_Space_No_Header(32);
    }
    Normalize_LBX_Name(name);
    if (second_header == 0 || lbx_header_mode == 2) {
        use_second_header = 0;
    } else {
        use_second_header = 1;
    }
    if (lbx_file_handle == -1 || stricmp(name, lbx_open_name) != 0
        || lbx_second_header != use_second_header) {
        lbx_second_header = use_second_header;
        if (lbx_file_handle != -1) {
            LBX_Close(lbx_file_handle);
        }
        strcpy(lbx_open_name, name);
        strcpy(file_name, name);
        strcat(file_name, ".LBX");
        lbx_file_handle = LBX_Open(file_name);
        if (lbx_file_handle == 0) {
            if (lbx_fallback_path[0] == 0) {
                Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
            }
            strcpy(path, lbx_fallback_path);
            strcat(path, file_name);
            lbx_file_handle = LBX_Open(path);
            if (lbx_file_handle == 0) {
                Quit_With_LBX_Error(name, LBX_ERROR_NOT_FOUND, entry);
            }
        }
        if (lbx_second_header) {
            header_pos = 0x200;
        } else {
            header_pos = 0;
        }
        if (!LBX_Seek(header_pos, lbx_file_handle)) {
            Quit_With_LBX_Error(name, LBX_ERROR_CORRUPTED, entry);
        } else {
            LBX_Read_Segment(lbx_header_seg, 0x200, lbx_file_handle);
        }
        if (Far_Peek_Word(lbx_header_seg, LBX_SIGNATURE_AT) != LBX_SIGNATURE) {
            Quit_With_LBX_Error(name, LBX_ERROR_NOT_LBX, entry);
        }
        lbx_num_entries = Far_Peek_Word(lbx_header_seg, LBX_NUM_ENTRIES);
    }
    if (entry >= lbx_num_entries) {
        Quit_With_LBX_Error(name, LBX_ERROR_NO_ENTRY, entry);
    }
    /* the header's table of entry offsets starts at byte 8 */
    header_offset = entry * 4 + 8;
    *entry_start = Far_Peek_Dword(lbx_header_seg, header_offset);
    entry_end = Far_Peek_Dword(lbx_header_seg, header_offset + 4);
    *entry_size = entry_end - *entry_start;
    return lbx_file_handle;
}

/* Sets the path that the LBX loaders put before NAME.LBX when it does not open from the current
   directory. */
void far Unused_Set_LBX_Fallback_Path(char *path)
{
    strcpy(lbx_fallback_path, path);
}

/*
 * Quits the game with the message for an LBX error ("NAME.LBX [entry N] " and the text for
 * error_code 1..16, none for 6); pages_short is how many blocks too small a space was, passed
 * with errors 4 and 5 and shown by error 5.
 */
void far Quit_With_LBX_Error(char *name, int error_code, int entry, int pages_short)
{
    char message[120];
    char number[20];

    strcpy(message, name);
    itoa(entry, number, 10);
    strcat(message, ".LBX [entry ");
    strcat(message, number);
    strcat(message, "] ");
    switch (error_code) {
    case LBX_ERROR_NOT_FOUND:
        strcat(message, " could not be found.");
        break;
    case LBX_ERROR_CORRUPTED:
        strcat(message, " has been corrupted.");
        break;
    case LBX_ERROR_LOW_MEMORY:
        strcpy(message, "Insufficient memory. You need at least ");
        itoa(required_free_memory, number, 10);
        strcat(message, number);
        strcat(message, "K free. Try removing all TSR's.");
        break;
    case LBX_ERROR_SPACE_CORRUPTED:
        strcat(message, " was not properly allocated or has been corrupted.");
        break;
    case LBX_ERROR_SPACE_TOO_SMALL:
        strcat(message, " failed to reload. Allocation too small by ");
        itoa(pages_short, number, 10);
        strcat(message, number);
        strcat(message, " pages");
        break;
    case LBX_ERROR_NOT_LBX:
        strcat(message, " is not an LBX file");
        break;
    case LBX_ERROR_NO_ENTRY:
        strcat(message, " exceeds number of LBX entries");
        break;
    case LBX_ERROR_RECORD_SIZE:
        strcat(message, " has an incorrect record size");
        break;
    case LBX_ERROR_NO_RECORD:
        strcat(message, " exceeds number of defined records");
        break;
    case LBX_ERROR_EMM_RELOAD:
        strcpy(message, name);
        strcat(message, ".LBX");
        strcat(message, " cannot be reloaded into EMS w/o being first released.");
        break;
    case LBX_ERROR_LOW_EMM:
        strcat(message, " EMM loading error. Insufficient EMM.");
        break;
    case LBX_ERROR_NOT_PICTURES:
        strcat(message, " Only pictures may be loaded into reserved EMM");
        break;
    case LBX_ERROR_UNUSED_LOW_RESERVED_EMM:
        strcat(message, " EMM loading error. Insufficient EMM.");
        strcat(message, " (Reserved EMM) ");
        /* LATENT BUG: error 14's message would run on into error 15's and say "EMM loading
           error. Insufficient EMM. (Reserved EMM)" twice. Case 14 has no break; nothing passes
           error 14 to Quit_With_LBX_Error. */
    case LBX_ERROR_LOW_RESERVED_EMM:
        strcat(message, " LBX to");
        strcat(message, " EMM loading error. Insufficient EMM.");
        strcat(message, " (Reserved EMM) ");
        break;
    case LBX_ERROR_FRAME_TOO_LARGE:
        strcat(message, " Vga file animation frames cannot exceed 65536 bytes");
    }
    Quit_With_Message(message);
}

/* Puts an LBX file name into the form the loaders use: upper case (every byte above 0x60,
   'a' and up, loses 0x20) and ending before its extension (each '.' becomes a 0). */
void far Normalize_LBX_Name(char *name)
{
    int i;

    for (i = 0; name[i] != 0; i++) {
        if (name[i] > 0x60) {
            name[i] -= 'a' - 'A';
        }
        if (name[i] == '.') {
            name[i] = 0;
        }
    }
}

/* Sets the free memory, in K, that the "Insufficient memory" LBX error asks for. */
void far Set_Required_Free_Memory(int kilobytes)
{
    required_free_memory = kilobytes;
}

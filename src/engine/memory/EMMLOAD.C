/*
 * Expanded memory (EMM): loading LBX files and entries into it and out of it again, the named handles
 * that hold them, the reserve kept for the game, and the EMMDATAH block allocator.
 */
#include <dos.h>
#include "GLOBALS.H"
int saved_emm_data_used;   /* emm_data_used as Unused_Mark_EMM_Data saved it */
int emm_overlay_handle;
int emm_data_used;   /* paragraphs allocated from the page frame's start, under EMMDATAH */
int emm_data_handle;
char unused_emm_bytes[2];
int vga_file_handle;
int found_emm_reserved;   /* the reserved flag of the handle Find_EMM_Handle last found */
int yo_moma_handle;
int emm_ready;   /* 1 once Init_EMM has set EMM up */
struct Emm_Handle emm_handles[MAX_EMM_HANDLES];
int emm_page_frame = 0;   /* segment */
char emm_device_name[] = "EMMXXXX0";
/* four (logical, physical) page word pairs */
char emm_page_map[16] = {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0};
int reserved_emm_left = 40;   /* in 16K blocks */
int num_emm_handles = 0;

char yo_moma_name[] = "YO MOMA";
char new_yo_moma_name[] = "YO MOMA";
char unused_emm_zero_bytes[2] = {0};
/*
 * Sets up EMM at startup: finds or allocates the "YO MOMA" handle, takes the LBX files an earlier
 * program left in EMM into emm_handles, quits if there is too little EMM, and reserves VGAFILEH and EMMDATAH.
 */
void far Init_EMM(void)
{
    int num_handles;
    char buf[100];   /* a handle's name, or the quit message */
    int handle;

    if (EMM_Detect() != 0) {
        num_handles = EMM_Get_Handle_Count();
        yo_moma_handle = 0;
        for (handle = 1; handle < num_handles && yo_moma_handle == 0; handle++) {
            if (EMM_Get_Handle_Name(buf, handle) != 0 && stricmp(yo_moma_name, buf) == 0)
                yo_moma_handle = handle;
        }
        num_emm_handles = 0;
        if (yo_moma_handle == 0) {
            yo_moma_handle = Allocate_EMM_Handle(1, new_yo_moma_name, 0);
        } else {
            strcpy(emm_handles[num_emm_handles].name, yo_moma_name);
            emm_handles[num_emm_handles].reserved = 0;
            emm_handles[num_emm_handles].handle = yo_moma_handle;
            num_emm_handles = 1;
        }
        if (yo_moma_handle <= 0) {
            Required_EMM_Message(buf);
            Quit_With_Message(buf);
        }
        emm_ready = 1;
        /* The named handles after YO MOMA are LBX files an earlier program loaded. */
        for (handle = yo_moma_handle + 1; handle < 50 && num_emm_handles < MAX_EMM_HANDLES; handle++) {
            if (EMM_Get_Handle_Name(buf, handle) != 0 && buf[0] != 0) {
                emm_handles[num_emm_handles].reserved = 0;
                strcpy(emm_handles[num_emm_handles].name, buf);
                emm_handles[num_emm_handles].handle = handle;
                num_emm_handles++;
            }
        }
        if ((int)EMM_Get_Free_Pages() < reserved_emm_left) {
            Required_EMM_Message(buf);
            Quit_With_Message(buf);
        }
        vga_file_handle = Allocate_EMM_Handle(5, "VGAFILEH", 1);
        emm_data_handle = Allocate_EMM_Handle(4, "EMMDATAH", 1);
        emm_data_used = 0;
    } else {
        Required_EMM_Message(buf);
        Quit_With_Message(buf);
    }
}
/* Loads LBX file name into EMM under a handle that is not reserved (kind 0), via Load_LBX_File_To_EMM. */
void far Unused_Load_LBX_To_EMM(char *name)
{
    Load_LBX_File_To_EMM(name, 0);
}

/* Loads LBX file name whole into reserved EMM, quitting if the reserve is too small. */
void far Load_LBX_To_Reserved_EMM(char *name)
{
    Load_LBX_File_To_EMM(name, 1);
}
/*
 * Loads LBX file name whole into EMM under a handle of its name, reserved (1) or not (0); quits if it
 * is already there, or if reserved EMM is short. Returns the handle, or 0 if unreserved EMM is short.
 */
int far Load_LBX_File_To_EMM(char *name, int reserved)
{
    int file_handle;
    int handle;
    int already_loaded;
    int num_pages;
    int page_frame;
    int chunk;
    int page;
    long size;
    long offset;   /* counted up and never read, as the code has it */
    char file_name[20];
    char emm_name[20];
    register int i;
    register int j;

    Normalize_LBX_Name(name);
    strcpy(emm_name, name);
    /* Pad the name with zeros to the 9 bytes of an EMM handle's name. */
    for (i = 0; emm_name[i] != 0; i++)
        ;
    for (j = i; j < 9; j++)
        emm_name[j] = 0;
    already_loaded = 0;
    for (i = 0; i < num_emm_handles; i++) {
        if (stricmp(emm_handles[i].name, emm_name) == 0)
            already_loaded = 1;
    }
    if (already_loaded != 0)
        Quit_With_LBX_Error(emm_name, LBX_ERROR_EMM_RELOAD, 0);
    if (emm_ready != 0 && num_emm_handles < MAX_EMM_HANDLES) {
        strcpy(file_name, emm_name);
        strcat(file_name, ".LBX");
        size = Get_File_Size(file_name);
        if (size != 0) {
            num_pages = size / EMM_PAGE_SIZE;
            if (size % EMM_PAGE_SIZE)
                num_pages++;
            /* Unreserved EMM may not eat into the reserve. */
            if (reserved == 0 && EMM_Get_Free_Pages() < reserved_emm_left + num_pages)
                return 0;
            handle = Allocate_EMM_Handle(num_pages, emm_name, reserved);
            if (handle != 0) {
                page_frame = EMM_Get_Page_Frame();
                page = 0;
                if (page_frame != 0) {
                    file_handle = LBX_Open(file_name);
                    if (file_handle != 0) {
                        offset = 0;
                        chunk = EMM_PAGE_SIZE;
                        while (size >= EMM_PAGE_SIZE) {
                            size -= EMM_PAGE_SIZE;
                            EMM_Map_Four_Pages(handle, page);
                            LBX_Read_Segment(page_frame, chunk, file_handle);
                            page++;
                            offset += EMM_PAGE_SIZE;
                        }
                        if (size > 0) {
                            chunk = size;
                            EMM_Map_Four_Pages(handle, page);
                            LBX_Read_Segment(page_frame, chunk, file_handle);
                        }
                        LBX_Close(file_handle);
                    }
                }
            } else if (reserved == 1) {
                Quit_With_LBX_Error(name, LBX_ERROR_LOW_RESERVED_EMM, 0);
            }
        }
    }
    /* LATENT BUG: were TERRAIN.LBX missing or empty, EMM not set up or emm_handles full, the
       overland map's terrain would be drawn through a stray EMM handle. handle is set only where
       Allocate_EMM_Handle is called and is returned unset otherwise; Load_Terrain_And_Map_Pictures,
       the one caller that keeps it, has just loaded entries of TERRAIN.LBX, Init_EMM sets EMM up
       or quits, and the game holds far fewer than 40 handles. */
    return handle;
}
/* Loads entry of LBX file name into unreserved EMM under its own handle, named emm_name.
   Changed in CP 1.60 (W816OPT): in WIZARDS.EXE its bytes hold part of Allocate_Game_Data's new
   code. */
void far Unused_Load_Entry_To_EMM(char *name, int entry, char *emm_name)
{
    Load_Entry_To_EMM_By_Header(name, entry, 0, emm_name);
}
/* Loads entry of LBX file name, counted in the file's second header, into unreserved EMM under
   its own handle, named emm_name.
   Changed in CP 1.60 (W816OPT): in WIZARDS.EXE its bytes hold part of Allocate_Game_Data's new
   code. */
void far Unused_Load_2nd_Hdr_Entry_To_EMM(char *name, int entry, char *emm_name)
{
    Load_Entry_To_EMM_By_Header(name, entry, 1, emm_name);
}
/*
 * Loads entry of LBX file name, counted in its first or second header, into unreserved EMM under its
 * own handle, named emm_name; quits if that name is already in EMM or EMM is short.
 */
void far Load_Entry_To_EMM_By_Header(char *name, int entry, int second_header, char *emm_name)
{
    int file_handle;
    int handle;
    int already_loaded;
    int page;
    int num_pages;
    int page_frame;
    int chunk;
    long left;
    long size;
    long offset;
    char lbx_name[20];
    char padded_emm_name[20];
    register int i;
    int j;

    Normalize_LBX_Name(name);
    strcpy(lbx_name, name);
    strcpy(padded_emm_name, emm_name);
    /* Pad the name with zeros to the 9 bytes of an EMM handle's name. */
    for (i = 0; padded_emm_name[i] != 0; i++)
        ;
    for (j = i; j < 9; j++)
        padded_emm_name[j] = 0;
    already_loaded = 0;
    for (i = 0; i < num_emm_handles; i++) {
        if (stricmp(emm_handles[i].name, padded_emm_name) == 0)
            already_loaded = 1;
    }
    if (already_loaded != 0)
        Quit_With_LBX_Error(lbx_name, LBX_ERROR_EMM_RELOAD, 0);
    if (emm_ready != 0 && num_emm_handles < MAX_EMM_HANDLES) {
        file_handle = Open_LBX_Entry(lbx_name, entry, &offset, &size, second_header);
        if (LBX_Seek(offset, file_handle) == 0)
            Quit_With_LBX_Error(lbx_name, LBX_ERROR_CORRUPTED, entry);
        num_pages = size / EMM_PAGE_SIZE;
        if (size % EMM_PAGE_SIZE)
            num_pages++;
        handle = Allocate_EMM_Handle(num_pages, padded_emm_name, 0);
        if (handle == 0)
            Quit_With_LBX_Error(lbx_name, LBX_ERROR_LOW_EMM, 0);
        page_frame = EMM_Get_Page_Frame();
        page = 0;
        left = size;
        chunk = EMM_PAGE_SIZE;
        while (left >= EMM_PAGE_SIZE) {
            left -= EMM_PAGE_SIZE;
            EMM_Map_Four_Pages(handle, page);
            LBX_Read_Segment(page_frame, chunk, file_handle);
            page++;
        }
        if (left > 0) {
            /* LATENT BUG: an entry whose size is not a multiple of 16K would be loaded short, its last
               part cut to fewer than 16 bytes. chunk is left % 0x10L, not left; nothing calls
               Unused_Load_Entry_To_EMM or Unused_Load_2nd_Hdr_Entry_To_EMM, the only ways here. */
            chunk = left % 0x10L;
            EMM_Map_Four_Pages(handle, page);
            LBX_Read_Segment(page_frame, chunk, file_handle);
        }
    }
}
/* Loads at most max_size bytes of entry of LBX file name, from byte skip on, into EMM under its
   own handle, named emm_name. */
void far Unused_Load_Entry_Part_To_EMM(char *name, int entry, char *emm_name, long skip, long max_size)
{
    Load_Entry_Part_To_EMM_By_Header(name, entry, 0, emm_name, skip, max_size);
}
/* Loads at most max_size bytes of entry of LBX file name, counted in the file's second header, from
   byte skip on, into EMM under its own handle, named emm_name. */
void far Unused_Load_2nd_Hdr_Part_To_EMM(char *name, int entry, char *emm_name, long skip, long max_size)
{
    Load_Entry_Part_To_EMM_By_Header(name, entry, 1, emm_name, skip, max_size);
}
/*
 * Loads at most max_size bytes of entry of LBX file name, counted in its first or second header, from
 * byte skip on, into EMM under its own handle, named emm_name; quits if that name is already in EMM,
 * nothing is left after skip or EMM is short.
 */
void far Load_Entry_Part_To_EMM_By_Header(char *name, int entry, int second_header, char *emm_name,
    long skip, long max_size)
{
    int file_handle;
    int handle;
    int already_loaded;
    int page;
    int num_pages;
    int page_frame;
    int chunk;
    long left;
    long size;
    long offset;
    char lbx_name[20];
    char padded_emm_name[20];
    register int i;
    int j;

    Normalize_LBX_Name(name);
    strcpy(lbx_name, name);
    strcpy(padded_emm_name, emm_name);
    /* Pad the name with zeros to the 9 bytes of an EMM handle's name. */
    for (i = 0; padded_emm_name[i] != 0; i++)
        ;
    for (j = i; j < 9; j++)
        padded_emm_name[j] = 0;
    already_loaded = 0;
    for (i = 0; i < num_emm_handles; i++) {
        if (stricmp(emm_handles[i].name, padded_emm_name) == 0)
            already_loaded = 1;
    }
    if (already_loaded != 0)
        Quit_With_LBX_Error(lbx_name, LBX_ERROR_EMM_RELOAD, 0);
    if (emm_ready != 0 && num_emm_handles < MAX_EMM_HANDLES) {
        file_handle = Open_LBX_Entry(lbx_name, entry, &offset, &size, second_header);
        offset += skip;
        size -= skip;
        if (size <= 0)
            Quit_With_LBX_Error(lbx_name, LBX_ERROR_CORRUPTED, entry);
        if (max_size < size)
            size = max_size;
        if (LBX_Seek(offset, file_handle) == 0)
            Quit_With_LBX_Error(lbx_name, LBX_ERROR_CORRUPTED, entry);
        num_pages = size / EMM_PAGE_SIZE;
        if (size % EMM_PAGE_SIZE)
            num_pages++;
        /* LATENT BUG: part of an entry loaded this way could by chance count against the EMM reserve
           and be freed before another of the game's programs runs. Allocate_EMM_Handle is passed no
           reserved flag and takes whatever word is on the stack for it; nothing calls
           Unused_Load_Entry_Part_To_EMM or Unused_Load_2nd_Hdr_Part_To_EMM, the only ways here. */
        handle = Allocate_EMM_Handle(num_pages, padded_emm_name);
        if (handle == 0)
            Quit_With_LBX_Error(lbx_name, LBX_ERROR_LOW_EMM, 0);
        page_frame = EMM_Get_Page_Frame();
        page = 0;
        left = size;
        chunk = EMM_PAGE_SIZE;
        while (left >= EMM_PAGE_SIZE) {
            left -= EMM_PAGE_SIZE;
            EMM_Map_Four_Pages(handle, page);
            LBX_Read_Segment(page_frame, chunk, file_handle);
            page++;
        }
        if (left > 0) {
            chunk = left;
            EMM_Map_Four_Pages(handle, page);
            LBX_Read_Segment(page_frame, chunk, file_handle);
        }
    }
}
/*
 * Loads entry of LBX file name, if it is in EMM, counted in its first or second header, into new
 * space, space seg or the end of space seg (mode 0, 1, 2); returns the segment, or 0. A picture in
 * reserved EMM stays there: only its header is loaded, by Load_Reserved_EMM_Picture.
 */
int far Load_EMM_LBX_Entry(char *name, int entry, unsigned seg, int mode, int second_header)
{
    int handle;
    int num_entries;
    int lbx_type;
    int chunk;
    int dst;
    unsigned num_blocks;
    long start;
    long size;
    long pos;
    register unsigned space = seg;
    register int result = 0;

    handle = Find_EMM_Handle(name);
    if (handle != 0) {
        if (found_emm_reserved == 1) {
            /* The LBX header's word 6 is the file's type, 0 for pictures. */
            EMM_Read(&lbx_type, 0, 6L, 2, handle);
            if (lbx_type != 0)
                Quit_With_LBX_Error(name, LBX_ERROR_NOT_PICTURES, entry);
            else
                result = Load_Reserved_EMM_Picture(handle, name, entry, space, mode, second_header);
        } else {
            EMM_Read(&num_entries, 0, 0, 0, 2, handle);
            if (entry >= num_entries)
                return 0;
            if (second_header == 0)
                pos = ((long)entry << 2) + 8;
            else
                pos = ((long)entry << 2) + 0x208;
            EMM_Read(&start, 0, pos, 4, handle);
            EMM_Read(&size, 0, pos + 4, 4, handle);
            size -= start;
            if (size > 0) {
                num_blocks = size / 16;
                /* LATENT BUG: an entry whose size is not a multiple of 16 bytes could get a paragraph too
                   few and overrun the memory after it. num_blocks & 0xF tests the quotient, not size's
                   remainder; the game loads no LBX file into unreserved EMM, the only way here. */
                if (num_blocks & 0xF)
                    num_blocks++;
                switch (mode) {
                case LOAD_ALLOCATE:
                    result = Allocate_Entry_Space(num_blocks);
                    if (result == 0)
                        return 0;
                    break;
                case LOAD_TO_SPACE:
                    if (Check_Space_Signature(space) == 0)
                        return 0;
                    if (Far_Peek_Word(space, SPACE_HDR_SIZE) - 1 < num_blocks)
                        return 0;
                    result = space + 1;
                    Far_Poke_Word(space, SPACE_HDR_USED, num_blocks + 1);
                    break;
                case LOAD_APPEND:
                    /* LATENT BUG: an entry appended to a corrupted space would be loaded into it instead
                       of refused. Check_Space_Signature is passed space == 0, not space, so it tests
                       segment 0 (or 1), which has no signature; the game loads no LBX file into
                       unreserved EMM, the only way here. */
                    if (Check_Space_Signature(space == 0) != 0)
                        return 0;
                    if (Space_Free_Blocks(space) < num_blocks)
                        return 0;
                    result = space + Far_Peek_Word(space, SPACE_HDR_USED);
                    Far_Poke_Word(space, SPACE_HDR_USED, num_blocks + Far_Peek_Word(space, SPACE_HDR_USED));
                    break;
                }
                if (result != 0) {
                    /* Read in 32K chunks, 0x800 paragraphs each. */
                    dst = result;
                    chunk = 0x8000;
                    while (size > 0x8000L) {
                        size -= 0x8000L;
                        EMM_Read(0, dst, start, chunk, handle);
                        start += 0x8000L;
                        dst += 0x800;
                    }
                    if (size > 0) {
                        chunk = size % 0x8000L;
                        EMM_Read(0, dst, start, chunk, handle);
                    }
                }
            }
        }
    }
    return result;
}
/*
 * Loads the 16-byte header of picture entry of LBX file name, in reserved EMM under handle, into one
 * new paragraph, paragraph of space seg or paragraph at its end (mode 0, 1, 2), and points it at the
 * picture's data in EMM (handle, 16K page, offset); returns its segment. second_header is unused.
 */
int far Load_Reserved_EMM_Picture(int handle, char *name, int entry, unsigned seg, int mode, int unused_second_header)
{
    int num_entries;
    unsigned num_blocks;
    int page_offset;
    int page;
    long start;
    long pos;
    register unsigned space = seg;
    int result = 0;

    EMM_Read(&num_entries, 0, 0, 0, 2, handle);
    if (entry >= num_entries)
        Quit_With_LBX_Error(name, LBX_ERROR_NO_ENTRY, entry);
    pos = ((long)entry << 2) + 8;
    EMM_Read(&start, 0, pos, 4, handle);
    num_blocks = 1;
    switch (mode) {
    case LOAD_ALLOCATE:
        result = Allocate_Entry_Space(num_blocks);
        if (result == 0)
            Quit_With_LBX_Error(name, LBX_ERROR_LOW_MEMORY, entry);
        break;
    case LOAD_TO_SPACE:
        if (Check_Space_Signature(space) == 0)
            Quit_With_LBX_Error(name, LBX_ERROR_SPACE_CORRUPTED, entry);
        if (Far_Peek_Word(space, SPACE_HDR_SIZE) - 1 < num_blocks)
            Quit_With_LBX_Error(name, LBX_ERROR_SPACE_TOO_SMALL, entry, 1);
        result = space + 1;
        Far_Poke_Word(space, SPACE_HDR_USED, num_blocks + 1);
        break;
    case LOAD_APPEND:
        /* LATENT BUG: a picture appended to a corrupted space would be loaded into it instead of the
           game quitting with an error. Check_Space_Signature is passed space == 0, not space, so it
           tests segment 0 (or 1), which has no signature; the game appends pictures only to spaces
           it has set up. */
        if (Check_Space_Signature(space == 0) != 0)
            Quit_With_LBX_Error(name, LBX_ERROR_SPACE_CORRUPTED, entry);
        if (Space_Free_Blocks(space) < num_blocks)
            Quit_With_LBX_Error(name, LBX_ERROR_SPACE_TOO_SMALL, entry, 1);
        result = space + Far_Peek_Word(space, SPACE_HDR_USED);
        Far_Poke_Word(space, SPACE_HDR_USED, num_blocks + Far_Peek_Word(space, SPACE_HDR_USED));
        break;
    }
    page = start / EMM_PAGE_SIZE;
    page_offset = start % EMM_PAGE_SIZE;
    EMM_Read(0, result, start, 16, handle);
    /* Bytes 10 to 13 of the picture's header say where its data is in EMM. */
    Far_Poke_Byte(result, PIC_EMM_HANDLE, handle);
    Far_Poke_Byte(result, PIC_EMM_PAGE, page);
    Far_Poke_Word(result, PIC_EMM_OFFSET, page_offset);
    return result;
}
/*
 * Loads records first..first+count-1 of entry of LBX file name, if it is loaded into EMM, into new
 * space, space seg or the end of space seg (mode 0, 1, 2); returns the segment, or 0 if it is not in
 * EMM, the entry, record size or count does not fit, or there is no room.
 */
int far Load_EMM_LBX_Records(char *name, int entry, unsigned seg, int mode, int first, int count, int record_size)
{
    int result;
    int num_entries;
    int chunk;
    int dst;
    unsigned paras;
    unsigned entry_record_size;
    unsigned num_records;
    long start;
    long size;
    long pos;
    int handle;

    result = 0;
    handle = Find_EMM_Handle(name);
    if (handle != 0) {
        EMM_Read(&num_entries, 0, 0, 0, 2, handle);
        if (entry >= num_entries)
            return 0;
        pos = (long)entry * 4 + 8;
        EMM_Read(&start, 0, pos, 4, handle);
        EMM_Read(&size, 0, pos + 4, 4, handle);
        size -= start;
        if (size > 0) {
            /* The entry starts with its record count and record size. */
            pos = start;
            EMM_Read(&num_records, 0, pos, 2, handle);
            EMM_Read(&entry_record_size, 0, pos + 2, 2, handle);
            if (entry_record_size == 0 || record_size != entry_record_size)
                return 0;
            if (first + count > num_records)
                return 0;
            start += (long)first * entry_record_size + 4;
            size = (long)count * entry_record_size;
            paras = size / 16 + 1;
            switch (mode) {
            case LOAD_ALLOCATE:
                result = Allocate_Entry_Space(paras);
                if (result == 0)
                    return 0;
                break;
            case LOAD_TO_SPACE:
                if (Check_Space_Signature(seg) == 0)
                    return 0;
                if (Far_Peek_Word(seg, SPACE_HDR_SIZE) - 1 < paras)
                    return 0;
                result = seg + 1;
                Far_Poke_Word(seg, SPACE_HDR_USED, paras + 1);
                break;
            case LOAD_APPEND:
                /* LATENT BUG: records appended to a corrupted space would be loaded into it instead of
                   refused. Check_Space_Signature is passed seg == 0, not seg, so it tests segment 0
                   (or 1), which has no signature; nothing calls Unused_Append_Records_To_Space, the
                   only way here. */
                if (Check_Space_Signature(seg == 0) != 0)
                    return 0;
                if (Space_Free_Blocks(seg) < paras)
                    return 0;
                result = seg + Far_Peek_Word(seg, SPACE_HDR_USED);
                Far_Poke_Word(seg, SPACE_HDR_USED, paras + Far_Peek_Word(seg, SPACE_HDR_USED));
                break;
            }
            if (result != 0) {
                /* Read in 32K chunks, 0x800 paragraphs each. */
                dst = result;
                chunk = 0x8000;
                while (size > 0x8000L) {
                    size -= 0x8000L;
                    EMM_Read(0, dst, start, chunk, handle);
                    start += 0x8000L;
                    dst += 0x800;
                }
                if (size > 0) {
                    chunk = size % 0x8000L;
                    EMM_Read(0, dst, start, chunk, handle);
                }
            }
        }
    }
    return result;
}
/* Reads records first..first+count-1 of entry of LBX file name, if it is loaded into EMM, into
   the near buffer buf in one read; returns -1, or 0 if it is not in EMM or the entry, record size
   or count does not fit. */
int far Read_EMM_LBX_Records(char *name, int entry, void *buf, int first, int count, int record_size)
{
    int unused = 0;   /* set and never read, as the code has it */
    int num_entries;
    int chunk;
    int unused_paras;   /* computed and never used, as the code has it */
    unsigned entry_record_size;
    unsigned num_records;
    long start;
    long size;
    long pos;
    int handle;

    handle = Find_EMM_Handle(name);
    if (handle != 0) {
        EMM_Read(&num_entries, 0, 0, 0, 2, handle);
        if (entry >= num_entries)
            return 0;
        pos = ((long)entry << 2) + 8;
        EMM_Read(&start, 0, pos, 4, handle);
        EMM_Read(&size, 0, pos + 4, 4, handle);
        size -= start;
        if (size > 0) {
            /* The entry starts with its record count and record size. */
            pos = start;
            EMM_Read(&num_records, 0, pos, 2, handle);
            EMM_Read(&entry_record_size, 0, pos + 2, 2, handle);
            if (entry_record_size == 0 || record_size != entry_record_size)
                return 0;
            if (first + count > num_records)
                return 0;
            start += (long)first * entry_record_size + 4;
            size = (long)count * entry_record_size;
            unused_paras = size / 16 + 1;
            chunk = size % 0x8000;
            EMM_Read(buf, 0, start, chunk, handle);
        }
    } else {
        return 0;
    }
    return -1;
}

/* Returns the EMM handle that name is loaded under, or 0; sets found_emm_reserved to its reserved flag. */
int far Find_EMM_Handle(char *name)
{
    int i;
    int handle;

    handle = 0;
    for (i = 0; i < num_emm_handles && handle == 0; i++) {
        if (stricmp(emm_handles[i].name, name) == 0) {
            handle = emm_handles[i].handle;
            found_emm_reserved = emm_handles[i].reserved;
        }
    }
    return handle;
}
/* Releases every EMM handle the game holds, and the overlay's, as the game exits. */
void far Release_EMM_Handles(void)
{
    int i;

    for (i = 0; i < num_emm_handles; i++) {
        EMM_Release_Handle(emm_handles[i].handle);
    }
    if (emm_overlay_handle != 0) {
        EMM_Release_Handle(emm_overlay_handle);
    }
}
/* Releases the reserved EMM handles, before another of the game's programs runs; the LBX files
   loaded unreserved stay in EMM for it. */
void far Release_Reserved_EMM(void)
{
    int i;

    for (i = 0; i < num_emm_handles; i++) {
        if (emm_handles[i].reserved == 1) {
            EMM_Release_Handle(emm_handles[i].handle);
        }
    }
}
/* Takes LBX file name out of EMM, if it is loaded there and is on disk, giving a reserved handle's
   pages back to the reserved EMM. */
void far Unused_Unload_LBX_From_EMM(char *name)
{
    char file_name[20];
    char base_name[30];
    int i;
    int handle;

    strcpy(base_name, name);
    Normalize_LBX_Name(base_name);
    handle = Find_EMM_Handle(base_name);
    strcpy(file_name, base_name);
    strcat(file_name, ".LBX");
    if (handle == 0) {
        return;
    }
    if (Find_File(file_name, base_name) == 0) {
        return;
    }
    if (found_emm_reserved == 1) {
        reserved_emm_left += EMM_Get_Handle_Pages(handle);
    }
    EMM_Release_Handle(handle);
    /* LATENT BUG: an unloaded LBX file would stay listed in emm_handles under its freed handle,
       and another entry would be dropped instead. The table is closed up from index handle, the
       EMM handle's number, not from the file's own entry; nothing calls Unused_Unload_LBX_From_EMM. */
    for (i = handle; i < num_emm_handles - 1; i++) {
        strcpy(emm_handles[i].name, emm_handles[i + 1].name);
        emm_handles[i].handle = emm_handles[i + 1].handle;
        emm_handles[i].reserved = emm_handles[i + 1].reserved;
    }
    num_emm_handles--;
}

/* Returns nonzero once Init_EMM has set EMM up. */
int far Unused_Is_EMM_Ready(void)
{
    return emm_ready;
}

/*
 * Allocates a named EMM handle of num_pages 16K pages, reserved (1, counted against the EMM reserve)
 * or not (0), and enters it in emm_handles; one already there is reused. Returns the handle, or 0.
 */
int far Allocate_EMM_Handle(int num_pages, register char *name, int reserved)
{
    int i;
    int found;
    char text[6];
    int handle;

    if (name[0] == 0) {
        return 0;
    }
    found = -1;
    for (i = 0; i < num_emm_handles; i++) {
        if (stricmp(name, emm_handles[i].name) == 0) {
            found = i;
        }
    }
    if (found == -1) {
        strcpy(emm_handles[num_emm_handles].name, name);
        /* A reserved handle's name in EMM has its first letter negated; the table keeps it plain. */
        if (reserved == 1) {
            emm_handles[num_emm_handles].name[0] = -emm_handles[num_emm_handles].name[0];
        }
        handle = EMM_Allocate_Named_Handle(num_pages, emm_handles[num_emm_handles].name);
        if (handle != 0) {
            strcpy(emm_handles[num_emm_handles].name, name);
            emm_handles[num_emm_handles].reserved = reserved;
            emm_handles[num_emm_handles].handle = handle;
            num_emm_handles++;
            if (reserved == 1) {
                reserved_emm_left -= num_pages;
            }
            if (reserved_emm_left < 0) {
                itoa(-reserved_emm_left, text, 10);
                strcpy(near_buffer, "EMM reserved exceeded by ");
                strcat(near_buffer, text);
                strcat(near_buffer, " blocks [");
                strcat(near_buffer, name);
                strcat(near_buffer, ".LBX]");
                Quit_With_Message(near_buffer);
            }
        }
    } else {
        /* Already in EMM: quit if its handle is smaller than now asked for. */
        handle = emm_handles[found].handle;
        if (EMM_Get_Handle_Pages(handle) < num_pages) {
            /* LATENT BUG: the "reloaded into EMM, diff size" message would give the handle's number
               twice, where its size in pages was surely meant. itoa is given emm_handles[found].handle
               and handle, the same value; the game allocates each named handle once per program, and
               its loaders quit on a name already in EMM before they get here. */
            itoa(emm_handles[found].handle, near_number_text, 10);
            itoa(handle, near_number_text2, 10);
            itoa(num_pages, near_number_text3, 10);
            strcpy(near_buffer, name);
            strcat(near_buffer, " reloaded into EMM, diff size =");
            strcat(near_buffer, near_number_text);
            strcat(near_buffer, "  ");
            strcat(near_buffer, near_number_text2);
            strcat(near_buffer, "  ");
            strcat(near_buffer, near_number_text3);
            Quit_With_Message(near_buffer);
        }
    }
    return handle;
}

/* Saves the 16K at seg:0 into VGAFILEH's fifth 16K page, past its first 64K (which save a screen).
   Changed in CP 1.60 (W816OPT): in WIZARDS.EXE its bytes hold part of Allocate_Game_Data's new
   code. */
void far Unused_Save_Segment_To_VGA_File(unsigned seg)
{
    EMM_Write(0, seg, 0x10000L, EMM_PAGE_SIZE, vga_file_handle);
}

/* Restores the 16K at seg:0 from VGAFILEH's fifth 16K page, as Unused_Save_Segment_To_VGA_File saved it.
   Changed in CP 1.60 (W816OPT): in WIZARDS.EXE its bytes hold part of Allocate_Game_Data's new
   code. */
void far Unused_Load_Seg_From_VGA_File(unsigned seg)
{
    EMM_Read(0, seg, 0x10000L, EMM_PAGE_SIZE, vga_file_handle);
}

/* Saves count bytes of the near buffer buf into VGAFILEH's fifth 16K page.
   Changed in CP 1.60 (W816OPT): in WIZARDS.EXE its bytes hold part of Allocate_Game_Data's new
   code. */
void far Unused_Save_Buffer_To_VGA_File(char *buf, unsigned count)
{
    unsigned data_seg;

    /* Assembly: the DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    EMM_Write((unsigned)buf, data_seg, 0x10000L, count, vga_file_handle);
}
/* Restores count bytes of the near buffer buf from VGAFILEH's fifth 16K page, as
   Unused_Save_Buffer_To_VGA_File saved them. Changed in CP 1.60 (W816OPT): in WIZARDS.EXE its bytes hold
   part of Allocate_Game_Data's new code. */
void far Unused_Load_Buffer_From_VGA_File(char *buf, unsigned count)
{
    unsigned data_seg;

    /* Assembly: the DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    EMM_Read(buf, data_seg, 0x10000L, count, vga_file_handle);
}
/* Maps EMMDATAH's four 16K pages into the page frame, where the blocks Allocate_First_EMM_Block allocates live. */
void far Map_EMM_Data(void)
{
    EMM_Map_Four_Pages(emm_data_handle, 0);
}

/*
 * Frees every EMMDATAH block and allocates its first, of num_blocks paragraphs after a block header
 * of its own, quitting if EMMDATAH is too small; returns the block's segment in the page frame.
 */
int far Allocate_First_EMM_Block(int num_blocks)
{
    int block;
    int free_blocks;

    emm_data_used = 0;
    block = emm_page_frame + emm_data_used;
    Map_EMM_Data();
    num_blocks = num_blocks + 1;   /* now with the block's header */
    free_blocks = 0xFFA - emm_data_used;
    if (free_blocks < num_blocks)
        Allocation_Error(MEMORY_ERROR_LOW_EMM, num_blocks - free_blocks);
    Far_Poke_Word(block, SPACE_HDR_SIGNATURE_1, SPACE_SIGNATURE_1);
    Far_Poke_Word(block, SPACE_HDR_SIGNATURE_2, SPACE_SIGNATURE_2);
    Far_Poke_Word(block, SPACE_HDR_SIZE, num_blocks - 1);
    Far_Poke_Word(block, SPACE_HDR_USED, 1);
    Far_Poke_Word(block, SPACE_HDR_MARK, 1);
    emm_data_used += num_blocks + 1;
    return block + 1;
}

/*
 * Allocates EMMDATAH's next free num_blocks paragraphs after a block header of their own, quitting
 * if EMMDATAH is too small; returns the block's segment in the page frame.
 */
int far Allocate_Next_EMM_Block(int num_blocks)
{
    int block;
    int free_blocks;

    Map_EMM_Data();
    block = emm_page_frame + emm_data_used;
    Map_EMM_Data();   /* mapped twice, as the code has it */
    num_blocks = num_blocks + 1;   /* now with the block's header */
    free_blocks = 0xFFA - emm_data_used;
    if (free_blocks < num_blocks)
        Allocation_Error(MEMORY_ERROR_LOW_EMM, num_blocks - free_blocks);
    Far_Poke_Word(block, SPACE_HDR_SIGNATURE_1, SPACE_SIGNATURE_1);
    Far_Poke_Word(block, SPACE_HDR_SIGNATURE_2, SPACE_SIGNATURE_2);
    Far_Poke_Word(block, SPACE_HDR_SIZE, num_blocks - 1);
    Far_Poke_Word(block, SPACE_HDR_USED, 1);
    Far_Poke_Word(block, SPACE_HDR_MARK, 1);
    emm_data_used += num_blocks + 1;
    return block + 1;
}

/* Marks how far the EMMDATAH blocks reach, for Unused_Release_EMM_Data to free back to. */
void far Unused_Mark_EMM_Data(void)
{
    saved_emm_data_used = emm_data_used;
}

/* Frees the EMMDATAH blocks allocated since Unused_Mark_EMM_Data marked them. */
void far Unused_Release_EMM_Data(void)
{
    emm_data_used = saved_emm_data_used;
}

/*
 * Reloads LBX file name whole into the EMM handle it was loaded under before, quitting if the file is
 * missing or bigger than the handle's pages ("EMM 2long").
 */
void far Unused_Reload_LBX_To_EMM(char *name, int handle)
{
    int num_pages;
    int page_frame;
    int chunk;
    int page;
    long size;
    long offset;   /* counted up and never read, as the code has it */
    unsigned handle_pages;
    char file_name[14];
    register int i;
    register int file_handle;

    strcpy(file_name, name);
    for (i = 0; i < 13; i++) {
        if (file_name[i] == '.')
            file_name[i] = 0;
    }
    strcat(file_name, ".LBX");
    size = Get_File_Size(file_name);
    if (size == 0)
        Quit_With_LBX_Error(name, LBX_ERROR_LOW_RESERVED_EMM, 0);
    num_pages = size / EMM_PAGE_SIZE;
    if (size % EMM_PAGE_SIZE)
        num_pages++;
    /* Pseudo-registers: EMS function 0x4C called in the routine itself (ASSEMBLY.md). */
    _AH = 0x4C;
    _DX = handle;
    geninterrupt(0x67);
    handle_pages = _BX;
    if (num_pages > handle_pages)
        Quit_With_Message("EMM 2long");
    page_frame = EMM_Get_Page_Frame();
    page = 0;
    if (page_frame != 0) {
        /* LATENT BUG: an LBX file named without ".LBX" would not be reloaded, and no error would say
           so. LBX_Open is given name as passed, not file_name; nothing calls Unused_Reload_LBX_To_EMM. */
        file_handle = LBX_Open(name);
        if (file_handle != 0) {
            offset = 0;
            chunk = EMM_PAGE_SIZE;
            while (size >= EMM_PAGE_SIZE) {
                size -= EMM_PAGE_SIZE;
                EMM_Map_Four_Pages(handle, page);
                LBX_Read_Segment(page_frame, chunk, file_handle);
                page++;
                offset += EMM_PAGE_SIZE;
            }
            if (size > 0) {
                chunk = size;
                EMM_Map_Four_Pages(handle, page);
                LBX_Read_Segment(page_frame, chunk, file_handle);
            }
            LBX_Close(file_handle);
        }
    }
}

/* Sets the expanded memory, in K, that Required_EMM_Message's message asks for. */
void far Set_Required_EMM(int kb)
{
    emm_required_kb = kb;
}
/* Writes the "not enough expanded memory" message, with emm_required_kb, into buf. */
void far Required_EMM_Message(char *buf)
{
    char text[20];

    itoa(emm_required_kb, text, 10);
    strcpy(buf, "You must have at least ");
    strcat(buf, text);
    strcat(buf, "K of expanded memory.");
}


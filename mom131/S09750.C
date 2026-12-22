#include <dos.h>
#include "MOM.H"
int saved_emm_data_used;   /* emm_data_used as Mark_EMM_Data saved it */
int emm_overlay_handle;
int emm_data_used;   /* paragraphs allocated from the page frame's start, under EMMDATAH */
int emm_data_handle;
char g_E5F2[2];
int vga_file_handle;
int found_emm_reserved;   /* the reserved flag of the handle Find_EMM_Handle last found */
int yo_moma_handle;
int emm_ready;   /* 1 once Init_EMM has set EMM up */
struct Emm_Handle emm_handles[40];
int emm_page_frame = 0;   /* segment */
char emm_device_name[] = "EMMXXXX0";
char emm_page_map[16] = {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0};   /* four (logical, physical) page word pairs */
int reserved_emm_left = 40;   /* in 16K blocks */
int num_emm_handles = 0;

char yo_moma_name[] = "YO MOMA";
char new_yo_moma_name[] = "YO MOMA";
char g_763C[2] = { 0x00, 0x00 };
/*
 * Sets up EMM at startup: finds or allocates the "YO MOMA" handle, takes the LBX files an earlier
 * program left in EMM into emm_handles, quits if there is too little EMM, and reserves VGAFILEH and EMMDATAH.
 */
void far Init_EMM(void)
{
    int num_handles;
    char buf[100];   /* a handle's name, or the quit message */
    register int handle;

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
        for (handle = yo_moma_handle + 1; handle < 50 && num_emm_handles < 40; handle++) {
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
/* Loads LBX file name into EMM under a handle that is not reserved (kind 0), via FUN_0992F. */
void far Load_LBX_To_EMM(char *name)
{
    FUN_0992F(name, 0);
}

/* Loads LBX file a into EMM as kind 1 via FUN_0992F, discarding the handle. */
void far FUN_0991C(char *name)
{
    FUN_0992F(name, 1);
}
/*
 * Loads LBX file a (kind b) into EMM: pads the name to 9 bytes, reports a duplicate, reserves its
 * 16K pages via Allocate_EMM_Handle and reads the file in page by page; returns the handle.
 */
int far FUN_0992F(char *name, int kind)
{
    int fh;
    int handle;
    int found;
    int pages;
    int dst;
    int chunk;
    int page;
    long size;
    long offset;
    char lbx_name[20];
    char base[20];
    register int i;
    register int j;

    Normalize_LBX_Name(name);
    strcpy(base, name);
    for (i = 0; base[i] != 0; i++)
        ;
    for (j = i; j < 9; j++)
        base[j] = 0;
    found = 0;
    for (i = 0; i < num_emm_handles; i++) {
        if (stricmp(emm_handles[i].name, base) == 0)
            found = 1;
    }
    if (found != 0)
        Quit_With_LBX_Error((int)base, 11, 0);
    if (emm_ready != 0 && num_emm_handles < 40) {
        strcpy(lbx_name, base);
        strcat(lbx_name, ".LBX");
        size = Get_File_Size(lbx_name);
        if (size != 0) {
            pages = size / 0x4000L;
            if (size % 0x4000L)
                pages++;
            if (kind == 0 && EMM_Get_Free_Pages() < reserved_emm_left + pages)
                return 0;
            handle = Allocate_EMM_Handle(pages, base, kind);
            if (handle != 0) {
                dst = EMM_Get_Page_Frame();
                page = 0;
                if (dst != 0) {
                    fh = LBX_Open(lbx_name);
                    if (fh != 0) {
                        offset = 0;
                        chunk = 0x4000;
                        while (size >= 0x4000L) {
                            size -= 0x4000L;
                            EMM_Map_Four_Pages(handle, page);
                            LBX_Read_Segment(dst, chunk, fh);
                            page++;
                            offset += 0x4000L;
                        }
                        if (size > 0) {
                            chunk = size;
                            EMM_Map_Four_Pages(handle, page);
                            LBX_Read_Segment(dst, chunk, fh);
                        }
                        LBX_Close(fh);
                    }
                }
            } else if (kind == 1) {
                Quit_With_LBX_Error((int)name, 15, 0);
            }
        }
    }
    return handle;
}
/* Loads entry b of LBX file a into EMM under name c, via FUN_09B76 with mode 0. */
void far FUN_09B43(char *name, int entry, char *base_name)
{
    FUN_09B76(name, entry, 0, base_name);
}
/* Loads entry b of LBX file a into EMM under name c, via FUN_09B76 with mode 1. */
void far FUN_09B5C(char *name, int entry, char *base_name)
{
    FUN_09B76(name, entry, 1, base_name);
}
/*
 * Loads entry b of LBX file a into EMM under name d: opens it via Open_LBX_Entry, seeks to its offset,
 * reserves its 16K pages via Allocate_EMM_Handle and reads it in page by page (the tail as size % 16 bytes,
 * as the code has it), reporting errors through Quit_With_LBX_Error.
 */
void far FUN_09B76(char *name, int entry, int mode, char *base_name)
{
    int fh;
    int handle;
    int found;
    int page;
    int pages;
    int dst;
    int chunk;
    long left;
    long size;
    long offset;
    char lbx_name[20];
    char base[20];
    register int i;
    register int j;

    Normalize_LBX_Name(name);
    strcpy(lbx_name, name);
    strcpy(base, base_name);
    for (i = 0; base[i] != 0; i++)
        ;
    for (j = i; j < 9; j++)
        base[j] = 0;
    found = 0;
    for (i = 0; i < num_emm_handles; i++) {
        if (stricmp(emm_handles[i].name, base) == 0)
            found = 1;
    }
    if (found != 0)
        Quit_With_LBX_Error((int)lbx_name, 11, 0);
    if (emm_ready != 0 && num_emm_handles < 40) {
        fh = Open_LBX_Entry(lbx_name, entry, &offset, &size, mode);
        if (LBX_Seek(offset, fh) == 0)
            Quit_With_LBX_Error((int)lbx_name, 2, entry);
        pages = size / 0x4000L;
        if (size % 0x4000L)
            pages++;
        handle = Allocate_EMM_Handle(pages, base, 0);
        if (handle == 0)
            Quit_With_LBX_Error((int)lbx_name, 12, 0);
        dst = EMM_Get_Page_Frame();
        page = 0;
        left = size;
        chunk = 0x4000;
        while (left >= 0x4000L) {
            left -= 0x4000L;
            EMM_Map_Four_Pages(handle, page);
            LBX_Read_Segment(dst, chunk, fh);
            page++;
        }
        if (left > 0) {
            chunk = left % 0x10L;
            EMM_Map_Four_Pages(handle, page);
            LBX_Read_Segment(dst, chunk, fh);
        }
    }
}
/* Loads part of entry b of LBX file a under name c, via FUN_09DA4 with mode 0. */
void far FUN_09D59(char *name, int entry, char *base_name, long skip, long max_size)
{
    FUN_09DA4(name, entry, 0, base_name, skip, max_size);
}
/* Loads part of entry b of LBX file a under name c, via FUN_09DA4 with mode 1. */
void far FUN_09D7E(char *name, int entry, char *base_name, long skip, long max_size)
{
    FUN_09DA4(name, entry, 1, base_name, skip, max_size);
}
/* Like FUN_09B76, but skips the entry's first e bytes and loads at most f bytes of it. */
void far FUN_09DA4(char *name, int entry, int mode, char *base_name, long skip, long max_size)
{
    int fh;
    int handle;
    int found;
    int page;
    int pages;
    int dst;
    int chunk;
    long left;
    long size;
    long offset;
    char lbx_name[20];
    char base[20];
    register int i;
    register int j;

    Normalize_LBX_Name(name);
    strcpy(lbx_name, name);
    strcpy(base, base_name);
    for (i = 0; base[i] != 0; i++)
        ;
    for (j = i; j < 9; j++)
        base[j] = 0;
    found = 0;
    for (i = 0; i < num_emm_handles; i++) {
        if (stricmp(emm_handles[i].name, base) == 0)
            found = 1;
    }
    if (found != 0)
        Quit_With_LBX_Error((int)lbx_name, 11, 0);
    if (emm_ready != 0 && num_emm_handles < 40) {
        fh = Open_LBX_Entry(lbx_name, entry, &offset, &size, mode);
        offset += skip;
        size -= skip;
        if (size <= 0)
            Quit_With_LBX_Error((int)lbx_name, 2, entry);
        if (max_size < size)
            size = max_size;
        if (LBX_Seek(offset, fh) == 0)
            Quit_With_LBX_Error((int)lbx_name, 2, entry);
        pages = size / 0x4000L;
        if (size % 0x4000L)
            pages++;
        handle = ((int (far *)(int, char *))Allocate_EMM_Handle)(pages, base);
        if (handle == 0)
            Quit_With_LBX_Error((int)lbx_name, 12, 0);
        dst = EMM_Get_Page_Frame();
        page = 0;
        left = size;
        chunk = 0x4000;
        while (left >= 0x4000L) {
            left -= 0x4000L;
            EMM_Map_Four_Pages(handle, page);
            LBX_Read_Segment(dst, chunk, fh);
            page++;
        }
        if (left > 0) {
            chunk = left;
            EMM_Map_Four_Pages(handle, page);
            LBX_Read_Segment(dst, chunk, fh);
        }
    }
}
/*
 * Opens a file, reads the offset table entry of record b, allocates memory for the record by mode
 * d and reads it in 32K chunks; returns the segment, or 0.
 */
int far FUN_09FCB(int a, int b, int c, int d, int e)
{
    int h;
    int n;
    int flag;
    int chunk;
    int dst;
    unsigned paras;
    long start;
    long len;
    long pos;
    register int s = c;
    register int result = 0;

    h = Find_EMM_Handle(a);
    if (h == 0)
        goto done;
    if (found_emm_reserved == 1) {
        EMM_Read(&flag, 0, 6L, 2, h);
        if (flag != 0)
            Quit_With_LBX_Error(a, 13, b);
        else
            result = FUN_0A269(h, a, b, s, d, e);
        goto done;
    }
    EMM_Read(&n, 0, 0, 0, 2, h);
    if (b >= n)
        return 0;
    if (e == 0)
        pos = ((long)b << 2) + 8;
    else
        pos = ((long)b << 2) + 0x208;
    EMM_Read(&start, 0, pos, 4, h);
    EMM_Read(&len, 0, pos + 4, 4, h);
    len -= start;
    if (len > 0) {
        paras = len / 16;
        if (paras & 0xF)
            paras++;
        switch (d) {
        case 0:
            result = Allocate_Entry_Space(paras);
            if (result == 0)
                return 0;
            break;
        case 1:
            if (Check_Space_Signature(s) == 0)
                return 0;
            if (Far_Peek_Word(s, 8) - 1 < paras)
                return 0;
            result = s + 1;
            Far_Poke_Word(s, 10, paras + 1);
            break;
        case 2:
            if (Check_Space_Signature(s == 0 ? 1 : 0) != 0)
                return 0;
            if (Space_Free_Blocks(s) < paras)
                return 0;
            result = s + Far_Peek_Word(s, 10);
            Far_Poke_Word(s, 10, paras + Far_Peek_Word(s, 10));
            break;
        }
        if (result != 0) {
            dst = result;
            chunk = 0x8000;
            while (len > 0x8000L) {
                len -= 0x8000L;
                EMM_Read(0, dst, start, chunk, h);
                start += 0x8000L;
                dst += 0x800;
            }
            if (len > 0) {
                chunk = len % 0x8000L;
                EMM_Read(0, dst, start, chunk, h);
            }
        }
    }
done:
    return result;
}
/*
 * Reads record b's offset from open file h, allocates one paragraph by mode d (calling Quit_With_LBX_Error
 * on error), reads a 16-byte header there and stores h and the offset's 16K page and remainder in
 * it; returns the segment.
 */
int far FUN_0A269(int h, int a, int b, int c, int d, int e)
{
    int n;
    unsigned paras;
    int rem;
    int quot;
    long start;
    long pos;
    register int s = c;
    register int result = 0;

    EMM_Read(&n, 0, 0, 0, 2, h);
    if (b >= n)
        Quit_With_LBX_Error(a, 8, b);
    pos = ((long)b << 2) + 8;
    EMM_Read(&start, 0, pos, 4, h);
    paras = 1;
    switch (d) {
    case 0:
        result = Allocate_Entry_Space(paras);
        if (result == 0)
            Quit_With_LBX_Error(a, 3, b);
        break;
    case 1:
        if (Check_Space_Signature(s) == 0)
            Quit_With_LBX_Error(a, 4, b);
        if (Far_Peek_Word(s, 8) - 1 < paras)
            Quit_With_LBX_Error(a, 5, b, 1);
        result = s + 1;
        Far_Poke_Word(s, 10, paras + 1);
        break;
    case 2:
        if (Check_Space_Signature(s == 0 ? 1 : 0) != 0)
            Quit_With_LBX_Error(a, 4, b);
        if (Space_Free_Blocks(s) < paras)
            Quit_With_LBX_Error(a, 5, b, 1);
        result = s + Far_Peek_Word(s, 10);
        Far_Poke_Word(s, 10, paras + Far_Peek_Word(s, 10));
        break;
    }
    quot = start / 0x4000L;
    rem = start % 0x4000L;
    EMM_Read(0, result, start, 16, h);
    Far_Poke_Byte(result, 10, h);
    Far_Poke_Byte(result, 11, quot);
    Far_Poke_Word(result, 12, rem);
    return result;
}
/*
 * Loads records first..first+count-1 of entry of LBX file name, if it is loaded into EMM, into new
 * space, block seg or the end of block seg (mode 0, 1, 2); returns the segment, or 0. name is the
 * string's near address as an int, as the callers pass it.
 */
int far Load_EMM_LBX_Records(int name, int entry, unsigned seg, int mode, int first, int count, int record_size)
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
            case 0:
                result = Allocate_Entry_Space(paras);
                if (result == 0)
                    return 0;
                break;
            case 1:
                if (Check_Space_Signature(seg) == 0)
                    return 0;
                if (Far_Peek_Word(seg, 8) - 1 < paras)
                    return 0;
                result = seg + 1;
                Far_Poke_Word(seg, 10, paras + 1);
                break;
            case 2:
                if (Check_Space_Signature(seg == 0) != 0)   /* seg == 0, not seg, as the code has it */
                    return 0;
                if (Space_Free_Blocks(seg) < paras)
                    return 0;
                result = seg + Far_Peek_Word(seg, 10);
                Far_Poke_Word(seg, 10, paras + Far_Peek_Word(seg, 10));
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
   or count does not fit. name and buf are near addresses as ints, as the callers pass them. */
int far Read_EMM_LBX_Records(int name, int entry, int buf, int first, int count, int record_size)
{
    int unused = 0;   /* set and never read, as the code has it */
    int num_entries;
    int chunk;
    int paras;   /* computed and never used, as the code has it */
    unsigned entry_record_size;
    unsigned num_records;
    long start;
    long size;
    long pos;
    register int handle;

    handle = Find_EMM_Handle(name);
    /* The test for a found handle comes first and the not-found return last, for the bytes. */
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
            paras = size / 16 + 1;
            chunk = size % 0x8000;
            EMM_Read(buf, 0, start, chunk, handle);
        }
    } else {
        return 0;
    }
    return -1;
}

/* Returns the EMM handle that name is loaded under, or 0; sets found_emm_reserved to its reserved flag.
   name is the string's near address as an int, as the callers pass it. */
int far Find_EMM_Handle(int name)
{
    int i;
    int handle;

    handle = 0;
    for (i = 0; i < num_emm_handles && handle == 0; i++) {
        if (stricmp(emm_handles[i].name, (char *)name) == 0) {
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
   pages back to the reserved EMM. The table is closed up from index handle, as the code has it. */
void far Unload_LBX_From_EMM(char *name)
{
    char file_name[20];
    char base_name[30];
    int i;
    int handle;

    strcpy(base_name, name);
    Normalize_LBX_Name(base_name);
    handle = Find_EMM_Handle((int)base_name);
    strcpy(file_name, base_name);
    strcat(file_name, ".LBX");
    /* Two separate returns, for the bytes. */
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
    for (i = handle; i < num_emm_handles - 1; i++) {
        strcpy(emm_handles[i].name, emm_handles[i + 1].name);
        emm_handles[i].handle = emm_handles[i + 1].handle;
        emm_handles[i].reserved = emm_handles[i + 1].reserved;
    }
    num_emm_handles--;
}

/* Returns nonzero once Init_EMM has set EMM up. */
int far Is_EMM_Ready(void)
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
            itoa(emm_handles[found].handle, near_number_text, 10);   /* the handle twice, as the code has it */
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

/* Saves the 16K at seg:0 into VGAFILEH's fifth 16K page, past its first 64K (which save a screen). */
void far Save_Segment_To_VGA_File(unsigned seg)
{
    EMM_Write(0, seg, 0x10000L, 0x4000, vga_file_handle);
}

/* Restores the 16K at seg:0 from VGAFILEH's fifth 16K page, as Save_Segment_To_VGA_File saved it. */
void far Load_Segment_From_VGA_File(unsigned seg)
{
    EMM_Read(0, seg, 0x10000L, 0x4000, vga_file_handle);
}

/* Saves count bytes of the near buffer buf into VGAFILEH's fifth 16K page. */
void far Save_Buffer_To_VGA_File(char *buf, unsigned count)
{
    unsigned data_seg;

    /* Assembly: the DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    EMM_Write((unsigned)buf, data_seg, 0x10000L, count, vga_file_handle);
}
/* Restores count bytes of the near buffer buf from VGAFILEH's fifth 16K page, as Save_Buffer_To_VGA_File saved them. */
void far Load_Buffer_From_VGA_File(char *buf, unsigned count)
{
    unsigned data_seg;

    /* Assembly: the DS copy (ASSEMBLY.md). */
    asm mov ax, ds
    asm mov data_seg, ax
    EMM_Read(buf, data_seg, 0x10000L, count, vga_file_handle);
}
/* Maps EMMDATAH's four 16K pages into the page frame, where the blocks FUN_0AD74 allocates live. */
void far Map_EMM_Data(void)
{
    EMM_Map_Four_Pages(emm_data_handle, 0);
}

/*
 * Resets emm_data_used, maps EMM page 0, reports via Allocation_Error(4, ...) when n+1 paragraphs exceed
 * the 0xFFA left, writes a header (0x12FA, 0x4ECF, n, 1, 1) at segment emm_page_frame and advances
 * emm_data_used by n+2; returns the segment after the header.
 */
int far FUN_0AD74(int n)
{
    int seg;
    int room;

    emm_data_used = 0;
    seg = emm_page_frame + emm_data_used;
    Map_EMM_Data();
    n = n + 1;
    room = 0xFFA - emm_data_used;
    if (room < n)
        Allocation_Error(4, n - room);
    Far_Poke_Word(seg, 4, 0x12FA);
    Far_Poke_Word(seg, 6, 0x4ECF);
    Far_Poke_Word(seg, 8, n - 1);
    Far_Poke_Word(seg, 10, 1);
    Far_Poke_Word(seg, 14, 1);
    emm_data_used += n + 1;
    return seg + 1;
}

/*
 * Like FUN_0AD74 but without resetting emm_data_used: appends a block of n+1 paragraphs with the
 * same header at segment emm_page_frame + emm_data_used and returns the segment after the header.
 */
int far FUN_0AE1E(int n)
{
    int seg;
    int room;

    Map_EMM_Data();
    seg = emm_page_frame + emm_data_used;
    Map_EMM_Data();
    n = n + 1;
    room = 0xFFA - emm_data_used;
    if (room < n)
        Allocation_Error(4, n - room);
    Far_Poke_Word(seg, 4, 0x12FA);
    Far_Poke_Word(seg, 6, 0x4ECF);
    Far_Poke_Word(seg, 8, n - 1);
    Far_Poke_Word(seg, 10, 1);
    Far_Poke_Word(seg, 14, 1);
    emm_data_used += n + 1;
    return seg + 1;
}

/* Marks how far the EMMDATAH blocks reach, for Release_EMM_Data to free back to. */
void far Mark_EMM_Data(void)
{
    saved_emm_data_used = emm_data_used;
}

/* Frees the EMMDATAH blocks allocated since Mark_EMM_Data marked them. */
void far Release_EMM_Data(void)
{
    emm_data_used = saved_emm_data_used;
}

/*
 * Reloads LBX file a into existing EMM handle b page by page, after checking the handle's page
 * count with EMS function 4Ch ("EMM 2long" if the file is bigger).
 */
void far FUN_0AEDC(char *name, int handle)
{
    int pages;
    int dst;
    int chunk;
    int page;
    long size;
    long offset;
    unsigned emm_pages;
    char lbx_name[14];
    register int i;
    register int fh;

    strcpy(lbx_name, name);
    for (i = 0; i < 13; i++) {
        if (lbx_name[i] == '.')
            lbx_name[i] = 0;
    }
    strcat(lbx_name, ".LBX");
    size = Get_File_Size(lbx_name);
    if (size == 0)
        Quit_With_LBX_Error((int)name, 15, 0);
    pages = size / 0x4000L;
    if (size % 0x4000L)
        pages++;
    /* Pseudo-registers: EMS function 4Ch called in the routine itself (ASSEMBLY.md). */
    _AH = 0x4C;
    _DX = handle;
    geninterrupt(0x67);
    emm_pages = _BX;
    if (pages > emm_pages)
        Quit_With_Message("EMM 2long");
    dst = EMM_Get_Page_Frame();
    page = 0;
    if (dst != 0) {
        fh = LBX_Open(name);
        if (fh != 0) {
            offset = 0;
            chunk = 0x4000;
            while (size >= 0x4000L) {
                size -= 0x4000L;
                EMM_Map_Four_Pages(handle, page);
                LBX_Read_Segment(dst, chunk, fh);
                page++;
                offset += 0x4000L;
            }
            if (size > 0) {
                chunk = size;
                EMM_Map_Four_Pages(handle, page);
                LBX_Read_Segment(dst, chunk, fh);
            }
            LBX_Close(fh);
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


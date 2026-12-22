/*
 * FUN_0824A: calls FUN_08361 with the given name and entry and three zero arguments.
 * FUN_08266: loads the given LBX entry into the given segment via FUN_08361 (arguments 1, 0)
 *   and returns its result.
 * FUN_08283: like FUN_08266 but with arguments 2, 0 to FUN_08361; returns its result.
 * FUN_082A0: loads records of an LBX entry into new memory via FUN_08777 (mode 0) and returns
 *   its result.
 * FUN_082C2: loads records of an LBX entry into the given block via FUN_08777 (mode 1) and
 *   returns its result.
 * FUN_082E5: appends records of an LBX entry to the end of the given block via FUN_08777
 *   (mode 2) and returns its result.
 * FUN_08308: calls FUN_08361 with the given name and entry and arguments 0, 0, 1.
 * FUN_08325: like FUN_08266 but with arguments 1, 1 to FUN_08361; returns its result.
 * FUN_08343: like FUN_08266 but with arguments 2, 1 to FUN_08361; returns its result.
 * FUN_08361: loads an LBX entry into new memory, a given block, or the end of a block.
 * FUN_08777: loads records first..first+count-1 of an LBX entry (opening NAME.LBX and reading
 *   its header if needed) into new memory, a given block or the end of a given block (mode 0, 1,
 *   2), checking record size and count; returns the segment, or FUN_0A46A's result if nonzero.
 * FUN_08C3F: like FUN_08777, but reads records first..first+count-1 of an LBX entry into the
 *   given near buffer (count * record size, modulo 60000 bytes), unless Read_EMM_LBX_Records handles it.
 * FUN_08F6E: opens NAME.LBX (reading its header at offset 0, or 0x200 when flag is set and
 *   g_7392 is not 2) if needed, stores an entry's file offset and size in *start and *size, and
 *   returns the file handle lbx_file_handle.
 * Set_LBX_Fallback_Path: sets lbx_fallback_path, the directory tried for NAME.LBX when it does not open as is.
 * FUN_0919A: builds an LBX error message ("NAME.LBX [entry N] " plus the text for error code
 *   1..16, some with free memory or missing pages) and exits with it via FUN_07689.
 * Normalize_LBX_Name: upper-cases an LBX file name in place and ends it before its extension.
 * Set_Required_Free_Memory: sets required_free_memory, the free memory in K that FUN_0919A's "Insufficient
 *   memory" message asks for.
 */
#include "MOM.H"
int required_free_memory;
int lbx_num_entries;
int lbx_second_header;
int lbx_header_seg;
char lbx_open_name[16];
int lbx_header_allocated = 0;
int lbx_file_handle = -1;
int g_7392 = 0;
char lbx_fallback_path[50] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};  /* directory prefixed to NAME.LBX when it does not open as is; "" for none */

char lbx_extension[] = ".LBX";
void far FUN_0824A(char *name, int entry)
{
    FUN_08361(name, entry, 0, 0, 0);
}
int far FUN_08266(char *name, int entry, int seg)
{
    FUN_08361(name, entry, seg, 1, 0);  /* result stays in AX: no return, no jmp to the epilogue */
}
int far FUN_08283(char *name, int entry, int seg)
{
    FUN_08361(name, entry, seg, 2, 0);  /* result stays in AX: no return, no jmp to the epilogue */
}
int far FUN_082A0(char *name, int entry, unsigned first, unsigned count, int recsize)
{
    FUN_08777(name, entry, 0, 0, first, count, recsize);  /* result stays in AX: no return */
}
int far FUN_082C2(char *name, int entry, int seg, unsigned first, unsigned count, int recsize)
{
    FUN_08777(name, entry, seg, 1, first, count, recsize);  /* result stays in AX: no return */
}
int far FUN_082E5(char *name, int entry, int seg, unsigned first, unsigned count, int recsize)
{
    FUN_08777(name, entry, seg, 2, first, count, recsize);  /* result stays in AX: no return */
}
void far FUN_08308(char *name, int entry)
{
    FUN_08361(name, entry, 0, 0, 1);
}
int far FUN_08325(char *name, int entry, int seg)
{
    FUN_08361(name, entry, seg, 1, 1);  /* result stays in AX: no return, no jmp to the epilogue */
}
int far FUN_08343(char *name, int entry, int seg)
{
    FUN_08361(name, entry, seg, 2, 1);  /* result stays in AX: no return, no jmp to the epilogue */
}
int far FUN_08361(char *name, int entry, int seg, int mode, int flag)
{
    int result;
    int offs;
    int hdr;
    unsigned paras;
    int dst;
    unsigned chunk;
    long pos;
    long start;
    long end;
    long size;
    char file[20];
    char path[60];

    if (entry < 0) {
        FUN_0919A(name, 1, entry);
    }
    if (lbx_header_allocated == 0) {
        lbx_header_allocated = 1;
        lbx_header_seg = FUN_07C2E(32);
    }
    Normalize_LBX_Name(name);
    if (flag == 0 || g_7392 == 2) {
        hdr = 0;
    } else {
        hdr = 1;
    }
    result = FUN_09FCB((int)name, entry, seg, mode, hdr);
    if (result == 0) {
        if (lbx_file_handle == -1 || stricmp(name, lbx_open_name) != 0 || lbx_second_header != hdr) {
            lbx_second_header = hdr;
            if (lbx_file_handle != -1) {
                LBX_Close(lbx_file_handle);
            }
            strcpy(lbx_open_name, name);
            strcpy(file, name);
            strcat(file, lbx_extension);
            lbx_file_handle = LBX_Open(file);
            if (lbx_file_handle == 0) {
                if (lbx_fallback_path[0] == 0) {
                    FUN_0919A(name, 1, entry);
                }
                strcpy(path, lbx_fallback_path);
                strcat(path, file);
                lbx_file_handle = LBX_Open(path);
                if (lbx_file_handle == 0) {
                    FUN_0919A(name, 1, entry);
                }
            }
            if (lbx_second_header) {
                pos = 0x200;
            } else {
                pos = 0;
            }
            if (!LBX_Seek(pos, lbx_file_handle)) {
                FUN_0919A(name, 2, entry);
            } else {
                LBX_Read_Segment(lbx_header_seg, 0x200, lbx_file_handle);
            }
            if (Far_Peek_Word(lbx_header_seg, 2) != (int)0xFEAD) {
                FUN_0919A(name, 7, entry);
            }
            lbx_num_entries = Far_Peek_Word(lbx_header_seg, 0);
        }
        if (entry >= lbx_num_entries) {
            FUN_0919A(name, 8, entry);
        }
        offs = entry * 4 + 8;
        start = Far_Peek_Dword(lbx_header_seg, offs);
        end = Far_Peek_Dword(lbx_header_seg, offs + 4);
        size = end - start;
        if (!LBX_Seek(start, lbx_file_handle)) {
            FUN_0919A(lbx_open_name, 2, entry);
        }
        paras = size / 16 + 1;
        switch (mode) {
        case 0:
            result = FUN_07C78(paras);
            if (result == 0) {
                FUN_0919A(name, 3, entry);
            }
            break;
        case 1:
            if (!Check_Space_Signature(seg)) {
                FUN_0919A(name, 2, entry);
            }
            if (Far_Peek_Word(seg, 8) - 1 < paras) {
                FUN_0919A(name, 4, entry, paras - Far_Peek_Word(seg, 8) + 1);
            }
            result = seg + 1;
            Far_Poke_Word(seg, 10, paras + 1);
            break;
        case 2:
            if (!Check_Space_Signature(seg)) {
                FUN_0919A(name, 2, entry);
            }
            if (Space_Free_Blocks(seg) < paras) {
                FUN_0919A(name, 5, entry, paras - Space_Free_Blocks(seg));
            }
            result = seg + Far_Peek_Word(seg, 10);
            Far_Poke_Word(seg, 10, paras + Far_Peek_Word(seg, 10));
            break;
        }
        dst = result;
        chunk = 0x8000;
        while (size >= 0x8000L) {
            size -= 0x8000L;
            if (LBX_Read_Segment(dst, chunk, lbx_file_handle) == 0) {
                FUN_0919A(name, 2, entry);
            }
            dst += 0x800;
        }
        if (size > 0) {
            chunk = size;
            if (LBX_Read_Segment(dst, chunk, lbx_file_handle) == 0) {
                FUN_0919A(name, 2, entry);
            }
        }
    }
    Update_Worst_Free();
    return result;
}

int far FUN_08777(char *name, int entry, int seg, int mode, unsigned first, unsigned count,
                  int recsize)
{
    int result;
    int off;
    int index;
    unsigned nrec;
    unsigned paras;
    int dseg;
    unsigned chunk;
    unsigned recsz;
    long pos;
    long start;
    long end;
    long size;
    char base[20];
    char path[80];

    if (entry < 0) {
        FUN_0919A(name, 1, entry);
    }
    if (lbx_header_allocated == 0) {
        lbx_header_allocated = 1;
        lbx_header_seg = FUN_07C2E(32);
    }
    Normalize_LBX_Name(name);
    result = FUN_0A46A((int)name, entry, seg, mode, first, count, recsize);
    index = 0;
    if (result == 0) {
        if (lbx_file_handle == -1 || stricmp(name, lbx_open_name) != 0 || lbx_second_header != index) {
            lbx_second_header = index;
            if (lbx_file_handle != -1) {
                LBX_Close(lbx_file_handle);
            }
            strcpy(lbx_open_name, name);
            strcpy(base, name);
            strcat(base, lbx_extension);
            lbx_file_handle = LBX_Open(base);
            if (lbx_file_handle == 0) {
                if (lbx_fallback_path[0] == 0) {
                    FUN_0919A(name, 1, entry);
                }
                strcpy(path, lbx_fallback_path);
                strcat(path, base);
                lbx_file_handle = LBX_Open(path);
                if (lbx_file_handle == 0) {
                    FUN_0919A(name, 1, entry);
                }
            }
            if (lbx_file_handle == 0) {
                FUN_0919A(name, 1, entry);
            }
            pos = 0;
            if (LBX_Seek(pos, lbx_file_handle) == 0) {
                FUN_0919A(name, 2, entry);
            } else {
                LBX_Read_Segment(lbx_header_seg, 0x200, lbx_file_handle);
            }
            if (Far_Peek_Word(lbx_header_seg, 2) != (int)0xFEAD) {
                FUN_0919A(name, 7, entry);
            }
            lbx_num_entries = Far_Peek_Word(lbx_header_seg, 0);
        }
        if (entry >= lbx_num_entries) {
            FUN_0919A(name, 8, entry);
        }
        off = entry * 4 + 8;
        start = Far_Peek_Dword(lbx_header_seg, off);
        end = Far_Peek_Dword(lbx_header_seg, off + 4);
        size = end - start;
        if (LBX_Seek(start, lbx_file_handle) == 0) {
            FUN_0919A(lbx_open_name, 2, entry);
        }
        LBX_Read_Buffer(&nrec, 2, lbx_file_handle);
        LBX_Read_Buffer(&recsz, 2, lbx_file_handle);
        if (recsz == 0 || recsize != recsz) {
            FUN_0919A(lbx_open_name, 9, entry);
        }
        if (first + count > nrec) {
            FUN_0919A(lbx_open_name, 10, entry);
        }
        start += (long)first * recsz + 4;
        if (LBX_Seek(start, lbx_file_handle) == 0) {
            FUN_0919A(lbx_open_name, 2, entry);
        }
        size = (long)count * recsz;
        paras = size / 16 + 1;
        switch (mode) {
        case 0:
            result = FUN_07C78(paras);
            if (result == 0) {
                FUN_0919A(name, 3, entry);
            }
            break;
        case 1:
            if (Check_Space_Signature(seg) == 0) {
                FUN_0919A(name, 2, entry);
            }
            if (Far_Peek_Word(seg, 8) - 1 < paras) {
                FUN_0919A(name, 4, entry, paras - Far_Peek_Word(seg, 8) + 1);
            }
            result = seg + 1;
            Far_Poke_Word(seg, 10, paras + 1);
            break;
        case 2:
            if (Check_Space_Signature(seg) == 0) {
                FUN_0919A(name, 2, entry);
            }
            if (Space_Free_Blocks(seg) < paras) {
                FUN_0919A(name, 5, entry, paras - Space_Free_Blocks(seg));
            }
            result = seg + Far_Peek_Word(seg, 10);
            Far_Poke_Word(seg, 10, paras + Far_Peek_Word(seg, 10));
            break;
        }
        dseg = result;
        chunk = 0x8000;
        while (size >= 0x8000L) {
            size -= 0x8000L;
            if (LBX_Read_Segment(dseg, chunk, lbx_file_handle) == 0) {
                FUN_0919A(name, 2, entry);
            }
            dseg += 0x800;
        }
        if (size > 0) {
            chunk = size;
            if (LBX_Read_Segment(dseg, chunk, lbx_file_handle) == 0) {
                FUN_0919A(name, 2, entry);
            }
        }
    }
    Update_Worst_Free();
    return result;
}
void far FUN_08C3F(char *name, int entry, char *buf, int first, int count, int recsize)
{
    int result;
    int off;
    int index;
    unsigned nrec;
    unsigned nbytes;
    unsigned recsz;
    long pos;
    long start;
    long end;
    long size;
    char base[20];
    char path[80];

    if (entry < 0) {
        FUN_0919A(name, 1, entry);
    }
    if (lbx_header_allocated == 0) {
        lbx_header_allocated = 1;
        lbx_header_seg = FUN_07C2E(32);
    }
    Normalize_LBX_Name(name);
    result = Read_EMM_LBX_Records((int)name, entry, (int)buf, first, count, recsize);
    index = 0;
    if (result == 0) {
        if (lbx_file_handle == -1 || stricmp(name, lbx_open_name) != 0 || lbx_second_header != index) {
            lbx_second_header = index;
            if (lbx_file_handle != -1) {
                LBX_Close(lbx_file_handle);
            }
            strcpy(lbx_open_name, name);
            strcpy(base, name);
            strcat(base, lbx_extension);
            lbx_file_handle = LBX_Open(base);
            if (lbx_file_handle == 0) {
                if (lbx_fallback_path[0] == 0) {
                    FUN_0919A(name, 1, entry);
                }
                strcpy(path, lbx_fallback_path);
                strcat(path, base);
                lbx_file_handle = LBX_Open(path);
                if (lbx_file_handle == 0) {
                    FUN_0919A(name, 1, entry);
                }
            }
            pos = 0;
            if (LBX_Seek(pos, lbx_file_handle) == 0) {
                FUN_0919A(name, 2, entry);
            } else {
                LBX_Read_Segment(lbx_header_seg, 0x200, lbx_file_handle);
            }
            if (Far_Peek_Word(lbx_header_seg, 2) != (int)0xFEAD) {
                FUN_0919A(name, 7, entry);
            }
            lbx_num_entries = Far_Peek_Word(lbx_header_seg, 0);
        }
        if (entry >= lbx_num_entries) {
            FUN_0919A(name, 8, entry);
        }
        off = entry * 4 + 8;
        start = Far_Peek_Dword(lbx_header_seg, off);
        end = Far_Peek_Dword(lbx_header_seg, off + 4);
        size = end - start;
        if (LBX_Seek(start, lbx_file_handle) == 0) {
            FUN_0919A(lbx_open_name, 2, entry);
        }
        LBX_Read_Buffer(&nrec, 2, lbx_file_handle);
        LBX_Read_Buffer(&recsz, 2, lbx_file_handle);
        if (recsz == 0 || recsize != recsz) {
            FUN_0919A(lbx_open_name, 9, entry);
        }
        if (first + count > nrec) {
            FUN_0919A(lbx_open_name, 10, entry);
        }
        start += (long)first * recsz + 4;
        if (LBX_Seek(start, lbx_file_handle) == 0) {
            FUN_0919A(lbx_open_name, 2, entry);
        }
        size = (long)count * recsz;
        nbytes = size % 60000L;
        if (LBX_Read_Buffer(buf, nbytes, lbx_file_handle) == 0) {
            FUN_0919A(name, 2, entry);
        }
    }
    Update_Worst_Free();
}
int far FUN_08F6E(char *name, int entry, long *start, long *size, int flag)
{
    int index;
    int off;
    long end;
    long pos;
    char base[20];
    char path[80];

    if (entry < 0) {
        FUN_0919A(name, 1, entry);
    }
    if (lbx_header_allocated == 0) {
        lbx_header_allocated = 1;
        lbx_header_seg = FUN_07C2E(32);
    }
    Normalize_LBX_Name(name);
    if (flag == 0 || g_7392 == 2) {
        index = 0;
    } else {
        index = 1;
    }
    if (lbx_file_handle == -1 || stricmp(name, lbx_open_name) != 0 || lbx_second_header != index) {
        lbx_second_header = index;
        if (lbx_file_handle != -1) {
            LBX_Close(lbx_file_handle);
        }
        strcpy(lbx_open_name, name);
        strcpy(base, name);
        strcat(base, lbx_extension);
        lbx_file_handle = LBX_Open(base);
        if (lbx_file_handle == 0) {
            if (lbx_fallback_path[0] == 0) {
                FUN_0919A(name, 1, entry);
            }
            strcpy(path, lbx_fallback_path);
            strcat(path, base);
            lbx_file_handle = LBX_Open(path);
            if (lbx_file_handle == 0) {
                FUN_0919A(name, 1, entry);
            }
        }
        if (lbx_second_header != 0) {
            pos = 0x200;
        } else {
            pos = 0;
        }
        if (LBX_Seek(pos, lbx_file_handle) == 0) {
            FUN_0919A(name, 2, entry);
        } else {
            LBX_Read_Segment(lbx_header_seg, 0x200, lbx_file_handle);
        }
        if (Far_Peek_Word(lbx_header_seg, 2) != (int)0xFEAD) {
            FUN_0919A(name, 7, entry);
        }
        lbx_num_entries = Far_Peek_Word(lbx_header_seg, 0);
    }
    if (entry >= lbx_num_entries) {
        FUN_0919A(name, 8, entry);
    }
    off = entry * 4 + 8;
    *start = Far_Peek_Dword(lbx_header_seg, off);
    end = Far_Peek_Dword(lbx_header_seg, off + 4);
    *size = end - *start;
    return lbx_file_handle;
}
/* Sets the path that the LBX loaders put before NAME.LBX when it does not open from the current
   directory. */
void far Set_LBX_Fallback_Path(char *path)
{
    strcpy(lbx_fallback_path, path);
}
void far FUN_0919A(char *name, int code, int entry, int extra)
{
    char msg[120];
    char num[20];

    strcpy(msg, name);
    itoa(entry, num, 10);
    strcat(msg, ".LBX [entry ");
    strcat(msg, num);
    strcat(msg, "] ");
    switch (code) {
    case 1:
        strcat(msg, " could not be found.");
        break;
    case 2:
        strcat(msg, " has been corrupted.");
        break;
    case 3:
        strcpy(msg, "Insufficient memory. You need at least ");
        itoa(required_free_memory, num, 10);
        strcat(msg, num);
        strcat(msg, "K free. Try removing all TSR's.");
        break;
    case 4:
        strcat(msg, " was not properly allocated or has been corrupted.");
        break;
    case 5:
        strcat(msg, " failed to reload. Allocation too small by ");
        itoa(extra, num, 10);
        strcat(msg, num);
        strcat(msg, " pages");
        break;
    case 7:
        strcat(msg, " is not an LBX file");
        break;
    case 8:
        strcat(msg, " exceeds number of LBX entries");
        break;
    case 9:
        strcat(msg, " has an incorrect record size");
        break;
    case 10:
        strcat(msg, " exceeds number of defined records");
        break;
    case 11:
        strcpy(msg, name);
        strcat(msg, lbx_extension);
        strcat(msg, " cannot be reloaded into EMS w/o being first released.");
        break;
    case 12:
        strcat(msg, " EMM loading error. Insufficient EMM.");
        break;
    case 13:
        strcat(msg, " Only pictures may be loaded into reserved EMM");
        break;
    case 14:
        strcat(msg, " EMM loading error. Insufficient EMM.");
        strcat(msg, " (Reserved EMM) ");
    case 15:
        strcat(msg, " LBX to");
        strcat(msg, " EMM loading error. Insufficient EMM.");
        strcat(msg, " (Reserved EMM) ");
        break;
    case 16:
        strcat(msg, " Vga file animation frames cannot exceed 65536 bytes");
    }
    FUN_07689(msg);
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





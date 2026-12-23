# Routines of Master of Magic (mom131)

Made by `tools/matching/overview_dos.py` from the source: change the comments in the source, not this file.

## Files

- [`S07240.ASM`](#s07240asm): 5 routines
- [`S07310.ASM`](#s07310asm): 7 routines
- [`S074B0.ASM`](#s074b0asm): 2 routines
- [`S07550.C`](#s07550c): 7 routines
- [`S07900.ASM`](#s07900asm): 6 routines
- [`S07980.ASM`](#s07980asm): 10 routines
- [`S08130.ASM`](#s08130asm): 7 routines
- [`S093A0.C`](#s093a0c): 5 routines
- [`S09490.ASM`](#s09490asm): 12 routines
- [`S09750.C`](#s09750c): 32 routines
- [`S0B090.C`](#s0b090c): 16 routines
- [`S0B980.ASM`](#s0b980asm): 1 routines
- [`S0B9C0.ASM`](#s0b9c0asm): 11 routines
- [`S0C540.C`](#s0c540c): 69 routines
- [`S0DE20.ASM`](#s0de20asm): 9 routines
- [`S0E3D0.C`](#s0e3d0c): 14 routines
- [`S0F190.C`](#s0f190c): 14 routines
- [`S0F7E0.ASM`](#s0f7e0asm): 7 routines
- [`S0FED0.C`](#s0fed0c): 32 routines
- [`S10E60.C`](#s10e60c): 8 routines
- [`S113F0.ASM`](#s113f0asm): 3 routines
- [`S12770.ASM`](#s12770asm): 12 routines
- [`S12A60.ASM`](#s12a60asm): 5 routines
- [`S13120.C`](#s13120c): 46 routines
- [`S16440.ASM`](#s16440asm): 2 routines
- [`S16970.ASM`](#s16970asm): 3 routines
- [`S16F90.ASM`](#s16f90asm): 19 routines
- [`S17A00.ASM`](#s17a00asm): 6 routines
- [`S18190.ASM`](#s18190asm): 47 routines
- [`S22610.ASM`](#s22610asm): 73 routines
- [`S23F10.C`](#s23f10c): 12 routines
- [`SEB900.C`](#seb900c): 3 routines
- [`M40790.C`](#m40790c): 22 routines
- [`S07AA0.C`](#s07aa0c): 19 routines
- [`S08240.C`](#s08240c): 17 routines
- [`S10900.C`](#s10900c): 5 routines
- [`S117D0.ASM`](#s117d0asm): 14 routines
- [`S19060.C`](#s19060c): 85 routines
- [`S7C8F0.C`](#s7c8f0c): 2 routines
- [`S9FE90.C`](#s9fe90c): 5 routines
- [`SD4040.C`](#sd4040c): 5 routines
- [`SD5540.C`](#sd5540c): 1 routines
- [`I060B0.C`](#i060b0c): 34 routines
- [`I0CF70.C`](#i0cf70c): 19 routines
- [`I0D6B0.C`](#i0d6b0c): 16 routines
- [`I1DB90.C`](#i1db90c): 85 routines
- [`M05A00.C`](#m05a00c): 9 routines
- [`M2EFF0.C`](#m2eff0c): 2 routines
- [`M303A0.C`](#m303a0c): 38 routines
- [`M364B0.C`](#m364b0c): 54 routines
- [`M40720.C`](#m40720c): 1 routines
- [`M44E70.C`](#m44e70c): 1 routines
- [`M45880.C`](#m45880c): 17 routines
- [`M48E70.C`](#m48e70c): 6 routines
- [`M499B0.C`](#m499b0c): 2 routines
- [`S068C0.C`](#s068c0c): 16 routines
- [`S124D0.C`](#s124d0c): 8 routines
- [`S37F90.C`](#s37f90c): 2 routines
- [`S38820.C`](#s38820c): 2 routines
- [`S38AB0.C`](#s38ab0c): 34 routines
- [`S3A8F0.C`](#s3a8f0c): 2 routines
- [`S3A900.C`](#s3a900c): 17 routines
- [`S3D460.C`](#s3d460c): 40 routines
- [`S418B0.C`](#s418b0c): 12 routines
- [`S42F20.C`](#s42f20c): 10 routines
- [`S44E70.C`](#s44e70c): 9 routines
- [`S451E0.C`](#s451e0c): 20 routines
- [`S46070.C`](#s46070c): 7 routines
- [`S46890.C`](#s46890c): 16 routines
- [`S485E0.C`](#s485e0c): 10 routines
- [`S493B0.C`](#s493b0c): 15 routines
- [`S4A5D0.C`](#s4a5d0c): 11 routines
- [`S4AFA0.C`](#s4afa0c): 8 routines
- [`S4C040.C`](#s4c040c): 12 routines
- [`S4D7A0.C`](#s4d7a0c): 15 routines
- [`S4E4C0.C`](#s4e4c0c): 9 routines
- [`S4F4F0.C`](#s4f4f0c): 9 routines
- [`S50200.C`](#s50200c): 15 routines
- [`S51540.C`](#s51540c): 14 routines
- [`S52040.C`](#s52040c): 19 routines
- [`S54860.C`](#s54860c): 8 routines
- [`S56D20.C`](#s56d20c): 3 routines
- [`S578B0.C`](#s578b0c): 12 routines
- [`S59350.C`](#s59350c): 11 routines
- [`S5B320.C`](#s5b320c): 9 routines
- [`S5C1E0.C`](#s5c1e0c): 3 routines
- [`S5EC80.C`](#s5ec80c): 3 routines
- [`S5F7A0.C`](#s5f7a0c): 3 routines
- [`S61010.C`](#s61010c): 4 routines
- [`S616D0.C`](#s616d0c): 7 routines
- [`S61F20.C`](#s61f20c): 14 routines
- [`S63790.C`](#s63790c): 19 routines
- [`S65490.C`](#s65490c): 18 routines
- [`S67690.C`](#s67690c): 5 routines
- [`S687F0.C`](#s687f0c): 9 routines
- [`S695A0.C`](#s695a0c): 6 routines
- [`S6A210.C`](#s6a210c): 10 routines
- [`S6B110.C`](#s6b110c): 1 routines
- [`S6C580.C`](#s6c580c): 10 routines
- [`S6D960.C`](#s6d960c): 8 routines
- [`S6E000.C`](#s6e000c): 16 routines
- [`S6FA80.C`](#s6fa80c): 11 routines
- [`S710D0.C`](#s710d0c): 6 routines
- [`S72D60.C`](#s72d60c): 6 routines
- [`S73940.C`](#s73940c): 8 routines
- [`S744A0.C`](#s744a0c): 22 routines
- [`S767A0.C`](#s767a0c): 7 routines
- [`S77930.C`](#s77930c): 13 routines
- [`S788C0.C`](#s788c0c): 1 routines
- [`S78920.C`](#s78920c): 3 routines
- [`S799B0.C`](#s799b0c): 14 routines
- [`S7B220.C`](#s7b220c): 24 routines
- [`S7B750.C`](#s7b750c): 13 routines
- [`S7CDC0.C`](#s7cdc0c): 2 routines
- [`S7DAD0.C`](#s7dad0c): 3 routines
- [`S7DAF0.C`](#s7daf0c): 5 routines
- [`S7E920.C`](#s7e920c): 6 routines
- [`S80330.C`](#s80330c): 9 routines
- [`S83180.C`](#s83180c): 12 routines
- [`S858B0.C`](#s858b0c): 16 routines
- [`S886A0.C`](#s886a0c): 9 routines
- [`S8B3D0.C`](#s8b3d0c): 16 routines
- [`S8DBD0.C`](#s8dbd0c): 12 routines
- [`S90C20.C`](#s90c20c): 13 routines
- [`S932C0.C`](#s932c0c): 12 routines
- [`S957C0.C`](#s957c0c): 3 routines
- [`S95BA0.C`](#s95ba0c): 26 routines
- [`S97B30.C`](#s97b30c): 14 routines
- [`S98F60.C`](#s98f60c): 15 routines
- [`S9BCE0.C`](#s9bce0c): 7 routines
- [`S9E4E0.C`](#s9e4e0c): 21 routines
- [`SA09B0.C`](#sa09b0c): 4 routines
- [`SA1BD0.C`](#sa1bd0c): 9 routines
- [`SA2C70.C`](#sa2c70c): 11 routines
- [`SA4010.C`](#sa4010c): 16 routines
- [`SA66D0.C`](#sa66d0c): 18 routines
- [`SA90F0.C`](#sa90f0c): 10 routines
- [`SAB9F0.C`](#sab9f0c): 18 routines
- [`SAE020.C`](#sae020c): 21 routines
- [`SB06C0.C`](#sb06c0c): 12 routines
- [`SB2010.C`](#sb2010c): 6 routines
- [`SB4B90.C`](#sb4b90c): 12 routines
- [`SB6960.C`](#sb6960c): 13 routines
- [`SB8A10.C`](#sb8a10c): 11 routines
- [`SB9B60.C`](#sb9b60c): 6 routines
- [`SBC4A0.C`](#sbc4a0c): 28 routines
- [`SBFB20.C`](#sbfb20c): 1 routines
- [`SBFB90.C`](#sbfb90c): 36 routines
- [`SC4570.C`](#sc4570c): 19 routines
- [`SC60E0.C`](#sc60e0c): 14 routines
- [`SCAAF0.C`](#scaaf0c): 18 routines
- [`SCDC30.C`](#scdc30c): 6 routines
- [`SCDC60.ASM`](#scdc60asm): 1 routines
- [`SCE470.C`](#sce470c): 8 routines
- [`SCF300.C`](#scf300c): 22 routines
- [`SD24E0.C`](#sd24e0c): 18 routines
- [`SD5A00.C`](#sd5a00c): 24 routines
- [`SD89F0.C`](#sd89f0c): 19 routines
- [`SDBC80.C`](#sdbc80c): 2 routines
- [`SDC440.C`](#sdc440c): 59 routines
- [`SE3F00.C`](#se3f00c): 5 routines
- [`SE51D0.C`](#se51d0c): 38 routines
- [`SEBF00.C`](#sebf00c): 4 routines
- [`SEC810.C`](#sec810c): 41 routines
- [`SEDF90.C`](#sedf90c): 38 routines
- [`SF2710.C`](#sf2710c): 6 routines
- [`SF2EF0.C`](#sf2ef0c): 8 routines

## S07240.ASM

Timing: a mark taken from the BIOS timer tick count, waits measured from it (one of them a pause that a key or mouse button cuts short), and a wait for the VGA's vertical retrace.

- <a id="mark_time"></a>**`Mark_Time`**: Takes the mark: copies the BIOS timer's tick count (ticks since midnight, 18.2 a second) into timer_mark_lo (low word) and timer_mark_hi (high word).
- <a id="ticks_since_mark"></a>**`Ticks_Since_Mark`**: Returns in AX the timer ticks since the mark (Mark_Time), from the low words only, so modulo 65536.
- <a id="wait_ticks_after_mark"></a>**`Wait_Ticks_After_Mark`**: Waits until delay_ticks ([bp+6]) timer ticks have passed since the mark (Mark_Time), so that a frame begun at the mark lasts that long.
- <a id="pause_until_ticks_or_input"></a>**`Pause_Until_Ticks_Or_Input`**: Pauses until pause_ticks ([bp+6]) timer ticks have passed since the mark (Mark_Time), or until the player presses a key, holds a mouse button or clicks.
- <a id="wait_for_vertical_retrace"></a>**`Wait_For_Vertical_Retrace`**: Waits for the start of the VGA's vertical retrace: first for any retrace under way to end, then for the next to begin, so that the caller has the whole retrace to change the palette or the displayed page without tearing.

## S07310.ASM

DOS drive and file services: whether a floppy drive holds a readable disk, the current drive and directory, whether a drive exists, deleting a file, and a file's size and time stamp.

Every routine is far, takes its arguments on the stack in C's order (near pointers into DGROUP) and saves ES, DS, SI and DI around its body, though only Check_Floppy_Disk (DS) and Get_File_Size and Get_File_Time_Stamp (ES, DI) change any of them.

- <a id="check_floppy_disk"></a>**`Check_Floppy_Disk`**: Tests whether a floppy drive holds a disk DOS can read, by asking DOS for its free space with the critical-error handler L07314 in place.
- <a id="get_current_drive"></a>**`Get_Current_Drive`**: Returns AX = the current drive, 0 for A, from DOS.
- <a id="delete_file"></a>**`Delete_File`**: Deletes a file with DOS.
- <a id="get_file_size"></a>**`Get_File_Size`**: Returns the size in bytes of a file, found with DOS's find first: the game checks LBX files', MAGIC.SET's and the SAVEn.GAM saves' sizes with it.
- <a id="get_file_time_stamp"></a>**`Get_File_Time_Stamp`**: Returns the time a file was last written, found with DOS's find first.
- <a id="drive_exists"></a>**`Drive_Exists`**: Tests whether a drive letter exists, by making it the current drive and seeing whether DOS took it.
- <a id="get_current_directory"></a>**`Get_Current_Directory`**: Writes the current drive and directory, as "C:\DIR\SUB" (just "C:\" at the root), to buffer.

## S074B0.ASM

DOS file services: searching a directory for files, and the free space on the current drive.

- <a id="find_file"></a>**`Find_File`**: Finds a file on disk (the game's test that a file such as CONFIG.MOM, MAGIC.SET, a SAVEn.GAM, an LBX file or a SCRDMPnn.FLI exists): the first that matches pattern (wildcards allowed) or, when pattern is "", the next match of the last search.
- <a id="get_free_disk_space"></a>**`Get_Free_Disk_Space`**: Returns in DX:AX the free disk space, in bytes, on the current drive, or -1 (0FFFFFFFFh) if DOS reports the drive invalid.

## S07550.C

- <a id="quit_with_memory_report"></a>**`Quit_With_Memory_Report`**: Leaves the game with the memory report, "Data Free: n bytes Memory Free: nk Worst Free: nk EMM: n blocks": the near heap's free bytes (coreleft), DOS's largest free block now and at its lowest (worst_free_kb), and reserved_emm_left.
- <a id="quit_with_message"></a>**`Quit_With_Message`**: Leaves the game with a message: stops the music, shuts the mouse and sound drivers down, frees the EMM handles, goes back to text mode and prints message (which needs five bytes of room after its NUL, see Exit_With_Message).
- <a id="unused_quit_with_number"></a>**`Unused_Quit_With_Number`**: Leaves the game as Quit_With_Message does, with value in decimal as its message.
- <a id="run_game_program"></a>**`Run_Game_Program`**: Runs another of the game's programs (such as MAGIC.EXE or WIZARDS.EXE) in this one's place: shuts the game down, then runs name with arguments arg1 to arg3 (execl); should DOS not run it, quits with "Error- game file <name> could not be found".
- <a id="update_worst_free"></a>**`Update_Worst_Free`**: Keeps the memory report's "Worst Free", the low-water mark of DOS's largest free block: lowers worst_free_kb (KB) to Dos_Free_KB's value when that is smaller.
- <a id="unused_quit_with_text_screen"></a>**`Unused_Quit_With_Text_Screen`**: Leaves the game as Quit_With_Message does, showing the text screen in file name first.
- <a id="text_mode_print"></a>**`Text_Mode_Print`**: Prints text at (column 0-79, row 0-24) straight into text-mode screen memory (TEXT_SEGMENT) in foreground color 0-15 on background 0-7 (8-15 blinks); text_seg is the text's segment, 0 for DS.

## S07900.ASM

Leaving the game for DOS: back to text mode, a message on the console, the program's end; DOS's free memory for the memory report; and two empty start-up and shut-down hooks.

- <a id="set_text_mode"></a>**`Set_Text_Mode`**: Puts the screen back in 80x25 colour text mode for DOS, clearing it, before the game prints its last message and exits.
- <a id="exit_with_message"></a>**`Exit_With_Message`**: Prints a message on the DOS console, followed by two blank-line breaks, and ends the program: the game's last word, after Set_Text_Mode has restored text mode.
- <a id="print_message"></a>**`Print_Message`**: Prints a message on the DOS console followed by CR LF CR LF, as Exit_With_Message does, but returns instead of ending the program.
- <a id="dos_free_kb"></a>**`Dos_Free_KB`**: Returns the size of DOS's largest free memory block in KB: the "Memory Free" of the memory report (Quit_With_Memory_Report), and the low-water mark Update_Worst_Free keeps in worst_free_kb.
- <a id="startup_hook"></a>**`Startup_Hook`**: An empty start-up hook, called first when the graphics start up (Init_Graphics_Sound_And_Input, Init_Sound_And_Input): it saves and restores ES, DS, SI and DI and does nothing between.
- <a id="shutdown_hook"></a>**`Shutdown_Hook`**: An empty shut-down hook, called on the way out of the game just before Set_Text_Mode restores text mode (Quit_With_Message, Unused_Quit_With_Number, Unused_Quit_With_Text_Screen): it saves and restores ES, DS, SI and DI and does nothing between.

## S07980.ASM

Far memory: spaces allocated and freed straight through DOS, a check of the signature the far allocator (Allocate_Far_Space and the others in I0CF70.C) writes into a space's header, and peeks and pokes of bytes, words and doublewords at segment:offset addresses given as two words. A block, as the game's memory messages count them, is one 16-byte paragraph.

- <a id="dos_allocate_space"></a>**`DOS_Allocate_Space`**: Allocates space_blocks blocks and one for a header through DOS, writes the header (12FAh, 4ECFh, size in blocks, 1) at its offset 0 and returns its segment, or 0 if DOS has none.
- <a id="dos_allocate_space_no_header"></a>**`DOS_Allocate_Space_No_Header`**: Allocates num_blocks blocks through DOS, with no header; returns their segment, or 0.
- <a id="dos_free_space"></a>**`DOS_Free_Space`**: Gives back to DOS the space that starts one block below space_seg, first zeroing its first word so that it no longer carries a header's signature.
- <a id="check_space_signature"></a>**`Check_Space_Signature`**: Returns -1 if the far allocator's header at space_seg carries its signature (12FAh at offset 4, 4ECFh at 6), else 0: callers report "Allocation space has been corrupted" on 0.
- <a id="far_peek_byte"></a>**`Far_Peek_Byte`**: Returns the byte at far_seg:far_off, zero-extended.
- <a id="far_peek_word"></a>**`Far_Peek_Word`**: Returns the word at far_seg:far_off.
- <a id="far_peek_dword"></a>**`Far_Peek_Dword`**: Returns in DX:AX the doubleword at far_seg:far_off (low word first in memory).
- <a id="far_poke_byte"></a>**`Far_Poke_Byte`**: Writes the low byte of far_value at far_seg:far_off.
- <a id="far_poke_word"></a>**`Far_Poke_Word`**: Writes the word far_value at far_seg:far_off.
- <a id="far_poke_dword"></a>**`Far_Poke_Dword`**: Writes the doubleword far_value at far_seg:far_off: its low word first, then far_value_high.

## S08130.ASM

DOS file access for the LBX loaders (Load_LBX_Records_By_Mode and its kin): open a file for reading, close it, seek, find its length, and read into a whole segment or into a buffer in DS. Last, a string copy between far pointers.

Every routine is far, takes its arguments on the stack in C's order and saves SI, DI, ES and DS around its body, although only LBX_Read_Segment and Far_String_Copy change any of them.

- <a id="lbx_open"></a>**`LBX_Open`**: Opens a file for reading with DOS.
- <a id="lbx_close"></a>**`LBX_Close`**: Closes a file that LBX_Open opened.
- <a id="lbx_seek"></a>**`LBX_Seek`**: Moves a file's read position to a byte offset from its start: an LBX file's header or one of its entries.
- <a id="lbx_size"></a>**`LBX_Size`**: Gives a file's length by moving its position to the end; the position stays there.
- <a id="lbx_read_segment"></a>**`LBX_Read_Segment`**: Reads bytes from a file's current position to the start of a segment: an LBX entry into the memory allocated for it, up to 8000h bytes at a time, or a file's header into lbx_header_seg.
- <a id="lbx_read_buffer"></a>**`LBX_Read_Buffer`**: Reads bytes from a file's current position into a buffer in the data segment: an LBX entry's record count and record size, or a run of its records.
- <a id="far_string_copy"></a>**`Far_String_Copy`**: Copies a NUL-terminated string, the NUL included, between two far pointers: mostly a city, building, spell, item or hero name between a far table and a buffer in DS.

## S093A0.C

- <a id="dos_open_file"></a>**`DOS_Open_File`**: Opens the file name by mode ("r"/"rb": 3D00h read, "w"/"wb": 3C00h create, else, as "r+", 3D02h read/write) and keeps its handle in dos_file_handle, which the other DOS_ file routines use; returns the DOS handle, or DOS's error code if it failed, which no caller tells apart.
- <a id="dos_read_file"></a>**`DOS_Read_File`**: Reads size*count bytes from the file opened last (dos_file_handle) into buf_segment:buf_offset (DS when buf_segment is 0), like fread; callers pass a far pointer, an offset and segment, or a near pointer and 0 for the two words. handle is not used.
- <a id="dos_write_file"></a>**`DOS_Write_File`**: Writes size*count bytes from buf_segment:buf_offset (DS when buf_segment is 0) to the file opened last (dos_file_handle), like fwrite; returns DOS's AX, the bytes written. handle is not used.
- <a id="dos_seek_file"></a>**`DOS_Seek_File`**: Moves the position of the file opened last (dos_file_handle) to position from origin (0 start, 1 current, 2 end), like fseek; returns DOS's AX, the new position's low word. handle is not used.
- <a id="dos_close_file"></a>**`DOS_Close_File`**: Closes the file opened last (dos_file_handle); handle is not used.

## S09490.ASM

The expanded memory (LIM EMS 4.0) driver calls under the EMM loaders of S09750.C: detect the driver and its page frame, count handles and free pages, allocate, name and free handles, map a handle's logical pages into the 64K page frame, and copy bytes between conventional memory and a handle's pages through the frame.

Every routine is far and takes its arguments on the stack in C's order. All but EMM_Get_Page_Frame and EMM_Map_Four_Pages_Multiple save ES and DS (most also SI and DI) whether or not they change them. EMS reports failure in AH rather than the carry flag; the routines that return a value turn it into 0.

- <a id="emm_detect"></a>**`EMM_Detect`**: Checks for a usable expanded memory driver, the way the LIM specification describes: the driver's device "EMMXXXX0" (emm_device_name) must open, be a device rather than a file, and be ready; the driver must be version 4.0 or later.
- <a id="emm_get_handle_count"></a>**`EMM_Get_Handle_Count`**: Gives the number of EMS handles open in the system, its own and other programs', as the upper bound for the scan of handle names at startup.
- <a id="emm_get_free_pages"></a>**`EMM_Get_Free_Pages`**: Gives the number of EMS pages (16K each) not yet allocated to any handle.
- <a id="emm_get_handle_pages"></a>**`EMM_Get_Handle_Pages`**: Gives the number of EMS pages (16K each) allocated to a handle.
- <a id="emm_allocate_named_handle"></a>**`EMM_Allocate_Named_Handle`**: Allocates EMS pages under a new handle and names it, so that a later run of the game (or the other executable) finds the data there by name: "YO MOMA", "VGAFILEH", an LBX file's name.
- <a id="emm_get_handle_name"></a>**`EMM_Get_Handle_Name`**: Reads an EMS handle's name, to find the game's own handles left by an earlier run.
- <a id="emm_release_handle"></a>**`EMM_Release_Handle`**: Frees an EMS handle and its pages.
- <a id="emm_read"></a>**`EMM_Read`**: Copies bytes out of an EMS handle into conventional memory: LBX headers and entries cached in EMM, and the screen saved there.
- <a id="emm_write"></a>**`EMM_Write`**: Copies bytes from conventional memory into an EMS handle: the reverse of EMM_Read, used to save the screen and cached data in EMM.
- <a id="emm_get_page_frame"></a>**`EMM_Get_Page_Frame`**: Gives the EMS page frame's segment, emm_page_frame, which EMM_Detect recorded.
- <a id="emm_map_four_pages"></a>**`EMM_Map_Four_Pages`**: Maps four logical pages of an EMS handle, first to first + 3, into the four physical pages of the page frame, with one call each: 64K of the handle at emm_page_frame:0, for the loaders that read a file into the frame page by page.
- <a id="emm_map_four_pages_multiple"></a>**`EMM_Map_Four_Pages_Multiple`**: Maps logical pages first to first + 3 of an EMS handle into physical pages 0 to 3 in one EMS 4.0 call, through emm_page_map: four (logical, physical) word pairs whose physical pages stay 0 to 3.

## S09750.C

- <a id="init_emm"></a>**`Init_EMM`**: Sets up EMM at startup: finds or allocates the "YO MOMA" handle, takes the LBX files an earlier program left in EMM into emm_handles, quits if there is too little EMM, and reserves VGAFILEH and EMMDATAH.
- <a id="load_lbx_to_emm"></a>**`Load_LBX_To_EMM`**: Loads LBX file name into EMM under a handle that is not reserved (kind 0), via Load_LBX_File_To_EMM.
- <a id="load_lbx_to_reserved_emm"></a>**`Load_LBX_To_Reserved_EMM`**: Loads LBX file name whole into reserved EMM, quitting if the reserve is too small.
- <a id="load_lbx_file_to_emm"></a>**`Load_LBX_File_To_EMM`**: Loads LBX file name whole into EMM under a handle of its name, reserved (1) or not (0); quits if it is already there, or if reserved EMM is short.
- <a id="load_entry_to_emm"></a>**`Load_Entry_To_EMM`**: Loads entry of LBX file name into unreserved EMM under its own handle, named emm_name.
- <a id="load_2nd_header_entry_to_emm"></a>**`Load_2nd_Header_Entry_To_EMM`**: Loads entry of LBX file name, counted in the file's second header, into unreserved EMM under its own handle, named emm_name.
- <a id="load_entry_to_emm_by_header"></a>**`Load_Entry_To_EMM_By_Header`**: Loads entry of LBX file name, counted in its first or second header, into unreserved EMM under its own handle, named emm_name; quits if that name is already in EMM or EMM is short.
- <a id="load_entry_part_to_emm"></a>**`Load_Entry_Part_To_EMM`**: Loads at most max_size bytes of entry of LBX file name, from byte skip on, into EMM under its own handle, named emm_name.
- <a id="load_2nd_header_part_to_emm"></a>**`Load_2nd_Header_Part_To_EMM`**: Loads at most max_size bytes of entry of LBX file name, counted in the file's second header, from byte skip on, into EMM under its own handle, named emm_name.
- <a id="load_entry_part_to_emm_by_header"></a>**`Load_Entry_Part_To_EMM_By_Header`**: Loads at most max_size bytes of entry of LBX file name, counted in its first or second header, from byte skip on, into EMM under its own handle, named emm_name; quits if that name is already in EMM, nothing is left after skip or EMM is short.
- <a id="load_emm_lbx_entry"></a>**`Load_EMM_LBX_Entry`**: Loads entry of LBX file name, if it is in EMM, counted in its first or second header, into new space, space seg or the end of space seg (mode 0, 1, 2); returns the segment, or 0.
- <a id="load_reserved_emm_picture"></a>**`Load_Reserved_EMM_Picture`**: Loads the 16-byte header of picture entry of LBX file name, in reserved EMM under handle, into one new paragraph, paragraph of space seg or paragraph at its end (mode 0, 1, 2), and points it at the picture's data in EMM (handle, 16K page, offset); returns its segment. second_header is unused.
- <a id="load_emm_lbx_records"></a>**`Load_EMM_LBX_Records`**: Loads records first..first+count-1 of entry of LBX file name, if it is loaded into EMM, into new space, space seg or the end of space seg (mode 0, 1, 2); returns the segment, or 0 if it is not in EMM, the entry, record size or count does not fit, or there is no room. name is the string's near address as an int, as the callers pass it.
- <a id="read_emm_lbx_records"></a>**`Read_EMM_LBX_Records`**: Reads records first..first+count-1 of entry of LBX file name, if it is loaded into EMM, into the near buffer buf in one read; returns -1, or 0 if it is not in EMM or the entry, record size or count does not fit. name and buf are near addresses as ints, as the callers pass them.
- <a id="find_emm_handle"></a>**`Find_EMM_Handle`**: Returns the EMM handle that name is loaded under, or 0; sets found_emm_reserved to its reserved flag. name is the string's near address as an int, as the callers pass it.
- <a id="release_emm_handles"></a>**`Release_EMM_Handles`**: Releases every EMM handle the game holds, and the overlay's, as the game exits.
- <a id="release_reserved_emm"></a>**`Release_Reserved_EMM`**: Releases the reserved EMM handles, before another of the game's programs runs; the LBX files loaded unreserved stay in EMM for it.
- <a id="unload_lbx_from_emm"></a>**`Unload_LBX_From_EMM`**: Takes LBX file name out of EMM, if it is loaded there and is on disk, giving a reserved handle's pages back to the reserved EMM.
- <a id="is_emm_ready"></a>**`Is_EMM_Ready`**: Returns nonzero once Init_EMM has set EMM up.
- <a id="allocate_emm_handle"></a>**`Allocate_EMM_Handle`**: Allocates a named EMM handle of num_pages 16K pages, reserved (1, counted against the EMM reserve) or not (0), and enters it in emm_handles; one already there is reused.
- <a id="save_segment_to_vga_file"></a>**`Save_Segment_To_VGA_File`**: Saves the 16K at seg:0 into VGAFILEH's fifth 16K page, past its first 64K (which save a screen).
- <a id="load_segment_from_vga_file"></a>**`Load_Segment_From_VGA_File`**: Restores the 16K at seg:0 from VGAFILEH's fifth 16K page, as Save_Segment_To_VGA_File saved it.
- <a id="save_buffer_to_vga_file"></a>**`Save_Buffer_To_VGA_File`**: Saves count bytes of the near buffer buf into VGAFILEH's fifth 16K page.
- <a id="load_buffer_from_vga_file"></a>**`Load_Buffer_From_VGA_File`**: Restores count bytes of the near buffer buf from VGAFILEH's fifth 16K page, as Save_Buffer_To_VGA_File saved them.
- <a id="map_emm_data"></a>**`Map_EMM_Data`**: Maps EMMDATAH's four 16K pages into the page frame, where the blocks Allocate_First_EMM_Block allocates live.
- <a id="allocate_first_emm_block"></a>**`Allocate_First_EMM_Block`**: Frees every EMMDATAH block and allocates its first, of num_blocks paragraphs after a block header of its own, quitting if EMMDATAH is too small; returns the block's segment in the page frame.
- <a id="allocate_next_emm_block"></a>**`Allocate_Next_EMM_Block`**: Allocates EMMDATAH's next free num_blocks paragraphs after a block header of their own, quitting if EMMDATAH is too small; returns the block's segment in the page frame.
- <a id="mark_emm_data"></a>**`Mark_EMM_Data`**: Marks how far the EMMDATAH blocks reach, for Release_EMM_Data to free back to.
- <a id="release_emm_data"></a>**`Release_EMM_Data`**: Frees the EMMDATAH blocks allocated since Mark_EMM_Data marked them.
- <a id="reload_lbx_to_emm"></a>**`Reload_LBX_To_EMM`**: Reloads LBX file name whole into the EMM handle it was loaded under before, quitting if the file is missing or bigger than the handle's pages ("EMM 2long").
- <a id="set_required_emm"></a>**`Set_Required_EMM`**: Sets the expanded memory, in K, that Required_EMM_Message's message asks for.
- <a id="required_emm_message"></a>**`Required_EMM_Message`**: Writes the "not enough expanded memory" message, with emm_required_kb, into buf.

## S0B090.C

The start-up of the screen, fonts, palette tables, sound and input; the clip window and the drawing of pixels, lines, outlines and rectangles clipped to it or not; and printing a message to the DOS console.

- <a id="init_graphics_sound_and_input"></a>**`Init_Graphics_Sound_And_Input`**: At start-up, sets up EMM, the unchained 256-colour screen, the fonts from font_file, the sound drivers (as Init_Sound_Drivers takes them) and the mouse or keyboard input (Init_Input's input_mode), then seeds the random numbers and leaves drawing on the back page; input_mode -1 asks for defaults.
- <a id="init_sound_and_input"></a>**`Init_Sound_And_Input`**: Init_Graphics_Sound_And_Input without setting the screen mode: sets up EMM, the fonts from font_file, the music driver music_drv in sound_mode and the input, then seeds the random numbers; input_mode -1 asks for defaults.
- <a id="load_font_file"></a>**`Load_Font_File`**: Loads the fonts from font_file (FONTS.LBX), keeping its name for the palettes later loaded from it, allocates the palette, remap and text-line tables, and sets the shadow palette all black with every colour flagged as changed.
- <a id="set_window"></a>**`Set_Window`**: Sets the clip window that the drawing routines keep to: the corners (x1, y1) and (x2, y2), inclusive, kept on the 320x200 screen and put in order.
- <a id="reset_window"></a>**`Reset_Window`**: Resets the clip window to the whole 320x200 screen.
- <a id="fill_clipped_rectangle"></a>**`Fill_Clipped_Rectangle`**: Fills the rectangle from (x1, y1) to (x2, y2), inclusive, in color, clipped to the clip window.
- <a id="draw_clipped_pixel"></a>**`Draw_Clipped_Pixel`**: Draws the pixel (x, y) in color if it lies in the clip window.
- <a id="draw_clipped_line"></a>**`Draw_Clipped_Line`**: Draws the line from (x1, y1) to (x2, y2) in color, clipped to the clip window.
- <a id="draw_clipped_pattern_line"></a>**`Draw_Clipped_Pattern_Line`**: Draws the line from (x1, y1) to (x2, y2) in the len colours at pattern, from colour phase on, clipped to the clip window. pattern is the colours' near address as an int, as the road path drawing passes it.
- <a id="clip_and_draw_line"></a>**`Clip_And_Draw_Line`**: Clips the line from (x1, y1) to (x2, y2) to the clip window and draws what is left: mode 0 in color, mode 1 in the len colours at pattern from colour phase on, moved on by the columns clipped off its left end.
- <a id="draw_two_color_outline"></a>**`Draw_Two_Color_Outline`**: Draws the outline of the rectangle from (x1, y1) to (x2, y2): top and left edges in top_left_color, bottom and right in bottom_right_color.
- <a id="draw_sized_outline"></a>**`Draw_Sized_Outline`**: Draws in color the outline of the rectangle width by height pixels with its top left corner at (x, y).
- <a id="draw_clipped_sized_outline"></a>**`Draw_Clipped_Sized_Outline`**: Draw_Sized_Outline clipped to the clip window: draws in color the outline of the rectangle width by height pixels with its top left corner at (x, y).
- <a id="draw_double_outline"></a>**`Draw_Double_Outline`**: Draws a two-pixel outline of the rectangle from (x1, y1) to (x2, y2), as Three_Button_Dialog's frame, title and buttons have: Draw_Two_Color_Outline's outline in the outer colours and, one pixel in, another in the inner colours.
- <a id="draw_rectangle_effect"></a>**`Draw_Rectangle_Effect`**: Treats the rectangle from (x1, y1) to (x2, y2) by mode: 0 nothing, 1 fill in colour arg1, 3 darken (remap table 0), 15 remap through table arg1, 5, 7 and 13 the colour fills of the routines called (arg1-arg4 theirs), 16 grey from colour arg1 on.
- <a id="dos_print_string"></a>**`DOS_Print_String`**: Prints a '$'-terminated message to the DOS console (INT 21h, function 9).

## S0B980.ASM

Switches the VGA into the game's unchained 320x200, 256-colour mode.

- <a id="set_graphics_mode"></a>**`Set_Graphics_Mode`**: Sets BIOS mode 13h and then unchains it: the 256 KB of video memory become four planes of 64 KB, each byte of segment A000h addressing one byte in every plane (planar, "mode X" addressing), so the game can draw to an off-screen page and write up to four pixels at once.

## S0B9C0.ASM

Drawing primitives for unchained 320x200 256-colour mode: a filled rectangle, a pixel, solid and patterned lines, rectangles remapped through a colour table (shaded or greyed), and rectangles filled with a dithered colour cycle or with two-colour noise.

Video memory is addressed as in S0DE20.ASM: row y of the page that draw_page_seg points at starts at segment draw_page_seg + y * VGA_ROW_PARAS, and pixel x of it is at byte x / 4 in plane x mod 4. The routines write a plane at a time through the sequencer's map mask; the remaps also read one through the graphics controller's read map. None of them clips: the caller passes points on the screen, and x1 <= x2, y1 <= y2 for the rectangles.

A `db 90h` after a forward `jmp short` is the nop that TASM's single pass leaves where it had reserved a near jump.

- <a id="vga_fill_rectangle"></a>**`VGA_Fill_Rectangle`**: Fills the rectangle from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]), both included, on the page that draw_page_seg points at with colour [bp+0Eh] (low byte).
- <a id="vga_draw_pixel"></a>**`VGA_Draw_Pixel`**: Sets pixel (x [bp+6], y [bp+8]) of the page that draw_page_seg points at to colour [bp+0Ah] (low byte).
- <a id="vga_draw_line"></a>**`VGA_Draw_Line`**: Draws a line of colour [bp+0Eh] (low byte) from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]), both ends included, on the page that draw_page_seg points at.
- <a id="vga_draw_pattern_line"></a>**`VGA_Draw_Pattern_Line`**: VGA_Draw_Line with a pattern: draws the line from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]) on the page that draw_page_seg points at in the len [bp+10h] colours at DS:pattern [bp+0Eh], a colour a pixel, from colour phase [bp+12h] (below len) on, back to the first after the last.
- <a id="build_color_cycle"></a>**`Build_Color_Cycle`**: Builds in color_cycle the colour cycle that Fill_Diagonal_Color_Cycle and Fill_Vertical_Color_Bands draw: 2 * BX bytes, a run of BX colours and then the same run backwards.
- <a id="fill_diagonal_color_cycle"></a>**`Fill_Diagonal_Color_Cycle`**: Fills the rectangle from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]) on the page that draw_page_seg points at with diagonal bands of a colour cycle, dithered (mode 7 of Draw_Rectangle_Effect).
- <a id="next_random_register"></a>**`Next_Random_Register`**: Game logic.
- <a id="remap_rect_colors"></a>**`Remap_Rect_Colors`**: Remaps the rectangle from (x1 [bp+6], y1 [bp+8]) to (x2 [bp+0Ah], y2 [bp+0Ch]) on the page that draw_page_seg points at through colour-remap table [bp+0Eh] of remap_tables_seg: a pixel of colour c becomes byte c of the table (modes 3 and 15 of Draw_Rectangle_Effect).
- <a id="greyscale_rectangle"></a>**`Greyscale_Rectangle`**: Turns a rectangle of the screen into shades of grey: the 16 colours from base_colour on.
- <a id="fill_vertical_color_bands"></a>**`Fill_Vertical_Color_Bands`**: Fills a rectangle with a dithered colour cycle that runs across it in vertical bands.
- <a id="fill_two_color_noise"></a>**`Fill_Two_Color_Noise`**: Fills a rectangle with random noise of two colours, colour_a and colour_b.

## S0C540.C

Text. Sets the current font's style, colours and spacing, and draws strings, numbers and names with it: plain, right-aligned, centred, justified to a width, clipped to the clip window, into a bitmap, and boxed debug text.

Every routine here is game logic. None touches a port, an interrupt or video memory itself: the characters are drawn by S0DE20.ASM's routines (Draw_Char, Draw_Char_Transparent, Draw_Char_To_Bitmap, Draw_Clipped_Glyph) on the screen page that draw_page_seg points at, and the font is read and written through Far_Peek_Byte, Far_Peek_Word, Far_Poke_Byte and Far_Poke_Word (byte and word at segment:offset). The one piece of inline assembly, in Draw_Clipped_Char, reads the font with DS switched to its segment.

The current font lives at segment fonts_seg (S0DE20.ASM gives the whole layout): 00h-0Fh  current colours (the DAC entry drawn for each of a glyph's 16 colour indices) 10h      height, 12h style (byte), 13h colour block in use (byte) 14h-43h  colour blocks 0, 1 and 2, 16 bytes each, which the text's codes 1-4 select 44h      line advance, 46h line gap, 48h gap between characters 4Ah-A9h  widths of characters 20h-7Fh, a byte each color_sets_seg is the segment of the palette's 16 colour sets of 16 entries each.

The style (12h) draws copies of the text in the shadow colour text_shadow_color before the text: 1 one pixel down-right, 2 one pixel up-left, 3 two pixels down-right, 4 a one-pixel outline all round, 5 the outline and two pixels down-right; 0 none.

Text codes: 1 colour block 0; 2 and 4 toggle block 1; 3 toggles block 2; 0Dh and 14h new line; 19h and 1Dh set x to the line's start plus the next byte; 15h end of the text.

The clip window is clip_left (left), clip_top (top), clip_right (right), clip_bottom (bottom), inclusive. pen_x and pen_y are the pen's x and y while a string is drawn.

- <a id="set_font_style_shadow_down"></a>**`Set_Font_Style_Shadow_Down`**: Makes font current with its three colour sets (Set_Font) and gives it style 1, a shadow one pixel down-right.
- <a id="set_font_style_shadow_up"></a>**`Set_Font_Style_Shadow_Up`**: Set_Font_Style_Shadow_Down with style 2, a shadow one pixel up-left.
- <a id="set_font_style_shadow_heavy"></a>**`Set_Font_Style_Shadow_Heavy`**: Set_Font_Style_Shadow_Down with style 3, a shadow two pixels down-right.
- <a id="set_font_style_outline"></a>**`Set_Font_Style_Outline`**: Set_Font_Style_Shadow_Down with style 4, a one-pixel outline all round.
- <a id="set_font_style_outline_heavy"></a>**`Set_Font_Style_Outline_Heavy`**: Set_Font_Style_Shadow_Down with style 5, the outline and a shadow two pixels down-right.
- <a id="set_text_shadow_color"></a>**`Set_Text_Shadow_Color`**: Sets the colour (a DAC entry) of the font style's shadow and outline copies (text_shadow_color).
- <a id="set_font_line_spacing"></a>**`Set_Font_Line_Spacing`**: Sets the current font's line advance (44h) to its height plus gap.
- <a id="set_font_space_width"></a>**`Set_Font_Space_Width`**: Sets the width of the space, character 20h (byte 4Ah), in the current font.
- <a id="set_font_char_spacing"></a>**`Set_Font_Char_Spacing`**: Sets the current font's gap between characters (48h).
- <a id="set_font_color_words"></a>**`Set_Font_Color_Words`**: Writes the eight signed bytes of colors into the current colours as words: colour 2i gets colors[i], colour 2i + 1 its sign (0 or FFh).
- <a id="set_font_colors"></a>**`Set_Font_Colors`**: Fills colour set 15 with the sixteen DAC entries of colors and makes font current with colour set 15 (Set_Font; its other two colour sets come from whatever lies beyond the pushed words, 0 when out of range).
- <a id="set_text_background_color"></a>**`Set_Text_Background_Color`**: Sets the text's background colour, colour index 0, to color: in all 16 colour sets, in the current colours and in colour blocks 0, 1 and 2.
- <a id="save_text_background_colors"></a>**`Save_Text_Background_Colors`**: Saves the background colours that Set_Text_Background_Color sets: colour 0 of the 16 colour sets in saved_color_set_backgrounds, of the current colours and blocks 0-2 in saved_font_backgrounds.
- <a id="restore_text_background_colors"></a>**`Restore_Text_Background_Colors`**: Restores the background colours that Save_Text_Background_Colors saved.
- <a id="draw_far_string"></a>**`Draw_Far_String`**: Draws the far string text at (x, y) (Draw_String), copied first into near_buffer; callers pass a record whose name comes first (a spell, building or city).
- <a id="draw_far_string_centered"></a>**`Draw_Far_String_Centered`**: The centred Draw_Far_String: draws the far string text centred on x (Draw_String_Centered).
- <a id="draw_far_string_right"></a>**`Draw_Far_String_Right`**: The right-aligned Draw_Far_String: draws the far string text so that it ends at x (Draw_String_Right).
- <a id="draw_far_string_clipped"></a>**`Draw_Far_String_Clipped`**: The clipped Draw_Far_String: draws the far string text at (x, y) inside the clip window (Draw_Clipped_String).
- <a id="draw_far_string_centered_clipped"></a>**`Draw_Far_String_Centered_Clipped`**: The clipped Draw_Far_String_Centered: draws the far string text centred on x inside the clip window (Draw_Clipped_String_Centered).
- <a id="draw_far_string_right_clipped"></a>**`Draw_Far_String_Right_Clipped`**: The clipped Draw_Far_String_Right: draws the far string text ending at x inside the clip window (Draw_Clipped_String_Right).
- <a id="draw_number"></a>**`Draw_Number`**: Draws value in decimal at (x, y); returns the end x.
- <a id="draw_long_number"></a>**`Draw_Long_Number`**: The long Draw_Number: draws a long value in decimal at (x, y); returns the end x.
- <a id="draw_string_right"></a>**`Draw_String_Right`**: Draws text (near, DS) so that its last pixel column is x; returns the end x.
- <a id="draw_string_centered"></a>**`Draw_String_Centered`**: Draws text (near, DS) centred on x, starting it at x - width / 2; returns the end x.
- <a id="draw_number_right"></a>**`Draw_Number_Right`**: The right-aligned Draw_Number: draws value in decimal ending at x; returns the end x.
- <a id="draw_number_centered"></a>**`Draw_Number_Centered`**: The centred Draw_Number: draws value in decimal centred on x; returns the end x.
- <a id="draw_long_number_right"></a>**`Draw_Long_Number_Right`**: The right-aligned Draw_Long_Number: draws a long value in decimal ending at x; returns the end x.
- <a id="draw_clipped_number"></a>**`Draw_Clipped_Number`**: The clipped Draw_Number: draws value in decimal at (x, y) inside the clip window (Draw_Clipped_String); returns the end x.
- <a id="draw_clipped_long_number"></a>**`Draw_Clipped_Long_Number`**: The clipped Draw_Long_Number: draws a long value in decimal at (x, y) inside the clip window; returns the end x.
- <a id="draw_clipped_string_right"></a>**`Draw_Clipped_String_Right`**: The clipped Draw_String_Right: draws text ending at x inside the clip window; returns the end x.
- <a id="draw_clipped_string_centered"></a>**`Draw_Clipped_String_Centered`**: The clipped Draw_String_Centered: draws text centred on x inside the clip window; returns the end x.
- <a id="draw_clipped_number_right"></a>**`Draw_Clipped_Number_Right`**: The clipped Draw_Number_Right: draws value in decimal ending at x inside the clip window; returns the end x.
- <a id="draw_clipped_long_number_right"></a>**`Draw_Clipped_Long_Number_Right`**: The clipped Draw_Long_Number_Right: draws a long value in decimal ending at x inside the clip window; returns the end x.
- <a id="draw_justified_string"></a>**`Draw_Justified_String`**: Draws text at (x, y) justified to width pixels (Draw_Styled_String), a negative width taken as 0 (not justified).
- <a id="draw_string"></a>**`Draw_String`**: Draws text (near, DS) at (x, y) in the current font and style, not justified (Draw_Styled_String); returns the end x.
- <a id="draw_styled_string"></a>**`Draw_Styled_String`**: Draws text (near, DS) at (x, y) in the current font with its style, justified to width pixels unless width is 0: first, if the font has a style, the style's copies with every current colour set to text_shadow_color and colour index 0 transparent (text_background_transparent = 1), after which it restores the colour block in use; then the text itself, opaque, its colour codes obeyed.
- <a id="draw_unstyled_string"></a>**`Draw_Unstyled_String`**: Draws one copy of text (near, DS) at (x, y), without the font's style, a character at a time with Draw_Char, or with Draw_Char_Transparent (colour index 0 transparent) while text_background_transparent is set; the glyphs must lie on the screen.
- <a id="set_text_background_transparent"></a>**`Set_Text_Background_Transparent`**: Sets text_background_transparent, so that Draw_Unstyled_String draws text with colour index 0 transparent (Draw_Char_Transparent), until the next Draw_Styled_String clears it.
- <a id="select_color_block_0"></a>**`Select_Color_Block_0`**: Text code 1: makes colour block 0 the current colours (Select_Color_Block).
- <a id="toggle_color_block_1"></a>**`Toggle_Color_Block_1`**: Text codes 2 and 4: makes colour block 1 the current colours, or block 0 again if block 1 is in use.
- <a id="toggle_color_block_2"></a>**`Toggle_Color_Block_2`**: Text code 3: makes colour block 2 the current colours, or block 0 again if block 2 is in use.
- <a id="select_color_block"></a>**`Select_Color_Block`**: Makes colour block 0-2 the current colours: copies its 16 bytes (14h + 16 * block) to 00h-0Fh as eight words, and records it as the block in use (13h).
- <a id="draw_debug_labeled_number"></a>**`Draw_Debug_Labeled_Number`**: In debug mode, draws label and then value in decimal in boxes at (10x, 10y), the number just right of the label.
- <a id="draw_debug_string"></a>**`Draw_Debug_String`**: In debug mode, draws text in a box at (10x, 10y) (Draw_Debug_String_Box).
- <a id="draw_debug_far_string"></a>**`Draw_Debug_Far_String`**: The far Draw_Debug_String: in debug mode, draws the far string text, copied into near_buffer, in a box at (10x, 10y).
- <a id="draw_debug_number"></a>**`Draw_Debug_Number`**: In debug mode, draws value in decimal in a box at (10x, 10y).
- <a id="draw_debug_long_number"></a>**`Draw_Debug_Long_Number`**: The long Draw_Debug_Number: in debug mode, draws a long value in decimal in a box at (10x, 10y).
- <a id="draw_debug_unsigned_number"></a>**`Draw_Debug_Unsigned_Number`**: The unsigned Draw_Debug_Number: in debug mode, draws an unsigned value in decimal in a box at (10x, 10y).
- <a id="draw_debug_string_box"></a>**`Draw_Debug_String_Box`**: Draws text in font 0 on a box of colour 0 at (10x, 10y) on both screen pages, so that it shows at once and survives the next page flip, whatever the clip window.
- <a id="draw_clipped_string"></a>**`Draw_Clipped_String`**: The clipped Draw_String: draws text (near, DS) at (x, y) in the current font with its style, inside the clip window: the style's copies in text_shadow_color, then the text, each with Draw_Clipped_Unstyled_String.
- <a id="draw_clipped_unstyled_string"></a>**`Draw_Clipped_Unstyled_String`**: The clipped Draw_Unstyled_String, one line only: draws text (near, DS) at (x, y) a character at a time with Draw_Clipped_Char, obeying the colour codes when use_color_codes is nonzero and stopping at the end or at any other text code.
- <a id="draw_clipped_char"></a>**`Draw_Clipped_Char`**: Draws character ch (20h-7Eh) of the current font at (x, y), clipped to the clip window: whole with Draw_Char when it lies inside, else the part inside with Draw_Clipped_Glyph, or nothing when no column of it is inside.
- <a id="get_current_font"></a>**`Get_Current_Font`**: Returns the current font, 0-7, as Set_Font recorded it (cur_font), for a control that draws its text in the font current when it was added, or to set the font again with other colours.
- <a id="get_font_color_set_0"></a>**`Get_Font_Color_Set_0`**: Returns the colour set (0-15) of the current font's current colours and colour block 0 (font_color_set_0), as Set_Font recorded it.
- <a id="get_font_color_set_1"></a>**`Get_Font_Color_Set_1`**: Returns the colour set (0-15) of the current font's colour block 1 (font_color_set_1), as Set_Font recorded it.
- <a id="get_font_color_set_2"></a>**`Get_Font_Color_Set_2`**: Returns the colour set (0-15) of the current font's colour block 2 (font_color_set_2), as Set_Font recorded it.
- <a id="copy_far_string_to_near_buffer"></a>**`Copy_Far_String_To_Near_Buffer`**: Copies the far string text into near_buffer at offset, as Draw_Far_String does before drawing.
- <a id="get_font_line_spacing"></a>**`Get_Font_Line_Spacing`**: Returns the gap between lines that Set_Font_Line_Spacing sets: the current font's line advance (44h) less its height (10h).
- <a id="trim_string"></a>**`Trim_String`**: Trims the string str (near, DS) in place: moves it left past its leading spaces and cuts off its last character if that is a space.
- <a id="draw_string_to_bitmap"></a>**`Draw_String_To_Bitmap`**: Draw_String into a bitmap: draws text (near, DS) at (x, y) in the current font with its style, not justified (Draw_Styled_String_To_Bitmap), into the bitmap at segment bitmap_seg: a spell's name and cost in the spell book, an item's name and powers in its popup, the credits' lines.
- <a id="draw_styled_string_to_bitmap"></a>**`Draw_Styled_String_To_Bitmap`**: Draw_Styled_String into the bitmap at segment bitmap_seg: draws the style's copies of text in text_shadow_color, then restores the colour block in use, and draws the text at (x, y), its colour codes obeyed, justified to width pixels unless width is 0, each with Draw_Unstyled_String_To_Bitmap.
- <a id="draw_unstyled_string_to_bitmap"></a>**`Draw_Unstyled_String_To_Bitmap`**: Draw_Unstyled_String into the bitmap at segment bitmap_seg: draws one copy of text (near, DS) at (x, y), without the font's style, a character at a time with Draw_Char_To_Bitmap (colour index 0 drawn).
- <a id="draw_string_right_to_bitmap"></a>**`Draw_String_Right_To_Bitmap`**: Draw_String_Right into a bitmap: draws text into the bitmap at segment bitmap_seg so that its last pixel column is x (Draw_String_To_Bitmap), as a spell's cost in the spell book.
- <a id="draw_string_centered_to_bitmap"></a>**`Draw_String_Centered_To_Bitmap`**: Draw_String_Centered into a bitmap: draws text into the bitmap at segment bitmap_seg centred on x (Draw_String_To_Bitmap), as a spell book page's title.
- <a id="draw_justified_string_to_bitmap"></a>**`Draw_Justified_String_To_Bitmap`**: Draw_Justified_String into a bitmap: draws text into the bitmap at segment bitmap_seg justified to width pixels (Draw_Styled_String_To_Bitmap), a negative width taken as 0 (not justified).
- <a id="draw_far_string_to_bitmap"></a>**`Draw_Far_String_To_Bitmap`**: Draw_Far_String into a bitmap: copies the far string text into near_buffer and draws it at (x, y) into the bitmap at segment bitmap_seg (Draw_String_To_Bitmap); its caller passes a record whose name comes first (an item, in its popup).
- <a id="draw_far_string_right_to_bitmap"></a>**`Draw_Far_String_Right_To_Bitmap`**: The right-aligned Draw_Far_String_To_Bitmap: draws the far string text into the bitmap at segment bitmap_seg ending at x (Draw_String_Right_To_Bitmap).
- <a id="draw_far_str_centered_to_bitmap"></a>**`Draw_Far_Str_Centered_To_Bitmap`**: The centred Draw_Far_String_To_Bitmap: draws the far string text into the bitmap at segment bitmap_seg centred on x (Draw_String_Centered_To_Bitmap).
- <a id="draw_far_str_justified_to_bitmap"></a>**`Draw_Far_Str_Justified_To_Bitmap`**: The justified Draw_Far_String_To_Bitmap: draws the far string text into the bitmap at segment bitmap_seg justified to width pixels (Draw_Justified_String_To_Bitmap).

## S0DE20.ASM

Text: picks the font and its colours, measures strings, and draws one character, to the screen in unchained 320x200 mode or to a bitmap in memory.

The fonts are FONTS.LBX entry 0, loaded at segment fonts_seg. Its first paragraphs hold the current font, which Set_Font fills in from the tables of all eight fonts after it: 00h-0Fh  the current colours: the DAC entry drawn for each of a glyph's 16 colour indices 10h      height in pixels 12h      style (shadow or outline, byte), 13h the colour block in use (byte) 14h-43h  colour blocks 0, 1 and 2, 16 bytes each, copied to 00h by the text's colour codes 44h      line advance (height + line gap), 46h line gap, 48h gap between characters 4Ah-A9h  widths of characters 20h-7Fh, a byte each AAh-169h offsets of their glyphs in the segment, a word each 16Ah, 17Ah, 18Ah  height, gap between characters and line gap of fonts 0-7, a word each 19Ah, 49Ah        widths (96 bytes) and glyph offsets (96 words) of fonts 0-7 A glyph is its columns from left to right, each a run of bytes from top to bottom: 00h-7Fh  (byte >> 4) pixels of colour index (byte & 0Fh) 81h-FFh  (byte & 7Fh) pixels left as they are 80h      end of the column color_sets_seg is the segment of the palette's 16 colour sets of 16 DAC entries each.

The screen routines address video memory a row at a time: row y of the page that draw_page_seg points at starts at segment draw_page_seg + y * 5 (VGA_ROW_BYTES / 16 paragraphs per row), and pixel x of it is at byte x / 4 in plane x mod 4.

- <a id="set_font"></a>**`Set_Font`**: Makes font (0-7) the current one, with its colour blocks 0-2 from colour sets color_set_0-2 (0-15; any other value, or a missing argument's garbage, becomes 0).
- <a id="draw_char"></a>**`Draw_Char`**: Draws character c of the current font on the page that draw_page_seg points at, its top left at (x, y), opaque: the glyph's colour index 0 is drawn too, in current colour 0.
- <a id="draw_char_transparent"></a>**`Draw_Char_Transparent`**: Draw_Char with a transparent background: draws character c of the current font on the page that draw_page_seg points at, its top left at (x, y), through VGA_Write_Glyph_Transparent, which leaves the pixels of the glyph's colour index 0 as they are.
- <a id="draw_char_to_bitmap"></a>**`Draw_Char_To_Bitmap`**: Draws character c of the current font into a bitmap in memory, not on the screen, its top left at (x, y).
- <a id="vga_write_glyph"></a>**`VGA_Write_Glyph`**: Writes a glyph to video memory in unchained mode, opaque: the pixels of colour index 0 are drawn in current colour 0 like the others.
- <a id="vga_write_glyph_transparent"></a>**`VGA_Write_Glyph_Transparent`**: VGA_Write_Glyph with a transparent background: writes a glyph to video memory in unchained mode, leaving the pixels of colour index 0 as they are.
- <a id="get_string_width"></a>**`Get_String_Width`**: Returns in AX the width in pixels of text in the current font: the widths of its characters 20h-7Dh plus the font's gap between each two.
- <a id="draw_clipped_glyph"></a>**`Draw_Clipped_Glyph`**: Draws part of a glyph of the current font on the page that draw_page_seg points at, for a character that the clip window cuts: of glyph [bp+0Ah] (the character less 20h), columns [bp+0Ch] to [bp+0Ch] + [bp+0Eh] - 1 and rows [bp+10h] to [bp+12h] - 1, with the first of them at (x [bp+6], y [bp+8]).
- <a id="vga_write_clipped_glyph"></a>**`VGA_Write_Clipped_Glyph`**: Writes part of a glyph to video memory in unchained mode: its next DX columns, and of each only rows AX to CX - 1.

## S0E3D0.C

- <a id="draw_wrapped_text"></a>**`Draw_Wrapped_Text`**: Draws text wrapped within width pixels from (x, y) (Wrap_Text), its lines aligned left (0), right (1), centred (2) or justified (3, the last line left), then clears the wrap boxes.
- <a id="unused_draw_clipped_wrapped_text"></a>**`Unused_Draw_Clipped_Wrapped_Text`**: Draws text wrapped as Draw_Wrapped_Text does, clipped to the clip window, its lines aligned left (0), right (1) or centred (2); it has no justified alignment.
- <a id="unused_add_marked_text_areas"></a>**`Unused_Add_Marked_Text_Areas`**: Lays text out as Draw_Wrapped_Text would draw it and adds a click area (Add_Set_Value_Area) over each span between a pair of 0x04 marks: picking the nth stores n in the int at address `variable`, and each makes Get_Input return the first area's index.
- <a id="wrap_text"></a>**`Wrap_Text`**: Wraps text into lines of the current font within width pixels from (x, y), around the wrap boxes, marking each wrap with 0x15; returns 0 with no lines if it runs past the screen's bottom.
- <a id="get_wrapped_text_height"></a>**`Get_Wrapped_Text_Height`**: Returns the height in pixels of text wrapped within width (0 if it has no lines).
- <a id="get_wrapped_text_width"></a>**`Get_Wrapped_Text_Width`**: Returns the width in pixels that text wrapped within width spans when its lines are aligned left (0), right (1), centred (2) or justified (3).
- <a id="clear_wrap_boxes"></a>**`Clear_Wrap_Boxes`**: Removes every box that Wrap_Text lays text out around.
- <a id="add_wrap_box"></a>**`Add_Wrap_Box`**: Adds a box (screen corners left, top, right, bottom) for Wrap_Text to lay text out around; up to 4 are kept and more are ignored.
- <a id="unused_add_picture_wrap_box"></a>**`Unused_Add_Picture_Wrap_Box`**: Adds, as Add_Wrap_Box does, a box for a picture drawn at (left, top), sized by the width and height at the start of the picture's segment.
- <a id="restore_wrapped_spaces"></a>**`Restore_Wrapped_Spaces`**: Turns the 0x15 line-break marks that Wrap_Text puts in place of the spaces where it wraps a text back into spaces.
- <a id="get_font_height"></a>**`Get_Font_Height`**: Returns the current font's height in pixels.
- <a id="unused_get_font_max_char_width"></a>**`Unused_Get_Font_Max_Char_Width`**: Returns the width of the current font's widest character (of its 0x60 characters from ' ' on) plus its character spacing.
- <a id="draw_wrapped_text_to_bitmap"></a>**`Draw_Wrapped_Text_To_Bitmap`**: Draws text wrapped as Draw_Wrapped_Text does into the bitmap at segment bitmap_seg, its lines aligned left (0), right (1), centred (2) or justified (3, the last line left).
- <a id="allocate_text_line_tables"></a>**`Allocate_Text_Line_Tables`**: Allocates the four tables in which Wrap_Text lays out a text's lines (left, right, top and start of each line), each 8 paragraphs (64 lines) of far space, and sets line_tables_allocated.

## S0F190.C

The palette: the shadow copy of the VGA DAC that the game draws with, its colour-remap tables, and colour cycling.

The shadow palette lives in segment palette_seg: 300h bytes of red, green, blue (0-63 each) for the 256 DAC entries, then one flag byte per entry, 1 where the entry has changed since the DAC was last loaded (palette_flags_seg = palette_seg + 30h addresses the flags from offset 0). Apply_Palette (0xF7E0) writes the flagged entries to the DAC during vertical retrace and clears the flags, so most routines here only change the shadow and flag what they changed. saved_palette_seg holds a saved copy of the 300h colour bytes.

- <a id="load_palette"></a>**`Load_Palette`**: Loads palette number palette (entry palette + 2 of FONTS.LBX) and copies its colours first..last (all 256 if first is -1) into the shadow palette, then flags that range for the DAC.
- <a id="build_shade_remap_table"></a>**`Build_Shade_Remap_Table`**: Builds colour-remap table 0 (remap_tables_seg), the shade Draw_Rectangle_Effect's mode 3 darkens with: each colour flagged in the shadow palette maps to the flagged entry nearest that colour shaded 50% toward black, and the table's other bytes stay as they were.
- <a id="build_remap_tables"></a>**`Build_Remap_Tables`**: Builds all 24 colour-remap tables for the loaded palette: table 0 the shade (50% black), tables 1-23 tinted by their specification in remap_specs_seg, 4 bytes each: red, green, blue, percent.
- <a id="build_remap_table_range"></a>**`Build_Remap_Table_Range`**: Builds colour-remap tables first..last (either order) as Build_Remap_Tables does.
- <a id="flag_palette_range"></a>**`Flag_Palette_Range`**: Flags shadow palette entries first..last as changed, so that Apply_Palette writes them to the DAC at the next retrace.
- <a id="unflag_palette_range"></a>**`Unflag_Palette_Range`**: Clears the changed flags of shadow palette entries first..last, so that Apply_Palette leaves those DAC entries as they are.
- <a id="unused_blacken_palette_range"></a>**`Unused_Blacken_Palette_Range`**: Sets shadow palette entries first..last to black (0, 0, 0) without flagging them for the DAC.
- <a id="unused_save_palette"></a>**`Unused_Save_Palette`**: Saves the shadow palette's colours (300h bytes, not the flags) in saved_palette_seg.
- <a id="unused_restore_palette"></a>**`Unused_Restore_Palette`**: Restores the shadow palette's colours from the copy Unused_Save_Palette saved and flags all 256 entries.
- <a id="unused_set_palette_colors"></a>**`Unused_Set_Palette_Colors`**: Copies count colours (3 bytes each: red, green, blue, 0-63) from colors into the shadow palette from entry first on, and flags those entries for the DAC.
- <a id="reset_color_cycle"></a>**`Reset_Color_Cycle`**: Restarts colour cycling: the next Cycle_Palette_Color starts from the first colour of its gradient.
- <a id="cycle_palette_color"></a>**`Cycle_Palette_Color`**: Sets DAC entry dac_entry, through the BIOS rather than the shadow palette, to the next colour of the gradient (r1, g1, b1)..(r2, g2, b2) (0-63 each), cycling back and forth step units per call.
- <a id="step_color_cycle"></a>**`Step_Color_Cycle`**: Moves color_cycle_pos by color_cycle_step toward the gradient's second end while color_cycle_dir is 0, back toward the first while it is 1, turning round just inside either end (one component's ends).
- <a id="unused_fill_palette_gradient"></a>**`Unused_Fill_Palette_Gradient`**: Fills count shadow palette entries from first on with the even gradient from (r1, g1, b1) to (r2, g2, b2) (0-63 each), both ends included, and flags them for the DAC.

## S0F7E0.ASM

The VGA palette: loading the shadow palette into the DAC, whole or faded toward black or a colour, colour cycling straight to the DAC, the colour-remap tables, and a picture's palette.

The shadow palette (S0F190.C) lives in segment palette_seg: DAC_BYTES bytes of red, green, blue (0-63 each) for the 256 DAC entries, then at PAL_FLAGS one flag byte per entry, nonzero where the entry has changed since the DAC was last loaded. The routines that write the DAC write only the flagged entries (the cycling ones a range) and then clear every flag.

- <a id="apply_palette"></a>**`Apply_Palette`**: Loads the shadow palette (palette_seg) into the DAC: writes each entry whose flag is set, at most PAL_RETRACE_ENTRIES of them after each start of a vertical retrace so that the change does not show as snow, then clears all 256 flags.
- <a id="apply_faded_palette"></a>**`Apply_Faded_Palette`**: Fades the DAC toward black: writes each flagged entry of the shadow palette (palette_seg) as its colour times (100 - percent) / 100, 128 entries per vertical retrace, and clears all the flags.
- <a id="apply_tinted_palette"></a>**`Apply_Tinted_Palette`**: Fades the DAC toward a colour: writes entries 1 to 255 of the shadow palette (palette_seg) as their colour times (100 - percent) / 100 plus red, green, blue times percent / 100, 128 entries per vertical retrace, and clears all the flags.
- <a id="apply_rotated_palette"></a>**`Apply_Rotated_Palette`**: Colour cycling: writes the shadow palette's (palette_seg) entries first to first + count - 1 to the DAC rotated up by step: the colour of entry first + i goes to DAC entry first + (i + step) mod count.
- <a id="apply_bounced_palette"></a>**`Apply_Bounced_Palette`**: Colour cycling back and forth, as Apply_Rotated_Palette cycles round (none of the three executables calls it): writes the shadow palette's (palette_seg) entries first to first + count - 1 to the DAC as a window step entries along the range played forward, then backward, then forward again: with k = i + step mod (2 * count), DAC entry first + i gets the colour of entry first + k for k < count, firs
- <a id="build_remap_table"></a>**`Build_Remap_Table`**: Builds colour-remap table `table` (0-23), the 256 bytes at segment remap_tables_seg + 16 * table, which maps each colour to the shadow palette's (palette_seg) entry nearest that colour faded percent of the way toward red, green, blue (0-63 each).
- <a id="load_picture_palette"></a>**`Load_Picture_Palette`**: Copies a picture's palette into the shadow palette (palette_seg) and flags the entries it sets, for Apply_Palette to load.

## S0FED0.C

Utilities of Simtex's engine library: the beep and the BIOS keyboard read, the random number generator and its seeding from the BIOS timer, case conversion, byte-block copies, fills and compares in near and far memory, bit arrays, a three-button dialog, and a zoom-in animation of a full screen together with the copy of the screen's planes it starts from.

- <a id="beep"></a>**`Beep`**: Beeps the PC speaker by writing the bell character through the BIOS teletype, on page 0.
- <a id="read_key"></a>**`Read_Key`**: Waits for a keystroke and returns it from the BIOS: the scan code in the high byte, the character in the low (0 for a key such as a cursor key).
- <a id="short_pause"></a>**`Short_Pause`**: Pauses briefly, about 0.2 seconds, from a fresh mark of the timer; nothing in the game calls it.
- <a id="clear_both_pages"></a>**`Clear_Both_Pages`**: Clears the whole 320x200 screen to colour 0 on the shown page and on the back page, where drawing is left.
- <a id="set_random_seed"></a>**`Set_Random_Seed`**: Sets the random number generator's state random_seed to seed, so that a run of rolls can be repeated.
- <a id="get_random_seed"></a>**`Get_Random_Seed`**: Returns the random number generator's state random_seed, to be restored later with Set_Random_Seed.
- <a id="seed_random_from_timer"></a>**`Seed_Random_From_Timer`**: Seeds the random number generator: random_seed = the BIOS timer's tick count (ticks since midnight, 18.2 a second), read from the BIOS data area.
- <a id="roll_die"></a>**`Roll_Die`**: Rolls a die of faces sides: returns a random number from 1 to faces, and stops the game with "RND no 0's" if faces is 0.
- <a id="string_to_upper"></a>**`String_To_Upper`**: Upper-cases the string str in place, ASCII letters only.
- <a id="string_to_lower"></a>**`String_To_Lower`**: Lower-cases the string str in place, ASCII letters only.
- <a id="near_copy"></a>**`Near_Copy`**: Copies n bytes from src to dst in DS, forward, so an overlapping copy is safe only with dst below src.
- <a id="near_min_bytes"></a>**`Near_Min_Bytes`**: dst[i] = min(dst[i], src[i]), unsigned, for n bytes in DS.
- <a id="near_clear"></a>**`Near_Clear`**: Clears n bytes at dst in DS.
- <a id="near_fill"></a>**`Near_Fill`**: Fills n bytes at dst in DS with value's low byte.
- <a id="near_delete_record"></a>**`Near_Delete_Record`**: Deletes record idx of the count records of record_size bytes in table (in DS): moves the records after it up one and clears the last.
- <a id="far_delete_record"></a>**`Far_Delete_Record`**: Deletes record idx of the count records of record_size bytes in the far table (segment 0 means DS), moving the records after it up one; the last stays as it was.
- <a id="far_min_bytes"></a>**`Far_Min_Bytes`**: Near_Min_Bytes for far pointers: dst[i] = min(dst[i], src[i]), unsigned, for n bytes; a segment of 0 in either pointer means DS.
- <a id="far_clear"></a>**`Far_Clear`**: Clears n bytes at the far pointer dst (segment 0 means DS).
- <a id="far_fill"></a>**`Far_Fill`**: Fills n bytes at the far pointer dst (segment 0 means DS) with value's low byte.
- <a id="swap_ints"></a>**`Swap_Ints`**: Swaps the integers *a and *b, as when ordering two corners of a rectangle.
- <a id="near_swap"></a>**`Near_Swap`**: Swaps n bytes (at least 1) between a and b in DS, as two neighbouring records of a list.
- <a id="far_copy"></a>**`Far_Copy`**: Copies n bytes from the far pointer src to the far pointer dst (segment 0 in either means DS), by words when n is even.
- <a id="far_test_bit"></a>**`Far_Test_Bit`**: Returns 1 if bit number bit of the far bit array bits is set (mask bit_masks[bit & 7] of byte bit >> 3), else 0: a city known to a wizard, a road connection, a lair flag, a square in sight or in a city's area.
- <a id="far_set_bit"></a>**`Far_Set_Bit`**: Sets bit number bit of the far bit array bits (mask bit_masks[bit & 7] of byte bit >> 3): a city known to a wizard, a road connection, a lair flag, a square in sight or in a city's area.
- <a id="far_clear_bit"></a>**`Far_Clear_Bit`**: Clears bit number bit_number of the far bit array bits: a square no longer in sight.
- <a id="near_test_bit"></a>**`Near_Test_Bit`**: Returns 1 if bit number bit of the near bit array bits is set (bit bit & 7 of byte bit >> 3), else 0.
- <a id="near_set_bit"></a>**`Near_Set_Bit`**: Sets bit number bit of the near bit array bits (bit bit & 7 of byte bit >> 3).
- <a id="near_toggle_bit"></a>**`Near_Toggle_Bit`**: Toggles bit number bit of the near bit array bits (bit bit & 7 of byte bit >> 3).
- <a id="set_dialog_style"></a>**`Set_Dialog_Style`**: Sets the look of Three_Button_Dialog's dialog: the boxes' colour, its font and the colour set given to Set_Font; nothing in the game calls it. unused_setting goes to g_785C, which nothing reads.
- <a id="three_button_dialog"></a>**`Three_Button_Dialog`**: Shows a dialog of up to three buttons, labelled label1 to label3 (an empty label leaves its button out), under a boxed title on a cleared screen; nothing in the game calls it.
- <a id="zoom_to_back_page"></a>**`Zoom_To_Back_Page`**: Shows the screen drawn on the back page by zooming it in from (x, y) to full size over steps frames of one tick each; the picture is built in free memory one paragraph after work_seg.
- <a id="copy_screen_to_bitmap"></a>**`Copy_Screen_To_Bitmap`**: Copies the whole planar (unchained) 320x200 screen being drawn, at draw_page_seg, to the segment dest as a bitmap's 64000 pixels, column by column: each column's 200 pixels from top to bottom, then the next column to the right.

## S10E60.C

- <a id="debug_quit_with_memory_report"></a>**`Debug_Quit_With_Memory_Report`**: debug key (0x91 at the input loops): leaves the game with the memory report (Quit_With_Memory_Report).
- <a id="save_screen_dump"></a>**`Save_Screen_Dump`**: debug key (0x92 at the input loops): saves the shown screen and its palette as a one-frame FLI animation in the first free SCRDMP00.FLI, SCRDMP01.FLI, ...
- <a id="read_palette_quarter"></a>**`Read_Palette_Quarter`**: reads palette colours quarter * 64 to quarter * 64 + 63 (quarter 0-3) from the VGA DAC through the BIOS into buffer, a DS offset, as 192 bytes of red, green, blue (0-63 each).
- <a id="read_screen_row"></a>**`Read_Screen_Row`**: reads pixel row (0-199) of the planar (unchained) screen at draw_page_seg into buffer, a DS offset, as 320 bytes left to right.
- <a id="disable_debug"></a>**`Disable_Debug`**: turns debug mode off, as WIZARDS.EXE and MAGIC.EXE do at startup: no debug keys (memory report, screen dump, control outlines), no debug output, no fixed random seed.
- <a id="is_debug_disabled"></a>**`Is_Debug_Disabled`**: returns 1 while debug mode is off (Disable_Debug), else 0.
- <a id="copy_screen_rectangle_to_bitmap"></a>**`Copy_Screen_Rectangle_To_Bitmap`**: copies the rectangle (left, top)-(right, bottom) of the back page into a new bitmap at segment bitmap, its pixels in the paragraph after the bitmap's header.
- <a id="read_screen_rectangle"></a>**`Read_Screen_Rectangle`**: copies the rectangle (left, top)-(right, bottom) of the planar screen at draw_page_seg to dest:0 (a segment), column by column, top to bottom: a picture's pixel layout.

## S113F0.ASM

Draws a frame of the EMM animation (Draw_EMM_Animation, S13120.C), a picture whose data is held in expanded memory, whole onto the planar (unchained 256-colour) screen page at segment draw_page_seg: Draw_EMM_Animation_Frame  maps the frame into the EMS page frame and draws it column by column, one VGA plane per column Map_Next_EMM_Frame_Page  maps the frame's next 16K page, sliding the window on through the frame Draw_EMM_Animation_Remap_Frame  draws a frame with remap colours, which recolour the screen under them S12A60.ASM holds similar decoders.

A frame, as these routines read it: one byte they skip, then for each column of the picture either PIC_EMPTY_COLUMN alone, or a big-endian word (bit 15 set if the column is repeat-coded, bits 0-14 the number of bytes that follow for the column) and runs of [n] [rows to skip] [n bytes of pixels]. In a repeat-coded column a pixel byte of PIC_REPEAT or more stands for (byte AND 1Fh) + 1 copies of the byte after it, and the two bytes count in n.

- <a id="draw_emm_animation_frame"></a>**`Draw_EMM_Animation_Frame`**: Draws frame `frame` (from 0) of the EMM picture whose header is at segment pic, whole and unclipped, with its top left at (x, y) on the page at draw_page_seg; Draw_EMM_Animation draws the EMM animation with it.
- <a id="map_next_emm_frame_page"></a>**`Map_Next_EMM_Frame_Page`**: Maps the frame's next 16K page: logical pages frame_page + 1 and + 2 of frame_handle into physical pages 0 and 1, and moves SI, the next byte to decode, 16K back so that it points at the same byte.
- <a id="draw_emm_animation_remap_frame"></a>**`Draw_EMM_Animation_Remap_Frame`**: Draws the frame Draw_EMM_Animation_Frame has mapped (SI: its offset in the page frame) at (x, y) as Draw_EMM_Animation_Frame does, except that a colour of PIC_REMAP or more is a shade, which recolours the pixel under it.

## S12770.ASM

Screen pages of the unchained 320x200 mode: which page drawing goes to, the page flip, and whole-page copies between pages through the VGA's latches, four pixels per byte moved.

Video memory holds four 16 KB pages per plane (HARDWARE.INC: VGA_PAGE_PARAS). Pages 0 and 1 are the screens: shown_page is the one shown, the other the back page. Pages 2 (A800h) and 3 (AC00h) are off-screen stores. draw_page_seg is the segment the drawing routines write to.

- <a id="set_draw_to_shown_page"></a>**`Set_Draw_To_Shown_Page`**: Points drawing at the page being shown: draw_page_seg = segment of page shown_page, so that what is drawn appears at once.
- <a id="set_draw_to_back_page"></a>**`Set_Draw_To_Back_Page`**: Points drawing at the back page: draw_page_seg = segment of page 1 - shown_page, the one not shown.
- <a id="get_draw_page"></a>**`Get_Draw_Page`**: Returns in AX the screen page drawing goes to: 0 if draw_page_seg is page 0's segment, else 1.
- <a id="flip_screen_pages"></a>**`Flip_Screen_Pages`**: Flips the screen pages: shows the back page (shown_page = 1 - shown_page), waits for the vertical retrace, at whose start the CRT controller takes up the new start address, and then points drawing at the page now hidden (Set_Draw_To_Back_Page).
- <a id="copy_shown_page_to_back_page"></a>**`Copy_Shown_Page_To_Back_Page`**: Copies the shown page to the back page: while a mouse cursor is shown, a slice at a time that keeps the cursor moving and out of the copy (Copy_Shown_Page_In_Slices), else in one move (Copy_Shown_Page_In_One_Move).
- <a id="copy_shown_page_in_slices"></a>**`Copy_Shown_Page_In_Slices`**: Copies the shown page to the back page through the latches, in four slices of 50 rows, while a mouse cursor is shown.
- <a id="copy_shown_page_in_one_move"></a>**`Copy_Shown_Page_In_One_Move`**: Copies the shown page to the back page in one move through the latches, four pixels per byte, with the mouse handler's cursor redraw held off, since it would change the VGA's registers in mid-copy.
- <a id="save_back_page_to_page_2"></a>**`Save_Back_Page_To_Page_2`**: Stores the back page in page 2 (A800h), off screen: a whole-screen copy through the latches, four pixels per byte.
- <a id="restore_back_page_from_page_2"></a>**`Restore_Back_Page_From_Page_2`**: Restores the back page from page 2 (A800h), where Save_Back_Page_To_Page_2 stored it: a whole-screen copy through the latches, four pixels per byte.
- <a id="save_back_page_to_page_3"></a>**`Save_Back_Page_To_Page_3`**: Stores the back page in page 3 (AC00h), off screen: a whole-screen copy through the latches, four pixels per byte.
- <a id="restore_back_page_from_page_3"></a>**`Restore_Back_Page_From_Page_3`**: Restores the back page from page 3 (AC00h), where Save_Back_Page_To_Page_3 stored it: a whole-screen copy through the latches, four pixels per byte.
- <a id="copy_planar_image_to_draw_page"></a>**`Copy_Planar_Image_To_Draw_Page`**: Copies a full-screen image held plane by plane in ordinary memory, at src_seg:0 ([bp+6]), to the page draw_page_seg: 16000 bytes for plane 0, then plane 1, 2 and 3, 64000 bytes in all.

## S12A60.ASM

Picture drawing without clipping: one frame of a picture, whole, onto the off-screen page of the unchained 256-colour screen, column by column, one VGA plane per column. Draw_Picture (S13120.C) calls these to draw an animation's next frame: Draw_Unclipped_Frame and Draw_Unclipped_Remap_Frame for a picture in conventional memory, Draw_Unclipped_EMM_Frame (with Draw_Unclipped_EMM_Remap_Frame and Advance_Unclipped_EMM_Pages) for one in expanded memory, read through the EMS page frame. Draw_Unclipped_Remap_Frame and Draw_Unclipped_EMM_Remap_Frame also draw colours E8h-FFh as remaps of the pixels beneath (shadows, tints). S16440.ASM and S16970.ASM hold the clipping versions of the same loops.

A frame is a run of columns, left to right. A column is either the one byte PIC_EMPTY_COLUMN (nothing to draw), or a big-endian word, bit 15 set if the column uses repeat codes and bits 0-14 the number of bytes that follow, then runs to the end of those bytes. A run is a byte count, a byte gap and count bytes of pixels: skip gap rows down (left transparent), then draw. In a column with repeat codes, a pixel byte PIC_REPEAT or more means: draw the byte after it (code AND 1Fh) + 1 rows down, and the run's count counts bytes, not rows.

- <a id="draw_unclipped_frame"></a>**`Draw_Unclipped_Frame`**: Draws a frame of a picture in conventional memory, whole and unclipped, with its top left at (x, y) on the page at draw_page_seg: width columns, the frame's first column at frame_seg:frame_off.
- <a id="draw_unclipped_remap_frame"></a>**`Draw_Unclipped_Remap_Frame`**: Draws a frame with remap colours as Draw_Unclipped_Frame draws one without, with the same arguments: a pixel of colour PIC_REMAP (E8h) or more recolours the pixel beneath through remap table (colour - E8h), at segment remap_tables_seg + 16 * that number.
- <a id="draw_unclipped_emm_frame"></a>**`Draw_Unclipped_EMM_Frame`**: Draws frame frame ([bp+0Ch]) of a picture in EMS, whose header in conventional memory is at segment header ([bp+0Ah]), whole, at screen column x ([bp+6]), row y ([bp+8]) of the page at segment draw_page_seg.
- <a id="advance_unclipped_emm_pages"></a>**`Advance_Unclipped_EMM_Pages`**: Moves the EMS mapping of Draw_Unclipped_EMM_Frame and Draw_Unclipped_EMM_Remap_Frame on by three pages, for a column that starts past the third page of the page frame: maps logical pages cs_ems_page + 3 to + 6 of handle cs_ems_handle into physical pages 0 to 3, records the new first page in cs_ems_page, and moves SI, the offset in the page frame (C000h or more), back by three pages.
- <a id="draw_unclipped_emm_remap_frame"></a>**`Draw_Unclipped_EMM_Remap_Frame`**: Draws a whole frame whose first column is at DS:SI, which Draw_Unclipped_EMM_Frame has mapped into the EMS page frame, as Draw_Unclipped_Remap_Frame does: at screen column x ([bp+6]), row y ([bp+8]) of the page at segment draw_page_seg, cs_pic_width columns, a colour PIC_REMAP (E8h) or more recolouring the pixel already on the page through colour-remap table (colour - E8h) at segment remap_tables_

## S13120.C

Pictures and bitmaps. Both are held at the start of a paragraph and named by their segment. A bitmap (S16F90.ASM) is a 16-byte header (word 0 width, word 2 height, byte 8 nonzero if colours E8h and up are remaps) and then its pixels column by column from offset 10h, each column height bytes from the top: so segment + 1 addresses the first pixel at offset 0. Colour 0 is transparent. A picture (S12A60.ASM) has the same words 0 and 2, then word 4 the frame to draw next, word 6 the number of frames, word 8 the frame to loop back to, byte 0Ah its EMS handle (0 if it is in conventional memory), byte 0Bh and word 0Ch where its data starts in EMS, word 0Eh nonzero if it carries a palette, byte 10h 0 if each frame only draws its changes over the one before, byte 11h nonzero if its frames use remap colours, and from 12h a dword per frame: the frame's offset from the picture's start, its columns starting one byte after it.

Of these routines only Draw_Picture_To_Bitmap works the hardware itself: it calls the EMS driver to map a picture's page into the EMS page frame (segment emm_page_frame). Draw_EMM_Animation and Load_EMM_Animation_Data reach DOS and EMS through other routines' calls. The rest are the game's own logic on pictures in memory; their inline assembly works on bitmaps in conventional memory, with no port or interrupt.

The routines are far and take their arguments in C order on the stack: after push bp; mov bp, sp the first is at [bp+6], the next at [bp+8] and so on (a long takes two words). Each returns its value, if any, in AX and may change AX, BX, CX, DX, ES and the flags, as Borland's convention allows; it keeps SI, DI, DS and BP (Borland saves SI and DI where the routine or its inline assembly uses them).

- <a id="copy_bitmap"></a>**`Copy_Bitmap`**: copies bitmap source, its header and all its pixels, over bitmap dest.
- <a id="create_blank_bitmap"></a>**`Create_Blank_Bitmap`**: makes the space at segment bitmap a blank bitmap of width by height, all colour 0 (header words 4, 6 and 8 DE0Ah, 0, 0, so no remap flag).
- <a id="shear_bitmap_columns"></a>**`Shear_Bitmap_Columns`**: moves each column of bitmap from x1 to x2 down by an offset stepped evenly from y1 at x1 to y2 at x2 (up where it is negative), filling what it uncovers with colour 0.
- <a id="shift_bitmap_columns"></a>**`Shift_Bitmap_Columns`**: moves each column x of bitmap down by offsets[x] pixels (up where it is negative), filling what it uncovers with colour 0.
- <a id="shift_bitmap_rows"></a>**`Shift_Bitmap_Rows`**: moves each row y of bitmap right by offsets[y] pixels (left where it is negative), filling what it uncovers with colour 0.
- <a id="create_filled_bitmap"></a>**`Create_Filled_Bitmap`**: as Create_Blank_Bitmap, makes the space at segment bitmap a bitmap of width by height, but fills its pixels with color instead of 0.
- <a id="unused_add_bitmap_rect_color"></a>**`Unused_Add_Bitmap_Rect_Color`**: adds amount to the colour of each pixel of bitmap in the rectangle from (left, top) to (right, bottom) inclusive, wrapping at 256.
- <a id="unused_replace_bitmap_rect_color"></a>**`Unused_Replace_Bitmap_Rect_Color`**: recolours to new_color each pixel of old_color of bitmap in the rectangle from (left, top) to (right, bottom) inclusive.
- <a id="silhouette_bitmap"></a>**`Silhouette_Bitmap`**: recolours every solid (nonzero) pixel of bitmap to color, leaving its silhouette; the callers pass remap colour E9h, which recolours what lies under it, to show an invisible unit's figure as a see-through shape.
- <a id="load_picture_base_palette"></a>**`Load_Picture_Base_Palette`**: loads picture's own palette, the colours of its frame 0, if it carries one.
- <a id="draw_picture"></a>**`Draw_Picture`**: draws picture's next frame, unclipped, with its top left corner at screen (x, y) of the draw page, loading its palette first if it carries one, and moves the picture on a frame.
- <a id="draw_clipped_picture"></a>**`Draw_Clipped_Picture`**: as Draw_Picture, draws picture's next frame at screen (x, y), but clipped to the window clip_left, clip_top to clip_right, clip_bottom; returns 0, drawing nothing and not moving the frame on, when the picture lies wholly outside it (no value otherwise).
- <a id="draw_picture_to_bitmap"></a>**`Draw_Picture_To_Bitmap`**: draws picture's next frame into bitmap instead of onto the screen, decoding the frames before it too when each only draws its changes, and moves the picture on a frame.
- <a id="set_picture_frame"></a>**`Set_Picture_Frame`**: sets the frame picture draws next (bit 15 of frame ignored); a frame past the last wraps round into the loop from the loop frame to the last.
- <a id="reset_picture_frame"></a>**`Reset_Picture_Frame`**: rewinds picture to draw its frame 0 next.
- <a id="get_picture_frame"></a>**`Get_Picture_Frame`**: returns the frame picture draws next, from 0.
- <a id="get_picture_frame_count"></a>**`Get_Picture_Frame_Count`**: returns picture's number of frames.
- <a id="get_bitmap_width"></a>**`Get_Bitmap_Width`**: returns the width of bitmap, or of a picture's frames.
- <a id="get_bitmap_height"></a>**`Get_Bitmap_Height`**: returns the height of bitmap, or of a picture's frames.
- <a id="draw_rotated_bitmap"></a>**`Draw_Rotated_Bitmap`**: draws bitmap turned by angle degrees about its centre, its unturned top left corner at screen (x, y); the defeat scene spins the losing wizard's portrait with it.
- <a id="draw_bitmap_quad"></a>**`Draw_Bitmap_Quad`**: draws bitmap mapped onto the four-sided shape with corners (x1, y1) to (x4, y4), clockwise from the bitmap's top left, in up to three vertical strips (Draw_Quad_Strip, or Draw_Quad_Remap_Strip for a remap bitmap), clipped to columns clip_left to clip_right but not to rows.
- <a id="draw_bitmap_along_line"></a>**`Draw_Bitmap_Along_Line`**: draws bitmap stretched along the line from (x1, y1) to (x2, y2), its height across the line and centred on it (Draw_Bitmap_Quad), x scaled by 12/10 for the screen's aspect.
- <a id="rotate_box_corners"></a>**`Rotate_Box_Corners`**: turns the corners of a width by height box, its top left at (*x1, *y1), by angle degrees about its centre, x scaled by 12/10 and y by 22/25 for the screen's aspect; returns the corners clockwise from the top left in *x1, *y1 to *x4, *y4.
- <a id="draw_bitmap"></a>**`Draw_Bitmap`**: draws bitmap whole, unclipped, with its top left at screen column x, row y of the page at draw_page_seg (Draw_Bitmap_Part).
- <a id="draw_bitmap_clipped"></a>**`Draw_Bitmap_Clipped`**: draws bitmap with its top left at screen column x, row y of the page at draw_page_seg, clipped to the window clip_left, clip_top to clip_right, clip_bottom (Draw_Bitmap_Part).
- <a id="draw_bitmap_to_bitmap"></a>**`Draw_Bitmap_To_Bitmap`**: draws bitmap src onto bitmap dst, colour 0 transparent, with src's top left at column x, row y of dst, clipped to dst (Copy_Bitmap_Part).
- <a id="mask_bitmap"></a>**`Mask_Bitmap`**: masks bitmap dst by bitmap mask placed at column x, row y of dst, clipped as Draw_Bitmap_To_Bitmap clips: clears (to 0) each pixel of dst under a transparent pixel of mask (Mask_Bitmap_Columns).
- <a id="clear_bitmap_color_range"></a>**`Clear_Bitmap_Color_Range`**: makes transparent (0) every pixel of bitmap whose colour lies in first_color to last_color inclusive.
- <a id="clear_bitmap_outside_rectangle"></a>**`Clear_Bitmap_Outside_Rectangle`**: clears (to 0) every pixel of bitmap outside the rectangle from (left, top) to (right, bottom) inclusive, clipped to the bitmap.
- <a id="clear_bitmap_rectangle"></a>**`Clear_Bitmap_Rectangle`**: clears (to 0) the pixels of bitmap inside the rectangle from (left, top) to (right, bottom) inclusive, clipped to the bitmap.
- <a id="recolor_bitmap_by_brightness"></a>**`Recolor_Bitmap_By_Brightness`**: recolours bitmap by brightness into all num_steps colours of the table colors, darkest to brightest (Recolor_Bitmap_Brightness_Steps with every step).
- <a id="recolor_bitmap_brightness_range"></a>**`Recolor_Bitmap_Brightness_Range`**: as Recolor_Bitmap_By_Brightness, but recolours only the colours in brightness steps first_step to last_step, clamped to 0 to num_steps - 1.
- <a id="recolor_bitmap_brightness_steps"></a>**`Recolor_Bitmap_Brightness_Steps`**: divides the brightness of the colours bitmap uses (Get_Bitmap_Color_Brightness), from the least to the greatest, into num_steps steps and recolours (Replace_Bitmap_Color) each colour in steps first_step to last_step to colors[its step]; all to colors[0] if they are equally bright.
- <a id="scale_bitmap"></a>**`Scale_Bitmap`**: scales bitmap in place to x_percent of its width and y_percent of its height, enlarging (Enlarge_Bitmap) and then shrinking (Shrink_Bitmap) as each needs; blanks it instead (Create_Blank_Bitmap) if either would come to less than one pixel.
- <a id="open_emm_animation"></a>**`Open_EMM_Animation`**: opens the animation in entry entry of LBX file lbx_name to play from EMS: loads its header and frame table (its first 3FACh bytes) into EMS handle vga_file_handle from page 0, and copies its header to emm_animation_seg, pointed at that EMS data.
- <a id="draw_emm_animation"></a>**`Draw_EMM_Animation`**: draws the next frame of the animation Open_EMM_Animation opened at (0, 0), loading its palette first if it carries one, and moves the animation on a frame.
- <a id="load_emm_animation_data"></a>**`Load_EMM_Animation_Data`**: reads up to max_size bytes, from offset skip on, of the animation Open_EMM_Animation opened into EMS handle vga_file_handle, 16K page by page from first_page.
- <a id="get_emm_animation_frame"></a>**`Get_EMM_Animation_Frame`**: returns the frame the EMS animation that Open_EMM_Animation opened draws next (word 4 of its header at emm_animation_seg).
- <a id="set_emm_animation_frame"></a>**`Set_EMM_Animation_Frame`**: sets the frame the EMS animation that Open_EMM_Animation opened draws next (word 4 of its header at emm_animation_seg).
- <a id="get_picture_full_frames_flag"></a>**`Get_Picture_Full_Frames_Flag`**: returns picture's byte 10h: nonzero if each frame is drawn whole, 0 if it only draws its changes over the one before.
- <a id="set_bitmap_remap_flag"></a>**`Set_Bitmap_Remap_Flag`**: sets bitmap's remap flag (byte 8), so that its colours E8h and up draw as remaps of the pixels beneath.
- <a id="outline_bitmap"></a>**`Outline_Bitmap`**: outlines bitmap in color: every transparent (0) pixel next to a solid one, above or below it in its column and then left or right of it in its row, becomes color.
- <a id="outline_bitmap_skip_remaps"></a>**`Outline_Bitmap_Skip_Remaps`**: as Outline_Bitmap, outlines bitmap in color, but pixels above DFh (repeat codes and remap colours) also count as transparent: they make no outline, and one next to a solid pixel becomes color.
- <a id="replace_bitmap_color_scattered"></a>**`Replace_Bitmap_Color_Scattered`**: recolours every pixel of color in bitmap with a colour of the 8-byte table colors, the index moving on by 0, 1, 2, ... 7, 0, ...
- <a id="unused_draw_rectangle_to_bitmap"></a>**`Unused_Draw_Rectangle_To_Bitmap`**: draws the outline of a box_width by box_height rectangle with its top left at (left, top) in color into bitmap, skipping pixels outside it and on its row 0 and column 0.
- <a id="get_bitmap_solid_bounds"></a>**`Get_Bitmap_Solid_Bounds`**: finds the smallest rectangle holding every solid (nonzero) pixel of bitmap, its left column, top row, width and height; callers place a picture drawn into a bitmap by it (a new building, a battle unit's figure, a help entry's picture, the wizard losing to Spell of Mastery).

## S16440.ASM

Picture drawing: one frame of a picture, already clipped, onto the off-screen page of the unchained 256-colour screen (Set_Graphics_Mode's mode), column by column, one plane per column. Draw_Clipped_Remap_Frame also draws colours E8h-FFh as remaps of the pixels beneath (shadows, tints).

A frame is a run of columns, left to right. A column is either the one byte FFh (nothing to draw), or a big-endian word, bit 15 set if the column uses repeat codes and bits 0-14 the number of bytes that follow, then runs to the end of those bytes. A run is a byte count, a byte gap and count bytes of pixels: skip gap rows down (left transparent), then draw. In a column with repeat codes, a pixel byte E0h-FFh means: draw the byte after it (code AND 1Fh) + 1 rows down, and the run's count counts bytes, not rows.

- <a id="draw_clipped_frame"></a>**`Draw_Clipped_Frame`**: Draws the clipped part of a picture's frame (format above), held in conventional memory and without remap colours, at screen column x ([bp+6]), row y ([bp+8]) of the page at segment draw_page_seg: width ([bp+0Ah]) columns of height ([bp+0Ch]) rows, starting skip_columns ([bp+0Eh]) columns and skip_rows ([bp+10h]) rows into the frame, which lies at frame_seg:frame_off ([bp+14h]:[bp+12h]).
- <a id="draw_clipped_remap_frame"></a>**`Draw_Clipped_Remap_Frame`**: Draws a clipped frame of a picture with remap colours, as Draw_Clipped_Frame draws one without, with the same arguments ([bp+6] to [bp+14h]).

## S16970.ASM

Picture drawing from expanded memory: one frame of a picture kept in EMS, already clipped, onto the off-screen page of the unchained 256-colour screen, column by column, one plane per column. The frame format and the drawing loops are those of S16440.ASM (Draw_Clipped_Frame and Draw_Clipped_Remap_Frame), which draw a picture in conventional memory; these read the frame through the EMS page frame (segment emm_page_frame) instead, mapping four 16K pages of the picture at a time.

A picture in EMS has a header in conventional memory whose byte 0Ah is its EMS handle, byte 0Bh the logical page it starts in and word 0Ch its offset in that page. In EMS, the picture's own header holds at 11h a byte, nonzero if its frames use remap colours, and at 12h a table of dword offsets of its frames from the picture's start; a frame's columns start one byte after its offset.

- <a id="draw_clipped_emm_frame"></a>**`Draw_Clipped_EMM_Frame`**: Draws frame frame ([bp+14h]) of a picture in EMS, whose header in conventional memory is at segment header ([bp+12h]), at screen column x ([bp+6]), row y ([bp+8]) of the page at segment draw_page_seg: width ([bp+0Ah]) columns of height ([bp+0Ch]) rows, starting skip_columns ([bp+0Eh]) columns and skip_rows ([bp+10h]) rows into the frame.
- <a id="advance_clipped_emm_pages"></a>**`Advance_Clipped_EMM_Pages`**: Moves Draw_Clipped_EMM_Frame's EMS mapping on by three pages, for a column that starts past the third page of the page frame: maps logical pages cs_ems_page + 3 to + 6 of handle cs_ems_handle, and moves SI, the offset in the page frame (C000h or more), back by three pages.
- <a id="draw_clipped_emm_remap_frame"></a>**`Draw_Clipped_EMM_Remap_Frame`**: Draws a clipped frame of a picture in EMM that has remap colours, as Draw_Clipped_Remap_Frame does.

## S16F90.ASM

Bitmaps: decoding a picture's frames into a bitmap in memory (Prepare_Frame_Bitmap, Decode_Frame_To_Bitmap, and Decode_EMM_Frame_To_Bitmap with Map_Next_EMM_Frame_Pages for a picture in EMS), drawing a bitmap onto the off-screen page of the unchained 256-colour screen (Draw_Bitmap_Part, Draw_Remap_Bitmap_Part), and work on bitmaps in memory: copy and mask one onto another, mirror, recolour, clear (Far_Zero_Bytes), shrink and enlarge (Shrink_Bitmap, Enlarge_Bitmap), dissolve (Dissolve_Bitmap), and grey out or tint by brightness (Greyscale_Bitmap, Tint_Bitmap and its unused copy Tint_Bitmap_Copy); and Random_Number, a random number generator.

A bitmap is a header paragraph, then its pixels column by column from offset BMP_PIXELS, each column height bytes top to bottom. Colour 0 is transparent. Frames (the format S12A60.ASM describes) decode into a bitmap column by column: a gap moves down the column, leaving the bitmap's pixels there as they were.

- <a id="prepare_frame_bitmap"></a>**`Prepare_Frame_Bitmap`**: Makes a blank bitmap the size of picture pic, ready for its frame to be decoded into it.
- <a id="decode_frame_to_bitmap"></a>**`Decode_Frame_To_Bitmap`**: Decodes a frame of a picture in conventional memory over the pixels of a bitmap.
- <a id="decode_emm_frame_to_bitmap"></a>**`Decode_EMM_Frame_To_Bitmap`**: Decodes a frame of a picture held in EMM (expanded memory) over the pixels of a bitmap.
- <a id="map_next_emm_frame_pages"></a>**`Map_Next_EMM_Frame_Pages`**: Maps the next EMM pages of the picture Decode_EMM_Frame_To_Bitmap is decoding, once its columns pass the third page.
- <a id="draw_bitmap_part"></a>**`Draw_Bitmap_Part`**: Draws part of a bitmap (all of it, or the part a window clips it to) onto the drawing page.
- <a id="draw_remap_bitmap_part"></a>**`Draw_Remap_Bitmap_Part`**: Draws part of a bitmap whose colours E8h and up recolour, through a remap table, what is already on the page; Draw_Bitmap_Part's path for a bitmap with the remap flag.
- <a id="copy_bitmap_part"></a>**`Copy_Bitmap_Part`**: Copies the solid (nonzero) pixels of part of one bitmap onto another.
- <a id="flip_bitmap_horizontally"></a>**`Flip_Bitmap_Horizontally`**: Flips a bitmap left to right in place.
- <a id="replace_bitmap_color"></a>**`Replace_Bitmap_Color`**: Recolours a bitmap: every pixel of colour from becomes colour to, as for a wizard's banner.
- <a id="get_bitmap_color_brightness"></a>**`Get_Bitmap_Color_Brightness`**: Gets the brightness of each colour a bitmap uses, into a 256-byte table (FFh: not used).
- <a id="mask_bitmap_columns"></a>**`Mask_Bitmap_Columns`**: Masks part of bitmap dst by bitmap src: makes transparent each pixel of dst under a transparent pixel of src.
- <a id="far_zero_bytes"></a>**`Far_Zero_Bytes`**: Sets count bytes at seg:off to 0 (transparent, in a bitmap).
- <a id="shrink_bitmap"></a>**`Shrink_Bitmap`**: Shrinks a bitmap in place to x_percent of its width and y_percent of its height (1 to 100).
- <a id="enlarge_bitmap"></a>**`Enlarge_Bitmap`**: Enlarges a bitmap in place to x_percent of its width and y_percent of its height (100 or more).
- <a id="dissolve_bitmap"></a>**`Dissolve_Bitmap`**: Dissolves a bitmap, keeping about percent of its pixels in a random pattern and clearing the rest: the callers fade a picture in or out by it, such as a new building in the city view.
- <a id="greyscale_bitmap"></a>**`Greyscale_Bitmap`**: Greys out a bitmap: recolours each pixel to one of the 16 colours from base up, by its colour's brightness.
- <a id="tint_bitmap"></a>**`Tint_Bitmap`**: Tints a bitmap: recolours each pixel to one of the 8 colours from base - 7 to base, by its colour's brightness, the brighter the lower.
- <a id="tint_bitmap_copy"></a>**`Tint_Bitmap_Copy`**: Tints a bitmap: a copy of Tint_Bitmap, the same instruction for instruction.
- <a id="random_number"></a>**`Random_Number`**: Returns a random number from 0 to n - 1 (n, [bp+6], 0 taken as 1); Dissolve_Bitmap seeds its dissolve with it.

## S17A00.ASM

Whole-degree trigonometry by table (Vector_Angle the angle of a vector, Scale_By_Cosine and Scale_By_Sine a length times its cosine and sine), and the drawing of a bitmap mapped onto a four-sided shape on the off-screen page of the unchained 256-colour screen (Draw_Quad_Strip, and Draw_Quad_Remap_Strip, which also draws colours E8h-FFh as remaps of the pixels beneath, for remap pictures), for Draw_Bitmap_Quad.

- <a id="vector_angle"></a>**`Vector_Angle`**: Game logic: the angle of the vector (dx [bp+6], dy [bp+8]) in whole degrees, 0 along +x and 90 along +y, by Arctangent_Degrees on |dy| / |dx| and the quadrant's signs.
- <a id="arctangent_degrees"></a>**`Arctangent_Degrees`**: Game logic: the arctangent of y / x in whole degrees, for Vector_Angle.
- <a id="scale_by_cosine"></a>**`Scale_By_Cosine`**: Game logic: length ([bp+8], signed) times the cosine of angle ([bp+6], degrees 0-360).
- <a id="scale_by_sine"></a>**`Scale_By_Sine`**: Game logic: length ([bp+8], signed) times the sine of angle ([bp+6], degrees 0-360), as Scale_By_Cosine does for the cosine, from the sine table; a folded angle of 90 gives length itself.
- <a id="draw_quad_strip"></a>**`Draw_Quad_Strip`**: Draws one strip of a picture mapped onto a four-sided shape (scaled, sheared or turned) on the page at segment draw_page_seg, one screen column at a time from column x ([bp+6]) rightwards, for columns ([bp+0Ah]) columns.
- <a id="draw_quad_remap_strip"></a>**`Draw_Quad_Remap_Strip`**: Draws one strip of a picture mapped onto a four-sided shape as Draw_Quad_Strip does, its arguments at the same stack slots, but a colour E8h-FFh remaps the pixel beneath by colour-remap table (colour - E8h) at remap_tables_seg (shadows, tints), so each column also selects its plane for reading.

## S18190.ASM

The mouse and the keyboard: the mouse driver's setup and its event handler, which moves the game's own cursor on the unchained 320x200 screen; the cursor's shape by screen region, the saving and restoring of the background under it and its drawing; the pointer and click state; BIOS keystrokes turned into the game's key codes; and a recorder that stores the pointer's positions and clicks in a buffer and plays them back.

The driver does not draw the cursor (none is shown in a mode it knows nothing of); the handler Mouse_Event_Handler draws it, a 16x16 shape from cursor_shapes_seg, on the shown page shown_page, while cursor_drawing_on allows.

- <a id="set_mouse_regions"></a>**`Set_Mouse_Regions`**: Sets the screen's cursor regions: count records at regions (mouse_region_count, cur_mouse_regions), each a shape, a hotspot and a rectangle; region 0 is the default.
- <a id="set_cursor_for_point"></a>**`Set_Cursor_For_Point`**: Picks the cursor for the point (x, y): keeps the old shape in prev_cursor_shape, then takes the shape and hotspot (cursor_shape, region_hotspot) of the last region whose rectangle holds the point (compared unsigned, edges included), or of region 0.
- <a id="get_cursor_shape"></a>**`Get_Cursor_Shape`**: Returns the cursor shape (cursor_shape) in AX, 0 for none.
- <a id="get_cursor_hotspot"></a>**`Get_Cursor_Hotspot`**: Returns the cursor's hotspot (region_hotspot, its region's hotspot) in AX.
- <a id="mouse_buttons"></a>**`Mouse_Buttons`**: Reads the mouse buttons from the driver.
- <a id="wait_mouse_buttons_up"></a>**`Wait_Mouse_Buttons_Up`**: Waits until neither mouse button is down.
- <a id="init_mouse"></a>**`Init_Mouse`**: Sets up the mouse: resets the driver and, if there is one, marks it present (mouse_installed), takes the pointer's position from where Shutdown_Mouse kept it (kept_pointer_x, kept_pointer_y; the game's copy only, the driver's pointer is not moved), keeps the pointer on the 320x200 screen, waits for the buttons to be released and installs Mouse_Event_Handler as the handler of pointer moves, with th
- <a id="assume_mouse"></a>**`Assume_Mouse`**: Sets mouse_assumed, so that Mouse_Present reports a mouse although none is installed.
- <a id="shutdown_mouse"></a>**`Shutdown_Mouse`**: Shuts the mouse driver down, if Init_Mouse set it up: waits for the buttons to be released, drops any waiting click, keeps the pointer's position for the next Init_Mouse (kept_pointer_x, kept_pointer_y) and resets the driver's software state, which removes the handler Mouse_Event_Handler.
- <a id="mouse_moves_only"></a>**`Mouse_Moves_Only`**: With a mouse, installs Mouse_Event_Handler as the handler of pointer moves only, so that the cursor follows the pointer but the handler records no presses, and lets it draw the cursor (cursor_drawing_on).
- <a id="mouse_moves_and_clicks"></a>**`Mouse_Moves_And_Clicks`**: As Mouse_Moves_Only, but the handler Mouse_Event_Handler also runs on presses of the left, right and middle buttons, so that it records clicks.
- <a id="mouse_event_handler"></a>**`Mouse_Event_Handler`**: The mouse event handler, which the driver far calls (MOUSE_SET_HANDLER, MOUSE_SWAP_HANDLER) with AX = the events (MOUSE_EV_*), BX = the buttons down, CX = x in half pixels (0-638) and DX = y.
- <a id="hold_cursor_drawing"></a>**`Hold_Cursor_Drawing`**: Holds the mouse handler's cursor drawing off: keeps cursor_drawing_on in kept_cursor_drawing_on and clears it, until Resume_Cursor_Drawing.
- <a id="resume_cursor_drawing"></a>**`Resume_Cursor_Drawing`**: Gives the mouse handler's cursor drawing back the state Hold_Cursor_Drawing kept (kept_cursor_drawing_on to cursor_drawing_on).
- <a id="mouse_present"></a>**`Mouse_Present`**: Returns in AX whether there is a mouse: mouse_installed if set, else mouse_assumed (Assume_Mouse).
- <a id="key_waiting"></a>**`Key_Waiting`**: Asks the BIOS whether a keystroke is waiting, leaving it in the buffer.
- <a id="read_game_key"></a>**`Read_Game_Key`**: Waits for a keystroke (BIOS, enhanced keyboard) and returns in AX the game's code for it: 1Bh Esc; 1, 2, 3, 4 Left, Right, Up, Down (grey or keypad); 5, 6, 7, 8, 9, 0Ah grey PgUp, PgDn, Home, End, Ins, Del; 0Bh Backspace; 0Ch Enter (either); 0Dh Tab; 0Eh-17h F1-F10; 91h, 92h F11, F12; 19h, 1Ah, 1Ch, 1Dh, 1Eh keypad 9, 7, 1, 3, 5; 2Bh, 2Dh keypad + and -; 80h-83h Ctrl+Right, Left, Up, Down; 84h-87h
- <a id="get_pointer_x"></a>**`Get_Pointer_X`**: Game logic: returns the pointer's x (pointer_x), 0-319, in AX.
- <a id="get_pointer_y"></a>**`Get_Pointer_Y`**: Game logic: returns the pointer's y (pointer_y), 0-199, in AX.
- <a id="set_pointer_position"></a>**`Set_Pointer_Position`**: Moves the pointer: stores its position (pointer_x, pointer_y) and, with a mouse, moves the driver's pointer there too (Set_Mouse_Driver_Position).
- <a id="set_mouse_driver_position"></a>**`Set_Mouse_Driver_Position`**: Moves the mouse driver's pointer to a point of the screen.
- <a id="get_last_click_x"></a>**`Get_Last_Click_X`**: Game logic: returns the last click's x (last_click_x) in AX.
- <a id="get_last_click_y"></a>**`Get_Last_Click_Y`**: Game logic: returns the last click's y (last_click_y) in AX.
- <a id="get_last_click_buttons"></a>**`Get_Last_Click_Buttons`**: Game logic: returns the last click's buttons (last_click_buttons: 1 left, 2 right, 3 both) in AX.
- <a id="take_click"></a>**`Take_Click`**: Game logic: takes the waiting click: returns click_waiting in AX (nonzero if a click waited) and clears it.
- <a id="take_click_point"></a>**`Take_Click_Point`**: Game logic: returns click_point_waiting in AX (nonzero if a click or a point set by Set_Click_Point waited) and clears it.
- <a id="set_click_point"></a>**`Set_Click_Point`**: Game logic: stores (x [bp+6], y [bp+8]) as the last click's point (last_click_x, last_click_y) and flags it waiting (click_point_waiting), without a click (click_waiting).
- <a id="set_click"></a>**`Set_Click`**: Game logic: stores a click at (x [bp+6], y [bp+8]) with buttons [bp+0Ah] (last_click_x, last_click_y, last_click_buttons) and flags it waiting (click_waiting, click_point_waiting).
- <a id="set_click_if_button_down"></a>**`Set_Click_If_Button_Down`**: Game logic: for the mouse handler, stores a click at (x [bp+6], y [bp+8]) as Set_Click does if the left or right button is down in buttons [bp+0Ah] (its other bits are dropped).
- <a id="save_under_cursor"></a>**`Save_Under_Cursor`**: Saves the background of the shown page under a cursor at (x, y) into cursor_background: CURSOR_SAVE_WORDS words of each plane in each of CURSOR_SIZE rows, fewer at the right and bottom edges, after a header of the top-left byte's offset, the words per row and the rows (layout at cursor_background).
- <a id="save_back_page_under_cursor"></a>**`Save_Back_Page_Under_Cursor`**: As Save_Under_Cursor, but from the back page (1 - shown_page) into back_page_cursor_background, and with no cursor shape it saves only the first time if neither the shape (cursor_shape) nor the one before (prev_cursor_shape) is set.
- <a id="save_under_cursor_always"></a>**`Save_Under_Cursor_Always`**: As Save_Under_Cursor, saving the shown page under a cursor at (x, y) into cursor_background, but always, whatever the cursor shape: the first save, before the handler draws anything.
- <a id="copy_back_page_under_cursor"></a>**`Copy_Back_Page_Under_Cursor`**: Copies the back page's saved background (back_page_cursor_background, from Save_Back_Page_Under_Cursor) over the shown page's (cursor_background), after a page flip has made the back page the shown one.
- <a id="restore_under_cursor"></a>**`Restore_Under_Cursor`**: Puts the background saved in cursor_background back on the shown page, removing the cursor drawn over it, if there was a cursor shape before the last Set_Cursor_For_Point (prev_cursor_shape).
- <a id="restore_back_page_under_cursor"></a>**`Restore_Back_Page_Under_Cursor`**: As Restore_Under_Cursor, but puts the background saved in cursor_background back on the back page (1 - shown_page): the page that was shown when it was saved, after a page flip.
- <a id="restore_cursor_background_page_2"></a>**`Restore_Cursor_Background_Page_2`**: off-screen store, where a copy of the shown page has taken the cursor with it.
- <a id="draw_cursor_shown_page"></a>**`Draw_Cursor_Shown_Page`**: Draws the cursor shape (cursor_shape), if there is one, on the shown page at (x, y) (Draw_Cursor_Shape_Shown_Page).
- <a id="draw_cursor_back_page"></a>**`Draw_Cursor_Back_Page`**: Draws the cursor shape (cursor_shape), if there is one, on the back page at (x, y) (Draw_Cursor_Shape_Back_Page).
- <a id="draw_cursor_shape_shown_page"></a>**`Draw_Cursor_Shape_Shown_Page`**: Draws a cursor shape on the shown page, skipping its pixels of colour 0, clipped at the right and bottom edges of the screen.
- <a id="draw_cursor_shape_back_page"></a>**`Draw_Cursor_Shape_Back_Page`**: As Draw_Cursor_Shape_Shown_Page, but draws on the back page (1 - shown_page).
- <a id="clear_recorder_buffer"></a>**`Clear_Recorder_Buffer`**: Empties the recorder's buffer, filling its 4n bytes with FFFFh, and sets the record and play positions (record_offset, playback_offset) to the start.
- <a id="rewind_playback"></a>**`Rewind_Playback`**: Rewinds playback to the recording's start (playback_offset = 0).
- <a id="start_recorder"></a>**`Start_Recorder`**: Starts the recorder, recording or playing back (recorder_running = 1).
- <a id="stop_recorder"></a>**`Stop_Recorder`**: Stops the recorder (recorder_running = 0), first writing the end mark FFFFh unless the buffer is full.
- <a id="find_recording_end"></a>**`Find_Recording_End`**: After a recording is loaded, finds its end: sets record_offset to the byte offset of the first x of FFFFh, or 2n if there is none, and returns it in AX.
- <a id="record_pointer_entry"></a>**`Record_Pointer_Entry`**: Records the pointer's point and buttons as an entry, x [bp+6], y [bp+8] and buttons [bp+0Ah] (low bytes of the last two), at record_offset and advances it; with the buffer full it stops the recorder instead (Stop_Recorder).
- <a id="play_back_mouse_entry"></a>**`Play_Back_Mouse_Entry`**: Game logic: plays back the entry at playback_offset and advances it: records its click (Set_Click, the click dropped again with no buttons, Take_Click), moves the pointer there (Set_Pointer_Position) and redraws the cursor on the shown page (Set_Cursor_For_Point, Restore_Under_Cursor, Save_Under_Cursor, Draw_Cursor_Shown_Page).

## S22610.ASM

The sound drivers' runtime, the Audio Interface Library (AIL 2; its own API version word, L229C8, says 2.11): - Timer services. Up to 16 timers call a far routine each at their own period: the PIT is set to the shortest period, and the INT_TIMER handler Timer_Interrupt_Handler adds that period to each running timer's count. A 17th timer (16) calls the BIOS's old handler 18.2 times a second, so the BIOS clock keeps its time. - Drivers. Up to 16 loaded driver images, each with a table of functions (AIL_* in HARDWARE.INC); the API routines (AIL_Detect_Device and on) put a function number in AX and jump to Call_Driver_Function, which jumps on into the driver's function. - A DIGPAK driver (INT_DIGPAK) can be registered as well: L2338C is then its function table, and the routines from Give_Timer_To_DIGPAK on play VOC files and sound buffers through it.

The data lives in the code segment. Routines that change it disable interrupts with pushf; cli and end with or      bh, 0           ; 80 CF 00: CF is an iret push    cs call    <that label>+1  ; flags, CS, IP on the stack: the iret returns to the next ; instruction and pops the flags a popf that the 80286's popf bug (an interrupt let in while IF is restored clear) cannot reach. The comment "restore the flags" marks each.

"push 0" marks the 8086 form of pushing an immediate: push ax; push bp; mov bp, sp; mov word ptr [bp+2], n; pop bp.

- <a id="find_driver_function"></a>**`Find_Driver_Function`**: Finds function AX (AIL_*) in the function table of driver BX.
- <a id="call_driver_function"></a>**`Call_Driver_Function`**: Calls driver function AX (AIL_*) of the driver whose handle is the first argument (calldrv_handle).
- <a id="timer_interrupt_handler"></a>**`Timer_Interrupt_Handler`**: (no description yet)
- <a id="reset_timer_tables"></a>**`Reset_Timer_Tables`**: Resets the timer tables, as the first timer is registered: no PIT period yet (L22724 = 0FFFFFFFFh), every timer free, its count and period 0.
- <a id="call_bios_timer_handler"></a>**`Call_BIOS_Timer_Handler`**: (no description yet)
- <a id="install_timer_handler"></a>**`Install_Timer_Handler`**: Installs Timer_Interrupt_Handler as the INT_TIMER handler, writing the vector table directly, and keeps the old vector in L22728 for timer 16 (Call_BIOS_Timer_Handler) and for Remove_Timer_Handler.
- <a id="remove_timer_handler"></a>**`Remove_Timer_Handler`**: Puts back the INT_TIMER vector Install_Timer_Handler kept, and ends the loop of Timer_Interrupt_Handler if it is running (this may be called from a timer's callback).
- <a id="set_pit_divisor"></a>**`Set_PIT_Divisor`**: Sets the PIT's channel 0, which raises IRQ 0, to a square wave of pit_divisor ([bp+6]) clocks of 1.193182 MHz, and keeps the divisor in L22732.
- <a id="set_pit_period"></a>**`Set_PIT_Period`**: Sets the PIT to raise IRQ 0 every pit_period_us ([bp+6]) microseconds, or at the slowest rate (divisor 0, 18.2 a second) for PIT_PERIOD_MAX_US or more.
- <a id="divide_unsigned_long"></a>**`Divide_Unsigned_Long`**: Divides the unsigned dword dividend ([bp+6]) by divisor ([bp+0Ah]), with a 32-step shift-and-subtract loop, or one div when both fit 16 bits.
- <a id="set_pit_to_shortest_period"></a>**`Set_PIT_To_Shortest_Period`**: Sets the PIT to the shortest period of the timers in use (registered, running or not).
- <a id="ail_startup"></a>**`AIL_Startup`**: Starts the runtime: no timers, no drivers (every driver handle free, without a service timer and not initialized), no DIGPAK driver.
- <a id="ail_shutdown"></a>**`AIL_Shutdown`**: Shuts the runtime down: for each driver handle in use, releases the driver's service timer and shuts the driver down (AIL_Shutdown_Driver) with the sign-off text at shut_msg ([bp+6]); then releases timers 0-15, which gives the PIT and INT_TIMER back to the BIOS.
- <a id="ail_register_timer"></a>**`AIL_Register_Timer`**: Registers a timer that is to call reg_callback ([bp+6]), with the caller's DS, once started (AIL_Start_Timer) and given a period (AIL_Set_Timer_Period).
- <a id="ail_release_timer_handle"></a>**`AIL_Release_Timer_Handle`**: Releases timer rel_timer ([bp+6]); nothing for -1 or a free timer.
- <a id="ail_release_all_timers"></a>**`AIL_Release_All_Timers`**: Releases timers 15 down to 0 (AIL_Release_Timer_Handle), which in the end gives the PIT and INT_TIMER back to the BIOS.
- <a id="ail_start_timer"></a>**`AIL_Start_Timer`**: Starts timer start_timer ([bp+6]): a stopped timer (state 1) becomes running (2), so that Timer_Interrupt_Handler counts its time and calls it; a free or running one is left as it is.
- <a id="unused_stop_timer_flags"></a>**`Unused_Stop_Timer_Flags`**: (no description yet)
- <a id="ail_set_timer_period"></a>**`AIL_Set_Timer_Period`**: Gives timer per_timer ([bp+6]) a period of per_us ([bp+8]) microseconds, its count from 0, and reprograms the PIT if the shortest period changes (Set_PIT_To_Shortest_Period).
- <a id="ail_set_timer_frequency"></a>**`AIL_Set_Timer_Frequency`**: Has timer freq_timer ([bp+6]) called freq_hz ([bp+8]) times a second: a period of 1000000 / freq_hz microseconds (AIL_Set_Timer_Period).
- <a id="unused_timer_divisor_flags"></a>**`Unused_Timer_Divisor_Flags`**: (no description yet)
- <a id="ail_interrupt_divisor"></a>**`AIL_Interrupt_Divisor`**: Returns AX = the PIT divisor last set (L22732).
- <a id="ail_register_driver"></a>**`AIL_Register_Driver`**: Registers the driver image loaded at drv_image ([bp+6]) under a free driver handle.
- <a id="unused_release_driver_flags"></a>**`Unused_Release_Driver_Flags`**: below reaches: popf without the 286's bug
- <a id="ail_describe_driver"></a>**`AIL_Describe_Driver`**: Asks driver desc_driver ([bp+6]) for its description (AIL_DESCRIBE_DRIVER), handing it the address of AIL_Interrupt_Divisor, through which the driver can read the PIT divisor.
- <a id="ail_detect_device"></a>**`AIL_Detect_Device`**: AIL_DETECT_DEVICE: asks driver [sp+4] whether its card answers at the I/O port, IRQ, DMA channel and DRQ given, all on the stack.
- <a id="ail_init_driver"></a>**`AIL_Init_Driver`**: Initializes driver init_driver ([bp+6]) for the card at the port, IRQ, DMA channel and DRQ given (AIL_INIT_DRIVER), and marks it initialized.
- <a id="ail_shutdown_driver"></a>**`AIL_Shutdown_Driver`**: Shuts driver shut_driver (first argument) down, if it was initialized: releases its service timer and jumps to its AIL_SHUTDOWN_DRIVER with the far sign-off text that follows on the stack.
- <a id="ail_play_voc_file"></a>**`AIL_Play_VOC_File`**: AIL_PLAY_VOC_FILE: makes the VOC file at voc, from the block after marker (-1: from the start), the digital driver's sound to play.
- <a id="ail_format_voc_file"></a>**`AIL_Format_VOC_File`**: AIL_FORMAT_VOC_FILE: converts the samples of the VOC file at voc, from the block after marker (-1: from the start), to the card's form, in place.
- <a id="ail_start_digital_playback"></a>**`AIL_Start_Digital_Playback`**: AIL_START_DIGITAL_PLAYBACK: starts playing the VOC file or the queued sound buffers.
- <a id="ail_stop_digital_playback"></a>**`AIL_Stop_Digital_Playback`**: AIL_STOP_DIGITAL_PLAYBACK: stops the digitised sound playing.
- <a id="ail_state_table_size"></a>**`AIL_State_Table_Size`**: AIL_STATE_TABLE_SIZE: DX:AX = bytes the music driver needs for each sequence's state.
- <a id="ail_register_sequence"></a>**`AIL_Register_Sequence`**: AIL_REGISTER_SEQUENCE: AX = a handle for sequence number `sequence` of the XMIDI file at xmidi, kept in the state table at state, or -1.
- <a id="ail_release_sequence"></a>**`AIL_Release_Sequence`**: AIL_RELEASE_SEQUENCE: frees a sequence handle.
- <a id="ail_timbre_cache_size"></a>**`AIL_Timbre_Cache_Size`**: AIL_TIMBRE_CACHE_SIZE: AX = bytes the music driver's timbre cache should have.
- <a id="ail_define_timbre_cache"></a>**`AIL_Define_Timbre_Cache`**: AIL_DEFINE_TIMBRE_CACHE: gives the music driver its timbre cache.
- <a id="ail_timbre_request"></a>**`AIL_Timbre_Request`**: AIL_TIMBRE_REQUEST: AX = bank * 256 + patch of a timbre the sequence still needs, 0FFFFh when it has them all.
- <a id="ail_install_timbre"></a>**`AIL_Install_Timbre`**: AIL_INSTALL_TIMBRE: loads a timbre into the music driver's cache.
- <a id="ail_start_sequence"></a>**`AIL_Start_Sequence`**: AIL_START_SEQUENCE: plays a sequence.
- <a id="ail_stop_sequence"></a>**`AIL_Stop_Sequence`**: AIL_STOP_SEQUENCE: stops a sequence.
- <a id="ail_sequence_status"></a>**`AIL_Sequence_Status`**: AIL_SEQUENCE_STATUS: AX = 1 while the sequence plays, 2 once done.
- <a id="ail_relative_volume"></a>**`AIL_Relative_Volume`**: AIL_RELATIVE_VOLUME: AX = the sequence's volume, percent.
- <a id="ail_set_relative_volume"></a>**`AIL_Set_Relative_Volume`**: AIL_SET_RELATIVE_VOLUME: brings the sequence's volume to percent over milliseconds.
- <a id="give_timer_to_digpak"></a>**`Give_Timer_To_DIGPAK`**: Before a DIGPAK sound starts: a DIGPAK driver that uses the timer takes IRQ 0 while it plays, so while timers are registered this gives INT_TIMER back to the handler before Install_Timer_Handler (Remove_Timer_Handler).
- <a id="take_timer_from_digpak"></a>**`Take_Timer_From_DIGPAK`**: After a DIGPAK sound, undoes Give_Timer_To_DIGPAK: if it handed INT_TIMER over while timers are registered, sets the PIT back to the runtime's divisor and installs Timer_Interrupt_Handler again.
- <a id="far_address_difference"></a>**`Far_Address_Difference`**: Returns DX:AX = the bytes from far address seg1:off1 ([bp+6], [bp+8]) to seg2:off2 ([bp+0Ah], [bp+0Ch]), from their linear (20-bit) addresses.
- <a id="get_voc_block_type"></a>**`Get_VOC_Block_Type`**: Returns AX = the type (VOC_*) of the VOC block at L23470.
- <a id="get_voc_marker_number"></a>**`Get_VOC_Marker_Number`**: Returns AX = the number of the VOC block at L23470 if it is a marker (VOC_MARKER), else -1.
- <a id="voc_time_constant_to_rate"></a>**`VOC_Time_Constant_To_Rate`**: Returns DX:AX = the sample rate in Hz of a VOC time constant, the low byte of [bp+6]: 1000000 / (256 - time_constant).
- <a id="digpak_massage_samples"></a>**`DIGPAK_Massage_Samples`**: Converts fmt_len ([bp+0Ch]) bytes of samples at fmt_data ([bp+8]), played at fmt_rate ([bp+6]) Hz, to the DIGPAK driver's own form in place (DIGPAK_MASSAGE), 32 KB at a time.
- <a id="digpak_set_callback"></a>**`DIGPAK_Set_Callback`**: Has the DIGPAK driver call cb ([bp+6]) when the sound playing ends, with DS set to this segment (DIGPAK_SET_CALLBACK); 0:0 for no call.
- <a id="voc_piece_end_callback"></a>**`VOC_Piece_End_Callback`**: (no description yet)
- <a id="sound_buffer_piece_end_callback"></a>**`Sound_Buffer_Piece_End_Callback`**: (no description yet)
- <a id="next_voc_block"></a>**`Next_VOC_Block`**: Steps L23470 on to the next VOC block: past the type byte, the 24-bit length and the body, normalized (offset under 16).
- <a id="find_waiting_sound_buffer"></a>**`Find_Waiting_Sound_Buffer`**: Picks the sound buffer to play next: AX = 0 if buffer 0 waits (AIL_DAC_STOPPED), else 1 if buffer 1 does, else -1, setting the playback status L2346C to AIL_DAC_DONE.
- <a id="play_voc_blocks"></a>**`Play_VOC_Blocks`**: Plays the VOC file on from its block at L23470: follows repeats (VOC_REPEAT, VOC_REPEAT_END) and skips other blocks up to the next block of samples, which it starts playing through DIGPAK with VOC_Piece_End_Callback to be called at its end (and so on through the file).
- <a id="play_sound_buffer"></a>**`Play_Sound_Buffer`**: Starts playing sound buffer play_buffer ([bp+6]) through DIGPAK, at its own rate, with Sound_Buffer_Piece_End_Callback to be called at its end.
- <a id="digpak_play_samples"></a>**`DIGPAK_Play_Samples`**: Starts playing play_len ([bp+0Ah]) bytes of samples at play_data ([bp+6]) through DIGPAK, at the rate in L23444: keeps them as the samples left and plays the first 32 KB (DIGPAK_Play_Next_Piece).
- <a id="digpak_play_next_piece"></a>**`DIGPAK_Play_Next_Piece`**: Plays the next piece, up to 32 KB, of the samples left (L2347A, L2347E) through DIGPAK at the rate in L23444, and takes it off them.
- <a id="digpak_describe_driver"></a>**`DIGPAK_Describe_Driver`**: AIL_DESCRIBE_DRIVER for the DIGPAK driver.
- <a id="digpak_detect_device"></a>**`DIGPAK_Detect_Device`**: AIL_DETECT_DEVICE for the DIGPAK driver: the driver found its card when it was loaded, so this always answers yes.
- <a id="digpak_init_driver"></a>**`DIGPAK_Init_Driver`**: AIL_INIT_DRIVER for the DIGPAK driver: registers the adapter's timer, installs the driver if DIGPAK_Describe_Driver has not, and starts with nothing to play.
- <a id="digpak_shutdown_driver"></a>**`DIGPAK_Shutdown_Driver`**: AIL_SHUTDOWN_DRIVER for the DIGPAK driver: stops the sound, removes the driver (its far entry at DIGPAK_DEINIT_OFS) and releases the adapter's timer.
- <a id="digpak_index_voc_block"></a>**`DIGPAK_Index_VOC_Block`**: AIL_INDEX_VOC_BLOCK for the DIGPAK driver: finds in the VOC file at ivoc_file ([bp+8]) the first sound block (VOC_SOUND) after the marker ivoc_marker ([bp+0Ch]; -1: from the start), and fills the sound buffer at ivoc_buffer ([bp+0Eh]) with it: packing, time constant, the samples' far address (normalized) and length.
- <a id="digpak_register_sound_buffer"></a>**`DIGPAK_Register_Sound_Buffer`**: AIL_REGISTER_SOUND_BUFFER for the DIGPAK driver: queues the sound buffer at regbuf_buffer ([bp+0Ah]) as buffer regbuf_index ([bp+8]), waiting to play.
- <a id="digpak_sound_buffer_status"></a>**`DIGPAK_Sound_Buffer_Status`**: AIL_SOUND_BUFFER_STATUS for the DIGPAK driver: AX = the status (AIL_DAC_*) of sound buffer status_buffer ([bp+8]).
- <a id="digpak_play_voc_file"></a>**`DIGPAK_Play_VOC_File`**: AIL_PLAY_VOC_FILE for the DIGPAK driver: stops the sound and makes the VOC file at pvoc_file ([bp+8]) the one to play (DIGPAK_Start_Digital_Playback starts it), from its first block or, for a marker ([bp+0Ch]) other than -1, from the block after that marker.
- <a id="digpak_format_voc_file"></a>**`DIGPAK_Format_VOC_File`**: AIL_FORMAT_VOC_FILE for the DIGPAK driver: converts in place (DIGPAK_Massage_Samples) the samples of every sound and continuation block of the VOC file at fvoc_file ([bp+8]), from its start or, for a marker ([bp+0Ch]) other than -1, from the block after that marker, to the file's end.
- <a id="digpak_format_sound_buffer"></a>**`DIGPAK_Format_Sound_Buffer`**: AIL_FORMAT_SOUND_BUFFER for the DIGPAK driver: converts the samples of the sound buffer at fsb_buffer ([bp+8]) in place, at its rate (DIGPAK_Massage_Samples).
- <a id="digpak_start_digital_playback"></a>**`DIGPAK_Start_Digital_Playback`**: AIL_START_DIGITAL_PLAYBACK for the DIGPAK driver.
- <a id="digpak_stop_digital_playback"></a>**`DIGPAK_Stop_Digital_Playback`**: AIL_STOP_DIGITAL_PLAYBACK for the DIGPAK driver: stops the sound playing with no callback at its end, marks both sound buffers done and gives INT_TIMER back to the runtime (Take_Timer_From_DIGPAK).
- <a id="digpak_voc_playback_status"></a>**`DIGPAK_VOC_Playback_Status`**: AIL_VOC_PLAYBACK_STATUS for the DIGPAK driver: AX = the VOC file's playback status L2346C (AIL_DAC_*).

## S23F10.C

- <a id="load_timbre"></a>**`Load_Timbre`**: Looks up timbre (bank, patch) in the open timbre file's index and reads it, its size word first, into timbre_buffer; returns timbre_buffer, or 0 if the file or the timbre is missing.
- <a id="init_sound_drivers"></a>**`Init_Sound_Drivers`**: Loads and starts the music and digi drivers (SNDDRV.LBX driver numbers; -1 settings keep the driver's own I/O port, IRQ and DMA channel), sets playback_mode from mode, and quits the game through Quit_With_Sound_Error if a driver fails; returns 1, at once if already started.
- <a id="play_music_or_sound"></a>**`Play_Music_Or_Sound`**: Plays the loaded LBX entry at segment entry_seg: music (type 1, XMIDI, with its timbres from the FAT. file) only in playback mode 2, a sound (type 2, VOC) in modes 1 and 2.
- <a id="unused_set_music_volume"></a>**`Unused_Set_Music_Volume`**: Sets the loaded music's volume, percent (clamped to 0..100), at once; returns 0 if the sound is not started (the original returns no value otherwise).
- <a id="unused_get_music_volume"></a>**`Unused_Get_Music_Volume`**: Returns the music's volume in percent, or 0 if no music is loaded.
- <a id="fade_music_and_stop_sound"></a>**`Fade_Music_And_Stop_Sound`**: Fades the playing music out over a second and stops the digitised sound; returns 0 if the sound is not started (the original returns no value otherwise).
- <a id="get_music_status"></a>**`Get_Music_Status`**: Returns the music's AIL sequence status (0 stopped, 1 playing, 2 done); 2 when the sound is not started or plays no music.
- <a id="stop_music"></a>**`Stop_Music`**: Stops the music and releases its sequence; returns 0 if there is no music to stop (the original returns no value otherwise).
- <a id="shutdown_sound_drivers"></a>**`Shutdown_Sound_Drivers`**: Shuts the sound drivers down (AIL_Shutdown) and marks the sound as not started.
- <a id="unused_set_playback_mode"></a>**`Unused_Set_Playback_Mode`**: Sets playback_mode from mode (0 silent, 1 digitised sound only, 2 music too), as far as the drivers allow; modes 0 and 1 stop the music.
- <a id="read_blaster_settings"></a>**`Read_Blaster_Settings`**: Reads the BLASTER environment variable ("A220 I5 D1 T4"): stores its A (I/O port, hex), I (IRQ), D (DMA channel) and T (card type) settings; returns the card type capped at 4, or 0 if there is no variable or no T.
- <a id="quit_with_sound_error"></a>**`Quit_With_Sound_Error`**: Quits the game with the message for sound error error: 0..8 from Init_Sound_Drivers starting the drivers, 9..16 from Play_Music_Or_Sound playing an entry.

## SEB900.C

- <a id="show_help"></a>**`Show_Help`**: Shows the help of a help region (Show_Help_At_Pointer): record first_record of HELP.LBX entry 2 and the records chained after it, each with its picture, title and text, in one box until a key or click. screen_space, the near buffer and the controls are saved and then restored.
- <a id="help_redraw_nothing"></a>**`Help_Redraw_Nothing`**: The redraw routine Show_Help sets while it waits on the help box: draws nothing, since the box was drawn once before the wait and stays on the screen.
- <a id="map_vga_file_pages"></a>**`Map_VGA_File_Pages`**: Maps logical pages 1 to 4 of the VGAFILEH EMS handle into the page frame and returns the frame's segment: the 64K where Show_Help, Save_Screen_Space_To_EMM and Restore_Screen_Space_From_EMM save and restore screen_space.

## M40790.C

- <a id="show_confirm_box"></a>**`Show_Confirm_Box`**: Asks the player the given question in the Yes/No confirmation box until Yes (returns 1) or No (returns 0) is picked; a click elsewhere on the screen does nothing.
- <a id="draw_confirm_box"></a>**`Draw_Confirm_Box`**: Draws Show_Confirm_Box's Yes/No confirmation box on the back page: its frame cut to the height of message_box_text, its bottom with the buttons' places, and the text in shadow and face colours.
- <a id="show_alt_warning"></a>**`Show_Alt_Warning`**: Shows the message in the warning box of the alternate style until a key or click.
- <a id="show_warning"></a>**`Show_Warning`**: Shows the message in the plain warning box until a key or click.
- <a id="show_warning_box"></a>**`Show_Warning_Box`**: Shows the message in the warning box of the style warning_alt_style sets (Draw_Warning_Box), centred on screen, with the warning sound, until a key or click; the screen's pictures are saved and restored.
- <a id="draw_warning_box"></a>**`Draw_Warning_Box`**: Draws Show_Warning_Box's warning box on the back page: its frame cut to the height of message_box_text, the text in shadow and face colours and its bottom, in the alternate style if warning_alt_style is set.
- <a id="show_list_box"></a>**`Show_List_Box`**: Lets the player pick one of the items (ended by an empty string) in a list box of the given rows and title, with up/down arrows if scrolling is 1; returns the item picked, or -1 for Esc or a click outside the box.
- <a id="draw_list_box"></a>**`Draw_List_Box`**: Draws Show_List_Box's list box over the saved screen: its frame, list_box_rows rows (with a scroll bar if list_box_scrolling), the title, and the items from list_box_first_item on, the hovered row lit.
- <a id="center_list_box"></a>**`Center_List_Box`**: Counts a list box's items (into list_box_num_items; the list ends with an empty string) and centres on screen a box sized to its widest item or title and the given rows (list_box_left..list_box_bottom).
- <a id="load_notice_pictures"></a>**`Load_Notice_Pictures`**: Saves screen_space and loads into it a notice box's pictures of the given style (box, side, alternate side) and the five realm pictures: from block 0x5DC on, or from its start if keep_picture, a picture already in screen_space, lies beyond that block.
- <a id="show_notice"></a>**`Show_Notice`**: Shows the message in a notice box of the given style (Draw_Notice_Box) centred on center_x at top, with up to two pictures by its side, until a key or click; color_cycle (1 or 2) cycles part of the palette, darken 1 darkens the screen behind.
- <a id="draw_notice_box"></a>**`Draw_Notice_Box`**: Draws Show_Notice's notice box over the saved screen: the notice_style frame sized to message_box_text, its side with up to two pictures, the shadowed text, and a step of notice_color_cycle before and after.
- <a id="show_realm_notice"></a>**`Show_Realm_Notice`**: Shows the message as Show_Notice does, in a notice box with the realm picture of the player's main realm at its left (Draw_Realm_Notice_Box), at the screen's left edge whatever unused_x says, and never darkened.
- <a id="draw_realm_notice_box"></a>**`Draw_Realm_Notice_Box`**: Draws Show_Realm_Notice's notice box over the saved screen, as Draw_Notice_Box does, with the notice_realm picture and the text placed by notice_realm's entries of notice_realm_picture_x, _y and notice_realm_text_x.
- <a id="zoom_window"></a>**`Zoom_Window`**: Expanding Help: zooms the window just drawn at left..bottom out of the start rectangle it was opened from (as Zoom_Window_To, with the window as the end rectangle too); draw_beam draws the beam between.
- <a id="zoom_window_to"></a>**`Zoom_Window_To`**: Expanding Help: grabs the window just drawn at left..bottom and zooms it in 5 steps out of the start rectangle, growing towards the window's size and moving towards the end rectangle, with Draw_Zoom_Beam's beam between if draw_beam; returns 0 if the option is off (and nothing useful otherwise).
- <a id="redraw_zoom_beam"></a>**`Redraw_Zoom_Beam`**: Redraws the beam of the last Zoom_Window_To zoom, from its start rectangle to its end one, if it asked for one; window redraw routines call it before drawing the window.
- <a id="draw_zoom_beam"></a>**`Draw_Zoom_Beam`**: Draws the Expanding Help beam joining the start rectangle to the end one, hatched every 2 pixels with speckled patterns of the colour pairs; a fixed random seed makes every redraw the same.
- <a id="step_bitmap_growth"></a>**`Step_Bitmap_Growth`**: Takes a bitmap one step (step bitmap_growth_step of steps) in its growth out of the point x, y, as the item popup grows out of the item clicked: scales it to the step's size and gives in draw_x, draw_y where to draw it, on the way from the point to its full-size place centred above the point and kept 5 pixels inside the screen; from the last step on it is drawn there unscaled.
- <a id="reset_bitmap_growth"></a>**`Reset_Bitmap_Growth`**: Restarts Step_Bitmap_Growth's growth of a bitmap out of its point: its next call gives step 1.
- <a id="save_screen_space_to_emm"></a>**`Save_Screen_Space_To_EMM`**: Saves the 64K of screen_space to the VGA file's EMM pages, in two 32K halves, so that a box or a combat spell's animation can load its pictures over it; Restore_Screen_Space_From_EMM puts it back.
- <a id="restore_screen_space_from_emm"></a>**`Restore_Screen_Space_From_EMM`**: Restores the 64K of screen_space that Save_Screen_Space_To_EMM saved to the VGA file's EMM pages.

## S07AA0.C

- <a id="near_allocate_mark"></a>**`Near_Allocate_Mark`**: Marks how far the near buffer is used, for Near_Allocate_Undo to return to.
- <a id="near_allocate_undo"></a>**`Near_Allocate_Undo`**: Frees every near allocation made since the mark (set by Near_Allocate_Mark or Near_Allocate_First).
- <a id="near_allocate_reset"></a>**`Near_Allocate_Reset`**: Frees every near allocation and the mark; the near buffer's first 0x100 bytes stay reserved.
- <a id="near_allocate_first"></a>**`Near_Allocate_First`**: Frees every near allocation and allocates the first, of size bytes, just past the near buffer's reserved 0x100 bytes (of its 0x1130); marks the end of it for Near_Allocate_Undo.
- <a id="near_allocate_next"></a>**`Near_Allocate_Next`**: Allocates the next size bytes of the near buffer and returns them.
- <a id="near_allocation_error"></a>**`Near_Allocation_Error`**: Quits with "Near Allocation too large by" the given number of bytes.
- <a id="allocate_far_space"></a>**`Allocate_Far_Space`**: Allocates a space of num_blocks blocks (paragraphs) from the far heap, quitting if there is not enough memory; writes its header (signature, size, one block used) and returns its segment.
- <a id="allocate_space_no_header"></a>**`Allocate_Space_No_Header`**: Allocates a space of num_blocks paragraphs with no space header (the LBX loaders' header buffer); returns its segment, or 0 if there is not enough memory.
- <a id="allocate_entry_space"></a>**`Allocate_Entry_Space`**: Allocates a space of num_blocks paragraphs with no space header, for an LBX entry being loaded; returns its segment, or 0 if there is not enough memory.
- <a id="mark_space"></a>**`Mark_Space`**: Marks how many blocks of the space (its header word 10) are used, in its header word 14, for Undo_Space_To_Mark to return to.
- <a id="undo_space_to_mark"></a>**`Undo_Space_To_Mark`**: Frees the blocks allocated from the space since Mark_Space marked it.
- <a id="allocate_first_space_block"></a>**`Allocate_First_Space_Block`**: Frees every block of the space and allocates its first, of num_blocks blocks after a header of its own, quitting if the space is corrupted or too small; returns the block's segment.
- <a id="reset_space"></a>**`Reset_Space`**: Frees every block allocated from the space: only its header block stays used.
- <a id="allocate_next_space_block"></a>**`Allocate_Next_Space_Block`**: Allocates the space's next free num_blocks blocks after a header of their own, quitting if the space is corrupted or too small; returns the block's segment.
- <a id="space_free_blocks"></a>**`Space_Free_Blocks`**: Returns how many blocks (paragraphs) of the space are still free: its size less those used.
- <a id="segment_to_far_pointer"></a>**`Segment_To_Far_Pointer`**: Returns a far pointer to the start of a space or block given by its segment.
- <a id="unused_make_far_address"></a>**`Unused_Make_Far_Address`**: Returns the far address segment:offset as a long.
- <a id="unused_release_space"></a>**`Unused_Release_Space`**: Frees a space that Allocate_Far_Space, Allocate_Space_No_Header or Allocate_Entry_Space allocated, given by its segment (farmalloc's block starts a paragraph before it, at offset 4).
- <a id="allocation_error"></a>**`Allocation_Error`**: Quits with a memory allocation error: kind 1 Allocate_Far_Space failed, 2 the space was short by amount blocks, 3 the space was corrupted, 4 the EMM was short; without debug, "Insufficient memory".

## S08240.C

- <a id="load_lbx_entry"></a>**`Load_LBX_Entry`**: Loads an LBX entry into newly allocated memory; returns its segment.
- <a id="load_lbx_entry_into_space"></a>**`Load_LBX_Entry_Into_Space`**: Loads an LBX entry into the start of the given space, replacing what it held; returns the entry's segment.
- <a id="append_lbx_entry_to_space"></a>**`Append_LBX_Entry_To_Space`**: Loads an LBX entry into the given space after the blocks it already uses; returns the entry's segment.
- <a id="load_lbx_records"></a>**`Load_LBX_Records`**: Loads count records, from record first, of an LBX data entry into newly allocated memory; returns its segment.
- <a id="unused_load_records_into_space"></a>**`Unused_Load_Records_Into_Space`**: Loads count records, from record first, of an LBX data entry into the start of the given space, replacing what it held; returns the records' segment.
- <a id="unused_append_records_to_space"></a>**`Unused_Append_Records_To_Space`**: Loads count records, from record first, of an LBX data entry into the given space after the blocks it already uses; returns the records' segment.
- <a id="unused_load_header2_lbx_entry"></a>**`Unused_Load_Header2_LBX_Entry`**: Loads an LBX entry counted in the file's second header (at 0x200) into newly allocated memory; returns its segment.
- <a id="unused_load_header2_into_space"></a>**`Unused_Load_Header2_Into_Space`**: Loads an LBX entry counted in the file's second header into the start of the given space, replacing what it held; returns the entry's segment.
- <a id="unused_append_header2_to_space"></a>**`Unused_Append_Header2_To_Space`**: Loads an LBX entry counted in the file's second header into the given space after the blocks it already uses; returns the entry's segment.
- <a id="load_lbx_entry_by_mode"></a>**`Load_LBX_Entry_By_Mode`**: Loads an LBX entry, from EMM if it is loaded there: mode 0 into new memory, 1 into the start of the given space, 2 after the blocks the space already uses.
- <a id="load_lbx_records_by_mode"></a>**`Load_LBX_Records_By_Mode`**: Loads count records, from record first, of an LBX data entry, from EMM if it is loaded there: mode 0 into new memory, 1 into the start of the given space, 2 after the blocks the space already uses.
- <a id="load_lbx_records_to_buffer"></a>**`Load_LBX_Records_To_Buffer`**: Reads records first..first+count-1 of an LBX entry into the given near buffer (their size taken modulo 60000), from EMM if Read_EMM_LBX_Records has them; quits via Quit_With_LBX_Error on any error.
- <a id="open_lbx_entry"></a>**`Open_LBX_Entry`**: Opens NAME.LBX unless it is already open (reading the second header, at 0x200, when second_header is set and g_7392 is not 2), gives an entry's file offset and size, and returns the file handle.
- <a id="unused_set_lbx_fallback_path"></a>**`Unused_Set_LBX_Fallback_Path`**: Sets the path that the LBX loaders put before NAME.LBX when it does not open from the current directory.
- <a id="quit_with_lbx_error"></a>**`Quit_With_LBX_Error`**: Quits the game with the message for an LBX error ("NAME.LBX [entry N] " and the text for error_code 1..16, none for 6); pages_short is how many blocks too small a space was, passed with errors 4 and 5 and shown by error 5.
- <a id="normalize_lbx_name"></a>**`Normalize_LBX_Name`**: Puts an LBX file name into the form the loaders use: upper case (every byte above 0x60, 'a' and up, loses 0x20) and ending before its extension (each '.' becomes a 0).
- <a id="set_required_free_memory"></a>**`Set_Required_Free_Memory`**: Sets the free memory, in K, that the "Insufficient memory" LBX error asks for.

## S10900.C

- <a id="unused_move_point_toward"></a>**`Unused_Move_Point_Toward`**: Moves the point (*x, *y) a distance of step straight toward (target_x, target_y), stopping on it rather than overshooting.
- <a id="approximate_distance"></a>**`Approximate_Distance`**: Approximate distance from (x1, y1) to (x2, y2), without wrap: the longer of the two axis distances plus half the shorter.
- <a id="wrapped_distance"></a>**`Wrapped_Distance`**: Distance in squares from (x1, y1) to (x2, y2), the longer axis distance, going the shorter way round a map that wraps east-west every width squares (60 overland).
- <a id="unused_get_line_path"></a>**`Unused_Get_Line_Path`**: Writes into path_xs/path_ys the squares of a straight line from (x1, y1) to (x2, y2), not counting the start, without wrap, and returns their count.
- <a id="get_wrapped_line_path"></a>**`Get_Wrapped_Line_Path`**: As Unused_Get_Line_Path, but going the shorter way round a map that wraps east-west every width squares (60 overland), with the x values brought back into 0..width-1.

## S117D0.ASM

Screen transitions of the unchained 320x200 mode: ways of bringing the back page's picture onto the shown page a piece at a time (a dissolve, wipes, slides and scrolls), a line copied from the back page, and a shifted copy of the screen stored in page 2.

Pages 0 and 1 are the screens (HARDWARE.INC: VGA_PAGE_PARAS): shown_page is the one shown, the other the back page; page 2 (A800h) is an off-screen store. The routines copy a plane at a time, reading through the graphics controller's read map and writing through the sequencer's map mask, so one byte moved is one pixel. Their state lives in words in this code segment.

- <a id="dissolve_to_back_page"></a>**`Dissolve_To_Back_Page`**: Dissolves the back page onto the shown page, pixel by pixel in a scattered order.
- <a id="dissolve_to_back_page_4_steps"></a>**`Dissolve_To_Back_Page_4_Steps`**: Dissolves the back page onto the shown page in four visible steps: Dissolve_To_Back_Page's dissolve, with a pause of about 3 timer ticks (Mark_Time, Wait_Ticks_After_Mark) between its four passes.
- <a id="left_to_right_wipe_to_back_page"></a>**`Left_To_Right_Wipe_To_Back_Page`**: Wipes the back page onto the shown page from left to right, one pixel column at a time: for each byte column 0 to 79, each of its four planes (pixels 4c to 4c+3) down all 200 rows, with a busy wait of 1000 LOOPs after each pixel column, so the speed depends on the CPU.
- <a id="vga_interlaced_slide_shift"></a>**`VGA_Interlaced_Slide_Shift`**: One step of the interlaced slide (Unused_Interlaced_Slide_To_Back): on the shown page, moves the odd rows 8 pixels (2 bytes per plane) left and the even rows 8 pixels right, in place.
- <a id="vga_interlaced_slide_fill"></a>**`VGA_Interlaced_Slide_Fill`**: Fills the edges VGA_Interlaced_Slide_Shift left behind at step ([bp+6]) of the interlaced slide, so that the back page slides onto the shown page: the even rows' left 2 bytes (per plane) from the back page's bytes 78 - 2*step and on, the odd rows' right 2 bytes from its bytes 2*step and on, of the same row.
- <a id="vga_banded_slide_shift"></a>**`VGA_Banded_Slide_Shift`**: VGA_Interlaced_Slide_Shift for a band of the shown page: moves the odd rows 8 pixels left and the even rows 8 pixels right, in place, for pairs ([bp+8]) row pairs from the even row at offset start ([bp+6], a multiple of 2 * VGA_ROW_BYTES).
- <a id="vga_banded_slide_fill"></a>**`VGA_Banded_Slide_Fill`**: VGA_Interlaced_Slide_Fill for VGA_Banded_Slide_Shift's band of pairs ([bp+0Ah]) row pairs from offset start ([bp+8]): fills the edges from the back page, with the band's first row pair at step ([bp+6]) and each later pair one step behind the one above it, so the slide's front is slanted.
- <a id="middle_out_wipe_to_back_page"></a>**`Middle_Out_Wipe_To_Back_Page`**: Wipes the back page onto the shown page from the middle outward, one pixel column at a time on each side: byte columns 40 to 79 on the right and, with each, its mirror 39 to 0 on the left, each plane (pixel) of the pair in turn down all 200 rows, with a busy wait of 2000 LOOPs after each, so the speed depends on the CPU.
- <a id="vga_copy_back_page_line"></a>**`VGA_Copy_Back_Page_Line`**: Copies the pixels of the line from (x1, y1) to (x2, y2) ([bp+6] to [bp+0Ch]) from the back page to the shown page; the wipes of Unused_Blinds_Wipe_To_Back_Page and Unused_Squares_Wipe_To_Back_Page are made of such lines.
- <a id="begin_screen_transition"></a>**`Begin_Screen_Transition`**: Begins a transition: saves DS (DGROUP) in transition_dgroup for End_Screen_Transition, which may be called with DS elsewhere, and holds off the mouse handler's cursor redraw (Hold_Cursor_Drawing), which would change the VGA's registers in mid-copy.
- <a id="end_screen_transition"></a>**`End_Screen_Transition`**: Ends a transition begun with Begin_Screen_Transition, once the shown page holds the back page's picture: draws the mouse cursor on the back page at the pointer, flips the pages so that it is shown (Flip_Screen_Pages), rubs the old cursor off the page now at the back, makes the background saved under the new cursor the shown page's, and restores the handler's cursor redraw.
- <a id="scroll_screen_left_step"></a>**`Scroll_Screen_Left_Step`**: One step of the scroll to the left (Unused_Scroll_Left_To_Back_Page): moves the shown page 8 pixels (2 bytes per plane) left, in place, and puts the back page's bytes 2*step and 2*step+1 (per plane) of each row at its right edge, so that after steps 0 to 39 the back page has scrolled in from the right.
- <a id="scroll_screen_right_step"></a>**`Scroll_Screen_Right_Step`**: One step of the scroll to the right (Unused_Scroll_Right_To_Back_Page): moves the shown page 8 pixels (2 bytes per plane) right, in place, and puts the back page's bytes 78 - 2*step and 79 - 2*step (per plane) of each row at its left edge, so that after steps 0 to 39 the back page has scrolled in from the left.
- <a id="copy_stored_screen_shifted"></a>**`Copy_Stored_Screen_Shifted`**: Copies the screen stored in page 2 (A800h) to the back page moved x ([bp+6]) pixels right and y ([bp+8]) pixels down.

## S19060.C

- <a id="get_mouse_input"></a>**`Get_Mouse_Input`**: Handles one key, click or press on the screen's controls, Get_Input's input with a mouse.
- <a id="start_recording"></a>**`Start_Recording`**: Starts recording the pointer and mouse buttons into an emptied recorder buffer, if Init_Recorder set one up.
- <a id="start_playback"></a>**`Start_Playback`**: Starts playing back the recording from its start, if Init_Recorder set up a recorder buffer.
- <a id="stop_recording_or_playback"></a>**`Stop_Recording_Or_Playback`**: Stops recording or playing back.
- <a id="init_recorder"></a>**`Init_Recorder`**: Sets up the recorder with a buffer of max_entries entries (4 bytes each), so that recordings can be made and played back; setting is kept in g_8292, which nothing reads.
- <a id="load_recording"></a>**`Load_Recording`**: Loads a recording from file_name into the recorder buffer (4 bytes an entry), finds its end, and leaves the recorder idle.
- <a id="save_recording"></a>**`Save_Recording`**: Saves the whole recorder buffer (4 bytes an entry) to file_name and leaves the recorder idle.
- <a id="disable_cancel"></a>**`Disable_Cancel`**: Stops Esc and a right-click from cancelling a screen with a mouse (Get_Mouse_Input returning -1): Esc then goes on to a screen's Esc hotkey, and a right-click picks the control under it, negated.
- <a id="enable_cancel"></a>**`Enable_Cancel`**: Lets Esc and a right-click cancel a screen again (Get_Mouse_Input returns -1 for them).
- <a id="enable_return_on_press"></a>**`Enable_Return_On_Press`**: Makes Get_Mouse_Input return a control as soon as it is pressed, without waiting for its release.
- <a id="disable_return_on_press"></a>**`Disable_Return_On_Press`**: Makes Get_Mouse_Input wait again for a pressed control's release.
- <a id="set_help_regions"></a>**`Set_Help_Regions`**: Makes a right-click inside one of the count regions show that region's help (Show_Help_At_Pointer); the regions are kept by address, not copied.
- <a id="clear_help_regions"></a>**`Clear_Help_Regions`**: Removes the help regions Set_Help_Regions set, so that a right-click shows no help.
- <a id="show_help_at_pointer"></a>**`Show_Help_At_Pointer`**: Shows the help of the first help region (Set_Help_Regions) under the pointer that has help, for a right-click (Get_Mouse_Input).
- <a id="get_control_width"></a>**`Get_Control_Width`**: Returns the width in pixels of control |control| (as Get_Mouse_Input returns it, negated for a right-click); 0 if there is no such control.
- <a id="get_control_height"></a>**`Get_Control_Height`**: Returns the height in pixels of control |control|; 0 if there is no such control.
- <a id="get_click_x"></a>**`Get_Click_X`**: Returns the pointer x of the last click on a control with a mouse (click_x).
- <a id="get_click_y"></a>**`Get_Click_Y`**: Returns the pointer y of the last click on a control with a mouse (click_y).
- <a id="get_click_button"></a>**`Get_Click_Button`**: Returns the mouse buttons of the last click on a control (click_button: 1 left, 2 right, 3 both).
- <a id="get_pressed_control"></a>**`Get_Pressed_Control`**: Returns the control held pressed under the pointer (pressed_control), 0 for none, so that a screen's redraw routine can draw it pressed.
- <a id="get_keyboard_input"></a>**`Get_Keyboard_Input`**: Without a mouse, Get_Input's input: handles one key on the screen's controls, as Get_Mouse_Input does for the mouse.
- <a id="read_control_key"></a>**`Read_Control_Key`**: Reads a key and finds the control it picks: the next with that hotkey after the one it last picked (moving the keyboard pointer to it), the next key of a key string typed with Alt (whose keys are the Alt+letter codes less 0x5F), or, for a direction key, the control Move_To_Control_In_Direction moves to.
- <a id="find_control_in_direction"></a>**`Find_Control_In_Direction`**: For a direction key: the selectable control (no key, no grid) nearest (x, y) along (dir_x, dir_y) or else within a cone, other than from_control; from_control if none lies that way, 0 if no control is selectable.
- <a id="move_pointer_to_control"></a>**`Move_Pointer_To_Control`**: Without a mouse, moves the keyboard pointer to the centre of the control, if that is on the screen.
- <a id="find_control_at_pointer"></a>**`Find_Control_At_Pointer`**: Returns the first control whose rectangle holds the pointer's hot spot (setting the cursor shape for the point and cursor_hotspot), 0 for none.
- <a id="get_hovered_control"></a>**`Get_Hovered_Control`**: Returns the control under the pointer, as a screen's redraw shows it hovered: a set-value area stores its value and gives its return value, a list entry that cannot be selected gives 0, and a grid stores the cell under the pointer (unless a grid is highlighted).
- <a id="unused_wait_for_key"></a>**`Unused_Wait_For_Key`**: Waits for a key and returns the game's code for it (Read_Game_Key).
- <a id="flush_input"></a>**`Flush_Input`**: Throws away pending input: forgets the pressed control, reads away every waiting key and, with a mouse, redraws the screen until the buttons are released and drops the click.
- <a id="wait_for_input"></a>**`Wait_For_Input`**: Waits for a key or, with a mouse, a click, redrawing the screen meanwhile with its controls set aside (the debug keys still act), as after a message box, help page or spell's animation.
- <a id="move_to_control_in_direction"></a>**`Move_To_Control_In_Direction`**: For a direction (L, R, U, D, or W X Y Z for up-left, up-right, down-left, down-right) moves the keyboard pointer to the nearest control that way from the one under it (up and down in a list step along its entries, Move_To_Adjacent_List_Entry) and returns that control, else the one under the pointer.
- <a id="edit_text_entry"></a>**`Edit_Text_Entry`**: Lets the player edit text entry control `control` in place (arrows, Backspace, Del, typing up to its max_len characters and its width) until Enter, Esc or a click, and stores the text back.
- <a id="edit_text"></a>**`Edit_Text`**: Lets the player type or edit `text` in a text entry box at x, y, the only control (as Edit_Text_Entry, the box added by Add_Text_Entry with these arguments).
- <a id="draw_text_entry"></a>**`Draw_Text_Entry`**: Draws a frame of the screen with text entry control `control` showing `text`: its background colour (0 none), the cursor at text_entry_cursor in its cursor style and colours, and the text.
- <a id="add_text_entry"></a>**`Add_Text_Entry`**: Adds a text entry control (type 4) for `text`, width wide and a line of the current font high, edited in place (Edit_Text_Entry) when picked.
- <a id="add_text_field"></a>**`Add_Text_Field`**: Adds a text field control (type 11) for `text`, typed into while picked (Get_Mouse_Input), with no key.
- <a id="shorten_control"></a>**`Shorten_Control`**: Moves the bottom edge of control `control` up one pixel.
- <a id="add_list_entry"></a>**`Add_List_Entry`**: Adds a list entry control (type 10) for the string at `text`, shown selected (boxed by Draw_Rectangle_Effect with the highlight arguments) while the int at `selection` holds `value`.
- <a id="add_key_string"></a>**`Add_Key_String`**: Adds a key string control: off screen, picked by typing the keys of `keys` (such as "RVL") in turn; it starts at the first key.
- <a id="add_picture_area"></a>**`Add_Picture_Area`**: Adds a picture area control (type 5): a click area at x, y the size of `picture`, which it does not draw, also picked by the key *key.
- <a id="add_clipped_picture_area"></a>**`Add_Clipped_Picture_Area`**: Add_Picture_Area with the area clipped to the clip window; -10000, and no control, if the picture lies wholly outside it.
- <a id="set_pressed_text_offset"></a>**`Set_Pressed_Text_Offset`**: Sets how far a pressed button's text is drawn from its centre.
- <a id="init_button_control"></a>**`Init_Button_Control`**: Fills in the next control, without adding it, as a button at x, y: the size of `picture` (its first frame drawn up, its second pressed), with `label` centred on it in the current font.
- <a id="add_button"></a>**`Add_Button`**: Adds a button (type 0), drawn pressed while it is highlighted.
- <a id="add_toggle_button"></a>**`Add_Toggle_Button`**: Adds a toggle button (type 1): picking it flips the int at address `variable` between 0 and 1, and it is drawn pressed while that is nonzero.
- <a id="add_latching_button"></a>**`Add_Latching_Button`**: Adds a latching button (type 2): picking it sets the int at address `variable` to 1; while that is nonzero it is drawn pressed and picking it does nothing.
- <a id="add_radio_button"></a>**`Add_Radio_Button`**: Adds a radio button (type 3): highlighting it stores `value` in the int at address `variable`, and it is drawn pressed while that holds its value.
- <a id="add_click_area"></a>**`Add_Click_Area`**: Adds a click area control over the rectangle (x1, y1)-(x2, y2), also picked by the key *key, with HELP.LBX record help_entry (-1 for none).
- <a id="add_clipped_click_area"></a>**`Add_Clipped_Click_Area`**: Add_Click_Area with the rectangle clipped to the clip window; -10000, and no control, if it lies wholly outside.
- <a id="add_hotkey"></a>**`Add_Hotkey`**: Adds a click area off screen, so that only the key *key picks it.
- <a id="add_set_value_area"></a>**`Add_Set_Value_Area`**: Adds a click area over (x1, y1)-(x2, y2) that, when picked, stores value in the int at address `variable` and makes Get_Input return return_value rather than its index.
- <a id="add_grid_control"></a>**`Add_Grid_Control`**: Adds a grid control of cols x rows cells, each cell_width x cell_height, at x, y; a click stores the cell's column and row at *col and *row.
- <a id="add_slider_control"></a>**`Add_Slider_Control`**: Adds a slider control for the int *value in the data segment (Add_Far_Slider_Control with segment 0).
- <a id="add_far_slider_control"></a>**`Add_Far_Slider_Control`**: Adds a slider control w x h at x, y for the int at value_seg:value (DS if 0): the slider's ends stand for range_min..range_max, the value is kept within min_value..max_value.
- <a id="set_slider_from_pointer"></a>**`Set_Slider_From_Pointer`**: Sets the slider control's value from the pointer: its place along the slider (left to right, or bottom to top) scaled to the slider's range, kept within its minimum and maximum.
- <a id="raise_slider_value"></a>**`Raise_Slider_Value`**: The '+' key on slider control n: raises its value by 5 percent of the slider's range, not above its maximum.
- <a id="lower_slider_value"></a>**`Lower_Slider_Value`**: The '-' key on slider control n: lowers its value by 5 percent of the slider's range, not below its minimum.
- <a id="clear_controls"></a>**`Clear_Controls`**: Empties the control table, keeping only entry 0, and forgets the highlighted and pressed controls and the active text field.
- <a id="set_list_color_set_1"></a>**`Set_List_Color_Set_1`**: Sets list_color_set_1, the list entries' colour set for colour block 1 (Set_Font's color_set_1), to color_set if it is 1 to 14, else to 0.
- <a id="run_scrolling_list"></a>**`Run_Scrolling_List`**: Runs a scrolling list: shows `rows` of the list's entries (strings `stride` bytes apart at `list`, ended by an empty one; `selectable` flags each, 0 for all) under the title, with page up and page down buttons, scrolling a line when the keys step past either end, until an entry is picked or Esc.
- <a id="run_list_menu"></a>**`Run_List_Menu`**: Runs a list menu: shows every entry of the list (strings `stride` bytes apart at `list`, ended by an empty one; `selectable` flags each, 0 for all) under the title until a selectable entry is picked or Esc.
- <a id="disable_list_hover_select"></a>**`Disable_List_Hover_Select`**: Stops the next list (Run_List_Menu, Run_Scrolling_List) selecting the entry under the pointer, by clearing list_hover_selects, which the list sets again as it ends.
- <a id="move_to_adjacent_list_entry"></a>**`Move_To_Adjacent_List_Entry`**: The up and down keys, diagonals too, in a list (Move_To_Control_In_Direction): steps to the next (direction 1, down) or previous (-1, up) selectable list entry from the one under the pointer (or from the list's selection), wrapping round, or, for a scrolling list (list_scrolls), asks it to scroll at an end (list_scroll 1 or -1); moves the pointer to the entry and selects it, unless the pointer is 
- <a id="clear_controls_after"></a>**`Clear_Controls_After`**: Drops every control added after control n, so a screen loop can add its changing controls again.
- <a id="get_control_count"></a>**`Get_Control_Count`**: Returns the number of entries in the control table, entry 0 included: the index the next control added gets.
- <a id="init_input"></a>**`Init_Input`**: At start-up, sets up the screens' controls: allocates the control table and takes input from the mouse (input_mode 1, if a mouse driver is found) or from the keyboard alone (0 or 2).
- <a id="get_input"></a>**`Get_Input`**: Reads one input on the screen's controls, the mouse's (Get_Mouse_Input) or else the keyboard's (Get_Keyboard_Input), and draws on the back page again.
- <a id="set_input_delay"></a>**`Set_Input_Delay`**: Makes Get_Input skip input for its next `delay` calls and drops any pending click, so a click that opened a screen does not act on it too.
- <a id="get_input_delay"></a>**`Get_Input_Delay`**: Returns input_delay, the calls to Get_Input left before it reads input again.
- <a id="disable_list_entry"></a>**`Disable_List_Entry`**: Makes list entry control n unselectable; other kinds of control are left alone.
- <a id="enable_list_entry"></a>**`Enable_List_Entry`**: Makes list entry control n selectable again; other kinds of control are left alone.
- <a id="draw_controls"></a>**`Draw_Controls`**: Draws the screen's controls on the back page, each by its type (the highlighted one by Set_Control_Highlight), keeping sliders' values in range and blinking the text field's cursor; the debug keys ` and ~ outline the controls and the help regions.
- <a id="set_control_highlight"></a>**`Set_Control_Highlight`**: Draws control n highlighted (pressed) or not and does what highlighting it does: sets the variable of a radio button, list entry or set value area, picks a grid cell or sets a slider from the pointer, or edits a text entry.
- <a id="highlight_control"></a>**`Highlight_Control`**: Makes control n, which the pointer at (x, y) is over or a hotkey picked, the highlighted one: unhighlights the old one and highlights n by Set_Control_Highlight, then redraws the pointer at (x, y).
- <a id="set_list_title_help"></a>**`Set_List_Title_Help`**: Gives the title control of the lists (Run_List_Menu, Run_Scrolling_List) the HELP.LBX record help_entry.
- <a id="clear_list_title_help"></a>**`Clear_List_Title_Help`**: Takes the help off the lists' title control again.
- <a id="set_redraw_routine"></a>**`Set_Redraw_Routine`**: Makes `draw` the screen's redraw routine, which Redraw_Screen_Quick and Redraw_Screen call before each frame, and turns it on; a frame then lasts `ticks` timer ticks (1 to 9, else 2).
- <a id="save_redraw_routine"></a>**`Save_Redraw_Routine`**: Remembers the redraw routine, so a pop-up can set its own and Restore_Redraw_Routine bring it back.
- <a id="restore_redraw_routine"></a>**`Restore_Redraw_Routine`**: Brings back the redraw routine Save_Redraw_Routine remembered and turns it on.
- <a id="disable_redraw_routine"></a>**`Disable_Redraw_Routine`**: Stops the redraw routine being called.
- <a id="enable_redraw_routine"></a>**`Enable_Redraw_Routine`**: Has the redraw routine called again.
- <a id="call_redraw_routine"></a>**`Call_Redraw_Routine`**: Draws the current screen with the routine Set_Redraw_Routine set, if redraw_on is set.
- <a id="redraw_screen_quick"></a>**`Redraw_Screen_Quick`**: Redraw_Screen for a frame of one timer tick: redraws the screen (its redraw routine, if on) with the controls and shows it.
- <a id="redraw_screen"></a>**`Redraw_Screen`**: Draws a frame of the screen: its redraw routine (if on), the palette, the controls and the pointer, shown by a page flip; with the redraw routine on, the frame lasts redraw_ticks timer ticks.
- <a id="reset_controls"></a>**`Reset_Controls`**: Empties the control table and drops any pending click, skipping input for one call of Get_Input.
- <a id="draw_controls_and_flip"></a>**`Draw_Controls_And_Flip`**: Draws the controls (Draw_Controls) and the pointer on the back page and flips the pages to show it, then takes the pointer off the page now behind.

## S7C8F0.C

The Hall of Fame screen: the ten best final scores, with each wizard's name and race.

- <a id="run_hall_of_fame_screen"></a>**`Run_Hall_Of_Fame_Screen`**: Shows the Hall of Fame screen (from the main menu, or after the final score) until a click or Esc, with the mouse pointer hidden, then restores the game palette and clears the screen.
- <a id="draw_hall_of_fame"></a>**`Draw_Hall_Of_Fame`**: Draws the Hall of Fame screen: its title, then for each entry with a score its rank, the wizard's name and race, the score, and the score as a percentage of 8000.

## S9FE90.C

- <a id="run_settings_screen"></a>**`Run_Settings_Screen`**: Runs the settings screen: loads MAGIC.SET (or the defaults), lets the player toggle each option, and writes MAGIC.SET back on OK; Esc leaves without writing, though the toggles stay in effect.
- <a id="draw_settings_screen"></a>**`Draw_Settings_Screen`**: Draws the settings screen: each option's on or off mark and name, the group headings, and the OK button, drawn pressed while it is held.
- <a id="load_settings_file"></a>**`Load_Settings_File`**: Loads the settings and Hall of Fame from MAGIC.SET, writing the defaults if it is missing or the wrong size; turns a bad Movement Animations or Raze City on, and clears the Hall of Fame and writes MAGIC.SET again when its top score is 0.
- <a id="reset_settings_and_hall_of_fame"></a>**`Reset_Settings_And_Hall_Of_Fame`**: Sets MAGIC.SET's settings to their defaults (options on but Strategic Combat Only; Intro, 4 opponents, medium land, normal magic), marks every save slot empty and clears the Hall of Fame.
- <a id="set_settings_screen_help"></a>**`Set_Settings_Screen_Help`**: Sets the settings screen's help: its 21 regions from HLPENTRY.LBX entry 34.

## SD4040.C

Path finding on the 60 x 40 map of squares: cheapest paths over a small grid of step costs (0xFF impassable), relaxed until nothing changes; routes over the 12 x 8 grid of 5 x 5 blocks through the exits each block opens; and long paths found block by block along such a route. The map wraps east-west and ends at the north and south edges.

- <a id="find_cheapest_grid_path"></a>**`Find_Cheapest_Grid_Path`**: Finds the cheapest 8-way path from the start to the goal on a width x height grid of step costs (0xFF impassable), writes its cells after the start into path_xs/path_ys, returns its length or 0.
- <a id="unused_find_map_path"></a>**`Unused_Find_Map_Path`**: Finds a path between map squares on the 60 x 40 square_costs (0xFF impassable), block by block along a route of 5 x 5 blocks (a straight line if straight_route is 1, else through block_exits), writing each step's square and cost; stops once moves + 6 are spent, returns the steps or 0.
- <a id="find_local_map_path"></a>**`Find_Local_Map_Path`**: Finds the cheapest path between map squares within the 3 x 3 blocks round the start's 5 x 5 block, on the 60 x 40 square_costs (0xFF impassable); writes it into path_xs/path_ys, returns its length or 0.
- <a id="find_block_route"></a>**`Find_Block_Route`**: Finds the shortest route from block to block on the 12 x 8 grid of 5 x 5 blocks through the exits block_exits opens; writes it from the start into route_xs/route_ys, returns its length or 0.
- <a id="get_block_edge_squares"></a>**`Get_Block_Edge_Squares`**: Lists in edge_xs/edge_ys the passable squares (cost not 0xFF) on the edge of 5 x 5 block (block_x, block_y) that faces the next block, middle first; returns how many.

## SD5540.C

The game's start-up memory allocation, shared by WIZARDS.EXE and MAGIC.EXE.

- <a id="allocate_game_data"></a>**`Allocate_Game_Data`**: Allocates the game's memory at start-up: its EMM handles, the screen, picture and music buffers, the map layers, the path and city area tables, and the city, hero, unit, node, site, event, item and spell tables, and points the AI's per-player tables at their buffers; the screen space gets 0x203 blocks (paragraphs) more than the caller asks for.

## I060B0.C

- <a id="main"></a>**`main`**: ITEMMAKE.EXE's start: reads CONFIG.MOM and MAGIC.SET, starts the sound drivers, loads ITEMDATA.LBX's 250 premade items through the item editor, runs the editor and writes the items back.
- <a id="load_spell_list_pictures"></a>**`Load_Spell_List_Pictures`**: Loads the embed spell list's pictures: its background (SPECIAL2.LBX entry 34) and its previous and next page arrows (35, 36).
- <a id="init_item_editor"></a>**`Init_Item_Editor`**: Sets up the item editor: allocates its power lists, loads the 67 item powers of ITEMPOW.LBX, draws its background (SPELLSCR.LBX entry 13) and keeps it on page 2, and loads its buttons.
- <a id="draw_item_editor"></a>**`Draw_Item_Editor`**: Draws the item editor screen: the three columns of item powers, chosen ones lit, a bonus as "+n" right-aligned before its word, the embedded spell with its charges; the cost, the item number and the item's glowing picture.
- <a id="make_item_name"></a>**`Make_Item_Name`**: Makes the edited item's name from its type and chosen powers, as "+2 Sword of Flight" or "Staff of Fireball x3"; picture, the item's ITEMS.LBX picture, tells a Misc item's kind.
- <a id="calculate_item_cost"></a>**`Calculate_Item_Cost`**: Returns the edited item's cost in mana: its type's base cost plus each chosen power's, an embedded spell's being 20 times its casting cost per charge.
- <a id="list_embeddable_spells"></a>**`List_Embeddable_Spells`**: Lists in embeddable_spells the spells that may be embedded in an item, taking 40 from each of the five realms and Arcane, and counts them in num_embeddable_spells.
- <a id="add_item_editor_controls"></a>**`Add_Item_Editor_Controls`**: Sets up the item editor's controls: the name field, the ten item type buttons (the edited type's lit), Done, the picture and item arrows, the scroll arrows and a click area per power.
- <a id="run_item_editor"></a>**`Run_Item_Editor`**: Runs the item editor over the 250 items: steps between items and pictures, switches item type, toggles powers (one per group, at most four, a spell via Choose_Spell_To_Embed), keeps the cost current, and returns it once Done is clicked.
- <a id="store_edited_item"></a>**`Store_Edited_Item`**: Writes the editor's item back into its item_data record: name, picture, type and slot, cost, the bonuses and other chosen powers, spell books needed and whether it is an artifact.
- <a id="load_edited_item"></a>**`Load_Edited_Item`**: Loads item_data[cur_item] into the editor: its type, picture and name, its bonuses and powers as chosen_powers, the listed powers marked chosen, and its cost.
- <a id="list_item_powers"></a>**`List_Item_Powers`**: Lists in listed_powers the item powers the edited item's type allows: the bonuses (0-32) in columns 0 and 1, a -1 gap between groups, the other powers in column 2; returns how many.
- <a id="draw_embed_spell_list"></a>**`Draw_Embed_Spell_List`**: Draws the item editor's spell list for an embedded spell, over the dimmed editor: up to 26 spell names in two columns of 13 from first_spell_entry on, and the Charges box beside the chosen entry, chosen_spell_entry.
- <a id="choose_spell_to_embed"></a>**`Choose_Spell_To_Embed`**: Runs the spell list for embedding a spell in the edited item: pages through the spells 26 at a time, sets the item's spell and then, from the four Charges buttons, its charges (1-4).
- <a id="unused_add_premade_item"></a>**`Unused_Add_Premade_Item`**: Gives out premade item premade_item, as the game does: marks it used, loads its ITEMDATA.LBX record into item_data[132] and adds a copy of it with Add_Item.
- <a id="add_item"></a>**`Add_Item`**: Copies item item_idx into the first unused item_data record of 0-132 (132 itself being the record Unused_Add_Premade_Item fills); returns the new item's index, or -1 if none is free.
- <a id="unused_choose_premade_item"></a>**`Unused_Choose_Premade_Item`**: Chooses at random a premade ITEMDATA.LBX item not yet given out whose required spell books are within spell_books (by realm) and whose cost is within max_cost (0: any); returns its index.
- <a id="unused_delete_item"></a>**`Unused_Delete_Item`**: Deletes an item: a cost of 0 marks its item_data record unused.
- <a id="unused_play_button_click_sound"></a>**`Unused_Play_Button_Click_Sound`**: Plays the button click sound (SOUNDFX.LBX entry 2); unlike WIZARDS.EXE's Play_Click_Sound it does not check the Sound Effects setting.
- <a id="play_warning_sound"></a>**`Play_Warning_Sound`**: Plays the warning sound (SOUNDFX.LBX entry 0); unlike WIZARDS.EXE's Play_Warning_Sound it does not check the Sound Effects setting.
- <a id="unused_play_button_click_sound_2"></a>**`Unused_Play_Button_Click_Sound_2`**: Plays the button click sound, the same as Unused_Play_Button_Click_Sound (as WIZARDS.EXE has Play_Click_Sound_2 beside Play_Click_Sound); nothing in ITEMMAKE.EXE calls either.
- <a id="show_back_page"></a>**`Show_Back_Page`**: Shows the back page with the transition itemmake_screen_transition asks for (0 plain flip, 1 wipe, 2 fade in, 3 dissolve, 4 zoom), resets it, and prints the frame's ticks if show_frame_time.
- <a id="fade_out_4_steps"></a>**`Fade_Out_4_Steps`**: Fades the whole screen to black in four steps of 25%, one tick each.
- <a id="fade_in_4_steps"></a>**`Fade_In_4_Steps`**: Fades the whole screen in from black in four steps (75%, 50%, 25%, 0% faded), one tick each; it starts at 75%, as if the screen were already black.
- <a id="load_item_editor_sounds"></a>**`Load_Item_Editor_Sounds`**: Loads the item editor's sound effects: the warning sound (SOUNDFX.LBX entry 0) and the button click sound (entry 2).
- <a id="step_item_glow"></a>**`Step_Item_Glow`**: Advances the item picture's glow, itemmake_item_glow_step, one frame every second call.
- <a id="draw_glowing_item_picture"></a>**`Draw_Glowing_Item_Picture`**: Draws the item editor's item picture, itemmake_item_pictures[shown_item_picture], into the 19x19 bitmap and, if the item has an item power (shown_item_powers), outlines it in the glow of the realm of the first power found (itemmake_realm_glow_colors, frame itemmake_item_glow_step).
- <a id="unused_item_stub_1"></a>**`Unused_Item_Stub_1`**: Does nothing; nothing in ITEMMAKE.EXE calls it.
- <a id="unused_item_stub_2"></a>**`Unused_Item_Stub_2`**: Does nothing; nothing in ITEMMAKE.EXE calls it.
- <a id="unused_discard_input"></a>**`Unused_Discard_Input`**: Reads one input and throws it away; nothing in ITEMMAKE.EXE calls it.
- <a id="load_game_settings"></a>**`Load_Game_Settings`**: Loads the game settings and save slots from MAGIC.SET, or, if there is none, sets them to their defaults and writes a new MAGIC.SET.
- <a id="default_game_settings"></a>**`Default_Game_Settings`**: Sets MAGIC.SET's settings to their defaults (options off; Intro, 4 opponents, medium land, normal magic) and marks every save slot empty.
- <a id="empty_expanding_help_off_hook"></a>**`Empty_Expanding_Help_Off_Hook`**: Empty: in WIZARDS.EXE and MAGIC.EXE called by Zoom_Window_To (Expanding Help's zoom of a window) instead of zooming when Expanding Help is off; not called here.
- <a id="empty_window_zoom_start_hook"></a>**`Empty_Window_Zoom_Start_Hook`**: Empty: in WIZARDS.EXE and MAGIC.EXE called by Zoom_Window_To (Expanding Help's zoom of a window) just before its five steps; not called here.

## I0CF70.C

- [`Near_Allocate_Mark`](#near_allocate_mark): the same code as in `S07AA0.C`.
- [`Near_Allocate_Undo`](#near_allocate_undo): the same code as in `S07AA0.C`.
- [`Near_Allocate_Reset`](#near_allocate_reset): the same code as in `S07AA0.C`.
- [`Near_Allocate_First`](#near_allocate_first): the same code as in `S07AA0.C`.
- [`Near_Allocate_Next`](#near_allocate_next): the same code as in `S07AA0.C`.
- [`Near_Allocation_Error`](#near_allocation_error): the same code as in `S07AA0.C`.
- [`Allocate_Far_Space`](#allocate_far_space): the same code as in `S07AA0.C`.
- [`Allocate_Space_No_Header`](#allocate_space_no_header): the same code as in `S07AA0.C`.
- [`Allocate_Entry_Space`](#allocate_entry_space): the same code as in `S07AA0.C`.
- [`Mark_Space`](#mark_space): the same code as in `S07AA0.C`.
- [`Undo_Space_To_Mark`](#undo_space_to_mark): the same code as in `S07AA0.C`.
- [`Allocate_First_Space_Block`](#allocate_first_space_block): the same code as in `S07AA0.C`.
- [`Reset_Space`](#reset_space): the same code as in `S07AA0.C`.
- [`Allocate_Next_Space_Block`](#allocate_next_space_block): the same code as in `S07AA0.C`.
- [`Space_Free_Blocks`](#space_free_blocks): the same code as in `S07AA0.C`.
- [`Segment_To_Far_Pointer`](#segment_to_far_pointer): the same code as in `S07AA0.C`.
- [`Unused_Make_Far_Address`](#unused_make_far_address): the same code as in `S07AA0.C`.
- [`Unused_Release_Space`](#unused_release_space): the same code as in `S07AA0.C`.
- [`Allocation_Error`](#allocation_error): the same code as in `S07AA0.C`.

## I0D6B0.C

- [`Load_LBX_Entry`](#load_lbx_entry): the same code as in `S08240.C`.
- [`Load_LBX_Entry_Into_Space`](#load_lbx_entry_into_space): the same code as in `S08240.C`.
- [`Append_LBX_Entry_To_Space`](#append_lbx_entry_to_space): the same code as in `S08240.C`.
- [`Load_LBX_Records`](#load_lbx_records): the same code as in `S08240.C`.
- [`Unused_Load_Records_Into_Space`](#unused_load_records_into_space): the same code as in `S08240.C`.
- [`Unused_Append_Records_To_Space`](#unused_append_records_to_space): the same code as in `S08240.C`.
- [`Unused_Load_Header2_LBX_Entry`](#unused_load_header2_lbx_entry): the same code as in `S08240.C`.
- [`Unused_Load_Header2_Into_Space`](#unused_load_header2_into_space): the same code as in `S08240.C`.
- [`Unused_Append_Header2_To_Space`](#unused_append_header2_to_space): the same code as in `S08240.C`.
- [`Load_LBX_Entry_By_Mode`](#load_lbx_entry_by_mode): the same code as in `S08240.C`.
- [`Load_LBX_Records_By_Mode`](#load_lbx_records_by_mode): the same code as in `S08240.C`.
- [`Load_LBX_Records_To_Buffer`](#load_lbx_records_to_buffer): the same code as in `S08240.C`.
- [`Open_LBX_Entry`](#open_lbx_entry): the same code as in `S08240.C`.
- [`Quit_With_LBX_Error`](#quit_with_lbx_error): the same code as in `S08240.C`.
- [`Normalize_LBX_Name`](#normalize_lbx_name): the same code as in `S08240.C`.
- [`Set_Required_Free_Memory`](#set_required_free_memory): the same code as in `S08240.C`.

## I1DB90.C

- [`Get_Mouse_Input`](#get_mouse_input): the same code as in `S19060.C`.
- [`Start_Recording`](#start_recording): the same code as in `S19060.C`.
- [`Start_Playback`](#start_playback): the same code as in `S19060.C`.
- [`Stop_Recording_Or_Playback`](#stop_recording_or_playback): the same code as in `S19060.C`.
- [`Init_Recorder`](#init_recorder): the same code as in `S19060.C`.
- [`Load_Recording`](#load_recording): the same code as in `S19060.C`.
- [`Save_Recording`](#save_recording): the same code as in `S19060.C`.
- [`Disable_Cancel`](#disable_cancel): the same code as in `S19060.C`.
- [`Enable_Cancel`](#enable_cancel): the same code as in `S19060.C`.
- [`Enable_Return_On_Press`](#enable_return_on_press): the same code as in `S19060.C`.
- [`Disable_Return_On_Press`](#disable_return_on_press): the same code as in `S19060.C`.
- [`Set_Help_Regions`](#set_help_regions): the same code as in `S19060.C`.
- [`Clear_Help_Regions`](#clear_help_regions): the same code as in `S19060.C`.
- [`Show_Help_At_Pointer`](#show_help_at_pointer): the same code as in `S19060.C`.
- [`Get_Control_Width`](#get_control_width): the same code as in `S19060.C`.
- [`Get_Control_Height`](#get_control_height): the same code as in `S19060.C`.
- [`Get_Click_X`](#get_click_x): the same code as in `S19060.C`.
- [`Get_Click_Y`](#get_click_y): the same code as in `S19060.C`.
- [`Get_Click_Button`](#get_click_button): the same code as in `S19060.C`.
- [`Get_Pressed_Control`](#get_pressed_control): the same code as in `S19060.C`.
- [`Get_Keyboard_Input`](#get_keyboard_input): the same code as in `S19060.C`.
- [`Read_Control_Key`](#read_control_key): the same code as in `S19060.C`.
- [`Find_Control_In_Direction`](#find_control_in_direction): the same code as in `S19060.C`.
- [`Move_Pointer_To_Control`](#move_pointer_to_control): the same code as in `S19060.C`.
- [`Find_Control_At_Pointer`](#find_control_at_pointer): the same code as in `S19060.C`.
- [`Get_Hovered_Control`](#get_hovered_control): the same code as in `S19060.C`.
- [`Unused_Wait_For_Key`](#unused_wait_for_key): the same code as in `S19060.C`.
- [`Flush_Input`](#flush_input): the same code as in `S19060.C`.
- [`Wait_For_Input`](#wait_for_input): the same code as in `S19060.C`.
- [`Move_To_Control_In_Direction`](#move_to_control_in_direction): the same code as in `S19060.C`.
- [`Edit_Text_Entry`](#edit_text_entry): the same code as in `S19060.C`.
- [`Edit_Text`](#edit_text): the same code as in `S19060.C`.
- [`Draw_Text_Entry`](#draw_text_entry): the same code as in `S19060.C`.
- [`Add_Text_Entry`](#add_text_entry): the same code as in `S19060.C`.
- [`Add_Text_Field`](#add_text_field): the same code as in `S19060.C`.
- [`Shorten_Control`](#shorten_control): the same code as in `S19060.C`.
- [`Add_List_Entry`](#add_list_entry): the same code as in `S19060.C`.
- [`Add_Key_String`](#add_key_string): the same code as in `S19060.C`.
- [`Add_Picture_Area`](#add_picture_area): the same code as in `S19060.C`.
- [`Add_Clipped_Picture_Area`](#add_clipped_picture_area): the same code as in `S19060.C`.
- [`Set_Pressed_Text_Offset`](#set_pressed_text_offset): the same code as in `S19060.C`.
- [`Init_Button_Control`](#init_button_control): the same code as in `S19060.C`.
- [`Add_Button`](#add_button): the same code as in `S19060.C`.
- [`Add_Toggle_Button`](#add_toggle_button): the same code as in `S19060.C`.
- [`Add_Latching_Button`](#add_latching_button): the same code as in `S19060.C`.
- [`Add_Radio_Button`](#add_radio_button): the same code as in `S19060.C`.
- [`Add_Click_Area`](#add_click_area): the same code as in `S19060.C`.
- [`Add_Clipped_Click_Area`](#add_clipped_click_area): the same code as in `S19060.C`.
- [`Add_Hotkey`](#add_hotkey): the same code as in `S19060.C`.
- [`Add_Set_Value_Area`](#add_set_value_area): the same code as in `S19060.C`.
- [`Add_Grid_Control`](#add_grid_control): the same code as in `S19060.C`.
- [`Add_Slider_Control`](#add_slider_control): the same code as in `S19060.C`.
- [`Add_Far_Slider_Control`](#add_far_slider_control): the same code as in `S19060.C`.
- [`Set_Slider_From_Pointer`](#set_slider_from_pointer): the same code as in `S19060.C`.
- [`Raise_Slider_Value`](#raise_slider_value): the same code as in `S19060.C`.
- [`Lower_Slider_Value`](#lower_slider_value): the same code as in `S19060.C`.
- [`Clear_Controls`](#clear_controls): the same code as in `S19060.C`.
- [`Set_List_Color_Set_1`](#set_list_color_set_1): the same code as in `S19060.C`.
- [`Run_Scrolling_List`](#run_scrolling_list): the same code as in `S19060.C`.
- [`Run_List_Menu`](#run_list_menu): the same code as in `S19060.C`.
- [`Disable_List_Hover_Select`](#disable_list_hover_select): the same code as in `S19060.C`.
- [`Move_To_Adjacent_List_Entry`](#move_to_adjacent_list_entry): the same code as in `S19060.C`.
- [`Clear_Controls_After`](#clear_controls_after): the same code as in `S19060.C`.
- [`Get_Control_Count`](#get_control_count): the same code as in `S19060.C`.
- [`Init_Input`](#init_input): the same code as in `S19060.C`.
- [`Get_Input`](#get_input): the same code as in `S19060.C`.
- [`Set_Input_Delay`](#set_input_delay): the same code as in `S19060.C`.
- [`Get_Input_Delay`](#get_input_delay): the same code as in `S19060.C`.
- [`Disable_List_Entry`](#disable_list_entry): the same code as in `S19060.C`.
- [`Enable_List_Entry`](#enable_list_entry): the same code as in `S19060.C`.
- [`Draw_Controls`](#draw_controls): the same code as in `S19060.C`.
- [`Set_Control_Highlight`](#set_control_highlight): the same code as in `S19060.C`.
- [`Highlight_Control`](#highlight_control): the same code as in `S19060.C`.
- [`Set_List_Title_Help`](#set_list_title_help): the same code as in `S19060.C`.
- [`Clear_List_Title_Help`](#clear_list_title_help): the same code as in `S19060.C`.
- [`Set_Redraw_Routine`](#set_redraw_routine): the same code as in `S19060.C`.
- [`Save_Redraw_Routine`](#save_redraw_routine): the same code as in `S19060.C`.
- [`Restore_Redraw_Routine`](#restore_redraw_routine): the same code as in `S19060.C`.
- [`Disable_Redraw_Routine`](#disable_redraw_routine): the same code as in `S19060.C`.
- [`Enable_Redraw_Routine`](#enable_redraw_routine): the same code as in `S19060.C`.
- [`Call_Redraw_Routine`](#call_redraw_routine): the same code as in `S19060.C`.
- [`Redraw_Screen_Quick`](#redraw_screen_quick): the same code as in `S19060.C`.
- [`Redraw_Screen`](#redraw_screen): the same code as in `S19060.C`.
- [`Reset_Controls`](#reset_controls): the same code as in `S19060.C`.
- [`Draw_Controls_And_Flip`](#draw_controls_and_flip): the same code as in `S19060.C`.

## M05A00.C

MAGIC.EXE's start and main menu: reading CONFIG.MOM and the settings, starting the drivers, loading the menu's pictures and the wizard portraits, and running the menu until the player quits.

- [`main`](#main): the same code as in `I060B0.C`.
- [`Play_Warning_Sound`](#play_warning_sound): the same code as in `I060B0.C`.
- <a id="run_main_menu_until_quit"></a>**`Run_Main_Menu_Until_Quit`**: Runs the main menu until the player quits: Continue starts SAVE9.GAM in WIZARDS.EXE, Load, New Game and Hall of Fame run their screens and come back here; Quit ends the game.
- <a id="load_main_menu_and_portraits"></a>**`Load_Main_Menu_And_Portraits`**: Loads the main menu's pictures (MAINSCRN's title animation and background, VORTEX's five buttons) and the fourteen wizard portraits, and puts MAINSCRN, WIZARDS and SPELLDAT in reserved EMM.
- <a id="run_main_menu"></a>**`Run_Main_Menu`**: Shows the main menu, with Continue only when SAVE9.GAM exists and Load only when a saved game does, and returns the player's choice as menu_selection (0-4); a choice the load screen left in pending_menu_choice instead.
- <a id="draw_main_menu"></a>**`Draw_Main_Menu`**: Draws one frame of the main menu: the animated title, the background, the credits once faded in, and the Continue, Load, New Game, Hall of Fame and Quit buttons, the hovered one lit (frame 0).
- <a id="load_terrain_move_costs"></a>**`Load_Terrain_Move_Costs`**: Loads the movement costs of each of the 770 terrain pictures a square can show (TERRSTAT entry 0, 6 bytes each) into terrain_move_costs.
- <a id="load_spell_data"></a>**`Load_Spell_Data`**: Loads the 215 spell records (36 bytes each) of SPELLDAT.LBX entry 0 into spell_data.
- <a id="unused_set_main_menu_help"></a>**`Unused_Set_Main_Menu_Help`**: Sets the main menu's help from HLPENTRY.LBX entry 25: 4 regions, most likely an older menu's Continue, Load, New Game and Quit, without Hall of Fame.

## M2EFF0.C

Saved games: the SAVEn.GAM files, written and read whole, table by table in one fixed order.

- <a id="save_game"></a>**`Save_Game`**: Saves the game in progress to SAVE<slot + 1>.GAM. slot is 0-7 for the player's save slots, which MAGIC.SET then records as used, or 8 for SAVE9.GAM, the game in play: the one that Continue resumes, that MAGIC.EXE and WIZARDS.EXE hand each other, and that every fourth turn saves.
- <a id="load_game"></a>**`Load_Game`**: Loads the game saved in SAVE<slot + 1>.GAM (slot as in Save_Game).

## M303A0.C

MAGIC.EXE's load screen and new-game screens (options, Select Wizard, picture, name, banner, race, custom picks and spells), and the start of the game in WIZARDS.EXE.

- <a id="run_new_game_screens"></a>**`Run_New_Game_Screens`**: Runs the new-game screens in turn (options, Select Wizard or Select Picture, Wizard's Name, custom picks and spells, race, banner), then builds the worlds, saves the new game as slot 8 and starts it in WIZARDS.EXE, not returning; returns 0 if cancelled.
- <a id="start_game_from_save"></a>**`Start_Game_From_Save`**: Starts the game saved in slot (as in Save_Game) by running WIZARDS.EXE with "JENNY": a slot other than 8 is first loaded and saved again as slot 8, the save that WIZARDS.EXE resumes.
- <a id="run_load_screen"></a>**`Run_Load_Screen`**: Runs MAGIC.EXE's load-game screen, from the main menu: lists the saves SAVE1-8.GAM; Load starts the chosen one in WIZARDS.EXE, Settings opens the settings screen and comes back here by way of the main menu, Quit or Esc goes back to the main menu.
- <a id="draw_load_screen"></a>**`Draw_Load_Screen`**: Draws the load-game screen (Run_Load_Screen's redraw routine): the save slots with their names, the chosen one marked, the Quit, Settings and Load buttons (Load greyed until a slot is chosen), the greyed OK and Save buttons, and the copyright line.
- <a id="choose_new_game_options"></a>**`Choose_New_Game_Options`**: The new-game options screen: the player sets difficulty, opponents, land size and magic, which MAGIC.SET keeps.
- <a id="draw_new_game_screen"></a>**`Draw_New_Game_Screen`**: Draws the new-game options screen (Choose_New_Game_Options's redraw routine): a button with the shadowed setting for difficulty, opponents, land size and magic, each shown pressed while clicked.
- <a id="randomize_spell_book_pictures"></a>**`Randomize_Spell_Book_Pictures`**: Chooses at random which of its realm's three pictures each spell book shows on the new-game screens, for the books under the portrait and each realm's row of the picks screen.
- <a id="select_wizard"></a>**`Select_Wizard`**: The Select Wizard screen: the player picks one of the 14 preset wizards, or Custom (not on Intro).
- <a id="draw_select_wizard_screen"></a>**`Draw_Select_Wizard_Screen`**: Draws the Select Wizard screen, or with wizard_screen_mode 7 the Select Picture screen: the 14 portraits' name buttons (and Custom), the hovered wizard's portrait and name, and on Select Wizard its retort and spell books.
- <a id="select_custom_portrait"></a>**`Select_Custom_Portrait`**: The Select Picture screen for a Custom wizard: the player picks one of the 14 portraits, which also gives player 0 that wizard's name.
- <a id="enter_wizards_name"></a>**`Enter_Wizards_Name`**: The Wizard's Name screen: lets the player type player 0's name (up to 10 letters; left empty, the name stays as it was).
- <a id="draw_wizards_name_screen"></a>**`Draw_Wizards_Name_Screen`**: Draws the Wizard's Name screen (Enter_Wizards_Name's redraw routine): player 0's portrait and name and, for a preset wizard rather than a Custom one, its spell books and retorts (setting wizard_screen_mode to 0).
- <a id="select_banner"></a>**`Select_Banner`**: The Select Banner screen: the player picks player 0's banner.
- <a id="draw_select_banner_screen"></a>**`Draw_Select_Banner_Screen`**: Draws the Select Banner screen (Select_Banner's redraw routine): player 0's portrait, name, spell books (Life, Sorcery, Nature, Death, Chaos in turn) and retorts beside the banner panel.
- <a id="select_race"></a>**`Select_Race`**: The Select Race screen: the player picks starting_race, an Arcanian race or, with the Myrran retort, a Myrran one, whose name then blinks.
- <a id="draw_select_race_screen"></a>**`Draw_Select_Race_Screen`**: Draws the Select Race screen (Select_Race's redraw routine): player 0's portrait, name, spell books and retorts, and the Arcanian and Myrran race names, the Myrran ones greyed without the Myrran retort.
- <a id="draw_retort_list"></a>**`Draw_Retort_List`**: Draws player 0's retorts as a shadowed list under the portrait, "A, B and C.", starting two pixels higher when there are more than five.
- <a id="draw_preset_spell_books"></a>**`Draw_Preset_Spell_Books`**: Draws a preset wizard's spell books under the portrait: those of its first realm, then those of its second (no preset has more than two). preset is the wizard's index in preset_wizards (also its portrait); 14, Custom, has no books and draws none.
- <a id="choose_custom_picks"></a>**`Choose_Custom_Picks`**: The custom wizard's picks screen: the player spends 11 picks on spell books (with the sliders) and retorts, warned of picks not allowed.
- <a id="draw_custom_picks_screen"></a>**`Draw_Custom_Picks_Screen`**: Draws the custom wizard's picks screen (Choose_Custom_Picks's redraw routine): sets player 0's spell books from the sliders as far as the 11 picks allow, works out which retorts may be picked, drops those no longer allowed (setting pick_error 3), and draws the books, retorts and picks left.
- <a id="select_starting_spells"></a>**`Select_Starting_Spells`**: Runs the custom wizard's Select <realm> Spells screens, in turn Life, Death, Chaos, Nature, Sorcery, for each realm of 2 or more books: picks start as the default spells and are toggled by clicking; returns 4 if cancelled (back to the picks screen), else 6 (on to Select Race).
- <a id="add_spell_pick_controls"></a>**`Add_Spell_Pick_Controls`**: Adds the Select <realm> Spells screen's controls for spell_pick_realm: for each rarity that player 0's books there give picks in, a block of 2x5 spell-name click areas (new_game_controls) and its 10 spells' help.
- <a id="draw_select_spells_screen"></a>**`Draw_Select_Spells_Screen`**: Draws the Select <realm> Spells screen (Select_Starting_Spells's redraw routine): player 0's name, spell books and retorts, the OK button and picks left, and the realm's spell lists (Draw_Spell_Pick_Lists).
- <a id="draw_spell_pick_lists"></a>**`Draw_Spell_Pick_Lists`**: Draws the Select <realm> Spells screen's lists for spell_pick_realm: its title in the realm's colour, the portrait, and for each rarity player 0's books give picks in, a heading with the number of picks and the 10 spells, those picked marked; sets picks_left to the picks unmade.
- <a id="set_up_preset_wizard"></a>**`Set_Up_Preset_Wizard`**: Makes player 0 the preset wizard of the given portrait: its spell books (reordered from the preset's realm order), its retort if any, its name, and the default starting spells its books allow.
- [`Fade_Out_4_Steps`](#fade_out_4_steps): the same code as in `I060B0.C`.
- [`Fade_In_4_Steps`](#fade_in_4_steps): the same code as in `I060B0.C`.
- <a id="set_load_screen_help"></a>**`Set_Load_Screen_Help`**: Sets the load screen's help: its 4 regions from HLPENTRY.LBX entry 26.
- <a id="set_new_game_screen_help"></a>**`Set_New_Game_Screen_Help`**: Sets the new-game options screen's help: its 6 regions from HLPENTRY.LBX entry 29.
- <a id="set_select_banner_help"></a>**`Set_Select_Banner_Help`**: Sets the Select Banner screen's help: its one region from HLPENTRY.LBX entry 30.
- <a id="set_select_picture_help"></a>**`Set_Select_Picture_Help`**: Sets the Select Picture screen's help: its one region from HLPENTRY.LBX entry 31.
- <a id="set_select_wizard_help"></a>**`Set_Select_Wizard_Help`**: Sets the Select Wizard screen's help: its 15 regions from HLPENTRY.LBX entry 32, with the last, the Custom button's, set to help record 0x2A1 when custom_shown (Custom is offered above Intro).
- <a id="set_custom_picks_help"></a>**`Set_Custom_Picks_Help`**: Sets the custom wizard's picks screen's help: its 25 regions from HLPENTRY.LBX entry 33.
- <a id="set_select_race_help"></a>**`Set_Select_Race_Help`**: Sets the Select Race screen's help: its 14 regions from HLPENTRY.LBX entry 35.
- <a id="add_list_separator"></a>**`Add_List_Separator`**: Counts one more entry of a list of total entries into *listed and appends to text the separator that goes before it: none before the first, " and " before the last, ", " otherwise.
- [`Empty_Window_Zoom_Start_Hook`](#empty_window_zoom_start_hook): the same code as in `I060B0.C`.
- [`Empty_Expanding_Help_Off_Hook`](#empty_expanding_help_off_hook): the same code as in `I060B0.C`.
- [`Show_Back_Page`](#show_back_page): the same code as in `I060B0.C`.

## M364B0.C

Set_Lair_Starting_Guard_Counts copies each lair's two guard counts into their high nibbles, the counts at the start. Clear_Landmasses clears a plane's square_landmass and starts the landmass numbers again at 1. Node_Aura_Overlaps returns whether a node's aura shares a square with an earlier node's aura, of either plane. Set_Square_Landmass(plane, x, y): gives a new land square its landmass: a new one if neither it nor its 8 neighbours has one, else the first found, merging every other landmass found into it. Pick_City_Name selects a random city name, retrying names already in use.

- <a id="build_the_worlds"></a>**`Build_The_Worlds`**: Makes the computer wizards and their spells, then builds Arcanus and Myrror for a new game behind the "Building The Worlds..." progress bar: land, terrain, nodes, towers, lairs, fortresses, cities, rivers and movement, and explores the human player's starting area.
- <a id="set_lair_starting_guard_counts"></a>**`Set_Lair_Starting_Guard_Counts`**: Copies each lair's two guard counts (low 4 bits, the guards left) into their high 4 bits, the counts at the start.
- <a id="add_land_around_island_sites"></a>**`Add_Land_Around_Island_Sites`**: Gives a node or tower standing alone in the sea (Ocean or Shore on all four sides), two times in three, 2-9 tries at turning a random square beside it into Grasslands, so that it stands on land.
- <a id="place_towers"></a>**`Place_Towers`**: Places the 6 towers on random squares, the same on both planes, mostly where either plane has land, at least 10 squares from each other (fewer after every 50 tries past 500) and 4 from every node; each tower's square becomes Grasslands on both planes.
- <a id="place_fortresses_and_capitals"></a>**`Place_Fortresses_And_Capitals`**: Places the wizards' fortresses on random land squares of each wizard's plane, with enough food round them and away from each other, nodes, towers and lairs (easing the distances after every 1000 tries); then founds each player's capital there, of a random race for computer wizards (the plane's races, fewer on Hard and Impossible), and gives it its starting garrison.
- <a id="clear_landmasses"></a>**`Clear_Landmasses`**: Clears the plane's square_landmass, no square yet on a landmass, and numbers the next one 1.
- <a id="balance_node_realms"></a>**`Balance_Node_Realms`**: Where the plane has more than 9 (Arcanus) or 4 (Myrror) Sorcery nodes, turns random Sorcery nodes into Chaos and then Nature nodes, toward 6 (Arcanus) or 3 (Myrror) of each.
- <a id="add_tundra_desert_and_swamp"></a>**`Add_Tundra_Desert_And_Swamp`**: Turns Grasslands and Forest near the north and south edges (rows 2-7 and 32-37) into Tundra, less often the further from the edge, then lays 8 patches of Desert over the land and 8 of Swamp over Forest, each by random walks from a random square away from the edges.
- <a id="set_terrain_by_land_height"></a>**`Set_Terrain_By_Land_Height`**: Turns the land Raise_Land raised into terrain by its height (the walks that crossed each square): 1 Grasslands (Forest 1 time in 4), 2-3 Forest, 4-5 Hills, more Mountain.
- <a id="raise_land"></a>**`Raise_Land`**: Empties the plane to Ocean, then raises land until more squares than the Land Size allows (360, 480 or 720) are land: from each random seed square (the first 8 in different parts of the map), 3-5 random walks, longer for a larger Land Size, add one to the height of each square they cross and put it on a landmass.
- <a id="place_nodes"></a>**`Place_Nodes`**: Places the 30 nodes, 16 on Arcanus of power 5-10 and 14 on Myrror of power 10-20, each on a random square near its own place in a grid over the map, mostly on land, off the edges, at least 3 squares from the plane's earlier nodes and with an aura clear of every earlier node's, of either plane; each gets its aura and realm.
- <a id="place_node_aura"></a>**`Place_Node_Aura`**: Lays out a node's num_squares aura squares in aura_x/aura_y: the node's own square (x, y), then up to 8 distinct squares one step away and the rest up to two steps away, none on the map's edge rows or columns.
- <a id="node_aura_overlaps"></a>**`Node_Aura_Overlaps`**: Returns 1 if one of node node_idx's aura squares is also an aura square of an earlier node, of either plane, else 0.
- <a id="choose_node_realm"></a>**`Choose_Node_Realm`**: Chooses a node's realm at random (Sorcery about 3 in 5, Nature and Chaos about 1 in 5 each), stores it in node_type (0 Sorcery, 1 Nature, 2 Chaos) and gives the node's own square its node tile and landmass.
- <a id="set_square_landmass"></a>**`Set_Square_Landmass`**: Puts land square (x, y) of the plane on a landmass: a new one if neither it nor any of its 8 neighbours is on one, else the first found, into which every other landmass found is merged.
- <a id="generate_lairs"></a>**`Generate_Lairs`**: Fills the 102 lair_sites records: the 6 towers on Arcanus (0-5) and their Myrror copies (6-11), the 30 nodes (12-41), 25 lairs (42-66) and 32 weaker ones (67-98) on random land squares at least 2 from every earlier site; 99-101 stay empty.
- <a id="generate_lair"></a>**`Generate_Lair`**: Sets up lair_sites record lair_idx at the square: kind 0 tower, 1-3 Sorcery, Nature or Chaos node, 4 a random other lair; picks up to two monster guards worth the budget, then treasure worth about as much.
- <a id="random_unit_type_of_race"></a>**`Random_Unit_Type_Of_Race`**: Returns a random unit type of the race with melee and an upkeep of at most max_upkeep, the limit dropping every 10 tries after 50; 0 if 500 tries find none.
- <a id="fit_desert_tiles"></a>**`Fit_Desert_Tiles`**: On both planes puts each 0x134 Desert square on a neighbouring landmass, then gives each plain Desert square (0xA5, 0xAE-0xB0, 0x134) the TERRTYPE edge tile for its non-Desert neighbours (0xA5 with none).
- <a id="fit_shore_mountain_tundra_hills"></a>**`Fit_Shore_Mountain_Tundra_Hills`**: On both planes gives Ocean squares their Shore tiles, then Mountain, Tundra and Hills squares their edge tiles, each by a mask of its eight neighbours and the TERRTYPE records.
- <a id="vary_terrain_tiles"></a>**`Vary_Terrain_Tiles`**: On both planes gives plain Grasslands, Forest, Desert, Swamp and Tundra squares one of their tiles at random.
- <a id="try_lay_river"></a>**`Try_Lay_River`**: Tries to lay one river on the plane: from a random inland square it walks, mostly in the one direction it starts in, to the sea or another river, then marks its squares 1000 on square_terrain for Set_River_And_Mouth_Tiles to tile.
- <a id="set_river_and_mouth_tiles"></a>**`Set_River_And_Mouth_Tiles`**: Gives every river square of the plane (Try_Lay_River's new ones marked 1000 among them) a random one of its river_tiles by which of its neighbours are river or water, then turns each lake (0x12) and shore tile (3-0x61) that a river meets into a River Mouth tile, and a lake that none meets into Desert (0x134).
- <a id="place_neutral_cities"></a>**`Place_Neutral_Cities`**: Gives every landmass of the plane a random race of its plane, then founds 15 neutral cities on random land squares away from fortresses, cities, nodes, towers and lairs, each with a race (3 in 4 its landmass's; High Elf rather than High Men on Forest), a population and size that grow with the difficulty, the buildings of its population that its race may build, a garrison of its race's normal units
- <a id="pick_city_name"></a>**`Pick_City_Name`**: Names a new city: copies to city_name one of the 20 names of the race's "CITYNAME" record, picked at random until no city has it; after 200 tries a random race's record is taken instead.
- <a id="build_neutral_city_roads"></a>**`Build_Neutral_City_Roads`**: Clears the plane's square_flags, then joins each two neutral cities of the plane on the same landmass and less than 11 apart with a road (enchanted on Myrror, plane 1) along the straight path between them, unless it crosses Ocean or Shore; then gives every city of both planes a road on its square.
- <a id="build_plane_block_exits"></a>**`Build_Plane_Block_Exits`**: Builds the plane's two 12 x 8 block-exit maps of the kind Find_Block_Route searches: walking_block_exits from the walking costs (square_movement_costs layer 1), sailing_block_exits from the sailing costs (layer 5), 96 bytes a plane.
- <a id="place_terrain_specials"></a>**`Place_Terrain_Specials`**: Clears the plane's terrain specials and square_flags, then at every 4th (Arcanus) or 3rd (Myrror) row and column picks a random square 1-8 (or 1-6) rows south and columns east of it.
- <a id="random_desert_terrain_special"></a>**`Random_Desert_Terrain_Special`**: Rolls the terrain special for a Desert square, Arcanus (plane 0) rolling 1-9, Myrror 6-10: 5 Gems, 8 Quork Crystals, 9 Crysx Crystals.
- <a id="random_hills_terrain_special"></a>**`Random_Hills_Terrain_Special`**: Rolls the terrain special for a Hills square, Arcanus (plane 0) rolling 1-18, Myrror 11-20: 1 Iron Ore, 2 Coal, 3 Silver Ore, 4 Gold Ore, 6 Mithril Ore, 7 Adamantium Ore.
- <a id="random_mountain_terrain_special"></a>**`Random_Mountain_Terrain_Special`**: Rolls the terrain special for a Mountain square, Arcanus (plane 0) rolling 1-18, Myrror 11-20: 1 Iron Ore, 2 Coal, 3 Silver Ore, 4 Gold Ore, 6 Mithril Ore, 7 Adamantium Ore.
- <a id="explore_starting_area"></a>**`Explore_Starting_Area`**: Leaves both planes unexplored but round the human player's fortress, a rounded patch: its square and the 4 beside it explored whole (15), the 4 diagonal squares but for their outer corner, and the ring beyond them in the corners they share with the patch (square_explored corners: 1 SW, 2 NW, 4 NE, 8 SE).
- <a id="set_square_explored"></a>**`Set_Square_Explored`**: Sets square (x, y)'s square_explored value to corners, the mask of its explored corners (1 SW, 2 NW, 4 NE, 8 SE: 0 unexplored, 15 explored whole), if the square is on the map.
- <a id="set_square_movement_costs"></a>**`Set_Square_Movement_Costs`**: Fills the plane's 6 square_movement_costs layers (0 from f_0, 1 walking, 2 forester, 3 mountaineer, 4 swimming, 5 sailing) from each square's terrain_move_costs (TERRSTAT) record; a road square costs 1 in layers 0-4 on Arcanus, 0 on Myrror (its roads all enchanted), and cannot be sailed (-1).
- <a id="is_shore_without_river_mouth"></a>**`Is_Shore_Without_River_Mouth`**: Returns 1 if the square is one of the Shore tiles 0x62-0xA1, which Set_River_And_Mouth_Tiles has no River Mouth tile for (it turns only 3-0x61), else 0; Try_Lay_River lays no river that ends on or beside one.
- <a id="draw_building_worlds_progress"></a>**`Draw_Building_Worlds_Progress`**: Fills the "Building The Worlds..." box's progress bar (x 90-225, y 89-94) to percent of its width, at most all of it, and shows it.
- <a id="create_unit"></a>**`Create_Unit`**: Adds a unit of unit_type at square (x, y) of the plane for the owner (5 neutral), with magic weapons if the owner has Alchemy.
- <a id="vary_ocean_squares"></a>**`Vary_Ocean_Squares`**: Turns about one in five open Ocean squares (tile 0) of both planes into the other open Ocean tile, 0x259.
- <a id="square_is_ocean_or_shore"></a>**`Square_Is_Ocean_Or_Shore`**: Returns 1 if square (x, y) of the plane is ocean or shore, else 0: its square_terrain tile, mod 0x2FA (one plane's tiles), in 0-0xA1 but for tile 1 (Grasslands), 0xC5-0xE8, 0x1C4-0x1D3 or 0x1D9-0x259. x does not wrap round the map; world generation tests its squares with it.
- <a id="node_at_square"></a>**`Node_At_Square`**: Returns 1 if one of the 30 nodes stands on square (x, y) of the plane, else 0.
- <a id="tower_at_square"></a>**`Tower_At_Square`**: Returns 1 if one of the 6 towers, which stand on both planes, is on square (x, y), else 0.
- <a id="is_forest_square"></a>**`Is_Forest_Square`**: Returns 1 if the square is Forest (tiles 0xA3, 0xB7, 0xB8), else 0; unlike Square_Is_Forest, a Nature node does not count.
- <a id="is_river_square"></a>**`Is_River_Square`**: Returns 1 if the square is a River (tiles 0xB9-0xC5, 0xE9-0x102, 0x1D4-0x1D8: Square_Is_River's and 0xC5) or 1000, which Try_Lay_River marks a new river's squares with; else 0. 1000 counts only as 1000 mod 0x2FA, river tile 0xEE: the test for 1000 itself, after the mod, never holds.
- <a id="unused_shore_test"></a>**`Unused_Shore_Test`**: Returns 1 if the square is one of the ocean or shore tiles 0xC9-0xE8, 0x1C4-0x1D3 or 0x1D9-0x258, else 0; no routine calls it.
- <a id="unused_ocean_or_shore_test"></a>**`Unused_Ocean_Or_Shore_Test`**: Returns 1 if the square is one of the ocean or shore tiles 2-0xA1, 0xC9-0xE8, 0x1C4-0x1D3 or 0x1D9-0x258 (Square_Is_Ocean_Or_Shore's less 0, 0xC5-0xC8 and 0x259), else 0; no routine calls it.
- <a id="is_mountain_square"></a>**`Is_Mountain_Square`**: Returns 1 if the square is Mountain (tiles 0xA4, 0x103-0x112), else 0; unlike Square_Is_Mountain, a Chaos node or Volcano does not count.
- <a id="is_hills_square"></a>**`Is_Hills_Square`**: Returns 1 if the square is Hills (tiles 0xAB, 0x113-0x123), else 0.
- <a id="is_swamp_square"></a>**`Is_Swamp_Square`**: Returns 1 if the square is Swamp (tiles 0xA6, 0xB1, 0xB2), else 0.
- <a id="is_desert_square"></a>**`Is_Desert_Square`**: Returns 1 if the square is Desert (tiles 0xA5, 0xAE-0xB0, 0x124-0x1C3), else 0.
- <a id="is_grasslands_square"></a>**`Is_Grasslands_Square`**: Returns 1 if the square is Grasslands (tiles 0xA2, 0xAC, 0xAD, 0xB4, and 1), else 0; unlike Square_Is_Grasslands, a Sorcery node does not count.
- <a id="square_food_in_halves"></a>**`Square_Food_In_Halves`**: Returns the square's food in halves, by its terrain: 3 Grasslands, 1 Forest, Hills and Shore, 4 River (the River Mouth tiles 0xC5-0xE8 among them) and Sorcery and Nature nodes, 0 open Ocean and the rest.
- <a id="get_city_area_food"></a>**`Get_City_Area_Food`**: Returns the food of the city area around square (x, y) of the plane, in whole units, from each square's Square_Food_In_Halves (Grasslands 3, Forest 1, River 4); rates a wizard's fortress site.
- <a id="get_city_area_squares"></a>**`Get_City_Area_Squares`**: Fills xs/ys with the squares of a city area around (x, y): the 5 by 5 squares without their corners, wrapping east-west and dropping rows off the map; returns how many (21 at most).
- <a id="unused_city_area_stub"></a>**`Unused_City_Area_Stub`**: An empty routine, called from nowhere.

## M40720.C

- <a id="autosave_every_fourth_turn"></a>**`Autosave_Every_Fourth_Turn`**: Every fourth turn, autosaves the game to SAVE9.GAM, the game Continue resumes, under the wait cursor, and clears g_CA74.

## M44E70.C

- <a id="build_block_exits"></a>**`Build_Block_Exits`**: Builds a plane's 12 x 8 block-exit map of 5 x 5 blocks, of the kind Find_Block_Route searches, from its 60 x 40 square_costs (0xFF impassable): a block's edge is open (BLOCK_EDGE_*) where a passable square of it touches a passable square of its neighbour, and its exit too (BLOCK_EXIT_*) where a path also leads across the block into the neighbour; west and east wrap round the map.

## M45880.C

- <a id="init_wizards_and_spells"></a>**`Init_Wizards_And_Spells`**: Makes the computer wizards, gives them the default starting spells, sets every wizard's known and learnable spells by its spell books, and clears g_M843C and g_M8130.
- <a id="init_new_game"></a>**`Init_New_Game`**: Sets up a new game once the worlds are built: items, heroes, each wizard's starting values, realms, personality, relations and capital race, and the starting gold by difficulty.
- <a id="init_wizard_relations"></a>**`Init_Wizard_Relations`**: Sets the starting relations of each pair of wizards from their spell books (at least -90): Death and Chaos lower them; Life raises them, or lowers them if either has Death; the books of each realm but Death that both hold raise them.
- <a id="clear_item_list"></a>**`Clear_Item_List`**: Empties the item list (a cost of 0 marks a record unused) and marks none of the premade ITEMDATA.LBX items given out.
- <a id="set_summoning_circle_and_mastery"></a>**`Set_Summoning_Circle_And_Mastery`**: Puts each wizard's summoning circle at its fortress and sets the research the Spell of Mastery takes, 3000 less for a wizard with 11 books of one realm.
- <a id="set_realms_and_personalities"></a>**`Set_Realms_And_Personalities`**: Sets each wizard's primary and secondary realm, those it has most spell books of; gives each computer wizard a summon of its primary realm, from Hard on an uncommon one to research too, and draws its personality and objective, weighted by that realm and its retorts.
- <a id="init_wizard_ai_state"></a>**`Init_Wizard_AI_State`**: Clears each wizard's AI timers and sets to -1 its peace turns toward every wizard, its target_wizard_idx (none) and the unknown f_4B6, f_4B8 and f_4BC.
- <a id="init_wizard_starting_values"></a>**`Init_Wizard_Starting_Values`**: Gives each wizard its starting values: fame (10 if Famous), casting skill twice its spell books (plus 5 books with Archmage), no mana, nothing researched or cast, the Spell of Mastery a research choice, an even power distribution, tax rate 2 (1 GP), no global enchantments but Planar Seal, Charm of Life and Awareness left as they were, no volcanoes, an empty vault and no heroes.
- <a id="create_computer_wizards"></a>**`Create_Computer_Wizards`**: Makes the computer wizards: each a different portrait's wizard with its name, spell books and retort, the books gathered into fewer realms now and then from Hard on, some picks taken away and then random picks added up to 11 (13 on Hard, 15 on Impossible); from Hard on with three or more opponents all is drawn again until one or two are Myrran; last each gets a banner.
- <a id="init_wizard_spells"></a>**`Init_Wizard_Spells`**: Sets each wizard's known and learnable spells by its spell books: with 11 books of a realm all its spells learnable, its commons and starting picks known; with fewer, its starting commons known and random spells of each rarity learnable, more with more books; and Arcane's.
- <a id="init_random_events"></a>**`Init_Random_Events`**: Starts a new game's random events: none under way, the last event's turn set to 50.
- <a id="init_hero_stats"></a>**`Init_Hero_Stats`**: Rolls each wizard's heroes for a new game: from each hero type's template, its hero abilities, Caster rank and spells, with its random picks drawn; every hero for hire at level 0.
- <a id="clear_end_of_turn_summary"></a>**`Clear_End_Of_Turn_Summary`**: Empties the End of Turn Summary's logs, ready for the events of a new game or a new turn.
- <a id="unused_set_hero_item_slots"></a>**`Unused_Set_Hero_Item_Slots`**: Sets a hero's three item slots (1 sword, 2 bow, 3 sword or stave, 4 stave, 5 armor, 6 misc) from its unit type's slot kind: 1 bow, 2 sword or stave, 3 stave and two misc, else sword.
- <a id="concentrate_spell_books"></a>**`Concentrate_Spell_Books`**: Gathers a computer wizard's spell books into fewer realms: for each pair of realms in turn (Death or Life against Chaos, Nature, Sorcery; Sorcery against Chaos, Nature) that the wizard both holds, a coin flip moves all the books of one realm into the other.
- <a id="calculate_skill"></a>**`Calculate_Skill`**: Returns the casting skill that player's skill points give: each point of skill costs two points more than the last (2, 4, 6, ...), and a point of skill only part paid for counts in full; Archmage adds 10.
- <a id="pick_by_weight"></a>**`Pick_By_Weight`**: Picks one of count choices at random, each as likely as its weight; returns 0 if all weigh nothing.

## M48E70.C

MAGIC.EXE's opening animation, played at start-up, and the palette fades it uses.

- <a id="play_intro_animation"></a>**`Play_Intro_Animation`**: Plays the opening animation, INTRO.LBX's 13 scenes with their music and sound effects and the copyright line; a click anywhere or Esc skips the rest.
- <a id="fade_out_2_steps"></a>**`Fade_Out_2_Steps`**: Fades the whole screen to black in two steps (50% and 100%), one tick each; the intro's quick fade-out.
- <a id="fade_out_10_steps"></a>**`Fade_Out_10_Steps`**: Fades the whole screen to black in ten steps of 10%, one tick each.
- <a id="fade_out_20_steps"></a>**`Fade_Out_20_Steps`**: Fades the whole screen to black in twenty steps of 5%, one tick each.
- <a id="fade_in_3_steps"></a>**`Fade_In_3_Steps`**: Fades the whole screen in from black in three steps (100%, 50%, 0% faded), one tick each.
- <a id="fade_in_51_steps"></a>**`Fade_In_51_Steps`**: Fades the whole screen in from black in 51 steps of 2%, one tick each; the intro's slow fade-in.

## M499B0.C

The game's credits, which scroll up through a window of the main menu: their lines, and the bitmap and scroll state they are drawn with.

- <a id="draw_credits_frame"></a>**`Draw_Credits_Frame`**: Draws one frame of the main menu's scrolling credits, after a 70-frame delay, fading lines in at the bottom and out at the top; after the last line, waits the 70 frames again and starts over.
- <a id="init_credits"></a>**`Init_Credits`**: Starts the main menu's credits over from their first line and allocates their 280 by 122 bitmap at the start of the screen space; redone after a screen that reused that space.

## S068C0.C

- [`main`](#main): the same code as in `I060B0.C`.
- <a id="run_game_screens"></a>**`Run_Game_Screens`**: Runs the game: shows the screen cur_screen names, then the one it leaves set, until one quits (cur_screen 4); after the load/save screen, starts or stops the music if its setting changed.
- [`Show_Back_Page`](#show_back_page): the same code as in `I060B0.C`.
- [`Fade_Out_4_Steps`](#fade_out_4_steps): the same code as in `I060B0.C`.
- [`Fade_In_4_Steps`](#fade_in_4_steps): the same code as in `I060B0.C`.
- <a id="init_resumed_game"></a>**`Init_Resumed_Game`**: Sets up the game WIZARDS.EXE resumes from SAVE9.GAM at startup: recomputes what the save does not keep, clears the path cache and the computer wizards' plans, and finds whose Time Stop is in effect.
- [`Pick_By_Weight`](#pick_by_weight): the same code as in `M45880.C`.
- <a id="pick_by_long_weight"></a>**`Pick_By_Long_Weight`**: Pick_By_Weight for long weights: picks one of count choices at random, each as likely as its weight; returns 0 if all weigh nothing.
- <a id="pick_highest_plus_random"></a>**`Pick_Highest_Plus_Random`**: Adds a random 1 to amount to each nonzero value, in the caller's array, and returns the index of the highest value then (the first, of equals).
- <a id="pick_highest_long_plus_random"></a>**`Pick_Highest_Long_Plus_Random`**: Pick_Highest_Plus_Random for long values: adds a random 1 to amount to each nonzero value and returns the index of the highest value then (the first, of equals).
- [`Empty_Expanding_Help_Off_Hook`](#empty_expanding_help_off_hook): the same code as in `I060B0.C`.
- [`Empty_Window_Zoom_Start_Hook`](#empty_window_zoom_start_hook): the same code as in `I060B0.C`.
- <a id="play_click_sound"></a>**`Play_Click_Sound`**: Plays the button click sound (SOUNDFX.LBX entry 2) if Sound Effects is on.
- [`Play_Warning_Sound`](#play_warning_sound): the same code as in `I060B0.C`.
- <a id="play_click_sound_2"></a>**`Play_Click_Sound_2`**: Plays the button click sound, the same as Play_Click_Sound; used for the spell book's page turns and close, scrolling, Reject on a hero or mercenary offer and picking a unit or item.
- <a id="empty_exit_hook"></a>**`Empty_Exit_Hook`**: Empty: called each time WIZARDS.EXE is left, at the end of main and before running MAGIC.EXE on quitting, winning or losing.

## S124D0.C

- <a id="draw_screen_shake_frame"></a>**`Draw_Screen_Shake_Frame`**: One frame of a screen shake (Nature's Wrath, Earthquake): draws the screen stored in page 2 to the back page moved shift_x pixels right and shift_y down, and blacks out the strips at the left and top that it uncovers.
- <a id="unused_blinds_wipe_to_back_page"></a>**`Unused_Blinds_Wipe_To_Back_Page`**: Venetian-blind wipe: copies the back page onto the shown page in bands of 20 rows, each band revealed from its bottom row up, one row of every band at a time, then saves the new background under the cursor.
- <a id="unused_squares_wipe_to_back_page"></a>**`Unused_Squares_Wipe_To_Back_Page`**: Wipe in squares: copies the back page onto the shown page as a grid of 20-by-20 squares, each revealed from its edges in to its centre, one ring of every square at a time, then saves the new background under the cursor.
- <a id="copy_back_page_square_ring"></a>**`Copy_Back_Page_Square_Ring`**: Copies from the back page to the shown page the outline of the 20-by-20 square whose top left corner is (left, top), drawn inset pixels in from its edges.
- <a id="unused_interlaced_slide_to_back"></a>**`Unused_Interlaced_Slide_To_Back`**: Interlaced slide: the back page slides onto the screen in 40 steps of 8 pixels, its even rows in from the left and its odd rows from the right; then flips the pages and saves the background under the cursor.
- <a id="unused_banded_slide_to_back_page"></a>**`Unused_Banded_Slide_To_Back_Page`**: The interlaced slide with a slanted front: each of the screen's 100 row pairs slides in over 40 steps, one step after the pair above it, 139 steps in all; then flips the pages and saves the background under the cursor.
- <a id="unused_scroll_left_to_back_page"></a>**`Unused_Scroll_Left_To_Back_Page`**: Scrolls the screen left in 40 steps of 8 pixels, bringing the back page in from the right; then flips the pages and saves the background under the cursor.
- <a id="unused_scroll_right_to_back_page"></a>**`Unused_Scroll_Right_To_Back_Page`**: Scrolls the screen right in 40 steps of 8 pixels, bringing the back page in from the left; then flips the pages and saves the background under the cursor.

## S37F90.C

Saved games: the SAVEn.GAM files, written and read whole, table by table in one fixed order.

- [`Save_Game`](#save_game): the same code as in `M2EFF0.C`.
- [`Load_Game`](#load_game): the same code as in `M2EFF0.C`.

## S38820.C

Setting up the overland game once a saved game is loaded: the per-game values it does not save, the map view on the human wizard's fortress and the first unit to move.

- <a id="init_loaded_game"></a>**`Init_Loaded_Game`**: Sets up the overland game after a saved game is loaded: recomputes what the save does not keep, marks every city's building 0 (the "no building" entry) as replaced, puts any unit on plane 2 back on Arcanus and sets each unit's in-tower flag anew, centres the map on the human wizard's fortress and moves on to the human player's first unit to move.
- <a id="recompute_loaded_game_values"></a>**`Recompute_Loaded_Game_Values`**: Recomputes the loaded game's unsaved values: the random seed, every city's economy, the wizards' power and researchable spells; turns the spell books back to their first page.

## S38AB0.C

Loading the game's pictures, sounds and data tables out of their LBX files: at start-up those kept for the whole game, and then, each time the game moves between the overland screens, the unit view, the group list and combat, the set of pictures that part needs, into picture_space. Also the unit types' gold upkeep, set from their cost.

- <a id="load_game_resources"></a>**`Load_Game_Resources`**: At start-up: loads the settings file, keeps the LBX files the screens reload in reserved EMM, loads the map, main screen and combat panel pictures, the sounds, spells and buildings kept for the whole game, and sets the unit types' upkeep.
- <a id="set_unit_type_upkeep"></a>**`Set_Unit_Type_Upkeep`**: Sets the gold upkeep of every hero and normal unit type from its cost: a hero's (the first 35 types) is cost / 100, a normal unit's cost / 50.
- <a id="load_terrain_and_map_pictures"></a>**`Load_Terrain_And_Map_Pictures`**: Loads the overland map's terrain (TERRAIN.LBX, its tiles kept in EMM), the racial unrest table (TERRSTAT entry 1, 14 races by 14) and the MAPBACK.LBX pictures of cities, lairs, nodes, roads, terrain specials and banners.
- <a id="empty_load_step_1"></a>**`Empty_Load_Step_1`**: Empty: one of Load_Game_Resources's loading steps, left with no body.
- <a id="load_main_screen_pictures"></a>**`Load_Main_Screen_Pictures`**: Loads the main overland screen's pictures from MAIN.LBX (background, buttons, group panel, movement icons, level pips, bottom panels) and the Mirror's background from BACKGRND.
- <a id="load_city_screen_pictures"></a>**`Load_City_Screen_Pictures`**: Loads into picture_space the city screen's BACKGRND.LBX pictures: its background and buttons, the townsfolk and resource icons, the outpost view, the treasure box and the shared square.
- <a id="empty_load_step_4"></a>**`Empty_Load_Step_4`**: Empty: one of Load_Game_Resources's loading steps, left with no body.
- <a id="empty_load_step_2"></a>**`Empty_Load_Step_2`**: Empty: one of Load_Game_Resources's loading steps, left with no body.
- <a id="unused_load_step"></a>**`Unused_Load_Step`**: Empty, and called nowhere.
- <a id="empty_load_step_3"></a>**`Empty_Load_Step_3`**: Empty: one of Load_Game_Resources's loading steps, left with no body.
- <a id="empty_load_step_5"></a>**`Empty_Load_Step_5`**: Empty: one of Load_Game_Resources's loading steps, left with no body.
- <a id="empty_load_step_6"></a>**`Empty_Load_Step_6`**: Empty: one of Load_Game_Resources's loading steps, left with no body.
- <a id="load_interface_sounds"></a>**`Load_Interface_Sounds`**: Loads the warning sound (SOUNDFX.LBX entry 0) and the button click sound (entry 2).
- <a id="empty_load_step_7"></a>**`Empty_Load_Step_7`**: Empty: one of Load_Game_Resources's loading steps, left with no body.
- <a id="empty_load_step_8"></a>**`Empty_Load_Step_8`**: Empty: one of Load_Game_Resources's loading steps, left with no body.
- [`Load_Spell_Data`](#load_spell_data): the same code as in `M05A00.C`.
- <a id="load_building_data"></a>**`Load_Building_Data`**: Loads the 36 building records (52 bytes each) of BUILDDAT.LBX entry 0 into building_data.
- <a id="empty_load_step_9"></a>**`Empty_Load_Step_9`**: Empty: one of Load_Game_Resources's loading steps, left with no body.
- <a id="load_combat_panel_picture"></a>**`Load_Combat_Panel_Picture`**: Loads the panel drawn along the bottom of the combat screen (BACKGRND.LBX entry 3).
- <a id="clear_picture_space"></a>**`Clear_Picture_Space`**: Frees every picture loaded into picture_space, leaving it empty for the next screen's pictures.
- <a id="unused_clear_world_rest_block"></a>**`Unused_Clear_World_Rest_Block`**: Frees everything allocated from world_data_rest_block, the rest of world_data_space; nothing calls it.
- <a id="load_unit_pictures"></a>**`Load_Unit_Pictures`**: Loads into picture_space each unit type's picture: the first 120 from UNITS1.LBX, the other 78 from UNITS2.LBX.
- <a id="load_combat_map_pictures"></a>**`Load_Combat_Map_Pictures`**: Loads into picture_space the combat map's pictures: missiles and the vortex (CMBMAGIC.LBX), city, lair and node scenery, roads, water and hits (CMBTCITY, CHRIVER), walls (CITYWALL) and the combat spells' effects.
- <a id="unused_picture_load_step_1"></a>**`Unused_Picture_Load_Step_1`**: Empty, and called nowhere.
- <a id="load_city_view_pictures"></a>**`Load_City_View_Pictures`**: Loads into picture_space the city view's CITYSCAP.LBX pictures: its backdrops by plane and terrain, the buildings, houses, trees and rocks and the city spells' looks; also the unit backdrops (the water one from UNITVIEW) and the gold deficit icon (BACKGRND).
- <a id="empty_diplomacy_load_step"></a>**`Empty_Diplomacy_Load_Step`**: Empty: Clear_Pictures_For_Diplomacy's only loading step after Clear_Picture_Space, left with no body.
- <a id="load_unit_view_pictures"></a>**`Load_Unit_View_Pictures`**: Loads into picture_space the unit view's pictures: the ability icons (SPECIAL.LBX, SPECIAL2), its background, stat icons and frames (UNITVIEW), and the build screen's rows and resource icons.
- <a id="load_item_pictures"></a>**`Load_Item_Pictures`**: Loads into picture_space the items' pictures (ITEMS.LBX) and the ITEMISC.LBX pictures: the hero's item slots, the item popup's background and row marker, the Merging icon and others.
- <a id="load_spell_book_pictures"></a>**`Load_Spell_Book_Pictures`**: Loads into picture_space the spell book's pictures (SPECIAL2.LBX entries 34-43): the book, its page arrows, the realm bar segments and the page.
- <a id="load_pictures_for_overland"></a>**`Load_Pictures_For_Overland`**: Empties picture_space and loads the overland screens' pictures into it: the units, the items, the city view and city screen, and the spell book.
- <a id="load_pictures_for_unit_view"></a>**`Load_Pictures_For_Unit_View`**: Empties picture_space and loads the unit view's pictures into it, with the items and the city view, for the unit view, the build screen, a hero's level-up and the hero and mercenary offers.
- <a id="load_pictures_for_group_list"></a>**`Load_Pictures_For_Group_List`**: Empties picture_space and loads the units' and the unit view's pictures into it, for the list of the units on a square.
- <a id="clear_pictures_for_diplomacy"></a>**`Clear_Pictures_For_Diplomacy`**: Frees the pictures in picture_space for the diplomacy screen, which loads its own into other spaces; its loading step, Empty_Diplomacy_Load_Step, is empty.
- <a id="load_pictures_for_combat"></a>**`Load_Pictures_For_Combat`**: Empties picture_space and loads the combat map's and the spell book's pictures into it.

## S3A8F0.C

Two empty routines, which nothing in the three executables calls or takes the address of.

- <a id="unused_picture_load_step_2"></a>**`Unused_Picture_Load_Step_2`**: Empty, and called nowhere.
- <a id="unused_picture_load_step_3"></a>**`Unused_Picture_Load_Step_3`**: Empty, and called nowhere.

## S3A900.C

- <a id="run_city_screen"></a>**`Run_City_Screen`**: Runs the city screen of city cur_city until the player leaves it for the main screen (cur_screen 5), by OK, Esc or a click on one of the units in the city: resource breakdowns, the Change, Buy and OK buttons, the spell list (scrolling, turning off the player's own), selling back a building, the unit view of a unit (right click), setting the farmers, and a debug dump on the X key.
- <a id="draw_city_screen"></a>**`Draw_City_Screen`**: Draws the city screen of city cur_city (its redraw routine): points its help at what it shows, then draws the 5x5 map, details, buttons, city view and the Trade Goods/Housing note or progress.
- <a id="draw_city_screen_details"></a>**`Draw_City_Screen_Details`**: Draws city cur_city's details on the city screen: its size and name, race (with Plague or Pop.
- <a id="add_city_screen_controls"></a>**`Add_City_Screen_Controls`**: Sets up the city screen's controls for city cur_city anew: a click area on each unit in the city, the city spell list, the city view's areas, the buttons, the townsfolk and the resources.
- <a id="add_city_view_area_controls"></a>**`Add_City_View_Area_Controls`**: Makes each area of the city view (its buildings and features) clickable: city_view_area_controls[i] is the control of city_view_areas[i].
- <a id="add_city_buttons"></a>**`Add_City_Buttons`**: Adds the city screen's Buy (unless city_buy_disabled), Change and OK buttons, each with its letter as hotkey, and the Esc hotkey.
- <a id="draw_city_buttons"></a>**`Draw_City_Buttons`**: Draws the city screen's Buy (greyed out when city_buy_disabled), Change and OK buttons, and the city spell list's scroll arrows when it scrolls.
- <a id="show_building_completed"></a>**`Show_Building_Completed`**: Shows the notice that city cur_city has completed completed_building, with its picture and music, and has the city screen dissolve it in.
- <a id="name_starting_city"></a>**`Name_Starting_City`**: Lets the player name the starting city, city: offers a name picked for its race, and keeps that name if the player clears it.
- <a id="draw_name_starting_city_dialog"></a>**`Draw_Name_Starting_City_Dialog`**: Redraws the Name Starting City dialog: the saved screen, the dialog's picture and its title.
- <a id="set_buildings_sellable"></a>**`Set_Buildings_Sellable`**: Fills buildings_sellable for the city: 0 for each building it has (standing, or sold or destroyed this turn) that it cannot sell back, 1 for the rest.
- <a id="draw_city_units"></a>**`Draw_City_Units`**: Draws the units in the city, cur_group_units, in the city screen's unit grid and steps their enchantment glow; draws nothing when cur_unit is -1. left and top, the grid's corner, go unused: Get_City_Unit_Box places each unit from city_unit_grid_left and city_unit_grid_top, which are what the caller passes.
- <a id="allocate_city_screen_buffers"></a>**`Allocate_City_Screen_Buffers`**: Allocates the city screen's near buffers anew: its text buffers, the producing name, and the lists of sellable buildings, controls and city spells.
- <a id="load_producing_unit_figure"></a>**`Load_Producing_Unit_Figure`**: Empties screen_space down to a fresh minimap_picture block and, when city cur_city is producing a unit, loads that unit type's figure picture for the city screen to show.
- <a id="draw_building_to_bitmap"></a>**`Draw_Building_To_Bitmap`**: Draws building's picture into bitmap as city shows it (Trade Goods, the city race's Housing, the City Walls build picture) at its current frame, and returns in left, top, width and height the solid box of its largest frame, to centre it by in the city screen's production box and the build screen's panel.
- <a id="set_city_buy_disabled"></a>**`Set_City_Buy_Disabled`**: Greys out the city screen's Buy button (city_buy_disabled) when city cur_city's production ends within a turn or needs nothing more, it produces Trade Goods or Housing, or the human player cannot pay the price.
- <a id="draw_city_map_overlays"></a>**`Draw_City_Map_Overlays`**: Draws over the city screen's 5x5 map: shades the four corner squares, which lie outside the city's area, marks the squares it shares with another city, and draws unexplored squares and units.

## S3D460.C

- <a id="run_city_view_screen"></a>**`Run_City_View_Screen`**: Runs the city view of cur_city (another wizard's from the main screen, any city from the spell target screen): its visible units, city spells (the player's own can be turned off) and map.
- <a id="draw_city_view_screen"></a>**`Draw_City_View_Screen`**: Draws Run_City_View_Screen's view of city cur_city, mostly another wizard's, and sets its help: its size and name, race, townsfolk, the units in it (or "No Report" if its square is not seen), city spells and map.
- <a id="allocate_city_view_buffers"></a>**`Allocate_City_View_Buffers`**: Allocates the city view's near buffers anew: its text buffers, the lists of city spells, area controls and townsfolk controls, and its units and their controls.
- <a id="draw_hovered_building_label"></a>**`Draw_Hovered_Building_Label`**: Labels the building or feature whose control is hovered (control, -1 for none) on the city map whose left edge is at left (1 on the city screen, taken as 0): its name, "Destroyed" above a building sold or destroyed this turn, the owner's name above the Fortress.
- <a id="add_city"></a>**`Add_City`**: Adds a blank city at the end of city_list (no owner, no buildings, producing Housing); returns 1, or 0 if the list already holds 99 cities.
- <a id="change_city_owner"></a>**`Change_City_Owner`**: Hands a city to new_owner (captured, rebelling to the neutral player 5, or about to be destroyed): the old owner's city spells on it end, losing their fortress or last city banishes or defeats them (Defeat_Wizard), a summoning circle there returns to their fortress, and the city starts over on Trade Goods.
- <a id="damage_city"></a>**`Damage_City`**: Damages a city: destroys each of its buildings on a destroy_chance percent roll (unless another building it has needs it), listing them in destroyed (which the caller zeroes), kills population_lost thousand of its people, resizes it, and removes it if none are left (an outpost always).
- <a id="remove_city"></a>**`Remove_City`**: Removes a city from the game, razed or emptied: its road goes, the later cities move down in city_list, and its production reports go with it.
- <a id="draw_city_spell_columns"></a>**`Draw_City_Spell_Columns`**: Draws count city spells (city_spell_names indices, with their casters in owners, 10 for Nightshade) in two columns of four from (left, top), each in its caster's banner colour; the cities screen's list for the selected city.
- <a id="remove_city_spell"></a>**`Remove_City_Spell`**: Ends city spell city_spell (a city_spells index) on city city, as when its caster turns it off.
- <a id="unused_get_nth_city_building"></a>**`Unused_Get_Nth_City_Building`**: Returns the building_data index of the city's n-th building (from 0) that stands or was sold or destroyed this turn, or 0 if it has fewer.
- <a id="destroy_building"></a>**`Destroy_Building`**: Marks the city's building destroyed (sold) this turn and returns 1, unless a building the city has, built or replaced, needs it: then returns 0.
- <a id="sell_building"></a>**`Sell_Building`**: Sells the city's building back for price gold to its owner; returns 1 if sold, 0 if another building needs it.
- <a id="can_sell_building"></a>**`Can_Sell_Building`**: Returns 1 if the city's building may be sold; 0 if it was sold or destroyed this turn (*needed_by -1) or a building the city has needs it (*needed_by that building, or what replaced it).
- <a id="building_unneeded_by_producing"></a>**`Building_Unneeded_By_Producing`**: Returns 0 if what the city is producing needs the building, else 1.
- <a id="check_producing_buildings"></a>**`Check_Producing_Buildings`**: Stops what the city is producing (Stop_Producing) if the city no longer has, built or replaced, a building it needs; a terrain need (over 100) is not checked.
- <a id="stop_producing"></a>**`Stop_Producing`**: Stops what the city is producing: for the human player, a production report says it "can no longer produce" it (or, the 20 reports full, it turns to Housing); a computer player chooses anew (-4).
- <a id="get_building_sell_price"></a>**`Get_Building_Sell_Price`**: Returns the gold a building sells back for: a third of its cost, half that for City Walls, at least 1.
- <a id="unused_can_afford_production"></a>**`Unused_Can_Afford_Production`**: Returns 1 if the player has at least as much gold as the production the city still needs, else 0.
- <a id="buy_production"></a>**`Buy_Production`**: Buys what the city is producing: the player pays the Buy price in gold and the city gains the production it still needs, to finish it next turn.
- <a id="get_buy_price"></a>**`Get_Buy_Price`**: Returns the gold it costs to Buy what the city is producing: the production it still needs times 4 if it has none accumulated yet, times 2 if what it has is at least half what is left, else times 3.
- <a id="add_city_resource_controls"></a>**`Add_City_Resource_Controls`**: Makes the city screen's rows of food, production, gold, power and research icons clickable, each row 8 below the last from (x, y): city_resource_controls 0 and 1 are the food eaten and the surplus or shortage, 3 and 4 the gold spent on maintenance and the surplus or shortage, 2, 5 and 6 the other rows.
- <a id="draw_city_resources"></a>**`Draw_City_Resources`**: Draws the city screen's rows of food, production, gold, power and research icons, each row 8 below the last from (x, y), as Add_City_Resource_Controls lays them out: food and gold split into what is eaten or spent and the surplus or shortage, a shortage in the deficit icons.
- <a id="draw_resource_icons"></a>**`Draw_Resource_Icons`**: Draws amount of a resource from (*x_pos, y): ten_picture icons for its tens, one_picture icons for the rest, spaced closer the larger total (the whole row's amount) is, so that the row's tens fit in 0x4F pixels and the row in 0x7D. *x_pos moves on to where the row's next part goes.
- <a id="draw_production_progress"></a>**`Draw_Production_Progress`**: Draws the city screen's production progress for the city: one box per 10 production of what it is producing, rows of 10 (20, closer, past 50), filled as far as its production has come.
- <a id="list_city_spells"></a>**`List_City_Spells`**: Lists the city spells on a city into spells and their casters' wizard indices into owners (10 for Nightshade, which no wizard casts), sorted by owner, highest first; *count gets their number.
- <a id="fill_city_spell_list"></a>**`Fill_City_Spell_List`**: Fills the shown list of city spells for cur_city (city, city view and outpost screens), showing it from the top, with scroll arrows when it holds more than the 6 shown.
- <a id="draw_city_spell_list"></a>**`Draw_City_Spell_List`**: Draws the shown part of the city spell list (city screen, city view and outpost screen) in a column from (left, top), each spell in its caster's banner colour (Nightshade, owner 10, in colour 1).
- <a id="add_city_spell_list_controls"></a>**`Add_City_Spell_List_Controls`**: Makes the city spell list at (left, top) clickable (city screen, city view and outpost screen): its scroll arrows, when it scrolls, and each of the up to 6 spells shown from first_shown_city_spell, which goes back to the top when it is past the end.
- <a id="draw_townsfolk"></a>**`Draw_Townsfolk`**: Draws the city's townsfolk in a row from (x, y), in its race's pictures: the farmers, a gap after those the city needs to feed itself, the workers, a gap, and the rebels.
- <a id="add_townsfolk_controls"></a>**`Add_Townsfolk_Controls`**: Makes the city's farmers and workers clickable, laid out as Draw_Townsfolk draws them from (x, y): townsfolk_controls[i] is the control of the i-th.
- <a id="get_city_unit_box"></a>**`Get_City_Unit_Box`**: Gives the box of the idx-th unit of the group in the city (cur_group_units) in the city screen's grid of units, five to a row.
- <a id="clear_sold_buildings"></a>**`Clear_Sold_Buildings`**: At a turn's end: lets the human player's cities sell again, and takes away every building sold or destroyed this turn, giving back the building it replaced.
- <a id="add_gold"></a>**`Add_Gold`**: Adds amount (or takes away, when negative) to the player's gold, up to 30000.
- <a id="add_mana"></a>**`Add_Mana`**: Adds amount (or takes away, when negative) to the player's mana, up to 30000.
- <a id="get_city_spell_help_entry"></a>**`Get_City_Spell_Help_Entry`**: Returns the help entry (a record of HELP.LBX entry 2) for a city spell, a city_spells index; -1 for none.
- <a id="append_possessive"></a>**`Append_Possessive`**: Makes a name possessive: appends "'" after a final s, else "'s".
- <a id="run_resource_breakdown"></a>**`Run_Resource_Breakdown`**: Shows the window that breaks down the city's food, production, building maintenance, gold, power or research (page, a city_resource_controls index) until the player clicks anywhere.
- <a id="draw_resource_breakdown"></a>**`Draw_Resource_Breakdown`**: Draws the window of a city's breakdown of food, production, building maintenance, gold, power or research (breakdown_page), as Run_Resource_Breakdown's redraw routine: each amount as icons (a food deficit in its own icons, a minus before the Wizards Guild's power upkeep) and what gives or takes it, "(Replaced)" after a building another has replaced; building maintenance lists up to 17 buildings fr
- <a id="draw_breakdown_icons"></a>**`Draw_Breakdown_Icons`**: Draws a breakdown row's amount from (x, y): ten_picture icons for its tens, then one_picture icons for the rest, closer when more than 3; returns the x past them, where the label may go.

## S418B0.C

The city's build screen, where the player chooses what a city is producing, and what a city may build: the choices it lists, the terrain and race a building needs, and the production and turns left to finish it.

- <a id="run_build_screen"></a>**`Run_Build_Screen`**: Runs the build screen for city cur_city: lists what it can build, shows the chosen choice, and sets the city's producing on Ok or on a second click of the chosen choice.
- <a id="allocate_build_screen_buffers"></a>**`Allocate_Build_Screen_Buffers`**: Allocates the build screen's buffers from the near heap: text_buf, the chosen unit's abilities, g_BFF4, the choices and their controls, and the chosen building's BUILDESC record.
- <a id="load_build_choice_figure"></a>**`Load_Build_Choice_Figure`**: Empties screen_space down to a fresh build_item_picture_buf block and, when the build screen's chosen choice is a unit, loads that unit type's figure picture for the unit view to show.
- <a id="add_build_screen_controls"></a>**`Add_Build_Screen_Controls`**: Adds the build screen's controls: a click area and help for each choice's row (buildings in the left column, units in the right), the chosen unit's ability icons, and the Cancel and Ok buttons.
- <a id="draw_build_screen"></a>**`Draw_Build_Screen`**: The build screen's redraw routine: draws the build screen on the back page.
- <a id="draw_build_screen_contents"></a>**`Draw_Build_Screen_Contents`**: Draws the build screen: the chosen choice in the unit view (with its help), then each choice's row, buildings in the left column and units in the right, its name colored by whether it can be built.
- <a id="list_building_allows"></a>**`List_Building_Allows`**: Lists in `list` (*count entries) what `building` allows in city cur_city, for the building view's "Allows": buildings needing it that the city's race may build, then normal unit types (+ 100) of its race or of none (race 14: ships and catapults).
- <a id="list_build_choices"></a>**`List_Build_Choices`**: Lists in `list` what the city may build: up to 12 normal unit types (+ 100) of its race or of none (race 14: ships and catapults) whose two buildings it has, neither sold nor destroyed this turn, then up to 12 buildings it lacks (or lost this turn) that its race may build and whose needs it meets, at most 20 choices in all.
- <a id="city_has_building_terrain"></a>**`City_Has_Building_Terrain`**: Returns 1 if the city has the terrain a building needs (building_1_or_terrain over 100): for 110, ocean or shore on or next to its square; else that terrain on an uncorrupted square of its area.
- <a id="city_production_left"></a>**`City_Production_Left`**: Returns the production the city still needs to finish `producing` (a building, or a unit type + 100), counting what it has accumulated toward what it is producing now; 0 if that is enough.
- <a id="city_production_turns"></a>**`City_Production_Turns`**: Returns the turns the city needs to produce `left` more production, rounded up and at least 1; with no production, 1 if what it is producing is finished, else 999 (never).
- <a id="race_may_build"></a>**`Race_May_Build`**: Returns `building` if the race of city cur_city may build it: neither it nor any building it needs, however indirectly, is forbidden to that race.

## S42F20.C

- <a id="run_main_screen"></a>**`Run_Main_Screen`**: The overland main screen: until the player leaves for another screen or ends the turn, handles the buttons, the map and minimap clicks, the group's units and the movement, advisor and debug keys.
- <a id="add_main_screen_controls"></a>**`Add_Main_Screen_Controls`**: Adds the overland main screen's controls: the group's units (or Next Turn once all units have moved), the map and minimap grids while the view is not scrolling, and the buttons.
- <a id="add_group_order_buttons"></a>**`Add_Group_Order_Buttons`**: Adds the group order buttons Done, Patrol, Wait and the special action's (Build, Purify or Meld) while a group is selected; with none, only Wait, until all units have moved.
- <a id="draw_group_order_buttons"></a>**`Draw_Group_Order_Buttons`**: Draws the group order buttons Done, Patrol, Wait and the special action's, and sets their help; with no group selected, draws Done and Patrol disabled and no special action, all without help.
- <a id="add_menu_bar_buttons"></a>**`Add_Menu_Bar_Buttons`**: Adds the overland map's row of buttons along the top: Game, Spells, Armies, Cities, Magic, Info and Plane.
- <a id="draw_menu_bar_buttons"></a>**`Draw_Menu_Bar_Buttons`**: Draws the overland map's row of buttons along the top: Game, Spells, Armies, Cities, Magic, Info and Plane.
- <a id="add_group_unit_controls"></a>**`Add_Group_Unit_Controls`**: Adds a click area over each unit of the selected group, into group_unit_controls; Run_Main_Screen handles a left click (the control) and a right click (its negative) on them.
- <a id="redraw_main_screen"></a>**`Redraw_Main_Screen`**: Redraws the human player's overland main screen, at the current map view and plane, into the back page: the main screen's redraw routine, and the backdrop of the windows and screens over the map.
- <a id="restore_main_screen"></a>**`Restore_Main_Screen`**: Sets the overland main screen up again after an advisor, a plane change or a group's orders or move: its minimap, controls, the group's blinking, the map view, the redraw routine and the help.
- <a id="move_group_one_square"></a>**`Move_Group_One_Square`**: Without word alignment: at its address, -a puts a pad byte before the switch table, which the executable does not have.

## S44E70.C

- <a id="draw_group_units"></a>**`Draw_Group_Units`**: Draws each unit of the current group in the main screen's group window, on its backdrop, with its banner, damage, level and weapon, then steps the glow and weapon icon animations.
- <a id="set_standard_cursor"></a>**`Set_Standard_Cursor`**: Sets the standard mouse cursor, shape 1, over the whole screen; Run_Main_Screen calls it to restore the cursor after it redraws the map or returns from another screen.
- <a id="empty_group_move_start_hook"></a>**`Empty_Group_Move_Start_Hook`**: Does nothing; Move_Group_To_Square calls it as a group sets off while group_move_started is 0, as it always is: nothing sets it to anything else.
- <a id="unused_rearm_group_move_hook"></a>**`Unused_Rearm_Group_Move_Hook`**: Clears group_move_started; nothing calls it.
- <a id="check_background_music"></a>**`Check_Background_Music`**: At the end of a turn, every fifth turn, restarts the background music when the player's Historian standing calls for another track.
- <a id="pick_background_music_track"></a>**`Pick_Background_Music_Track`**: The MUSIC.LBX background track for the human player's last Historian score against the AI wizards': 99 within a tenth of the highest, 101 within a tenth of a nonzero lowest (taking precedence), else 100.
- <a id="play_background_music"></a>**`Play_Background_Music`**: Fades out the music and, with the Background Music option on, plays the background track Pick_Background_Music_Track chooses from MUSIC.LBX.
- <a id="select_group_of_unit"></a>**`Select_Group_Of_Unit`**: Selects the human player's group on the unit's square, brings it into the map view and starts it blinking.
- <a id="select_summoning_circle_group"></a>**`Select_Summoning_Circle_Group`**: Selects the human player's group at their Summoning Circle, brings it into the map view and starts it blinking; done after units are lost so that no dead group stays selected.

## S451E0.C

- <a id="find_fortress_city"></a>**`Find_Fortress_City`**: The city_list index of the city where wizard player's fortress stands; -1 if it has fallen, or for the neutral player (5).
- <a id="find_summoning_circle_city"></a>**`Find_Summoning_Circle_City`**: The city_list index of the city where wizard player's summoning circle stands; -1 if none, or for the neutral player (5).
- <a id="list_city_garrison"></a>**`List_City_Garrison`**: Lists in units[] the unit_list indices of the garrison of city_list[city], its owner's units on its square (at most 9), and stores their number in *count.
- <a id="list_owner_units_at"></a>**`List_Owner_Units_At`**: Lists in units[] the unit_list indices of owner's units on square (x, y) of plane, or in a tower on that square, and stores their number in *count.
- <a id="list_enemy_units_at"></a>**`List_Enemy_Units_At`**: Lists in units[] the unit_list indices of the units of any owner but owner on square (x, y) of plane, or in a tower there, skipping removed units (owner -1); *count gets their number.
- <a id="list_first_9_units_at"></a>**`List_First_9_Units_At`**: Lists in units[] the unit_list indices of the first 9 units on square (x, y) of plane, or in a tower there, skipping removed units (owner -1), and stores their number in *count.
- <a id="list_units_on_plane_at"></a>**`List_Units_On_Plane_At`**: Lists in units[] the unit_list indices of the units on square (x, y) of plane itself, not those in a tower there, skipping removed units (owner -1); *count gets their number.
- <a id="unused_list_units_at"></a>**`Unused_List_Units_At`**: Lists in units[] the unit_list indices of the units on square (x, y) of plane, or in a tower there, skipping removed units (owner -1), and stores their number in *count; as List_First_9_Units_At without the limit of 9.
- <a id="check_create_outpost_action"></a>**`Check_Create_Outpost_Action`**: Offers Create Outpost (special_action 1) when one of the count units has Create Outpost and is not undead, and a city may be built where the first stands; returns 1 if so.
- <a id="empty_overland_update_hook"></a>**`Empty_Overland_Update_Hook`**: Empty; called near the end of the start of the human player's turn (Run_Next_Turn) and of a group's move (Move_Group_To_Square).
- <a id="unused_overland_stub"></a>**`Unused_Overland_Stub`**: Empty, and never called.
- <a id="find_node_at"></a>**`Find_Node_At`**: The magic_nodes index of the node on square (x, y) of plane, or -1 if there is none.
- <a id="enter_or_leave_tower"></a>**`Enter_Or_Leave_Tower`**: After a stack of count units (unit_list indices in units[]) moves to a square of plane: on a tower's square, unless Planar Seal is in effect, they enter the tower, its owner becomes theirs and the human player explores it on both planes; elsewhere those that were in a tower leave it for plane.
- <a id="update_units_in_towers"></a>**`Update_Units_In_Towers`**: Sets in_tower for every unit: 1 on a tower's square (on either plane), 0 elsewhere, and 0 everywhere while Planar Seal is in effect.
- <a id="disband_unit"></a>**`Disband_Unit`**: Disbands a unit, or dismisses a hero (Remove_Unit mode 1: its items are lost and it can be hired again): the unit view's Dismiss button, the fantastic units of a city that rebels, and units left at sea when the spell that carried them is turned off.
- <a id="apply_nature_awareness"></a>**`Apply_Nature_Awareness`**: Gives the human wizard Nature Awareness, when cast or by the magic screen's RVL cheat: explores every square of both planes, has every wizard meet every other, puts the enchantment in effect, works out the human player's sight anew and redraws the map.
- <a id="unused_scouting_stub"></a>**`Unused_Scouting_Stub`**: Empty, and never called.
- <a id="explore_scouting_range"></a>**`Explore_Scouting_Range`**: Explores for the human player the squares of plane within scouting range of square (x, y): range 1 the square alone, range r the (2r-1)-square block around it, wrapping east-west.
- <a id="change_planes"></a>**`Change_Planes`**: The Plane button: turns the map view to the other plane, *plane, taking player's selected units along if they can change planes; the view stays if they cannot cross at their square, or if Planar Seal is in effect and they could cross or stand on a Tower.
- <a id="check_planar_travel"></a>**`Check_Planar_Travel`**: Whether the selected units of lead_unit's group may Planar Travel to its square on plane: -1 if so; -2 if water there they cannot cross, a lair, a city not theirs or Spell Warded, enemy units, or more than 9 units together bar the way.

## S46070.C

Next Turn and the start of a new overland turn: dead units cleared out of the unit list, the human player's production reports, every unit's moves and orders renewed, and the wizards met through Nature Awareness; also the scouting range of the units on a square.

- <a id="delete_dead_units"></a>**`Delete_Dead_Units`**: Deletes from unit_list every dead unit (owner not a player 0..5; Remove_Unit sets -1), lowering by one each wizard's hero unit index above it.
- <a id="group_scouting_range"></a>**`Group_Scouting_Range`**: Returns the longest scouting range among the player's units on the square (x, y, plane), counting units in a tower on either plane; at least 1.
- <a id="unused_turn_stub"></a>**`Unused_Turn_Stub`**: An empty routine; nothing calls it.
- <a id="run_next_turn"></a>**`Run_Next_Turn`**: Runs Next Turn: ends the overland turn, shows the human player's production reports, each with the city screen (an item a city can no longer produce, which it trades for Housing, or a building completed), and starts the new turn: the units' moves, an overland spell whose casting is done, and the next unit to move.
- <a id="reset_computer_unit_turns"></a>**`Reset_Computer_Unit_Turns`**: Starts the turn of every unit but the human player's (a loaded game keeps theirs as saved), as Reset_Unit_Turns does for all, then runs Update_Wizard_Contacts.
- <a id="reset_unit_turns"></a>**`Reset_Unit_Turns`**: Starts every unit's turn: full moves, wait and done orders cleared, units on patrol, building a road, casting or in Stasis finished; then runs Update_Wizard_Contacts.
- <a id="update_wizard_contacts"></a>**`Update_Wizard_Contacts`**: Marks each wizard as having met itself, and a wizard under Nature Awareness and every other wizard with a unit that is not under Invisibility as having met each other; then works out the human player's sight anew (Update_Visible_Squares).

## S46890.C

Moving groups on the overland map: selecting a group's units, sending them off or on along their orders, picking the next unit to move, the group's special actions (Build Road, Purify, Meld) and the Purify orders' progress at a turn's end.

- <a id="toggle_group_unit"></a>**`Toggle_Group_Unit`**: Selects or deselects group unit index (its button clicked in the group window).
- <a id="move_group_to_square"></a>**`Move_Group_To_Square`**: Moves the player's group toward square dest_x, dest_y (clicked on the map or a step by key), then reselects it where it stands and, once it is out of Moves, marks its units without orders Done and moves on to the next unit.
- <a id="continue_group_move"></a>**`Continue_Group_Move`**: Moves the units of lead_unit's group that are ordered (go to or move) to (dest_x, dest_y) on along their path, along the road when all build one; units left standing lose the order, the path left is cached for a computer wizard. *view_x, *view_y: map view; returns 1 if moved.
- <a id="advance_to_next_unit"></a>**`Advance_To_Next_Unit`**: Moves on to the player's next unit to move (Select_Next_Unit) and centres the map view (*view_x, *view_y, *plane) on its group, first carrying each unit with a go to order (3) on along its path; when none is left, sets all_units_moved and redraws the map.
- <a id="select_next_unit"></a>**`Select_Next_Unit`**: Makes cur_unit the player's unfinished unit nearest map_focus_x/y on *plane_ptr (or in a tower), skipping those purifying (8) or with order 100 and taking a waiting one (5) only when no other is left on that plane, which wakes them all; then tries the other plane.
- <a id="update_special_action"></a>**`Update_Special_Action`**: Sets special_action to the one the group's selected units can take (Build Road, Create Outpost, Purify or Meld, the last offered winning), -1 for none.
- <a id="list_selected_group_units"></a>**`List_Selected_Group_Units`**: Lists the unit_list index of each selected unit of the group in units[] and stores how many in *count.
- <a id="list_group_units_to_move"></a>**`List_Group_Units_To_Move`**: Lists in units[] the group's units that move when it is sent off, and stores how many in num_units: the selected ones not under a go to order; but if any of them is a transport, those transports, and, off a city, the units they carry (heroes ride free) and those that fly or swim along, or, when none needs carrying, every non-transport without a go to order, selected or not.
- <a id="list_units_ordered_to"></a>**`List_Units_Ordered_To`**: Lists in units[] the units of player's group with lead_unit that move on an order (go to or move) to (dest_x, dest_y), and stores how many in *num_units: those with Moves left and the same road_turns_left as lead_unit; but if a transport is so ordered, the ordered transports, and, off a city, the units they carry and those that fly or swim along, or, when none needs carrying, every non-transport o
- <a id="check_build_road_action"></a>**`Check_Build_Road_Action`**: Offers Build Road (special_action 0) when one of the count units has Construction and the first does not stand on a sailable square; returns 1 if so.
- <a id="check_purify_action"></a>**`Check_Purify_Action`**: Offers Purify (special_action 2) when one of the count units has Purify and the first stands on Corruption on the plane shown; returns 1 if so.
- <a id="check_meld_action"></a>**`Check_Meld_Action`**: Offers Meld (special_action 9) when one of the count units has Meld With Node and the first stands on a node: one not its wizard's unless it is Warped, its wizard's own only for a Guardian Spirit (spell_data[129]'s unit) and while no Guardian Spirit holds it; returns 1 if so.
- <a id="meld_selected_units"></a>**`Meld_Selected_Units`**: The Meld button: one of the selected units of the group melds with the node they stand on.
- <a id="meld_spirit_of_group"></a>**`Meld_Spirit_Of_Group`**: Melds one of the count group_units (a Guardian Spirit first, else the last with Meld With Node) with the node under the first, unless the node is Warped: an enemy node's Guardian Spirit is beaten on 25 in 100, else the spirit dies; a Guardian Spirit stays to hold the node as one.
- <a id="advance_purify_orders"></a>**`Advance_Purify_Orders`**: At a turn's end advances the Purify orders (8): a unit without Purify loses its order; each group's purifiers add up their turns so far (dest_x) and count one more, and when the sum reaches 4 the square's Corruption ends and they are done.
- <a id="any_unit_without_standing_order"></a>**`Any_Unit_Without_Standing_Order`**: Returns 1 if human_player has a unit without a standing order (patrol 1, go to 3 or purify 8), 0 if all of them have one; the turn then ends by itself only in the first case.

## S485E0.C

The overland map's active group: choosing the units on a square as the group, giving it orders, sending it through Earth Gate and keeping its square in the map view; and opening a unit's overland unit view.

- <a id="empty_player_group_hook"></a>**`Empty_Player_Group_Hook`**: Does nothing and returns 0; callers pass it a player, often just before choosing that player's group.
- <a id="select_group_at_square"></a>**`Select_Group_At_Square`**: Selects the player's group on square x, y of the plane, strongest first; for the human player whose units all go to, finds the path to show; brings the current unit's square into the map view at view_x, *view_y, updates the special action and enters or leaves a tower.
- <a id="sort_group_set_cur_unit"></a>**`Sort_Group_Set_Cur_Unit`**: Sorts the group strongest first (Melee plus Range, a transport counting 50 so transports lead) and makes its first selected unit, else its first unit, the current unit.
- <a id="build_group_at_square"></a>**`Build_Group_At_Square`**: Makes cur_group_units the player's units on square x, y of the plane (or in a tower there), selecting those with moves left whose turn is not over and waking those of them that Wait; units under a Purify order stay unselected.
- <a id="show_square_in_map_view"></a>**`Show_Square_In_Map_View`**: Brings square x, y into the map view (top left square *view_x, *view_y, 12 by 10 squares): centres the view on it if it is out of view, else scrolls one square if it lies on the edge; redraws the plane's map.
- <a id="scroll_map_view_at_edge"></a>**`Scroll_Map_View_At_Edge`**: Scrolls the map view (top left square *view_x, *view_y, width by height squares) one square wherever square x, y lies on its edge, the columns wrapping round; returns 1 if it scrolled.
- <a id="empty_selected_units_hook"></a>**`Empty_Selected_Units_Hook`**: Does nothing and returns 0; Select_Group_At_Square passes it the count and list of the group's selected units.
- <a id="set_group_order"></a>**`Set_Group_Order`**: Gives the group's selected units an order: 0 none (all units), 1 Patrol, 2 build road, 3 go to square dest_x, dest_y (all units ordered 0, 3 or 4), 4 Done, 5 Wait, 8 Purify; then redraws the map at *view_x, *view_y, *plane.
- <a id="move_group_through_earth_gate"></a>**`Move_Group_Through_Earth_Gate`**: Moves the group's selected units that can still move, at a cost of 1 move each, from their city to the city at x, y, plane if both cities share plane and owner, both have the human player's (wizard 0's) Earth Gate, and the 9 units a square holds have room for them.
- <a id="show_overland_unit_view"></a>**`Show_Overland_Unit_View`**: Opens the overland unit view (Ok and Dismiss) of a unit at screen 31, 6, zooming out from the rectangle left, top, right, bottom where the unit was clicked; loads the unit into battle_unit first, for the stats the view shows.

## S493B0.C

The overland main screen and its panels: the gold and mana totals, the units drawn with their banners, spell glow, damage, levels and weapons, the group's Moves and move types, whether it can change planes, the city at a square, and whether Planar Seal is in effect.

- <a id="draw_gold_and_mana"></a>**`Draw_Gold_And_Mana`**: Draws the human player's gold (GP) and mana (MP) on the main screen, in font style 0 instead of 1 when either has five digits.
- <a id="draw_main_screen"></a>**`Draw_Main_Screen`**: Draws the whole overland main screen: the map view of plane, scrolled as Scroll_And_Draw_Map_View does, the minimap, the group's units and orders or else the income and Next Turn panels, the gold and mana, the shown path, the menu bar and the Moves.
- <a id="add_unit_spell_glow"></a>**`Add_Unit_Spell_Glow`**: Outlines unit_picture_buf, the unit's figure, in the glow of its first unit spell in the order below, in that spell's realm's colors at glow_step; an invisible unit gets no glow.
- <a id="step_unit_glow"></a>**`Step_Unit_Glow`**: Advances the enchanted units' outline glow, glow_step, one frame every second call.
- <a id="draw_unit_with_banner"></a>**`Draw_Unit_With_Banner`**: Draws a unit at x, y: its owner's banner square, unless mode is 0, then Draw_Unit_Picture's picture. mode: 0 unselected and 1 selected in the group panel (1 also the human player's in a list or city), 2 on the map, 3 another wizard's in a list.
- <a id="draw_unit_picture"></a>**`Draw_Unit_Picture`**: Draws a unit's picture at x, y in its owner's banner colors: invisible ones outlined, the human player's patrolling ones grey, with its spell glow; modes 0 and 1 (as Draw_Unit_With_Banner) add the human player's order letter: B build road, P purify, G go to (B if building a road), C casting.
- <a id="draw_unit_damage_level_weapon"></a>**`Draw_Unit_Damage_Level_Weapon`**: Draws over a unit's picture at x, y: when damaged, a bar of the hit points it has left, in one of three colours by how many; its level's pips; its Magic, Mithril or Adamantium Weapon icon.
- <a id="draw_selected_units_moves"></a>**`Draw_Selected_Units_Moves`**: Draws "Moves:" and the Moves the group's selected units have left, with Draw_Move_Type_Icons's icons, in the main screen's panel, and gives it its help entry; nothing when they have no Moves.
- <a id="draw_move_type_icons"></a>**`Draw_Move_Type_Icons`**: Draws the icons of a unit's move types, or the selected units' if unit is -1, right-aligned in three places from x, y: planar travel, then flying, sailing or the land ones, else walking.
- <a id="selected_units_can_change_planes"></a>**`Selected_Units_Can_Change_Planes`**: Returns 1 if every selected unit of the group (every unit, when none is selected) can change planes: by Planar Travel, its own or its items', by Plane Shift, or through an Astral Gate.
- <a id="group_at_astral_gate"></a>**`Group_At_Astral_Gate`**: Returns 1 if the group's first unit stands on the square of a city, on either plane (Arcanus looked at first), under the human player's (wizard 0's) Astral Gate, letting it change planes; else 0.
- <a id="selected_units_moves"></a>**`Selected_Units_Moves`**: Sets group_moves to, and returns, the Moves (in half moves) the selected units of the group have left: the lowest of theirs, except that the first transport's are taken outright and a Wind Walking unit's replace those of the units before it; 0 if none is selected.
- <a id="update_group_moves"></a>**`Update_Group_Moves`**: Sets group_moves to, and returns, the Moves (in half moves) the whole group has left, as Selected_Units_Moves does; if the last Wind Walking unit before any transport has Moves left, the units out of Moves without Wind Walking get half a move back and are no longer finished.
- <a id="find_city_at"></a>**`Find_City_At`**: Returns the index in city_list of the city at x, y on plane, or -1 if there is none.
- <a id="planar_seal_in_effect"></a>**`Planar_Seal_In_Effect`**: Returns 1 if any wizard has Planar Seal (global enchantment 20) in effect, else 0.

## S4A5D0.C

- <a id="reset_screen_space"></a>**`Reset_Screen_Space`**: Frees everything in screen_space but the main screen's minimap_picture, allocated first in it again (0x12f paragraphs); screens call it before allocating their own buffers and as they close.
- <a id="allocate_main_screen_minimap"></a>**`Allocate_Main_Screen_Minimap`**: The same as Reset_Screen_Space: the main screen calls it as it opens and as it comes back from a window or a move, to allocate its minimap_picture first in an emptied screen_space.
- <a id="build_main_screen_minimap"></a>**`Build_Main_Screen_Minimap`**: Builds minimap_picture, the main screen's 58 by 30 minimap, round the square at the center of the 12 by 10 map view.
- <a id="draw_income_panel"></a>**`Draw_Income_Panel`**: Draws the main screen's income panel when no group is selected: the human player's net Gold, Food and Mana a turn, a shortage flashing red, and the lasting conjunction, moon or Mana Short.
- <a id="draw_next_turn_panel"></a>**`Draw_Next_Turn_Panel`**: Draws the main screen's Next Turn panel, with its help, when the human player has no unit left to move (all_units_moved), and hides the active group: the button pressed while the turn is ending (cur_screen -1), else the enchanted units' glow steps on.
- <a id="stop_shortage_flash"></a>**`Stop_Shortage_Flash`**: Stops negative gold, food and mana flashing red in the main screen's panel (the end of a turn, the merchant's, hero and mercenary offers, the overland spell book).
- <a id="start_shortage_flash"></a>**`Start_Shortage_Flash`**: Lets negative gold, food and mana flash red in the main screen's panel again.
- <a id="draw_disabled_order_buttons"></a>**`Draw_Disabled_Order_Buttons`**: Draws the main screen's group order buttons disabled, when no group is selected or a spell's target is being chosen: Done, Patrol, Wait and the special action, blank when there is none.
- <a id="get_group_unit_box"></a>**`Get_Group_Unit_Box`**: Gives the box of the slot-th unit of cur_group_units in the main screen's group window, three to a row.
- <a id="find_go_to_path"></a>**`Find_Go_To_Path`**: Finds the path the selected group under a go to order takes from unit's square to its destination, into path_x, path_y and num_path_steps, for the map view to show (path_shown); building a road, it is the rest of the straight line from the road's start.
- <a id="draw_path_markers"></a>**`Draw_Path_Markers`**: Marks the group's path on the map view: a path marker on each of its num_steps squares that is in view.

## S4AFA0.C

- <a id="run_cities_screen"></a>**`Run_Cities_Screen`**: Runs the cities screen (cur_screen 3): lists the human player's cities and scrolls them; a click on a row goes to that city's screen (an outpost's square on the main screen), a right-click to its build screen or outpost screen, and OK or Escape back to the main screen.
- <a id="draw_city_list_minimap"></a>**`Draw_City_List_Minimap`**: Draws the city list screen's minimap, centred on the highlighted row's city with its square marked.
- <a id="load_cities_screen"></a>**`Load_Cities_Screen`**: Sets up the cities screen: allocates its city lists (100 cities, 9 shown rows), text and city spell buffers and minimap picture, and loads its background, OK button and scroll arrow pictures.
- <a id="draw_cities_screen"></a>**`Draw_Cities_Screen`**: Draws the cities screen: scroll arrows, title, column headers, the human player's gold and mana, a row per shown city (cities_screen_cur_row's highlighted) and that city's name, city spells and minimap.
- <a id="list_player_cities"></a>**`List_Player_Cities`**: Lists the human player's cities for the city list screen; a city producing nothing (0) is set to Housing (2).
- <a id="list_shown_cities"></a>**`List_Shown_Cities`**: Copies the cities of the shown page, from first_shown_row on, into the shown rows.
- <a id="add_city_row_controls"></a>**`Add_City_Row_Controls`**: Adds a click area over each shown row of the city list, keeping its control in cities_screen_row_controls.
- <a id="count_shown_city_rows"></a>**`Count_Shown_City_Rows`**: Sets how many rows the city list shows: 9, or all the player's cities if fewer. first_shown_row is never negative, so the first cap always leaves 9.

## S4C040.C

The Army List: the screen of the human player's groups and heroes, with their upkeep, its drawing, click areas, scrolling and work buffers.

- <a id="run_army_list_screen"></a>**`Run_Army_List_Screen`**: Runs the Army List screen: clicking a unit or hero selects its group and, like OK or Esc, goes back to the main screen; Items goes to the hero items screen; a right-click shows a unit's view.
- <a id="army_list_draw"></a>**`Army_List_Draw`**: Draws the Army List: the "The Armies Of" title, the gold, mana and food upkeep, the scroll arrows, the hero portraits, the grid of groups with the selected unit framed, and that unit's name, enchantments and minimap.
- <a id="army_list_add_controls"></a>**`Army_List_Add_Controls`**: Adds the Army List's click areas: one per unit in the shown rows, one per shown row, and one per hero slot whose hero is alive (-1000 and no unit for an empty slot).
- <a id="army_list_unit_rect"></a>**`Army_List_Unit_Rect`**: Gives the rectangle of the unit at a position in the Army List's grid of shown groups.
- <a id="army_list_draw_minimap"></a>**`Army_List_Draw_Minimap`**: Draws the Army List's minimap round the selected unit's square, that square marked.
- <a id="army_list_scroll_to_unit"></a>**`Army_List_Scroll_To_Unit`**: Returns a unit's (unit_list index) position in the Army List's grid; if it is not shown, first scrolls the list down from its top until it is.
- <a id="army_list_find_groups"></a>**`Army_List_Find_Groups`**: Counts the human player's units and lists the map squares of their groups for the Army List; a unit in a Tower joins a group on the same square of either plane.
- <a id="army_list_fill_rows"></a>**`Army_List_Fill_Rows`**: Fills the Army List's shown rows, one group each from first_shown_row, with the human player's units there.
- <a id="army_list_set_shown_rows"></a>**`Army_List_Set_Shown_Rows`**: Sets how many rows the Army List shows: six at most, and no more than there are groups.
- <a id="army_list_allocate_and_load"></a>**`Army_List_Allocate_And_Load`**: Allocates the Army List's buffers anew and loads its pictures: the background (drawn and kept on page 2), the arrows and buttons, the portraits of the human player's living heroes, and the minimap's bitmap.
- <a id="unused_draw_hyphenated_text"></a>**`Unused_Draw_Hyphenated_Text`**: Draws text wrapped within width; if it cannot be wrapped there at all (a single word too wide), draws its first half with a hyphen and its second half line_height lower.
- <a id="army_list_hero_rect"></a>**`Army_List_Hero_Rect`**: Gives the rectangle of one of the Army List's six hero portraits, three down each side.

## S4D7A0.C

The overland map view: scrolling and drawing it with its minimap, the active group's blink, which unit, city or node each of its squares shows, and the units' draw priorities that decide it.

- <a id="scroll_and_draw_map_view"></a>**`Scroll_And_Draw_Map_View`**: Scrolls the map view (*view_x, *view_y) one square toward (target_x, target_y), the short way round the 60 columns, then rebuilds its minimap and draws it, width x height squares at (left, top), with the active group's blink when it did not move; the human player's view is also kept in map_view_x, map_view_y.
- <a id="clamp_map_view_target"></a>**`Clamp_Map_View_Target`**: Keeps the map view's scroll target on the map: rows 0..30, columns wrapped to 0..59; a view at column 0 bound for the far east starts from column 60 instead.
- <a id="unused_copy_argument"></a>**`Unused_Copy_Argument`**: Uncalled: stores its argument in a local and returns nothing, though declared int (AX holds the argument on return).
- <a id="stop_group_blink"></a>**`Stop_Group_Blink`**: Stops the active group blinking: it is drawn steadily on the map view (group_blink_frame -1).
- <a id="hide_active_group"></a>**`Hide_Active_Group`**: Hides the active group: neither the blink nor the map view draws it (group_blink_frame -2).
- <a id="start_group_blink"></a>**`Start_Group_Blink`**: Starts the active group blinking (group_blink_frame 0) while it has units and some are left to move, and has the next map view draw redraw every square.
- <a id="draw_group_blink"></a>**`Draw_Group_Blink`**: Steps the active group's blink on the map view at (view_x, view_y) and, in its shown frames (4..7, or drawn steadily), draws its first selected unit on its square and rebuilds the minimap marking it.
- <a id="set_minimap_size"></a>**`Set_Minimap_Size`**: Sets the minimap's size, in map squares.
- <a id="draw_minimap"></a>**`Draw_Minimap`**: Draws the minimap at (left, top), width by height pixels, with corner marks round the 12x10 squares of the map view at its center.
- <a id="fill_map_view_squares"></a>**`Fill_Map_View_Squares`**: Fills map_view_squares for the 12x10 map view at (view_x, view_y) on the plane: in each square an explored city (1000 + its index), else the visible unit of highest draw priority, else -1; x wraps round the 60 columns.
- <a id="add_nodes_to_map_view_squares"></a>**`Add_Nodes_To_Map_View_Squares`**: Marks each explored node on the plane within the 12x10 map view at (view_x, view_y) in map_view_squares, as 1100 + its node index; x wraps round the 60 columns.
- <a id="redraw_map_around_square"></a>**`Redraw_Map_Around_Square`**: Redraws the map in the 3x3 squares round the map view square at screen position (screen_x, screen_y), the map view's top left square being (view_x, view_y): it wipes a moving unit's trail.
- <a id="set_unit_draw_priorities"></a>**`Set_Unit_Draw_Priorities`**: Sets each unit's draw priority, which decides the unit shown on a crowded square: its type's melee plus range (at least 1), 50 more for a transport, -1 for a dead unit or another wizard's invisible one.
- <a id="clear_group_draw_priority"></a>**`Clear_Group_Draw_Priority`**: Gives the active group's units draw priority 0, so the map view leaves them to the group blink.
- <a id="unsealed_tower_at_square"></a>**`Unsealed_Tower_At_Square`**: Returns 1 if one of the 6 towers stands on square (x, y) and Planar Seal is not in effect, else 0; the plane is unused, as a tower stands on both.

## S4E4C0.C

- <a id="center_map_view"></a>**`Center_Map_View`**: Centers the 12 x 10 square map view on square (x, y) of a plane: sets *view_x, *view_y to its top-left square (the column wrapped round the world, the row kept on the map) and refills it.
- <a id="center_city_map"></a>**`Center_City_Map`**: Centers the city screen's 5 x 5 square map on the city's square (x, y) of a plane, as Center_Map_View does the map view: sets *map_x, *map_y to its top-left square and refills the map view squares.
- <a id="get_minimap_origin"></a>**`Get_Minimap_Origin`**: Sets *origin_x, *origin_y to the top-left square of a width x height minimap centred on square (x, y): the column wraps round the world, the row is not clamped.
- <a id="draw_unexplored_squares"></a>**`Draw_Unexplored_Squares`**: Covers the unexplored land of a width x height square map drawn at (left, top) from square (map_x, map_y) of a plane: black over unexplored squares, an edge over partly explored ones.
- <a id="draw_map_view_cities"></a>**`Draw_Map_View_Cities`**: Draws the cities on explored squares in or touching the overland map view, a width x height square map drawn at (left, top) from square (map_x, map_y) of a plane: walled or not, sized by population, in their owners' banner colours.
- <a id="explore_square"></a>**`Explore_Square`**: Explores square (x, y) of a plane.
- <a id="explore_block_corner"></a>**`Explore_Block_Corner`**: If each square of the 2x2 block from (x, y) of a plane has two opposite or three explored corners (Explore_Square), explores the corner the four share.
- <a id="smooth_explored_edges"></a>**`Smooth_Explored_Edges`**: Smooths the explored edges (Explore_Square) over the 5x5 squares round (center_x, center_y) of a plane: where a square's explored corners and its neighbour's match a rule, adds corners to each.
- <a id="draw_minimap_marking_square"></a>**`Draw_Minimap_Marking_Square`**: Draws at (left, top) a minimap of squares_wide x squares_high squares centred on square (x, y) of a plane, that square marked in white for four redraws of every eight (the Cities and Army lists' minimap of the selected city or unit).

## S4F4F0.C

- <a id="run_road_building_screen"></a>**`Run_Road_Building_Screen`**: Runs the Road Building screen (cur_screen 7): sums the group's Construction (+1 for each builder with Endurance), lets the player plot a road on the map, on OK orders the group's builders to build it, and leaves for the main screen (cur_screen 5) on OK or Cancel.
- <a id="add_road_building_controls"></a>**`Add_Road_Building_Controls`**: Adds the road-building screen's controls: the map and minimap click grids while the view is not scrolling, and the Cancel (C) and OK (O) buttons; the other main-screen controls are cleared.
- <a id="draw_road_building_screen"></a>**`Draw_Road_Building_Screen`**: Draws a frame of the road-building screen to the back page: the scrolled map view, the main screen's frame, minimap, menu bar and gold and mana, the Road Building panel and the planned road.
- <a id="draw_road_building_panel"></a>**`Draw_Road_Building_Panel`**: Draws the Road Building panel beside the map: its title, the OK/Cancel backdrop, and the turns the road will take to build or, if road_turns is -1, that water blocks it.
- <a id="draw_road_path"></a>**`Draw_Road_Path`**: Draws the planned road on the map, square centre to square centre, in 4 colors that cycle each frame (another 4 if road_turns is -1, blocked by water); a step to view column 29 is left undrawn.
- <a id="plot_road_path"></a>**`Plot_Road_Path`**: Plots the road from the start square toward the clicked square (x, y), at most 10 squares, and sets road_turns to the turns to build it: cut short at 120 turns, -1 at large water.
- <a id="lowest_group_movement"></a>**`Lowest_Group_Movement`**: Returns the lowest Movement (in half moves) among the group's selected units whose turn is not finished, or 0 if none.
- <a id="list_group_road_builders"></a>**`List_Group_Road_Builders`**: Lists the unit_list index of each selected unit of the group that can build a road now (Construction, moves left, turn not finished) in units[] and stores how many in *count.
- <a id="order_road_building"></a>**`Order_Road_Building`**: Orders the count units in units[] (unit_list indices) to build a road to (x, y): each goes there and, having Construction, starts with its own square's turns divided by road_construction_total.

## S50200.C

The overland spell target screen: the map view on which the human player picks a unit, group, city, magic node or map square as the target of an overland spell, with its controls, its drawing, its casting panel and the map view's target cursors.

- <a id="pick_spell_target"></a>**`Pick_Spell_Target`**: Runs the map view's spell target screen, where the human player picks a target of the kind (as spell_target_kind) for spell_name; returns 1 with the target (*target_y, *target_plane -1 unless a square) and its cell's screen position, or 0 if cancelled.
- <a id="add_spell_target_controls"></a>**`Add_Spell_Target_Controls`**: Adds the spell target screen's controls: the menu bar buttons, the map and minimap click grids while the view is not scrolling, and the Cancel (C) button; the other main-screen controls are cleared.
- <a id="draw_spell_target_screen"></a>**`Draw_Spell_Target_Screen`**: Draws the spell target screen to the back page: the scrolled map view, the main screen's frame, minimap, buttons, gold and mana, and the casting panel with Cancel; also rebuilds the map view's target regions.
- <a id="square_to_map_view_position"></a>**`Square_To_Map_View_Position`**: Turns the map square *x, *y into the screen position of its cell in the 12 by 10 map view whose top left square is view_x, view_y (the view may wrap past x 59); 1 if it is in view, else 0 and 0, 0.
- <a id="allocate_spell_target_buffers"></a>**`Allocate_Spell_Target_Buffers`**: Allocates the spell target screen's buffers anew: the main screen's minimap_picture first in screen_space, then near the map view's mouse regions and the casting prompt.
- <a id="build_spell_target_prompt"></a>**`Build_Spell_Target_Prompt`**: Writes the casting prompt "Select a <kind> as the target for a <spell_name> spell." into spell_target_prompt, kind as in spell_target_kind; \002 and \001 set off the spell's name.
- <a id="unused_clamp_spell_target_cell"></a>**`Unused_Clamp_Spell_Target_Cell`**: Sets *col, *row to the map view cell new_col, new_row, moved in off the view's edge, as Pick_Spell_Target keeps spell_target_col and spell_target_row.
- <a id="clear_spell_target"></a>**`Clear_Spell_Target`**: Clears the spell target: no unit, city, node or square chosen.
- <a id="set_spell_target_friendly_group"></a>**`Set_Spell_Target_Friendly_Group`**: Targets the friendly group of the unit unit_idx.
- <a id="set_spell_target_city"></a>**`Set_Spell_Target_City`**: Targets the city city_idx, friendly or enemy.
- <a id="set_spell_target_enemy_group"></a>**`Set_Spell_Target_Enemy_Group`**: Targets the enemy group of the unit unit_idx.
- <a id="set_spell_target_node"></a>**`Set_Spell_Target_Node`**: Targets the magic node node_idx.
- <a id="set_spell_target_square"></a>**`Set_Spell_Target_Square`**: Targets the map square under map view cell col, row; 1 if it is explored or the spell is Earth Lore (spell 10), else 0 and the target is cleared.
- <a id="set_spell_target_mouse_regions"></a>**`Set_Spell_Target_Mouse_Regions`**: Gives each cell of the 12 by 10 map view a mouse region: the animated target cursor over a valid target for spell_target_kind (a space must be explored, unless for Earth Lore), else cursor 3; cursor 1 outside.
- <a id="draw_casting_panel"></a>**`Draw_Casting_Panel`**: Draws the casting panel at the right of the map view: "Casting" over the casting prompt, with the Cancel panel below; steps casting_cycle_down and casting_cycle_up on through 0..3.

## S51540.C

- <a id="get_selected_move_types"></a>**`Get_Selected_Move_Types`**: Fills move_types[0..5], as Get_Group_Move_Types does, for the selected units of the map's group, or for all of them while none is selected.
- <a id="get_group_move_types"></a>**`Get_Group_Move_Types`**: Sets move_types[0..5] to 1 for each move type the num_units units have as a group, else 0: 1 forester, 2 mountaineer, 3 swimming, 4 sailing, 5 flying ([0] is always cleared).
- <a id="unit_is_flying"></a>**`Unit_Is_Flying`**: 1 if the unit flies: its type flies, it has Flight or Wind Walking or Chaos Channels gave it Demon Wings; else 0.
- <a id="unit_has_wind_walking"></a>**`Unit_Has_Wind_Walking`**: 1 if the unit has Wind Walking, as an enchantment or its type's ability; else 0.
- <a id="unit_can_cross_water"></a>**`Unit_Can_Cross_Water`**: 1 if the unit can cross water: its type sails or swims or it has Water Walking; else 0.
- <a id="unit_is_sailing"></a>**`Unit_Is_Sailing`**: 1 if the unit's type sails, as ships do; else 0.
- <a id="unit_can_swim"></a>**`Unit_Can_Swim`**: 1 if the unit swims: its type swims or it has Water Walking; else 0.
- <a id="items_give_wind_walking"></a>**`Items_Give_Wind_Walking`**: Always 0: the hero-item check paired with Unit_Has_Wind_Walking, as Items_Give_Water_Walking is with Unit_Can_Cross_Water and Items_Give_Flight with Unit_Is_Flying; no item power gives Wind Walking.
- <a id="items_give_water_walking"></a>**`Items_Give_Water_Walking`**: 1 if the unit is a hero whose items give it Water Walking; else 0.
- <a id="items_give_flight"></a>**`Items_Give_Flight`**: 1 if the unit is a hero whose items give it Flight or Wind Walking; else 0.
- <a id="unit_has_invisibility"></a>**`Unit_Has_Invisibility`**: 1 if the unit is invisible: its hero items or its enchantment give Invisibility, or its type has the ability; else 0.
- <a id="unit_has_endurance"></a>**`Unit_Has_Endurance`**: 1 if the unit has Endurance as an enchantment; else 0 (its hero items are not counted).
- <a id="items_give_planar_travel"></a>**`Items_Give_Planar_Travel`**: 1 if the unit is a hero whose items give it Planar Travel; else 0.
- <a id="unit_is_non_corporeal"></a>**`Unit_Is_Non_Corporeal`**: 1 if the unit is non corporeal: its type has the ability, or its enchantment or hero items give Wraith Form; else 0.

## S52040.C

- <a id="run_combat_unit_view"></a>**`Run_Combat_Unit_View`**: Opens the unit view of a unit in combat at screen x, y, in place (left, top, right, bottom go unused), with its figure or hero portrait, then loads the combat screen's pictures again.
- <a id="run_overland_unit_view"></a>**`Run_Overland_Unit_View`**: Opens the unit view of a unit on the overland map at screen x, y, zooming out from the rectangle left, top, right, bottom, then loads the main screen's pictures again.
- <a id="run_unit_view"></a>**`Run_Unit_View`**: Runs the unit view of a unit at screen x, y (mode as unit_view_mode), zooming out from the rectangle left, top, right, bottom unless unit_view_no_zoom: its items' popups, turning off its enchantments, Dismiss/Disband.
- <a id="draw_unit_view_screen"></a>**`Draw_Unit_View_Screen`**: Draws the unit view screen of Run_Unit_View, its redraw routine: the zoom beam when it zoomed out, the panel, the Ok and Dismiss buttons' backs (none in combat) and the ability arrows when they scroll.
- <a id="draw_unit_view"></a>**`Draw_Unit_View`**: Draws the unit view's panel: a unit's picture or hero portrait, name, Moves, Upkeep, stats and abilities (mode 1 overland, 2 combat, as unit_view_mode), or in mode 0 a city's build choice (unit is a building, or 100 + a unit type) with its Cost and, for a building, Maintenance and what it Allows. list and count are its abilities; item_picture_buf the bitmap a hero's items glow in.
- <a id="draw_unit_upkeep"></a>**`Draw_Unit_Upkeep`**: Draws the unit view's Upkeep as gold, mana and food icons in a row, for a unit, or for a unit type that a city can build when unit is the type negated.
- <a id="draw_stat_icons"></a>**`Draw_Stat_Icons`**: Draws a unit view stat (Melee, Range, Armor, Resist) as a row of icons, per_row to a row and the rest in a second row just below and right: the bonus in gold icons, the penalty's lost points darkened.
- <a id="draw_hit_points_icons"></a>**`Draw_Hit_Points_Icons`**: Draws the unit view's Hits as icons, per_row to a row and the rest in a second row just below and right: the bonus in gold icons, the front figure's damage darkened from the end.
- <a id="get_movement_icon"></a>**`Get_Movement_Icon`**: Sets *icon to the stat_icon_pictures index of the Moves icon for a unit's movement_flags: 13 for sailing, else 12 for flying, else 13 for swimming, else 11 for walking.
- <a id="draw_unit_abilities"></a>**`Draw_Unit_Abilities`**: Draws the unit view's page of abilities from start, up to 8 in two columns of four (4 on a hero's first page): each one's frame, picture and name, a hero's item glowing, drawn in item_picture_buf.
- <a id="add_ability_controls"></a>**`Add_Ability_Controls`**: Adds the unit view's controls for the abilities page from start that Draw_Unit_Abilities draws, and its up and down arrows: an item's picture and name controls, or an ability's with its enchantment.
- <a id="set_ability_help"></a>**`Set_Ability_Help`**: Sets the help of the unit view's abilities page shown, in help_regions counted from first_region: its entries at +15 (+11 on a hero's first page), and none for the up/down arrows (+7, +8) unless it scrolls.
- <a id="add_ability_arrow_buttons"></a>**`Add_Ability_Arrow_Buttons`**: Adds the up and down arrow buttons of the unit view's abilities, when they scroll; else none (-1000).
- <a id="clear_ability_controls"></a>**`Clear_Ability_Controls`**: Clears the unit view's ability controls to -1000, none: each shown ability's picture and name controls and its enchantment, the up and down arrows, and the hero's item slots' controls.
- <a id="scroll_unit_abilities"></a>**`Scroll_Unit_Abilities`**: Pages the abilities of a unit view (Run_Unit_View's, the build screen's, the hero offer's) down or up, wrapping round, when input is its down or up arrow, and sets *num_shown to how many abilities the page shown holds (4 on a hero's first page).
- <a id="get_melee_icon"></a>**`Get_Melee_Icon`**: Sets *icon to the stat_icon_pictures index of the Melee icon for a unit's weapon_quality: 2 magic weapon 3, 3 mithril 2, 4 adamantium 4, else 0 (0 normal, 1 a hero's, fantastic or enchanted weapon).
- <a id="get_range_icon"></a>**`Get_Range_Icon`**: Sets *icon to the stat_icon_pictures index of the Range icon for a unit's ranged_attack_type: 1 a magical attack (30-38), 6 rocks (10, 11) or bullets (21, 22), else 5 (arrows, 20); also 8 Thrown (100) and 7 Fire Breath, Lightning Breath or Stoning Gaze (101-103), which no caller passes.
- <a id="init_hire_view_abilities"></a>**`Init_Hire_View_Abilities`**: Sets up the HIRE panel's unit view of a hero or mercenary on offer: ability_count abilities, scrolling if they need it; a hero's portrait is loaded and its list starts past the level and item slots.
- <a id="init_build_view_abilities"></a>**`Init_Build_View_Abilities`**: Sets up the build screen's unit view for the choice shown, no unit (so no hero): ability_count abilities (0 for a building), first page, no scrolling; Init_Hire_View_Abilities does it for a unit.

## S54860.C

The magic screen: the power distribution among mana, research and skill, the other wizards and their treaties, the active enchantments, and the alchemy panel that converts gold and mana.

- <a id="run_magic_screen"></a>**`Run_Magic_Screen`**: Runs the magic screen until OK or Escape (back to the main screen) or a click on a contacted wizard (on to diplomacy): the power locks, alchemy, cancelling an enchantment, the mirror, "More..." and the typed cheats RVL (Nature Awareness) and PWR.
- <a id="draw_magic_screen"></a>**`Draw_Magic_Screen`**: Draws the magic screen: first keeps the power distribution at 100% after a slider moved (a locked staff stays, the others make up the difference), then the staves, incomes, wizards and enchantments.
- <a id="add_magic_screen_controls"></a>**`Add_Magic_Screen_Controls`**: Adds the magic screen's controls: the mana, research and skill staff sliders and their lock areas, OK and Alchemy, each wizard's portrait, each enchantment listed (two columns of up to 18 from 10 on), "More...".
- <a id="list_active_enchantments"></a>**`List_Active_Enchantments`**: Lists every wizard's active global enchantments, wizard by wizard, for the magic screen and the Disjunction screen: each one's spell in active_enchantment_spells, its wizard in active_enchantment_owners, the count in num_active_enchantments.
- <a id="load_magic_screen"></a>**`Load_Magic_Screen`**: Sets up the magic screen: allocates its text, enchantment list and control buffers, and loads its MAGIC.LBX pictures (background, buttons, gems, staves, locks, treaties) and each known wizard's LILWIZ portrait.
- <a id="run_alchemy_panel"></a>**`Run_Alchemy_Panel`**: Runs the alchemy panel at (x, y) over the current screen: the player picks how much gold or mana to convert, and which way; OK converts it at 2 to 1, or 1 to 1 with the Alchemy retort.
- <a id="draw_alchemy_panel"></a>**`Draw_Alchemy_Panel`**: Draws the alchemy panel: the gold or mana the slider gives (its share of all the wizard has, at most 999), what it turns into, and the bar flowing the conversion's way, one frame further on each call.
- <a id="add_alchemy_panel_controls"></a>**`Add_Alchemy_Panel_Controls`**: Adds the alchemy panel's controls: its slider, Cancel, OK, the gold/mana direction button, the panel and the whole screen around it (a click there cancels).

## S56D20.C

- <a id="run_mirror_screen"></a>**`Run_Mirror_Screen`**: Shows wizard's Mirror page until the player clicks anywhere or presses Esc; another wizard's page zooms out of the screen box x1,y1-x2,y2 (their portrait on the calling screen).
- <a id="draw_mirror_page"></a>**`Draw_Mirror_Page`**: Draws mirror_wizard's Mirror page (name; for another wizard their relations, treaty, personality and objective; gold, mana, spell books, fame, retorts and heroes) and points the page's help areas at each line.
- <a id="load_mirror_pictures"></a>**`Load_Mirror_Pictures`**: Loads the Mirror page's pictures (mirror_wizard's small portrait in their banner, the spell books and treaty icons) and lines up one spell book picture per book the wizard has, realm by realm.

## S578B0.C

- <a id="run_hero_items_screen"></a>**`Run_Hero_Items_Screen`**: Runs the hero item screen: moving items among the heroes' slots and the vault (left-click), viewing items and heroes (right-click), destroying the held item, Alchemy, and placing any pending new items.
- <a id="hero_items_redraw"></a>**`Hero_Items_Redraw`**: The hero item screen's redraw routine (Set_Redraw_Routine): draws the screen by Hero_Items_Draw.
- <a id="hero_items_draw"></a>**`Hero_Items_Draw`**: Draws the hero item screen: each hero's portrait, name and item slots, with "Same Location" or "Item Teleport" while an item is held, the vault, gold and mana, the buttons and the held item.
- <a id="hero_items_allocate_and_load"></a>**`Hero_Items_Allocate_And_Load`**: Allocates the hero item screen's buffers and control tables anew and loads its pictures: the background, hero row, Alchemy and OK buttons (ARMYLIST 5-8) and the living heroes' portraits.
- <a id="same_location_as_item_source"></a>**`Same_Location_As_Item_Source`**: Returns 1 if moving the held item from source to destination (hero 0-5, 6 the vault, 7 the square it was found on) needs no Item Teleport: the vault, or a hero on the same square.
- <a id="hero_items_draw_held_item"></a>**`Hero_Items_Draw_Held_Item`**: Draws the held item (an item_list index) glowing at (x, y) with its name centred below, clipped to the screen, since at the mouse pointer it may run off its edge.
- <a id="hero_items_destroy_held_item"></a>**`Hero_Items_Destroy_Held_Item`**: Asks whether to destroy the held item, shown over the destroy-item area, for half its cost in mana crystals, and if so destroys it (frees its item_list record) and adds the mana.
- <a id="hero_items_click_item_slot"></a>**`Hero_Items_Click_Item_Slot`**: A left-click on a slot of hero (0-5; 6 the vault): picks up its item, or puts down or swaps the held one if the slot takes it; never so the hero drowns, and an Item Teleport costs 20 mana crystals.
- <a id="hero_items_add_controls"></a>**`Hero_Items_Add_Controls`**: Adds the hero item screen's controls: each hero's portrait and item slots, the vault, the Alchemy ("A") and OK ("O") buttons while no item is held, the destroy-item area, the window and the screen.
- <a id="hero_items_place_new_items"></a>**`Hero_Items_Place_New_Items`**: Runs the hero item screen with new items (item_list indexes, at most six: a lair's treasure, a Gift, a merchant's, a newly made item or slain heroes' items) queued to be placed one by one among the heroes and the vault.
- <a id="hero_items_hero_rect"></a>**`Hero_Items_Hero_Rect`**: Gives the 32 by 32 rectangle of one of the hero item screen's six hero portraits, two to a row.
- <a id="can_remove_item_without_drowning"></a>**`Can_Remove_Item_Without_Drowning`**: Returns 1 if the item (an item_list index) may be taken from the human player's hero (a hero slot); 0, after warning "This unit will drown...", if that would leave the hero on water with nothing to carry it.

## S59350.C

- <a id="run_advisor"></a>**`Run_Advisor`**: Opens advisor (0 Surveyor to 8 Mirror, as F1-F9 do), or for -1 first asks for one in the "Select An Advisor" list (Grand Vizier starred when on); then returns to the main screen.
- <a id="run_tax_collector"></a>**`Run_Tax_Collector`**: The Tax Collector: lists the seven tax rates (0 to 3 gold a townsfolk, 0% to 75% unrest) with the player's own starred, sets the one chosen unless cancelled, and updates every city's economy.
- <a id="run_historian_screen"></a>**`Run_Historian_Screen`**: The Historian's screen: loads its background (RELOAD 0) and shows the History Of Wizards Power graph until Esc or a click anywhere on the screen.
- <a id="draw_historian_screen"></a>**`Draw_Historian_Screen`**: The Historian's redraw: the "History Of Wizards Power" graph of the last 24 years, the current month and year, a line per met wizard whose fortress stands, and the names in banner colours.
- <a id="draw_historian_graph_line"></a>**`Draw_Historian_Graph_Line`**: Draws the wizard player's line on the Historian graph: one pixel to the right per turn, from the score at historian[first_turn] up to that at historian[num_turns - 1], in the wizard's banner colour.
- <a id="run_astrologer_screen"></a>**`Run_Astrologer_Screen`**: The Astrologer's screen: loads its window (RELOAD 1) over the shown screen and shows the Current Status Of Wizards until Esc or a click anywhere on the screen.
- <a id="draw_astrologer_screen"></a>**`Draw_Astrologer_Screen`**: The Astrologer's redraw: the "Current Status Of Wizards" window, with a bar in the wizard's banner colour for each met wizard's Army Strength, Magic Power and Spell Research (capped at 200).
- <a id="run_cartographer_screen"></a>**`Run_Cartographer_Screen`**: The Cartographer's screen: draws both planes' maps, then "N" flips the shown plane, "C" or Esc leaves, and a click on the map centres the main map's view on that square of that plane and leaves.
- <a id="draw_cartographer_screen"></a>**`Draw_Cartographer_Screen`**: The Cartographer's redraw: shows the saved map of plane cartographer_plane and, when the mouse is over an explored city's square, that city's name above it in its owner's banner colour.
- <a id="draw_cartographer_map"></a>**`Draw_Cartographer_Map`**: Draws the Cartographer's map screen of plane (0 Arcanus, 1 Myrror): the map, a legend of the met wizards' banners and Neutral, the plane's name, dots for its explored nodes, lairs and towers and its visible units, and squares for its explored cities; saves it to page 2 (Arcanus) or 3 (Myrror).
- <a id="toggle_grand_vizier"></a>**`Toggle_Grand_Vizier`**: The Grand Vizier: turns the computer's choice of the player's cities' buildings off, or on once the player confirms.

## S5B320.C

- <a id="found_outpost"></a>**`Found_Outpost`**: Create Outpost: founds an outpost of race for owner on square x, y of plane in place of the settlers unit, which is removed, showing the human player's new outpost and letting them name it; returns 1 if founded, 0 if the site or the city count forbids.
- <a id="run_outpost_screen"></a>**`Run_Outpost_Screen`**: Runs the outpost screen of cur_city: turning off the human player's city spells, and unless just_founded, clicking a unit to select the outpost's units on the map or right-clicking it to view it; the callers' zoom origin zoom_x, zoom_y goes unused.
- <a id="draw_outpost_screen"></a>**`Draw_Outpost_Screen`**: Draws the outpost screen of cur_city: its view, units, houses (full ones for its population), title ("New Outpost Founded" or "Outpost Of" its name), city spells and race.
- <a id="allocate_outpost_screen_buffers"></a>**`Allocate_Outpost_Screen_Buffers`**: Allocates the outpost screen's near buffers anew: its text buffers and the lists of city spells, their owners and controls; and empties screen_space.
- <a id="get_outpost_unit_box"></a>**`Get_Outpost_Unit_Box`**: Gives the box of the idx-th unit in the outpost screen's grid of units, five to a row; the screen's window is at 30, 50.
- <a id="name_new_outpost"></a>**`Name_New_Outpost`**: Lets the human player name a newly founded outpost, city, in the New Outpost dialog: offers a name picked for its race, kept if the player clears it.
- <a id="draw_new_outpost_dialog"></a>**`Draw_New_Outpost_Dialog`**: Redraws the New Outpost dialog, in which the player names a newly founded outpost: the dialog's picture and its title.
- <a id="city_site_problem"></a>**`City_Site_Problem`**: Whether a city may be built on square x, y of a plane: 0 if so, else why not, as the Surveyor says it: 1 water, 2 a lair, 3 a tower (on either plane), 4 a node, 5 within 3 squares of another city.
- <a id="awareness_reveal_cities"></a>**`Awareness_Reveal_Cities`**: Casting Awareness: reveals every city to the wizard, exploring each city's square for the human player and marking each city known to a computer wizard.

## S5C1E0.C

- <a id="list_unit_abilities"></a>**`List_Unit_Abilities`**: Fills list with unit unit's experience level, a hero's items, abilities and enchantments for the unit view and the offers to hire a hero or mercenaries, and stores how many in *count.
- <a id="list_unit_type_abilities"></a>**`List_Unit_Type_Abilities`**: Fills list with unit type type's abilities for the build screen, and stores how many in *count.
- <a id="list_item_popup_powers"></a>**`List_Item_Popup_Powers`**: Fills names with item item's bonuses, spell charges and item powers for its popup, at most five, each power's description (", life draining") in descriptions, and stores how many in *count.

## S5EC80.C

- <a id="show_group_list"></a>**`Show_Group_List`**: Shows the units of unit's owner on its square (at most 9, another player's invisible ones left out) in a window zoomed out of that square, which is at screen (square_x, square_y); when pick_unit is 1 returns the unit clicked as a spell's target, else, or when Esc or a click outside closes it, -1.
- <a id="draw_group_list"></a>**`Draw_Group_List`**: Draws the group list window: the owner's title in its banner colour, then per unit its picture, name and statistics with their icons, filling help_regions for each statistic and the window.
- <a id="add_group_list_controls"></a>**`Add_Group_List_Controls`**: Adds the group list's controls: when pick_unit is 1 (a spell's target), a click area per unit row and one over the whole window; always a full-screen Esc area that closes the list.

## S5F7A0.C

Random events: rolling for a new one at the end of a turn, carrying out the new and lasting ones with their messages, and the tests that decide whether an event can strike.

- <a id="roll_random_event"></a>**`Roll_Random_Event`**: Rolls for a new random event at the end of a turn: a chance of the turns since the last one in 512, cut by difficulty, then up to 5 tries for an event that can strike the picked wizard, marked new (1).
- <a id="apply_random_events"></a>**`Apply_Random_Events`**: Carries out the random events at the end of a turn and shows them: a new one (status 1) strikes; Plague, Population Boom, the moons, conjunctions and Mana Short last, ending by chance.
- <a id="any_enchantment_active"></a>**`Any_Enchantment_Active`**: Returns 1 if any wizard has an Enchantment in play, else 0: a Disjunction event needs one.

## S61010.C

- <a id="show_random_event"></a>**`Show_Random_Event`**: Shows the random event event_type to the human player, with its EVENTS picture, message and Event Music, unless it strikes a wizard they have not met; returns 0 then, else nothing.
- <a id="build_event_message"></a>**`Build_Event_Message`**: Builds the random event's message in event_message_text from its EVENTMSG text, filling in the codes 0x80-0x94 with city names and sizes, the wizard, item or mineral name, and numbers.
- <a id="pick_event_wizard"></a>**`Pick_Event_Wizard`**: Picks the wizard a random event strikes, weighted by Astrologer power (magic power, spell research, army strength); a good event favours the weaker.
- <a id="pick_event_city"></a>**`Pick_Event_City`**: Picks a city of player for a random event to strike, searching from a random one and skipping cities whose race has more than 10% unrest under the capital's race.

## S616D0.C

The item popup: an item's picture glowing in its realm's colours, its name and its powers.

- <a id="show_item_popup"></a>**`Show_Item_Popup`**: Shows the popup of item (an item_list index), growing out of the clicked item at (x, y), until a click anywhere or Esc closes it; from the hero items screen and the unit view.
- <a id="draw_growing_item_popup"></a>**`Draw_Growing_Item_Popup`**: Redraw routine of Show_Item_Popup: draws item_popup_item's popup, advances its glow and draws it at the next step of its growth out of (item_popup_x, item_popup_y).
- <a id="draw_item_popup"></a>**`Draw_Item_Popup`**: Draws item_list item item's popup into popup_bitmap: its glowing picture (Draw_Glowing_Item, drawn in icon_bitmap), its name and up to five powers from List_Item_Popup_Powers, set closer when five.
- <a id="show_pending_item_popup"></a>**`Show_Pending_Item_Popup`**: Shows the popup of pending_item, the new item (treasure, gift, purchase or newly made) about to be placed on the hero items screen, at (50, 50) until a click anywhere or Esc closes it; then hides the mouse pointer (standard_mouse_regions[1]), as while an item is held.
- <a id="draw_pending_item_popup"></a>**`Draw_Pending_Item_Popup`**: Redraw routine of Show_Pending_Item_Popup: draws the popup of pending_item, the found item waiting to be placed, at (50, 50) and advances its glow.
- <a id="draw_glowing_item"></a>**`Draw_Glowing_Item`**: Draws item_list item item's picture into the 19x19 bitmap and, if it has an item power, outlines it in the glow of the realm of the first power found (realm_glow_colors, frame item_glow_step).
- <a id="advance_item_glow"></a>**`Advance_Item_Glow`**: Advances the item picture's glow, item_glow_step, one frame every second call.

## S61F20.C

Lairs: finding and clearing them, entering one, asking the human player first, and rolling, showing and giving its treasure: gold, mana, a prisoner, a spell, spell books, retorts and items.

- <a id="find_lair_at"></a>**`Find_Lair_At`**: Returns the index of the standing lair on map square x, y of plane, or -1 if there is none.
- <a id="clear_lair"></a>**`Clear_Lair`**: Marks lair_sites[lair] cleared; a tower also clears its twin, the standing lair on the same square of the other plane.
- <a id="unused_enter_lair_at"></a>**`Unused_Enter_Lair_At`**: Has player enter the standing lair on map square x, y of plane, as Enter_Lair does; returns 1 when there is none there.
- <a id="enter_lair"></a>**`Enter_Lair`**: Has player enter lair_sites[lair]: the human player is asked first, the guardians are fought, and a win gives the treasure and clears the lair.
- <a id="ask_enter_lair"></a>**`Ask_Enter_Lair`**: Asks the human player whether to enter lair_sites[lair]: "You have found ..." beside the lair's picture and, when it is guarded, the guardians scouts have spotted, with Yes/No buttons.
- <a id="show_lair_treasure"></a>**`Show_Lair_Treasure`**: Shows the human player the treasure of lair_sites[lair], "Inside you find ...", in a notice at top: its gold, mana, prisoner, spell, spell books and retorts and items, alike ones counted together. prisoner_slot (the prisoner's hero slot) and spell are -1 for none; books_and_retorts holds realms, or 100 + a retort; total_entries is the count of entries Roll_Lair_Treasure gives.
- <a id="award_lair_gold_and_mana"></a>**`Award_Lair_Gold_And_Mana`**: Gives player the gold and mana of the treasure of lair_sites[lair].
- [`Add_List_Separator`](#add_list_separator): the same code as in `M303A0.C`.
- <a id="indefinite_article"></a>**`Indefinite_Article`**: Returns the article for the name at name_address (a string's address, as the callers pass it), "an" before a vowel, else "a".
- <a id="roll_lair_treasure"></a>**`Roll_Lair_Treasure`**: Rolls the treasure of lair_sites[lair] for player, for Show_Lair_Treasure: its items, its spell (-1 none), its spell books and retorts, given at once (realms, or 100 + a retort, and their number), a prisoner hero (-1 none) and the hero slot it takes (-1 none), and the treasure's number of entries.
- <a id="show_treasure_box"></a>**`Show_Treasure_Box`**: Shows text in the treasure box beside picture (with its colors cycling when color_cycle is 1), with Yes/No buttons when has_buttons is 1, until a pick.
- <a id="draw_treasure_box"></a>**`Draw_Treasure_Box`**: Draws the treasure box of Show_Treasure_Box: its frame cut to the text's height, the picture, the bottom with or without Yes/No buttons, the shadowed text, and a step of its color cycling.
- <a id="award_lair_books_and_retorts"></a>**`Award_Lair_Books_And_Retorts`**: Gives player num_picks (1 or 2) picks of lair_sites[lair]'s treasure, listing them in books_and_retorts (realms, or 100 + a retort) and their number in *num_given: a book of the lair's realm three times in four, else a retort (a two-pick one only as both picks of two, never Myrran).
- <a id="lair_spell_book_realm"></a>**`Lair_Spell_Book_Realm`**: Returns the realm of the spell book that lair_sites[lair] yields (0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death): a node's own, Life from temples, Death from dungeons, keeps and ancient ruins, else random.

## S63790.C

- <a id="run_diplomacy_screen"></a>**`Run_Diplomacy_Screen`**: Runs the diplomacy screen the player opens with diplomacy_wizard: shows the wizard's pending message, or its greeting and then the diplomacy menu, then returns to the Magic screen.
- <a id="draw_diplomacy_screen"></a>**`Draw_Diplomacy_Screen`**: Redraws the diplomacy screen: the portrait (none in diplomacy_mode 1), its frame, the Relations images and, in modes 0 to 2, the wizard's current message cur_message at (38, 140).
- <a id="append_incentive_text"></a>**`Append_Incentive_Text`**: Appends a diplomacy incentive to message_text: "<spell name> spell" if spell (a spell_data index) is not 0, else "<gold> gold"; appends nothing when gold is 0, even for a spell.
- <a id="draw_diplomacy_menu_screen"></a>**`Draw_Diplomacy_Menu_Screen`**: Redraws the diplomacy screen under a menu: the portrait, its frame, the Relations images and the prompt in message_text at (38, 138), closer spaced if it is over 39 pixels tall.
- <a id="run_diplomacy_menu"></a>**`Run_Diplomacy_Menu`**: Runs the diplomacy menu (Propose Treaty, Threaten/Break Treaty, Offer Tribute, Exchange Spells, Good Bye) until the player says Good Bye or diplomacy_wizard, too annoyed, ends the talk (reply 71).
- <a id="propose_treaty"></a>**`Propose_Treaty`**: The player proposes a treaty to diplomacy_wizard: a Wizard Pact, an Alliance, a Peace Treaty, a declaration of war on another wizard or the breaking of an alliance with one.
- <a id="choose_diplomacy_target_wizard"></a>**`Choose_Diplomacy_Target_Wizard`**: Asks the player which wizard diplomacy_wizard should declare war on (break_alliance 0, from war_target_list) or break its alliance with (1, from ally_list); returns that wizard, 0 for Forget It.
- <a id="show_diplomacy_reply"></a>**`Show_Diplomacy_Reply`**: Shows diplomacy_wizard's reply message (DIPLOMSG) until the player clicks.
- <a id="ask_for_incentive"></a>**`Ask_For_Incentive`**: diplomacy_wizard, not quite won over by the player's proposal (acceptance 1 or 2, from Roll_Proposal_Acceptance), asks for a spell or gold as an incentive and takes it if the player agrees.
- <a id="draw_diplomacy_reply_screen"></a>**`Draw_Diplomacy_Reply_Screen`**: Redraws the diplomacy screen under a reply or counter-offer: the portrait, the Relations images, the portrait's frame and the message in message_text at (38, 140).
- <a id="threaten_or_break_treaty"></a>**`Threaten_Or_Break_Treaty`**: The player's Threaten/Break Treaty menu with diplomacy_wizard: breaks the Wizard Pact or Alliance, or threatens to attack, which by the armies' strength and the wizard's mood may bring war or buy some turns of peace with a spell or gold from the wizard; then shows its reply.
- <a id="play_diplomacy_music"></a>**`Play_Diplomacy_Music`**: Plays the diplomacy wizard's Music for a diplomacy message's music_mode (DIPLOMSG): 0 or 1 its first MUSIC piece, 2 its second, if Background Music is on; does nothing if that mode already plays.
- <a id="draw_diplomacy_portrait"></a>**`Draw_Diplomacy_Portrait`**: Draws the diplomacy wizard's portrait at (107, 13) by portrait_mood: 0-2 play the DIPLOMAC appearing animation one frame further each redraw, then become 3 or 4, MOODWIZ frame 0 or 1; 7 shows MOODWIZ frame 2, 5 and 6 draw nothing.
- <a id="load_diplomacy_screen"></a>**`Load_Diplomacy_Screen`**: Opens the diplomacy screen: loads the diplomacy wizard's two MUSIC pieces, the DIPLOMAC background and Relations images, draws them on both pages, plays the wizard's opening animation unless diplomacy_mode is 1 (no portrait), then loads the portrait pictures and message buffers.
- <a id="load_diplomacy_pictures"></a>**`Load_Diplomacy_Pictures`**: Allocates the diplomacy screen's text buffers and loads the diplomacy wizard's MOODWIZ portrait, its frame, its DIPLOMAC appearing animation and the Relations images; again after a spell is learned.
- <a id="draw_relations_images"></a>**`Draw_Relations_Images`**: Draws the two images beside the portrait that show the diplomacy wizard's Relations toward the human player, -100 to 100 in eleven steps.
- <a id="play_diplomacy_opening_animation"></a>**`Play_Diplomacy_Opening_Animation`**: Plays the diplomacy wizard's five-frame DIPLOMAC opening animation in the portrait frame, three ticks a frame, after a six-tick pause; it replaces what screen_space held.
- <a id="unused_diplomacy_stub"></a>**`Unused_Diplomacy_Stub`**: An empty routine: does nothing, and nothing calls it.
- <a id="fortress_landmass_unit_costs"></a>**`Fortress_Landmass_Unit_Costs`**: Sums the production cost of wizard's and fortress_wizard's units on the landmass of fortress_wizard's fortress into *wizard_cost and *fortress_wizard_cost; returns 0 if either is the neutral player (5).

## S65490.C

- <a id="choose_diplomacy_opening"></a>**`Choose_Diplomacy_Opening`**: With no message pending, picks what diplomacy_wizard opens a talk with: by its mood with the player, a warm (42) or cool (43) welcome, or, when its hidden relations, interest and personality alone come to -100 or less, a refusal to talk (44, diplomacy_mode 1).
- <a id="update_relations"></a>**`Update_Relations`**: Each turn's change of relations: wizard pacts and alliances warm them, the human player's army outstripping a wizard's and (every other turn) too many cities for the land size sour them, and each computer wizard's mood with no message pending rises toward its base relations, falling toward them only every tenth turn; then both sides of each pair are made equal.
- <a id="ask_break_alliance_with_enemy"></a>**`Ask_Break_Alliance_With_Enemy`**: Before diplomacy_wizard's proposal: if the player has an Alliance with a wizard it is at war with (the last such, if several), it asks (message 47, Agree or Forget It) that the player break it.
- <a id="roll_proposal_acceptance"></a>**`Roll_Proposal_Acceptance`**: Rolls diplomacy_wizard's answer to the player's proposal, by its mood, the two armies on its fortress's landmass and an Alliance: difficulty is how much the proposal asks, interest_kind the interest it weighs and uses up (0 treaty, 2 peace, 3 exchange; Propose_Treaty passes only 0).
- <a id="lowest_diplomacy_interest"></a>**`Lowest_Diplomacy_Interest`**: Returns the lowest of the player's treaty, exchange and peace interest with diplomacy_wizard (0 when debug_diplomacy is 3); below -100 the wizard will not talk with the player.
- <a id="clamp_treaty_interest"></a>**`Clamp_Treaty_Interest`**: Keeps every wizard's treaty interest in every other within -200..120.
- <a id="learn_diplomacy_spell"></a>**`Learn_Diplomacy_Spell`**: wizard learns a spell given in diplomacy (traded, paid as tribute or incentive, or ceded to a threat); for the human player the diplomacy screen's buffers and pictures are then loaded again.
- <a id="break_conflicting_alliances"></a>**`Break_Conflicting_Alliances`**: A computer wizard allied with two computer wizards at war with each other breaks both alliances (only for allies numbered above it).
- <a id="set_treaty"></a>**`Set_Treaty`**: Sets the treaty between two wizards both ways (0 none, 1 wizard pact, 2 alliance), ends their hostility, and clears both wizards' unit orders when the player is one of them.
- <a id="make_peace_treaty"></a>**`Make_Peace_Treaty`**: Makes a peace treaty between two wizards: ends the war, improves their relations by 40, gives the player 8..13 turns of peace and ends their city spells on each other's cities.
- <a id="lower_diplomacy_interest"></a>**`Lower_Diplomacy_Interest`**: Lowers wizard's treaty, exchange and peace interest with other_wizard by 10 each, after a proposal, tribute or exchange.
- <a id="change_relations"></a>**`Change_Relations`**: Changes other_wizard's relations with wizard by change, for something wizard did, scaled by the mood, personalities and treaty; for the player, the largest change queues the DIPLOMSG message (naming city and subject) the wizard opens with next. -10000 only queues it; early exits return 0.
- <a id="declare_war"></a>**`Declare_War`**: wizard declares war on enemy, breaking any treaty first: relations fall to -76..-100 and all interest in talks ends; a human player who had not met the other is due its greeting.
- <a id="break_treaty"></a>**`Break_Treaty`**: wizard breaks its wizard pact or alliance with other_wizard: the treaty ends both ways, is remembered as broken, relations sour and all interest in talks ends; returns 0 when the two are already at war.
- <a id="list_exchange_spells_and_costs"></a>**`List_Exchange_Spells_And_Costs`**: Lists in tradable_spells up to ten spells giver knows and receiver lacks, costing receiver at least min_cost to research, with each one's cost to receiver; returns 0 if none, else nothing.
- <a id="offer_tribute"></a>**`Offer_Tribute`**: The player offers diplomacy_wizard tribute: up to four gold amounts scaled to the wizard's own gold (those the player cannot pay greyed out), or one of up to four spells; either raises its Relations, a spell also its interest in peace and hidden relations, and is kept as the tribute spell.
- <a id="exchange_spells"></a>**`Exchange_Spells`**: The player's Exchange Spells: picks one of up to five spells diplomacy_wizard knows, then one of theirs (up to four, worth at least as much to the wizard) to give; both learn.
- <a id="remove_city_spells_between"></a>**`Remove_City_Spells_Between`**: On making peace: ends every city spell either wizard has on the other's cities.

## S67690.C

- <a id="run_wizard_initiated_diplomacy"></a>**`Run_Wizard_Initiated_Diplomacy`**: At a turn's end, runs the diplomacy screen that computer wizard diplomacy_wizard opens to give the human its pending message: for a proposal, asks the reply and carries it out (the treaty, peace, the war, the spells and the incentive), then lowers the wizard's interest in proposing it again.
- <a id="computer_wizard_diplomacy"></a>**`Computer_Wizard_Diplomacy`**: At each turn's end, the computer wizards' diplomacy among themselves: each pair that has met may, by chance and mood, make a wizard pact or alliance, exchange spells, warm relations, make peace or turn on each other; then each wizard joins its allies' wars.
- <a id="get_proposal_reply"></a>**`Get_Proposal_Reply`**: Shows diplomacy_wizard's proposal cur_message to the human player (a treaty, peace, a war on another wizard or a spell exchange) and asks for the reply, offering the wizard's incentive once if the player refuses.
- <a id="draw_diplomacy_proposal_screen"></a>**`Draw_Diplomacy_Proposal_Screen`**: Redraws the diplomacy screen under a wizard's proposal: the portrait, its frame, the Relations images and the proposal in message_text at (38, 140), closer spaced if over 39 pixels tall.
- <a id="build_diplomacy_message"></a>**`Build_Diplomacy_Message`**: Puts diplomacy message `message` from wizard `wizard` into message_text.

## S687F0.C

- <a id="queue_new_contact_greetings"></a>**`Queue_New_Contact_Greetings`**: Marks each wizard the human player has newly contacted as due a greeting, with no treaty either way.
- <a id="choose_diplomacy_messages"></a>**`Choose_Diplomacy_Messages`**: At each turn's end, picks the DIPLOMSG message each computer wizard whose fortress stands opens its next talk with the human by: none at final war, its greeting once met, proposal 2 while f_248 is set, a pending declaration of war or broken treaty kept; else, angered, a threat, broken treaty or declaration of war, at war a peace proposal, and pleased a treaty or spell exchange proposal, or it pick
- <a id="consider_treaty_break_or_war"></a>**`Consider_Treaty_Break_Or_War`**: wizard weighs turning on target (met, not at war, target's fortress standing, the human not before turn 100): a Chaotic wizard may declare war outright, else, 1 in 20 each, for a Militarist or Expansionist that is not Lawful and then for any, its army against target's on its fortress's landmass may decide; then an ally of wizard's at war with the human or, from Normal difficulty up and while the h
- <a id="break_treaty_or_declare_war"></a>**`Break_Treaty_Or_Declare_War`**: wizard turns on target: from Normal difficulty up it may break a wizard pact (1 in 2) or alliance (1 in 4), surely or more often if an Expansionist; with no treaty it declares war unless in peace treaty turns.
- <a id="choose_war_request_target"></a>**`Choose_War_Request_Target`**: If allied with the human, on a 1 in 10 roll the wizard picks the last wizard at war with it that the human has met and is not at war with (-1 none) as the wizard it asks the human to war on (message code 133); then clears its diplomacy message.
- <a id="deliver_diplomacy_messages"></a>**`Deliver_Diplomacy_Messages`**: At each turn's end, each computer wizard with a pending diplomacy message opens the diplomacy screen to give it to the human (Run_Wizard_Initiated_Diplomacy opens none for messages 1 and 54), and the message is cleared.
- <a id="react_to_units_near_cities"></a>**`React_To_Units_Near_Cities`**: wizard reacts to intruder's units, other than Settlers and Engineers, within 2 squares of one of its cities on their plane (or in a tower), unless at war: under a treaty it warns (DIPLOMSG 73), and the third turn running breaks the treaty (message 5); with none its mood falls a little 1 time in 20.
- <a id="count_down_peace_turns"></a>**`Count_Down_Peace_Turns`**: Each turn, counts down every wizard's peace treaty turns toward each other wizard, to no less than 0.
- <a id="raise_diplomacy_interests"></a>**`Raise_Diplomacy_Interests`**: Each turn, raises every wizard's treaty, spell exchange and peace interest toward each other wizard by 10 while below 100.

## S695A0.C

The computer wizards' side of diplomacy with the human: the proposals, threats and declarations of war they open a talk with, the turn's end recovery of their interest in talks, and the rolls that weigh one wizard's army or population against another's.

- <a id="propose_treaty_or_exchange"></a>**`Propose_Treaty_Or_Exchange`**: wizard picks a proposal to make target (the human; its one caller passes 0): a wizard pact (DIPLOMSG 45), an alliance (46) or a spell exchange (48), sweetening a pact or alliance now and then with gold or a spell as an incentive.
- <a id="consider_war_or_propose_peace"></a>**`Consider_War_Or_Propose_Peace`**: wizard, angered by the human, may declare war (DIPLOMSG 39) or, after a threat, break its treaty; at war, it may propose a peace treaty (49) with gold or a spell as an incentive.
- <a id="recover_interests_clear_messages"></a>**`Recover_Interests_Clear_Messages`**: At each turn's end, raises every wizard's treaty, spell exchange and peace interest toward each computer wizard, short of final war, by 1-5 below 50 (twice below 0), holding peace interest to -200..200, then clears every wizard's pending reactions, messages and offers.
- <a id="empty_wizard_refuses_offers"></a>**`Empty_Wizard_Refuses_Offers`**: A stub that always returns 0: Propose_Treaty_Or_Exchange would drop its offer to a wizard for whom it returned 1.
- <a id="unused_roll_army_advantage"></a>**`Unused_Roll_Army_Advantage`**: Rolls how far player's army strength (the Astrologer's) is above other's: a random 1..percent by which it exceeds it, capped at 300, negative where it falls short, 0 within 1 percent.
- <a id="unused_roll_population_advantage"></a>**`Unused_Roll_Population_Advantage`**: Rolls how far player's population rating is above other's: a random 1..percent by which it exceeds it, capped at 300, negative where it falls short, 0 within 1 percent.

## S6A210.C

- <a id="load_battle_unit_from_unit_type"></a>**`Load_Battle_Unit_From_Unit_Type`**: Fills a battle unit record with a unit type's own stats, without bonuses or penalties, for the city's build screen to show a unit it can build.
- <a id="allocate_unit_view_buffers"></a>**`Allocate_Unit_View_Buffers`**: Allocates the unit view's buffers: its text, its list of abilities and, from screen_space, the bitmap a hero's items are drawn in.
- <a id="load_unit_figure_picture"></a>**`Load_Unit_Figure_Picture`**: Loads a unit's figure picture (direction 2) into unit_figure_picture, for the unit view, the city and build screens and the hire screen to draw; with is_unit_type 1, unit_or_type is a unit type, else a unit.
- <a id="get_unit_enchantment_names"></a>**`Get_Unit_Enchantment_Names`**: Copies into names the names of a unit's enchantments, then of its Chaos Channels abilities, and stores how many in count, for the Army List to show under the unit's name.
- <a id="draw_unit_figures"></a>**`Draw_Unit_Figures`**: Draws a unit's figures in their formation at x, y, in its owner's banner colors, shown invisible and glowing with its enchantments, as the unit view shows it; with is_unit 0 (the unit view's mode for a build choice), unit_or_type is a unit type, drawn in the human player's banner, as the city and build screens show what is built.
- <a id="get_figure_position"></a>**`Get_Figure_Position`**: Gets where one figure (0 first) of a unit of 1-8 figures is drawn, as an x/y offset from the unit's picture position, into x_out and y_out.
- <a id="ask_turn_off_unit_enchantment"></a>**`Ask_Turn_Off_Unit_Enchantment`**: Asks, from the unit view, whether to turn off one of a unit's enchantments, warning when losing Flight, Water Walking or Wind Walking at sea would kill it or its group, and on Yes turns it off and disbands those units; returns 1 if the unit is gone.
- <a id="toggle_unit_enchantment"></a>**`Toggle_Unit_Enchantment`**: Turns a unit's enchantment (its bit in unit_list enchantments) on if off, off if on.
- <a id="unused_disband_stranded_unit"></a>**`Unused_Disband_Stranded_Unit`**: Disbands a unit left at sea with nothing to carry it: no ship and no Wind Walking unit in its group, and it can neither cross water nor fly.
- <a id="list_wind_walking_passengers"></a>**`List_Wind_Walking_Passengers`**: Lists in passengers the units that drown with a Wind Walking unit at sea when upkeep disbands it: its group's units that can neither fly nor cross water, when no other unit of the group has Wind Walking.

## S6B110.C

- <a id="run_combat"></a>**`Run_Combat`**: Fights a combat the human player is in on the combat map at x, y, plane: attacker's num_attackers units (unit_list indices) against defender's, the human giving orders until a side wins, flees or the turns run out, then settles it with Settle_Combat_Results, which fills num_items and items (an int * each, passed as int) with slain heroes' items.

## S6C580.C

- <a id="unused_load_battle_unit_figures"></a>**`Unused_Load_Battle_Unit_Figures`**: Loads the battle unit's unit type figure pictures into the figure picture set numbered by the battle unit's own index, and records that set in it.
- <a id="start_combat_turn"></a>**`Start_Combat_Turn`**: Starts a combat turn: Mana Leak, Call Lightning, Wrack and the Magic Vortexes act, the combat's bonuses are set again and attacking units within the city walls add to the collateral damage; then each battle unit in play gets its stats and moves back and meets Terror, Entangle, Web, Black Sleep, Confusion and Regeneration.
- <a id="load_combat_move_costs"></a>**`Load_Combat_Move_Costs`**: Fills combat_move_costs with the combat map's costs for how the battle unit moves: walking, flying (also Teleporting and Merging), sailing, or for swimming the cheaper of walking and sailing.
- <a id="move_battle_unit"></a>**`Move_Battle_Unit`**: Moves the battle unit to combat square (x, y) along the cheapest path, square by square with its sound and animation (by Teleporting or Merging in one go), and spends its moves; it then faces on along its last step.
- <a id="set_active_battle_unit"></a>**`Set_Active_Battle_Unit`**: Makes battle unit `unit` the active battle unit; the old one stops moving.
- <a id="battle_unit_move_or_attack"></a>**`Battle_Unit_Move_Or_Attack`**: Carries out the battle unit's order for the combat square (x, y) the player clicked, by combat_grid: it attacks the enemy unit or city wall there, in melee if next to it and no City Walls stand between them, else with a ranged attack; or it moves to the square if it can reach it.
- <a id="fill_combat_grid"></a>**`Fill_Combat_Grid`**: Fills combat_grid for the active battle unit: the live battle units not hidden by Invisibility, -1 the squares it can move to, 99 the standing city walls a Wall Crusher attacker can attack, -2 the rest.
- <a id="battle_unit_is_visible"></a>**`Battle_Unit_Is_Visible`**: Returns 1 if the other side sees the battle unit: it is not invisible (Invisibility), or a unit of the other side has Illusions Immunity, or a live enemy unit stands next to it; else 0.
- <a id="add_collateral_damage"></a>**`Add_Collateral_Damage`**: In a city combat, adds to collateral_damage one for each live attacking unit within the city walls' block.
- <a id="get_teleporting_or_merging"></a>**`Get_Teleporting_Or_Merging`**: Returns the battle unit's move kind (as Load_Combat_Move_Costs uses it) when it moves by Teleporting (6) or Merging (7), which skip pathing; else 0.

## S6D960.C

The human player's sight on the overland map: which squares of each plane its units and cities see, and the wizards it meets by seeing their cities and units.

- <a id="clear_visible_squares"></a>**`Clear_Visible_Squares`**: Clears a plane's square_visible bits: no square of it is in the human player's sight.
- <a id="square_is_visible"></a>**`Square_Is_Visible`**: Returns 1 if square (x, y) of a plane is in the human player's sight and explored, else 0.
- <a id="set_square_visible"></a>**`Set_Square_Visible`**: Puts square (x, y) of a plane in the human player's sight.
- <a id="unused_clear_square_visible"></a>**`Unused_Clear_Square_Visible`**: Takes square (x, y) of a plane out of the human player's sight.
- <a id="update_visible_squares"></a>**`Update_Visible_Squares`**: Works out anew which squares of both planes are in the human player's sight, from Nature Awareness or its units' and cities' scouting ranges, and marks the wizards it sees (under Nature Awareness, all of them) as met.
- <a id="set_squares_visible_in_range"></a>**`Set_Squares_Visible_In_Range`**: Puts in the human player's sight the explored squares of a plane within range squares of (x, y), wrapping east-west; the map's edges cut it north and south.
- <a id="contact_visible_unit_owner"></a>**`Contact_Visible_Unit_Owner`**: Marks the human player and another wizard as having met if that wizard's unit is on plane (or in a tower), in the human player's sight there, and not under Invisibility.
- <a id="square_is_explored"></a>**`Square_Is_Explored`**: Returns 1 if square (x, y) of a plane is explored, at least partly, else 0.

## S6E000.C

- <a id="defeat_wizard"></a>**`Defeat_Wizard`**: defeated has lost their fortress or their last city (city, -1 none) to conqueror (5: raiders).
- <a id="show_conquest_scene"></a>**`Show_Conquest_Scene`**: Shows the conquest scene of conqueror (5: raiders) taking defeated's fortress: "X banishes Y" if defeated holds more than one city, else "X defeats Y"; a click, Esc or 31 frames end it.
- <a id="draw_conquest_scene_frame"></a>**`Draw_Conquest_Scene_Frame`**: Draws the conquest scene's frame scene_frame over the saved background: the conqueror sliding in, then their effect and the conquest animation (raiders: just arrived), under text_buf; advances scene_frame.
- <a id="draw_conqueror_approaching"></a>**`Draw_Conqueror_Approaching`**: Conquest scene frames 1 to 6: draws the defeated wizard's lab, then the conqueror (none for raiders) and the pictures behind and in front of them, all sliding in toward where they stop.
- <a id="start_conquest_effect"></a>**`Start_Conquest_Effect`**: Conquest scene frame 7 (nothing for raiders): draws the conqueror where they stop into the saved background, then loads the pictures, animations and sound of the effect stage over the slide-in pictures.
- <a id="draw_conquest_effect"></a>**`Draw_Conquest_Effect`**: Conquest scene: draws the conqueror's effect animation (nothing for raiders). forward 1 (frames 7 to 10) plays it forward over the lab; 0 (frames 19 to 22) plays it backward while the defeated wizard's animation plays, each of its frames drawn over those before it.
- <a id="draw_conquest_animation"></a>**`Draw_Conquest_Animation`**: Conquest scene frames 11 to 18: draws the next frame of the conquest animation (CONQUEST 0x11) over the defeated wizard's lab, with the conqueror and the picture in front of them (nothing for raiders).
- <a id="draw_conqueror_arrived"></a>**`Draw_Conqueror_Arrived`**: Conquest scene: draws the conqueror (none for raiders) with the pictures behind and in front of them where they stop after sliding in; for raiders from frame 7 on.
- <a id="all_opponents_defeated"></a>**`All_Opponents_Defeated`**: Returns 1 if every opponent of the human player (players 1 to num_players - 1) is defeated: none still has an active fortress or holds a city; otherwise 0.
- <a id="show_victory_scene"></a>**`Show_Victory_Scene`**: Shows the victory scene of player, who has won the game: their portrait over the WIN background with the victory speech; a click, Esc or 91 frames end it.
- <a id="draw_victory_scene_frame"></a>**`Draw_Victory_Scene_Frame`**: Draws one frame of the victory scene over the saved background: the winning wizard's animated portrait, the WIN overlay and animation, and the line of the victory speech for scene_frame; advances it.
- <a id="show_defeat_scene"></a>**`Show_Defeat_Scene`**: Shows the defeat scene of player, who has lost the game: their portrait spinning away over the LOSE animation; a click or 46 frames end it.
- <a id="draw_defeat_scene_frame"></a>**`Draw_Defeat_Scene_Frame`**: Draws one frame of the defeat scene: the next frame of the LOSE animation and, for its first 27 frames, the losing wizard's portrait spinning and shrinking away by defeat_frames; advances scene_frame.
- <a id="banish_wizard"></a>**`Banish_Wizard`**: Banishes defeated, whose fortress conqueror took: they start casting the Spell of Return and lose half their mana to conqueror.
- <a id="show_spell_of_return_scene"></a>**`Show_Spell_Of_Return_Scene`**: Shows player, a banished computer wizard, beginning to cast the Spell of Return in a box over the saved screen; a click, Esc or 41 frames end it.
- <a id="draw_spell_of_return_frame"></a>**`Draw_Spell_Of_Return_Frame`**: Draws one frame of the Spell of Return scene over the saved screen: the CMBTFX box with the VORTEX animation in it and the "begins casting" text in text_buf below; advances scene_frame.

## S6FA80.C

The Surveyor advisor's screen: the map with a panel describing the square under the mouse (its terrain, special, site or city, and whether and how well a city could be built there).

- <a id="run_surveyor_screen"></a>**`Run_Surveyor_Screen`**: Runs the Surveyor advisor's screen: the map, scrolled by right-click or the minimap, with a panel on the square under the mouse, until Cancel or Esc; the plane switch lasts only while it is open.
- <a id="add_surveyor_controls"></a>**`Add_Surveyor_Controls`**: Adds the surveyor screen's controls: the menu bar buttons, the map and minimap click grids while the view is not scrolling, and the Cancel (C) button.
- <a id="draw_surveyor_screen"></a>**`Draw_Surveyor_Screen`**: Draws the surveyor screen to the back page: the map view scrolled toward its target, the main screen's frame, minimap, menu bar buttons, gold and mana, and the surveyor panel with Cancel.
- <a id="draw_surveyor_panel"></a>**`Draw_Surveyor_Panel`**: Draws the Surveyor panel for the map square under the mouse: the city resources a city there would have, or why a city cannot be built there, then the square's terrain and its special, site or city. special codes the latter for Draw_Surveyor_Square: SQUARE_CORRUPTION (32) for corruption, the terrain special's mineral or its SPECIAL_WILD_GAME or SPECIAL_NIGHTSHADE bit, a lair's type + 100, a node's
- <a id="draw_surveyor_square"></a>**`Draw_Surveyor_Square`**: Draws the surveyor panel's terrain name and its food/gold/production bonuses, then Corruption, the city (special >= 300), the terrain special, lair or node (terrain and special as Draw_Surveyor_Panel codes them).
- <a id="surveyor_lair_at"></a>**`Surveyor_Lair_At`**: Finds the standing tower or lair (not a node) at x, y on plane, puts its name and its scouted guards' names (or "Unexplored") in the surveyor's texts, and returns its type + 100, or 0.
- <a id="surveyor_node_at"></a>**`Surveyor_Node_At`**: Finds the node at x, y on plane, puts its name and, if owned, "Warped" or its spirit, else its lair's scouted guards' names (or "Unexplored"), in the surveyor's texts; returns its index + 200, or 0.
- <a id="surveyor_city_at"></a>**`Surveyor_City_At`**: Returns the city_list index + 300 of the city at x, y on plane (the surveyor's special code for a city), or 0 if there is none.
- <a id="set_surveyor_title_font"></a>**`Set_Surveyor_Title_Font`**: Sets the surveyor panel's title font: font 1 in colours 8 and A1h (colour set 15) with a shadow down-right.
- <a id="set_surveyor_detail_font"></a>**`Set_Surveyor_Detail_Font`**: Sets the surveyor panel's detail font: font 1 in colour set 0 with a shadow down-right.
- <a id="square_next_to_ocean_or_shore"></a>**`Square_Next_To_Ocean_Or_Shore`**: Returns 1 if a square north, south, east or west of x, y (wrapping east-west) is ocean or shore, else 0: the surveyor's test for a river mouth.

## S710D0.C

- <a id="move_group_toward"></a>**`Move_Group_Toward`**: Moves a player's group of num_units units toward (dest_x, dest_y) as far as its moves go (path_mode 0 or 3: the cheapest path; 2: one square along the road its Engineers build), fighting the lair, city or units met at the end, charging the moves and setting go-to orders; *view_x, *view_y: the map view.
- <a id="move_group_along_path"></a>**`Move_Group_Along_Path`**: Moves a player's group of num_units units along the first path_length squares of the path (path_x, path_y), sliding its top unit across the map view (top left square *view_x, *view_y) square by square when the human player can see it, exploring and making contacts on the way.
- <a id="make_contacts_in_scouting_range"></a>**`Make_Contacts_In_Scouting_Range`**: A player's units at (x, y, plane) see within scouting_range squares: a computer wizard that sees another computer wizard's unit or city makes contact with it, both ways, and each other wizard's city seen (or within 3 squares) becomes known to the player.
- <a id="block_path_map_squares"></a>**`Block_Path_Map_Squares`**: Marks on a path map's move costs the squares a player's group of group_size units moving from (from_x, from_y) to (dest_x, dest_y) cannot enter (-1): the neutral player's units, those of a wizard whose relations toward it are -40 or more or that outnumber it, own groups it would make larger than 9, standing lairs and other wizards' cities, all but the destination.
- <a id="list_units_needing_transport"></a>**`List_Units_Needing_Transport`**: Lists into need_transport the units of a group that cannot fly or cross water on their own and returns their count; 0 if any unit has Wind Walking, which carries the whole group.
- <a id="patrol_transported_units"></a>**`Patrol_Transported_Units`**: After a stack moves: if a transport with moves left stands with it, every unit of the stack that is no transport goes on patrol, its turn over.

## S72D60.C

- <a id="resolve_group_attack"></a>**`Resolve_Group_Attack`**: Resolves player's group of count units attacking target (combat_target_type: 0 a unit_list index, whose group it attacks; 1 a city's owner; 5 the neutral player at a lair); returns 1 if it won.
- <a id="create_lair_guards"></a>**`Create_Lair_Guards`**: Puts the guards left in lair_sites[lair] on the map as the neutral player's units for a combat, first guards then second, at most nine; guards of a normal unit type (below 154) are undead.
- <a id="attack_lair"></a>**`Attack_Lair`**: Sends a player's units standing at lair_sites[lair] against its guardians (the neutral player 5); returns 1 if the player won.
- <a id="unused_human_group_attack_unit"></a>**`Unused_Human_Group_Attack_Unit`**: Makes the human player's group on unit's square (on plane) attack target_unit's group, from that square.
- <a id="provoke_hostility"></a>**`Provoke_Hostility`**: After an attack, makes the defender hostile toward the attacker (war if they are at war, none if allied) and restarts the defender's hostility timer at 16..25 turns.
- <a id="unused_show_combat_square"></a>**`Unused_Show_Combat_Square`**: Briefly shows the combat's square (combat_x, combat_y, combat_plane) on the overland main screen, drawn and held for 6 ticks, then puts the map view's position back as it was.

## S73940.C

Overland movement: how far along its path a group of units gets before its moves run out or a lair, a city, its Spell Wards, enemy units, a full square or a ship stops it, and drawing Moves.

- <a id="cut_group_path"></a>**`Cut_Group_Path`**: Walks player's group of units along its path of *num_steps squares and cuts the path where the group must stop: its moves run out, a Spell Ward, a lair, an enemy city or enemy units (the last three giving combat), a square where it would make more than 9 units, or boarding a ship.
- <a id="unused_find_enemy_city_at"></a>**`Unused_Find_Enemy_City_At`**: Returns the index in city_list of the city at x, y on plane that player does not own, or -1.
- <a id="find_city_on_square"></a>**`Find_City_On_Square`**: Returns the index in city_list of the city at x, y on plane, or -1 if there is none (the movement code's own copy of Find_City_At).
- <a id="listed_units_moves"></a>**`Listed_Units_Moves`**: Sets group_moves to, and returns, the Moves (in half moves) the num_units units have left, as Selected_Units_Moves does: the lowest of theirs, or the first transport ship's or Wind Walking unit's; 0 if none.
- <a id="spell_ward_bars_group"></a>**`Spell_Ward_Bars_Group`**: Returns 1, and sets spell_ward_blocked, if a Spell Ward of city bars any of the *num_units units from entering it, else 0.
- <a id="find_barring_spell_wards"></a>**`Find_Barring_Spell_Wards`**: Marks, in path_x[0xB4..0xB8] (which Show_Spell_Ward_Warning lists), each of city's Nature, Sorcery, Chaos, Life and Death Wards that bars one of the *num_units units: a fantastic unit of its realm, and for the Chaos and Death Wards also a Chaos Channels or undead unit, those two setting the realm's fantastic units to -1 in units.
- <a id="show_spell_ward_warning"></a>**`Show_Spell_Ward_Warning`**: Warns that the Spell Wards Find_Barring_Spell_Wards marked in path_x[0xB4..0xB8] keep the player's troops out of the city: "A Chaos Ward and Death Ward prevents your troops ...".
- <a id="draw_half_moves"></a>**`Draw_Half_Moves`**: Draws Moves given in half moves at x, y as "3", "3.5" or ".5" (nothing for 0); align 0 draws from x, 1 ends at x.

## S744A0.C

Combat: setting up the battle units at its start, the turns passing between the sides, the combat screen's cursor and enchantment icons, how battle units move, fly and are summoned in, and, at its end, what becomes of the units that fled.

- <a id="list_combat_enchantment_icons"></a>**`List_Combat_Enchantment_Icons`**: Lists the combat enchantments in effect as icon and help-entry pairs: the attacker's (even combat_wide_enchantments entries) and the defender's (odd ones), for the combat screen.
- <a id="battle_unit_can_cast_spells"></a>**`Battle_Unit_Can_Cast_Spells`**: 1 if the battle unit has a spell of its own to cast in combat, which gives it the Spell button: Healing, Fire Ball, Doombolt or Web Spell, Summon Demons uses left (immunities 0x1800) or Caster 40; else 0.
- <a id="unused_greater_leadership_side"></a>**`Unused_Greater_Leadership_Side`**: The side whose Leadership bonus is greater: combat_attacker, else (also on a tie) combat_defender.
- <a id="ai_cast_then_take_combat_turn"></a>**`AI_Cast_Then_Take_Combat_Turn`**: Plays the player's side's combat turn for the computer: its wizard may cast a combat spell (not the human's on Auto), then, while the combat goes on, its units act.
- <a id="end_combat_turn"></a>**`End_Combat_Turn`**: Ends the combat turn when the human's side has moved: the computer's side moves if it has not yet, then, while the combat goes on, the next turn starts, a computer defender moves first, and on Auto the computer moves the human's side too.
- <a id="resolve_fleeing_units"></a>**`Resolve_Fleeing_Units`**: After a combat that winner won, settles the units that fled it (battle unit status 2): the winner's go to (attack_from_x, attack_from_y); the loser's each may be lost, and survive at home if the loser attacked, else scatter to the squares around the combat; then puts the losses into message_buffer.
- <a id="find_owned_city_at"></a>**`Find_Owned_City_At`**: The city_list index of owner's city at square (x, y) of plane, or -1 if it has none there.
- <a id="move_fleeing_units_to_square"></a>**`Move_Fleeing_Units_To_Square`**: Moves player_idx's fleeing battle units (status 2) out of combat onto square (x, y) of plane, as many as the group there has room for, setting their status to 0.
- <a id="move_unit_if_room"></a>**`Move_Unit_If_Room`**: Moves unit unit_idx to square (x, y) of plane if the num_units already there are fewer than the 9 a square holds; 1 if moved, else 0.
- <a id="set_combat_move_cursor"></a>**`Set_Combat_Move_Cursor`**: While the player moves a battle unit: shows the active unit's square and the square under the pointer, and sets the cursor over the whole screen for what a click there would do: 7 move, 5 melee attack, 4 ranged attack (also on a city wall), 3 nothing, 1 over the panel or own units.
- <a id="get_ranged_attack_cursor"></a>**`Get_Ranged_Attack_Cursor`**: The mouse cursor for the human's battle unit attacker_idx aiming at target_idx: 4 (ranged attack) if it has a rock, missile or magical ranged attack and can see the target, else 3.
- <a id="add_combat_enchantment_controls"></a>**`Add_Combat_Enchantment_Controls`**: Adds the combat screen's controls for the combat enchantments shown, up to 4 a side from first_attacker/defender_enchantment_icon on: the human player's at x 0xF7, the other's at 8.
- <a id="get_move_kind"></a>**`Get_Move_Kind`**: How the battle unit moves on the combat map, by its movement flags: 2 flying, 5 swimming (by land or water), 4 sailing, else 1 walking; a sailing unit with Forester or Mountaineer walks.
- <a id="add_summoned_battle_unit"></a>**`Add_Summoned_Battle_Unit`**: Brings a unit summoned in combat (unit_list[unit_idx], owner's) onto the combat map at (x, y) as a new battle unit; with all 36 battle units in use, in the slot of a combat summon no longer in play.
- <a id="load_summoned_battle_unit"></a>**`Load_Summoned_Battle_Unit`**: Loads unit_list[unit_idx] into battle unit battle_unit_idx as owner's, standing at (x, y), with a free set of figure pictures.
- <a id="set_up_battle_units"></a>**`Set_Up_Battle_Units`**: Sets up the battle units at the start of a combat: the attacker's num_attackers units (unit_list indices) and the defender's at the combat square, the sides, their deployment and the wizards' combat skill (none while banished).
- <a id="battle_unit_has_flying_movement"></a>**`Battle_Unit_Has_Flying_Movement`**: 1 if the battle unit's movement flags say it flies and neither Web nor Black Sleep holds it; else 0.
- <a id="battle_unit_is_flying"></a>**`Battle_Unit_Is_Flying`**: 1 if the battle unit flies (Wind Walking, Flight, its unit type's or its own movement flags) and neither Web nor Black Sleep holds it; else 0.
- <a id="attacker_can_reach_target"></a>**`Attacker_Can_Reach_Target`**: 1 if battle unit attacker_idx can reach target_idx: always, unless the target flies and the attacker neither flies nor has a ranged attack of any kind; else 0.
- <a id="get_battle_unit_move_sound"></a>**`Get_Battle_Unit_Move_Sound`**: Stops the sound playing and returns the battle unit's movement sound, loaded into world_data_space past its mark, which is undone at once: the sound stays there until the space is next filled.
- <a id="end_auto_combat"></a>**`End_Auto_Combat`**: Gives combat back to the player when they stop Auto: turns auto_combat off, makes their next battle unit that can move the active one and fills combat_grid for it.
- <a id="build_flee_losses_message"></a>**`Build_Flee_Losses_Message`**: Writes into message_buffer "While fleeing you lost: " and how many of each unit type (up to 9 kinds) in the count entries of unit_types_lost, e.g.

## S767A0.C

- <a id="draw_combat_screen"></a>**`Draw_Combat_Screen`**: Redraws the whole combat screen: the battlefield, the buttons, each side's combat enchantment icons (the human's on the right), the opponent's name ("Monsters", "Raiders", the city or the lair) and the human wizard's in their banner colours, the casting stats, the active unit's panel (or "All units are immobilized..."); then steps the vortex, tile spell, cursor and mud animations.
- <a id="draw_active_unit_panel"></a>**`Draw_Active_Unit_Panel`**: Draws the active unit's panel in the combat status bar: its figure centred in a 32x25 box (outlined if its unit type has Invisibility), its Melee, Range and Moves, its hero or unit type name and its damage bar; with no active unit (a Magic Vortex being moved) the vortex and "Move Magic Vortex 1 Space".
- <a id="draw_combat_buttons"></a>**`Draw_Combat_Buttons`**: Draws the combat screen's six buttons (Spell, Wait, Info, Auto, Flee, Done): in auto combat all but Auto greyed; else Spell greyed unless the wizard or the active unit (with Moves left) can cast, Info unless combat effects exist.
- <a id="draw_combat_casting_stats"></a>**`Draw_Combat_Casting_Stats`**: Draws the human wizard's combat casting stats in the status bar: Skill left this combat, Mana, and "Range:", the casting cost multiplier for the distance from their fortress ("0.5x", "2x").
- <a id="draw_active_unit_stats"></a>**`Draw_Active_Unit_Stats`**: Draws the active unit's Melee, Range and Moves in the combat status bar, each with its icon: the attack kinds' icons, and walking, flying or swimming/sailing for its movement.
- <a id="build_combat_draw_list"></a>**`Build_Combat_Draw_List`**: Fills the combat draw list with the battlefield: decorations, terrain features, the figures and combat spell pictures of every battle unit still in combat, missiles, Magic Vortexes, structures; then advances the enchanted units' outline glow.
- <a id="draw_damage_bar"></a>**`Draw_Damage_Bar`**: Draws battle unit `battle_unit`'s damage bar: a line from (x, y) up to 20 pixels long for the share of its figures' Hit Points it has left, coloured by that length.

## S77930.C

- <a id="carry_out_unit_orders"></a>**`Carry_Out_Unit_Orders`**: In the AI turn, carries out the standing orders of owner's units (a computer player or the neutral player): meld, Create Outpost, build road, go to and move, and the AI's wait; the map view and plane are kept.
- <a id="carry_out_meld_order"></a>**`Carry_Out_Meld_Order`**: Order 9, meld: unless the unit's turn is over, has its owner's units on its square meld one of them with the node there, and clears their orders.
- <a id="carry_out_create_outpost_order"></a>**`Carry_Out_Create_Outpost_Order`**: Order 10, Create Outpost: unless the unit's turn is over, has its owner's units on its square found an outpost with their first Settlers (Group_Create_Outpost), and clears their orders, founded or not.
- <a id="selected_units_create_outpost"></a>**`Selected_Units_Create_Outpost`**: The Build button: has the selected units found an outpost with their first Settlers (Group_Create_Outpost).
- <a id="group_create_outpost"></a>**`Group_Create_Outpost`**: Has the first of the count units listed in units that can Create Outpost and is not undead found an outpost of its race on its square.
- <a id="continue_unit_move"></a>**`Continue_Unit_Move`**: Orders 3 and 16, go to and move, for a computer player's or the neutral units: unless its turn is over, moves the unit and its owner's others ordered with it on toward dest_x, dest_y.
- <a id="unused_find_land_square_near"></a>**`Unused_Find_Land_Square_Near`**: Searches the 3x3 squares round (x, y) of plane, row by row, for one without a lair or owner's city that Land_Square_Room gives owner's land units room on.
- <a id="land_square_room"></a>**`Land_Square_Room`**: The room owner's land units have on square (x, y) of plane: 9 less the units there, or 0 if they are another wizard's, already 9, or the square is water or a tower's.
- <a id="move_unit_nearby_or_remove"></a>**`Move_Unit_Nearby_Or_Remove`**: Moves a unit its square has no room for (a group grown past 9) to the first square, row by row, of the 3x3 around it, not the combat's square (combat_x, combat_y, -1 outside combat), without a lair or its owner's city, that has room for it; with no such square the unit is lost (Remove_Unit mode 1).
- <a id="square_room_for_unit"></a>**`Square_Room_For_Unit`**: The room for owner's unit on square (x, y) of plane: 9 less the units there, or 0 if they are another wizard's, already 9, or it may not stand there.
- <a id="count_down_ai_wait"></a>**`Count_Down_AI_Wait`**: Order 11, the AI's wait: counts down the turns left in dest_x (AI_Order_Wait sets 10) and ends the order when they run out or another of its owner's units joins it on its square.
- <a id="start_road_building"></a>**`Start_Road_Building`**: Order 2, build road (set by AI_Order_Build_Road): unless its turn is over, sets the unit and its owner's others on its square with that order building a road to dest_x, dest_y (order 3), the first path square's turns divided by their total Construction (Endurance adds 1).
- <a id="group_can_change_planes_at"></a>**`Group_Can_Change_Planes_At`**: Returns 1 if the group on square (x, y) of plane may stand on the same square of the other plane, as through a tower or Astral Gate, else 0: not under Planar Seal, with room for it there among its own units, no lair or its owner's city, and on water Wind Walking in the group or a unit there, or every unit able to fly or cross water; on land a ship must fly.

## S788C0.C

- <a id="reset_overland_view"></a>**`Reset_Overland_View`**: Readies the overland view for play after a game is loaded: places the main screen's group grid, marks that no combat is under way (combat_x, combat_y -1), works out the human player's sight, moves on to their next unit with the map view on it, and works out their sight again, since units with a go to order may have moved on the way.

## S78920.C

- <a id="show_hero_level_up"></a>**`Show_Hero_Level_Up`**: Raises the human player's hero one level and shows the level-up panel over the main screen, with the level-up music, until a click or Esc.
- <a id="draw_hero_level_up_panel"></a>**`Draw_Hero_Level_Up_Panel`**: Draws the level-up panel of the hero Show_Hero_Level_Up levelled up: its portrait, "has made a level", the Hit Points, Resistance, Attack and (at Myrmidon, Commander, Lord, Super Hero) Defense gains, and the listed abilities.
- <a id="list_hero_level_up_abilities"></a>**`List_Hero_Level_Up_Abilities`**: Lists what a hero gains at its new level for the level-up panel: the level's name, +1 To Hit at Captain, Lord and Demi-God, each hero ability's bonus where it grows, and the Caster mana; *count gets the entries.

## S799B0.C

- <a id="show_combat_info_panel"></a>**`Show_Combat_Info_Panel`**: Shows the combat info panel of the combat screen's Info button: the effects in play for both sides and each wizard's own combat enchantments, centred over the battlefield, until the player clicks anywhere or presses Esc.
- <a id="draw_combat_info_panel"></a>**`Draw_Combat_Info_Panel`**: Draws the combat info panel: its frame sized to num_common_effects and num_enchantment_rows, a "<name> Spells" heading over each wizard's column and each effect in play, recording its help area.
- <a id="fill_combat_effects"></a>**`Fill_Combat_Effects`**: Fills combat_effects for the combat info panel: the common effects, then each wizard's own enchantments that act in combat, two to a row (the opponent's on the left, the human player's on the right); num_enchantment_rows gets the longer column's length.
- <a id="fill_common_combat_effects"></a>**`Fill_Common_Combat_Effects`**: Empties combat_effects and fills it with the effects in play for both sides: the node's dispelling, its aura, the city's Cloud Of Shadow and Heavenly Light (shown as "Cloud Of Darkness" and "Holy Light"), Chaos Surge and Eternal Night, padded to even.
- <a id="count_combat_effects"></a>**`Count_Combat_Effects`**: Returns how many effects are in play in this combat: the ones Fill_Common_Combat_Effects and Fill_Combat_Effects list, without the padding, read from combat_map since Show_Combat_Info_Panel's copies may not be set yet.
- <a id="find_combat_node_aura"></a>**`Find_Combat_Node_Aura`**: Sets combat_node_aura to the type of the first node on combat_plane whose aura holds the combat square (combat_x, combat_y), or to -1 if no node's does.
- <a id="draw_unit_figures_picture"></a>**`Draw_Unit_Figures_Picture`**: Draws a live battle unit's figures together into unit_figures_picture (allocated in world_data_space even for a dead unit), always facing 7, for the animations that teleport it, sink it into or raise it from the battlefield.
- <a id="activate_next_battle_unit"></a>**`Activate_Next_Battle_Unit`**: Makes active the owner's unit with moves left nearest the active one (Activate_Nearest_Battle_Unit), setting no_unit_can_move if none has any; then, if the active unit is not human_side's, makes the attacker's first battle unit active, without Set_Active_Battle_Unit.
- <a id="activate_nearest_battle_unit"></a>**`Activate_Nearest_Battle_Unit`**: Makes active the owner's live unit with moves left nearest the active unit, preferring units not told to Wait (action 5); picking a waiting one clears every Wait.
- <a id="show_combat_cast_warning"></a>**`Show_Combat_Cast_Warning`**: Warns in combat that the player cannot cast a spell now: reason 1 when the wizard has already cast this turn, 2 when an attempt to cast found nothing that could be cast.
- <a id="move_confused_unit_randomly"></a>**`Move_Confused_Unit_Randomly`**: Moves a battle unit under Confusion's random-move effect to a random square it can reach (up to 600 tries at combat_grid), then ends its turn.
- <a id="allocate_combat_tables_and_icons"></a>**`Allocate_Combat_Tables_And_Icons`**: Allocates a battle's tables in screen_space (battle_units, the bonus tables, a cleared combat_wide_enchantments), loads COMPIX's buttons and icons, and gives figure_pictures work blocks past a mark that it then undoes.
- <a id="allocate_combat_near_buffers"></a>**`Allocate_Combat_Near_Buffers`**: Allocates combat's near-heap buffers from its start: the movement and path tables, combat_mouse_region, combat_grid's 22 rows and text_buf; again after screens that reuse it.
- <a id="cast_spell_as_wizard_or_unit"></a>**`Cast_Spell_As_Wizard_Or_Unit`**: The Spell button when the player's battle unit unit can cast: if the wizard has not cast this turn, asks "Who Will Cast" (the wizard, the unit or Cancel), else the unit casts; warns when the caster can cast nothing, then redraws.

## S7B220.C

- <a id="set_main_screen_help"></a>**`Set_Main_Screen_Help`**: Sets the main screen's help: the 25 records of HLPENTRY.LBX entry 1, into help_regions.
- <a id="set_army_list_help"></a>**`Set_Army_List_Help`**: Sets the Army List's help: the 16 records of HLPENTRY.LBX entry 2, into help_regions.
- <a id="set_hero_items_help"></a>**`Set_Hero_Items_Help`**: Sets the hero items screen's help: the 23 records of HLPENTRY.LBX entry 3, into help_regions.
- <a id="set_cities_screen_help"></a>**`Set_Cities_Screen_Help`**: Sets the cities screen's help: the 10 records of HLPENTRY.LBX entry 4, into help_regions.
- <a id="set_magic_screen_help"></a>**`Set_Magic_Screen_Help`**: Sets the magic screen's help: the 47 records of HLPENTRY.LBX entry 5, into help_regions.
- <a id="set_city_screen_help"></a>**`Set_City_Screen_Help`**: Sets the city screen's help: the 22 records of HLPENTRY.LBX entry 6, into help_regions.
- <a id="set_mirror_help"></a>**`Set_Mirror_Help`**: Sets the Mirror's help: the 18 records of HLPENTRY.LBX entry 7, into help_regions.
- <a id="set_cartographer_help"></a>**`Set_Cartographer_Help`**: Sets the Cartographer's map screen's help: the 5 records of HLPENTRY.LBX entry 8, into help_regions.
- <a id="set_historian_help"></a>**`Set_Historian_Help`**: Sets the Historian's screen's help: the one record of HLPENTRY.LBX entry 9, into help_regions.
- <a id="set_astrologer_help"></a>**`Set_Astrologer_Help`**: Sets the Astrologer's screen's help: the one record of HLPENTRY.LBX entry 10, into help_regions.
- <a id="set_alchemy_help"></a>**`Set_Alchemy_Help`**: Sets the Alchemy panel's help: the 6 records of HLPENTRY.LBX entry 11, into help_regions.
- <a id="set_build_screen_help"></a>**`Set_Build_Screen_Help`**: Sets the city's build screen's help: the 43 records of HLPENTRY.LBX entry 12, into help_regions.
- <a id="set_unit_view_help"></a>**`Set_Unit_View_Help`**: Sets the unit view's help: the 23 records of HLPENTRY.LBX entry 13, or of entry 22 in combat (view_mode 2, as unit_view_mode), into help_regions.
- <a id="set_city_view_help"></a>**`Set_City_View_Help`**: Sets the city view's help: the 11 records of HLPENTRY.LBX entry 14, into help_regions.
- <a id="set_hero_level_up_help"></a>**`Set_Hero_Level_Up_Help`**: Sets the hero level-up panel's help: the 8 records of HLPENTRY.LBX entry 15, into help_regions.
- <a id="set_group_list_help"></a>**`Set_Group_List_Help`**: Sets the group list's help: the 50 help_regions as they stand, loading no HLPENTRY.LBX record, since Draw_Group_List fills them as it draws (5 statistics per unit row, then the window; the rest -1).
- <a id="set_outpost_screen_help"></a>**`Set_Outpost_Screen_Help`**: Sets the outpost screen's help: the 4 records of HLPENTRY.LBX entry 17, into help_regions.
- <a id="set_spell_target_help"></a>**`Set_Spell_Target_Help`**: Sets the spell target screen's help: the 12 records of HLPENTRY.LBX entry 18, into help_regions.
- <a id="set_road_building_help"></a>**`Set_Road_Building_Help`**: Sets the road building screen's help: the 13 records of HLPENTRY.LBX entry 19, into help_regions.
- <a id="set_surveyor_help"></a>**`Set_Surveyor_Help`**: Sets the Surveyor's help: the 12 records of HLPENTRY.LBX entry 20, into help_regions.
- <a id="set_combat_help"></a>**`Set_Combat_Help`**: Sets the combat screen's help: the 17 records of HLPENTRY.LBX entry 21, into help_regions.
- <a id="set_tax_collector_help"></a>**`Set_Tax_Collector_Help`**: Sets the Tax Collector's tax rate list's help: the one record of HLPENTRY.LBX entry 38, into help_regions.
- <a id="set_advisor_menu_help"></a>**`Set_Advisor_Menu_Help`**: Sets the "Select An Advisor" list's help: the one record of HLPENTRY.LBX entry 39, into help_regions.
- <a id="set_final_score_help"></a>**`Set_Final_Score_Help`**: Sets the Final Score screen's help: the 7 records of HLPENTRY.LBX entry 40, into help_regions.

## S7B750.C

- <a id="check_combat_end"></a>**`Check_Combat_End`**: Decides whether the combat is over and returns its winner, or -1 while it goes on: the side with units left in play, the defender after turn 50, or the human side when the computer's side Flees.
- <a id="set_banner_colors"></a>**`Set_Banner_Colors`**: Recolours the figure picture in work_picture_buf to the player's banner: its colours 0xD6-0xDA become the five banner_colors of that wizard's banner.
- <a id="highlight_mouse_battle_unit"></a>**`Highlight_Mouse_Battle_Unit`**: Highlights the figure picture in work_picture_buf (colour 1 becomes 0xC6) when the battle unit it shows is the one under the mouse.
- <a id="apply_picture_effect"></a>**`Apply_Picture_Effect`**: Applies a battle unit's picture_effect to its figure picture in work_picture_buf: 1 greys it (Black Sleep), 2 and 3 tint it (3 for Warp Creature), 4 makes a silhouette of a seen invisible unit, 5 clears a hidden one's colours 1-0xE4; each but 0 also clears remap colour 0xE8. -a word-aligns the jump table.
- <a id="set_enchantment_outline"></a>**`Set_Enchantment_Outline`**: Sets the battle unit's enchantment_outline to the realm_glow_colors row (0 Chaos, 1 Death, 2 Life, 3 Nature, 4 Sorcery) of the first of its unit enchantments, or Haste, in a fixed order; -1 if it has none or is invisible.
- <a id="add_enchantment_outline"></a>**`Add_Enchantment_Outline`**: Outlines the figure picture in work_picture_buf in the shimmering glow of a realm's colours at glow_step; realm is a realm_glow_colors row, as a battle unit's enchantment_outline gives it, and -1 for none.
- <a id="set_sees_invisible"></a>**`Set_Sees_Invisible`**: Sets attacker_sees_invisible or defender_sees_invisible when a unit of that side still in play has Illusions Immunity, which lets it see invisible units.
- <a id="set_invisibility_effect"></a>**`Set_Invisibility_Effect`**: Sets an invisible battle unit's picture_effect: 4 (a silhouette) when the human player owns it, the other side sees invisible units or an enemy unit stands next to it; else 5 (hidden).
- <a id="set_combat_spell_effect"></a>**`Set_Combat_Spell_Effect`**: Sets the battle unit's picture_effect for Black Sleep (1, grey) or Warp Creature (3, tinted), and returns the combat_spell_pictures index of its first combat spell shown over it, or -1: Vertigo, Confusion, Whirlwind, Mind Storm, Shatter, Weakness, Mind Twist, or Web while it holds.
- <a id="set_battle_unit_animation"></a>**`Set_Battle_Unit_Animation`**: Sets a battle unit's always_animated (a unit of ABILITY_FLYING_ANIMATION while it flies, a Great Wyrm or a Fire Elemental) and animated_moving (a unit of ABILITY_FLYING_ANIMATION shows that animation, not walking, as it moves).
- <a id="battle_unit_melee_icon"></a>**`Battle_Unit_Melee_Icon`**: Returns the battle unit's Melee icon (a combat_stat_icons or active_unit_attack_icons index), as Get_Melee_Icon picks it from its weapon_quality, or -1 if it has no melee attack.
- <a id="battle_unit_range_icon"></a>**`Battle_Unit_Range_Icon`**: Returns the battle unit's Range icon (a combat_stat_icons or active_unit_attack_icons index), as Get_Range_Icon picks it (1 magical, 6 rocks or bullets, 5 arrows), or -1 unless its ranged_attack_type is 10-39.
- <a id="draw_auto_unit_information"></a>**`Draw_Auto_Unit_Information`**: Draws the Auto Unit Information box for the battle unit under the mouse (none if it is -1 or not a unit): its name, Melee, Range, moves and how it moves, Hits, Defense, Resistance, mana or Ammo, and one experience icon per level past 0, 3 or 6.

## S7CDC0.C

The end of the game: the Final Score screen, and the entry of the score into the Hall of Fame.

- <a id="run_final_score_screen"></a>**`Run_Final_Score_Screen`**: Shows the Final Score screen until a click or Esc; a score that beats a Hall of Fame entry takes its place, and the settings and Hall of Fame are saved to MAGIC.SET; then shows the Hall of Fame.
- <a id="draw_final_score_screen"></a>**`Draw_Final_Score_Screen`**: Redraws the final score screen: the player's known spells, townsfolk, banished wizards, fame, year and Spell of Mastery, each with its points, and the Final Score, scaled by difficulty, into final_score.

## S7DAD0.C

Empty hooks of the overland game: one left uncalled, one for setting up a loaded game and one for drawing the overland map's frames.

- <a id="unused_game_hook"></a>**`Unused_Game_Hook`**: Does nothing; nothing calls it.
- <a id="empty_loaded_game_hook"></a>**`Empty_Loaded_Game_Hook`**: Does nothing; Init_Loaded_Game calls it near the end of setting up a loaded game, after choosing the first unit to move.
- <a id="empty_main_screen_draw_hook"></a>**`Empty_Main_Screen_Draw_Hook`**: Does nothing; the overland map's input loop (Run_Main_Screen) calls it each time it draws a frame, just after Empty_Main_Screen_Frame_Hook and before the page flip.

## S7DAF0.C

- <a id="give_items_to_player"></a>**`Give_Items_To_Player`**: Gives a player new items (item_list indices): those of heroes slain in combat, by a spell or by an earthquake, or a computer wizard's item made by Enchant Item or Create Artifact.
- <a id="destroy_item"></a>**`Destroy_Item`**: Destroys an item: a cost of 0 marks its item_list record unused.
- <a id="ai_distribute_hero_items"></a>**`AI_Distribute_Hero_Items`**: Equips a computer wizard's heroes from num_items new items and all the items they already carry, highest unit type first; what no hero takes becomes mana at half its cost.
- <a id="ai_equip_hero_best_items"></a>**`AI_Equip_Hero_Best_Items`**: Gives each slot of a computer wizard's hero (index into its six) the costliest item of the pool that suits it, taking it out: a bow slot prefers a bow, an axe is worth nothing without Thrown, Spell Skill or Spell Save nothing to a non-caster.
- <a id="ai_fill_empty_hero_slots"></a>**`AI_Fill_Empty_Hero_Slots`**: Fills each still empty slot of a computer wizard's hero (index into its six) with the costliest item of the pool that fits the slot, taking it out of the pool.

## S7E920.C

- <a id="allocate_strategic_combat_tables"></a>**`Allocate_Strategic_Combat_Tables`**: Sets up strategic combat's tables in screen_space: battle_units, cleared combat_wide_enchantments, g_C8A2 (which nothing reads) and the per-player holy, resistance and leadership bonuses.
- <a id="resolve_strategic_combat"></a>**`Resolve_Strategic_Combat`**: Strategic combat: fights the attack of the stack units[num_attackers] on the square x, y, plane without the combat map, by each side's strength ratings and the spells its wizard's mana buys, then kills the loser's units, hurts the winner's and settles the combat; returns 1 if the attacker won. num_items and items are the int * Settle_Combat_Results fills with the slain heroes' items, passed as int
- <a id="heal_battle_unit"></a>**`Heal_Battle_Unit`**: Heals a battle unit by amount (Healing, Mass Healing, Regeneration, Life Steal, Life Drain): it removes normal and undead-raising damage, never irreversible damage, and brings back fallen figures.
- <a id="defense_rating"></a>**`Defense_Rating`**: A unit's defensive worth for Strategic Combat and the AI's ratings: its hit points * 3, scaled by its defense (x1/2 to x4/5 for 0-3, x(defense-2)^2/2 above).
- <a id="ranged_attack_rating"></a>**`Ranged_Attack_Rating`**: A unit's ranged attack worth for Strategic Combat and the AI's ratings: from its range and figures, doubled by Automatic Damage, else raised a quarter by Armor Piercing, raised by each Touch, Life Steal and Destruction, five times for Illusion, a quarter more for Eldritch Weapon; 0 with no range.
- <a id="melee_attack_rating"></a>**`Melee_Attack_Rating`**: A unit's melee attack worth for Strategic Combat and the AI's ratings: from its melee, figures and Thrown, Breath or Gaze range (0 if none), raised by its attack_flags bits as Ranged_Attack_Rating's and by First Strike, and by a Stoning, Doom or Death Gaze.

## S80330.C

- <a id="pick_combat_spell_target"></a>**`Pick_Combat_Spell_Target`**: The computer's target for a combat spell cast by player's wizard or one of its units (the human's too in auto combat), by the spell's type: the best battle unit's index, 0x63 (99) for a spell cast with no unit target (a summoning's or square spell's spot in *target_x, *target_y), else -1: none worth it.
- <a id="pick_true_light_darkness_target"></a>**`Pick_True_Light_Darkness_Target`**: The computer's target for True Light (spell 0x80) or Darkness: 0x63, cast with no unit target, if any live battle unit is a Life (race 19) or Death (race 20) creature, else -1.
- <a id="pick_healing_target"></a>**`Pick_Healing_Target`**: The computer's target for Healing cast by player's wizard or one of its units (and its test for Mass Healing): player's live battle unit, not a Death creature, with 3 or more damage, with the most damage times its melee plus ranged strength, else -1.
- <a id="pick_warp_wood_target"></a>**`Pick_Warp_Wood_Target`**: The computer's target for player's Warp Wood: the visible enemy battle unit, without Magic Immunity or Righteousness, with the most missile strength left (range times ammo times figures), else -1.
- <a id="pick_warp_creature_target"></a>**`Pick_Warp_Creature_Target`**: The computer's target for player's Warp Creature: the visible enemy normal unit or hero, not warped yet, with the most melee plus ranged strength times its chance to fail to resist, else -1.
- <a id="unused_pick_disintegrate_target"></a>**`Unused_Pick_Disintegrate_Target`**: The computer's target for player's Disintegrate: the visible enemy battle unit, of resistance 10 or less, with the most melee plus ranged strength, else -1.
- <a id="pick_dispel_magic_target"></a>**`Pick_Dispel_Magic_Target`**: The computer's target for player's Dispel Magic or Dispel Magic True: of player's cursed units and the visible enchanted enemy ones, the one with the best Battle_Unit_Rating adjusted for the spells on it, else -1.
- <a id="apply_combat_spell"></a>**`Apply_Combat_Spell`**: Animates a combat spell and puts its effect on battle unit unit or square x, y by the spell's kind: damage, curses resisted figure by figure or whole, unit enchantments, combat enchantments, Dispel Magic and Disenchant Area, walls, other special spells and summonings. caster is a battle unit or 20 + the wizard; unit is 99 for a spell with no target; strength is the mana spent, 0 for a unit's own s
- <a id="pick_holy_word_target"></a>**`Pick_Holy_Word_Target`**: The computer's test for Holy Word, cast by player's side: looks for an enemy fantastic unit without Spell Lock, setting found to 0x63 (99, no unit target) if there is one, else 0.

## S83180.C

Casting spells in combat: the combat spell book the player picks from and the checks on the pick, the casting itself with its cost, Counter Magic and node fizzles, the wizard's cost by distance from the fortress, and the computer's targets for some special spells.

- <a id="save_combat_spell_book_screen"></a>**`Save_Combat_Spell_Book_Screen`**: Draws the battlefield with the open spell book over it on the back page and saves it in page 2, for Draw_Combat_Spell_Book_Screen to restore while the combat spell book is open.
- <a id="draw_combat_spell_book_screen"></a>**`Draw_Combat_Spell_Book_Screen`**: Redraws the combat spell book screen: the battlefield Save_Combat_Spell_Book_Screen saved in page 2, under the open spell book of combat_caster; the spell book's redraw routine.
- <a id="cast_combat_spell"></a>**`Cast_Combat_Spell`**: Casts a combat spell for caster (a battle unit below 20, else wizard caster - 20): the player's from the spell book, or the computer's choice; prices it with any additional power, lets Counter Magic and a node try to fizzle it, then aims and casts it and charges its mana; the player's unit with Summon Demons summons instead.
- <a id="run_combat_spell_book"></a>**`Run_Combat_Spell_Book`**: Runs the combat spell book for caster (a battle unit, or 20 + the player), two pages at a time, until the player picks a spell that can be cast here or closes the book (0); returns the spell, its place (0-11) in *slot.
- <a id="warn_combat_spell_not_castable"></a>**`Warn_Combat_Spell_Not_Castable`**: Checks the spell the player picked from the combat spell book: shows the MESSAGE.LBX warning and returns 1 when it cannot be cast in this combat (no target, banished, at the Summoning Circle, too many units or vortexes, already in effect), else 0.
- <a id="spell_resistance_modifier"></a>**`Spell_Resistance_Modifier`**: Returns the modifier a combat curse puts on its target's Resistance roll (negative makes it harder to resist), 0 for a spell with none.
- <a id="combat_cost_multiplier"></a>**`Combat_Cost_Multiplier`**: Returns the multiplier, in tenths, on player's combat casting cost by the combat's distance from their fortress: 5 there, 10 to 30 farther (30 on the other plane; Channeler counts as near), 1 for the neutral player 5.
- <a id="pick_earth_to_mud_target"></a>**`Pick_Earth_To_Mud_Target`**: The computer's target for player's Earth to Mud: the combat square with the most enemy and fewest own units within 2 squares, nearer counting more, counting only units not Flying, Teleporting, Merging or Non Corporeal.
- <a id="pick_disrupt_target"></a>**`Pick_Disrupt_Target`**: The computer's target for player's Disrupt, when player attacks a walled city: meant as the first standing city wall square of five, stored in *target_x, *target_y with 99 returned; else returns -1.
- <a id="pick_cracks_call_target"></a>**`Pick_Cracks_Call_Target`**: The computer's target for player's Cracks Call: returns the visible enemy battle unit, not Flying, Merging or Non Corporeal, with the best Battle_Unit_Rating (meant +30 on a standing wall), its square in *target_x, target_y; else Pick_Disrupt_Target's wall square, returning 99; else -1.
- <a id="unused_pick_unit_to_heal"></a>**`Unused_Pick_Unit_To_Heal`**: Picks player's live battle unit of cost 200 or more with the best Battle_Unit_Rating, the more so the more it is wounded, else -1.
- <a id="pick_recall_hero_target"></a>**`Pick_Recall_Hero_Target`**: The computer's target for player's Recall Hero: none (-1) when fighting at player's fortress, else player's live hero with the best Battle_Unit_Rating, the more so the more it is wounded, else -1.

## S858B0.C

- <a id="set_spell_target_cursor"></a>**`Set_Spell_Target_Cursor`**: While the human player aims a combat spell: sets the cursor over the whole screen for the square under the pointer, by spell_target_mode, the animated target cursor (9-13) where the spell may be aimed and 3 where not.
- <a id="draw_combat_spell_target_screen"></a>**`Draw_Combat_Spell_Target_Screen`**: Redraws the combat screen while a combat spell's target is picked: the battlefield, the prompt box (CMBTFX 28) at the panel's right with message_buffer in it, and the target cursor.
- <a id="select_combat_spell_target"></a>**`Select_Combat_Spell_Target`**: The human player aims a combat spell on the battlefield, warned of each target it may not take; returns the target battle unit, 99 for a square with no unit or 999 if cancelled, and the square in *square_x, *square_y.
- <a id="animate_ranged_attack"></a>**`Animate_Ranged_Attack`**: Animates battle unit attacker's ranged attack on target, or on the city wall on square (x, y) when target is 99: turns the shooter, plays its missiles' flight and sound, and shows the target's hit with target_damage, the damage it takes.
- <a id="animate_melee_attack"></a>**`Animate_Melee_Attack`**: Animates battle unit attacker's melee attack on target, or on the city wall on square (x, y) when target is 99: the two face and strike each other, with the attack sound, showing attacker_damage and target_damage, the damage each takes.
- <a id="roll_spell_damage"></a>**`Roll_Spell_Damage`**: Rolls a damage spell's hits on battle unit unit, as Fire Bolt, Fireball or Warp Lightning deal them, into new_damage[0] (the other kinds 0); strength, when above 0, replaces the spell's own.
- <a id="apply_battle_unit_damage"></a>**`Apply_Battle_Unit_Damage`**: Deals damage to a battle unit in play: new_damage[3] by kind (0 normal, 1 raising undead, 2 irreversible) is added to its tallies and kills whole figures.
- <a id="target_hidden_from_attacker"></a>**`Target_Hidden_From_Attacker`**: Whether an attacker can see its target to shoot at it: 0 it can, 1 the target is invisible (Invisibility, unless the attacker has True Sight or Illusions Immunity), 2 the target stands behind a Wall of Darkness, seen from outside without True Sight.
- <a id="deploy_battle_units"></a>**`Deploy_Battle_Units`**: Sets out a side's battle units at the start of a combat, facing the enemy: those without a ranged attack first, in the columns nearest the enemy, then those with one behind them.
- <a id="use_summon_demons"></a>**`Use_Summon_Demons`**: A battle unit uses its Summon Demons ability: one use fewer left, and a Demon for its owner appears on a random empty square of a 3x3 block on its side's half, next to the middle.
- <a id="city_walls_allow_melee"></a>**`City_Walls_Allow_Melee`**: Returns 1 if an attacker may melee a target next to it, 0 if the City Walls stand between them: the target inside on a standing wall section other than the gate (8,12), the attacker outside and not flying, teleporting, merging or non corporeal.
- <a id="apply_mana_leak"></a>**`Apply_Mana_Leak`**: Mana Leak at the start of a combat turn: each unit in play on the side it was cast against loses 5 mana and one shot of a magical ranged attack (losing that attack with no shots and under 3 mana left), and that side's wizard loses 5 mana; 0x29A stands for both sides.
- <a id="draw_combat_message"></a>**`Draw_Combat_Message`**: Draws message_buffer, wrapped to 150 pixels, in a box at the top of the combat screen, as auto combat shows a spell's fizzling (Draw_Spell_Cast_Message draws its one-line message alike).
- <a id="draw_spell_cast_message"></a>**`Draw_Spell_Cast_Message`**: Draws the "<caster> has cast <spell>" message in a box at the top of the combat screen, while a spell is shown; caster is a battle unit, or 20 + the casting wizard, and spell 0 is "summon demon".
- <a id="get_free_figure_pictures_idx"></a>**`Get_Free_Figure_Pictures_Idx`**: Returns the first of the 18 figure picture sets that no battle unit in play is using.
- <a id="get_combat_winner"></a>**`Get_Combat_Winner`**: Returns the side that has won the combat, the other having no units left in play (a unit Confusion has turned to the enemy counts for the enemy), or -1 while both still fight.

## S886A0.C

- <a id="ai_set_battle_unit_orders"></a>**`AI_Set_Battle_Unit_Orders`**: Gives each of a player's live battle units its combat order: 0x64 without a ranged attack, 0x65 with one, then by the odds (Rate_Combat_Odds) and how the sides' caster mana and Range compare, some 0x64 units 0x67 and some 0x65 units 0x66.
- <a id="ai_carry_out_battle_unit_order"></a>**`AI_Carry_Out_Battle_Unit_Order`**: Carries out a computer battle unit's order: moves to and/or attacks its target while its moves last, retargeting when the target falls, or casts its spell; then it is Done or out of moves.
- <a id="sort_battle_units_by_moves"></a>**`Sort_Battle_Units_By_Moves`**: Insertion-sorts count battle unit indices in list by the units' moves left, fewest first.
- <a id="find_battle_unit_destination"></a>**`Find_Battle_Unit_Destination`**: Finds the square a computer battle unit would reach this turn heading for its target, around other units and vortexes, in *dest_x, *dest_y (AI_Take_Combat_Turn's front square); a unit ordered 0x65 or 0x67 gives its own square and returns 0, else no value.
- <a id="ai_take_combat_turn"></a>**`AI_Take_Combat_Turn`**: Plays a side's combat turn for the computer (also the human's side in Auto combat): decides whether to hold its walls, gives orders, then targets and acts with each unit able to, and then once more with its heroes.
- <a id="ai_set_battle_unit_target"></a>**`AI_Set_Battle_Unit_Target`**: Gives a computer battle unit its order and target_idx: AI_Pick_Battle_Unit_Target's pick, in melee when its ranged attack finds none, then a nearer enemy or an earlier ally's target of the same unit type and Defense. no_cast 1: its cast has just come to nothing (Cast_Combat_Spell), so no order 0x6C to cast again.
- <a id="ai_pick_battle_unit_target"></a>**`AI_Pick_Battle_Unit_Target`**: Picks a computer battle unit's order and its target: Summon Demons, a Doombolt, Fire Ball, Healing or Web Spell, its hero's item spell or a cast (*order 0x6D, 0x68-0x6C, 0x6E), else the enemy AI_Rate_Attack_Target rates best for a ranged (ranged 1) or melee attack (*order 0). *order 0x14D on entry: no cast (0x6C).
- <a id="ai_move_battle_unit"></a>**`AI_Move_Battle_Unit`**: Moves a computer battle unit toward combat square (x, y) or battle unit target, attacking it if it gets there (AI_Move_Battle_Unit_Along_Path).
- <a id="ai_move_battle_unit_along_path"></a>**`AI_Move_Battle_Unit_Along_Path`**: Moves a computer battle unit square by square along its path to combat square (x, y) or battle unit target while its moves last, shown with sound and animation, and attacks the target when it gets next to it.

## S8B3D0.C

- <a id="load_new_item_screen"></a>**`Load_New_Item_Screen`**: Loads the new-item screen of Enchant Item and Create Artifact: its buffers, the ITEMPOW.LBX item powers, its background (kept on page 2 for redraws) and its SPELLSCR.LBX pictures.
- <a id="draw_new_item_screen"></a>**`Draw_New_Item_Screen`**: Draws the new-item screen of Enchant Item and Create Artifact: the listed item powers in three columns, the chosen ones lit (Spell Charges as the spell and its charges), the cost less the caster's reduction, and the item's picture.
- <a id="get_item_type_name"></a>**`Get_Item_Type_Name`**: Returns the name of item_list[item_idx]'s item type; a Misc item's is its kind, which its picture shows.
- <a id="make_new_item_name"></a>**`Make_New_Item_Name`**: Makes the name of the item being made, item_list[item_idx], from its type and chosen item powers, as "+2 Sword of Flight" or "Staff of Fireball x3", and returns it.
- <a id="calc_item_cost"></a>**`Calc_Item_Cost`**: Returns the mana cost of the item being made, item_list[item_idx], from the item type and the chosen item powers; spell charges (power 0x41) cost 20 times the spell's cost per charge.
- <a id="list_known_embeddable_spells"></a>**`List_Known_Embeddable_Spells`**: Lists into known_embeddable_spells, counting them in g_C926, the spells the human wizard knows that may be embedded in an item as charges: those whose eligibility is neither 1 nor 5.
- <a id="add_new_item_controls"></a>**`Add_New_Item_Controls`**: Sets up the new-item screen's controls: the name field, the ten item type buttons (the chosen type's lit), Done, the picture arrows and a click area per listed item power.
- <a id="run_new_item_screen"></a>**`Run_New_Item_Screen`**: Runs the new-item screen of Enchant Item (artifact 0: powers of at most 200 mana) or Create Artifact (1) into item_list[0x89], listing the powers player's spell books allow; returns the item's cost less the human wizard's reduction, 0 for one without powers.
- <a id="store_new_item"></a>**`Store_New_Item`**: Writes the item being made into item_list[item_idx]: its name from message_buffer, picture, type and slot, cost, the bonuses and other chosen item powers; its embedded spell and charges are kept.
- <a id="list_available_item_powers"></a>**`List_Available_Item_Powers`**: Lists into listed_item_powers, by column, the item powers the item type (item_type_bit) allows that cost at most max_power_cost mana: the bonuses (powers below 0x21) in columns 0 and 1, a -1 gap between groups and a new column past 16 rows; then in column 2 the other powers for which the player has enough spell books of the power's realm.
- <a id="draw_spell_charges_screen"></a>**`Draw_Spell_Charges_Screen`**: Draws, over the new-item screen, the spell book of spells to embed as Spell Charges: its title and page arrows, a page of 28 of known_embeddable_spells in two columns, the chosen one lit, and once one is chosen the Charges label in the other column.
- <a id="choose_spell_charges"></a>**`Choose_Spell_Charges`**: Runs the Spell Charges spell book of the new-item screen: the player picks a spell to embed, then 1-4 charges into item_list[0x89].charges; returns the spell_data number, or 0 if done without one.
- <a id="add_premade_or_random_item"></a>**`Add_Premade_Or_Random_Item`**: Adds to the item list premade item premade_item, marking it given out, or with -1 the item Build_Random_Item built in the scratch record item_list[0x88]; returns the new item's index, or -1.
- <a id="add_new_item"></a>**`Add_New_Item`**: Copies item item_idx (one of the scratch records past 131) into the first unused item_list record of 0-131; returns the new item's index, or -1 if none is free.
- <a id="build_random_item"></a>**`Build_Random_Item`**: Builds a random item in the scratch record item_list[0x88]: a random item type and picture, then random bonuses of different groups until it has its most powers, costs over budget mana (0: 800 to 1700) or 50 tries have passed.
- <a id="create_random_item"></a>**`Create_Random_Item`**: Adds a random item to the item list: a premade one not yet given out, within spell_books (by realm), costing half of budget to budget (0: any), mode 1 no artifact, mode 2 an artifact (as Enchant Item and Create Artifact); else after 50 tries one Build_Random_Item builds.

## S8DBD0.C

Battle unit stats: loading a battle unit from a unit and calculating its stats from its unit type, level, hero abilities and items, weapons, unit enchantments and the combat's effects.

- <a id="apply_hero_items"></a>**`Apply_Hero_Items`**: Adds the items of unit_idx's hero (from its wizard's hero slots) to the battle unit: their stat bonuses, attack powers and enchantments; returns those enchantments, 0 if not a hero.
- <a id="apply_item_enchantments"></a>**`Apply_Item_Enchantments`**: Adds the unit enchantments that the item's powers give (Holy Avenger as Bless) to the battle unit's item_enchantments.
- <a id="apply_item_attack_powers"></a>**`Apply_Item_Attack_Powers`**: Adds the attack flags that the item's powers give (Vampiric, Lightning, Destruction, Chaos, Death, Power Drain, Holy Avenger, Phantasmal, Stoning) to *attack_flags.
- <a id="unit_hit_points"></a>**`Unit_Hit_Points`**: Returns the hit points per figure of unit_list[unit_idx]: its unit type's, raised by Heroism, Black Channels, Lionheart, its level, Constitution and its wizard's Charm of Life (+1/4, at least 1).
- <a id="battle_unit_hit_points"></a>**`Battle_Unit_Hit_Points`**: As Unit_Hit_Points for a battle unit, also counting its combat and item enchantments, Crusade (+1 level for a normal unit) and its extra hit points; adds those and the enchantments' to hit_points_bonus.
- <a id="load_battle_unit"></a>**`Load_Battle_Unit`**: Loads the battle unit for unit_list[unit_idx]: its unit type's stats, cleared combat state, its stats (Calculate_Battle_Unit_Stats), the figures its damage leaves, and the charges of its hero's first item.
- <a id="calculate_battle_unit_stats"></a>**`Calculate_Battle_Unit_Stats`**: Calculates the battle unit's stats afresh from its unit type: Caster, level, Lucky, hero abilities and items, weapon quality, Chaos Surge, Holy Arms, unit enchantments, movement and hit points.
- <a id="apply_unit_enchantments"></a>**`Apply_Unit_Enchantments`**: Applies unit enchantments (Water Walking, True Sight, Black Channels, Stone and Iron Skin, Flame Blade, Berserk, ...) and mutations (undead, the Chaos Channels gifts) to the battle unit's stats.
- <a id="apply_level_bonuses"></a>**`Apply_Level_Bonuses`**: Raises the battle unit's stats by the experience level of unit_list[unit_idx] (at least Elite under Heroism), on the heroes' table or the normal units'.
- <a id="apply_hero_abilities"></a>**`Apply_Hero_Abilities`**: Applies the hero abilities of unit_list[unit_idx] to the battle unit: Noble (or a Famous wizard) clears its upkeep; Agility, Blademaster, Might, Arcane Power and Caster by level; Lucky.
- <a id="apply_combat_effects"></a>**`Apply_Combat_Effects`**: Applies what the combat adds to the battle unit's stats: a node's aura, Leadership, Holy Bonus, Resistance To All, combat enchantments, curses and the enchantments cast in combat (Apply_Unit_Enchantments).
- <a id="unused_unit_enchanted_by_spell"></a>**`Unused_Unit_Enchanted_By_Spell`**: Returns 1 if unit_list[unit_idx], with its hero items (loaded into battle_unit by Load_Battle_Unit), already has the unit enchantment that spell_data[spell] gives, else 0.

## S90C20.C

- <a id="list_wizard_spells"></a>**`List_Wizard_Spells`**: Appends to list[g_C926++] the human wizard's spells for a spell book, by mode: 0 the known ones that may be cast overland, 1 the known ones that may be cast in combat, 2 every known one and, negated, every learnable one.
- <a id="list_realm_combat_spells"></a>**`List_Realm_Combat_Spells`**: Appends to list[g_C926++] every spell of the realm that may be cast in combat: a casting creature's spells.
- <a id="count_spell_book_groups"></a>**`Count_Spell_Book_Groups`**: Counts the g_C926 spells of spell_list into num_summoning_or_arcane.. by their section when spell_book_ordering is 1, else by their realm.
- <a id="build_overland_spell_book"></a>**`Build_Overland_Spell_Book`**: Builds the human wizard's overland spell book: its research per realm, mana income and casting_limit, and the pages of the List_Wizard_Spells list of mode, spells_per_page to a page: the casting book (mode 0, 6 to a page), or the Apprentice and research book (mode 2, 4 to a page), which ends with the "Research" and "Spells" pages of the research candidates.
- <a id="unused_turns_to_cast_spell"></a>**`Unused_Turns_To_Cast_Spell`**: Returns how many turns the player needs to cast the spell overland: its casting cost over the mana it may spend a turn (its skill, but at most its mana plus mana income), rounded down; 999 if it may spend none.
- <a id="build_combat_spell_book"></a>**`Build_Combat_Spell_Book`**: Builds the combat spell book of caster (a battle unit below 20, else player caster - 20), 6 spells to a page: a creature's realm spells, or the wizard's with a hero's own and its item's; returns 1 if it can cast any now.
- <a id="draw_overland_spell_book_page"></a>**`Draw_Overland_Spell_Book_Page`**: Draws a page of the overland spell book into bitmap: for each of its spells the name, the casting cost in MP (left to pay for the spell being cast) and a bar of the turns it takes, "Instant" (or "Special") if castable now.
- <a id="draw_combat_spell_book_page"></a>**`Draw_Combat_Spell_Book_Page`**: Draws a page of the combat spell book of caster (a battle unit below 20, else player caster - 20) into bitmap: for each spell its name, its cost in MP ("Item" for an item's charges) and a bar of how often it may be cast now, none (and a greyed name) where it cannot.
- <a id="draw_overland_spell_book"></a>**`Draw_Overland_Spell_Book`**: Draws at (x, y) the open overland spell book: its page-turn corners and its two current pages, drawn by Draw_Overland_Spell_Book_Page in a scratch bitmap, with their titles; the spell being cast's colour pulses.
- <a id="draw_combat_spell_book"></a>**`Draw_Combat_Spell_Book`**: Draws at (x, y) the open combat spell book of caster (a battle unit below 20, else player caster - 20): its page-turn corners and its two current pages, drawn by Draw_Combat_Spell_Book_Page in work_picture_buf1, with their titles.
- <a id="animate_casting_book_page_turn"></a>**`Animate_Casting_Book_Page_Turn`**: Animates, in four frames of the "book" animation, the spell book's leaf turning forward (forward 1) or back from cur_spell_book_page, the overland book (combat 0) or the combat book of caster.
- <a id="add_spell_book_pages"></a>**`Add_Spell_Book_Pages`**: Adds spell book pages holding the count spells of spell_list in group, a section (spell_book_ordering 1) or realm, or any (-1), spells_per_page to a page; the first page and each later left-hand page get title.
- <a id="build_spell_book_pages"></a>**`Build_Spell_Book_Pages`**: Lays spell_list out into spell_book_pages, spells_per_page to a page: the pages of each nonempty section (spell_book_ordering 1) or realm in the book's order, then an empty page if needed to make the count even.

## S932C0.C

- <a id="animate_spell_book_page_turn"></a>**`Animate_Spell_Book_Page_Turn`**: Animates, in four frames of the "book" animation, the spell book's leaf turning from cur_spell_book_page: forward a pair (direction 1), back a pair (0), or on to the research pages at research_spell_book_page (0x29A).
- <a id="draw_spell_book_screen"></a>**`Draw_Spell_Book_Screen`**: Draws the spell book screen's open pair of pages from cur_spell_book_page, with the page arrows when browsing (spell_book_mode 2) and "Choose a new spell to research" when choosing research (0), cycling the spell being researched's colour; also the screen's redraw routine.
- <a id="draw_wizlab_frame"></a>**`Draw_Wizlab_Frame`**: Draws one frame of the Wizlab scene that opens a newly learned spell: the lab, Wizlab pictures 20 and 21, the wizard's portrait held at its first frame and the animated familiar.
- <a id="blank_screen"></a>**`Blank_Screen`**: Blanks the whole 320x200 screen to black (color 0); the redraw routine while a newly learned spell is announced.
- <a id="load_wizlab_pictures"></a>**`Load_Wizlab_Pictures`**: Loads the Wizlab scene of a newly learned spell: takes the palette from the player's wizard's portrait, draws the lab (picture 19) onto page 2, then loads pictures 20 and 21, the familiar of the wizard's primary realm and the portrait for Draw_Wizlab_Frame.
- <a id="show_learned_spell"></a>**`Show_Learned_Spell`**: Shows the player a newly learned spell: with spell animations on, the Wizlab scene, then the spell appearing with a sparkle on its page of the spell book and, if it was the spell being researched, the pages turned on to the research pages; else the "You have mastered the spell of" notice.
- <a id="draw_learned_spell_frame"></a>**`Draw_Learned_Spell_Frame`**: Draws frame anim_frame of a newly learned spell appearing in the spell book: its entry, drawn in work_picture_buf1, gives way from the middle to the page's own entry (row g_C926 of the page on side spell_book_mode) over frames 22-27, under the SPECFX sparkle of frames 16-28.
- <a id="load_spell_descriptions"></a>**`Load_Spell_Descriptions`**: Loads the spells' descriptions from DESC.LBX into spell_descriptions: rows 0-7 for the open pair of pages, rows 8-15 for the pair starting at turn_to_page; rows without a spell are left empty.
- <a id="run_apprentice_screen"></a>**`Run_Apprentice_Screen`**: Runs the Apprentice advisor: the player's whole spell book, known and learnable spells and the research pages, opened at the research pages, its pages turned with the corner arrows until a click below them or Esc; each known spell and research choice shown has its help.
- <a id="draw_spell_book_page"></a>**`Draw_Spell_Book_Page`**: Draws spell book page `page` into bitmap: each spell's name (highlighted if being researched, in other font styles if only learnable), its casting cost and turns, or on the research pages its research cost and turns, and its description, then the page's title, centred for a left page (left_page 1) or a right one.
- <a id="choose_research_spell"></a>**`Choose_Research_Spell`**: Has the player choose the next spell to research on the spell book's research pages ("Choose a new spell to research"), making it researching_spell.
- <a id="replace_known_research_spell"></a>**`Replace_Known_Research_Spell`**: Has the player choose new research when the spell being researched has become known (as treasure or in diplomacy), and sets its research cost. faded 1: called with the screen faded out, so it first fades in on a black screen and afterwards fades back out to black.

## S957C0.C

The end of a turn, and recomputing the cities' economy and farmers.

- <a id="process_end_of_turn"></a>**`Process_End_Of_Turn`**: Ends the overland turn: the computer wizards move, then income, research, events, upkeep, city growth, diplomacy and healing, and gold and mana are capped at 30000; under Time Stop the economy, cities and diplomacy stand still.
- <a id="update_all_cities"></a>**`Update_All_Cities`**: Recomputes every city's economy, raises its farmers to the fewest that feed it, then lowers them to leave room for its rebels (City_Rebels; its count is not kept).
- <a id="unused_update_wizard_cities"></a>**`Unused_Update_Wizard_Cities`**: As Update_All_Cities, for the cities of one wizard only.

## S95BA0.C

- <a id="update_city_economy"></a>**`Update_City_Economy`**: Recomputes a city's food, production, gold, building maintenance, research and power; a computer wizard's city (not the human's, 0, or the neutrals', 5) has each scaled by difficulty.
- <a id="compute_wizards_power"></a>**`Compute_Wizards_Power`**: Sets every wizard's power for the turn: each node's power (a Warp Node's -5), by the magic setting, conjunctions, masteries and Node Mastery, scaled by difficulty for the computer wizards, plus its cities' power and its volcanoes; 0 under Mana Short or while banished.
- <a id="unit_gold_upkeep"></a>**`Unit_Gold_Upkeep`**: A unit's gold upkeep per turn: its unit type's, for a normal unit or a hero (types up to 0x22) other than a Noble one or the Chosen (0x22); none for a fantastic or undead unit.
- <a id="army_gold_upkeep"></a>**`Army_Gold_Upkeep`**: A wizard's gold upkeep for its units, less its fame (Wizard_Fame), at least 0.
- <a id="army_food_upkeep"></a>**`Army_Food_Upkeep`**: A wizard's food upkeep: one per normal unit (type over 0x22, not fantastic) that is not undead.
- <a id="all_armies_food_upkeep"></a>**`All_Armies_Food_Upkeep`**: Army_Food_Upkeep's food upkeep for every wizard at once, into upkeep[0..5] by owner.
- <a id="wizard_net_income"></a>**`Wizard_Net_Income`**: A wizard's net gold, food and mana per turn: its cities' gold less maintenance, Noble heroes' 10 each and half the surplus food, less the units' gold upkeep; its cities' food surplus less the units' food; Mana_Research_Skill_Income's mana less mana upkeep.
- <a id="total_mana_upkeep"></a>**`Total_Mana_Upkeep`**: A wizard's mana upkeep: its units' (Unit_Mana_Upkeep), its city spells' and its global enchantments', halved by Channeler.
- <a id="unit_mana_upkeep"></a>**`Unit_Mana_Upkeep`**: A unit's mana upkeep per turn: its unit type's for a fantastic unit (half again if undead) or the Chosen (0x22), cut to 3/4 (rounded up) by Conjurer, plus each of its enchantments'.
- <a id="city_spells_upkeep"></a>**`City_Spells_Upkeep`**: The mana upkeep of the city spells that player cast on city.
- <a id="enchantments_upkeep"></a>**`Enchantments_Upkeep`**: The mana upkeep of a wizard's global enchantments.
- <a id="unused_units_on_same_square"></a>**`Unused_Units_On_Same_Square`**: 1 if two units stand on the same square of the same plane, else 0; nothing calls it.
- <a id="remove_unit"></a>**`Remove_Unit`**: Takes a unit out of the game (owner and plane -1).
- <a id="unused_sort_bytes_descending"></a>**`Unused_Sort_Bytes_Descending`**: Sorts count signed bytes by insertion, largest first; nothing calls it.
- <a id="list_square_units"></a>**`List_Square_Units`**: Lists in units[] the unit_list indices of the units on square (x, y) of plane, skipping removed units (owner -1), and stores their number in *count; as List_Units_On_Plane_At.
- <a id="unused_sum_building_field"></a>**`Unused_Sum_Building_Field`**: Sums, over a wizard's cities, each building's state (1 built, 2 sold this turn) times its building_data f_28, whose meaning is unknown; nothing calls it.
- <a id="distribute_power"></a>**`Distribute_Power`**: Splits a wizard's power into mana, skill and research by its power distribution (rounded; with no research share the rest goes to skill, or to mana if skill has none), adds Mana Focusing's quarter to mana, and its cities' research and Sage heroes' to research.
- <a id="mana_research_skill_income"></a>**`Mana_Research_Skill_Income`**: A wizard's mana, research and skill per turn: Distribute_Power's shares at least 0, research raised by Spell_Research_Bonus's bonus for the spell being researched; all 0 while banished, casting Spell of Return.
- <a id="spell_research_bonus"></a>**`Spell_Research_Bonus`**: A wizard's research bonus, in percent, for a spell: Sage Master 25, Conjurer 25 for a summoning, its realm's Mastery 15 and 10 per spell book of the realm over 7, Runemaster 25 for an Arcane spell.
- <a id="wizard_fame"></a>**`Wizard_Fame`**: A wizard's fame: its own, plus its Legendary heroes' (3 or 4.5 per level) and 10 for Just Cause (global enchantment 18).
- <a id="first_empty_hero_slot"></a>**`First_Empty_Hero_Slot`**: The first of a wizard's six hero slots with no unit, or -1 if all are taken.
- <a id="city_building_maintenance"></a>**`City_Building_Maintenance`**: The gold maintenance per turn of a city's buildings, built (1) or replaced (0).
- <a id="calc_unit_level"></a>**`Calc_Unit_Level`**: Unit's experience level from its experience (capping that at Elite's, or Demi-God's for a hero), raised to level 3 (Elite) by Heroism (which ends there) and by one each for Warlord and Crusade; at most 8.
- <a id="calc_unit_base_level"></a>**`Calc_Unit_Base_Level`**: Unit's experience level from its experience alone, as Calc_Unit_Level without Heroism, Warlord and Crusade (capping the experience the same way); at most 8.
- <a id="move_unit_nearby_or_disband"></a>**`Move_Unit_Nearby_Or_Disband`**: Moves a unit that does not fit its square to a square nearby, or loses it; a lost unit of the human player (0) is logged in the End of Turn Summary as deserted to make room for new units.
- <a id="make_room_in_group"></a>**`Make_Room_In_Group`**: Makes room in a group grown past 9 units by a unit that has just arrived: the unit of least upkeep and level there is moved off or lost (Move_Unit_Nearby_Or_Disband), a neutral one (owner 5) removed.

## S97B30.C

- <a id="add_unit"></a>**`Add_Unit`**: Adds a unit of unit_type for the owner at square (x, y) of the plane as unit_list's last unit, its turn done; returns 1, or 0 if the unit limit is reached or a Settlers would empty a fortress city. home_city 0..1999 is the city that built it: its Fighters Guild, War College and Altar of Battle give experience, its Alchemists Guild and ores its weapon quality (the owner's Alchemy at least magic wea
- <a id="calculate_wizard_skill"></a>**`Calculate_Wizard_Skill`**: Returns the wizard's casting skill: the least n whose 2 + 4 + ... + 2n reaches its skill points, plus 10 for Archmage.
- <a id="calculate_spell_cost"></a>**`Calculate_Spell_Cost`**: Returns the wizard's casting cost for spell, in combat (in_combat 1) or overland (0): half again for Nature and Life spells under any wizard's Evil Omens, five times overland for eligibility 0, 2 and 3, less Spell_Cost_Reduction's percent.
- <a id="spell_cost_reduction"></a>**`Spell_Cost_Reduction`**: Returns the percent the wizard's spell books above 7 in spell's realm, its masteries and Artificer (item creation), Conjurer (summoning) and Runemaster (Arcane) take off its cost.
- <a id="count_wizard_heroes"></a>**`Count_Wizard_Heroes`**: Returns how many of its six hero places the wizard has filled.
- <a id="count_dead_heroes"></a>**`Count_Dead_Heroes`**: Returns how many of the wizard's 34 heroes are dead: hero_stats level negative, -20 being hired or gone.
- <a id="pick_random_hero"></a>**`Pick_Random_Hero`**: Picks a random hero the wizard can get (not hired or dead, Life/Death heroes only with such books, Fame enough unless any_fame): kind 0 any but the Chosen, 1 ordinary, 2 a champion.
- <a id="calculate_unit_movement"></a>**`Calculate_Unit_Movement`**: Returns the unit's movement in half moves: its type's, at least 3 moves with Flight and 2 with Chaos Channels' Demon Wings, a move more with Endurance, plus its hero items' movement; a ship's is half again if its owner alone has Wind Mastery, halved if more of the other wizards have it than its owner.
- <a id="unit_not_fantastic_or_undead"></a>**`Unit_Not_Fantastic_Or_Undead`**: Returns 1 if the unit is neither fantastic nor undead, as the unit enchantments for normal units only (spell type 15) and Call Chaos's Chaos Channels need (Black Channels takes undead too); else 0.
- <a id="power_cheat"></a>**`Power_Cheat`**: The PWR cheat of the magic screen: every wizard gets 10000 mana, gold and skill points, the skill they give, and every learnable spell; the human wizard loses its research choices and gets Detect Magic.
- <a id="unit_type_rating"></a>**`Unit_Type_Rating`**: Returns a unit type's combat rating, as the AI weighs a lair's guards: the Defense_Rating of all its figures' hit points, twice its Ranged_Attack_Rating (rocks, missiles, magic) and its Melee_Attack_Rating with any Thrown, Breath or Gaze (ranged attack type 100 and up).
- <a id="unit_rating"></a>**`Unit_Rating`**: Returns a unit's combat rating, as the AI weighs its armies: like Unit_Type_Rating, but from the unit as it stands (Load_Battle_Unit), less its damage; 0 for no unit.
- <a id="set_unit_type_upkeep_and_sounds"></a>**`Set_Unit_Type_Upkeep_And_Sounds`**: Sets the gold upkeep of the heroes and normal unit types (all before the first fantastic one, 0x9A) to cost / 50 rounded up, none for each race's Spearmen, and every unit type's sounds.
- <a id="remove_city_production_reports"></a>**`Remove_City_Production_Reports`**: Removes the production reports of city, which is leaving city_list (Remove_City), and renumbers those of the cities after it.

## S98F60.C

- <a id="roll_attack_hits"></a>**`Roll_Attack_Hits`**: Rolls one d10 per point of attack strength and returns the hits: a roll of 8 or more, less the To Hit bonus to_hit (each point +10%), hits, and a 10 always does.
- <a id="roll_defense_blocks"></a>**`Roll_Defense_Blocks`**: Rolls one d10 per point of defense and returns the hits blocked: a roll of 8 or more, less the To Block bonus to_block (each point +10%).
- <a id="roll_resist"></a>**`Roll_Resist`**: Battle unit battle_unit's Resist roll against an effect of realm realm (-1 none), its resistance changed by modifier: a d10 above the resistance fails, and the return is by how much, else 0.
- <a id="battle_unit_resistance"></a>**`Battle_Unit_Resistance`**: Battle unit battle_unit's resistance against a spell or effect of realm realm (-1 for one of no realm, such as poison), with Charmed, Magic Immunity, Righteousness, Elemental Armor or Resist Elements, Bless and Resist Magic added.
- <a id="attack_immunity_flags"></a>**`Attack_Immunity_Flags`**: The immunities (immunity_table bits) that guard against battle unit unit's attack: a ranged attack, Thrown, Breath or Gaze when attack_mode is above 0 (Roll_Attack_Damage's attack_mode), else its melee.
- <a id="roll_attack_exchange_damage"></a>**`Roll_Attack_Exchange_Damage`**: Rolls the damage of battle unit attacker's attack on defender, by kind as Roll_Attack_Damage gives it, into defender_damage[3] and attacker_damage[3] without dealing it: a ranged attack (ranged 1; -5 each when it cannot shoot), or Thrown or Breath, Gaze, First Strike, melee and counter attack, all but Gaze twice under Haste. real_attack 1 lets Life Steal heal, Wall of Fire burn and Fear be rolled.
- <a id="roll_attack_damage"></a>**`Roll_Attack_Damage`**: Rolls the damage that figures figures of battle unit attacker deal battle unit defender in one attack, with its touch, gaze and Immolation effects, into new_damage[3] by kind (0 normal, 1 raising undead, 2 irreversible). attack_mode is 0 melee, 1 Thrown, Breath or Gaze, 2 a ranged attack; counter_attack is 1 for the defender's counter attack; heal_attacker lets Life Steal heal.
- <a id="battle_unit_defense"></a>**`Battle_Unit_Defense`**: Battle unit unit's defense against an attack of ranged attack type attack_type (0 melee; a damage spell passes 0x26, a magical attack's), with the immunities that guard against it (Attack_Immunity_Flags's, or a spell's own), attack flags attack_flags and of realm realm: 0 against an illusion, at least 10 with Weapon Immunity, 50 when immune.
- <a id="attack_realm"></a>**`Attack_Realm`**: The realm (0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death, 5 Arcane, -1 none) of an attack of ranged attack type attack_type by battle unit unit; a melee attack (0) has its race's realm.
- <a id="calc_combat_bonuses"></a>**`Calc_Combat_Bonuses`**: Sets the combat's Darkness and True Light (combat_wide_enchantments 1-3) from Cloud of Shadow, Heavenly Light and Eternal Night, and each player's best Holy Bonus, Resistance To All (with Prayermaster, then plus Holy Bonus) and Leadership bonus among its battle units. terrain is Get_Combat_Terrain's code: at 1, a city in strategic combat, the defender's units get +3 defense.
- <a id="battle_unit_attack"></a>**`Battle_Unit_Attack`**: Battle unit attacker attacks battle unit target, or the city wall on square (x, y) when target is 99: shows it, deals the damage, pays the moves, mana or ammo, and lets a Wall Crusher break the wall it strikes.
- <a id="battle_unit_distance"></a>**`Battle_Unit_Distance`**: The distance in squares between battle units unit and other: the larger of |dx| and |dy|.
- <a id="ai_rate_attack_target"></a>**`AI_Rate_Attack_Target`**: The computer's rating of battle unit target as the target of a melee (ranged 0) or ranged (ranged 1) attack by battle unit unit: its strength less the target's defense, adjusted by the target's threat and state and by the walls; -200 for a flier it cannot reach, -20 to avoid.
- <a id="battle_unit_has_ranged_attack"></a>**`Battle_Unit_Has_Ranged_Attack`**: 1 when battle unit unit has a missile or magical ranged attack (type 1 to 99; Thrown, breath and gaze are 100 and up), else 0.
- <a id="count_feared_figures"></a>**`Count_Feared_Figures`**: The figures of battle unit target that battle unit unit's Fear stops from attacking in melee: when unit causes fear (Cause Fear Spell or Cloak of Fear) and target lacks Death Immunity, each of target's figures that fails a Resist roll against Death.

## S9BCE0.C

- <a id="settle_combat_results"></a>**`Settle_Combat_Results`**: Settles a combat won by winner (outcome is the combat report's heading): raises undead and zombies, captures, loots or razes the city, damages it, removes the dead units, putting their heroes' items in items (counted in num_items, at most 18), fixes the survivors' damage, gives experience and fame, and shows the human the combat report and the undead risen. num_items and items are an int * each, w
- <a id="find_undead_creator"></a>**`Find_Undead_Creator`**: Returns the unit type whose picture shows with "units rise from the dead": player's highest-upkeep non-hero unit with Life Steal or Create Undead, else 10 (with or without a hero's Vampiric item).
- <a id="draw_combat_report"></a>**`Draw_Combat_Report`**: Draws the combat report scroll, cut to report_view_height and closed by its bottom picture, and its Draw_Combat_Report_Text text: Show_Combat_Report's redraw routine.
- <a id="show_combat_report"></a>**`Show_Combat_Report`**: Shows the human player the combat report scroll until clicked or for 400 input polls; after the human conquers a city, the R key offers to raze it then, for its buildings' gold at a cost in fame.
- <a id="draw_combat_report_text"></a>**`Draw_Combat_Report_Text`**: Draws the combat report's text on the scroll: its heading, the city's fate, the fame gained or lost, the gold looted, the inhabitants killed and the destroyed buildings; returns its bottom y.
- <a id="get_city_loot_gold"></a>**`Get_City_Loot_Gold`**: Returns the gold looted from conquering or razing city: 1d10 per population of a neutral city, else its owner's gold times the city's share of all the owner's population.
- <a id="turn_city_into_ruins"></a>**`Turn_City_Into_Ruins`**: Monsters that took a city: half the time, unless it is its owner's fortress city or no lair record is free, they reduce it to Ruins and guard it, with the gold looted as its treasure.

## S9E4E0.C

- <a id="last_ranged_battle_unit_range"></a>**`Last_Ranged_Battle_Unit_Range`**: Returns the Range (ranged attack strength) of the player's last battle unit still in the combat that has a ranged attack, or 0 if none has.
- <a id="block_moves_through_city_walls"></a>**`Block_Moves_Through_City_Walls`**: Makes the city walls impassable in combat_move_costs for a battle unit about to move: always the standing corner sections, and square (6, 11) unless structure is 2 (a city without fortress); unless the unit flies, teleports, merges or is non corporeal, also the ring outside the standing walls if it is within them, else the standing wall squares (under Flying Fortress the whole ring or block, the g
- <a id="block_ring_around_city_walls"></a>**`Block_Ring_Around_City_Walls`**: Makes impassable in combat_move_costs the ring of squares round the city walls' block (rows 9 and 14, columns 4 and 9), keeping a unit within them from leaving.
- <a id="get_combat_terrain"></a>**`Get_Combat_Terrain`**: Returns the combat terrain of map square (x, y) on a plane, as combat_terrain holds it: 6 water, 1 a city in strategic combat, 2 a Sorcery, 3 a Nature, 4 a Chaos node, else 0.
- <a id="keep_units_aboard_ships"></a>**`Keep_Units_Aboard_Ships`**: On water, unless one of the player's battle units has Wind Walking or is a Floating Island, leaves out of the combat (status 3) the player's units that are not ships and neither fly nor swim, as they stay aboard ship; returns how many it left out.
- <a id="rate_combat_odds"></a>**`Rate_Combat_Odds`**: Rates a player's side in combat against the other by its units' Battle_Unit_Rating, from 0 (the enemy at least four times as strong) to 5 (the player at least four times as strong); 0 if the player's units have no Melee or Range, 5 if the enemy's have none.
- <a id="load_battle_unit_move_sound"></a>**`Load_Battle_Unit_Move_Sound`**: Loads a battle unit's movement sound into world_data_space and returns it: its unit type's sounds high nibble, 0 SOUNDFX entry 0x6A, 13 NEWSOUND entry 0, else that SOUNDFX entry.
- <a id="load_battle_unit_attack_sound"></a>**`Load_Battle_Unit_Attack_Sound`**: Loads a battle unit's attack sound into world_data_space and returns it: its unit type's sounds low nibble, 8 SOUNDFX entry 0x6A, else that CMBTSND entry.
- <a id="load_combat_spell_sound"></a>**`Load_Combat_Spell_Sound`**: Loads a combat spell's sound (SOUNDFX, or NEWSOUND for a negative entry) into spell_sound when Sound Effects are on, else sets spell_sound to -1 (none).
- <a id="apply_wall_of_fire_damage"></a>**`Apply_Wall_Of_Fire_Damage`**: Burns a battle unit with Wall of Fire as it moves or attacks from outside the city walls' block into it (its facing square within columns 5-8, rows 10-13), unless it flies, teleports or merges: spell 0x60's damage.
- <a id="start_battle_unit_hit_animation"></a>**`Start_Battle_Unit_Hit_Animation`**: Starts a battle unit's hit animation for the damage it takes: its figures hit are the damage in Hit Points per figure rounded up (at most its figures), its hit severity half the damage per figure (1-5 if hit).
- <a id="clear_figures_hit"></a>**`Clear_Figures_Hit`**: Clears a battle unit's figures hit and hit severity once its damage has been shown (Start_Battle_Unit_Hit_Animation sets them).
- <a id="battle_unit_within_city_walls"></a>**`Battle_Unit_Within_City_Walls`**: Returns 1 if a battle unit stands within the city walls' block (columns 5-8, rows 10-13), else 0.
- <a id="square_has_standing_city_wall"></a>**`Square_Has_Standing_City_Wall`**: Returns 1 if the city walls stand and combat square (x, y) is one of their sections, still standing (the block's ring, not its inner 2x2), else 0.
- <a id="battle_unit_is_combat_summon"></a>**`Battle_Unit_Is_Combat_Summon`**: Returns 1 if a battle unit is a combat summon, gone when killed: the unit of Fire Elemental, Earth Elemental, Phantom Beast, Phantom Warriors or Air Elemental, or a Demon (0xA9); else 0.
- <a id="calculate_battle_unit_movement"></a>**`Calculate_Battle_Unit_Movement`**: Returns a battle unit's movement for its combat turn in half moves: its type's and its items', changed by Wind Mastery, Flight, Chaos Channels and Endurance much as Calculate_Unit_Movement does (but in another order), doubled under Haste; 0 while it is caught in a Web.
- <a id="conquer_undefended_city"></a>**`Conquer_Undefended_City`**: Conquers city combat_target_idx, which has no units to defend it, without a combat: settles Raze City, fame and gold looted as Settle_Combat_Results does, lets neutral monsters turn it into ruins and leave the map, and shows the combat report to a human attacker or defender. units: the unit_list indexes of the count attacking units.
- <a id="computer_should_flee_combat"></a>**`Computer_Should_Flee_Combat`**: Returns 1 if the computer player should flee the combat: its side is far the weaker (Rate_Combat_Odds 0) and it has a hero there, or all its units there (aboard ship too) are Settlers or Engineers; else 0.
- <a id="computer_should_raze_city"></a>**`Computer_Should_Raze_City`**: Returns 1 if a computer wizard razes a city it has conquered, rolling a percent chance set by its personality, fewer than 3 battle units left and its units against the old owner's on the city's landmass; never a neutral city.
- <a id="ask_raze_city"></a>**`Ask_Raze_City`**: Asks the player whether to raze the city just conquered, showing the question in a box with Raze and No buttons until one is picked; returns 0 for Raze, 1 for No (or, playing without a mouse, Esc).
- <a id="draw_combat_confirm_box"></a>**`Draw_Combat_Confirm_Box`**: Draws Ask_Raze_City's combat confirmation box on the back page: its frame cut to the message's height, its bottom edge, and message_box_text in shadow and face colours.

## SA09B0.C

- <a id="draw_event_report_arrows"></a>**`Draw_Event_Report_Arrows`**: The event report's redraw routine: copies the shown page to the back page and draws the scroll's up arrow if the report can scroll up and its down arrow if it can scroll down.
- <a id="load_event_report_pictures"></a>**`Load_Event_Report_Pictures`**: Loads the event report's scroll and its up and down arrows from SCROLL.LBX into the screen space.
- <a id="run_chancellor_screen"></a>**`Run_Chancellor_Screen`**: The Chancellor (from_advisor 1) or the End of Turn Summary (0): warns of deserted and grown outposts, then unrolls the month's event report on a scroll (with the random events and "NO EVENTS THIS MONTH" only for the Chancellor); the summary returns 1 at once if it has nothing to report.
- <a id="draw_turn_event_report"></a>**`Draw_Turn_Event_Report`**: Draws the text of the turn's event report on the scroll, scrolled by report_scroll_y: the random events (only for the Chancellor, from_advisor; plague and population boom only in the human player's cities), then the units disbanded and killed, city growth and deaths, destroyed buildings and dissipated spells; for the Chancellor "NO EVENTS THIS MONTH" if there are none.

## SA1BD0.C

The offers on the HIRE screens: a merchant's magic item, a hero for hire, summoned or freed as a prisoner, and mercenaries; and a computer wizard's hiring of a hero.

- <a id="load_merchant_screen"></a>**`Load_Merchant_Screen`**: Loads the merchant's offer screen: saves the overland view behind it, loads its HIRE panel and button pictures, and allocates the buffers for the item's picture.
- <a id="draw_merchant_offer"></a>**`Draw_Merchant_Offer`**: Draws the merchant's offer: the HIRE panel, the item for sale with its picture, and the message naming it and its price in gold.
- <a id="show_merchant_offer"></a>**`Show_Merchant_Offer`**: Shows the merchant's offer of merchant_item at its cost in gold (halved if Charismatic): Buy pays and has the item placed on the hero items screen, Reject destroys it.
- <a id="load_hire_screen"></a>**`Load_Hire_Screen`**: Loads the hero or mercenary hire screen: its pictures and the unit view's buffers, and for a hero (unit types 0 to 34) its name from NAMES.LBX into hero_name, else the unit's figure.
- <a id="draw_hero_offer"></a>**`Draw_Hero_Offer`**: Draws the hero offer: the hero's unit view on the HIRE panel and its title (for hire with the price in gold, summoned hero or champion, or prisoner), and once accepted the Name Your Hero panel.
- <a id="show_hero_offer"></a>**`Show_Hero_Offer`**: Offers the human the hero unit_type for their hero_slot, as offer_type (0 for hire, 1 summoned, 2 prisoner, 3 summoned champion).
- <a id="draw_mercenary_offer"></a>**`Draw_Mercenary_Offer`**: Draws the mercenary offer: the unit's view on the HIRE panel and the title giving how many mercenaries are for hire and their price in gold.
- <a id="show_mercenary_offer"></a>**`Show_Mercenary_Offer`**: Offers the human count mercenaries of unit_type at level for price gold, showing one made for the view and removed again.
- <a id="ai_hire_hero"></a>**`AI_Hire_Hero`**: A computer wizard hires the hero unit_type into hero_slot at its cost (halved if Charismatic) if that leaves a tenth of their gold.

## SA2C70.C

- <a id="update_research_spells"></a>**`Update_Research_Spells`**: Fills the wizard's empty research choices with random spells it may research next (marking each status 3), or with Spell of Mastery once none is left; sorts them, and after the first turn has the wizard pick a spell to research if it has none.
- <a id="list_research_candidates"></a>**`List_Research_Candidates`**: Lists into list, counting them in g_C926, the learnable spells (status 1) the wizard may next pick to research: in each colour realm those of its lowest rarity that has any, and of the Arcane spells before Spell of Mastery those of the first group (0-2, 3-7, 8-11) that has any.
- <a id="random_treasure_spell"></a>**`Random_Treasure_Spell`**: Picks a lair's treasure spell of the rarity (1 Common .. 4 Very Rare) for the player: one not yet known, from a random realm of its spell books, trying the next rarities its books allow when none is left; returns the spell, or 0 if none is found.
- <a id="wizard_research_cost"></a>**`Wizard_Research_Cost`**: The research cost of the spell for the wizard: -1 if the wizard's spell books in its realm cannot hold it (one book only common and uncommon spells, two up to rare), 0 if already known, 10% less if it is among the research choices (status 3), half again more if unknown (status 0).
- <a id="list_exchange_spells"></a>**`List_Exchange_Spells`**: Lists into spells up to ten random spells, of realms both wizards have spell books in, that the other wizard knows and the wizard does not, costing the wizard at least min_cost to research; the spells to exchange in diplomacy or found in ruins.
- <a id="city_attack_spell_relations"></a>**`City_Attack_Spell_Relations`**: After the caster casts a spell on or near a city, lowers the city owner's relations toward the caster (diplomacy message 13) if it is a curse (Chaos Rift, Evil Presence, Cursed Lands, Pestilence, Famine) or a destructive spell (Earthquake, Call the Void, Corruption, Raise Volcano).
- <a id="enchantment_spell_relations"></a>**`Enchantment_Spell_Relations`**: Changes every other wizard's relations toward the caster for its Enchantment or its Spell of Mastery under way, by the spell's amount over divisor: 1 when cast or begun, then 10 a turn (2 for Spell of Mastery).
- <a id="sort_research_spells"></a>**`Sort_Research_Spells`**: Insertion-sorts the wizard's first count research choices by the turns each takes to learn: its research cost over the wizard's research per turn with the realm's bonus (the cost itself where that is 0).
- <a id="add_spell_book"></a>**`Add_Spell_Book`**: Gives the wizard one more spell book of the realm: makes random unknown spells of the realm learnable, by the books it held before, as many of each rarity as the table below gives; then refills its research choices.
- <a id="unused_learn_item_making_spells"></a>**`Unused_Learn_Item_Making_Spells`**: The wizard learns the two item-making spells, Enchant Item (0xCF) and Create Artifact (0xD3), without notice.
- <a id="take_fallen_wizard_spells"></a>**`Take_Fallen_Wizard_Spells`**: The wizard who took fallen_wizard's fortress learns up to two spells fallen_wizard knew and it did not; the human (player 0) is told what was found in the ruins.

## SA4010.C

- <a id="apply_cruel_unminding"></a>**`Apply_Cruel_Unminding`**: Cruel Unminding: destroys 1-10% (at least 1) of the wizard's casting skill for good, setting its skill points to just reach the lowered skill (Archmage's 10 aside); returns the skill lost.
- <a id="strike_group_with_spell"></a>**`Strike_Group_With_Spell`**: Strikes the whole group on unit's square with an overland damage spell at its own strength (Strike_Unit_With_Spell on each unit), then gives the slain heroes' items to their owner.
- <a id="strike_unit_with_spell"></a>**`Strike_Unit_With_Spell`**: Strikes an overland unit with a damage spell (for Fire Storm, Ice Storm, Call the Void, Chaos Rift and Meteor Storm) at strength (0: the spell's own); a unit with Regeneration takes no harm.
- <a id="apply_black_wind"></a>**`Apply_Black_Wind`**: Black Wind: each figure of each unit of the group at (x, y, plane) dies if it fails a Resist roll against the spell (at -1 for Black Wind); units left with no figures die, their heroes' items going to their owner.
- <a id="cast_call_the_void"></a>**`Cast_Call_The_Void`**: Casts Call the Void for player on an enemy city (the human picks it) that its defenses do not stop, shown where the human has explored.
- <a id="apply_call_the_void"></a>**`Apply_Call_The_Void`**: Call the Void (and the Meteor event) strikes a city: Corruption on half the land within 2 squares, the spell on its garrison, half its people beyond one and half its buildings lost, listed in destroyed_buildings for the report if it is the human player's.
- <a id="spell_passes_city_defenses"></a>**`Spell_Passes_City_Defenses`**: Whether caster's overland spell gets through city's defences: Consecration bars Death and Chaos, each Spell Ward its realm, and Nightshade (100 strength each) may dispel it.
- <a id="apply_chaos_channels"></a>**`Apply_Chaos_Channels`**: Gives an overland unit a random Chaos Channels mutation (for Chaos Channels, Call Chaos and Doom Mastery's new units): Demon Wings (not to a type that flies or sails), Fire Breath (only with no ranged attack, or a Thrown one of at most 3) or Demon Skin.
- <a id="cast_chaos_channels"></a>**`Cast_Chaos_Channels`**: Casts Chaos Channels for player on one of its units that is neither fantastic, undead nor already changed by Chaos Channels (the human picks it).
- <a id="cast_warp_node"></a>**`Cast_Warp_Node`**: Casts Warp Node for player on a node another wizard holds and that is not yet warped (the human picks it, warned off any other).
- <a id="cast_stasis"></a>**`Cast_Stasis`**: Casts Stasis for player on an enemy group (the human picks it), unless a city's defenses there stop it: each unit of the group is put in Stasis, its turn over.
- <a id="cast_natures_cures"></a>**`Cast_Natures_Cures`**: Casts Nature's Cures for player on one of its groups (the human picks it): heals every unit there but Death creatures and undead.
- <a id="cast_move_fortress"></a>**`Cast_Move_Fortress`**: Casts Move Fortress for player to one of its cities other than its capital (the human picks it): the fortress moves there, the summoning circle with it if it was at the fortress, and the wizard's capital race becomes the city's race.
- <a id="cast_earthquake"></a>**`Cast_Earthquake`**: Casts Earthquake for player on an enemy city (the human picks it), shown where the human may see it; the slain heroes' items go to the city's owner.
- <a id="apply_earthquake"></a>**`Apply_Earthquake`**: Earthquake strikes a city: each garrison unit that neither flies nor is Non-Corporeal dies on a 1-in-4 roll, its hero's items going into items[*item_count]; each building falls on a 15% roll, listed in destroyed_buildings for the report if the city is the human player's.
- <a id="apply_natures_wrath"></a>**`Apply_Natures_Wrath`**: Nature's Wrath strikes caster, who cast a Chaos or Death spell: after a shaking "Nature's Wrath strikes" message, each garrison unit of its cities that neither flies nor is Non-Corporeal dies on a 15% roll, its hero's items going back to caster, and each building falls on a 5% roll.

## SA66D0.C

- <a id="set_hero_item_slots"></a>**`Set_Hero_Item_Slots`**: Sets a hero's three item slots (1 sword, 2 bow, 3 sword or stave, 4 stave, 5 armor, 6 misc) from its unit type's slot kind: 1 bow, 2 sword or stave, 3 stave and two misc, else sword.
- <a id="cast_death_wish"></a>**`Cast_Death_Wish`**: Death Wish: every unit not the caster's and not fantastic must Resist (Death) or die, except in cities whose defenses stop the spell; a slain hero's items go back to its owner.
- <a id="cast_great_unsummoning"></a>**`Cast_Great_Unsummoning`**: Great Unsummoning: every fantastic unit, the caster's own too, without Spell Lock must Resist (Sorcery) at -3 or be unsummoned, except in cities whose defenses stop the spell.
- <a id="cast_black_wind"></a>**`Cast_Black_Wind`**: Black Wind: the caster picks an enemy group (the human player on the map, a computer wizard its strongest seen enemy group); unless a city there stops the spell, Apply_Black_Wind strikes the group there.
- <a id="apply_drain_power"></a>**`Apply_Drain_Power`**: Drain Power: the target wizard loses 10d20 mana, or all it has if that is less; returns the mana lost.
- <a id="cast_earth_lore"></a>**`Cast_Earth_Lore`**: Earth Lore: the human player picks a square, and the whole map view, on the plane picked, is explored after the spell's animation.
- <a id="cast_spell_binding"></a>**`Cast_Spell_Binding`**: Spell Binding: the human player picks on the Disjunction screen; a computer wizard takes a rival's global enchantment with a chance of mana spent / (Cost_Against_Dispel of it + mana spent).
- <a id="cast_change_terrain"></a>**`Cast_Change_Terrain`**: Change Terrain: a picked square that is no node changes: Desert, Forest, Hills or Swamp to Grasslands, Grasslands to Forest, a Volcano to a Mountain, a Mountain to Hills; shown with the spell's animation when the square is seen.
- <a id="cast_raise_volcano"></a>**`Cast_Raise_Volcano`**: Raise Volcano: a picked land square that is no Mountain, Hills, river or node becomes the caster's Volcano; a city there, unless its defenses stop the spell, loses each building on a 15% roll, and up to two cities within 2 squares count it against the caster's relations.
- <a id="cast_transmute"></a>**`Cast_Transmute`**: Transmute: turns a picked square's mineral into its pair, Mithril Ore and Silver Ore, Gold Ore and Iron Ore, Gems and Coal, either way.
- <a id="cast_corruption"></a>**`Cast_Corruption`**: Corruption: corrupts a picked land square that is no node and not corrupted yet, unless a city there stops the spell; up to two cities within 2 squares count it against the caster's relations.
- <a id="cast_word_of_recall"></a>**`Cast_Word_Of_Recall`**: Word of Recall: one of the caster's units, picked, is sent back to the caster's Summoning Circle.
- <a id="cast_enchant_road"></a>**`Cast_Enchant_Road`**: Enchant Road: every road within 2 squares of a picked square becomes an enchanted road.
- <a id="cast_spell_ward"></a>**`Cast_Spell_Ward`**: Spell Ward: the player picks one of their cities and a realm whose ward it lacks (the computer player as AI_Pick_Spell_Ward_Target), and the city gets that realm's ward.
- <a id="remove_holy_weapon_enchantments"></a>**`Remove_Holy_Weapon_Enchantments`**: Holy Arms: removes the Holy Weapon enchantment from every unit of the player, since Holy Arms now gives it to them all.
- <a id="apply_consecration"></a>**`Apply_Consecration`**: Consecration: ends the Chaos Rift, Evil Presence, Cursed Lands, Famine and Pestilence on the city and removes Corruption from the 5x5 squares around it; cast and again every turn.
- <a id="apply_subversion"></a>**`Apply_Subversion`**: Subversion: every computer wizard but the target that has met it (the caster too, when a computer wizard casts it) drops its Relations with the target by 25 (to Hate, -100, at worst), both sides alike, and any peace treaty between them ends.
- <a id="cast_nature_awareness"></a>**`Cast_Nature_Awareness`**: Nature Awareness just cast by player: for the human player, explores both planes, has every wizard meet every other and works out contacts and sight anew; for a computer wizard, nothing.

## SA90F0.C

- <a id="apply_disenchant_area"></a>**`Apply_Disenchant_Area`**: Disenchant Area in combat: rolls against strength to dispel the enemy's combat-wide enchantments, other wizards' Magic Vortexes and city spells here, and Warp Node on the caster's node here, then dispels at every unit's square. caster is a battle_units index, or 20 + the wizard's index.
- <a id="apply_dispel_magic"></a>**`Apply_Dispel_Magic`**: Dispel Magic at combat square (x, y): rolls against strength to dispel the Magic Vortexes there, the enchantments, Haste and Confusion's change of sides on enemy units, and every curse on the caster's own. caster is a battle_units index, or 20 + the wizard's index; *notices counts the spells announced.
- <a id="apply_cracks_call"></a>**`Apply_Cracks_Call`**: Cracks Call at combat square (x, y): each unit there that is neither Flying nor Non Corporeal has a 1-in-4 chance of being destroyed by 200 irreversible damage, and a standing city wall there breaks.
- <a id="cast_spell_on_all_units"></a>**`Cast_Spell_On_All_Units`**: Casts a combat spell that strikes every enemy unit in play (Flame Strike, Holy Word, Death Spell; Call Chaos goes to Cast_Call_Chaos) or heals every own unit (Mass Healing): each unit's animation starts a random 0-4 frames late and the effect is dealt halfway through. side is the casting wizard; caster is a battle unit or 20 + the wizard; animate 0 is meant to deal the effect unseen.
- <a id="apply_flame_strike"></a>**`Apply_Flame_Strike`**: Flame Strike's effect: every enemy unit in play without Wraith Form or Righteousness takes the spell's fire attack.
- <a id="apply_holy_word"></a>**`Apply_Holy_Word`**: Holy Word's effect: each figure of every enemy fantastic unit in play without Wraith Form or Spell Lock resists against Life at -2 (-7 if undead) or is destroyed by irreversible damage.
- <a id="apply_death_spell"></a>**`Apply_Death_Spell`**: Death Spell's effect: each figure of every enemy unit in play without Wraith Form or Death Immunity resists against Death at -2 or is killed by a figure's worth of damage.
- <a id="animate_combat_spell"></a>**`Animate_Combat_Spell`**: Shows a combat spell being cast at combat square (x, y): a bolt, lightning, Cracks Call or the spell's animation on the square; spells on every unit go to Cast_Spell_On_All_Units, which also deals them; combat-wide enchantments, Disenchant Area/True, and Raise Dead and Animate Dead (which Apply_Combat_Spell never passes here) flash the screen in their realm's colour. side is the casting wizard; ca
- <a id="apply_raise_dead"></a>**`Apply_Raise_Dead`**: Raise Dead's effect: brings back a fallen normal unit of the side, picked by the player in a list box (the computer takes the first), at the target square (x, y), or for the computer a random free square of the 3 by 3 on its side, with half its figures, or half its hit points if it has one figure. caster is the casting battle unit or 20 + the wizard.
- <a id="apply_animate_dead"></a>**`Apply_Animate_Dead`**: Animate Dead's effect: raises a fallen unit of either side, picked in a list box, as an undead unit of the side at full strength on a random free square of the 3 by 3 on its side. caster is the casting battle unit or 20 + the wizard.

## SAB9F0.C

- <a id="cast_summon_hero_or_champion"></a>**`Cast_Summon_Hero_Or_Champion`**: Casts Summon Hero (kind 1) or Summon Champion (kind 2) for player: a random hero of that kind for a free hero slot, offered to the human, joining a computer wizard.
- <a id="cast_incarnation"></a>**`Cast_Incarnation`**: Casts Incarnation for player: the Chosen (hero 34) for a free hero slot, offered to the human, joining a computer wizard.
- <a id="chaos_rift_strike_city"></a>**`Chaos_Rift_Strike_City`**: Chaos Rift's effect each turn on the city: up to 5 strength-8 Lightning Bolts at random units of its garrison, and a 5% chance for each building to be destroyed; the human is told of the losses.
- <a id="meteor_storm_strike"></a>**`Meteor_Storm_Strike`**: Meteor Storm's effect each turn for the casting player: a 1% chance for each building of every city not theirs to be destroyed, and a strike on every unit outside a city, the caster's too.
- <a id="stream_of_life_heal_garrison"></a>**`Stream_Of_Life_Heal_Garrison`**: Stream of Life's turn effect: fully heals every unit in the city's garrison, except Death fantastic units (race 20) and undead units.
- <a id="add_hero"></a>**`Add_Hero`**: Makes the hero of unit_type for the wizard player at their fortress, in hero_slot, with empty item slots, its NAMES.LBX name and its level; resurrected (Resurrection) brings back the level, and for the human the name and experience, it had when it died.
- <a id="cast_resurrection"></a>**`Cast_Resurrection`**: Casts Resurrection for player: brings back one of their dead heroes (the human picks one, at the summoning circle; a computer wizard gets the last in hero order, at its fortress).
- <a id="check_plane_shift"></a>**`Check_Plane_Shift`**: Whether Plane Shift may move the group on (x, y) of plane to the other plane: 0 if so; 1 if water there it cannot cross, 2 if enemy units stand there, 3 if more than 9 units would be together.
- <a id="capture_square_without_units"></a>**`Capture_Square_Without_Units`**: For Plane Shift's animation: draws the map with the units on (x, y) of plane moved to the other plane, copies that square's picture, without them, into spell_animation, then puts them back.
- <a id="cast_plane_shift"></a>**`Cast_Plane_Shift`**: Casts Plane Shift for player: moves the group on the picked square to the other plane, with its animation, unless Check_Plane_Shift bars it (then, if the human cast it, they see the group bounce back and a message).
- <a id="great_wasting_corrupt_land"></a>**`Great_Wasting_Corrupt_Land`**: Great Wasting's effect each turn: Corruption on 4 to 6 random land squares (up to 50 tries each) not yet corrupted and not within 2 squares of one of the casting wizard's own cities.
- <a id="gaias_blessing_restore_land"></a>**`Gaias_Blessing_Restore_Land`**: Gaia's Blessing's effect each turn on the squares within 2 of the city: each Desert turns to Grasslands and each Volcano to Hills with a 10% chance, and Corruption lifts with a 20% chance.
- <a id="armageddon_raise_volcanoes"></a>**`Armageddon_Raise_Volcanoes`**: Armageddon's effect each turn: raises 4 to 6 Volcanoes owned by the casting wizard on random land squares (up to 50 tries each) that are no Volcano, river or node and not within 2 squares of one of the wizard's own cities; then recounts the wizards' volcanoes.
- <a id="cast_floating_island"></a>**`Cast_Floating_Island`**: Casts Floating Island for player: makes the island on a water square that the human picks (not one held by another wizard's units or by 9 of their own) or the computer's picker gives.
- <a id="nightshade_dispel_city_spells"></a>**`Nightshade_Dispel_City_Spells`**: Nightshade's effect each turn: tries to dispel each city spell on the city cast by a wizard other than its owner, at strength 100 per Nightshade (counted in city_spells[0x5C - 0x43]).
- <a id="cast_lycanthropy"></a>**`Cast_Lycanthropy`**: Casts Lycanthropy for player: turns one of their normal units into Werewolves with no experience.
- <a id="cast_wall_of_stone"></a>**`Cast_Wall_Of_Stone`**: Casts Wall of Stone for player: builds City Walls in a city without them, shown in the city spell view when the human casts it, owns the city, or has explored its square with Enemy Spells on and Detect Magic in effect.
- <a id="cast_spell_of_return"></a>**`Cast_Spell_Of_Return`**: Casts the Spell of Return for a banished player: moves their fortress and summoning circle to one of their cities, whose race becomes their capital race.

## SAE020.C

- <a id="apply_warp_creature"></a>**`Apply_Warp_Creature`**: Gives the battle unit one of Warp Creature's three effects it does not yet have, at random: melee halved, defense halved or resistance 0 (the COMBAT_SPELL_WARP_ bits of its combat_spells).
- <a id="apply_wrack"></a>**`Apply_Wrack`**: Wrack's turn: each figure of player's foes in play, but for Wraith Form or Death Immunity, makes a Death Resist roll, with 1 added to its resistance, or takes 1 damage; Wrack's animation plays over each hit in turn.
- <a id="apply_call_lightning"></a>**`Apply_Call_Lightning`**: Call Lightning's turn: 3-5 bolts, each striking a random unit of player's foes in play without Wraith Form (giving up after 30 picks in a row strike none), with the bolt's animation and sound.
- <a id="apply_life_drain"></a>**`Apply_Life_Drain`**: Life Drain on a battle unit: a Death Resist roll, at -1 per 5 mana spent (strength) over the cost; the margin of failure goes in damage[1] (undead-raising) and heals the casting unit by as much, the excess as extra hit points, or, cast by a wizard (caster 20 + the wizard), adds three times it to the wizard's casting skill points.
- <a id="cast_wall_spell"></a>**`Cast_Wall_Spell`**: Raises the wall of Wall of Stone, Wall of Fire or Wall of Darkness (spell) around the city in combat, showing it rise with the message that caster (a battle unit or 20 + the wizard) cast it.
- <a id="show_spell_fizzle_message"></a>**`Show_Spell_Fizzle_Message`**: Tells that caster's (a battle unit, or 20 + the wizard) spell fizzled: by counter_spell of counter_player, or by the node's power for counter_player 5; a warning box, or under auto combat a message at the top of the combat screen for 30 frames.
- <a id="roll_spell_fizzle"></a>**`Roll_Spell_Fizzle`**: Rolls whether a combat spell of realm, cast by wizard with cost mana (extra mana included), fizzles against a counter of counter_strength (Counter Magic's, or a node's 50): 1 with chance counter_strength / (counter_strength + Cost_Against_Dispel of cost), else 0.
- <a id="animate_cracks_call"></a>**`Animate_Cracks_Call`**: Plays Cracks Call's animation in the ground of combat square (x, y), under the units, with the spell's sound and its cast message; caster is a battle unit or 20 + the casting wizard.
- <a id="animate_bolt_spell"></a>**`Animate_Bolt_Spell`**: Plays a Fireball, Fire Bolt, Ice Bolt or Doom Bolt (spell) flying onto combat square (x, y), with its sound and the message that caster (a battle unit or 20 + the wizard) cast it.
- <a id="animate_spell_on_square"></a>**`Animate_Spell_On_Square`**: Plays a combat spell's animation (spell_animation, big as Load_Spell_Animation returns it) over combat square (x, y), with its sound and the message that caster has cast spell.
- <a id="move_by_teleporting"></a>**`Move_By_Teleporting`**: Moves a battle unit to combat square (x, y) by Teleporting: with its sound, its figures fade out on the old square while they fade in on the new; its facing moves along with it.
- <a id="move_by_merging"></a>**`Move_By_Merging`**: Moves a battle unit to combat square (x, y) by Merging: with its sound, its figures sink fading into the old square, then rise fading in out of the new; its facing moves along with it.
- <a id="animate_unit_appearing"></a>**`Animate_Unit_Appearing`**: Plays a unit summoned, raised or animated in combat appearing on its combat square (x, y): the summoning animation and sound, the unit rising out of it facing the foe, and the message that caster (a battle unit or 20 + the wizard) cast spell (0: summoned a demon).
- <a id="animate_lightning_bolt"></a>**`Animate_Lightning_Bolt`**: Plays a lightning bolt striking combat square (x, y) from the top of the screen (Lightning Bolt, Call Lightning), with spell_sound and the message that caster (a battle unit or 20 + the wizard) cast Lightning Bolt; caster -1 (Call Lightning) shows none.
- <a id="add_vortex"></a>**`Add_Vortex`**: Adds a Magic Vortex of owner (the casting side's wizard) on combat square (x, y).
- <a id="set_vortex_move_cursor"></a>**`Set_Vortex_Move_Cursor`**: While the player moves Magic Vortex vortex: marks its square and sets the cursor over the whole screen, the move cursor (7) on a square next to it that it may move to, else 3.
- <a id="player_move_vortex"></a>**`Player_Move_Vortex`**: Lets the human player move their own Magic Vortex vortex one square more, unless in auto combat: waits until they click a square next to it on the map and moves it there.
- <a id="move_vortexes"></a>**`Move_Vortexes`**: At the start of a combat turn moves each Magic Vortex 3 squares, each to a random square next to it that is not by the one it just left, then lets the human player move their own one more.
- <a id="move_vortex"></a>**`Move_Vortex`**: Moves Magic Vortex vortex one square to (x, y): 5 damage to each unit there without Magic Immunity or Righteousness, a Lightning Bolt on a 1 in 3 to each unit next to it, and 5 to collateral_damage inside the city.
- <a id="cast_call_chaos"></a>**`Cast_Call_Chaos`**: Casts Call Chaos for caster (a battle unit or 20 + the wizard): a random effect on each unit of the caster's foes in play, each with its animation, starting a random 0-4 frames late, the effects dealt halfway through; animate 0 is meant to deal them unseen.
- <a id="apply_call_chaos"></a>**`Apply_Call_Chaos`**: Deals Call Chaos's effects to each unit in play that player does not own: effects[unit] is 0 none, 1 Healing, 2 Chaos Channels, 3 Warp Creature, 4 Fire Bolt, 5 Warp Lightning, 6 Doom Bolt, 7 Disintegrate.

## SB06C0.C

- <a id="save_overland_spell_book_screen"></a>**`Save_Overland_Spell_Book_Screen`**: Draws the main screen darkened with the open spell book over it on the back page and saves it in page 2, for Draw_Overland_Spell_Book_Screen to restore; loads the spell book's 15 help regions.
- <a id="draw_overland_spell_book_screen"></a>**`Draw_Overland_Spell_Book_Screen`**: Redraws the overland spell book screen: the background Save_Overland_Spell_Book_Screen saved in page 2, under the open spell book at 16,10; the spell book's redraw routine.
- <a id="run_overland_spell_book"></a>**`Run_Overland_Spell_Book`**: Runs the human player's overland spell book (the main screen's Spells), opened at the spell in progress, until the player picks a spell to cast, aborts the one in progress or closes the book; a picked spell, once any warning is confirmed, replaces the spell in progress (Start_Casting_Overland_Spell).
- <a id="start_casting_overland_spell"></a>**`Start_Casting_Overland_Spell`**: Makes spell the one player is casting and sets its cost: the Additional Power panel or the item screen for the human player, triple power for a computer wizard's Additional Power spell.
- <a id="confirm_overland_spell_choice"></a>**`Confirm_Overland_Spell_Choice`**: Warns the human player when the overland spell picked from the spell book would do nothing (MESSAGE.LBX 12-17) and asks whether to cast it anyway; *answer (1 to cast) becomes the reply, or 0 for Holy Weapon under Holy Arms, and stays as it was when there is nothing to warn of.
- <a id="redraw_and_show_main_screen"></a>**`Redraw_And_Show_Main_Screen`**: Redraws the overland main screen on the back page and shows it.
- <a id="dissolve_to_main_screen"></a>**`Dissolve_To_Main_Screen`**: Redraws the overland main screen on the back page and dissolves the shown page into it.
- <a id="show_overland_fizzle_message"></a>**`Show_Overland_Fizzle_Message`**: Tells the human player, with a picture and music, that counter_player's counter_spell (a Spell Ward, Consecration, Nightshade, Suppress Magic, Spell Blast, Disjunction and the like) made caster's overland spell fizzle; nothing when neither wizard is the human player (player 0).
- <a id="load_spell_music"></a>**`Load_Spell_Music`**: Loads the music of spell's realm from MUSIC.LBX into spell_music.
- <a id="load_spell_animation"></a>**`Load_Spell_Animation`**: Sets aside a block of screen_space, then loads spell's animation after it into spell_animation from CMBTFX.LBX or SPECFX.LBX: a set one for many spells, else the summoning one or its realm's.
- <a id="load_spell_sound"></a>**`Load_Spell_Sound`**: Loads spell's sound (SOUNDFX, or NEWSOUND for a negative entry) into spell_sound when Sound Effects are on, else sets spell_sound to -1 (none); the overland copy of Load_Combat_Spell_Sound.
- <a id="play_overland_spell_animation"></a>**`Play_Overland_Spell_Animation`**: Plays the loaded spell_animation over map square x, y on plane with spell_sound: moves the map view there, waits 3 frames, then plays at least 12 frames, and puts the map view back.

## SB2010.C

Casting a finished overland spell: its counters (Suppress Magic, Tranquility, Life Force), its effect by spell type, and dispelling (Disenchant Area, Disjunction) with the spells' costs against a dispel.

- <a id="city_spell_to_spell"></a>**`City_Spell_To_Spell`**: Returns the spell (spell_data index) of a city spell slot of city_spells, 0 if none: the city enchantment or curse whose f_20 is that slot; slots 9..13, one per realm, are all Spell Ward.
- <a id="cost_against_dispel"></a>**`Cost_Against_Dispel`**: Returns a spell's cost as it counts against a dispel or counter: once, once more if its wizard (-1 none) has its realm's Mastery retort (Nature, Sorcery or Chaos), once more if Archmage.
- <a id="apply_overland_disenchant_area"></a>**`Apply_Overland_Disenchant_Area`**: Casts Disenchant Area (or Disenchant True) of the given strength on map square x,y,plane for the caster: may end Warp Node on a node there, and dispel other wizards' city spells and unit enchantments there and Stasis on the caster's own units, each with chance 250*strength/(cost+strength) in 250, showing the human player (caster 0) a notice for each Stasis and up to five other spells dispelled.
- <a id="square_has_dispel_target"></a>**`Square_Has_Dispel_Target`**: Returns 1 if map square x,y,plane is a target for Disenchant Area: it holds a city, a node under Warp Node or a unit; else 0.
- <a id="cast_overland_spell"></a>**`Cast_Overland_Spell`**: Casts the overland spell player has finished paying for: another wizard's Suppress Magic (or Tranquility against Chaos, Life Force against Death) may make it fizzle; else it takes effect by its spell type, and a Chaos or Death spell then brings on Nature's Wrath if another wizard has it.
- <a id="enchantment_to_spell"></a>**`Enchantment_To_Spell`**: Returns the spell (spell_data index) of an enchantment slot 0..23 of a wizard's enchantments.

## SB4B90.C

- <a id="pick_hero_to_resurrect"></a>**`Pick_Hero_To_Resurrect`**: Lets the human player pick which of their dead heroes Resurrection brings back, from a list box of "<name> the <hero type>"; heroes holds the count hero types to offer.
- <a id="load_overland_additional_power"></a>**`Load_Overland_Additional_Power`**: Loads the overland Additional Power panel's pictures from SPELLSCR.LBX: its background (5), slider knob (3), slider bar (4, drawn animated through work_picture_buf2) and OK button (0x2A).
- <a id="draw_overland_additional_power"></a>**`Draw_Overland_Additional_Power`**: Draws the overland spell book with the Additional Power slider over spell slot g_CA50: sets g_CA12 to the spell's cost plus the extra power picked (up to 4 times the cost) and the human wizard's casting_cost to it, casting_cost_left to it less their spell cost reduction.
- <a id="run_overland_additional_power"></a>**`Run_Overland_Additional_Power`**: Runs the human player's overland Additional Power panel for spell at spell book slot (0..11, 6.. the right page; the panel goes on the other page) until OK is picked, leaving the spell's strength in wizard_records[0].casting_cost and what it costs them in casting_cost_left.
- <a id="load_combat_additional_power"></a>**`Load_Combat_Additional_Power`**: Loads the combat Additional Power panel's pictures as Load_Overland_Additional_Power does, keeping the combat's own screen space, plus the page bitmap and realm bar bitmaps that Draw_Combat_Spell_Book redraws with.
- <a id="draw_combat_additional_power"></a>**`Draw_Combat_Additional_Power`**: Draws the combat spell book of caster g_CA28 with the Additional Power slider over spell slot g_CA50: sets g_CA12 to the spell's cost plus the extra power picked (up to max_additional_power) and wizard_records[0].casting_cost_left to it, less the wizard's spell cost reduction only when the wizard casts (g_CA28 over 0x13, past the battle units).
- <a id="run_combat_additional_power"></a>**`Run_Combat_Additional_Power`**: Runs the human player's combat Additional Power panel for spell at spell book slot, cast by battle unit caster (over 0x13: the wizard), until OK is picked; returns the spell's strength, its cost plus the extra power picked.
- <a id="load_disjunction_screen"></a>**`Load_Disjunction_Screen`**: Sets up the Disjunction or Spell Binding screen for spell: draws its frame, one row per rival wizard, over the main screen into page 2, loads its pictures, and lists each wizard's global enchantments.
- <a id="draw_disjunction_screen"></a>**`Draw_Disjunction_Screen`**: Draws the Disjunction or Spell Binding screen: each rival wizard's portrait or gem with up to three of their global enchantments, the highlight on the one pointed at, and the prompt or result.
- <a id="run_disjunction_screen"></a>**`Run_Disjunction_Screen`**: Runs the human player's Disjunction, Disjunction True or Spell Binding (spell 0x4C) on the Disjunction screen: they pick a rival wizard's global enchantment, and the spell is tried on it.
- <a id="apply_spell_binding"></a>**`Apply_Spell_Binding`**: Resolves the human player's Spell Binding on the enchantment at line (3 * (wizard - 1) + its row on screen) of wizard's list: on success it becomes player's; then shows it on the screen. spell is the binding spell.
- <a id="apply_disjunction"></a>**`Apply_Disjunction`**: Resolves the human player's Disjunction or Disjunction True (spell) on the enchantment at line (3 * (wizard - 1) + its row on screen) of wizard's list: on success it ends; then shows it.

## SB6960.C

- <a id="load_summoning_screen"></a>**`Load_Summoning_Screen`**: Loads the summoning screen of player summoning unit_type (-1 an enchanted item, -2 or -3 a hero, -20 or -30 a champion): its background drawn to page 2, the realm's palette and the pictures.
- <a id="draw_summoning_screen"></a>**`Draw_Summoning_Screen`**: Redraws the summoning screen: the casting wizard, the summoned unit (rising for the first 30 frames when the player casts it with spell animations on), and the caption "<unit> Summoned", "Item Enchanted", "Hero Summoned" or "Champion Summoned" by g_CA2C.
- <a id="run_summoning_screen"></a>**`Run_Summoning_Screen`**: Shows player summoning unit_type (as Load_Summoning_Screen) to the music of the spell's rarity (0-3, Very Rare for items and heroes), for 130 frames, 40 with spell animations off, or a click.
- <a id="load_city_spell_view"></a>**`Load_City_Spell_View`**: Sets up the view of city g_CA50 that spell is cast on by player: its frame with "<size> of <city>" and "You cast <spell>" or "<wizard> casts <spell>", saved to page 2, and its area controls' table.
- <a id="draw_city_spell_view"></a>**`Draw_City_Spell_View`**: Redraws the view of a city a spell is cast on: city g_CA50's city view (the feature g_CA52, if any, given its lot but not drawn) and the name of the building or feature pointed at (control g_CA2C), "Destroyed" above a building that is gone.
- <a id="open_city_spell_view"></a>**`Open_City_Spell_View`**: Opens the view of a city that player casts spell on: plays the spell's music, draws the city without the feature the spell creates, zooms the view out of the city's map square (if spell animations are on) and shakes it for Earthquake; Run_City_Spell_View then shows the result.
- <a id="run_city_spell_view"></a>**`Run_City_Spell_View`**: After Open_City_Spell_View, shows city with the spell's result dissolving in, to the spell's sound (Earthquake's already played), naming the building pointed at, for 250 frames or any input.
- <a id="load_global_spell_pictures"></a>**`Load_Global_Spell_Pictures`**: Loads the pictures of the screen of player casting a global spell, for stage g_CA12: the wizard's portrait and frame, the background (stages 0-19) or the spell's picture, and the dissolve mask.
- <a id="draw_global_spell_screen"></a>**`Draw_Global_Spell_Screen`**: Redraws the screen of wizard g_CA50 having cast global spell cur_spell, at stage g_CA12: the portrait over its background (dissolving in to stage 14), dissolving into the spell's picture from stage 20, above "You have completed casting..." or "<wizard> has cast...", from stage 34 the spell's name instead; all at once with spell animations off.
- <a id="run_global_spell_screen"></a>**`Run_Global_Spell_Screen`**: Shows player having cast global spell (an enchantment, Death Wish or Great Unsummoning) to its music, through 120 stages of Draw_Global_Spell_Screen (pictures reloaded at 10, 20, 30) or a click.
- <a id="load_target_wizard_screen"></a>**`Load_Target_Wizard_Screen`**: Loads the screen for choosing the wizard that spell targets (Spell Blast's has its own background): draws to page 2 each opponent's portrait if met, a gem if not, a broken gem once its fortress has fallen, and loads the screen's help.
- <a id="draw_target_wizard_screen"></a>**`Draw_Target_Wizard_Screen`**: Redraws the screen for choosing the wizard that Spell Blast, Cruel Unminding, Drain Power or Subversion targets: each met wizard's relation (for Spell Blast the spell being cast, and the hovered one's mana cost to blast), then "Choose target for a <spell> spell" or the spell's result on wizard g_CA50 (g_CA12 the points lost).
- <a id="run_target_wizard_screen"></a>**`Run_Target_Wizard_Screen`**: Lets the player pick a known wizard to cast spell on (for Spell Blast, only with the mana to blast), right-click showing a wizard's Mirror, then applies the spell with its animation.

## SB8A10.C

- <a id="load_mastery_loss_screen"></a>**`Load_Mastery_Loss_Screen`**: Sets up the screen of the human player's loss to another wizard's Spell of Mastery: draws its background, loads the familiar of the player's realm, the effect the wizard is drawn into (mastery_loss_effect_animation) and portrait's two pictures, and words the winner's message.
- <a id="draw_spell_of_mastery_loss_frame"></a>**`Draw_Spell_Of_Mastery_Loss_Frame`**: Draws frame animation_frame of the human player's defeat by another wizard's Spell of Mastery: the winner's message over the effect mastery_loss_effect_animation opening beside the player's wizard, who is then warped, shrunk and drawn into it as losing_wizard_animation fades in there and plays.
- <a id="lose_to_spell_of_mastery"></a>**`Lose_To_Spell_Of_Mastery`**: Ends the game for the human player, lost to spell_of_mastery_winner's Spell of Mastery: the loss animation, the defeat scene and the Final Score screen, then starts MAGIC.EXE; never returns.
- <a id="draw_mastery_started_frame"></a>**`Draw_Mastery_Started_Frame`**: Draws a frame of the screen announcing that a wizard has started casting the Spell of Mastery: the "spellscr" animation one frame on, under message_buffer and "Spell of Mastery"; counts the frames in combat_x.
- <a id="show_mastery_started_screen"></a>**`Show_Mastery_Started_Screen`**: Shows the screen announcing that wizard player has started casting the Spell of Mastery: its music and "spellscr" animations for 200 frames or until a click or escape, then the main screen.
- <a id="load_spell_of_mastery_screen"></a>**`Load_Spell_Of_Mastery_Screen`**: Sets up the Spell of Mastery screen: draws the wizard's lab behind it and loads the casting wizard spell_of_mastery_wizard's portrait and the pictures drawn over the lab.
- <a id="draw_spell_of_mastery_frame"></a>**`Draw_Spell_Of_Mastery_Frame`**: Draws frame animation_frame of the Spell of Mastery screen: the casting wizard animating in and out each 60 frames, while each wizard from wizard_records[1] on who is not banished is shown in turn in a "splmastr" animation.
- <a id="end_game_by_spell_of_mastery"></a>**`End_Game_By_Spell_Of_Mastery`**: Ends the game by caster's Spell of Mastery: a computer wizard's beats the human player (Lose_To_Spell_Of_Mastery); the human's shows each opponent not banished in turn, then the victory scene, the Final Score screen and MAGIC.EXE; never returns.
- <a id="load_raise_undead_pictures"></a>**`Load_Raise_Undead_Pictures`**: Loads the pictures of the screen of units raised from the dead after combat: its background, the layers rising out of the ground and the "Monster" picture of unit_type (Zombies, or the units' creator; 10, for none, has its own picture, and the types below 10, which no caller passes, share another).
- <a id="draw_raise_undead_frame"></a>**`Draw_Raise_Undead_Frame`**: Draws frame animation_frame of fallen units raised as undead after combat: the scene's layers raise_far_layer_picture and raise_near_layer_picture (under raise_rise_overlay_picture) and the raised unit's picture climb out of the ground over rise_frames frames, with message_buffer below.
- <a id="show_raise_undead_screen"></a>**`Show_Raise_Undead_Screen`**: Shows fallen units rising as undead after combat, message_buffer under unit_type's picture (as for Load_Raise_Undead_Pictures), for 100 frames or until a click or escape, then frees the pictures.

## SB9B60.C

- <a id="ai_choose_combat_spell"></a>**`AI_Choose_Combat_Spell`**: Chooses the combat spell caster (a battle unit, or player + 20) casts for a computer player, or the human on auto combat: of the spells it can afford (a wizard's at its Combat_Cost_Multiplier), the one AI_Score_Combat_Spell scores highest at the player's Rate_Combat_Odds; 0, no spell, if none scores above 0.
- <a id="ai_score_combat_spell"></a>**`AI_Score_Combat_Spell`**: The computer's score for casting spell in combat for player, by its wizard or one of its units, at odds (Rate_Combat_Odds, 0 hopeless to 5 sure to win): by the spell's kind and the battle units, plus half the wizard's Spell_Cost_Reduction for it and a roll of 1 to 20; -100 with no enemy left, -1 with no target.
- <a id="battle_unit_rating"></a>**`Battle_Unit_Rating`**: Returns a battle unit's combat rating, as the combat AI weighs it: its Melee_Attack_Rating (with any Thrown, Breath or Gaze), the Defense_Rating of its hit points left and, with a ranged attack, its Ranged_Attack_Rating.
- <a id="calculate_realm_threats"></a>**`Calculate_Realm_Threats`**: For the combat AI, sizes up each side's threat by realm: adds to attacker_spell_realms / defender_spell_realms the realms of the damage and curse spells its wizard can afford now, then fills its realm strength from its units.
- <a id="calculate_realm_strength"></a>**`Calculate_Realm_Strength`**: Fills realm_strength[realm] (0 Nature, 1 Sorcery, 2 Chaos, 3 Life, 4 Death) with the percent of the player's combat units' strength (melee, range, abilities) that its realm's breaths, gazes, touches and spells give.
- <a id="list_castable_combat_spells"></a>**`List_Castable_Combat_Spells`**: Lists in spells, counting them in g_C926, the combat spells a caster (battle unit, or player + 20) can afford: a wizard within its combat skill left and its mana at cost_multiplier tenths, a unit within its own mana.

## SBC4A0.C

- <a id="update_all_city_economies"></a>**`Update_All_City_Economies`**: Recomputes the economy of every city (Update_City_Economy): when a game is loaded, when the human chooses a tax rate, and at the start and end of each turn.
- [`Clear_End_Of_Turn_Summary`](#clear_end_of_turn_summary): the same code as in `M45880.C`.
- <a id="advance_city_production"></a>**`Advance_City_Production`**: Adds a city's production for the turn to what it is producing and, once that reaches its cost, finishes the building or unit and sets the next (-4: the computer or Grand Vizier chooses).
- <a id="collect_gold_income"></a>**`Collect_Gold_Income`**: Adds each wizard's gold income for the turn to its gold (0 to 32000): 10 per Noble hero, its cities' gold less maintenance, and half the surplus food its units do not eat.
- <a id="collect_mana_research_skill"></a>**`Collect_Mana_Research_Skill`**: Gives each wizard not banished (casting Spell of Return, 0xD6) its turn's power income: research toward its spell, mana (up to 32000) and casting skill points, half again for Archmage.
- <a id="pay_upkeep"></a>**`Pay_Upkeep`**: Pays each wizard's gold and mana upkeep for the turn (down to 0); the human wizard first disbands the units it cannot feed or pay, and dissipates the spells and fantastic units it cannot sustain.
- <a id="disband_units_for_food"></a>**`Disband_Units_For_Food`**: Disbands a wizard's normal units (not fantastic, heroes or ships), newest first, until its cities' food surplus feeds the rest; a Wind Walking unit's passengers drown with it.
- <a id="disband_units_for_gold"></a>**`Disband_Units_For_Gold`**: Disbands a wizard's units that cost gold (not fantastic units or ships), newest first, while its gold falls short of gold_upkeep; returns the gold upkeep still owed.
- <a id="dissipate_for_mana_upkeep"></a>**`Dissipate_For_Mana_Upkeep`**: While a wizard's mana falls short of mana_upkeep, dissipates in random order its unit spells, city spells, enchantments and fantastic units, each kind once; returns the mana upkeep still owed.
- <a id="dissipate_fantastic_units"></a>**`Dissipate_Fantastic_Units`**: Dissipates a wizard's fantastic units, newest first, while its mana falls short of mana_upkeep (their upkeep halved for Channeler); returns the mana upkeep still owed.
- <a id="dissipate_city_spells"></a>**`Dissipate_City_Spells`**: While a wizard lacks the mana for upkeep, dissipates its city spells city by city, logging the cities for the End of Turn Summary; returns the mana upkeep still owed.
- <a id="dissipate_enchantments"></a>**`Dissipate_Enchantments`**: Dissipates all of a wizard's global enchantments for lack of mana for upkeep (logged for the End of Turn Summary); returns the mana upkeep still owed.
- <a id="dissipate_unit_spells"></a>**`Dissipate_Unit_Spells`**: While a wizard lacks the mana for upkeep, dissipates its units' enchantments unit by unit, logging the units for the End of Turn Summary; returns the mana upkeep still owed.
- <a id="unused_gold_upkeep_shortfall"></a>**`Unused_Gold_Upkeep_Shortfall`**: How much gold the human player lacks for its units' upkeep, counting its treasury and its cities' gold (before maintenance); 0 if none.
- <a id="unused_mana_upkeep_shortfall"></a>**`Unused_Mana_Upkeep_Shortfall`**: How much mana the human player lacks for its mana upkeep, counting its mana reserve and its power's mana share this turn; 0 if none.
- <a id="advance_cities"></a>**`Advance_Cities`**: At turn's end each city grows or shrinks (an outpost becomes a hamlet or is deserted), Pestilence kills, it produces, and its Consecration, Stream of Life, Chaos Rift, Gaia's Blessing and Nightshade act; the human's changes go to the End of Turn Summary.
- <a id="hero_caster_skill_bonus"></a>**`Hero_Caster_Skill_Bonus`**: Returns the casting skill the player's heroes add this turn: half the Caster mana of each hero standing at the player's fortress.
- <a id="advance_spell_casting"></a>**`Advance_Spell_Casting`**: At turn's end puts each wizard's unspent casting skill, with its heroes' Caster bonus, and mana into the spell being cast (only the Time Stop caster's while it lasts), finishing it early from next turn's skill, then refills skill.
- <a id="roll_merchant_and_hire_offers"></a>**`Roll_Merchant_And_Hire_Offers`**: At turn's end rolls, by Fame, each wizard with a fortress and not banished for the merchant's item (the human only), for mercenaries to hire and for a hero to hire; computer wizards decide themselves.
- <a id="learn_researched_spells"></a>**`Learn_Researched_Spells`**: Each wizard learns the spell it has finished researching and then, or at the game's start, chooses the next spell to research (the human on the research screen), owing its research cost.
- <a id="learn_spell"></a>**`Learn_Spell`**: The wizard learns a spell (researched, found as treasure, given in diplomacy or taken from a fallen wizard's fortress), which takes half its research cost off the Spell of Mastery's and leaves the research choices.
- <a id="heal_unit"></a>**`Heal_Unit`**: Heals a unit for the turn: a fifth of its figures' hit points when a Healer tends it (marking it healed in unit_heal_divisors), else 1/divisor of them, the fraction left over by chance.
- <a id="heal_all_units"></a>**`Heal_All_Units`**: Heals the units at turn's end (only the Time Stop caster's while it lasts), all but Death and undead ones: faster in a city or with an Animists Guild, and a fifth of their hit points beside a Healer.
- <a id="apply_enchantment_turn_effects"></a>**`Apply_Enchantment_Turn_Effects`**: At turn's end each wizard's Enchantments, and a Spell of Mastery under way, change the other wizards' relations toward it, and Great Wasting, Meteor Storm and Armageddon strike; a wizard casting nothing has its casting cost cleared.
- <a id="end_of_turn_unit_effects"></a>**`End_Of_Turn_Unit_Effects`**: At turn's end Herb Mastery heals its wizard's units, units in Stasis try to break free, every unit but fantastic and undead ones gains a point of experience, and units grouped with an Armsmaster more; under Time Stop only its caster's units gain experience.
- <a id="volcanoes_to_mountains"></a>**`Volcanoes_To_Mountains`**: At the end of a turn each Volcano on both planes has a 2-in-100 chance (Roll_Die(100) below 3) of cooling into a Mountain; the wizards' volcano counts are then taken again.
- <a id="disband_cheap_units"></a>**`Disband_Cheap_Units`**: From turn 100 disbands the computer wizards' units costing under half their average_unit_cost (taken again every 25th turn), sparing their garrisons, though every 25th turn each of their cities disbands the first such unit of its garrison, whatever kind it is.
- <a id="compute_average_unit_costs"></a>**`Compute_Average_Unit_Costs`**: Sets each computer wizard's average_unit_cost to the mean cost of its units, heroes included, leaving out Create Outpost, Meld With Node and Construction units and ships; Disband_Cheap_Units disbands those costing under half of it.

## SBFB20.C

- [`Autosave_Every_Fourth_Turn`](#autosave_every_fourth_turn): the same code as in `M40720.C`.

## SBFB90.C

- <a id="build_road"></a>**`Build_Road`**: Puts a plain road on the square (a new city's, or one Engineers finish): movement cost 1 for all but sailing; on Myrror every road is enchanted, so Enchant_Road_Square enchants it at once.
- <a id="enchant_road_square"></a>**`Enchant_Road_Square`**: Enchant Road on one square: a road there becomes an enchanted road, costing no movement.
- <a id="empty_square_explored_hook"></a>**`Empty_Square_Explored_Hook`**: Does nothing: an empty stub, called for each square near the human player's cities (Explore_Hook_Near_Human_Cities) and each square Earth Lore explores.
- <a id="explore_hook_near_human_cities"></a>**`Explore_Hook_Near_Human_Cities`**: Calls Empty_Square_Explored_Hook on each square within 2 of each of the human player's cities.
- <a id="outpost_population"></a>**`Outpost_Population`**: Returns an outpost's population_tens: the houses its outpost screen draws full, of the 10 at which it grows into a hamlet.
- <a id="city_terrain_food"></a>**`City_Terrain_Food`**: Returns the food the terrain of the city's uncorrupted squares gives, half again under Gaia's Blessing: the base of its maximum population, beyond which farmers' food is halved.
- <a id="city_wild_game_food"></a>**`City_Wild_Game_Food`**: Returns the food the city gets from Wild Game on its uncorrupted squares: 2 for each, 1 for one shared with another city's area.
- <a id="list_uncorrupted_city_squares"></a>**`List_Uncorrupted_City_Squares`**: Stores in xs/ys the squares of the city area around (x, y) on the plane (within 2, corners cut, so at most 21) that have no Corruption, and returns their count.
- <a id="city_food"></a>**`City_Food`**: Returns the city's food per turn: its farmers' (3 each for Halflings or with an Animists Guild, else 2), Foresters Guild, Famine, Granary, Farmers Market and Wild Game; 0 for an outpost.
- <a id="city_maximum_population"></a>**`City_Maximum_Population`**: Returns the city's maximum population, in thousands: its terrain's food (halved by Famine) plus its Granary, Farmers Market and Wild Game.
- <a id="city_production"></a>**`City_Production`**: Returns the city's production per turn: 2 per worker (3 for Dwarven and Klackon) and a half per farmer, raised by its squares, buildings and Inspirations, halved by Cursed Lands; 0 for an outpost.
- <a id="city_gold"></a>**`City_Gold`**: Returns the city's gold per turn, at most 255: tax on its non-rebels and its terrain specials, raised by its site, roads, race, buildings and Prosperity, plus half its production in Trade Goods.
- <a id="city_research"></a>**`City_Research`**: Returns the city's research per turn from its Library, Sages Guild, University and Wizards Guild; 0 for an outpost or a neutral city.
- <a id="city_power"></a>**`City_Power`**: Returns the city's magic power per turn from its religious buildings, guilds, race, fortress, terrain specials and Good or Bad Moon; 0 for an outpost, a neutral city or in a Mana Short.
- <a id="city_population_growth"></a>**`City_Population_Growth`**: Returns the city's population growth this turn in tens of people, from its room below its maximum population, race, buildings, spells and Housing; negative when it lacks food.
- <a id="city_production_cost"></a>**`City_Production_Cost`**: Returns the production cost of what the city is producing; a unit's is cut by the city's Iron Ore and Coal to no less than half, except for transports and units with Purify, Fire Ball or Doombolt Spell.
- <a id="unused_find_fortress_unit_square"></a>**`Unused_Find_Fortress_Unit_Square`**: Finds where a new unit of unit_type can appear at the player's fortress: returns 1 with the fortress city's square if it holds under 9 units, else 0, having stored the last square around it with room (and land, unless the type flies, swims or sails), if any.
- <a id="pick_mercenary_offer"></a>**`Pick_Mercenary_Offer`**: Picks the mercenaries offered to a wizard: 1-3 of a random normal unit type of a race from a plane where the wizard has units, cities or a tower, at a level rolled from Fame, and their cost.
- <a id="list_squares_with_flag_40"></a>**`List_Squares_With_Flag_40`**: Stores in flag_40_square_x/flag_40_square_y/flag_40_square_plane the x, y and plane of the first five squares (Arcanus, then Myrror) with square_flags bit 0x40, and their count in num_flag_40_squares; called when a saved game is resumed or loaded, though nothing in this version sets the bit or reads the list.
- <a id="city_minimum_farmers"></a>**`City_Minimum_Farmers`**: Returns the fewest farmers whose food, with the Granary, Farmers Market and Wild Game, feeds the city's population (at most all of it), as City_Food reckons food.
- <a id="update_outpost_growth"></a>**`Update_Outpost_Growth`**: At each turn's end, lets every outpost grow by d3 houses (population_tens) with a percent chance from its terrain's food, its race, Gaia's Blessing, Stream of Life and minerals (scaled by the difficulty), and shrink by d2 with 5 percent plus more for each curse on it.
- <a id="update_astrologer_and_historian"></a>**`Update_Astrologer_And_Historian`**: At each turn's end, sets every wizard's Astrologer ratings (magic power, army strength and spell research scaled to at most 200) and population rating, and records their sum / 7, scaled to at most 160, as the turn's score on the Historian graph (scrolling it once full).
- <a id="magic_power_rating"></a>**`Magic_Power_Rating`**: Returns the wizard's Magic Power rating for the Astrologer: power less 10, at least 0.
- <a id="army_strength_rating"></a>**`Army_Strength_Rating`**: Returns the wizard's Army Strength rating for the Astrologer: a fifth of the sum, over the wizard's units, of their gold upkeep plus twice their mana upkeep.
- <a id="spell_research_rating"></a>**`Spell_Research_Rating`**: Returns the wizard's Spell Research rating for the Astrologer: an eighth of the sum, over the spells known in each realm, of their place in the realm's list (1 to 40).
- <a id="population_rating"></a>**`Population_Rating`**: Returns the wizard's population rating: a tenth of the population of the wizard's cities.
- <a id="city_rebels"></a>**`City_Rebels`**: Returns the city's rebels: its population times its unrest percent (from the tax rate, its race against the owner's capital's, and Famine), less those its buildings, spells and garrison calm; also cuts its farmers to fit beside them.
- <a id="survey_city_site"></a>**`Survey_City_Site`**: Surveys the explored squares of a city site's area, for the Surveyor and the computer players' settlers: maximum population, production and gold bonus, unit cost reduction, terrain special gold and power, and whether Nightshade, Mithril or Adamantium Ore, sailable water beside the site or unexplored squares are there.
- <a id="update_city_areas"></a>**`Update_City_Areas`**: Remakes the bit maps of the squares in some city's area (5 by 5 without the corners) and of those in more than one city's area, which Square_Is_Shared reads.
- <a id="square_is_shared"></a>**`Square_Is_Shared`**: Returns 1 if the square lies in more than one city's area (shared_city_area_squares), so that each of those cities gets half its food, production, gold, power and unit cost reduction; else 0.
- <a id="remove_road"></a>**`Remove_Road`**: Takes the road off the square of a city that is gone: no road or enchanted road, and movement cost 2 for all but sailing.
- <a id="city_food_breakdown"></a>**`City_Food_Breakdown`**: Fills the city's food breakdown rows (15, as the city screen lists them): 0 farmers (3 each for Halflings, else 2), 1 Animists Guild, 2 Granary, 3 Farmers Market, 4 Foresters Guild, 5 Wild Game, 6 Gaia's Blessing, 7 Famine (a loss); also cuts its farmers to its population.
- <a id="city_gold_breakdown"></a>**`City_Gold_Breakdown`**: Fills the city's gold breakdown rows (15, as the city screen lists them): 0 taxes (doubled for Dwarven), 1 Trade Goods, 2-4 Silver Ore, Gold Ore and Gems, 5 Miners Guild, 6 roads, river and shore (+50% Nomad), 7 Marketplace, 8 Bank, 9 Merchants Guild, 10 Prosperity.
- <a id="city_production_breakdown"></a>**`City_Production_Breakdown`**: Fills the city's production breakdown rows (15, as the city screen lists them): 0 workers (3 each for Dwarven and Klackon, else 2), 1 farmers (half each), 2 terrain, 3 Sawmill, 4 Foresters Guild, 5 Miners Guild, 6 Mechanicians Guild, 7 Gaia's Blessing, 8 Inspirations, 9 Cursed Lands (a loss); also cuts its farmers to its population.
- <a id="city_research_breakdown"></a>**`City_Research_Breakdown`**: Fills the city's research breakdown rows (15, as the city screen lists them): 0 Library (2), 1 Sages Guild (3), 2 University (5), 3 Wizards Guild (8).
- <a id="city_power_breakdown"></a>**`City_Power_Breakdown`**: Fills the city's power breakdown rows (15, as the city screen lists them): 0 the fortress (its spell books, +5 on Myrror), 1 race (Dark Elf the population, High Elf, Beastmen and Draconian half of it), 2-5 Shrine, Temple, Parthenon and Cathedral (+50% for Divine or Infernal Power), 6 Alchemists Guild, 7 the Wizards Guild's upkeep (the screen draws it as a minus), 8-11 Mithril Ore, Adamantium Ore, 

## SC4570.C

- <a id="change_square_to_volcano"></a>**`Change_Square_To_Volcano`**: Turns a square into a Volcano (Raise Volcano, Armageddon) owned by `player`, whose number + 1 goes in the low three bits of square_flags; clears its terrain special and lets Add_Random_Terrain_Special roll one.
- <a id="count_volcanoes"></a>**`Count_Volcanoes`**: Recounts each wizard's volcanoes from the owners (player + 1) in square_flags' low three bits.
- <a id="change_square_to_grasslands"></a>**`Change_Square_To_Grasslands`**: Turns a square into Grasslands (Change Terrain, Gaia's Blessing), a tile of grasslands_terrains at random, and clears the Volcano owner in the low three bits of its square_flags.
- <a id="change_square_to_forest"></a>**`Change_Square_To_Forest`**: Turns a square into Forest (Change Terrain), a tile of forest_terrains at random, as Change_Square_To_Grasslands does.
- <a id="unused_change_square_to_desert"></a>**`Unused_Change_Square_To_Desert`**: Turns a square into Desert, a tile of desert_terrains at random, as Change_Square_To_Grasslands does.
- <a id="change_square_to_mountain"></a>**`Change_Square_To_Mountain`**: Turns a square into Mountain (Change Terrain on a Volcano, a Volcano dying out), as Change_Square_To_Grasslands does.
- <a id="change_square_to_hills"></a>**`Change_Square_To_Hills`**: Turns a square into Hills (Change Terrain on a Mountain, Gaia's Blessing on a Volcano), as Change_Square_To_Grasslands does.
- <a id="fit_terrain_around_square"></a>**`Fit_Terrain_Around_Square`**: Re-fits the tiles of a changed square and its eight neighbours to their neighbours, first loading the "TERRTYPE" tables (terrain_type_tables) that Fit_Terrain_To_Neighbors reads.
- <a id="fit_terrain_to_neighbors"></a>**`Fit_Terrain_To_Neighbors`**: Gives a Desert, Tundra, Mountain or Hills square the tile that joins it to the like squares among its eight neighbours; other terrain stays.
- <a id="terrain_class"></a>**`Terrain_Class`**: The terrain class Fit_Terrain_To_Neighbors matches neighbours by: 0 node or volcano, 1 ocean or shore, 2 other land (rivers too), 3 desert, 4 hills, 5 mountain, 6 tundra; x wraps, off the top or bottom is 0.
- <a id="add_random_terrain_special"></a>**`Add_Random_Terrain_Special`**: Gives a square a 1 in 5 chance of a mineral terrain special, 1 Iron Ore to 7 Adamantium Ore (but see the BUG below).
- [`Pick_City_Name`](#pick_city_name): the same code as in `M364B0.C`.
- <a id="find_depletion_square"></a>**`Find_Depletion_Square`**: Finds the square of the Depletion event: a mineral (terrain special 1-7) in the city area of a random city of `player`; returns the city, or -1, and sets x, y, plane and the mineral in special.
- <a id="find_new_mine_square"></a>**`Find_New_Mine_Square`**: Finds the square of the New Mine event as Find_Depletion_Square does: a Hills or Mountain square with no mineral, and rolls the new one into special: 2 Coal (1 in 4), else 4 Gold Ore to 7 Adamantium Ore.
- <a id="set_terrain_special"></a>**`Set_Terrain_Special`**: Puts terrain special `special` on a square (New Mine), keeping the top four bits of its byte.
- <a id="remove_terrain_special"></a>**`Remove_Terrain_Special`**: Removes a square's terrain special (Depletion), keeping the top four bits of its byte.
- <a id="update_road_connections"></a>**`Update_Road_Connections`**: Works out anew which cities are joined by road (road_connections): those on one landmass that a line of road squares links.
- <a id="update_landmass_road_connections"></a>**`Update_Landmass_Road_Connections`**: As Update_Road_Connections, but only for the cities on the landmass of square (x, y), where a road has just been built, and, as planes are not compared, on the other plane's landmass of the same number.
- <a id="find_road_building_path"></a>**`Find_Road_Building_Path`**: Finds the path along which a computer player's units build a road from one square to another of the same landmass, a square with a road costing half as much as one without.

## SC60E0.C

- <a id="start_building_dissolve"></a>**`Start_Building_Dissolve`**: Starts new_building dissolving into the city view: each draw shows 10 percent more of it.
- <a id="draw_city_view"></a>**`Draw_City_View`**: Draws the city view of city at (x, y), its layout the same each time from the random numbers seeded by its square. reserved_building (a building_data index, or 100 and up for a feature; else none) gets a lot even before the city has it, and as a feature is not drawn; dissolve_building dissolves in, -1 none.
- <a id="draw_city_ground_and_roads"></a>**`Draw_City_Ground_And_Roads`**: Keeps the roads (grid cells -5) that run beside a taken cell (lot, house, building or feature), joins kept roads that meet at neighbouring crossings, then draws the city ground with every other road erased at (x, y).
- <a id="erase_unused_city_roads"></a>**`Erase_Unused_City_Roads`**: Erases the roads the city does not use (grid cells still -2) from bitmap, the city ground frame, which shows every road: their pixels become transparent, so the backdrop shows.
- <a id="erase_row_road_piece"></a>**`Erase_Row_Road_Piece`**: Erases from bitmap one grid cell's piece of a road running along a grid row: a band 3 pixels high and 12 columns wide, slanting at its ends, from column x, row y.
- <a id="erase_crossing_road_piece"></a>**`Erase_Crossing_Road_Piece`**: As Erase_Row_Road_Piece, but a band 10 columns wide: the narrower cell where a row road meets a road running down a grid column.
- <a id="erase_column_road_piece"></a>**`Erase_Column_Road_Piece`**: Erases from bitmap one grid cell's piece of a road running down a grid column, which slants down to the left on screen: 10 columns from column x, filling rows y + 3 to y + 7 as a diagonal band (columns of 1, 2, 3, 4, 5, 5, 4, 3, 2 and 1 pixels).
- <a id="draw_city_view_grid"></a>**`Draw_City_View_Grid`**: Draws what stands on city's grid in the city view at (x, y): houses, trees, rocks, its buildings (sold ones as rubble), its features but reserved_building, and its City Walls, adding their areas.
- <a id="lay_out_city_view_grid"></a>**`Lay_Out_City_View_Grid`**: Lays out city's grid (city_view_grid) for the city view: its edges and roads, a lot near the middle for each building and feature it has and for reserved_building, by the lot's shape, houses by its population, trees and rocks by its terrain, then each one's number in its lot; it also empties city_view_areas for the drawing that follows.
- <a id="draw_city_view_spells"></a>**`Draw_City_View_Spells`**: Draws the city spells on city in the city view at (x, y): the Spell Wards, Nature's Eye, Inspirations, Prosperity and Consecration in a row along its foot, then Wall of Darkness and Wall of Fire.
- <a id="draw_city_backdrop"></a>**`Draw_City_Backdrop`**: Draws the backdrop of the city view of city at (x, y) for its plane and its square (map_x, map_y): a river or the ocean if one is near, then Cloud of Shadow, Heavenly Light, Chaos Rift, mountains, hills or plains, unless Flying Fortress lifts the city.
- <a id="add_city_view_areas"></a>**`Add_City_View_Areas`**: Adds the three clickable areas of building (a building_data index, or 100 and up for a feature) drawn at (x, y) to city_view_areas, from its shape's boxes, its name label centred under them.
- <a id="draw_outpost_view"></a>**`Draw_Outpost_View`**: Draws the small view of the outpost city at (x, y) on the outpost screen, framed in black, with the random numbers seeded by its square as in the city view, and steps its animation.
- <a id="draw_outpost_view_scene"></a>**`Draw_Outpost_View_Scene`**: Draws the scene of the small outpost view of city at (x, y), clipped to it: part of the city backdrop, its city spells, mountains or hills behind or under it, and one house of its race's kind, all from Arcanus's pictures whatever its plane.

## SCAAF0.C

- <a id="ai_will_hire_mercenary"></a>**`AI_Will_Hire_Mercenary`**: Whether computer wizard `player` hires a mercenary costing `cost` gold: not before turn 50, and only if the cost is at most half its gold.
- <a id="ai_take_overland_turn"></a>**`AI_Take_Overland_Turn`**: The computer players' overland turn: each computer wizard still in the game (only the Time Stop caster while one runs) plans, casts, builds and moves its units, then the neutral player does.
- <a id="ai_evaluate_landmasses"></a>**`AI_Evaluate_Landmasses`**: Rates each landmass of both planes for wizard `player`: own and enemy strength (groups, lair guards), own and enemy value (cities, nodes), and the surplus of own strength over enemy strength and a tenth of own value, less a margin of 25.
- <a id="ai_set_power_distribution"></a>**`AI_Set_Power_Distribution`**: Every 16..25 turns sets computer wizard `player`'s power distribution: with no spell left to learn, half its research share to skill; else five rolls of 10% by its objective, mode, skill and mana.
- <a id="wizard_knows_spell"></a>**`Wizard_Knows_Spell`**: Returns 1 if wizard `player` knows spell `spell` (a spell_data index, 0 for none), else 0.
- <a id="count_known_spells"></a>**`Count_Known_Spells`**: Returns how many spells wizard `player` knows, over all realms.
- <a id="ai_survey_cities_and_groups"></a>**`AI_Survey_Cities_And_Groups`**: Surveys the map for computer wizard `player`: values its and its enemies' cities, gathers its own and all other units by square into groups, rates the forces at each city and counts its transports.
- <a id="ai_list_hostile_wizards"></a>**`AI_List_Hostile_Wizards`**: Lists in ai_hostile_wizards (count in ai_num_hostile_wizards) the other wizards that wizard `player` is hostile to and has no peace turns left with.
- <a id="unused_ai_find_weakest_landmass"></a>**`Unused_AI_Find_Weakest_Landmass`**: Finds, among the landmasses holding something of the computer wizard's (ai_landmass_own_value), the one with the lowest ai_landmass_surplus below 10000; stores it and its plane (-1 if none) and returns 1 if one was found, else 0.
- <a id="count_units_at"></a>**`Count_Units_At`**: Returns how many units, of any owner, stand on square `x`, `y` of `plane`.
- <a id="ai_balance_gold_and_mana"></a>**`AI_Balance_Gold_And_Mana`**: Computer wizard `player`'s alchemy: banished, its gold becomes its mana; with the Alchemy retort, gold and mana split 90/10 (30/70 from turn 150); else, with no mana, half its gold at half rate, and 1 turn in 10 half the richer at half rate to the poorer (mana to gold before turn 100).
- <a id="ai_set_tax_rate_and_farmers"></a>**`AI_Set_Tax_Rate_And_Farmers`**: Sets computer wizard `player`'s tax rate by its gold income (up when below 75 per 50 turns played, down above 200, at most 4), then adds farmers in its cities to make up a food shortage.
- <a id="ai_set_neutral_city_farmers"></a>**`AI_Set_Neutral_City_Farmers`**: Sets each neutral city's farmers to feed its people and garrison: City_Minimum_Farmers plus the units there, over the 3 or 2 food a farmer grows, rounded up and at most its population.
- <a id="ai_trim_settlers_and_engineers"></a>**`AI_Trim_Settlers_And_Engineers`**: Disbands computer wizard `player`'s settlers (Create Outpost) beyond the first on each landmass, and after turn 200 its engineers (Construction) beyond the first on each landmass.
- <a id="ai_disband_units_in_stasis"></a>**`AI_Disband_Units_In_Stasis`**: Disbands every unit not the human player's that is held in Stasis and whose unit type's resistance is below 7 (each turn's roll to escape Stasis is made at -5).
- <a id="map_ai_tables"></a>**`Map_AI_Tables`**: Maps CONTXXX's four EMM pages into the page frame and points the AI's work tables (the landmass and coastal square lists, the groups' squares, types, sizes and units, and ai_square_threats) at their places there.
- <a id="build_landmass_square_lists"></a>**`Build_Landmass_Square_Lists`**: Lists, in the AI's EMM tables, the land squares of each landmass of both planes: a chain per landmass from landmass_square_heads through landmass_square_next (-1 ends it), each square's x and y in landmass_square_x and landmass_square_y.
- <a id="build_coastal_square_lists"></a>**`Build_Coastal_Square_Lists`**: Like Build_Landmass_Square_Lists, but lists only each landmass's coastal squares, those with sea (Square_Is_Sea) on one of the eight squares around them, in coastal_square_heads, coastal_square_next, coastal_square_x and coastal_square_y; done as a game starts or is loaded.

## SCDC30.C

Empty per-frame hooks: two that the overland main screen's and the city screen's input loops call each frame they draw, and four that nothing calls.

- <a id="unused_frame_hook_1"></a>**`Unused_Frame_Hook_1`**: Empty stub; nothing calls it.
- <a id="unused_frame_hook_2"></a>**`Unused_Frame_Hook_2`**: Empty stub; nothing calls it.
- <a id="unused_frame_hook_3"></a>**`Unused_Frame_Hook_3`**: Empty stub; nothing calls it.
- <a id="empty_main_screen_frame_hook"></a>**`Empty_Main_Screen_Frame_Hook`**: Empty stub: the overland main screen's input loop (Run_Main_Screen) calls it each frame it draws, before the page flip.
- <a id="empty_city_screen_frame_hook"></a>**`Empty_City_Screen_Frame_Hook`**: Empty stub: the city screen's input loop (Run_City_Screen) calls it each frame it draws, before the page flip.
- <a id="unused_frame_hook_4"></a>**`Unused_Frame_Hook_4`**: Empty stub; nothing calls it.

## SCDC60.ASM

- <a id="find_cheapest_paths"></a>**`Find_Cheapest_Paths`**: (no description yet)

## SCE470.C

- <a id="unused_return_2"></a>**`Unused_Return_2`**: Returns 2; nothing in the three executables calls it.
- <a id="unused_get_line_path_move_costs"></a>**`Unused_Get_Line_Path_Move_Costs`**: Gives the straight line of squares from start to dest on plane, with each step's movement cost for a group of the given move types (as Get_Group_Move_Types sets them); returns its number of steps, 0 if dest cannot be entered.
- <a id="find_group_path"></a>**`Find_Group_Path`**: Finds the cheapest path for a player's group of the given move types (as Get_Group_Move_Types sets them) from start to dest on plane, a computer wizard's from path_cache when there; returns its number of steps, 0 if there is none.
- <a id="get_path_search_box"></a>**`Get_Path_Search_Box`**: Gives the box of squares a path from (start_x, start_y) to (dest_x, dest_y) is first searched in: the span widened by a quarter each way, or, over 30 columns apart, the short way round the wrapping world by 5; left > right when it wraps.
- <a id="unused_trace_cheapest_path"></a>**`Unused_Trace_Cheapest_Path`**: Lists the steps, with their movement costs, of the cheapest path Find_Cheapest_Paths found to (dest_x, dest_y), or for a flying group the straight line from (start_x, start_y) at 2 (one move) a step; returns the number of steps.
- <a id="set_path_map_move_costs"></a>**`Set_Path_Map_Move_Costs`**: Fills path_map's move costs for a group of the given move types (as Get_Group_Move_Types sets them) on plane: flying 2 a square, 0 on an enchanted road; sailing the sailing costs; forester and mountaineer 1 a square walking enters, 0 where walking costs nothing (1 any square if also swimming); else the cheapest of the square_movement_costs layers of its types (layer 0 for move_type_0, walking for 
- <a id="free_cached_path"></a>**`Free_Cached_Path`**: Frees the path_cache record path_cache_idx (called once a moved group has no orders left).
- <a id="cache_group_path"></a>**`Cache_Group_Path`**: For a computer wizard (player not 0), stores the rest of a moved group's path, the steps of step_x/step_y/step_move_cost after (start_x, start_y) up to (dest_x, dest_y), in path_cache record path_cache_idx, or the first free one; returns 0 when it stores nothing.

## SCF300.C

- [`Show_Confirm_Box`](#show_confirm_box): the same code as in `M40790.C`.
- [`Draw_Confirm_Box`](#draw_confirm_box): the same code as in `M40790.C`.
- [`Show_Alt_Warning`](#show_alt_warning): the same code as in `M40790.C`.
- [`Show_Warning`](#show_warning): the same code as in `M40790.C`.
- [`Show_Warning_Box`](#show_warning_box): the same code as in `M40790.C`.
- [`Draw_Warning_Box`](#draw_warning_box): the same code as in `M40790.C`.
- [`Show_List_Box`](#show_list_box): the same code as in `M40790.C`.
- [`Draw_List_Box`](#draw_list_box): the same code as in `M40790.C`.
- [`Center_List_Box`](#center_list_box): the same code as in `M40790.C`.
- [`Load_Notice_Pictures`](#load_notice_pictures): the same code as in `M40790.C`.
- [`Show_Notice`](#show_notice): the same code as in `M40790.C`.
- [`Draw_Notice_Box`](#draw_notice_box): the same code as in `M40790.C`.
- [`Show_Realm_Notice`](#show_realm_notice): the same code as in `M40790.C`.
- [`Draw_Realm_Notice_Box`](#draw_realm_notice_box): the same code as in `M40790.C`.
- [`Zoom_Window`](#zoom_window): the same code as in `M40790.C`.
- [`Zoom_Window_To`](#zoom_window_to): the same code as in `M40790.C`.
- [`Redraw_Zoom_Beam`](#redraw_zoom_beam): the same code as in `M40790.C`.
- [`Draw_Zoom_Beam`](#draw_zoom_beam): the same code as in `M40790.C`.
- [`Step_Bitmap_Growth`](#step_bitmap_growth): the same code as in `M40790.C`.
- [`Reset_Bitmap_Growth`](#reset_bitmap_growth): the same code as in `M40790.C`.
- [`Save_Screen_Space_To_EMM`](#save_screen_space_to_emm): the same code as in `M40790.C`.
- [`Restore_Screen_Space_From_EMM`](#restore_screen_space_from_emm): the same code as in `M40790.C`.

## SD24E0.C

None of these routines programs a port, an interrupt or DOS itself, so the file needs no number of HARDWARE.INC. Draw_Map_Terrain and Build_Cartographer_Map read the terrain tiles' pictures out of the EMS page frame (segment emm_page_frame), after EMM_Map_Four_Pages_Multiple has mapped the tile's four logical pages into it, in inline assembly; the other routines are the game's own logic.

The far routines take their arguments in C order on the stack: after push bp; mov bp, sp the first is at [bp+6], the next at [bp+8] and so on. Each may change AX, BX, CX, DX, ES and the flags, as Borland's convention allows, and keeps SI, DI, DS and BP.

- <a id="reset_map_draw"></a>**`Reset_Map_Draw`**: Forgets the map window's last position, so that the next Draw_Map_Window redraws every square.
- <a id="save_map_draw_state"></a>**`Save_Map_Draw_State`**: Saves the map window's last position and redraw countdown for Restore_Map_Draw_State, then forgets the last x, so that the next Draw_Map_Window (Redraw_Map_Around_Square's 3 x 3 block over the map view) redraws every square.
- <a id="restore_map_draw_state"></a>**`Restore_Map_Draw_State`**: Restores the map window's last position and redraw countdown that Save_Map_Draw_State saved.
- <a id="draw_map_window"></a>**`Draw_Map_Window`**: Draws a window of the overland map, width x height squares from (map_x, map_y) on plane at (screen_x, screen_y), layer by layer: terrain, minerals, Corruption and specials, roads, cities, towers, lairs, units, node auras and unexplored edges; then it advances the animations.
- <a id="draw_map_terrain"></a>**`Draw_Map_Terrain`**: Draws the terrain of the map window, width x height squares from (map_x, map_y) on plane at (screen_x, screen_y): each explored square's tile picture out of EMS (only animated tiles unless redraw_all_squares), each unexplored one black; debug_landmasses also prints landmass and x.
- <a id="advance_map_animation"></a>**`Advance_Map_Animation`**: Every second call (animation_toggle), advances the map's animation frames: terrain (terrain_frame, 0-3), node auras (node_aura_frame, 0-29999) and enchanted roads (enchanted_road_frame, 0-5).
- <a id="draw_map_unexplored_edges"></a>**`Draw_Map_Unexplored_Edges`**: Draws the edges of unexplored land over the map window: on each partly explored square (square_explored 1-14; 0 unexplored, 15 fully explored) its edge picture, only on animated tiles unless redraw_all_squares.
- <a id="draw_map_cities"></a>**`Draw_Map_Cities`**: Draws the cities on explored squares in or beside the map window, clipped to it: walled or not, larger with population, their colours 0xD6-0xDA turned to the owner's banner shades (0x33-0x37 for neutral).
- <a id="draw_map_towers"></a>**`Draw_Map_Towers`**: Draws the six towers on explored squares of the map window, on either plane: a cleared one with its colours 0xE0-0xE4 turned to the banner colour of the wizard who cleared it.
- <a id="draw_map_lairs"></a>**`Draw_Map_Lairs`**: Draws the lairs still standing on explored squares of the map window, each by its type, from Mysterious Cave to Fallen Temple; towers and nodes (types 0-3) have their own pictures.
- <a id="draw_map_node_auras"></a>**`Draw_Map_Node_Auras`**: Draws the node auras in the map window while Show Node Owners is on: each explored aura square of an owned node in its owner's banner colour, and a warped node's own square shimmering (Warp Node).
- <a id="draw_map_corruption_and_specials"></a>**`Draw_Map_Corruption_And_Specials`**: Draws Corruption, Wild Game (not under a city; SPECIAL_WILD_GAME_OVERLAY adds a second picture) and Nightshade on the explored squares of the map window.
- <a id="draw_map_minerals"></a>**`Draw_Map_Minerals`**: Draws the minerals, the terrain specials Iron Ore to Crysx Crystals (square_terrain_specials' low nibble, 1-9), on the explored squares of the map window where no city stands.
- <a id="draw_map_roads"></a>**`Draw_Map_Roads`**: Draws the roads on the explored squares of the map window: from each square with a road, one picture toward each neighbour with a road too; enchanted roads (Enchant Road) animate.
- <a id="draw_map_units"></a>**`Draw_Map_Units`**: Draws the unit shown on each square of the map window, as Fill_Map_View_Squares chose it in map_view_squares; cities' and nodes' entries there (1000 up) are skipped.
- <a id="build_minimap"></a>**`Build_Minimap`**: Builds the minimap in the picture at segment picture: width x height squares from (map_x, map_y) on plane, a pixel each, explored terrain and cities in their owners' colours; show_mark marks square (mark_x, mark_y) in white.
- <a id="build_cartographer_map"></a>**`Build_Cartographer_Map`**: Builds the Cartographer's map of plane for Draw_Cartographer_Map, 4 x 4 grey pixels a square, in the space block at segment buffer_seg: a 256-byte grey map of the palette at buffer_seg:0, then at buffer_seg + 0x10 the 240 x 160 bitmap, sampled from each explored square's terrain picture, with unexplored squares and the unexplored edges of partly explored ones black (colour 0).
- [`Square_Is_Ocean_Or_Shore`](#square_is_ocean_or_shore): the same code as in `M364B0.C`.

## SD5A00.C

- <a id="allocate_and_set_up_combat_map"></a>**`Allocate_And_Set_Up_Combat_Map`**: Allocates a battle's combat buffers and sets up the combat map for the overland square (x, y, plane); nothing in the game calls it.
- <a id="draw_combat_map"></a>**`Draw_Combat_Map`**: Draws the combat map over the background kept on page 2: readies each battle unit's figure picture, draws the animated terrain square by square (mud, rivers, ocean, nodes, roads, Floating Island, city ground, a spell's square animation), the mouse and active unit's square cursors, steps the animation frames, and draws the combat draw list over it.
- <a id="draw_combat_draw_list"></a>**`Draw_Combat_Draw_List`**: Draws the combat draw list in its sorted order: unit figures with their hit animation, still pictures and the terrain decorations and features (from the TILEXXX EMM pages), then missiles and spell effects on top.
- <a id="randomize_figure_hit_frames"></a>**`Randomize_Figure_Hit_Frames`**: Gives every figure's hit animation a random start, 0-3 in figure_hit_frames; nothing calls it, Start_Battle_Unit_Hit_Animation does the same itself.
- <a id="add_combat_decorations"></a>**`Add_Combat_Decorations`**: Adds the combat map's terrain decorations to the combat draw list.
- <a id="add_combat_terrain_features"></a>**`Add_Combat_Terrain_Features`**: Adds the combat map's terrain features to the combat draw list.
- <a id="add_combat_structures"></a>**`Add_Combat_Structures`**: Adds the combat map's structures to the combat draw list: the outpost, fortress, lair or nature node picture at its centre, a city's houses, then the far and the near sections of the City Walls, Wall of Darkness and Wall of Fire that stand.
- <a id="add_combat_city_walls"></a>**`Add_Combat_City_Walls`**: Adds the city walls to the combat draw list, rising while Wall of Stone's animation plays, else each section standing or broken: near_side 0 the far sections 0-6, 1 the near sections 7-11.
- <a id="add_combat_wall_of_darkness"></a>**`Add_Combat_Wall_Of_Darkness`**: Adds the Wall of Darkness to the combat draw list, rising while its animation plays: near_side 0 the far sections 0-6, 1 the near sections 7-13.
- <a id="add_combat_wall_of_fire"></a>**`Add_Combat_Wall_Of_Fire`**: Adds the Wall of Fire to the combat draw list, rising while its animation plays: near_side 0 the far sections 0-6, 1 the near sections 7-13.
- <a id="add_combat_vortexes"></a>**`Add_Combat_Vortexes`**: Adds the Magic Vortexes to the combat draw list, each move_frame eighths of the way from its square to the one it moves to.
- <a id="add_combat_figure"></a>**`Add_Combat_Figure`**: Adds figure figure_idx of a battle unit to the combat draw list, at its place in the square's formation of formation_size (1-8, the unit's full number of figures), move_step eighths of the way to the square it faces and facing it; the first figures_hit figures step through their hit animation (side 1 would count from figure_hit_frames[10]; the one caller passes side 0).
- <a id="add_combat_spell_effect"></a>**`Add_Combat_Spell_Effect`**: Adds the picture of the combat spell shown over a battle unit (a combat_spell_pictures index, as Set_Combat_Spell_Effect gives it) to the combat draw list, moving with the unit.
- <a id="clear_combat_draw_list"></a>**`Clear_Combat_Draw_List`**: Empties the combat draw list before the combat scene is filled again, resetting its draw order.
- <a id="draw_figure_picture_to_bitmap"></a>**`Draw_Figure_Picture_To_Bitmap`**: Draws frame frame of figure picture set figure_pictures_idx's picture facing facing (0-7) into work_picture_buf, in player's banner colours, with realm's enchantment outline (none if -1).
- <a id="add_combat_missiles"></a>**`Add_Combat_Missiles`**: Adds the missiles in flight to the combat draw list, each progress percent of the way from its start to its target; those of pictures 1, 4 and 5 fly in an arc, drawn |progress - 50| / 4 pixels below the straight line, so that they are highest halfway.
- <a id="get_combat_figure_position"></a>**`Get_Combat_Figure_Position`**: Stores in *x and *y where figure figure_idx of a unit of num_figures (1..8) figures stands, in pixels from its square's position.
- <a id="add_combat_draw_entry"></a>**`Add_Combat_Draw_Entry`**: Adds a picture at screen point (x, y) to the combat draw list, sorted in by the combat square and the place in it the point falls on; the anchors say how far up and left of the point it is drawn.
- <a id="sort_combat_draw_entry"></a>**`Sort_Combat_Draw_Entry`**: Sorts the new combat draw entry (num_combat_draw_entries) into combat_draw_order before the first entry whose sort_key is not below its own; one that sorts last keeps its place.
- <a id="reset_figure_emm_space"></a>**`Reset_Figure_EMM_Space`**: Maps the FIGUREX EMM pages of figure picture set figure_pictures_idx (0x638 paragraphs each, from EMM page idx * 3 / 2) and makes its space there empty again, so that it can be loaded or reread.
- <a id="reset_combat_tile_emm_space"></a>**`Reset_Combat_Tile_EMM_Space`**: Maps the TILEXXX EMM pages, which hold the combat terrain tiles, and makes the 0xBFF-paragraph space there empty again: its header gets the space signature and only itself used.
- <a id="unused_combat_draw_stub"></a>**`Unused_Combat_Draw_Stub`**: Does nothing, and nothing calls it: a stub.
- <a id="draw_battle_unit_figure_bitmaps"></a>**`Draw_Battle_Unit_Figure_Bitmaps`**: Draws each battle unit still in combat into its figure_pictures bitmap, which the combat draw list draws for each of its figures: facing its facing square, at its walking, melee or standing frame, coloured as Draw_Figure_Picture_To_Bitmap does, with its picture effect and highlighted under the mouse.
- <a id="empty_combat_end_hook"></a>**`Empty_Combat_End_Hook`**: Does nothing: a stub, called once as a combat ends.

## SD89F0.C

- <a id="set_up_combat_map"></a>**`Set_Up_Combat_Map`**: Sets up the combat map for a battle at the overland square (x, y, plane): finds the city, fortress, tower, node or lair there, its roads and terrain, loads the terrain's pictures, builds the map from a random seed the square fixes (unless skip_combat_map_build) and draws its background.
- <a id="build_combat_map"></a>**`Build_Combat_Map`**: Builds the combat map: the site's structure, a city's houses and walls, its Wall of Fire and Wall of Darkness, then the terrain (on water, sea and any Floating Islands), roads, tiles, move costs, decorations and terrain features. site_kind: 0 open land, 1 outpost, 2 city, 3 city with fortress, 4 tower, 5-7 chaos, nature, sorcery node, 8-14 lairs; terrain_kind: 0 water, 1 grasslands, swamp or river
- <a id="scatter_combat_decorations"></a>**`Scatter_Combat_Decorations`**: Scatters the combat map's decorations, more on forest, fewer on desert, in clusters on open squares free of roads, structures and walls; each makes its square's walking cost 1 dearer, up to 4.
- <a id="place_combat_terrain_features"></a>**`Place_Combat_Terrain_Features`**: Places the combat map's terrain features, more on mountains and tundra, one by one on open squares free of roads, structures and walls; each makes its square's walking cost 1 dearer, up to 4.
- <a id="lay_combat_roads"></a>**`Lay_Combat_Roads`**: Lays the combat map's roads: if the battle's overland square has one, a winding road from the middle (a city's houses) to each edge whose overland neighbours have one, road_flags giving the 3x3 squares around it as Lay_Combat_River's river_flags do.
- <a id="lay_combat_river"></a>**`Lay_Combat_River`**: Lays a river (terrain 3) across the combat map when river_flags, the 3x3 overland squares around the battle's ([4] its own, [1] north, [5] east), marks its own: a random walk east and north if it marks E, NE, W or SW, else east and south if NW, N, S or SE.
- <a id="fill_combat_terrain_gaps"></a>**`Fill_Combat_Terrain_Gaps`**: Fills the one-square gaps in the combat map's patches of terrain 2: over 10 passes, an open square between two terrain-2 squares, left and right or above and below, becomes terrain 2.
- <a id="trim_combat_rough_ground"></a>**`Trim_Combat_Rough_Ground`**: Trims the combat map's rough ground (terrain 1): over 8 passes, a rough square next to a terrain-2 square or on a road becomes open; at any site but open land (site_kind != 0) so do the rough squares of the middle block, rows 10-13, columns 5-8, where its buildings stand.
- <a id="set_combat_map_tiles"></a>**`Set_Combat_Map_Tiles`**: Picks each combat square's tile picture from its terrain and its neighbours': plain ground, its edges next to terrain 2, terrain 2, rough ground in 16 shapes by which sides adjoin more, the river's joined pieces, ocean (4) and terrain 5. terrain_kind (Set_Up_Combat_Map's) goes unused.
- <a id="set_combat_move_costs"></a>**`Set_Combat_Move_Costs`**: Sets the combat map's four move cost grids from each square's terrain, roads and Floating Islands, makes the corners off the diamond-shaped battlefield impassable and, except on open land or at a city (structure 0 or 2), the middle square (6, 11) too, where the outpost, fortress, tower, node or lair stands. site_kind and city_walls go unused.
- <a id="scatter_combat_terrain"></a>**`Scatter_Combat_Terrain`**: Scatters num_patches patches of the given terrain over the combat map: each a random walk of base_steps + 1 to base_steps + step_range steps from a random square, kept on the grid.
- <a id="combat_square_to_screen"></a>**`Combat_Square_To_Screen`**: Gives the screen position of a point of combat square (x, y): its top corner, moved (sub_x, sub_y) eighths of a square along its sides, so that (4, 4) is its centre.
- <a id="apply_earth_to_mud"></a>**`Apply_Earth_To_Mud`**: Earth to Mud: turns the squares of terrain 0 or 2 in the 5x5 around combat square (x, y) to mud, which costs 12 to cross by any movement but flying.
- <a id="screen_to_combat_square_x"></a>**`Screen_To_Combat_Square_X`**: Gives the x of the combat square at screen position (screen_x, screen_y).
- <a id="screen_to_combat_square_y"></a>**`Screen_To_Combat_Square_Y`**: Gives the y of the combat square at screen position (screen_x, screen_y).
- <a id="screen_to_combat_x_and_offset"></a>**`Screen_To_Combat_X_And_Offset`**: Gives the x of the combat square at screen position (screen_x, screen_y) and, in *sub_x, how many sixteenths of the square along x the position lies into it.
- <a id="screen_to_combat_y_and_offset"></a>**`Screen_To_Combat_Y_And_Offset`**: Gives the y of the combat square at screen position (screen_x, screen_y) and, in *sub_y, how many sixteenths of the square along y the position lies into it.
- <a id="load_world_data_space"></a>**`Load_World_Data_Space`**: Loads the world data space (cities, map squares) back from COMBAT.TMP, where Save_World_Data_Space saved it before a screen that loaded its pictures there.
- <a id="save_world_data_space"></a>**`Save_World_Data_Space`**: Saves the world data space (cities, map squares) to COMBAT.TMP, so that diplomacy, combat, the Spell of Mastery or a victory scene can load pictures and music there; Load_World_Data_Space loads it back.

## SDBC80.C

- <a id="find_combat_path"></a>**`Find_Combat_Path`**: Finds the cheapest combat path from (from_x, from_y) to (to_x, to_y) over combat_move_costs, a diagonal step costing 1 more: its squares after the start in combat_path_x and combat_path_y, their number in combat_path_length (0 if there is none), and each square's cost from the start in combat_path_costs.
- <a id="mark_combat_reach"></a>**`Mark_Combat_Reach`**: Marks in combat_path_from_cells (1, else 0) the squares a battle unit at (from_x, from_y) with moves left can move to over combat_move_costs, diagonal steps costing no more: those it reaches having spent less than moves before entering them. combat_path_costs keeps each square's cost from the start.

## SDC440.C

- <a id="ai_pick_research_spell"></a>**`AI_Pick_Research_Spell`**: A computer wizard picks the spell to research among its research_spells, by chance, the cheaper to research the likelier, favouring AI groups it knows no spell of.
- <a id="ai_pick_overland_spell"></a>**`AI_Pick_Overland_Spell`**: A computer wizard picks the overland spell to cast next: the kind by chance (AI_Pick_Spell_Kind), then the spell of that kind; it casts nothing when a fiftieth of the cost exceeds a tenth of its mana plus its mana income.
- <a id="ai_pick_spell_kind"></a>**`AI_Pick_Spell_Kind`**: A computer wizard picks by weighted chance the kind of overland spell to cast this turn, as AI_Pick_Overland_Spell goes on: 0 none, 1 summoning, 2 spells on its own units, 3 spells on its own cities and lands, 4 Disenchant, 5 Disjunction, 6 Summoning Circle, 7 against its target wizard, 8 Enchantments that hinder other realms, 9 its other Enchantments, 10 Spell of Mastery.
- <a id="ai_list_known_spells"></a>**`AI_List_Known_Spells`**: Lists in ai_known_spells the spells the player knows, but for those of a fixed set of AI groups, and marks each listed spell's group in ai_known_spell_groups.
- <a id="ai_pick_summoning_spell"></a>**`AI_Pick_Summoning_Spell`**: A computer wizard picks the summoning to cast among those it knows, by weighted chance, the dearer creatures likelier; also Floating Island, a spirit to meld with nodes, the hero spells, Enchant Item and Create Artifact; lowered for realms an Enchantment hinders.
- <a id="ai_pick_unit_spell"></a>**`AI_Pick_Unit_Spell`**: The computer wizard's choice of a spell for its own units (most of them unit enchantments) or Enchant Road to cast, by fixed weights among those it knows, lowered for realms an Enchantment hinders; returns the spell number, or 0.
- <a id="ai_pick_opposing_enchantment"></a>**`AI_Pick_Opposing_Enchantment`**: The computer wizard's choice among the Enchantments that hinder other realms (Nature's Wrath, Life Force, Tranquility, Evil Omens) it knows, weighted by cost, lowered for realms an Enchantment hinders; returns the spell number, or 0.
- <a id="ai_pick_enchantment"></a>**`AI_Pick_Enchantment`**: The computer wizard's choice of an Enchantment it lacks, or of Great Unsummoning, Spell Binding or Death Wish, weighted by cost, lowered for realms an Enchantment hinders; returns the spell number, or 0.
- <a id="ai_pick_hostile_spell"></a>**`AI_Pick_Hostile_Spell`**: The computer wizard's choice of a spell against another wizard's cities, nodes, units or mana, weighted by cost; the city spells, Corruption, Raise Volcano and Warp Node only once it knows of a city.
- <a id="ai_pick_city_spell"></a>**`AI_Pick_City_Spell`**: The computer wizard's choice of a spell on its own cities or lands (a city enchantment, Move Fortress, Transmute or Change Terrain) among those it knows that have a target now, by fixed or turn-based weights, lowered for realms an Enchantment hinders; returns the spell number, or 0.
- <a id="ai_life_spells_opposed"></a>**`AI_Life_Spells_Opposed`**: Returns 1 if any wizard has Evil Omens, which hinders Life spells, else 0.
- <a id="ai_chaos_spells_opposed"></a>**`AI_Chaos_Spells_Opposed`**: Returns 1 if any wizard has Tranquility or Nature's Wrath, which hinder Chaos spells, else 0.
- <a id="ai_death_spells_opposed"></a>**`AI_Death_Spells_Opposed`**: Returns 1 if any wizard has Life Force or Nature's Wrath, which hinder Death spells, else 0.
- <a id="ai_nature_spells_opposed"></a>**`AI_Nature_Spells_Opposed`**: Returns 1 if any wizard has Evil Omens, which hinders Nature spells, else 0 (as AI_Life_Spells_Opposed).
- <a id="ai_pick_disenchant"></a>**`AI_Pick_Disenchant`**: Returns the Disenchant the player knows, Disenchant True before Disenchant Area, else 0.
- <a id="ai_pick_disjunction"></a>**`AI_Pick_Disjunction`**: Returns the Disjunction the player knows, Disjunction True before Disjunction, else 0.
- <a id="ai_find_wall_of_stone_city"></a>**`AI_Find_Wall_Of_Stone_City`**: Wall of Stone's target: stores in *city the player's most valuable city without City Walls and returns 1; returns 0 if there is none.
- <a id="ai_find_transmute_square"></a>**`AI_Find_Transmute_Square`**: Transmute's target: of the squares within 2 of the player's cities, takes one with Iron Ore, Coal or Silver Ore (or more, see the BUG below) by the most valuable city, stores its x, y and plane and returns 1; returns 0 if there is none.
- <a id="ai_find_change_terrain_square"></a>**`AI_Find_Change_Terrain_Square`**: Change Terrain's target: of the Desert and Swamp squares within 2 of the player's cities, takes one by the most valuable city, stores its x, y and plane and returns 1; returns 0 if there is none.
- <a id="ai_find_move_fortress_city"></a>**`AI_Find_Move_Fortress_City`**: Move Fortress's target: stores in *city the player's city whose own units are the strongest, if stronger than the fortress city's, and returns 1; returns 0 if there is none.
- <a id="ai_find_flying_fortress_city"></a>**`AI_Find_Flying_Fortress_City`**: Flying Fortress's target: stores in *city the player's fortress city and returns 1 if that city already has Flying Fortress (see the BUG below), else returns 0.
- <a id="ai_find_earth_gate_city"></a>**`AI_Find_Earth_Gate_City`**: Earth Gate's target: stores in *city the player's most valuable city without Earth Gate and returns 1; returns 0 if there is none.
- <a id="ai_find_gaias_blessing_city"></a>**`AI_Find_Gaias_Blessing_City`**: Gaia's Blessing's target: stores in *city the player's most valuable city without Gaia's Blessing and returns 1; returns 0 if there is none.
- <a id="ai_find_wall_of_fire_city"></a>**`AI_Find_Wall_Of_Fire_City`**: Wall of Fire's target: stores in *city the player's most valuable city without Wall of Fire and returns 1; returns 0 if there is none.
- <a id="ai_find_wall_of_darkness_city"></a>**`AI_Find_Wall_Of_Darkness_City`**: Wall of Darkness's target: stores in *city the player's most valuable city without Wall of Darkness and returns 1; returns 0 if there is none.
- <a id="ai_find_heavenly_light_city"></a>**`AI_Find_Heavenly_Light_City`**: Heavenly Light's target: stores in *city the player's most valuable city without Heavenly Light and returns 1; returns 0 if there is none.
- <a id="ai_find_altar_of_battle_city"></a>**`AI_Find_Altar_Of_Battle_City`**: Altar of Battle's target: stores in *city the player's most valuable city without Altar of Battle and returns 1; returns 0 if there is none.
- <a id="ai_find_stream_of_life_city"></a>**`AI_Find_Stream_Of_Life_City`**: Stream of Life's target: stores in *city the player's most valuable city without Stream of Life and returns 1; returns 0 if there is none.
- <a id="ai_find_inspirations_city"></a>**`AI_Find_Inspirations_City`**: Inspirations' target: stores in *city the player's most valuable city without Inspirations and returns 1; returns 0 if there is none.
- <a id="ai_find_prosperity_city"></a>**`AI_Find_Prosperity_City`**: Prosperity's target: stores in *city the player's most valuable city without Prosperity and returns 1; returns 0 if there is none.
- <a id="ai_pick_astral_gate_city"></a>**`AI_Pick_Astral_Gate_City`**: The computer wizard's Astral Gate target: of owner's cities without Astral Gate, stores the one with the highest ai_city_own_value in *city and returns 1; returns 0 if there is none.
- <a id="ai_pick_dark_rituals_city"></a>**`AI_Pick_Dark_Rituals_City`**: The computer wizard's Dark Rituals target: of owner's cities with a Temple (built or replaced) and without Dark Rituals, stores the one with the highest ai_city_own_value in *city and returns 1; else 0.
- <a id="ai_pick_cloud_of_shadow_city"></a>**`AI_Pick_Cloud_Of_Shadow_City`**: The computer wizard's Cloud of Shadow target: of owner's cities without Cloud of Shadow, stores the one with the highest ai_city_own_value in *city and returns 1; returns 0 if there is none.
- <a id="ai_pick_spell_ward_city"></a>**`AI_Pick_Spell_Ward_City`**: The computer wizard's Spell Ward target: owner's most valuable city that lacks the ward against the human player's (wizard 0's) first realm, else second, else one time in 10 a random ward.
- <a id="ai_pick_consecration_city"></a>**`AI_Pick_Consecration_City`**: The computer wizard's Consecration target: when the human player's (wizard 0's) first or second realm is Death or Chaos, else one time in 10, stores in *city owner's most valuable city without Consecration and returns 1; else returns 0.
- <a id="unused_debug_list_known_spells"></a>**`Unused_Debug_List_Known_Spells`**: Debugging aid, called nowhere: lists the names of the spells a wizard knows down the screen, one per line, and waits for a key.
- <a id="ai_quit_spell_not_found"></a>**`AI_Quit_Spell_Not_Found`**: Quits with "<spell> could not be found for CP." when the computer player has no target routine for the spell; with debugging disabled it returns 0 instead and the caller goes on.
- <a id="ai_cancel_harmful_enchantments"></a>**`AI_Cancel_Harmful_Enchantments`**: Each turn a computer wizard cancels its Enchantments that work against its own realms (Eternal Night unless Death, Evil Omens if Life or Nature, Chaos Surge unless Chaos, Tranquility if Chaos, Life Force if Death), and all of them once its mana runs out.
- <a id="ai_pick_city_spell_target"></a>**`AI_Pick_City_Spell_Target`**: The computer player's target city for a city spell: for target kind 5 (its own city) the spell's own picker; for kind 6 (an enemy city: a curse, Earthquake or Call the Void) the city it knows of with the highest ai_city_enemy_value that has no Consecration, ward or the curse already.
- <a id="wizard_knows_any_city"></a>**`Wizard_Knows_Any_City`**: Returns 1 if the player knows of any city (its bit in known_to_wizards), else 0.
- <a id="ai_pick_unit_spell_target"></a>**`AI_Pick_Unit_Spell_Target`**: The computer player's target unit for a unit spell (target kind 0): passes the spell's enchantment bit and limits to AI_Pick_Unit_Enchantment_Target, which stores the unit in *unit.
- <a id="ai_pick_unit_enchantment_target"></a>**`AI_Pick_Unit_Enchantment_Target`**: The computer wizard's unit spell target: in player's strongest group outside its cities (else the group at its fortress), stores in *unit the unit with the highest upkeep that lacks enchantment_bit and passes the filters, and returns 1; returns 0 if there is none.
- <a id="ai_pick_warp_node_target"></a>**`AI_Pick_Warp_Node_Target`**: The computer wizard's Warp Node target: picks the human player (wizard 0) one time in 2, else another wizard, stores in *node that wizard's most powerful node that is already warped (see the BUGs below) and returns 1; else returns 0.
- <a id="ai_pick_enemy_enchantment"></a>**`AI_Pick_Enemy_Enchantment`**: The computer player's target for Spell Binding, Disjunction or Disjunction True: weighs each other wizard's Enchantments by the player's realms and stores the wizard and enchantment index with the highest weight in *wizard and *enchantment.
- <a id="ai_pick_square_spell_target"></a>**`AI_Pick_Square_Spell_Target`**: The computer player's target square for a spell cast on a map square: the spell's own picker stores x, y and plane and gives 1, or 0 if none. target_kind is not used.
- <a id="ai_pick_enemy_group_square"></a>**`AI_Pick_Enemy_Group_Square`**: The computer wizard's Ice Storm, Fire Storm, Black Wind or Stasis target: stores the square of the strongest enemy group within 2 squares of one of owner's cities (3 with City Walls, 5 with an Oracle) or units, and returns 1; else 0.
- <a id="ai_pick_floating_island_square"></a>**`AI_Pick_Floating_Island_Square`**: The computer wizard's Floating Island target: picks one of owner's cities at random (up to 200 tries), then looks along the four straight lines from it, 0 to 9 squares out, for a square that takes a Floating Island; stores that square and returns 1, else 0.
- <a id="ai_pick_enchant_road_square"></a>**`AI_Pick_Enchant_Road_Square`**: The computer wizard's Enchant Road target: of the cities its units stand in, the one with the strongest garrison (ai_city_own_strength) that has a road but no enchanted road; stores its square and returns 1, else 0. owner is copied but unused.
- <a id="ai_pick_disenchant_square"></a>**`AI_Pick_Disenchant_Square`**: The computer wizard's Disenchant True or Disenchant Area target: one time in 2 a human player's (wizard 0's) city with Flying Fortress, else owner's most powerful warped node, else owner's most valuable city under Chaos Rift, Evil Presence, Cursed Lands or Famine, else the costliest enchanted unit of the human player on the landmass of owner's fortress.
- <a id="ai_pick_enemy_land_square"></a>**`AI_Pick_Enemy_Land_Square`**: The computer wizard's Corruption or Raise Volcano target (spell): of the enemy cities owner knows of, the most valuable one with a land square within 2 (not a corner of the 5x5) that is no volcano and has no corruption, nor for Raise Volcano a mountain, hills, river or node, found in 25 random tries; stores that square and returns 1, else 0.
- <a id="unused_ai_pick_enemy_flat_square"></a>**`Unused_AI_Pick_Enemy_Flat_Square`**: Never called: as AI_Pick_Enemy_Land_Square does for Raise Volcano, but allowing rivers.
- <a id="ai_pick_plane_shift_square"></a>**`AI_Pick_Plane_Shift_Square`**: The computer wizard's Plane Shift target: of its groups (ai_own_groups) on Arcanus with a unit that can Create Outpost and not on the x, y of a city on either plane, stores the square of the strongest whose Myrror square takes it (sailable for a group with a transport, else land) and returns 1; else 0.
- <a id="ai_pick_natures_cures_square"></a>**`AI_Pick_Natures_Cures_Square`**: The computer wizard's Nature's Cures target: stores the square of owner's most damaged unit and returns 1; returns 0 if none of its units is damaged.
- <a id="ai_pick_wizard_spell_target"></a>**`AI_Pick_Wizard_Spell_Target`**: The computer player's target wizard for Drain Power, Subversion, Cruel Unminding or Spell Blast: one of the wizards it is hostile to (the first in its list one time in 2), stored in *wizard.
- <a id="ai_pick_spell_ward_target"></a>**`AI_Pick_Spell_Ward_Target`**: The computer player's Spell Ward target, with its arguments in the order of the other spell target pickers: as AI_Pick_Spell_Ward_City, the city in *city and the ward's realm in *realm.
- <a id="more_myrror_cities_than_human"></a>**`More_Myrror_Cities_Than_Human`**: Whether owner has more cities on Myrror than the human player (wizard 0): 1 if so, else 0.
- <a id="square_takes_floating_island"></a>**`Square_Takes_Floating_Island`**: Whether square x, y of plane takes a Floating Island: 1 for ocean and shore tiles (square_terrain mod 762, as Square_Is_Ocean_Or_Shore), save tiles 18 and 197-200; else 0.
- <a id="ai_pick_summoning_circle_city"></a>**`AI_Pick_Summoning_Circle_City`**: The computer wizard's Summoning Circle target: with the circle away from owner's fortress city, that city; else the most populous of owner's other cities on the landmass where others' cities (neutral ones too) most outnumber its own.
- <a id="summoning_circle_at_fortress"></a>**`Summoning_Circle_At_Fortress`**: Whether owner's Summoning Circle stands in its fortress city: 1 if so, else 0 (0 too if either square has no city).

## SE3F00.C

How the computer chooses what cities produce: a computer wizard's, a neutral city's, and the human player's under the Grand Vizier; and when a computer wizard buys production.

- <a id="ai_manage_city_production"></a>**`AI_Manage_City_Production`**: Each turn, for each city of computer `player` (5: the neutral player): chooses what it produces when it has nothing set, or now and then when on Trade Goods or Housing; else a wizard may buy it.
- <a id="ai_choose_city_production"></a>**`AI_Choose_City_Production`**: Chooses what computer wizard `player`'s city `city` produces: off the human player's landmass a building it lacks as its garrison grows, else Trade Goods by chance, else a weighted pick.
- <a id="ai_choose_neutral_production"></a>**`AI_Choose_Neutral_Production`**: Chooses what neutral city `city` produces: Barracks until it has them, else a weighted pick of its build choices, fighting units while its garrison is under a random 6 to 20, else buildings.
- <a id="ai_consider_buy_production"></a>**`AI_Consider_Buy_Production`**: Computer wizard `player` buys what its city `city` is producing if its gold exceeds the Buy price times a random 1 to 4 for settlers (Create Outpost), 4 to 8 for other units, 2 to 5 for a building.
- <a id="grand_vizier_choose_production"></a>**`Grand_Vizier_Choose_Production`**: Grand Vizier: chooses what the human player's city `city` produces, as AI_Choose_City_Production does for a computer wizard's, but never Trade Goods; an outpost is left as it is.

## SE51D0.C

- <a id="ai_give_unit_orders"></a>**`AI_Give_Unit_Orders`**: Gives computer wizard `player`'s units their orders for the turn: disbands what it cannot keep, moves groups off its fortress's plane by tower or Astral Gate, sends transports out to sea; then, landmass by landmass on both planes, sends out its settlers, engineers, melders and purifiers, attacks targets, gathers and crosses to each landmass's target and garrisons, and last steers its units and tra
- <a id="ai_send_strongest_to_target"></a>**`AI_Send_Strongest_To_Target`**: Sends the player's strongest free units on `landmass` to its target square, once they make up a full group there (or the landmass is one to settle, a staging target or without targets: status 3, 5 or 6); with 9 units at the target, a 1 in 20 chance first replans the landmass (AI_Replan_Landmass).
- <a id="ai_send_garrisons"></a>**`AI_Send_Garrisons`**: Garrisons the player's cities on `landmass` of `plane`, or else its unguarded nodes, with the units of the AI's groups in the open (types 0 and 1) not at the landmass's target, each to the nearest site still wanting units; units with Construction, Create Outpost or Meld With Node stay.
- <a id="ai_move_units_at_sea"></a>**`AI_Move_Units_At_Sea`**: If the player has a target landmass on `plane`, sends there the idle units at sea that fly, cross water or are non corporeal (not transports or units with Meld With Node), then removes every group stranded at sea: no unit of it under orders, and none, not even a transport, able to cross.
- <a id="ai_move_transports_at_sea"></a>**`AI_Move_Transports_At_Sea`**: Steers the player's transports at sea on `plane`: a loaded one not under way lands its units on a free square beside it (if it carries Settlers, of the new landmass, or of one to settle with no one else's units within 5 squares; else of the target landmass or one with no own or allied city) or sails toward the new or target landmass; an empty one sails to the nearest pickup point with room.
- <a id="ai_send_groups_to_targets"></a>**`AI_Send_Groups_To_Targets`**: Sends each of the AI's groups in the open (type 1) on `landmass` with no unit under orders to attack the best target it can take (AI_Pick_Group_Target).
- <a id="ai_gather_groups_at_target"></a>**`AI_Gather_Groups_At_Target`**: Gathers the AI's groups in the open (type 1) on `landmass` at its target square, as many units as the group standing there has room for of 9 (none if no group stands there), and boards the rest onto transports lying beside them.
- <a id="ai_send_water_crossers"></a>**`AI_Send_Water_Crossers`**: Sends the units of the AI's groups in the open (types 0 and 1) off the player's target landmass on `plane` that fly or cross water, but those with Meld With Node, to its target.
- <a id="ai_group_gather_and_embark"></a>**`AI_Group_Gather_And_Embark`**: Sends up to `room` units of AI group `group` to target_x, target_y, unless it stands there, making the water beside the target a pickup point; then, with the player's units on the water beside the group, holds the transports there and boards the group's units onto the last of those squares while the transports have room.
- <a id="ai_list_landmass_targets"></a>**`AI_List_Landmass_Targets`**: Lists the player's targets on `landmass` of `plane` in ai_target_x (AI_Add_Target), each with the strength guarding it and a value: fortresses and cities of wizards of hostility 3 and up and neutral cities, worth ten times as much where the player is at war with their wizard; units in the open of wizards not at peace with it; nodes of wizards of hostility 2 and up, or unowned and guarded; standing
- <a id="ai_add_target"></a>**`AI_Add_Target`**: Adds x, y to the AI's target list (ai_target_x), with the strength guarding it and its value, while the list holds fewer than 25.
- <a id="ai_pick_group_target"></a>**`AI_Pick_Group_Target`**: Picks the target (ai_target_x) best worth AI group `group` at x, y attacking: one guarded by less than 4/3 of its strength (Unit_Rating / 10), of the highest value for its distance, by a path if the group got stuck on its last move.
- <a id="ai_list_landmass_groups"></a>**`AI_List_Landmass_Groups`**: Gathers the player's units on `landmass` (0: at sea) of `plane` into AI groups by square (types: 1 in the open, 3 on a city or other site, 4 the fortress; 0 a lone unit), units under orders leaving an empty slot, and counts those at or bound for the landmass's target; an attacking group (order 16) goes on to the nearest enemy units, or with none left is released.
- <a id="ai_nearest_enemy_group_square"></a>**`AI_Nearest_Enemy_Group_Square`**: Finds the square of `landmass` nearest AI group `group` holding units of a wizard not at peace with the player, off any city, lair or node (ai_square_threats); returns 1 with it in *x_out, *y_out, else 0.
- <a id="ai_halt_near_weak_cities"></a>**`AI_Halt_Near_Weak_Cities`**: Halts each of the AI's own groups (ai_own_groups) under a go to order that stands within a square of another's city on `plane` holding fewer than 4 units: clears its units' orders and the group's, to be given new ones.
- <a id="ai_disband_unaffordable_units"></a>**`AI_Disband_Unaffordable_Units`**: Disbands the computer player's units its income cannot keep: while its food or gold per turn (Wizard_Net_Income) falls short, its lowest-rated normal unit or hero on land, rated double on a landmass whose ai_landmass_surplus is exactly 0, each counted as 1 food and its gold upkeep; then, while its mana falls short, likewise its fantastic units, each counted as its upkeep.
- <a id="ai_move_groups_off_home_plane"></a>**`AI_Move_Groups_Off_Home_Plane`**: Moves each of the computer player's groups (ai_own_groups) on its fortress's plane that stands on a tower or in its own city under Astral Gate, and may change planes there, to the other plane, with every unit on that square.
- <a id="ai_send_transports_to_sea"></a>**`AI_Send_Transports_To_Sea`**: Sends the transports of each of the AI's groups not yet given orders that stands on land, as in a city, out to a square of water beside it.
- <a id="ai_send_noncombat_units_out"></a>**`AI_Send_Noncombat_Units_Out`**: Sends the noncombat units of the AI's groups on a city or other site (types 3 and 4) out to an empty land square beside it: those with Create Outpost or Construction, and those with Meld With Node unless they stand on a node of `plane`.
- <a id="ai_list_strongest_units"></a>**`AI_List_Strongest_Units`**: Lists the AI's nine strongest units free to send out (ai_strongest_units) and its nine strongest that can fly or cross water (ai_water_crosser_units), from the AI groups on the current landmass: all of a lone unit or a group in the open (unless its first unit is already on its way), and all but five of a group on a city or other site, or at its fortress before turn 100.
- <a id="ai_add_strongest_of_group"></a>**`AI_Add_Strongest_Of_Group`**: Adds the up to `max_units` strongest combat units of AI group `group` (none with Construction, Create Outpost, Meld With Node or a transport's room; rated Unit_Rating / 10) to the AI's nine strongest units, and those that can fly or cross water to its nine strongest water crossers, each list kept sorted strongest first.
- <a id="ai_send_melders"></a>**`AI_Send_Melders`**: Sends each of the AI's units with Meld With Node to the nearest node on its plane not `player`'s, unguarded (ai_square_threats exactly AI_THREAT_SITE), on a landmass of plan status 1 (held) or 5 and up, or with one of player's units on it; a unit standing on it melds (AI_Order_Meld).
- <a id="ai_send_settlers"></a>**`AI_Send_Settlers`**: Sends out the units with Create Outpost in the player's AI groups on `landmass`: each settles where it stands at a chance in 5 its wizard's objective sets (Expansionist most), if the site is good and, from turn 100, no other's units are within 3 squares (or 1 in 5); else crosses at a tower (AI_Find_Crossing_Tower), goes to the landmass's best city site for its distance, or heads for a new landmass
- <a id="ai_send_purifiers"></a>**`AI_Send_Purifiers`**: Finds the first corrupted square of `landmass` on `plane` free of others' units that has within 2 squares an unguarded site (ai_square_threats exactly AI_THREAT_SITE: one of the player's cities, or a node or lair, with no other's units or guards); returns 0 if there is none.
- <a id="ai_send_engineers"></a>**`AI_Send_Engineers`**: Sends each unit with Construction in the AI's groups to the nearest city on its plane, of any owner (on `landmass` unless its group crosses water); within a square of it, has the unit build a road (AI_Order_Build_Road) to the nearest city of that city's landmass not yet joined to it by road.
- <a id="ai_order_go_to"></a>**`AI_Order_Go_To`**: Orders the unit to go to x, y and takes it out of AI group `group` (its ai_group_units slot `slot`): order 16 (move, to attack) onto others' units away from any city, lair or node, else 3 (go to).
- <a id="ai_order_settle"></a>**`AI_Order_Settle`**: Orders the unit to settle (order 10) and takes it out of its AI group slot.
- <a id="ai_order_build_road"></a>**`AI_Order_Build_Road`**: Orders the unit to build a road from where it stands to x, y (order 2) and takes it out of its AI group slot.
- <a id="ai_order_wait"></a>**`AI_Order_Wait`**: Orders the unit to wait for 10 turns (AI order 11, counted in dest_x) and takes it out of its AI group slot.
- <a id="ai_order_meld"></a>**`AI_Order_Meld`**: Orders the unit to meld with the node it stands on (order 9) and takes it out of its AI group slot.
- <a id="ai_order_purify"></a>**`AI_Order_Purify`**: Orders the unit to purify its square for up to 20 turns (order 8, counted in dest_x) and takes it out of its AI group slot.
- <a id="other_unit_nearby"></a>**`Other_Unit_Nearby`**: Returns 1 if a unit not of `player` stands on `plane` within `range` squares of x, y, else 0.
- <a id="other_unit_nearby_on_landmass"></a>**`Other_Unit_Nearby_On_Landmass`**: As Other_Unit_Nearby, counting only units on a square of `landmass`.
- <a id="ai_find_crossing_tower"></a>**`AI_Find_Crossing_Tower`**: Finds the nearest of `player`'s towers on the unit's landmass for it to cross to the other plane from the home plane; returns 1 with its square in *tower_x, *tower_y, or 0 under Planar Seal, off the home plane, with the unit on a tower, or where the landmass beyond has plan status 2 (contested) or 4 (avoid).
- <a id="ai_send_settlers_to_new_landmass"></a>**`AI_Send_Settlers_To_New_Landmass`**: Sends a unit with Create Outpost at x, y toward the player's new landmass to settle on its plane (ai_new_landmass_arcanus), if there is one: straight there if it flies or crosses water; else to a free land square by the nearest coast, or from beside water onto a transport next to it, or with none there has it wait and makes the water a pickup point.
- <a id="ai_add_pickup_point"></a>**`AI_Add_Pickup_Point`**: Adds x, y on `plane` to the AI's transport pickup points (ai_pickup_x), unless it is there already or the list holds 15.
- <a id="ai_tower_worth_crossing"></a>**`AI_Tower_Worth_Crossing`**: Whether the player's units should pass through the tower at x, y on `plane`: returns 1 if the landmass it leads to on the other plane holds a neutral or hostile city (unless the player's plan holds it or avoids it, status 1 or 4) or more than 10 squares (unless the plan is to settle it, status 3), else 0.
- <a id="ai_replan_landmass"></a>**`AI_Replan_Landmass`**: Replans the player's landmass `landmass` of `plane` at once, as AI_Update_Landmass_Plans replans them all: clears the orders of its units without Construction, rates it held, contested, to settle or to avoid (status 1 to 4) by the cities and the cost of the units on it, and picks a free target square for it anew.

## SEBF00.C

- <a id="run_load_save_screen"></a>**`Run_Load_Save_Screen`**: Runs the in-game load/save screen (the Game button): the 8 save slots, named by the player, with Load, Save, Quit (to MAGIC.EXE), Settings and OK.
- <a id="draw_load_save_screen"></a>**`Draw_Load_Save_Screen`**: Draws the in-game load/save screen (Run_Load_Save_Screen's redraw routine): the used save slots' boxes, the buttons (Load greyed until a saved game is chosen, Save until a slot is) and the copyright line.
- <a id="set_load_save_screen_help"></a>**`Set_Load_Save_Screen_Help`**: Sets the in-game load/save screen's help: its 6 regions from HLPENTRY.LBX entry 27.
- <a id="init_game_after_load"></a>**`Init_Game_After_Load`**: Sets up a game loaded on the load/save screen, as Init_Resumed_Game does at startup: recomputes what the save does not keep, clears the path cache and the computer wizards' plans, and finds whose Time Stop is in effect.

## SEC810.C

- <a id="remove_corruption"></a>**`Remove_Corruption`**: Lifts Corruption from a square: clears its SQUARE_CORRUPTION flag.
- <a id="square_is_node"></a>**`Square_Is_Node`**: Returns 1 if the square is a Sorcery (0xA8), Nature (0xA9) or Chaos (0xAA) node, else 0.
- <a id="square_food_in_quarters"></a>**`Square_Food_In_Quarters`**: The food a square's terrain gives a city, in quarters: 6 Grasslands, 2 Forest, Hills and shore, 8 rivers (and the shore tiles 0xC5-0xE8 among them) and Sorcery nodes, 10 Nature nodes, else 0; half if two cities share the square.
- <a id="square_production_bonus"></a>**`Square_Production_Bonus`**: A square's bonus to a city's production, in percent: 5 Mountain and Chaos nodes, 3 Hills and Desert (but not its tile 0xA5), 3 Forest and Nature nodes, or 6 if gaias_blessing is 1, else 0; half if two cities share the square.
- <a id="square_gold_bonus"></a>**`Square_Gold_Bonus`**: A city's gold bonus in percent from its square: 20 on a river, 10 beside ocean or shore, 30 for both.
- <a id="road_gold_bonus"></a>**`Road_Gold_Bonus`**: A city's gold bonus in percent from the cities joined to it by road: 1 per thousand people of each, half that for one of its own race, at most three times its own population.
- <a id="square_is_river"></a>**`Square_Is_River`**: Returns 1 if the square is a river (tiles 0xB9-0xC4, 0xE9-0x102 and 0x1D4-0x1D8), else 0; x wraps, and a square off the top or bottom of the map is not.
- <a id="square_terrain_special_gold"></a>**`Square_Terrain_Special_Gold`**: The gold a square's terrain special gives a city each turn: doubled if the city is Dwarven, half more with a Miners Guild, halved if two cities share the square.
- <a id="square_silver_ore_gold"></a>**`Square_Silver_Ore_Gold`**: The gold a square's Silver Ore gives a city each turn, reckoned as in Square_Terrain_Special_Gold; 0 if it has none.
- <a id="square_gold_ore_gold"></a>**`Square_Gold_Ore_Gold`**: The gold a square's Gold Ore gives a city each turn, reckoned as in Square_Terrain_Special_Gold; 0 if it has none.
- <a id="square_gems_gold"></a>**`Square_Gems_Gold`**: The gold a square's Gems give a city each turn, reckoned as in Square_Terrain_Special_Gold; 0 if it has none.
- <a id="square_terrain_special_power"></a>**`Square_Terrain_Special_Power`**: The magic power a square's terrain special gives a city each turn: doubled if the city is Dwarven, half more with a Miners Guild, halved if two cities share the square.
- <a id="square_mithril_ore_power"></a>**`Square_Mithril_Ore_Power`**: The magic power a square's Mithril Ore gives a city each turn, 0 if it has none; reckoned as in Square_Terrain_Special_Power, but miners_guild is ignored, as written.
- <a id="square_adamantium_ore_power"></a>**`Square_Adamantium_Ore_Power`**: The magic power a square's Adamantium Ore gives a city each turn, 0 if it has none; reckoned as in Square_Terrain_Special_Power, but miners_guild is ignored, as written.
- <a id="square_quork_crystals_power"></a>**`Square_Quork_Crystals_Power`**: The magic power a square's Quork Crystals give a city each turn, 0 if it has none; reckoned as in Square_Terrain_Special_Power, but miners_guild is ignored, as written.
- <a id="square_crysx_crystals_power"></a>**`Square_Crysx_Crystals_Power`**: The magic power a square's Crysx Crystals give a city each turn, 0 if it has none; reckoned as in Square_Terrain_Special_Power, but miners_guild is ignored, as written.
- <a id="square_has_mithril_ore"></a>**`Square_Has_Mithril_Ore`**: Returns 1 if the square's terrain special is Mithril Ore (6), else 0.
- <a id="square_has_adamantium_ore"></a>**`Square_Has_Adamantium_Ore`**: Returns 1 if the square's terrain special is Adamantium Ore (7), else 0.
- <a id="square_unit_cost_reduction"></a>**`Square_Unit_Cost_Reduction`**: The percent by which a square's Iron Ore (5%) or Coal (10%) cuts the cost of a city's normal units: doubled with a Miners Guild, doubled if the city is Dwarven, halved if two cities share the square.
- <a id="city_weapon_quality"></a>**`City_Weapon_Quality`**: The weapon quality (unit_list mutations) a normal unit built in a city gets: 0 without an Alchemists Guild (building 0x13), else 1 Magic Weapon, 2 Mithril with Mithril Ore, 3 Adamantium with Adamantium Ore.
- <a id="road_building_turns"></a>**`Road_Building_Turns`**: Turns a road on the square takes to build with one point of Construction (the callers divide by the group's): 0 where it has one, -1 on ocean or shore, where none can be built; else 2 to 8 by its terrain (Grasslands 3, Mountain 8).
- <a id="unused_square_terrain_value"></a>**`Unused_Square_Terrain_Value`**: A value by the square's terrain: 0 for ocean, shore and Grasslands, 2 Desert and rivers, 4 Forest, Swamp and Tundra, 6 Hills, 12 Mountain; no routine calls it.
- <a id="square_is_sea"></a>**`Square_Is_Sea`**: Returns 1 if the square is ocean or shore other than tile 0x12, a lake with land on every side, else 0.
- <a id="square_is_forest"></a>**`Square_Is_Forest`**: Returns 1 if the human player has explored the square and it is Forest (0xA3, 0xB7, 0xB8) or a Nature node (0xA9), else 0.
- <a id="square_is_sailable"></a>**`Square_Is_Sailable`**: Returns 1 if the square is ocean or shore, water that units cross only by ship or by air, else 0; it takes the same tiles as Square_Is_Ocean_Or_Shore.
- <a id="square_is_ocean"></a>**`Square_Is_Ocean`**: Returns 1 if the square is open Ocean (tile 0 or 0x259), not shore, else 0.
- <a id="square_is_ship_pickup_water"></a>**`Square_Is_Ship_Pickup_Water`**: Returns 1 for the Ocean tile 0 (not its variant 0x259) and some of the shore tiles (0x02-0x31 but 0x12, 0x62-0xA1, 0xD9-0xE8, 0x1D9-0x1F7), else 0; the computer players look for such a square beside their units to pick them up by ship.
- <a id="square_building_terrain"></a>**`Square_Building_Terrain`**: The terrain a building may require (building_1_or_terrain over 100) that the square gives: 101 Forest, 104 Grasslands or river, 110 ocean or shore, 200 Hills or Mountain; 0 for Desert, Swamp and Tundra.
- <a id="square_is_hills"></a>**`Square_Is_Hills`**: Returns 1 if the square is Hills (0xAB, 0x113-0x123), else 0.
- <a id="square_is_mountain"></a>**`Square_Is_Mountain`**: Returns 1 if the square is Mountain (0xA4, 0x103-0x112), a Chaos node (0xAA) or a Volcano (0xB3), else 0.
- <a id="square_is_desert"></a>**`Square_Is_Desert`**: Returns 1 if the square is Desert (0xA5, 0xAE-0xB0, 0x124-0x1C3), else 0.
- <a id="square_is_tundra"></a>**`Square_Is_Tundra`**: Returns 1 if the square is Tundra (0xA7, 0xB5, 0xB6, 0x25B-0x2F9), else 0.
- <a id="square_is_swamp"></a>**`Square_Is_Swamp`**: Returns 1 if the square is Swamp (0xA6, 0xB1, 0xB2), else 0.
- <a id="square_is_grasslands"></a>**`Square_Is_Grasslands`**: Returns 1 if the square is Grasslands (0xA2, 0xAC, 0xAD, 0xB4) or a Sorcery node (0xA8), else 0.
- <a id="square_is_volcano"></a>**`Square_Is_Volcano`**: Returns 1 if square (x, y) of a plane shows a volcano: a Volcano (tile 0xB3) or a Chaos Node (0xAA), which the Surveyor also calls "Volcano".
- <a id="square_has_corruption"></a>**`Square_Has_Corruption`**: Returns 1 if square (x, y) of a plane has Corruption (SQUARE_CORRUPTION), else 0.
- <a id="unused_square_has_flag_40"></a>**`Unused_Square_Has_Flag_40`**: Returns 1 if square (x, y) of a plane has square_flags bit 0x40 set, else 0.
- <a id="count_nightshade_in_cities"></a>**`Count_Nightshade_In_Cities`**: Stores in each city's city_spells[0x19] the Nightshade (SPECIAL_NIGHTSHADE) in its uncorrupted squares, which help dispel curses on it; skips (leaving its count as it was) an outpost or a city with none of the Animists, Sages, Alchemists and Wizards Guilds, Oracle, Shrine, Temple, Parthenon and Cathedral.
- <a id="square_is_land"></a>**`Square_Is_Land`**: Returns 1 if square (x, y) of a plane is land: any tile but ocean and shore (tile 1 is Grasslands).
- <a id="wrapped_square_is_ocean_or_shore"></a>**`Wrapped_Square_Is_Ocean_Or_Shore`**: Returns 1 if square (x, y) of a plane is ocean or shore, x wrapping round the 60-square map and rows off the map giving 0; unlike Square_Is_Ocean_Or_Shore, tile 0x12 does not count.
- <a id="unused_square_water_value"></a>**`Unused_Square_Water_Value`**: A value by the square's terrain, halved if two cities share the square, meant as 10 for ocean and shore, 25 for rivers and 0 for other land (but see the LATENT BUG below); no routine calls it.

## SEDF90.C

- <a id="unused_ai_group_settle"></a>**`Unused_AI_Group_Settle`**: Orders the Create Outpost units of AI group `group` to settle (order 10) and its other units to patrol (1), and marks the group as given orders (strength -1).
- <a id="unused_ai_group_purify"></a>**`Unused_AI_Group_Purify`**: Orders every unit of AI group `group` to purify its square (order 8) and marks the group as given orders.
- <a id="unused_ai_group_wait"></a>**`Unused_AI_Group_Wait`**: Orders every unit of AI group `group` to wait for 10 turns (AI order 11, counted in dest_x), as the group's order too.
- <a id="unused_ai_group_meld"></a>**`Unused_AI_Group_Meld`**: Orders the Meld With Node units of AI group `group` to meld with the node they stand on (order 9) and its other units to patrol (1), and marks the group as given orders.
- <a id="unused_ai_group_patrol"></a>**`Unused_AI_Group_Patrol`**: Orders every unit of AI group `group` to patrol (order 1).
- <a id="unused_ai_group_change_planes"></a>**`Unused_AI_Group_Change_Planes`**: Moves every unit of AI group `group` to the same square of the other plane, clearing its order (0), and marks the group as given orders; does nothing if Group_Can_Change_Planes_At forbids it.
- <a id="unused_ai_send_settlers"></a>**`Unused_AI_Send_Settlers`**: Sends the Create Outpost units of AI group `group` to dest_x, dest_y (order 3), while two limits last, and orders those beyond them to patrol.
- <a id="unused_ai_send_some_patrol_rest"></a>**`Unused_AI_Send_Some_Patrol_Rest`**: Sends units of AI group `group` to dest_x, dest_y (order 3) while both limits stay positive, each unit spending one of each, and orders the rest to patrol.
- <a id="unused_ai_send_water_crossers"></a>**`Unused_AI_Send_Water_Crossers`**: Sends the units of AI group `group` that can cross water (flying or Unit_Can_Cross_Water, or all of them when a Wind Walking unit carries the group) to dest_x, dest_y (order 3) and orders the rest to patrol.
- <a id="unused_ai_send_escorted_settlers"></a>**`Unused_AI_Send_Escorted_Settlers`**: Sends the Create Outpost units of AI group `group` to dest_x, dest_y (order 3), escorted by up to a third of the group's units that are no transport.
- <a id="unused_ai_send_combat_units"></a>**`Unused_AI_Send_Combat_Units`**: Sends up to `count` units of AI group `group` to dest_x, dest_y (order 3): those without Create Outpost or Meld With Node that are no engineer or transport.
- <a id="ai_group_attack"></a>**`AI_Group_Attack`**: Sends the units of AI group `group` of `player` (the neutral player 5, for AI_Send_Neutral_Groups) but its Create Outpost ones to attack dest_x, dest_y on its plane (order 3).
- <a id="unused_ai_send_engineers"></a>**`Unused_AI_Send_Engineers`**: Sends the engineers (construction > 0) of AI group `group` to dest_x, dest_y (order 3).
- <a id="unused_ai_send_non_transports"></a>**`Unused_AI_Send_Non_Transports`**: Sends the units of AI group `group` that are no transport to dest_x, dest_y (order 3), without asking AI_Group_May_Leave_City about the city's garrison.
- <a id="unused_ai_send_to_join"></a>**`Unused_AI_Send_To_Join`**: Sends units of AI group `group` but its Create Outpost ones to dest_x, dest_y (order 3), as many as the 9 places of a square leave after the AI groups already there.
- <a id="unused_ai_send_melders"></a>**`Unused_AI_Send_Melders`**: Sends the Meld With Node units of AI group `group` to dest_x, dest_y (order 3) with one unit that is no transport as escort, unless the group stands in a city with fewer than 3 units.
- <a id="unused_ai_group_build_road"></a>**`Unused_AI_Group_Build_Road`**: Orders the engineers (construction > 0) of AI group `group` to build a road from the group's square to dest_x, dest_y (order 2).
- <a id="unused_ai_send_non_settlers"></a>**`Unused_AI_Send_Non_Settlers`**: Sends up to `count` units of AI group `group` but its Create Outpost ones to dest_x, dest_y (order 3).
- <a id="ai_group_send_transports"></a>**`AI_Group_Send_Transports`**: Sends the transports (transport_capacity > 0) of AI group `group` to dest_x, dest_y (order 3).
- <a id="unused_nearest_human_distance"></a>**`Unused_Nearest_Human_Distance`**: Returns the distance from x, y to the nearest unit of the human player (wizard 0) on `plane`, the larger of the column and row differences without wrapping, at most 100.
- <a id="ai_nearest_coastal_square"></a>**`AI_Nearest_Coastal_Square`**: Finds the coastal square of the landmass of (x, y) nearest to it, by Wrapped_Distance, that has a land square free of threats (ai_square_threats 0) among its own and the eight around it, and stores it in *out_x, *out_y; with none, stores x, y.
- <a id="unused_nearest_landmass_square"></a>**`Unused_Nearest_Landmass_Square`**: Finds the land square of `landmass` nearest to (x, y) within 10 squares (the larger of the column and row differences, x wrapping round the map but the distance not), and stores it in out_x, *out_y and returns 1; with none, stores x, y and returns 0.
- <a id="ai_free_land_square_near"></a>**`AI_Free_Land_Square_Near`**: Finds the first land square free of threats (ai_square_threats 0) among (x, y) and the eight around it, x wrapping round the map, and stores it in *out_x, *out_y and returns 1, else 0.
- <a id="unused_ai_new_landmass_square"></a>**`Unused_AI_New_Landmass_Square`**: Finds the square free of threats (ai_square_threats 0) nearest to (x, y) on `plane`, away from the map's edge, on a landmass that holds no Create Outpost group of the AI, no enemy group and no city of `player`, nor is marked in g_8FB4 (a bit per landmass, which nothing sets); stores it in *out_x, *out_y and returns 1, else stores x, y and returns 0.
- <a id="unused_ai_square_threat"></a>**`Unused_AI_Square_Threat`**: Returns the strength that `player` faces on square (x, y) of `plane`, as ai_square_threats rates it: a tenth of the rating of each unit there not the player's, and of each guard left in a standing lair there.
- <a id="unused_enemy_group_on_landmass"></a>**`Unused_Enemy_Group_On_Landmass`**: Returns 1 if an enemy group stands on `landmass`, a square_landmass land region, else 0.
- <a id="unused_ai_find_free_node_city"></a>**`Unused_AI_Find_Free_Node_City`**: Looks for a city of `player` on whose landmass AI_Landmass_Has_Node_To_Meld finds a node to meld with: the city of the summoning circle first, then the player's others.
- <a id="ai_landmass_has_node_to_meld"></a>**`AI_Landmass_Has_Node_To_Meld`**: Returns 1 if the landmass of `city` holds a node not `player`'s, with no standing lair or enemy group on it, while the player has no Meld With Node unit on that landmass yet, else 0.
- <a id="unused_ai_weak_landmass_square"></a>**`Unused_AI_Weak_Landmass_Square`**: Finds the first square free of threats (ai_square_threats 0) among (x, y) and the eight around it, not wrapping, on a landmass where no AI group stands with a positive ai_landmass_surplus and, when AI group `group` can Create Outpost, one marked in g_8FB4 (which nothing sets); stores it in *out_x, *out_y and returns 1, else 0.
- <a id="ai_count_group_units"></a>**`AI_Count_Group_Units`**: Returns the number of units on the square of AI group `group`.
- <a id="unused_count_units_near_square"></a>**`Unused_Count_Units_Near_Square`**: Returns the number of units on (x, y) and the eight squares around it on the plane (no wrapping at the map's edge).
- <a id="find_empty_adjacent_land_square"></a>**`Find_Empty_Adjacent_Land_Square`**: Finds the first of the eight land squares around (x, y), not wrapping, with no unit, active lair or city on it, and stores it in *out_x, *out_y and returns 1, else 0.
- <a id="pick_random_monsters"></a>**`Pick_Random_Monsters`**: Picks up to nine random monsters (unit types 151-197, no transports) of race `race` whose costs fit in `strength`, stores their unit types in unit_types_out and returns how many.
- <a id="ai_group_may_leave_city"></a>**`AI_Group_May_Leave_City`**: Returns 1 if units may leave the AI group's square (x, y, plane): it holds no city, or the city has 1-3 fighting units there (by game_difficulty, the group's own counted) and is not their wizard's fortress after turn 120.
- <a id="ai_update_landmass_plans"></a>**`AI_Update_Landmass_Plans`**: Every 27-45 turns, or at once when a landmass it means to settle is threatened, rebuilds AI wizard `player`'s landmass plans on both planes: each landmass's status and target square, and the free landmass to settle.
- <a id="ai_build_square_threats"></a>**`AI_Build_Square_Threats`**: Rebuilds ai_square_threats on both planes for wizard `player`: a tenth of the rating of each unit not the player's (AI_THREAT_AT_PEACE where its owner is not hostile to the player) and of each standing lair's guards, AI_THREAT_SITE on each city, lair and node, 1 more for a city not the player's.
- <a id="ai_choose_target_landmass"></a>**`AI_Choose_Target_Landmass`**: Chooses, on each plane, the landmass AI wizard `player` attacks (ai_target_landmass_arcanus, _myrror) when it has none or the old one no longer serves: at random, weighted toward near ones with cities of its war enemy (else neutral cities), failing that toward large landmasses.
- <a id="ai_clear_unit_orders"></a>**`AI_Clear_Unit_Orders`**: Clears the orders of every unit of computer wizard `player` but those with Construction (Engineers), so that it gives them new ones after a treaty or peace treaty with the human player (Set_Treaty, Make_Peace_Treaty); does nothing for the human player (0).

## SF2710.C

- <a id="load_combat_terrain_pictures"></a>**`Load_Combat_Terrain_Pictures`**: Loads the combat map's terrain pictures for the battle's terrain_kind (as Build_Combat_Map's) and plane into the TILEXXX EMM space: the 48 tiles, 5 decorations and 5 terrain features of CMBGRASS (grasslands, swamp, river, hills, forest), CMBDESRT, CMBMOUNT or CMBTUNDR, their Myrror sets ending in C.
- <a id="draw_combat_background"></a>**`Draw_Combat_Background`**: Draws the combat screen's background (the squares' ground, a Chaos Node's picture, the combat panel) and saves it as page 2; steps the combat animations' frames.
- <a id="load_wall_rise_pictures"></a>**`Load_Wall_Rise_Pictures`**: Loads into wall_rise_pictures the WALLRISE frames of the wall a combat spell raises, wall_kind (0 Wall of Stone, in the city walls' style, 1 Wall of Fire, 2 Wall of Darkness), past figure_pictures' 18 work bitmaps as Allocate_Combat_Tables_And_Icons places them, in space it then undoes to its mark.
- <a id="allocate_combat_buffers"></a>**`Allocate_Combat_Buffers`**: Allocates a battle's combat map, draw list, missiles and vortexes at the start of screen_space, and its movement and path tables at the start of the near heap (Allocate_Combat_Near_Buffers redoes these).
- <a id="start_ranged_attack_missiles"></a>**`Start_Ranged_Attack_Missiles`**: Starts a ranged attack's missiles: one from each of the shooter's num_figures figures on square (from_x, from_y) to a figure on square (to_x, to_y), facing one of 8 ways, drawn from missile_pictures[picture].
- <a id="load_figure_picture_set"></a>**`Load_Figure_Picture_Set`**: Loads a unit type's eight figure pictures, one by facing, into figure picture set figure_pictures_idx's FIGUREX EMM space, from FIGURES1-9 or FIGURE10-16 (15 unit types to a file), and returns figure_pictures_idx.

## SF2EF0.C

- <a id="ai_trim_neutral_garrisons"></a>**`AI_Trim_Neutral_Garrisons`**: Disbands the cheapest unit of each neutral city whose garrison is larger than its population, plus 2 for a Granary (building 0x1D) and 2 for a Farmers Market (0x1E), built or replaced: one unit per city a turn.
- <a id="ai_spawn_rampaging_monsters"></a>**`AI_Spawn_Rampaging_Monsters`**: Once rampaging_monsters_counter reaches 50 - 5 * game_difficulty, from turn 50 on, sends monsters of its first guards' realm (Death for a normal race's) out of a random lair, not a Life one, that shares a landmass with a wizard's city, as the neutral player 5's units beside it: 2d(game_difficulty + 1) * game_turn / 5 worth, halved when a computer wizard's fortress is on that landmass and the human
- <a id="ai_spawn_raiders"></a>**`AI_Spawn_Raiders`**: Once raiders_counter reaches 30, sends raiders out of a random neutral city sharing a landmass with a wizard's city, beside it: copies of its units, a sixth of them per game_difficulty level (fewer near a computer wizard's fortress or on Myrror before turn 200, at least 1), of higher level as game_turn grows; the city loses one unit per three sent.
- <a id="ai_send_neutral_groups"></a>**`AI_Send_Neutral_Groups`**: Sends each group of the neutral player 5 outside cities to attack a wizard's city.
- <a id="ai_allocate_tables"></a>**`AI_Allocate_Tables`**: Allocates the computer players' tables anew from the near buffer: city, group, known spell and landmass tables; ai_landmass_surplus shares ai_landmass_enemy_strength's buffers.
- <a id="ai_set_mode"></a>**`AI_Set_Mode`**: Every 16..25 turns sets computer wizard `player`'s ai_mode to the last that applies: 0; 3 if its upkeep is below the human's; 2 if its skill is under 20 or under 1.5 times the human's; 1 if it knows under 20 spells; 4 at war (hostility 3) with anyone; 5 if it knows Spell Blast, Drain Power or Cruel Unminding and the human casts Spell of Mastery or it is hostile to the human and casts a spell costi
- <a id="ai_set_hostility"></a>**`AI_Set_Hostility`**: From turn 100, every 16..25 turns sets computer wizard `player`'s hostility toward each wizard it has met: war (3, by personality at times 4) at war or while it casts Fire Elemental; else, with no pact, alliance or peace unless the other casts Spell of Mastery, a roll on relations and personality for hostile (2) or war (3); 3 toward the neutral player.
- <a id="find_neutral_groups"></a>**`Find_Neutral_Groups`**: Rebuilds ai_own_groups (at most 80) as the neutral player's groups outside cities, each with its first unit's order and AI_GROUP_CROSSES_WATER only while all its units fly or cross water; player is unused.

/*
   FUN_23F14: seeks an open file's 6-byte index entries for the pair (b, a), reads the record it
   points to (a size word, then the rest) into the buffer timbre_buffer and returns that buffer, or 0.
   FUN_23FD3: starts the sound drivers (digital drv, music drv2, from SNDDRV.LBX; BLASTER picks
   types 4/5), sets mode playback_mode, applies optional port/IRQ/DMA overrides, reports failures through
   FUN_24D5D(1..8), allocates the buffers, builds the FAT. file name in timbre_file_name and returns 1.
   FUN_2467B: plays sound resource pic (checked for its 0xDEAF tag; FUN_24D5D reports errors
   9..16): in mode 2 (playback_mode) its type 1 starts it through AIL_Register_Sequence and feeds it entries read
   from file timbre_file_name, its type 2 goes through digi_driver_handle; mode 1 plays type 2 only; returns 1 if off.
   FUN_249D8: returns 0 if sound_initialized is clear; otherwise, unless music_sequence is -2, clamps its argument to
   0..100 and passes it with music_driver_handle and music_sequence to AIL_Set_Relative_Volume (the original returns no value there).
   FUN_24A20: returns 0 if sound_initialized is clear or music_sequence is -2, else AIL_Relative_Volume(music_driver_handle, music_sequence).
   FUN_24A57: returns 0 if sound_initialized is clear; otherwise, unless music_sequence is -2, calls AIL_Set_Relative_Volume(music_driver_handle,
   music_sequence, 0, 1000) when AIL_Sequence_Status(music_driver_handle, music_sequence) is 1, then calls AIL_Stop_Digital_Playback(digi_driver_handle) if digi_driver_handle
   is not -1 and digi_driver is positive (the original returns no value on that path).
   FUN_24ABB: returns 2 if sound_initialized is clear or playback_mode is below 2, else AIL_Sequence_Status(music_driver_handle, music_sequence).
   FUN_24AEF: returns 0 if sound_initialized, music_driver or playback_mode is clear; unless music_driver is 1 or music_sequence is -2,
   calls AIL_Stop_Sequence(music_driver_handle, music_sequence) when AIL_Sequence_Status gives 1, then AIL_Release_Sequence, and sets music_sequence to -2
   (its tests of digi_driver_handle and digi_driver have empty bodies; the original returns no value there).
   FUN_24B6C: calls AIL_Shutdown("") when sound_initialized is set and music_driver or digi_driver is nonzero, then
   sets music_driver_handle and digi_driver_handle to -1 and clears sound_initialized.
   FUN_24BA4: sets playback_mode by mode: 0 calls FUN_24AEF and clears it if music_driver is set; 1 calls
   FUN_24AEF and sets it to 1 if music_driver is set and digi_driver positive, else 0; 2 sets it to 2, 1 or
   0 as music_driver is above 1, 1 or neither.
   Read_Blaster_Settings: reads the BLASTER environment variable, storing its A (I/O port, hex), I, D and T
   settings through blaster_settings; returns 0 if it is missing, empty or has no T, else the card
   type blaster_type capped at 4.
 */
#include "MOM.H"
unsigned timbre_size;
char g_E8B2[12];
int blaster_io_port;
int blaster_irq;
int blaster_dma_channel;
char g_E8C4[6];
int blaster_type;             /* the BLASTER T setting, capped at 4 */
struct Timbre_Entry timbre_entry;
char timbre_file_suffix[22];
int far *timbre_buffer;
int far *cur_timbre;
int far *digi_driver_image;
int far *music_driver_image;
struct Driver_Description far *digi_driver_description;
struct Driver_Description far *music_driver_description;
int far *sound_data;
int far *music_data;
char timbre_file_name[16];
int timbre_file;
int music_driver = 0;         /* SNDDRV.LBX driver number; 0 none, 1 none but digitised sound */
int digi_driver = 0;         /* SNDDRV.LBX driver number; 0 none */
int sound_initialized = 0;
int music_driver_handle = -1;        /* -1 none */
int digi_driver_handle = -1;        /* -1 none */
int music_sequence = -2;        /* -2 none */
char g_82B4[2] = {-2, -1};
long sequence_state_table = 0;
char g_82BA[4] = {0, 0, 0, 0};
int playback_mode = 0;         /* 0 silent, 1 digitised sound only, 2 music and digitised sound */
char blaster_setting_letters[6] = "AIDT\000";
int blaster_setting_bases[4] = {16, 10, 10, 10};   /* number base of each setting */
int *blaster_settings[4] = {&blaster_io_port, &blaster_irq, &blaster_dma_channel, &blaster_type};

int far *far FUN_23F14(int handle, int b, int a)
{
    if (handle == 0) {
        return 0;
    }
    DOS_Seek_File(handle, 0L, 0);
    /* DOS_Read_File is called unprototyped: one call passes a far pointer, another a sixth word */
    do {
        ((void (far *)())DOS_Read_File)((int)&timbre_entry, 0, 6, 1, handle);
        if (timbre_entry.bank == -1) {
            return 0;
        }
    } while (timbre_entry.bank != b || timbre_entry.patch != a);
    DOS_Seek_File(handle, timbre_entry.offset, 0, 0);
    ((void (far *)())DOS_Read_File)((int)&timbre_size, 0, 2, 1, handle, 0);
    *timbre_buffer = timbre_size;
    ((void (far *)())DOS_Read_File)(timbre_buffer + 1, timbre_size - 2, 1, handle);
    return timbre_buffer;
}

int far FUN_23FD3(int drv, int mode, int x1, int y1, int z1, int drv2, int x2, int y2,
                  int z2)
{
    int blaster;
    int pic1;
    int pic2;
    int set1;
    int handle;
    int unused;
    int handle2;
    int handle3;
    int set2;
    int far *buf;
    unsigned long size;
    int newX1;
    int newY1;
    int newZ1;
    int oldX1;
    int oldY1;
    int oldZ1;
    int oldX2;
    int oldZ2;
    int oldY2;
    int newX2;
    int newY2;
    int newZ2;
    unsigned len;

    set1 = 0;
    set2 = 0;
    unused;     /* BCC drops a never-named local; the frame keeps this one's word at bp-0xC */
    music_driver = drv;
    digi_driver = drv2;
    if (sound_initialized != 0) {
        return 1;
    }
    if (x1 != -1 || y1 != -1 || z1 != -1) {
        set1 = 1;
        newX1 = x1;
        newY1 = y1;
        newZ1 = z1;
    }
    if (x2 != -1 || y2 != -1 || z2 != -1) {
        set2 = 1;
        newX2 = x2;
        newY2 = y2;
        newZ2 = z2;
    }
    if (drv == 0 && drv2 == 0) {
        playback_mode = 0;
        return 1;
    } else if (drv == 1) {
        playback_mode = 1;
    } else {
        if (mode == 1 && drv2 == 0) {
            playback_mode = 0;
            return 1;
        } else {
            playback_mode = 1;
        }
        if (mode == 2 && music_driver > 1) {
            playback_mode = 2;
        } else if (drv2 == 0) {
            playback_mode = 0;
            return 1;
        } else {
            playback_mode = 1;
        }
    }
    if (music_driver == 4 || music_driver == 5) {
        blaster = Read_Blaster_Settings();
        if (blaster == 0) {
            FUN_24D5D(0);
        }
        switch (blaster) {
        case 1:
            music_driver = 3;
            drv = 3;
            break;
        case 3:
            music_driver = 3;
            drv = 3;
            break;
        case 2:
            music_driver = 4;
            drv = 4;
            break;
        case 4:
            music_driver = 5;
            drv = 5;
            break;
        }
    }
    if (music_driver > 1) {
        music_driver_image = Segment_To_Far_Pointer(((int (far *)(char *, int))FUN_0824A)("SNDDRV.LBX", (drv - 1) * 2));
    }
    if (digi_driver > 0) {
        digi_driver_image = Segment_To_Far_Pointer(((int (far *)(char *, int))FUN_0824A)("SNDDRV.LBX",
                                                                    (digi_driver - 1) * 2 + 1));
    }
    AIL_Startup();
    if (music_driver > 1) {
        music_driver_handle = AIL_Register_Driver(music_driver_image);
    }
    if (digi_driver > 0) {
        digi_driver_handle = AIL_Register_Driver(digi_driver_image);
    }
    if (music_driver_handle == -1 && music_driver > 1) {
        AIL_Shutdown(0L);
        playback_mode = 0;
        FUN_24D5D(1);
    }
    if (digi_driver_handle == -1 && digi_driver > 0) {
        AIL_Shutdown(0L);
        playback_mode = 0;
        FUN_24D5D(2);
    }
    if (music_driver > 1) {
        music_driver_description = AIL_Describe_Driver(music_driver_handle);
    }
    if (digi_driver > 0) {
        digi_driver_description = AIL_Describe_Driver(digi_driver_handle);
    }
    if (music_driver_description->driver_type != 3 && music_driver > 1) {
        AIL_Shutdown(0L);
        playback_mode = 0;
        FUN_24D5D(3);
    }
    if (digi_driver_description->driver_type != 2 && digi_driver > 0) {
        AIL_Shutdown(0L);
        playback_mode = 0;
        FUN_24D5D(4);
    }
    if (set1) {
        if (z1 != -1) {
            oldZ1 = music_driver_description->dma_channel;
            music_driver_description->dma_channel = newZ1;
        }
        if (x1 != -1) {
            oldX1 = music_driver_description->io_port;
            music_driver_description->io_port = newX1;
        }
        if (y1 != -1) {
            oldY1 = music_driver_description->irq;
            music_driver_description->irq = newY1;
        }
    }
    if (set2) {
        if (z2 != -1) {
            oldZ2 = digi_driver_description->dma_channel;
            digi_driver_description->dma_channel = newZ2;
        }
        if (x2 != -1) {
            oldX2 = digi_driver_description->io_port;
            digi_driver_description->io_port = newX2;
        }
        if (y2 != -1) {
            oldY2 = digi_driver_description->irq;
            digi_driver_description->irq = newY2;
        }
    }
    if (music_driver > 1) {
        if (AIL_Detect_Device(music_driver_handle, music_driver_description->io_port, music_driver_description->irq, music_driver_description->dma_channel, music_driver_description->drq) == 0) {
            if (set1) {
                music_driver_description->dma_channel = oldZ1;
                music_driver_description->io_port = oldX1;
                music_driver_description->irq = oldY1;
                if (AIL_Detect_Device(music_driver_handle, music_driver_description->io_port, music_driver_description->irq, music_driver_description->dma_channel,
                              music_driver_description->drq) == 0) {
                    AIL_Shutdown(0L);
                    playback_mode = 0;
                    FUN_24D5D(5);
                }
            } else {
                AIL_Shutdown(0L);
                playback_mode = 0;
                FUN_24D5D(6);
            }
        }
    }
    if (digi_driver > 0) {
        if (AIL_Detect_Device(digi_driver_handle, digi_driver_description->io_port, digi_driver_description->irq, digi_driver_description->dma_channel, digi_driver_description->drq) == 0) {
            if (set2) {
                digi_driver_description->dma_channel = oldZ2;
                digi_driver_description->io_port = oldX2;
                digi_driver_description->irq = oldY2;
                if (AIL_Detect_Device(digi_driver_handle, digi_driver_description->io_port, digi_driver_description->irq, digi_driver_description->dma_channel,
                              digi_driver_description->drq) == 0) {
                    AIL_Shutdown(0L);
                    playback_mode = 0;
                    FUN_24D5D(7);
                }
            } else {
                AIL_Shutdown(0L);
                playback_mode = 0;
                FUN_24D5D(8);
            }
        }
    }
    if (digi_driver > 0) {
        AIL_Init_Driver(digi_driver_handle, digi_driver_description->io_port, digi_driver_description->irq, digi_driver_description->dma_channel, digi_driver_description->drq);
    }
    if (music_driver > 1) {
        AIL_Init_Driver(music_driver_handle, music_driver_description->io_port, music_driver_description->irq, music_driver_description->dma_channel, music_driver_description->drq);
    }
    size = AIL_State_Table_Size(music_driver_handle);
    handle2 = FUN_07B8F((size >> 4) + 1);
    sequence_state_table = (long)Segment_To_Far_Pointer(handle2);
    strcpy(timbre_file_name, "FAT.");
    Far_String_Copy(timbre_file_suffix, 0, music_driver_description->data_suffix);
    strcat(timbre_file_name, timbre_file_suffix);
    len = AIL_Timbre_Cache_Size(music_driver_handle);
    if (len > 2000) {
        len = 2000;
    }
    if (len != 0) {
        handle = FUN_07B8F(((unsigned long)len >> 4) + 1);
        buf = Segment_To_Far_Pointer(handle);
        AIL_Define_Timbre_Cache(music_driver_handle, buf, len);
    }
    sound_initialized = 1;
    handle3 = FUN_07B8F(20);
    timbre_buffer = Segment_To_Far_Pointer(handle3);
    if (music_driver == 9) {
        pic1 = ((int (far *)(char *, int))FUN_0824A)("SNDDRV.LBX", 20);
        FUN_2467B(pic1);
        while (FUN_24ABB() != 2) {
        }
    }
    if (music_driver == 10) {
        pic2 = ((int (far *)(char *, int))FUN_0824A)("SNDDRV.LBX", 21);
        FUN_2467B(pic2);
        while (FUN_24ABB() != 2) {
        }
    }
    return 1;
}
int far FUN_2467B(int pic)
{
    int type;
    unsigned entry;

    if (sound_initialized == 0 || playback_mode == 0) {
        return 1;
    }
    if (playback_mode == 2) {
        if (Far_Peek_Word(pic, 0) != 0xDEAF) {
            AIL_Shutdown(0L);
            FUN_24D5D(9);
        }
        type = Far_Peek_Word(pic, 2);
        pic++;
        if (type == 1) {
            if (music_driver < 2) {
                return 1;
            }
            FUN_24AEF();
            music_data = Segment_To_Far_Pointer(pic);
            if (music_data == 0) {
                AIL_Shutdown(0L);
                FUN_24D5D(10);
            }
            if ((music_sequence = AIL_Register_Sequence(music_driver_handle, music_data, 0, sequence_state_table, 0L)) == -1) {
                FUN_24D5D(11);
            }
            if (music_driver != 10) {
                timbre_file = DOS_Open_File(timbre_file_name, "rb");
                while ((entry = AIL_Timbre_Request(music_driver_handle, music_sequence)) != 0xFFFF) {
                    cur_timbre = FUN_23F14(timbre_file, entry >> 8, entry & 0xFF);
                    if (cur_timbre != 0) {
                        AIL_Install_Timbre(music_driver_handle, entry >> 8, entry & 0xFF, cur_timbre);
                    } else {
                        AIL_Shutdown(0L);
                        FUN_24D5D(12);
                    }
                }
                if (timbre_file != 0) {
                    DOS_Close_File(timbre_file);
                }
            }
            AIL_Start_Sequence(music_driver_handle, music_sequence);
        } else if (type == 2) {
            if (digi_driver == 0) {
                return 1;
            }
            sound_data = Segment_To_Far_Pointer(pic);
            if (sound_data == 0) {
                AIL_Shutdown(0L);
                FUN_24D5D(13);
            }
            if (Far_Peek_Word(pic - 1, 4) != 0xDEAD) {
                if (digi_driver_handle != -1 && digi_driver > 0) {
                    AIL_Stop_Digital_Playback(digi_driver_handle);
                }
                Far_Poke_Word(pic - 1, 4, 0xDEAD);
                AIL_Format_VOC_File(digi_driver_handle, sound_data, -1);
            }
            AIL_Play_VOC_File(digi_driver_handle, sound_data, -1);
            AIL_Start_Digital_Playback(digi_driver_handle);
        } else {
            FUN_24D5D(14);
        }
    }
    if (playback_mode == 1) {
        if (digi_driver == 0) {
            return 1;
        }
        if (Far_Peek_Word(pic, 0) != 0xDEAF) {
            AIL_Shutdown(0L);
            FUN_24D5D(15);
        }
        type = Far_Peek_Word(pic, 2);
        pic++;
        if (type == 2) {
            sound_data = Segment_To_Far_Pointer(pic);
            if (sound_data == 0) {
                AIL_Shutdown(0L);
                FUN_24D5D(16);
            }
            if (Far_Peek_Word(pic - 1, 4) != 0xDEAD) {
                if (digi_driver_handle != -1 && digi_driver > 0) {
                    AIL_Stop_Digital_Playback(digi_driver_handle);
                }
                AIL_Format_VOC_File(digi_driver_handle, sound_data, -1);
                Far_Poke_Word(pic - 1, 4, 0xDEAD);
            }
            AIL_Play_VOC_File(digi_driver_handle, sound_data, -1);
            AIL_Start_Digital_Playback(digi_driver_handle);
        }
    }
}
int far FUN_249D8(int level)
{
    int clamped;

    if (sound_initialized == 0) {
        return 0;
    }
    if (music_sequence != -2) {
        if (level < 0) {
            level = 0;
        }
        if (level > 100) {
            level = 100;
        }
        clamped = level;
        AIL_Set_Relative_Volume(music_driver_handle, music_sequence, clamped, 0);
    }
}

int far FUN_24A20(void)
{
    int result;

    if (sound_initialized == 0) {
        return 0;
    }
    if (music_sequence != -2) {
        result = AIL_Relative_Volume(music_driver_handle, music_sequence);
        return result;
    } else {
        return 0;
    }
}

int far FUN_24A57(void)
{
    int volume;

    if (sound_initialized == 0) {
        return 0;
    }
    if (music_sequence != -2) {
        volume = 0;
        if (AIL_Sequence_Status(music_driver_handle, music_sequence) == 1) {
            AIL_Set_Relative_Volume(music_driver_handle, music_sequence, volume, 1000);
        }
    }
    if (digi_driver_handle != -1 && digi_driver > 0) {
        AIL_Stop_Digital_Playback(digi_driver_handle);
    }
}

int far FUN_24ABB(void)
{
    int result;

    if (sound_initialized == 0 || playback_mode < 2) {
        return 2;
    }
    result = AIL_Sequence_Status(music_driver_handle, music_sequence);
    return result;
}

int far FUN_24AEF(void)
{
    if (sound_initialized == 0) {
        return 0;
    }
    if (music_driver == 0 || playback_mode == 0) {
        return 0;
    }
    if (music_driver == 1) {
        if (digi_driver_handle != -1 && digi_driver > 0) {
        }
    } else {
        if (music_sequence != -2) {
            if (AIL_Sequence_Status(music_driver_handle, music_sequence) == 1) {
                AIL_Stop_Sequence(music_driver_handle, music_sequence);
            }
            AIL_Release_Sequence(music_driver_handle, music_sequence);
            music_sequence = -2;
        }
        if (digi_driver_handle != -1) {
        }
    }
}

void far FUN_24B6C(void)
{
    if ((music_driver != 0 || digi_driver != 0) && sound_initialized != 0) {
        AIL_Shutdown("");
    }
    music_driver_handle = -1;
    digi_driver_handle = -1;
    sound_initialized = 0;
}

void far FUN_24BA4(int mode)
{
    switch (mode) {
    case 0:
        if (music_driver != 0) {
            FUN_24AEF();
            playback_mode = 0;
        }
        break;
    case 1:
        if (music_driver != 0 && digi_driver > 0) {
            FUN_24AEF();
            playback_mode = 1;
        } else {
            FUN_24AEF();
            playback_mode = 0;
        }
        break;
    case 2:
        if (music_driver > 1) {
            playback_mode = 2;
        } else if (music_driver == 1) {
            playback_mode = 1;
        } else {
            playback_mode = 0;
        }
        break;
    }
}

/* Reads the BLASTER environment variable ("A220 I5 D1 T4"): stores its A (I/O port, hex), I (IRQ),
   D (DMA channel) and T (card type) settings; returns the card type capped at 4, or 0 if there is
   no variable or no T. */
int far Read_Blaster_Settings(void)
{
    int digit;
    int letter;
    int ch;
    int value;
    int pos;
    char *blaster;
    char text[128];
    int i;
    int setting;

    blaster = getenv("BLASTER");
    if (blaster == 0) {
        return 0;
    }
    strncpy(text, blaster, 127);
    if (strlen(text) == 0) {
        return 0;
    }
    strupr(text);
    for (i = 0; i < strlen(text); i++) {
        /* each setting starts the text or follows a space */
        if (i == 0 || text[i] == ' ') {
            i += text[i] == ' ' ? 1 : 0;    /* skip the space; an if gives shorter code */
            letter = text[i];
            for (setting = 0; setting < 4; setting++) {
                if (blaster_setting_letters[setting] == letter) {
                    pos = i + 1;
                    value = 0;
                    do {
                        ch = text[pos];
                        pos++;
                        for (digit = 0; digit < blaster_setting_bases[setting]; digit++) {
                            if (toupper(ch) == "0123456789ABCDEF"[digit]) {
                                value = blaster_setting_bases[setting] * value + digit;
                            }
                        }
                    } while (isalnum(ch));
                    *blaster_settings[setting] = value;
                    break;
                }
            }
        }
    }
    if (blaster_type == 0) {
        return 0;
    }
    if (blaster_type > 4) {
        blaster_type = 4;
    }
    return blaster_type;
}

#pragma option -a
void far FUN_24D5D(int error)
{
    char msg[120];

    switch (error) {
    case 0:
        strcpy(msg, "You selected an invalid sound driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 1:
        strcpy(msg, "You selected an invalid sound driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 2:
        strcpy(msg, "You selected an invalid digi driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 3:
        strcpy(msg, "Sound driver is not a valid XMIDI driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 4:
        strcpy(msg, "Digi driver is not a valid DSP driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 5:
        strcpy(msg, "Music ");
        strcpy(msg, "I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 6:
        strcpy(msg, "Music I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 7:
        strcpy(msg, "Digi Driver ");
        strcpy(msg, "I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 8:
        strcpy(msg, "Digi Driver ");
        strcpy(msg, "I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case 9:
        strcpy(msg, "Not a valid sound file");
        break;
    case 10:
        strcpy(msg, "Couldn't load XMIDI file");
        break;
    case 11:
        strcpy(msg, "Sequence did not register");
        break;
    case 12:
        strcpy(msg, "Timbre not found");
        break;
    case 13:
        strcpy(msg, "Could not load");
        strcat(msg, " sound file");
        break;
    case 14:
        strcpy(msg, "Not a valid");
        strcat(msg, " sound file");
        break;
    case 15:
        strcpy(msg, "Not a valid");
        strcat(msg, " sound file");
        break;
    case 16:
        strcpy(msg, "Could not load sound file");
        break;
    }
    FUN_07689(msg);
}
#pragma option -a-



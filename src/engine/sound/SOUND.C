#include "GLOBALS.H"
unsigned timbre_size;
char unused_E8B2[12];
int blaster_io_port;
int blaster_irq;
int blaster_dma_channel;
char unused_E8C4[6];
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
char unused_82B4[2] = {-2, -1};
long sequence_state_table = 0;
char unused_82BA[4] = {0, 0, 0, 0};
int playback_mode = 0;         /* 0 silent, 1 digitised sound only, 2 music and digitised sound */
char blaster_setting_letters[6] = "AIDT\000";
int blaster_setting_bases[4] = {16, 10, 10, 10};   /* number base of each setting */
int *unused_blaster_settings[4] = {&blaster_io_port, &blaster_irq, &blaster_dma_channel, &blaster_type};

/* Looks up timbre (bank, patch) in the open timbre file's index and reads it, its size word
   first, into timbre_buffer; returns timbre_buffer, or 0 if the file or the timbre is missing. */
int far *far Load_Timbre(int file, int bank, int patch)
{
    if (file == 0) {
        return 0;
    }
    DOS_Seek_File(file, 0L, 0);
    /* DOS_Read_File and DOS_Seek_File are unprototyped: one read passes a far pointer for the
       offset and segment, and one read and one seek pass a word more than they take */
    do {
        DOS_Read_File((int)&timbre_entry, 0, 6, 1, file);
        if (timbre_entry.bank == -1) {
            return 0;
        }
    } while (timbre_entry.bank != bank || timbre_entry.patch != patch);
    DOS_Seek_File(file, timbre_entry.offset, 0, 0);
    DOS_Read_File((int)&timbre_size, 0, 2, 1, file, 0);
    *timbre_buffer = timbre_size;
    DOS_Read_File(timbre_buffer + 1, timbre_size - 2, 1, file);
    return timbre_buffer;
}

/* Loads and starts the music and digi drivers (SNDDRV.LBX driver numbers; -1 settings keep the
   driver's own I/O port, IRQ and DMA channel), sets playback_mode from mode, and quits the game
   through Quit_With_Sound_Error if a driver fails; returns 1, at once if already started. */
int far Init_Sound_Drivers(int music_drv, int mode, int music_io, int music_irq, int music_dma,
                  int digi_drv, int digi_io, int digi_irq, int digi_dma)
{
    int card_type;
    int roland_setup_9_seg;    /* SNDDRV.LBX entry 20, played to set up Roland driver 9 */
    int roland_setup_10_seg;    /* SNDDRV.LBX entry 21, played to set up Roland driver 10 */
    int music_settings_given;
    int timbre_cache_seg;
    int unused;
    int state_table_seg;
    int timbre_buffer_seg;
    int digi_settings_given;
    int far *timbre_cache;
    unsigned long state_table_size;
    /* the copies of the settings are the original's: the bytes keep them */
    int music_io_setting;
    int music_irq_setting;
    int music_dma_setting;
    int music_io_default;
    int music_irq_default;
    int music_dma_default;
    int digi_io_default;
    int digi_dma_default;
    int digi_irq_default;
    int digi_io_setting;
    int digi_irq_setting;
    int digi_dma_setting;
    unsigned timbre_cache_size;

    music_settings_given = 0;
    digi_settings_given = 0;
    unused;     /* BCC drops a never-named local; the frame keeps this one's word at bp-0xC */
    music_driver = music_drv;
    digi_driver = digi_drv;
    if (sound_initialized != 0) {
        return 1;
    }
    if (music_io != -1 || music_irq != -1 || music_dma != -1) {
        music_settings_given = 1;
        music_io_setting = music_io;
        music_irq_setting = music_irq;
        music_dma_setting = music_dma;
    }
    if (digi_io != -1 || digi_irq != -1 || digi_dma != -1) {
        digi_settings_given = 1;
        digi_io_setting = digi_io;
        digi_irq_setting = digi_irq;
        digi_dma_setting = digi_dma;
    }
    if (music_drv == 0 && digi_drv == 0) {
        playback_mode = 0;
        return 1;
    } else if (music_drv == 1) {    /* no music, digitised sound only */
        playback_mode = 1;
    } else {
        if (mode == 1 && digi_drv == 0) {
            playback_mode = 0;
            return 1;
        } else {    /* the else is the original's: its jump is in the bytes */
            playback_mode = 1;
        }
        if (mode == 2 && music_driver > 1) {
            playback_mode = 2;
        } else if (digi_drv == 0) {
            playback_mode = 0;
            return 1;
        } else {
            playback_mode = 1;
        }
    }
    /* drivers 4 and 5 are Sound Blasters: the BLASTER T setting picks the one for the card */
    if (music_driver == 4 || music_driver == 5) {
        card_type = Read_Blaster_Settings();
        if (card_type == 0) {
            Quit_With_Sound_Error(0);
        }
        switch (card_type) {
        case 1:
            music_driver = 3;
            music_drv = 3;
            break;
        case 3:
            music_driver = 3;
            music_drv = 3;
            break;
        case 2:
            music_driver = 4;
            music_drv = 4;
            break;
        case 4:
            music_driver = 5;
            music_drv = 5;
            break;
        }
    }
    /* SNDDRV.LBX holds each driver's music driver, then its digi driver */
    if (music_driver > 1) {
        music_driver_image = Segment_To_Far_Pointer(Load_LBX_Entry("SNDDRV.LBX", (music_drv - 1) * 2));
    }
    if (digi_driver > 0) {
        digi_driver_image = Segment_To_Far_Pointer(Load_LBX_Entry("SNDDRV.LBX", (digi_driver - 1) * 2 + 1));
    }
    AIL_startup();
    if (music_driver > 1) {
        music_driver_handle = AIL_register_driver(music_driver_image);
    }
    if (digi_driver > 0) {
        digi_driver_handle = AIL_register_driver(digi_driver_image);
    }
    if (music_driver_handle == -1 && music_driver > 1) {
        AIL_shutdown(0L);
        playback_mode = 0;
        Quit_With_Sound_Error(1);
    }
    if (digi_driver_handle == -1 && digi_driver > 0) {
        AIL_shutdown(0L);
        playback_mode = 0;
        Quit_With_Sound_Error(2);
    }
    if (music_driver > 1) {
        music_driver_description = AIL_describe_driver(music_driver_handle);
    }
    if (digi_driver > 0) {
        digi_driver_description = AIL_describe_driver(digi_driver_handle);
    }
    /* the driver type is tested before whether there is a driver: with none, the test reads
       through the unset description pointer, harmlessly, as the && then fails */
    if (music_driver_description->driver_type != 3 && music_driver > 1) {    /* not XMIDI */
        AIL_shutdown(0L);
        playback_mode = 0;
        Quit_With_Sound_Error(3);
    }
    if (digi_driver_description->driver_type != 2 && digi_driver > 0) {      /* not DSP */
        AIL_shutdown(0L);
        playback_mode = 0;
        Quit_With_Sound_Error(4);
    }
    /* put the given settings in the drivers' descriptions, keeping the drivers' own */
    if (music_settings_given) {
        if (music_dma != -1) {
            music_dma_default = music_driver_description->dma_channel;
            music_driver_description->dma_channel = music_dma_setting;
        }
        if (music_io != -1) {
            music_io_default = music_driver_description->io_port;
            music_driver_description->io_port = music_io_setting;
        }
        if (music_irq != -1) {
            music_irq_default = music_driver_description->irq;
            music_driver_description->irq = music_irq_setting;
        }
    }
    if (digi_settings_given) {
        if (digi_dma != -1) {
            digi_dma_default = digi_driver_description->dma_channel;
            digi_driver_description->dma_channel = digi_dma_setting;
        }
        if (digi_io != -1) {
            digi_io_default = digi_driver_description->io_port;
            digi_driver_description->io_port = digi_io_setting;
        }
        if (digi_irq != -1) {
            digi_irq_default = digi_driver_description->irq;
            digi_driver_description->irq = digi_irq_setting;
        }
    }
    /* if the card is not found with the given settings, try again with the driver's own */
    if (music_driver > 1) {
        if (AIL_detect_device(music_driver_handle, music_driver_description->io_port,
            music_driver_description->irq, music_driver_description->dma_channel,
            music_driver_description->drq) == 0) {
            if (music_settings_given) {
                /* BUG: when the music card is not found at the settings INSTALL gave it, the
                   retry meant to use the driver's own settings uses stray ones, and can quit the
                   game where the driver's own would find the card. music_dma_default,
                   music_io_default and music_irq_default are all restored, though only those of
                   the given settings were saved; the game gives a music driver no DMA channel,
                   and only the Roland ones an IRQ, unless the second card is code 0x20, so the
                   rest are unset locals */
                music_driver_description->dma_channel = music_dma_default;
                music_driver_description->io_port = music_io_default;
                music_driver_description->irq = music_irq_default;
                if (AIL_detect_device(music_driver_handle, music_driver_description->io_port,
                    music_driver_description->irq, music_driver_description->dma_channel,
                              music_driver_description->drq) == 0) {
                    AIL_shutdown(0L);
                    playback_mode = 0;
                    Quit_With_Sound_Error(5);
                }
            } else {
                AIL_shutdown(0L);
                playback_mode = 0;
                Quit_With_Sound_Error(6);
            }
        }
    }
    if (digi_driver > 0) {
        if (AIL_detect_device(digi_driver_handle, digi_driver_description->io_port,
            digi_driver_description->irq, digi_driver_description->dma_channel,
            digi_driver_description->drq) == 0) {
            if (digi_settings_given) {
                /* BUG: when the card of digi driver 6 or 7 is not found at the settings INSTALL
                   gave it, the retry meant to use the driver's own settings probes a stray I/O
                   port, and can quit the game where the driver's own would find the card.
                   digi_dma_default, digi_io_default and digi_irq_default are all restored, though
                   only those of the given settings were saved; the game gives these drivers an
                   IRQ and DMA channel but no I/O port, so digi_io_default is an unset local */
                digi_driver_description->dma_channel = digi_dma_default;
                digi_driver_description->io_port = digi_io_default;
                digi_driver_description->irq = digi_irq_default;
                if (AIL_detect_device(digi_driver_handle, digi_driver_description->io_port,
                    digi_driver_description->irq, digi_driver_description->dma_channel,
                              digi_driver_description->drq) == 0) {
                    AIL_shutdown(0L);
                    playback_mode = 0;
                    Quit_With_Sound_Error(7);
                }
            } else {
                AIL_shutdown(0L);
                playback_mode = 0;
                Quit_With_Sound_Error(8);
            }
        }
    }
    if (digi_driver > 0) {
        AIL_init_driver(digi_driver_handle, digi_driver_description->io_port, digi_driver_description->irq,
            digi_driver_description->dma_channel, digi_driver_description->drq);
    }
    if (music_driver > 1) {
        AIL_init_driver(music_driver_handle, music_driver_description->io_port,
            music_driver_description->irq, music_driver_description->dma_channel,
            music_driver_description->drq);
    }
    /* LATENT BUG: with only a digi driver, the music would get a state table, timbre file name
       and timbre cache made for no driver: a one-paragraph table and a FAT. name read from the
       interrupt vectors. They are set up without a music_driver > 1 test, from
       music_driver_handle -1 (for which the AIL calls return 0) and the unset
       music_driver_description (0:0); nothing uses them, as playback_mode then stays below 2
       and no music plays */
    state_table_size = AIL_state_table_size(music_driver_handle);
    state_table_seg = Allocate_Far_Space((state_table_size >> 4) + 1);
    sequence_state_table = (long)Segment_To_Far_Pointer(state_table_seg);
    strcpy(timbre_file_name, "FAT.");
    Far_String_Copy(timbre_file_suffix, 0, music_driver_description->data_suffix);
    strcat(timbre_file_name, timbre_file_suffix);
    timbre_cache_size = AIL_default_timbre_cache_size(music_driver_handle);
    if (timbre_cache_size > 2000) {
        timbre_cache_size = 2000;
    }
    if (timbre_cache_size != 0) {
        timbre_cache_seg = Allocate_Far_Space(((unsigned long)timbre_cache_size >> 4) + 1);
        timbre_cache = Segment_To_Far_Pointer(timbre_cache_seg);
        AIL_define_timbre_cache(music_driver_handle, timbre_cache, timbre_cache_size);
    }
    sound_initialized = 1;
    timbre_buffer_seg = Allocate_Far_Space(20);    /* paragraphs */
    timbre_buffer = Segment_To_Far_Pointer(timbre_buffer_seg);
    /* the Roland drivers play a setup sequence and wait for it to end */
    if (music_driver == 9) {
        roland_setup_9_seg = Load_LBX_Entry("SNDDRV.LBX", 20);
        Play_Music_Or_Sound(roland_setup_9_seg);
        while (Get_Music_Status() != 2) {
        }
    }
    if (music_driver == 10) {
        roland_setup_10_seg = Load_LBX_Entry("SNDDRV.LBX", 21);
        Play_Music_Or_Sound(roland_setup_10_seg);
        while (Get_Music_Status() != 2) {
        }
    }
    return 1;
}
/*
 * Plays the loaded LBX entry at segment entry_seg: music (type 1, XMIDI, with its
 * timbres from the FAT. file) only in playback mode 2, a sound (type 2, VOC) in modes 1 and 2.
 * A bad entry quits through Quit_With_Sound_Error (9..16); returns 1 when nothing is played (else no value).
 */
int far Play_Music_Or_Sound(int entry_seg)
{
    int type;
    unsigned timbre;    /* bank in the high byte, patch in the low */

    if (sound_initialized == 0 || playback_mode == 0) {
        return 1;
    }
    /* the entry's first paragraph is its header: the tag 0xDEAF, the type, and 0xDEAD once its
       VOC data has been formatted; the data follows in the next paragraph */
    if (playback_mode == 2) {
        if (Far_Peek_Word(entry_seg, 0) != 0xDEAF) {
            AIL_shutdown(0L);
            Quit_With_Sound_Error(9);
        }
        type = Far_Peek_Word(entry_seg, 2);
        entry_seg++;
        if (type == 1) {
            if (music_driver < 2) {
                return 1;
            }
            Stop_Music();
            music_data = Segment_To_Far_Pointer(entry_seg);
            if (music_data == 0) {
                AIL_shutdown(0L);
                Quit_With_Sound_Error(10);
            }
            if ((music_sequence = AIL_register_sequence(music_driver_handle, music_data, 0,
                sequence_state_table, 0L)) == -1) {
                Quit_With_Sound_Error(11);
            }
            if (music_driver != 10) {
                timbre_file = DOS_Open_File(timbre_file_name, "rb");
                while ((timbre = AIL_timbre_request(music_driver_handle, music_sequence)) != 0xFFFF) {
                    cur_timbre = Load_Timbre(timbre_file, timbre >> 8, timbre & 0xFF);
                    if (cur_timbre != 0) {
                        AIL_install_timbre(music_driver_handle, timbre >> 8, timbre & 0xFF, cur_timbre);
                    } else {
                        AIL_shutdown(0L);
                        Quit_With_Sound_Error(12);
                    }
                }
                if (timbre_file != 0) {
                    DOS_Close_File(timbre_file);
                }
            }
            AIL_start_sequence(music_driver_handle, music_sequence);
        } else if (type == 2) {
            if (digi_driver == 0) {
                return 1;
            }
            sound_data = Segment_To_Far_Pointer(entry_seg);
            if (sound_data == 0) {
                AIL_shutdown(0L);
                Quit_With_Sound_Error(13);
            }
            if (Far_Peek_Word(entry_seg - 1, 4) != 0xDEAD) {
                if (digi_driver_handle != -1 && digi_driver > 0) {
                    AIL_stop_digital_playback(digi_driver_handle);
                }
                Far_Poke_Word(entry_seg - 1, 4, 0xDEAD);
                AIL_format_VOC_file(digi_driver_handle, sound_data, -1);
            }
            AIL_play_VOC_file(digi_driver_handle, sound_data, -1);
            AIL_start_digital_playback(digi_driver_handle);
        } else {
            Quit_With_Sound_Error(14);
        }
    }
    if (playback_mode == 1) {
        if (digi_driver == 0) {
            return 1;
        }
        if (Far_Peek_Word(entry_seg, 0) != 0xDEAF) {
            AIL_shutdown(0L);
            Quit_With_Sound_Error(15);
        }
        type = Far_Peek_Word(entry_seg, 2);
        entry_seg++;
        if (type == 2) {
            sound_data = Segment_To_Far_Pointer(entry_seg);
            if (sound_data == 0) {
                AIL_shutdown(0L);
                Quit_With_Sound_Error(16);
            }
            if (Far_Peek_Word(entry_seg - 1, 4) != 0xDEAD) {
                if (digi_driver_handle != -1 && digi_driver > 0) {
                    AIL_stop_digital_playback(digi_driver_handle);
                }
                AIL_format_VOC_file(digi_driver_handle, sound_data, -1);
                Far_Poke_Word(entry_seg - 1, 4, 0xDEAD);
            }
            AIL_play_VOC_file(digi_driver_handle, sound_data, -1);
            AIL_start_digital_playback(digi_driver_handle);
        }
    }
}
/* Sets the loaded music's volume, percent (clamped to 0..100), at once; returns 0 if the
   sound is not started (the original returns no value otherwise). */
int far Unused_Set_Music_Volume(int percent)
{
    int volume;    /* the compiler needs this copy for the bytes */

    if (sound_initialized == 0) {
        return 0;
    }
    if (music_sequence != -2) {
        if (percent < 0) {
            percent = 0;
        }
        if (percent > 100) {
            percent = 100;
        }
        volume = percent;
        AIL_set_relative_volume(music_driver_handle, music_sequence, volume, 0);
    }
}

/* Returns the music's volume in percent, or 0 if no music is loaded. */
int far Unused_Get_Music_Volume(void)
{
    int volume;    /* the compiler needs this copy for the bytes */

    if (sound_initialized == 0) {
        return 0;
    }
    if (music_sequence != -2) {
        volume = AIL_relative_volume(music_driver_handle, music_sequence);
        return volume;
    } else {
        return 0;
    }
}

/* Fades the playing music out over a second and stops the digitised sound; returns 0 if the
   sound is not started (the original returns no value otherwise). */
int far Fade_Music_And_Stop_Sound(void)
{
    int volume;    /* the target volume; the compiler needs it as a local for the bytes */

    if (sound_initialized == 0) {
        return 0;
    }
    if (music_sequence != -2) {
        volume = 0;
        if (AIL_sequence_status(music_driver_handle, music_sequence) == 1) {    /* playing */
            AIL_set_relative_volume(music_driver_handle, music_sequence, volume, 1000);
        }
    }
    if (digi_driver_handle != -1 && digi_driver > 0) {
        AIL_stop_digital_playback(digi_driver_handle);
    }
}

/* Returns the music's AIL sequence status (0 stopped, 1 playing, 2 done); 2 when the sound is
   not started or plays no music. */
int far Get_Music_Status(void)
{
    int status;    /* the compiler needs this copy for the bytes */

    if (sound_initialized == 0 || playback_mode < 2) {
        return 2;
    }
    status = AIL_sequence_status(music_driver_handle, music_sequence);
    return status;
}

/* Stops the music and releases its sequence; returns 0 if there is no music to stop (the
   original returns no value otherwise). */
int far Stop_Music(void)
{
    if (sound_initialized == 0) {
        return 0;
    }
    if (music_driver == 0 || playback_mode == 0) {    /* a separate test: one || gives other bytes */
        return 0;
    }
    /* the empty tests of the digi driver are the original's: their code is in the bytes */
    if (music_driver == 1) {
        if (digi_driver_handle != -1 && digi_driver > 0) {
        }
    } else {
        if (music_sequence != -2) {
            if (AIL_sequence_status(music_driver_handle, music_sequence) == 1) {
                AIL_stop_sequence(music_driver_handle, music_sequence);
            }
            AIL_release_sequence_handle(music_driver_handle, music_sequence);
            music_sequence = -2;
        }
        if (digi_driver_handle != -1) {
        }
    }
}

/* Shuts the sound drivers down (AIL_shutdown) and marks the sound as not started. */
void far Shutdown_Sound_Drivers(void)
{
    if ((music_driver != 0 || digi_driver != 0) && sound_initialized != 0) {
        AIL_shutdown("");
    }
    music_driver_handle = -1;
    digi_driver_handle = -1;
    sound_initialized = 0;
}

/* Sets playback_mode from mode (0 silent, 1 digitised sound only, 2 music too), as far as the
   drivers allow; modes 0 and 1 stop the music. */
void far Unused_Set_Playback_Mode(int mode)
{
    /* LATENT BUG: with no music driver but a digi driver, mode 0 would leave the digitised
       sound on and modes 1 and 2 would turn it off. The cases test music_driver != 0 for any
       sound, though Init_Sound_Drivers plays music_driver 0 with a digi driver as digitised
       sound only (playback_mode 1); nothing calls this routine */
    switch (mode) {
    case 0:
        if (music_driver != 0) {
            Stop_Music();
            playback_mode = 0;
        }
        break;
    case 1:
        if (music_driver != 0 && digi_driver > 0) {
            Stop_Music();
            playback_mode = 1;
        } else {
            Stop_Music();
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
                    *unused_blaster_settings[setting] = value;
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
/* Quits the game with the message for sound error error: 0..8 from Init_Sound_Drivers starting the
   drivers, 9..16 from Play_Music_Or_Sound playing an entry. */
void far Quit_With_Sound_Error(int error)
{
    char msg[120];

    /* BUG: when the sound drivers fail to start, the game quits saying only "reconfigure
       hardware options", never what went wrong. Errors 0..8 build msg with strcpy where
       strcat was meant, so each part overwrites the last */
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
    Quit_With_Message(msg);
}
#pragma option -a-



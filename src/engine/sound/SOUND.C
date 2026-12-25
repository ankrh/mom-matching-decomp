/*
 * Music and digitized sound through the Audio Interface Library (AIL.ASM): starting and stopping the
 * drivers, playing LBX entries with their timbres, fading, and the BLASTER settings.
 */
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
int music_driver = DRIVER_NONE;         /* a DRIVER_ constant */
int digi_driver = DRIVER_NONE;         /* a DRIVER_ constant */
int sound_initialized = 0;
int music_driver_handle = -1;        /* -1 none */
int digi_driver_handle = -1;        /* -1 none */
int music_sequence = SEQUENCE_NONE;
int unused_sequence = -2;
long sequence_state_table = 0;
long unused_sequence_state_table = 0;
int playback_mode = PLAY_NOTHING;         /* PLAY_ constants */
char blaster_setting_letters[6] = "AIDT";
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
        DOS_Read_File(&timbre_entry, 0, 6, 1, file);
        if (timbre_entry.bank == -1) {
            return 0;
        }
    } while (timbre_entry.bank != bank || timbre_entry.patch != patch);
    DOS_Seek_File(file, timbre_entry.offset, 0, 0);
    DOS_Read_File(&timbre_size, 0, 2, 1, file, 0);
    *timbre_buffer = timbre_size;
    DOS_Read_File(timbre_buffer + 1, timbre_size - 2, 1, file);
    return timbre_buffer;
}

/* Loads and starts the music and digi drivers (DRIVER_ constants; -1 settings keep the
   driver's own I/O port, IRQ and DMA channel), sets playback_mode from mode, and quits the game
   through Quit_With_Sound_Error if a driver fails; returns 1, at once if already started. */
int far Init_Sound_Drivers(int music_drv, int mode, int music_io, int music_irq, int music_dma,
                  int digi_drv, int digi_io, int digi_irq, int digi_dma)
{
    int card_type;
    int mt32_setup_seg;    /* SNDDRV.LBX entry 20, played to set up a Roland MT-32 */
    int midi_setup_seg;    /* SNDDRV.LBX entry 21, played to set up a General MIDI card */
    int music_settings_given;
    int timbre_cache_seg;
    int unused;
    int state_table_seg;
    int timbre_buffer_seg;
    int digi_settings_given;
    int far *timbre_cache;
    unsigned long state_table_size;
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
    if (music_drv == DRIVER_NONE && digi_drv == DRIVER_NONE) {
        playback_mode = PLAY_NOTHING;
        return 1;
    } else if (music_drv == DRIVER_PC_SPEAKER) {    /* no music, digitized sound only */
        playback_mode = PLAY_SOUNDS;
    } else {
        if (mode == PLAY_SOUNDS && digi_drv == DRIVER_NONE) {
            playback_mode = PLAY_NOTHING;
            return 1;
        } else {
            playback_mode = PLAY_SOUNDS;
        }
        if (mode == PLAY_MUSIC_AND_SOUNDS && music_driver > DRIVER_PC_SPEAKER) {
            playback_mode = PLAY_MUSIC_AND_SOUNDS;
        } else if (digi_drv == DRIVER_NONE) {
            playback_mode = PLAY_NOTHING;
            return 1;
        } else {
            playback_mode = PLAY_SOUNDS;
        }
    }
    /* a Sound Blaster Pro: the BLASTER variable's T setting picks the driver for the card */
    if (music_driver == DRIVER_SB_PRO_EARLY || music_driver == DRIVER_SB_PRO_LATER) {
        card_type = Read_Blaster_Settings();
        if (card_type == 0) {
            Quit_With_Sound_Error(SOUND_ERROR_NO_BLASTER);
        }
        switch (card_type) {
        case BLASTER_1:
            music_driver = DRIVER_SOUND_BLASTER;
            music_drv = DRIVER_SOUND_BLASTER;
            break;
        case BLASTER_2:
            music_driver = DRIVER_SOUND_BLASTER;
            music_drv = DRIVER_SOUND_BLASTER;
            break;
        case BLASTER_PRO_EARLY:
            music_driver = DRIVER_SB_PRO_EARLY;
            music_drv = DRIVER_SB_PRO_EARLY;
            break;
        case BLASTER_PRO_LATER:
            music_driver = DRIVER_SB_PRO_LATER;
            music_drv = DRIVER_SB_PRO_LATER;
            break;
        }
    }
    /* SNDDRV.LBX holds each driver's music driver, then its digi driver */
    if (music_driver > DRIVER_PC_SPEAKER) {
        music_driver_image = Segment_To_Far_Pointer(Load_LBX_Entry("SNDDRV.LBX", (music_drv - 1) * 2));
    }
    if (digi_driver > DRIVER_NONE) {
        digi_driver_image = Segment_To_Far_Pointer(Load_LBX_Entry("SNDDRV.LBX", (digi_driver - 1) * 2 + 1));
    }
    AIL_startup();
    if (music_driver > DRIVER_PC_SPEAKER) {
        music_driver_handle = AIL_register_driver(music_driver_image);
    }
    if (digi_driver > DRIVER_NONE) {
        digi_driver_handle = AIL_register_driver(digi_driver_image);
    }
    if (music_driver_handle == -1 && music_driver > DRIVER_PC_SPEAKER) {
        AIL_shutdown(0L);
        playback_mode = PLAY_NOTHING;
        Quit_With_Sound_Error(SOUND_ERROR_MUSIC_DRIVER);
    }
    if (digi_driver_handle == -1 && digi_driver > DRIVER_NONE) {
        AIL_shutdown(0L);
        playback_mode = PLAY_NOTHING;
        Quit_With_Sound_Error(SOUND_ERROR_DIGI_DRIVER);
    }
    if (music_driver > DRIVER_PC_SPEAKER) {
        music_driver_description = AIL_describe_driver(music_driver_handle);
    }
    if (digi_driver > DRIVER_NONE) {
        digi_driver_description = AIL_describe_driver(digi_driver_handle);
    }
    /* the driver type is tested before whether there is a driver: with none, the test reads
       through the unset description pointer, harmlessly, as the && then fails */
    if (music_driver_description->driver_type != XMIDI_DRIVER && music_driver > DRIVER_PC_SPEAKER) {
        AIL_shutdown(0L);
        playback_mode = PLAY_NOTHING;
        Quit_With_Sound_Error(SOUND_ERROR_NOT_XMIDI_DRIVER);
    }
    if (digi_driver_description->driver_type != DSP_DRIVER && digi_driver > DRIVER_NONE) {
        AIL_shutdown(0L);
        playback_mode = PLAY_NOTHING;
        Quit_With_Sound_Error(SOUND_ERROR_NOT_DSP_DRIVER);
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
    if (music_driver > DRIVER_PC_SPEAKER) {
        if (AIL_detect_device(music_driver_handle, music_driver_description->io_port,
            music_driver_description->irq, music_driver_description->dma_channel,
            music_driver_description->drq) == 0) {
            if (music_settings_given) {
                /* BUG: when a Sound Blaster music card is not found at the I/O port INSTALL gave
                   it, the retry meant to use the driver's own settings passes the driver a stray
                   IRQ and DMA channel, and can quit the game where the driver's own would find the
                   card. music_dma_default, music_io_default and music_irq_default are all
                   restored, though only those of the given settings were saved; the game gives a
                   music driver no DMA channel, and only the Roland ones an IRQ, unless the digi
                   card is CARD_SB_PRO_LATER, so the rest are unset locals. The Roland drivers get
                   a stray DMA channel too, but find the card all the same: their detection reads
                   only the I/O port */
                music_driver_description->dma_channel = music_dma_default;
                music_driver_description->io_port = music_io_default;
                music_driver_description->irq = music_irq_default;
                if (AIL_detect_device(music_driver_handle, music_driver_description->io_port,
                        music_driver_description->irq, music_driver_description->dma_channel,
                        music_driver_description->drq)
                    == 0) {
                    AIL_shutdown(0L);
                    playback_mode = PLAY_NOTHING;
                    Quit_With_Sound_Error(SOUND_ERROR_MUSIC_SETTINGS);
                }
            } else {
                AIL_shutdown(0L);
                playback_mode = PLAY_NOTHING;
                Quit_With_Sound_Error(SOUND_ERROR_NO_MUSIC_CARD);
            }
        }
    }
    if (digi_driver > DRIVER_NONE) {
        if (AIL_detect_device(digi_driver_handle, digi_driver_description->io_port,
            digi_driver_description->irq, digi_driver_description->dma_channel,
            digi_driver_description->drq) == 0) {
            if (digi_settings_given) {
                /* BUG: when a Pro Audio Spectrum is not found at the settings INSTALL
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
                        digi_driver_description->drq)
                    == 0) {
                    AIL_shutdown(0L);
                    playback_mode = PLAY_NOTHING;
                    Quit_With_Sound_Error(SOUND_ERROR_DIGI_SETTINGS);
                }
            } else {
                AIL_shutdown(0L);
                playback_mode = PLAY_NOTHING;
                Quit_With_Sound_Error(SOUND_ERROR_NO_DIGI_CARD);
            }
        }
    }
    if (digi_driver > DRIVER_NONE) {
        AIL_init_driver(digi_driver_handle, digi_driver_description->io_port, digi_driver_description->irq,
            digi_driver_description->dma_channel, digi_driver_description->drq);
    }
    if (music_driver > DRIVER_PC_SPEAKER) {
        AIL_init_driver(music_driver_handle, music_driver_description->io_port,
            music_driver_description->irq, music_driver_description->dma_channel,
            music_driver_description->drq);
    }
    /* LATENT BUG: with only a digi driver, the music would get a state table, timbre file name
       and timbre cache made for no driver: a one-paragraph table and a FAT. name read from the
       interrupt vectors. They are set up without a music_driver > DRIVER_PC_SPEAKER test, from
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
    if (music_driver == DRIVER_MT32) {
        mt32_setup_seg = Load_LBX_Entry("SNDDRV.LBX", 20);
        Play_Music_Or_Sound(mt32_setup_seg);
        while (Get_Music_Status() != SEQUENCE_DONE) {
        }
    }
    if (music_driver == DRIVER_GENERAL_MIDI) {
        midi_setup_seg = Load_LBX_Entry("SNDDRV.LBX", 21);
        Play_Music_Or_Sound(midi_setup_seg);
        while (Get_Music_Status() != SEQUENCE_DONE) {
        }
    }
    return 1;
}

/*
 * Plays the loaded LBX entry at segment entry_seg: music (ENTRY_MUSIC, XMIDI, with its
 * timbres from the FAT. file) only with playback_mode PLAY_MUSIC_AND_SOUNDS, a sound (ENTRY_SOUND, VOC) also
 * with PLAY_SOUNDS. A bad entry quits through Quit_With_Sound_Error (9..16); returns 1 when nothing is
 * played (else no value).
 */
int far Play_Music_Or_Sound(int entry_seg)
{
    int type;
    unsigned timbre;    /* bank in the high byte, patch in the low */

    if (sound_initialized == 0 || playback_mode == PLAY_NOTHING) {
        return 1;
    }
    /* the entry's first paragraph is its header; the data follows in the next */
    if (playback_mode == PLAY_MUSIC_AND_SOUNDS) {
        if (Far_Peek_Word(entry_seg, SOUND_SIGNATURE_AT) != SOUND_SIGNATURE) {
            AIL_shutdown(0L);
            Quit_With_Sound_Error(SOUND_ERROR_NOT_SOUND_FILE);
        }
        type = Far_Peek_Word(entry_seg, SOUND_TYPE_AT);
        entry_seg++;
        if (type == ENTRY_MUSIC) {
            if (music_driver < DRIVER_ADLIB) {
                return 1;
            }
            Stop_Music();
            music_data = Segment_To_Far_Pointer(entry_seg);
            if (music_data == 0) {
                AIL_shutdown(0L);
                Quit_With_Sound_Error(SOUND_ERROR_NO_MUSIC_DATA);
            }
            if ((music_sequence = AIL_register_sequence(music_driver_handle, music_data, 0,
                sequence_state_table, 0L)) == -1) {
                Quit_With_Sound_Error(SOUND_ERROR_SEQUENCE);
            }
            if (music_driver != DRIVER_GENERAL_MIDI) {
                timbre_file = DOS_Open_File(timbre_file_name, "rb");
                while ((timbre = AIL_timbre_request(music_driver_handle, music_sequence)) != 0xFFFF) {
                    cur_timbre = Load_Timbre(timbre_file, timbre >> 8, timbre & 0xFF);
                    if (cur_timbre != 0) {
                        AIL_install_timbre(music_driver_handle, timbre >> 8, timbre & 0xFF, cur_timbre);
                    } else {
                        AIL_shutdown(0L);
                        Quit_With_Sound_Error(SOUND_ERROR_TIMBRE);
                    }
                }
                if (timbre_file != 0) {
                    DOS_Close_File(timbre_file);
                }
            }
            AIL_start_sequence(music_driver_handle, music_sequence);
        } else if (type == ENTRY_SOUND) {
            if (digi_driver == DRIVER_NONE) {
                return 1;
            }
            sound_data = Segment_To_Far_Pointer(entry_seg);
            if (sound_data == 0) {
                AIL_shutdown(0L);
                Quit_With_Sound_Error(SOUND_ERROR_NO_SOUND_DATA);
            }
            if (Far_Peek_Word(entry_seg - 1, SOUND_FORMATTED_AT) != SOUND_FORMATTED) {
                if (digi_driver_handle != -1 && digi_driver > DRIVER_NONE) {
                    AIL_stop_digital_playback(digi_driver_handle);
                }
                Far_Poke_Word(entry_seg - 1, SOUND_FORMATTED_AT, SOUND_FORMATTED);
                AIL_format_VOC_file(digi_driver_handle, sound_data, -1);
            }
            AIL_play_VOC_file(digi_driver_handle, sound_data, -1);
            AIL_start_digital_playback(digi_driver_handle);
        } else {
            Quit_With_Sound_Error(SOUND_ERROR_ENTRY_TYPE);
        }
    }
    if (playback_mode == PLAY_SOUNDS) {
        if (digi_driver == DRIVER_NONE) {
            return 1;
        }
        if (Far_Peek_Word(entry_seg, SOUND_SIGNATURE_AT) != SOUND_SIGNATURE) {
            AIL_shutdown(0L);
            Quit_With_Sound_Error(SOUND_ERROR_NOT_SOUND_FILE_2);
        }
        type = Far_Peek_Word(entry_seg, SOUND_TYPE_AT);
        entry_seg++;
        if (type == ENTRY_SOUND) {
            sound_data = Segment_To_Far_Pointer(entry_seg);
            if (sound_data == 0) {
                AIL_shutdown(0L);
                Quit_With_Sound_Error(SOUND_ERROR_NO_SOUND_DATA_2);
            }
            if (Far_Peek_Word(entry_seg - 1, SOUND_FORMATTED_AT) != SOUND_FORMATTED) {
                if (digi_driver_handle != -1 && digi_driver > DRIVER_NONE) {
                    AIL_stop_digital_playback(digi_driver_handle);
                }
                AIL_format_VOC_file(digi_driver_handle, sound_data, -1);
                Far_Poke_Word(entry_seg - 1, SOUND_FORMATTED_AT, SOUND_FORMATTED);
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
    int volume;

    if (sound_initialized == 0) {
        return 0;
    }
    if (music_sequence != SEQUENCE_NONE) {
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
    int volume;

    if (sound_initialized == 0) {
        return 0;
    }
    if (music_sequence != SEQUENCE_NONE) {
        volume = AIL_relative_volume(music_driver_handle, music_sequence);
        return volume;
    } else {
        return 0;
    }
}

/* Fades the playing music out over a second and stops the digitized sound; returns 0 if the
   sound is not started (the original returns no value otherwise). */
int far Fade_Music_And_Stop_Sound(void)
{
    int volume;    /* the target volume */

    if (sound_initialized == 0) {
        return 0;
    }
    if (music_sequence != SEQUENCE_NONE) {
        volume = 0;
        if (AIL_sequence_status(music_driver_handle, music_sequence) == SEQUENCE_PLAYING) {
            AIL_set_relative_volume(music_driver_handle, music_sequence, volume, 1000);
        }
    }
    if (digi_driver_handle != -1 && digi_driver > DRIVER_NONE) {
        AIL_stop_digital_playback(digi_driver_handle);
    }
}

/* Returns the music's AIL sequence status (0 stopped, else a SEQUENCE_ constant); SEQUENCE_DONE when the sound is
   not started or plays no music. */
int far Get_Music_Status(void)
{
    int status;

    if (sound_initialized == 0 || playback_mode < PLAY_MUSIC_AND_SOUNDS) {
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
    if (music_driver == DRIVER_NONE || playback_mode == PLAY_NOTHING) {
        return 0;
    }
    if (music_driver == DRIVER_PC_SPEAKER) {
        if (digi_driver_handle != -1 && digi_driver > DRIVER_NONE) {
        }
    } else {
        if (music_sequence != SEQUENCE_NONE) {
            if (AIL_sequence_status(music_driver_handle, music_sequence) == SEQUENCE_PLAYING) {
                AIL_stop_sequence(music_driver_handle, music_sequence);
            }
            AIL_release_sequence_handle(music_driver_handle, music_sequence);
            music_sequence = SEQUENCE_NONE;
        }
        if (digi_driver_handle != -1) {
        }
    }
}

/* Shuts the sound drivers down (AIL_shutdown) and marks the sound as not started. */
void far Shutdown_Sound_Drivers(void)
{
    if ((music_driver != DRIVER_NONE || digi_driver != DRIVER_NONE) && sound_initialized != 0) {
        AIL_shutdown("");
    }
    music_driver_handle = -1;
    digi_driver_handle = -1;
    sound_initialized = 0;
}

/* Sets playback_mode from mode (a PLAY_ constant), as far as the
   drivers allow; PLAY_NOTHING and PLAY_SOUNDS stop the music. */
void far Unused_Set_Playback_Mode(int mode)
{
    /* LATENT BUG: with no music driver but a digi driver, PLAY_NOTHING would leave the digitized
       sound on and the other two would turn it off. The cases test music_driver != DRIVER_NONE for any
       sound, though Init_Sound_Drivers plays DRIVER_NONE with a digi driver as digitized
       sound only (PLAY_SOUNDS); nothing calls this routine */
    switch (mode) {
    case PLAY_NOTHING:
        if (music_driver != DRIVER_NONE) {
            Stop_Music();
            playback_mode = PLAY_NOTHING;
        }
        break;
    case PLAY_SOUNDS:
        if (music_driver != DRIVER_NONE && digi_driver > DRIVER_NONE) {
            Stop_Music();
            playback_mode = PLAY_SOUNDS;
        } else {
            Stop_Music();
            playback_mode = PLAY_NOTHING;
        }
        break;
    case PLAY_MUSIC_AND_SOUNDS:
        if (music_driver > DRIVER_PC_SPEAKER) {
            playback_mode = PLAY_MUSIC_AND_SOUNDS;
        } else if (music_driver == DRIVER_PC_SPEAKER) {
            playback_mode = PLAY_SOUNDS;
        } else {
            playback_mode = PLAY_NOTHING;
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
    case SOUND_ERROR_NO_BLASTER:
        strcpy(msg, "You selected an invalid sound driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case SOUND_ERROR_MUSIC_DRIVER:
        strcpy(msg, "You selected an invalid sound driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case SOUND_ERROR_DIGI_DRIVER:
        strcpy(msg, "You selected an invalid digi driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case SOUND_ERROR_NOT_XMIDI_DRIVER:
        strcpy(msg, "Sound driver is not a valid XMIDI driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case SOUND_ERROR_NOT_DSP_DRIVER:
        strcpy(msg, "Digi driver is not a valid DSP driver, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case SOUND_ERROR_MUSIC_SETTINGS:
        strcpy(msg, "Music ");
        strcpy(msg, "I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case SOUND_ERROR_NO_MUSIC_CARD:
        strcpy(msg, "Music I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case SOUND_ERROR_DIGI_SETTINGS:
        strcpy(msg, "Digi Driver ");
        strcpy(msg, "I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case SOUND_ERROR_NO_DIGI_CARD:
        strcpy(msg, "Digi Driver ");
        strcpy(msg, "I/O parameters are incorrect, ");
        strcpy(msg, "reconfigure hardware options");
        break;
    case SOUND_ERROR_NOT_SOUND_FILE:
        strcpy(msg, "Not a valid sound file");
        break;
    case SOUND_ERROR_NO_MUSIC_DATA:
        strcpy(msg, "Couldn't load XMIDI file");
        break;
    case SOUND_ERROR_SEQUENCE:
        strcpy(msg, "Sequence did not register");
        break;
    case SOUND_ERROR_TIMBRE:
        strcpy(msg, "Timbre not found");
        break;
    case SOUND_ERROR_NO_SOUND_DATA:
        strcpy(msg, "Could not load");
        strcat(msg, " sound file");
        break;
    case SOUND_ERROR_ENTRY_TYPE:
        strcpy(msg, "Not a valid");
        strcat(msg, " sound file");
        break;
    case SOUND_ERROR_NOT_SOUND_FILE_2:
        strcpy(msg, "Not a valid");
        strcat(msg, " sound file");
        break;
    case SOUND_ERROR_NO_SOUND_DATA_2:
        strcpy(msg, "Could not load sound file");
        break;
    }
    Quit_With_Message(msg);
}
#pragma option -a-

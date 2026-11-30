#include "global.h"

#include <audsrv.h>
#include <kernel.h>

#define AUDIO_BUFFER_CHUNKS  8
#define AUDIO_BUFFER_SIZE   4096
#define AUDIO_VOLUME_SHIFT  8
#define AUDIO_VOLUME_ONE    (1 << AUDIO_VOLUME_SHIFT)
#define MUSIC_RING_SIZE     (128 * 1024)
#define MUSIC_READ_SIZE     (8 * 1024)

struct audio_buffer_data
{
    char data[AUDIO_BUFFER_SIZE];    
};

struct audio_buffer
{
    struct audio_buffer_data chunks[AUDIO_BUFFER_CHUNKS];
    int read_pos;
    int write_pos;
    int written;

    bool playing;

    float speed;
    int src_buffer_size;
};

volatile struct audio_buffer g_audio_buffer;

#define AUDIO_SFX_CHANNELS 6

struct sample_t
{
    short l, r;
};

struct AudioSfx
{
    bool in_use;
    struct sample_t *samples;
    int sample_count;
    int volume;
};

struct AudioSfxChannel
{
    bool active;
    int sfx_id;
    int position;
};

struct AudioFlameChannel
{
    int position;
    int volume;
    int target_volume;
};

struct AudioSfx g_audio_sfx[AUDIO_SFX_COUNT];
volatile struct AudioSfxChannel g_audio_sfx_channels[AUDIO_SFX_CHANNELS];
volatile struct AudioFlameChannel g_audio_flame_channel;

static short audio_clamp_sample(int sample)
{
    if (sample > 32767) return 32767;
    if (sample < -32768) return -32768;
    return sample;
}

static int audio_volume_from_float(float volume)
{
    if (volume <= 0.0f) return 0;
    return (int)(volume * (float)AUDIO_VOLUME_ONE + 0.5f);
}

static int audio_get_music_volume()
{
    return CLAMP(g_settings.music_volume, 0, 10) * AUDIO_VOLUME_ONE / 10;
}

static int audio_get_sfx_volume()
{
    return CLAMP(g_settings.sfx_volume, 0, 10) * AUDIO_VOLUME_ONE / 10;
}

void audio_callback(void* buf, unsigned int length, void *userdata)
{    
    unsigned int buffer_size = length * sizeof(struct sample_t);
    struct sample_t *out = (struct sample_t *)buf;
    int sample_count = length;

    if (!g_settings.audio)
    {
        memset(buf, 0, buffer_size);
        return;
    }

    if (g_audio_buffer.playing && !g_debug_info.force_score_flames)
    {
        if (g_audio_buffer.written > 0)
        {
            memcpy((void*)buf, (void*)(g_audio_buffer.chunks[g_audio_buffer.read_pos].data), buffer_size);
            g_audio_buffer.read_pos = (g_audio_buffer.read_pos + 1) % AUDIO_BUFFER_CHUNKS;
            g_audio_buffer.written--;
        }
        else
        {
            g_debug_info.audio_wait_read++;
            memset(buf, 0, AUDIO_BUFFER_SIZE);
        }
    }
    else
    {
        memset(buf, 0, buffer_size);
    }

    int music_volume = audio_get_music_volume();
    if (music_volume < AUDIO_VOLUME_ONE)
    {
        for (int i = 0; i < sample_count; i++)
        {
            out[i].l = (short)((out[i].l * music_volume) >> AUDIO_VOLUME_SHIFT);
            out[i].r = (short)((out[i].r * music_volume) >> AUDIO_VOLUME_SHIFT);
        }
    }

    int sfx_master_volume = audio_get_sfx_volume();
    for (int channel_index = 0; channel_index < AUDIO_SFX_CHANNELS; channel_index++)
    {
        volatile struct AudioSfxChannel *channel = &g_audio_sfx_channels[channel_index];
        if (!channel->active) continue;
        if (channel->sfx_id < 0 || channel->sfx_id >= AUDIO_SFX_COUNT)
        {
            channel->active = false;
            continue;
        }

        struct AudioSfx *sfx = &g_audio_sfx[channel->sfx_id];
        if (!sfx->in_use)
        {
            channel->active = false;
            continue;
        }

        int volume = (sfx->volume * sfx_master_volume) >> AUDIO_VOLUME_SHIFT;
        if (volume <= 0)
        {
            continue;
        }

        for (int i = 0; i < sample_count; i++)
        {
            if (channel->position >= sfx->sample_count)
            {
                channel->active = false;
                break;
            }

            struct sample_t sample = sfx->samples[channel->position++];
            out[i].l = audio_clamp_sample(out[i].l + ((sample.l * volume) >> AUDIO_VOLUME_SHIFT));
            out[i].r = audio_clamp_sample(out[i].r + ((sample.r * volume) >> AUDIO_VOLUME_SHIFT));
        }
    }

    struct AudioSfx *flame_sfx = &g_audio_sfx[AUDIO_SFX_FLAME];
    if (flame_sfx->in_use && flame_sfx->sample_count > 0 &&
        (g_audio_flame_channel.volume > 0 || g_audio_flame_channel.target_volume > 0))
    {
        int volume = g_audio_flame_channel.volume;
        int target = g_audio_flame_channel.target_volume;
        volume += ((target - volume) * 46) >> AUDIO_VOLUME_SHIFT;
        int position = g_audio_flame_channel.position;
        int volume_fixed = (flame_sfx->volume * volume * sfx_master_volume) >> (AUDIO_VOLUME_SHIFT * 2);

        if (volume_fixed > 0)
        {
            for (int i = 0; i < sample_count; i++)
            {
                if (position >= flame_sfx->sample_count) position = 0;

                struct sample_t sample = flame_sfx->samples[position++];
                out[i].l = audio_clamp_sample(out[i].l + ((sample.l * volume_fixed) >> AUDIO_VOLUME_SHIFT));
                out[i].r = audio_clamp_sample(out[i].r + ((sample.r * volume_fixed) >> AUDIO_VOLUME_SHIFT));
            }
        }

        g_audio_flame_channel.volume = volume;
        g_audio_flame_channel.position = position;
    }
}


#define AUDIO_MIX_SAMPLES 1024
static volatile bool g_audio_cb_enabled = true;
static volatile bool g_audio_running = false;
static short g_audio_mix[AUDIO_MIX_SAMPLES * 2] __attribute__((aligned(64)));
static unsigned char g_audio_stack[16 * 1024] __attribute__((aligned(16)));
extern void *_gp;

static void audio_thread_func(void *arg)
{
    while (g_audio_running)
    {
        audsrv_wait_audio(sizeof(g_audio_mix));
        if (g_audio_cb_enabled) audio_callback(g_audio_mix, AUDIO_MIX_SAMPLES, NULL);
        else memset(g_audio_mix, 0, sizeof(g_audio_mix));
        audsrv_play_audio((char *)g_audio_mix, sizeof(g_audio_mix));
    }
}

static void audio_start_thread()
{
    struct audsrv_fmt_t fmt = { 44100, 16, 2 };
    audsrv_set_format(&fmt);
    audsrv_set_volume(MAX_VOLUME);

    ee_thread_t t;
    memset(&t, 0, sizeof(t));
    t.func = (void *)audio_thread_func;
    t.stack = g_audio_stack;
    t.stack_size = sizeof(g_audio_stack);
    t.gp_reg = &_gp;
    t.initial_priority = 20;
    int id = CreateThread(&t);
    if (id < 0) return;
    g_audio_running = true;
    StartThread(id, NULL);
}

void audio_init()
{
    audio_start_thread();

    g_audio_buffer.playing = false;

    g_debug_info.audio_wait_read = 0;
    g_debug_info.audio_wait_write = 0;

    for (int i = 0; i < AUDIO_SFX_COUNT; i++)
    {
        g_audio_sfx[i].in_use = false;
        g_audio_sfx[i].samples = NULL;
        g_audio_sfx[i].sample_count = 0;
        g_audio_sfx[i].volume = AUDIO_VOLUME_ONE;
    }

    for (int i = 0; i < AUDIO_SFX_CHANNELS; i++)
    {
        g_audio_sfx_channels[i].active = false;
    }

    g_audio_flame_channel.position = 0;
    g_audio_flame_channel.volume = 0;
    g_audio_flame_channel.target_volume = 0;
}
char temp_buffer[AUDIO_BUFFER_SIZE];

static struct
{
    FILE *fp;
    long start;
    long size;
    long pos;
    char *ring;
    int head;
    int fill;
} g_music;

static char g_music_tmp[MUSIC_READ_SIZE] __attribute__((aligned(64)));
static char g_music_src[AUDIO_BUFFER_SIZE] __attribute__((aligned(64)));

static int audio_music_refill()
{
    int n = (int)MIN((long)MUSIC_READ_SIZE, g_music.size - g_music.pos);
    if (fread(g_music_tmp, 1, n, g_music.fp) != (size_t)n) return -1;

    int tail = (g_music.head + g_music.fill) % MUSIC_RING_SIZE;
    int first = MIN(n, MUSIC_RING_SIZE - tail);
    memcpy(g_music.ring + tail, g_music_tmp, first);
    memcpy(g_music.ring, g_music_tmp + first, n - first);
    g_music.fill += n;

    g_music.pos += n;
    if (g_music.pos >= g_music.size)
    {
        g_music.pos = 0;
        if (fseek(g_music.fp, g_music.start, SEEK_SET) != 0) return -1;
    }
    return n;
}

void audio_update()
{
    if (!g_audio_buffer.playing) return;

    if (g_music.fill <= MUSIC_RING_SIZE - MUSIC_READ_SIZE && audio_music_refill() < 0)
    {
        g_audio_buffer.playing = false;
        return;
    }

    int len = g_audio_buffer.src_buffer_size;
    while (g_audio_buffer.written < AUDIO_BUFFER_CHUNKS)
    {
        if (g_music.fill < len)
        {
            g_debug_info.audio_wait_write++;
            break;
        }

        int first = MIN(len, MUSIC_RING_SIZE - g_music.head);
        memcpy(g_music_src, g_music.ring + g_music.head, first);
        memcpy(g_music_src + first, g_music.ring, len - first);
        g_music.head = (g_music.head + len) % MUSIC_RING_SIZE;
        g_music.fill -= len;

        struct sample_t *dst = (struct sample_t *)g_audio_buffer.chunks[g_audio_buffer.write_pos].data;
        struct sample_t *src = (struct sample_t *)g_music_src;
        float i_src = 0.0f;
        float inc = g_audio_buffer.speed;

        for (int i = 0; i < AUDIO_BUFFER_SIZE / 4; i++)
        {
            int index = (int)roundf(i_src);
            dst[i] = src[index];
            i_src += inc;
        }

        g_audio_buffer.write_pos = (g_audio_buffer.write_pos + 1) % AUDIO_BUFFER_CHUNKS;
        DIntr();
        g_audio_buffer.written++;
        EIntr();
    }
}

void audio_end()
{
    g_audio_cb_enabled = false;
}

void audio_resume()
{
g_audio_cb_enabled = true;
}

const char *audio_error_text(int code)
{
    switch (code)
    {
        case -1: return "Music not found: rebuild Balatro.pak";
        case -2: return "Music: can't reopen Balatro.pak";
        case -3: return "Music: out of memory";
        default: return "Music: read error";
    }
}

int audio_play_music(const char *filename, float speed)
{
    long offset = 0;
    size_t size = 0;
    if (!archive_get_file_range(filename, &offset, &size) || size < MUSIC_READ_SIZE) return -1;

    audio_stop();

    g_music.fp = platform_fopen(g_settings.archive_file_name, "rb");
    if (!g_music.fp) return -2;

    if (!g_music.ring) g_music.ring = malloc(MUSIC_RING_SIZE);
    if (!g_music.ring)
    {
        audio_stop();
        return -3;
    }

    g_music.start = offset;
    g_music.size = (long)(size & ~3u);
    g_music.pos = 0;
    g_music.head = 0;
    g_music.fill = 0;

    if (fseek(g_music.fp, offset, SEEK_SET) != 0)
    {
        audio_stop();
        return -4;
    }
    while (g_music.fill <= MUSIC_RING_SIZE - MUSIC_READ_SIZE)
    {
        if (audio_music_refill() < 0)
        {
            audio_stop();
            return -4;
        }
    }

    g_audio_buffer.read_pos = 0;
    g_audio_buffer.write_pos = 0;
    g_audio_buffer.written = 0;
    g_audio_buffer.speed = (speed > 1.0f ? 1.0f : (speed <= 0.0f ? 1.0f : speed));
    g_audio_buffer.src_buffer_size = (int)((float)(AUDIO_BUFFER_SIZE / 4) * g_audio_buffer.speed) * 4;
    g_audio_buffer.playing = true;
    return 0;
}

void audio_stop()
{
    g_audio_buffer.playing = false;
    g_audio_buffer.read_pos = 0;
    g_audio_buffer.write_pos = 0;
    g_audio_buffer.written = 0;
    if (g_music.fp)
    {
        fclose(g_music.fp);
        g_music.fp = NULL;
    }
}

int audio_load_sfx_from_archive(int sfx_id, char *filename, float volume)
{
    if (sfx_id < 0 || sfx_id >= AUDIO_SFX_COUNT) return -1;

    size_t size = 0;
    uint8_t *data = archive_load_file_entry(filename, &size);
    if (!data) return -1;
    if (size < sizeof(struct sample_t))
    {
        free(data);
        return -1;
    }

    if (g_audio_sfx[sfx_id].in_use) free(g_audio_sfx[sfx_id].samples);

    g_audio_sfx[sfx_id].samples = (struct sample_t *)data;
    g_audio_sfx[sfx_id].sample_count = size / sizeof(struct sample_t);
    g_audio_sfx[sfx_id].volume = audio_volume_from_float(volume);
    g_audio_sfx[sfx_id].in_use = true;
    return sfx_id;
}

void audio_play_sfx(int sfx_id)
{
    if (!g_settings.audio) return;
    if (sfx_id < 0 || sfx_id >= AUDIO_SFX_COUNT || !g_audio_sfx[sfx_id].in_use) return;

    int channel_index = -1;
    for (int i = 0; i < AUDIO_SFX_CHANNELS; i++)
    {
        if (!g_audio_sfx_channels[i].active)
        {
            channel_index = i;
            break;
        }
    }

    if (channel_index < 0) channel_index = 0;

    g_audio_sfx_channels[channel_index].sfx_id = sfx_id;
    g_audio_sfx_channels[channel_index].position = 0;
    g_audio_sfx_channels[channel_index].active = true;
}

void audio_set_score_flame_intensity(float intensity)
{
    if (!g_settings.audio)
    {
        g_audio_flame_channel.target_volume = 0;
        return;
    }

    float target_volume = CLAMP(intensity / 4.0f, 0.0f, 1.0f) * 2.35f;
    g_audio_flame_channel.target_volume = audio_volume_from_float(target_volume);
}

void audio_destroy_sfx()
{
    for (int i = 0; i < AUDIO_SFX_CHANNELS; i++)
    {
        g_audio_sfx_channels[i].active = false;
    }

    g_audio_flame_channel.target_volume = 0;
    g_audio_flame_channel.volume = 0;
    g_audio_flame_channel.position = 0;

    for (int i = 0; i < AUDIO_SFX_COUNT; i++)
    {
        if (g_audio_sfx[i].in_use)
        {
            free(g_audio_sfx[i].samples);
            g_audio_sfx[i].samples = NULL;
            g_audio_sfx[i].sample_count = 0;
            g_audio_sfx[i].in_use = false;
        }
    }
}

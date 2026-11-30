#include "global.h"

#include <unistd.h>

#include "ini.c"
#include "audio.c"
#include "graphics.c"
#include "input.c"
#include "pak.c"
#include "draw.c"
#include "game_util.c"
#include "entity_event.c"
#include "automated_events.c"
#include "game_input.c"
#include "save_utility.c"
#include "game.c"
#include "challenges.c"
#include "unlocks.c"
#include "lang.c"
#include "storage.c"
#include "platform.c"

struct DebugInfo g_debug_info;

int load_audio_sfx()
{
    static const struct { int id; const char *name; float volume; } sfx[] = {
        { AUDIO_SFX_BUTTON, "snd/button.pcm", 0.55f },
        { AUDIO_SFX_CANCEL, "snd/cancel.pcm", 0.55f },
        { AUDIO_SFX_HIGHLIGHT, "snd/highlight1.pcm", 0.45f },
        { AUDIO_SFX_CARD, "snd/card1.pcm", 0.65f },
        { AUDIO_SFX_CHIPS, "snd/chips1.pcm", 0.60f },
        { AUDIO_SFX_MULT, "snd/multhit1.pcm", 0.60f },
        { AUDIO_SFX_COIN, "snd/coin3.pcm", 0.70f },
        { AUDIO_SFX_TAROT, "snd/tarot1.pcm", 0.65f },
        { AUDIO_SFX_WHOOSH, "snd/whoosh1.pcm", 0.55f },
        { AUDIO_SFX_WIN, "snd/win.pcm", 0.75f },
        { AUDIO_SFX_FLAME, "snd/ambientFire2.pcm", 1.75f },
    };

    int loaded = 0;
    for (int i = 0; i < (int)(sizeof(sfx) / sizeof(sfx[0])); i++)
    {
        if (audio_load_sfx_from_archive(sfx[i].id, (char *)sfx[i].name, sfx[i].volume) >= 0) loaded++;
    }
    return loaded;
}

bool init_more_stuff()
{
    if (!game_init_load_file_values()) return false;
    graphics_set_screen_mode(g_settings.screen);

    if (!archive_open(g_settings.archive_file_name)) return false;
    game_init_draw_load_pak_font();
    tex_menu_logo = graphics_load_texture("resources/textures/1x/balatro.png", 0, 0);
    g_loading_logo = tex_menu_logo >= 0;

    storage_select();
    profile_load();
    lang_set(g_profile.language);
    video_apply_saved();

    game_init_logic();

    if (!game_init_draw()) return false;

    game_draw_loading_text("Loading audio", COLOR_WHITE, COLOR_BLACK);
    int err = audio_play_music("mus/music1.pcm", 0.8f);
    if (err < 0)
    {
        game_draw_loading_text(audio_error_text(err), COLOR_TEXT_RED, COLOR_BLACK);
        usleep(3000000);
    }
    if (load_audio_sfx() == 0 && err < 0)
    {
        game_draw_loading_text("Audio disabled", COLOR_TEXT_RED, COLOR_BLACK);
        g_settings.audio = false;
        usleep(1500000);
    }

    archive_close();

    video_first_run_prompt();

    event_init();
    game_show_title_menu();

    return true;
}

int main(int argc, char **argv)
{
    platform_init(argc, argv);
    platform_wait_ready();
    save_init_paths(platform_base_path());

    audio_init();
    graphics_init();
    input_init();
    game_init_draw_load_fonts();

    if (init_more_stuff())
    {
        int steps = 0; // logic runs at 60 Hz also on 50 Hz output
        while (running())
        {
            if (g_settings.audio) audio_update();
            input_update();
            steps += graphics_get_signal() == 2 ? 6 : 5;
            for (; steps >= 5; steps -= 5)
            {
                game_update();
                input_consume_pressed();
            }
            game_draw();
        }
    }
    else
    {
        while (running())
        {
            graphics_begin_draw();
            graphics_end_draw();
        }
    }

    return 0;
}

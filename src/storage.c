#include "global.h"

#define STORAGE_BG      0xFF3C3A2E
#define STORAGE_GREY    0xFF77735F

static int storage_frame = 0;

static void storage_draw_button(float x, float y, float w, float h, const char *label, uint32_t color, bool enabled, bool focused)
{
    float bob = focused ? sinf(storage_frame * 0.12f) * 1.5f : 0.0f;
    game_draw_ui_button(x, y + bob, w, h, enabled ? color : STORAGE_GREY, focused);
    ui_button_label(font_small, label, x, y + bob, w, h, 2.0f, enabled ? COLOR_WHITE : COLOR_LIGHT_GREY);
}

static bool storage_step(int *focus, int count, const bool *enabled, float *prev_stick)
{
    float sx = input_stick_x();
    int dir = 0;
    if (input_was_button_pressed(INPUT_BUTTON_LEFT) || (sx < -0.6f && *prev_stick >= -0.6f)) dir = -1;
    if (input_was_button_pressed(INPUT_BUTTON_RIGHT) || (sx > 0.6f && *prev_stick <= 0.6f)) dir = 1;
    *prev_stick = sx;
    for (int i = *focus + dir; dir != 0 && i >= 0 && i < count; i += dir)
    {
        if (enabled[i])
        {
            *focus = i;
            break;
        }
    }
    return input_was_button_pressed(INPUT_BUTTON_CROSS) && enabled[*focus];
}

// Row of 2 or 3 buttons; returns the chosen index, or -1 if the player went back.
static int storage_ask(const char *title, const char *subtitle, int count, const char **labels, const uint32_t *colors,
                       const bool *enabled, const char **notes, int focus, bool allow_back)
{
    float w = count == 3 ? 136.0f : 160.0f;
    float gap = count == 3 ? 12.0f : 40.0f;
    float x0 = (SCREEN_WIDTH - (w * count + gap * (count - 1))) / 2.0f;
    float prev_stick = 0.0f;

    while (running())
    {
        input_update();
        if (storage_step(&focus, count, enabled, &prev_stick)) return focus;
        if (allow_back && input_was_button_pressed(INPUT_BUTTON_CIRCLE)) return -1;

        graphics_begin_draw();
        graphics_clear(STORAGE_BG);
        graphics_draw_text_center(font_small, title, SCREEN_WIDTH / 2.0f, 50.0f, 2.0f, COLOR_WHITE);
        if (subtitle) graphics_draw_text_center(font_small, subtitle, SCREEN_WIDTH / 2.0f, 78.0f, 1.0f, COLOR_LIGHT_GREY);

        for (int i = 0; i < count; i++)
        {
            float x = x0 + (w + gap) * i;
            storage_draw_button(x, 104.0f, w, 64.0f, labels[i], colors[i], enabled[i], focus == i);
            if (notes && notes[i]) graphics_draw_text_center(font_small, notes[i], x + w / 2.0f, 182.0f, 1.0f, COLOR_LIGHT_GREY);
        }

        graphics_draw_text_center(font_small, allow_back ? "Left / Right: select    X: confirm    O: back" : "Left / Right: select    X: confirm",
                                  SCREEN_WIDTH / 2.0f, 238.0f, 1.0f, COLOR_LIGHT_GREY);
        graphics_end_draw();
        storage_frame++;
    }
    return 0;
}

static void storage_message(const char *line1, const char *line2)
{
    while (running())
    {
        input_update();
        if (input_was_button_pressed(INPUT_BUTTON_CROSS)) return;

        graphics_begin_draw();
        graphics_clear(STORAGE_BG);
        graphics_draw_text_center(font_small, line1, SCREEN_WIDTH / 2.0f, 100.0f, 2.0f, COLOR_WHITE);
        graphics_draw_text_center(font_small, line2, SCREEN_WIDTH / 2.0f, 130.0f, 1.0f, COLOR_LIGHT_GREY);
        graphics_draw_text_center(font_small, "X: continue", SCREEN_WIDTH / 2.0f, 238.0f, 1.0f, COLOR_LIGHT_GREY);
        graphics_end_draw();
        storage_frame++;
    }
}

// Cards can take a couple of seconds to answer after the console starts.
static void storage_scan(bool card[2], int rounds)
{
    for (int r = 0; r < rounds && running() && !(card[0] && card[1]); r++)
    {
        graphics_begin_draw();
        graphics_clear(STORAGE_BG);
        graphics_draw_text_center(font_small, "Checking memory cards...", SCREEN_WIDTH / 2.0f, 126.0f, 2.0f, COLOR_WHITE);
        graphics_end_draw();

        for (int p = 0; p < 2; p++)
        {
            if (!card[p]) card[p] = platform_mc_probe(p);
        }
        if (card[0] && card[1]) break;
        usleep(250000);
    }
}

static bool storage_use_card(int port)
{
    save_set_device(port == 0 ? SAVE_DEV_MC0 : SAVE_DEV_MC1);
    if (platform_mc_prepare(port)) return true;
    save_set_device(SAVE_DEV_NONE);
    storage_message("Can't write to the memory card", "It may be full or damaged");
    return false;
}

void storage_select(void)
{
    bool usb = platform_usb_present();
    bool card[2] = { false, false };
    storage_scan(card, 10);
    int cards = card[0] + card[1];

    save_set_device(SAVE_DEV_NONE);
    while (running())
    {
        if (usb)
        {
            const char *labels[] = { "USB", "Memory Card", "Don't Save" };
            const uint32_t colors[] = { UI_BLUE, UI_ORANGE, UI_RED };
            const bool enabled[] = { true, cards > 0, true };
            const char *notes[] = { NULL, cards > 0 ? NULL : "No memory card found", NULL };
            int pick = storage_ask("Where do you want to save?", NULL, 3, labels, colors, enabled, notes, 0, false);
            if (pick == 0)
            {
                save_set_device(SAVE_DEV_USB);
                break;
            }
            if (pick == 2) break;
        }

        if (cards == 0)
        {
            storage_message("No memory card or USB found", "Your progress won't be saved");
            break;
        }

        int port = card[0] ? 0 : 1;
        if (cards == 2)
        {
            const char *labels[] = { "Memory Card 1", "Memory Card 2", "Don't Save" };
            const uint32_t colors[] = { UI_ORANGE, UI_ORANGE, UI_RED };
            const bool enabled[] = { true, true, true };
            int pick = storage_ask("Which memory card?", NULL, 3, labels, colors, enabled, NULL, 0, usb);
            if (pick < 0) continue;
            if (pick == 2) break;
            port = pick;
        }
        if (storage_use_card(port) || !usb) break;
    }

    g_loading_text_y = 0.0f;
}

// ---- Video signal (NTSC / PAL) ----

static bool video_confirm(void)
{
    int fps = graphics_get_signal() == 2 ? 50 : 60;
    for (int f = 0; f < fps * 8 && running(); f++)
    {
        input_update();
        if (input_was_button_pressed(INPUT_BUTTON_CROSS)) return true;

        char line[48];
        sprintf(line, "X: keep    Reverting in %d s", 8 - f / fps);
        graphics_begin_draw();
        graphics_clear(STORAGE_BG);
        graphics_draw_text_center(font_small, "Keep this video mode?", SCREEN_WIDTH / 2.0f, 100.0f, 2.0f, COLOR_WHITE);
        graphics_draw_text_center(font_small, line, SCREEN_WIDTH / 2.0f, 134.0f, 1.0f, COLOR_LIGHT_GREY);
        graphics_end_draw();
    }
    return false;
}

static bool video_switch(int signal)
{
    int previous = graphics_get_signal();
    if (signal == previous) return true;
    graphics_set_signal(signal);
    if (video_confirm()) return true;
    graphics_set_signal(previous);
    return false;
}

void video_apply_saved(void)
{
    input_update();
    if (g_profile.video_signal == 0) return;
    if (input_is_button_down(INPUT_BUTTON_SELECT))
    {
        g_profile.video_signal = 0;
        return;
    }
    graphics_set_signal(g_profile.video_signal);
}

void video_first_run_prompt(void)
{
    if (g_profile.video_signal != 0) return;

    const char *labels[] = { "NTSC 60 Hz", "PAL 50 Hz" };
    const uint32_t colors[] = { UI_BLUE, UI_ORANGE };
    const bool enabled[] = { true, true };
    int pick = storage_ask("Video mode", "You can change it later in Settings", 2, labels, colors, enabled, NULL, graphics_get_signal() - 1, false);

    video_switch(pick + 1);
    g_profile.video_signal = graphics_get_signal();
    profile_save();
}

void video_toggle_from_settings(void)
{
    if (video_switch(graphics_get_signal() == 2 ? 1 : 2))
    {
        g_profile.video_signal = graphics_get_signal();
        profile_save();
    }
}

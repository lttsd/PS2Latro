#include "global.h"
#include <unistd.h>

static char g_pad_buf[256] __attribute__((aligned(64)));
static unsigned int g_pad_now = 0, g_pad_last = 0;
static bool g_pad_open = false;
static float g_stick_x = 0.0f, g_stick_y = 0.0f;

static float stick_axis(unsigned char raw)
{
    float d = ((int)raw - 128) / 128.0f;
    float a = d < 0.0f ? -d : d;
    if (a < 0.2f) return 0.0f;
    a = (a - 0.2f) / 0.8f;
    return d < 0.0f ? -a : a;
}

float input_stick_x() { return g_stick_x; }
float input_stick_y() { return g_stick_y; }

void input_init()
{
    padInit(0);
    if (padPortOpen(0, 0, g_pad_buf) == 0) return;
    for (int i = 0; i < 200; i++)
    {
        int st = padGetState(0, 0);
        if (st == PAD_STATE_STABLE || st == PAD_STATE_FINDCTP1) break;
        usleep(10000);
    }
    g_pad_open = true;

    padSetMainMode(0, 0, PAD_MMODE_DUALSHOCK, PAD_MMODE_LOCK);
    for (int n = 0; n < 200; n++)
    {
        usleep(10000);
        if (padGetState(0, 0) == PAD_STATE_STABLE) break;
    }
}

void input_update()
{
    g_pad_last = g_pad_now;
    if (!g_pad_open) return;
    struct padButtonStatus b;
    if (padGetState(0, 0) != PAD_STATE_STABLE) return;
    if (padRead(0, 0, &b) == 0) return;
    g_pad_now = 0xffff ^ b.btns;
    if ((b.mode >> 4) == 7)
    {
        g_stick_x = stick_axis(b.ljoy_h);
        g_stick_y = stick_axis(b.ljoy_v);
    }
    else
    {
        g_stick_x = g_stick_y = 0.0f;
    }
}

void input_consume_pressed() { g_pad_last = g_pad_now; }
bool input_is_button_down(unsigned int button) { return g_pad_now & button; }
bool input_was_button_pressed(unsigned int button) { return !(g_pad_last & button) && (g_pad_now & button); }
bool input_was_button_released(unsigned int button) { return (g_pad_last & button) && !(g_pad_now & button); }

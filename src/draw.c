#include "global.h"

#define TEXTURE_CARD_WIDTH  69
#define TEXTURE_CARD_HEIGHT 93

#define BLIND_CHIP_WIDTH  32
#define BLIND_CHIP_HEIGHT 32


#define UI_BLUE        0xFFFF9D00
#define UI_RED         0xFF555FFE
#define UI_GREEN       0xFF92C24B
#define UI_PALE_GREEN  0xFF87A856
#define UI_ORANGE      0xFF00A2FD
#define UI_BLACK       0xFF444237
#define UI_L_BLACK     0xFF67634F
#define UI_GREY        0xFF77735F
#define UI_FRAME       0xFFDCD0C7

int32_t g_time = 0;
static float g_cursor_tx = 0.0f, g_cursor_ty = 0.0f;
static bool g_cursor_active = false;
static bool g_read_open = false;
static bool g_menu_assets_loaded = false;
static int g_read_kind = 0, g_hint_kind = 0;
static void *g_read_item = NULL, *g_hint_item = NULL;

struct MouseHit
{
    int zone, item;
    float x, y, w, h;
};

#define MOUSE_HITS_MAX 96
static struct MouseHit g_mouse_hits[MOUSE_HITS_MAX];
static int g_mouse_hit_count = 0;
static struct { float x, y; bool active; } g_mouse = { 240.0f, 136.0f, false };
static bool g_read_btn_valid = false;
static float g_read_btn_x = 0.0f, g_read_btn_y = 0.0f;

static void mouse_register(int zone, int item, float x, float y, float w, float h)
{
    if (g_mouse_hit_count >= MOUSE_HITS_MAX) return;
    struct MouseHit *hit = &g_mouse_hits[g_mouse_hit_count++];
    hit->zone = zone;
    hit->item = item;
    hit->x = x;
    hit->y = y;
    hit->w = w;
    hit->h = h;
}

static float g_focus_tx = 0.0f, g_focus_ty = 0.0f;
static int32_t g_focus_time = -100;

static void game_cursor_target(float x, float y)
{
    g_focus_tx = x;
    g_focus_ty = y;
    g_focus_time = g_time;
    g_cursor_tx = x;
    g_cursor_ty = y;
    g_cursor_active = true;
}

static void ui_round_rect(float x, float y, float w, float h, uint32_t color)
{
    static const float inset[3] = { 3.0f, 1.0f, 1.0f };
    if (w < 10.0f || h < 10.0f)
    {
        graphics_draw_solid_quad(x + 1.0f, y, w - 2.0f, h, color);
        graphics_draw_solid_quad(x, y + 1.0f, w, h - 2.0f, color);
        return;
    }
    for (int i = 0; i < 3; i++)
    {
        graphics_draw_solid_quad(x + inset[i], y + i, w - 2.0f * inset[i], 1.0f, color);
        graphics_draw_solid_quad(x + inset[i], y + h - 1.0f - i, w - 2.0f * inset[i], 1.0f, color);
    }
    graphics_draw_solid_quad(x, y + 3.0f, w, h - 6.0f, color);
}

void game_draw_ui_button(float x, float y, float w, float h, uint32_t color, bool focused);
static void game_get_deck_progress_text(int deck_type, char *dst);
static void game_draw_deck_back_preview(int deck_type, float x, float y, float w, float h, uint32_t color);
static int g_panel_deck = 0;
static int g_panel_stake = 1;
static int g_panel_challenge = 0;
static int g_panel_challenge_scroll = 0;

static const char *s_stake_names_es[STAKE_COUNT] = { "White Stake", "Red Stake", "Green Stake", "Black Stake", "Blue Stake", "Purple Stake", "Orange Stake", "Gold Stake" };
static const char *s_stake_desc_es[STAKE_COUNT] = {
    "Base difficulty",
    "Small Blind gives no reward",
    "Scores scale faster",
    "Eternal Jokers",
    "-1 Discard",
    "Scores scale even faster",
    "Perishable Jokers",
    "Rental Jokers"
};
static const uint32_t s_stake_colors[STAKE_COUNT] = {
    0xFFB4B4B4, 0xFF3C3CE6, 0xFF50B450, 0xFF3C3C3C, 0xFFE6A03C, 0xFFC8508C, 0xFF3C8CF0, 0xFF32C8F0
};
static void game_draw_read_button(float hint_left, float hint_top);

bool g_loading_logo = false;
int tex_menu_logo, tex_menu_bg[8], tex_game_bg[8], tex_vouchers[2];
static int g_left_button = 0;
static struct SaveInfo g_play_info;
static bool g_play_info_valid = false;
int tex_stickers = -1;
static int tex_stake_stickers = -1;
static bool s_collection_view = false;
static const char *const s_stake_names[STAKE_COUNT] = { "White", "Red", "Green", "Black", "Blue", "Purple", "Orange", "Gold" };

static void game_draw_stake_sticker(int stake, float x, float y, float w, float h)
{
    if (stake < 1 || stake > STAKE_COUNT || tex_stake_stickers < 0) return;
    graphics_set_texture(tex_stake_stickers, GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_quad(x, y, w, h, (stake - 1) * (TEXTURE_CARD_WIDTH + 2) + 1, 1, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE);
}

static int joker_stake_shown(const struct Joker *joker)
{
    return (s_collection_view || g_settings.stake_stickers) ? profile_get_joker_stake(joker->type) : 0;
}
int tex_enhancers, tex_deck, tex_deck2, tex_gamepad_ui, tex_editions, tex_shop, tex_ui_assets, tex_tags;
int tex_blind_chips[2][3];
int tex_jokers[2][4];
int tex_tarots[2][2];
int tex_boosters[2];

int font_big, font_small;

#define GAMEPAD_UI_CROSS            0
#define GAMEPAD_UI_CIRCLE           1
#define GAMEPAD_UI_SQUARE           2
#define GAMEPAD_UI_TRIANGLE         3
#define GAMEPAD_UI_LEFT_TRIGGER     4
#define GAMEPAD_UI_RIGHT_TRIGGER    5

#define GAMEPAD_UI_COUNT            6

#define UI_ASSETS_CHIP              0
#define UI_ASSETS_ACE               1
#define UI_ASSETS_FACE              2
#define UI_ASSETS_NUMBER            3
#define UI_ASSETS_HEARTS            4
#define UI_ASSETS_DIAMONDS          5
#define UI_ASSETS_CLUBS             6
#define UI_ASSETS_SPADES            7

#define UI_ASSETS_COUNT             8

struct TexCoords
{
    int x, y;
}
g_enhancement_tex_coords[CARD_ENHANCEMENT_COUNT] = {
    { 71, 1 },  // CARD_ENHANCEMENT_NONE
    { 71, 95 },   // CARD_ENHANCEMENT_BONUS
    { 142, 95 },   // CARD_ENHANCEMENT_MULT
    { 213, 95 },   // CARD_ENHANCEMENT_WILD
    { 355, 95 },   // CARD_ENHANCEMENT_GLASS
    { 426, 95 },   // CARD_ENHANCEMENT_STEEL
    { 355, 1 },   // CARD_ENHANCEMENT_STONE
    { 426, 1 },   // CARD_ENHANCEMENT_GOLD
    { 284, 95 }    // CARD_ENHANCEMENT_LUCKY
},
g_gamepad_ui_text_coords[GAMEPAD_UI_COUNT] = {
    { 0, 32 }, // GAMEPAD_UI_CROSS
    { 32, 32 }, // GAMEPAD_UI_CIRCLE
    { 64, 32 }, // GAMEPAD_UI_SQUARE
    { 96, 32 }, // GAMEPAD_UI_TRIANGLE
    { 128, 64 }, // GAMEPAD_UI_LEFT_TRIGGER
    { 160, 64 }  // GAMEPAD_UI_RIGHT_TRIGGER
},
g_editions_tex_coords[CARD_EDITION_COUNT] = {
    { 1, 1 },   // CARD_EDITION_BASE
    { 143, 1 }, // CARD_EDITION_FOIL
    { 72, 1 }, // CARD_EDITION_HOLOGRAPHIC
    { 1, 1 }, // CARD_EDITION_POLYCHROME
    { 1, 1 },   // CARD_EDITION_NEGATIVE
},
g_seal_tex_coords[] = {
    { 0, 0 },     // CARD_SEAL_NONE
    { 143, 1 },   // CARD_SEAL_GOLD
    { 356, 381 }, // CARD_SEAL_RED
    { 427, 381 }, // CARD_SEAL_BLUE
    { 285, 381 }  // CARD_SEAL_PURPLE
},
g_ui_assets_tex_coords[UI_ASSETS_COUNT] = {
    { 0, 0 }, // UI_ASSETS_CHIP
    { 18, 0 }, // UI_ASSETS_ACE
    { 36, 0 }, // UI_ASSETS_FACE
    { 54, 0 }, // UI_ASSETS_NUMBER
    { 0, 18 }, // UI_ASSETS_HEARTS
    { 18, 18 }, // UI_ASSETS_DIAMONDS
    { 36, 18 }, // UI_ASSETS_CLUBS
    { 54, 18 }  // UI_ASSETS_SPADES
};

int g_boss_blind_tex_rows[BOSS_BLIND_COUNT] = {
    7,  // BOSS_BLIND_HOOK -> 7
    2,  // BOSS_BLIND_OX -> 2
    3,  // BOSS_BLIND_HOUSE -> 3
    9,  // BOSS_BLIND_WALL -> 9
    10, // BOSS_BLIND_WHEEL -> 10
    11, // BOSS_BLIND_ARM -> 11
    4,  // BOSS_BLIND_CLUB -> 4
    5,  // BOSS_BLIND_FISH -> 5
    12, // BOSS_BLIND_PSYCHIC -> 12
    13, // BOSS_BLIND_GOAD -> 13
    14, // BOSS_BLIND_WATER -> 14
    6,  // BOSS_BLIND_WINDOW -> 6
    8,  // BOSS_BLIND_MANACLE -> 8
    17, // BOSS_BLIND_EYE -> 17
    18, // BOSS_BLIND_MOUTH -> 18
    19, // BOSS_BLIND_PLANT -> 19
    15, // BOSS_BLIND_SERPENT -> 15
    16, // BOSS_BLIND_PILLAR -> 16
    20, // BOSS_BLIND_NEEDLE -> 20
    21, // BOSS_BLIND_HEAD -> 21
    22, // BOSS_BLIND_TOOTH -> 22
    24, // BOSS_BLIND_FLINT -> 24
    23, // BOSS_BLIND_MARK -> 23
    27, // BOSS_BLIND_AMBER_ACORN -> 27
    28, // BOSS_BLIND_VERDANT_LEAF -> 28
    29, // BOSS_BLIND_VIOLET_VESSEL -> 29
    25, // BOSS_BLIND_CRIMSON_HEART -> 25
    26  // BOSS_BLIND_CERULEAN_BELL -> 26
};


void game_init_draw_load_pak_font()
{
    int font = graphics_load_font_proportional("font_m6x11", "font_m6x11_widths", 8, 14, 0.75f, 5.5f);
    if (font >= 0)
    {
        int old_small = font_small, old_big = font_big;
        font_big = font;
        font_small = font;
        if (old_small >= 0 && old_small != font) graphics_destroy_font(old_small);
        if (old_big >= 0 && old_big != font && old_big != old_small) graphics_destroy_font(old_big);
    }
}

void game_init_draw_load_fonts()
{
    // font_big = graphics_load_font("font_big.png", 8, 8, 16, 16);
    // font_small = graphics_load_font("font_small.png", 6, 8, 16, 16);
    font_big = graphics_load_big_font();
    font_small = graphics_load_small_font();
}

bool game_init_draw()
{
    char str[64];

    if ((tex_enhancers = graphics_load_texture_from_archive_16bit("resources/textures/1x/Enhancers.png", 0, 0)) < 0) return false;

    struct Image deck_image = graphics_load_image_from_archive("resources/textures/1x/8BitDeck.png");
    if (deck_image.data == NULL) return false;
    game_draw_loading_text("Creating deck texture 0", COLOR_WHITE, COLOR_BLACK);
    tex_deck = graphics_load_texture_from_image_16bit(&deck_image, 0, 0);
    game_draw_loading_text("Creating deck texture 1", COLOR_WHITE, COLOR_BLACK);
    tex_deck2 = graphics_load_texture_from_image_16bit(&deck_image, (TEXTURE_CARD_WIDTH + 2) * 7, 0);
    graphics_destroy_image(&deck_image);

    struct Image joker_image = graphics_load_image_from_archive("resources/textures/1x/Jokers.png");
    if (joker_image.data == NULL) return false;
    for(int i = 0; i < 2; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            DEBUG_PRINTF("Loading Jokers (%d; %d)\n", i, j);
            sprintf(str, "Creating joker texture %d", i*4+j);
            game_draw_loading_text(str, COLOR_WHITE, COLOR_BLACK);
            tex_jokers[i][j] = graphics_load_texture_from_image_16bit(&joker_image, i * (TEXTURE_CARD_WIDTH + 2) * 7, j * (TEXTURE_CARD_HEIGHT + 2) * 5);
        }
    }
    graphics_destroy_image(&joker_image);

    tex_gamepad_ui = graphics_load_texture_from_archive_16bit("resources/textures/1x/gamepad_ui.png", 0, 0);
    if (tex_gamepad_ui < 0) return false;

    game_draw_loading_text("Loading Tarots.png", COLOR_WHITE, COLOR_BLACK);
    struct Image tarots_image = graphics_load_image_from_archive("resources/textures/1x/Tarots.png");
    if (tarots_image.data == NULL) return false;
    for(int i = 0; i < 2; i++)
    {
        for(int j = 0; j < 2; j++)
        {
            DEBUG_PRINTF("Loading Tarots (%d; %d)\n", i, j);
            sprintf(str, "Creating tarots texture %d", i*2+j);
            game_draw_loading_text(str, COLOR_WHITE, COLOR_BLACK);
            tex_tarots[i][j] = graphics_load_texture_from_image_16bit(&tarots_image, i * (TEXTURE_CARD_WIDTH + 2) * 7, j * (TEXTURE_CARD_HEIGHT + 2) * 5);
        }
    }
    graphics_destroy_image(&tarots_image);

    tex_editions = graphics_load_texture_16bit("editions.png", 0, 0);
    if (tex_editions < 0) return false;

    struct Image boosters_image = graphics_load_image_from_archive("resources/textures/1x/boosters.png");
    if (boosters_image.data == NULL) return false;
    for(int j = 0; j < 2; j++)
    {
        DEBUG_PRINTF("Loading boosters (%d)\n", j);
        sprintf(str, "Creating boosters texture %d", j);
        game_draw_loading_text(str, COLOR_WHITE, COLOR_BLACK);
        tex_boosters[j] = graphics_load_texture_from_image_16bit(&boosters_image, 0, j * (TEXTURE_CARD_HEIGHT + 2) * 5);
    }
    graphics_destroy_image(&boosters_image);

    tex_shop = graphics_load_texture_from_archive_16bit("resources/textures/1x/ShopSignAnimation.png", 0, 0);
    if (tex_shop < 0) return false;

    tex_ui_assets = graphics_load_texture_from_archive_16bit("resources/textures/1x/ui_assets.png", 0, 0);
    if (tex_ui_assets < 0) return false;

    tex_tags = graphics_load_texture_from_archive_16bit("resources/textures/1x/tags.png", 0, 0);
    tex_stickers = graphics_load_texture("stickers.png", 0, 0);
    tex_stake_stickers = graphics_load_texture("stake_stickers.png", 0, 0);

    game_draw_loading_text("Loading Vouchers.png", COLOR_WHITE, COLOR_BLACK);
    tex_vouchers[0] = graphics_load_texture("resources/textures/1x/Vouchers.png", 0, 0);
    tex_vouchers[1] = graphics_load_texture("resources/textures/1x/Vouchers.png", 497, 0);

    game_draw_loading_text("Loading menu", COLOR_WHITE, COLOR_BLACK);
    if (!g_loading_logo) tex_menu_logo = graphics_load_texture("resources/textures/1x/balatro.png", 0, 0);
    for (int i = 0; i < 8; i++)
    {
        char name[16];
        sprintf(name, "menu_bg%d", i);
        tex_menu_bg[i] = graphics_load_texture(name, 0, 0);
        g_menu_assets_loaded = true;
        sprintf(name, "game_bg%d", i);
        tex_game_bg[i] = graphics_load_texture(name, 0, 0);
    }
    if (tex_tags < 0) return false;

    struct Image chips_image = graphics_load_image_from_archive("resources/textures/1x/BlindChips.png");
    if (chips_image.data == NULL) return false;
    for(int i = 0; i < 2; i++)
    {
        for(int j = 0; j < 3; j++)
        {
	    DEBUG_PRINTF("Loading blind chips (%d)\n", i, j);
            sprintf(str, "Creating blind chips texture %d", i*3+j);
            game_draw_loading_text(str, COLOR_WHITE, COLOR_BLACK);
            tex_blind_chips[i][j] = graphics_load_texture_from_image_16bit(&chips_image, i * (BLIND_CHIP_WIDTH + 2) * 15, j * (BLIND_CHIP_HEIGHT + 2) * 15);
        }
    }
    graphics_destroy_image(&chips_image);


    return true;
}

float g_loading_text_y = 0.0f;

void game_draw_clear_loading(uint32_t color)
{
    graphics_clear_loading_text(color);

    graphics_show_loading_text(font_small, "Port by S\x82rgio Vieira & luxotick", 4.0f, SCREEN_HEIGHT - 16.0f, 1.0f, COLOR_LIGHT_GREY, false, COLOR_BLACK);
    graphics_show_loading_text(font_small, "github.com/internalregister & github.com/luxotick", 4.0f, SCREEN_HEIGHT - 8.0f, 1.0f, COLOR_LIGHT_GREY, false, COLOR_BLACK);
}

#define LOADING_STEPS 28
static int g_loading_steps = 0;

static void game_draw_loading_screen()
{
    float progress = g_loading_steps >= LOADING_STEPS ? 1.0f : g_loading_steps / (float)LOADING_STEPS;

    // Twice, so both buffers get drawn
    for (int pass = 0; pass < 2; pass++)
    {
        graphics_begin_draw();
        graphics_clear(0xFF3C3A2E);
        if (g_loading_logo)
        {
            graphics_set_texture(tex_menu_logo, GRAPHICS_TEXTURE_FILTER_LINEAR);
            graphics_draw_quad(94, 12, 291, 189, 0, 0, 333, 216, COLOR_WHITE);
        }
        else
        {
            graphics_draw_text_center(font_small, "Balatro", 240.0f, 90.0f, 3.0f, COLOR_WHITE);
        }
        graphics_set_no_texture();
        graphics_draw_solid_quad(90.0f, 218.0f, 300.0f, 12.0f, 0xFF67634F);
        graphics_draw_solid_quad(92.0f, 220.0f, 296.0f, 8.0f, 0xFF444237);
        if (progress > 0.0f) graphics_draw_solid_quad(92.0f, 220.0f, 296.0f * progress, 8.0f, 0xFF555FFE);
        graphics_draw_text_center(font_small, "Port by S\x82rgio Vieira & luxotick", 240.0f, SCREEN_HEIGHT - 20.0f, 1.0f, COLOR_LIGHT_GREY);
        graphics_draw_text_center(font_small, "github.com/internalregister & github.com/luxotick", 240.0f, SCREEN_HEIGHT - 10.0f, 1.0f, COLOR_LIGHT_GREY);
        graphics_end_draw();
    }
}

void game_draw_loading_text(const char *text, uint32_t color, uint32_t back_color)
{
    if (color == COLOR_WHITE)
    {
        g_loading_steps++;
        game_draw_loading_screen();
        return;
    }
    if (g_loading_text_y == 0.0f) game_draw_clear_loading(back_color);
    graphics_show_loading_text(font_small, text, 0, g_loading_text_y, 1.0f, color, false, COLOR_BLACK);
    g_loading_text_y += 8.0f;
    if (g_loading_text_y >= SCREEN_HEIGHT) g_loading_text_y = 0.0f;
}

void game_draw_card_hint(struct Card *card)
{
    int line_count = 1;
    if (card->extra_chips > 0) line_count++;
    if (card->enhancement != CARD_ENHANCEMENT_NONE && card->enhancement != CARD_ENHANCEMENT_STONE) line_count++;
    if (card->edition != CARD_EDITION_BASE) line_count++;
    if (card->seal != CARD_SEAL_NONE) line_count++;

    float left = card->draw.x - CARD_HINT_WIDTH / 2.0f + CARD_WIDTH / 2.0f;
    if (left > SCREEN_WIDTH - CARD_HINT_WIDTH)
    {
        left = SCREEN_WIDTH - CARD_HINT_WIDTH;
    }
    float height = CARD_HINT_MIN_HEIGHT + 8.0f * line_count;
    float top = card->draw.y - height - 4.0f;
    if (top < 0.0f)
    {
        top = card->draw.y + CARD_HEIGHT + 4.0f;
    }
    graphics_set_texture(-1, -1);
    graphics_draw_quad(left, top, CARD_HINT_WIDTH, height, 0, 0, 0, 0, COLOR_DARK_GREY);
    graphics_draw_quad(left + 2, top + CARD_HINT_MIN_HEIGHT - 12.0f, CARD_HINT_WIDTH - 4, 8.0f * line_count + 8.0f, 0, 0, 0, 0, COLOR_WHITE);

    char str[64];
    game_set_card_name(card, str);
    graphics_draw_text_center(font_small, str, left + CARD_HINT_WIDTH / 2.0f, top + 10.0f, 1.0f, COLOR_WHITE);

    sprintf(str, T("#3+%d#- chips"), game_util_get_card_original_chips(card));
    float text_y = top + 14.0f + 12.0f;
    graphics_draw_text_formatted_center(font_small, str, NULL, left + CARD_HINT_WIDTH / 2.0f, text_y, 1.0f, COLOR_BLACK);
    text_y += 8.0f;

    if (card->extra_chips > 0)
    {
        sprintf(str, T("#3+%d#- extra chips"), card->extra_chips);
        graphics_draw_text_formatted_center(font_small, str, NULL, left + CARD_HINT_WIDTH / 2.0f, text_y, 1.0f, COLOR_BLACK);
        text_y += 8.0f;
    }

    if (card->enhancement != CARD_ENHANCEMENT_NONE && card->enhancement != CARD_ENHANCEMENT_STONE)
    {
        graphics_draw_text_formatted_center(font_small, g_enhancement_hint[card->enhancement], NULL, left + CARD_HINT_WIDTH / 2.0f, text_y, 1.0f, COLOR_BLACK);
        text_y += 8.0f;
    }

    if (card->edition != CARD_EDITION_BASE)
    {
        graphics_draw_text_formatted_center(font_small, g_edition_hint[card->edition], NULL, left + CARD_HINT_WIDTH / 2.0f, text_y, 1.0f, COLOR_BLACK);
        text_y += 8.0f;
    }

    if (card->seal != CARD_SEAL_NONE)
    {
        const char *seal_hints[] = { "", "#5Gold Seal#-: earn #5$3#-", "#5Red Seal#-: retrigger card", "#5Blue Seal#-: creates Planet", "#5Purple Seal#-: discard for Tarot" };
        graphics_draw_text_formatted_center(font_small, seal_hints[card->seal], NULL, left + CARD_HINT_WIDTH / 2.0f, text_y, 1.0f, COLOR_BLACK);
    }
}

void game_draw_joker_hint(struct Joker *joker)
{
    g_hint_kind = 1;
    g_hint_item = (void *)joker;
    int line_count = 0;
    for (int i = HINT_JOKER_TYPE_LENGTH - 1; i >= 0; i--)
    {
        if (g_joker_types[joker->type].hint_lines[i][0] != '\0')
        {
            line_count = i + 1;
            break;
        }
    }

    float top = joker->draw.y + CARD_HEIGHT + 4.0f;
    int sticker_lines = ((joker->stickers & STICKER_ETERNAL) ? 1 : 0) + ((joker->stickers & STICKER_PERISHABLE) ? 1 : 0) + ((joker->stickers & STICKER_RENTAL) ? 1 : 0) + ((joker->stickers & STICKER_PINNED) ? 1 : 0) + (joker_stake_shown(joker) ? 1 : 0);
    float height = CARD_HINT_MIN_HEIGHT + CARD_HINT_LINE_HEIGHT * line_count + 10.0f + (joker->edition != CARD_EDITION_BASE ? 10.0f : 0.0f) + sticker_lines * 10.0f;
    float left = joker->draw.x - CARD_HINT_WIDTH / 2.0f + CARD_WIDTH / 2.0f;
    if (left > SCREEN_WIDTH - CARD_HINT_WIDTH)
    {
        left = SCREEN_WIDTH - CARD_HINT_WIDTH;
    }

    if (top + height > SCREEN_HEIGHT)
    {
        top = joker->draw.y - height - 4.0f;
    }

    graphics_set_texture(-1, -1);
    graphics_draw_quad(left, top, CARD_HINT_WIDTH, height, 0, 0, 0, 0, COLOR_DARK_GREY);
    graphics_draw_quad(left + 2, top + CARD_HINT_MIN_HEIGHT - 12.0f, CARD_HINT_WIDTH - 4, height - CARD_HINT_MIN_HEIGHT + 8.0f, 0, 0, 0, 0, COLOR_WHITE);

    graphics_draw_text_center(font_small, g_joker_types[joker->type].name, left + CARD_HINT_WIDTH / 2.0f, top + 10.0f, 1.0f, COLOR_WHITE);

    for (int i = 0; i < line_count; i++)
    {
        graphics_draw_text_formatted_center(font_small, g_joker_types[joker->type].hint_lines[i], (void*)joker, left + CARD_HINT_WIDTH / 2.0f, top + 14.0f + 12.0f + (CARD_HINT_LINE_HEIGHT * i), 1.0f, COLOR_BLACK);
    }

    float current_y = top + 14.0f + 12.0f + (CARD_HINT_LINE_HEIGHT * line_count);

    if (joker->edition != CARD_EDITION_BASE)
    {
        graphics_draw_text_formatted_center(font_small, g_edition_hint[joker->edition], NULL, left + CARD_HINT_WIDTH / 2.0f, current_y + 2.0f, 1.0f, COLOR_BLACK);
        current_y += 10.0f;
    }

    if (joker->stickers & STICKER_ETERNAL)
    {
        graphics_draw_text_formatted_center(font_small, "#5Eternal#-: can't sell or destroy", NULL, left + CARD_HINT_WIDTH / 2.0f, current_y + 2.0f, 1.0f, COLOR_BLACK);
        current_y += 10.0f;
    }
    if (joker->stickers & STICKER_PERISHABLE)
    {
        char line[48];
        if (joker->perish_left > 0) sprintf(line, T("#5Perishable#-: %d rounds left"), joker->perish_left);
        else strcpy(line, "#5Perishable#-: debuffed");
        graphics_draw_text_formatted_center(font_small, line, NULL, left + CARD_HINT_WIDTH / 2.0f, current_y + 2.0f, 1.0f, COLOR_BLACK);
        current_y += 10.0f;
    }
    if (joker->stickers & STICKER_RENTAL)
    {
        graphics_draw_text_formatted_center(font_small, "#5Rental#-: pay $3 each round", NULL, left + CARD_HINT_WIDTH / 2.0f, current_y + 2.0f, 1.0f, COLOR_BLACK);
        current_y += 10.0f;
    }
    if (joker->stickers & STICKER_PINNED)
    {
        graphics_draw_text_formatted_center(font_small, "#5Pinned#-: stays on the left", NULL, left + CARD_HINT_WIDTH / 2.0f, current_y + 2.0f, 1.0f, COLOR_BLACK);
        current_y += 10.0f;
    }

    int stake = joker_stake_shown(joker);
    if (stake > 0)
    {
        char line[48];
        sprintf(line, T("Used to win on #5%s#- Stake"), s_stake_names[stake - 1]);
        graphics_draw_text_formatted_center(font_small, line, NULL, left + CARD_HINT_WIDTH / 2.0f, current_y + 2.0f, 1.0f, COLOR_BLACK);
        current_y += 10.0f;
    }

    graphics_draw_text_formatted_center(font_small, g_rarity_hint[g_joker_types[joker->type].rarity], NULL, left + CARD_HINT_WIDTH / 2.0f, current_y + 2.0f, 1.0f, COLOR_BLACK);
    game_draw_read_button(left, top);
}

void game_draw_tarot_hint(struct Tarot *tarot)
{
    g_hint_kind = 2;
    g_hint_item = (void *)tarot;
    int line_count = 0;
    for (int i = HINT_TAROT_TYPE_LENGTH - 1; i >= 0; i--)
    {
        if (g_tarot_types[tarot->type].hint_lines[i][0] != '\0')
        {
            line_count = i + 1;
            break;
        }
    }

    float top = tarot->draw.y + CARD_HEIGHT + 4.0f;
    float height = CARD_HINT_MIN_HEIGHT + CARD_HINT_LINE_HEIGHT * line_count;
    float left = tarot->draw.x - CARD_HINT_WIDTH / 2.0f + CARD_WIDTH / 2.0f;
    if (left > SCREEN_WIDTH - CARD_HINT_WIDTH)
    {
        left = SCREEN_WIDTH - CARD_HINT_WIDTH;
    }

    if (top + height > SCREEN_HEIGHT)
    {
        top = tarot->draw.y - height - 4.0f;
    }

    graphics_set_texture(-1, -1);
    graphics_draw_quad(left, top, CARD_HINT_WIDTH, height, 0, 0, 0, 0, COLOR_DARK_GREY);
    graphics_draw_quad(left + 2, top + CARD_HINT_MIN_HEIGHT - 12.0f, CARD_HINT_WIDTH - 4, CARD_HINT_LINE_HEIGHT * line_count + 8.0f, 0, 0, 0, 0, COLOR_WHITE);

    graphics_draw_text_center(font_small, g_tarot_types[tarot->type].name, left + CARD_HINT_WIDTH / 2.0f, top + 10.0f, 1.0f, COLOR_WHITE);


    for (int i = 0; i < line_count; i++)
    {
        graphics_draw_text_formatted_center(font_small, g_tarot_types[tarot->type].hint_lines[i], (void*)tarot, left + CARD_HINT_WIDTH / 2.0f, top + 14.0f + 12.0f + (CARD_HINT_LINE_HEIGHT * i), 1.0f, COLOR_BLACK);
    }
    game_draw_read_button(left, top);
}

void game_draw_spectral_hint(struct Spectral *spectral)
{
    g_hint_kind = 4;
    g_hint_item = (void *)spectral;
    int line_count = 0;
    for (int i = HINT_SPECTRAL_TYPE_LENGTH - 1; i >= 0; i--)
    {
        if (g_spectral_types[spectral->type].hint_lines[i][0] != '\0')
        {
            line_count = i + 1;
            break;
        }
    }

    float top = spectral->draw.y + CARD_HEIGHT + 4.0f;
    float height = CARD_HINT_MIN_HEIGHT + CARD_HINT_LINE_HEIGHT * line_count;
    float left = spectral->draw.x - CARD_HINT_WIDTH / 2.0f + CARD_WIDTH / 2.0f;
    if (left > SCREEN_WIDTH - CARD_HINT_WIDTH)
    {
        left = SCREEN_WIDTH - CARD_HINT_WIDTH;
    }

    if (top + height > SCREEN_HEIGHT)
    {
        top = spectral->draw.y - height - 4.0f;
    }

    graphics_set_texture(-1, -1);
    graphics_draw_quad(left, top, CARD_HINT_WIDTH, height, 0, 0, 0, 0, 0xFF424E54);
    graphics_draw_quad(left + 2, top + CARD_HINT_MIN_HEIGHT - 12.0f, CARD_HINT_WIDTH - 4, CARD_HINT_LINE_HEIGHT * line_count + 8.0f, 0, 0, 0, 0, COLOR_WHITE);

    graphics_draw_text_center(font_small, g_spectral_types[spectral->type].name, left + CARD_HINT_WIDTH / 2.0f, top + 10.0f, 1.0f, COLOR_WHITE);

    for (int i = 0; i < line_count; i++)
    {
        graphics_draw_text_formatted_center(font_small, g_spectral_types[spectral->type].hint_lines[i], (void*)spectral, left + CARD_HINT_WIDTH / 2.0f, top + 14.0f + 12.0f + (CARD_HINT_LINE_HEIGHT * i), 1.0f, COLOR_BLACK);
    }
    game_draw_read_button(left, top);
}

void game_draw_planet_hint(struct Planet *planet)
{
    g_hint_kind = 3;
    g_hint_item = (void *)planet;
    char str[32];
    int line_count = 4;

    float top = planet->draw.y + CARD_HEIGHT + 4.0f;
    float height = CARD_HINT_MIN_HEIGHT + CARD_HINT_LINE_HEIGHT * line_count;
    float left = planet->draw.x - CARD_HINT_WIDTH / 2.0f + CARD_WIDTH / 2.0f;
    if (left > SCREEN_WIDTH - CARD_HINT_WIDTH)
    {
        left = SCREEN_WIDTH - CARD_HINT_WIDTH;
    }

    if (top + height > SCREEN_HEIGHT)
    {
        top = planet->draw.y - height - 4.0f;
    }

    graphics_set_texture(-1, -1);
    graphics_draw_quad(left, top, CARD_HINT_WIDTH, height, 0, 0, 0, 0, COLOR_DARK_GREY);
    graphics_draw_quad(left + 2, top + CARD_HINT_MIN_HEIGHT - 12.0f, CARD_HINT_WIDTH - 4, CARD_HINT_LINE_HEIGHT * line_count + 8.0f, 0, 0, 0, 0, COLOR_WHITE);

    graphics_draw_text_center(font_small, g_planet_types[planet->type].name, left + CARD_HINT_WIDTH / 2.0f, top + 10.0f, 1.0f, COLOR_WHITE);

    struct PlanetType *planet_type = &(g_planet_types[planet->type]);

    float text_y = top + 14.0f + 12.0f;
    sprintf(str, T("[lvl.%d] Level Up"), g_game_state.poker_hand_level[planet_type->poker_hand]);
    graphics_draw_text_formatted_center(font_small, str, (void*)planet, left + CARD_HINT_WIDTH / 2.0f, text_y, 1.0f, COLOR_BLACK);
    text_y += CARD_HINT_LINE_HEIGHT;
    sprintf(str, "#5%s", g_poker_hand_names[planet_type->poker_hand]);
    graphics_draw_text_formatted_center(font_small, str, (void*)planet, left + CARD_HINT_WIDTH / 2.0f, text_y, 1.0f, COLOR_BLACK);
    text_y += CARD_HINT_LINE_HEIGHT;
    sprintf(str, T("#2+%d#- Mult and"), planet_type->mult);
    graphics_draw_text_formatted_center(font_small, str, NULL, left + CARD_HINT_WIDTH / 2.0f, text_y, 1.0f, COLOR_BLACK);
    text_y += CARD_HINT_LINE_HEIGHT;
    sprintf(str, T("#3+%d#- chips"), planet_type->chips);
    graphics_draw_text_formatted_center(font_small, str, NULL, left + CARD_HINT_WIDTH / 2.0f, text_y, 1.0f, COLOR_BLACK);
    game_draw_read_button(left, top);
}

void game_draw_booster_hint(struct BoosterPack *booster)
{
    struct BoosterPackType *booster_type = &(g_booster_types[booster->type][booster->size][booster->image]);

    int line_count = 0;
    for (int i = HINT_BOOSTER_TYPE_LENGTH - 1; i >= 0; i--)
    {
        if (booster_type->hint_lines[i][0] != '\0')
        {
            line_count = i + 1;
            break;
        }
    }

    float top = booster->draw.y + CARD_HEIGHT + 4.0f;
    float height = CARD_HINT_MIN_HEIGHT + 8.0f * line_count;
    float left = booster->draw.x - CARD_HINT_WIDTH / 2.0f + CARD_WIDTH / 2.0f;

    if (top + height > SCREEN_HEIGHT)
    {
        top = booster->draw.y - height - 14.0f;
    }

    graphics_set_texture(-1, -1);
    graphics_draw_quad(left, top, CARD_HINT_WIDTH, height, 0, 0, 0, 0, COLOR_DARK_GREY);
    graphics_draw_quad(left + 2, top + CARD_HINT_MIN_HEIGHT - 12.0f, CARD_HINT_WIDTH - 4, 8.0f * line_count + 8.0f, 0, 0, 0, 0, COLOR_WHITE);

    graphics_draw_text_center(font_small, booster_type->name, left + CARD_HINT_WIDTH / 2.0f, top + 10.0f, 1.0f, COLOR_WHITE);

    for (int i = 0; i < line_count; i++)
    {
        graphics_draw_text_formatted_center(font_small, booster_type->hint_lines[i], NULL, left + CARD_HINT_WIDTH / 2.0f, top + 14.0f + 12.0f + (8.0f * i), 1.0f, COLOR_BLACK);
    }
}

bool g_freeze_cards = false;

float sin_table[256] = {
 0.0000000f,  0.0245412f,  0.0490677f,  0.0735646f,  0.0980171f,  0.1224107f,  0.1467305f,  0.1709619f,
 0.1950903f,  0.2191012f,  0.2429802f,  0.2667128f,  0.2902847f,  0.3136818f,  0.3368898f,  0.3598951f,
 0.3826835f,  0.4052413f,  0.4275551f,  0.4496113f,  0.4713967f,  0.4928982f,  0.5141027f,  0.5349976f,
 0.5555702f,  0.5758082f,  0.5956993f,  0.6152316f,  0.6343933f,  0.6531729f,  0.6715590f,  0.6895406f,
 0.7071068f,  0.7242470f,  0.7409511f,  0.7572088f,  0.7730104f,  0.7883464f,  0.8032075f,  0.8175848f,
 0.8314696f,  0.8448536f,  0.8577286f,  0.8700870f,  0.8819212f,  0.8932243f,  0.9039893f,  0.9142098f,
 0.9238795f,  0.9329928f,  0.9415441f,  0.9495282f,  0.9569404f,  0.9637761f,  0.9700313f,  0.9757021f,
 0.9807853f,  0.9852777f,  0.9891765f,  0.9924796f,  0.9951847f,  0.9972904f,  0.9987954f,  0.9996988f,
 1.0000000f,  0.9996988f,  0.9987954f,  0.9972904f,  0.9951847f,  0.9924795f,  0.9891765f,  0.9852777f,
 0.9807853f,  0.9757022f,  0.9700313f,  0.9637761f,  0.9569403f,  0.9495282f,  0.9415441f,  0.9329928f,
 0.9238796f,  0.9142097f,  0.9039893f,  0.8932243f,  0.8819213f,  0.8700870f,  0.8577286f,  0.8448535f,
 0.8314697f,  0.8175848f,  0.8032075f,  0.7883465f,  0.7730105f,  0.7572088f,  0.7409511f,  0.7242471f,
 0.7071068f,  0.6895405f,  0.6715590f,  0.6531729f,  0.6343933f,  0.6152315f,  0.5956994f,  0.5758082f,
 0.5555702f,  0.5349977f,  0.5141028f,  0.4928981f,  0.4713968f,  0.4496114f,  0.4275551f,  0.4052412f,
 0.3826835f,  0.3598951f,  0.3368898f,  0.3136818f,  0.2902847f,  0.2667127f,  0.2429801f,  0.2191013f,
 0.1950903f,  0.1709618f,  0.1467306f,  0.1224107f,  0.0980171f,  0.0735644f,  0.0490677f,  0.0245412f,
-0.0000001f, -0.0245411f, -0.0490677f, -0.0735646f, -0.0980170f, -0.1224106f, -0.1467305f, -0.1709620f,
-0.1950902f, -0.2191012f, -0.2429802f, -0.2667127f, -0.2902847f, -0.3136818f, -0.3368900f, -0.3598950f,
-0.3826834f, -0.4052414f, -0.4275550f, -0.4496113f, -0.4713968f, -0.4928983f, -0.5141027f, -0.5349976f,
-0.5555703f, -0.5758081f, -0.5956993f, -0.6152316f, -0.6343932f, -0.6531728f, -0.6715590f, -0.6895406f,
-0.7071067f, -0.7242471f, -0.7409512f, -0.7572088f, -0.7730104f, -0.7883465f, -0.8032076f, -0.8175849f,
-0.8314695f, -0.8448535f, -0.8577285f, -0.8700870f, -0.8819213f, -0.8932244f, -0.9039894f, -0.9142097f,
-0.9238795f, -0.9329928f, -0.9415441f, -0.9495282f, -0.9569404f, -0.9637761f, -0.9700312f, -0.9757021f,
-0.9807853f, -0.9852777f, -0.9891765f, -0.9924796f, -0.9951847f, -0.9972904f, -0.9987954f, -0.9996988f,
-1.0000000f, -0.9996988f, -0.9987954f, -0.9972904f, -0.9951847f, -0.9924796f, -0.9891765f, -0.9852777f,
-0.9807853f, -0.9757021f, -0.9700312f, -0.9637761f, -0.9569404f, -0.9495282f, -0.9415441f, -0.9329928f,
-0.9238794f, -0.9142098f, -0.9039894f, -0.8932244f, -0.8819213f, -0.8700870f, -0.8577285f, -0.8448535f,
-0.8314697f, -0.8175849f, -0.8032076f, -0.7883464f, -0.7730104f, -0.7572088f, -0.7409510f, -0.7242472f,
-0.7071069f, -0.6895406f, -0.6715590f, -0.6531728f, -0.6343932f, -0.6152315f, -0.5956995f, -0.5758083f,
-0.5555703f, -0.5349976f, -0.5141027f, -0.4928981f, -0.4713965f, -0.4496115f, -0.4275552f, -0.4052414f,
-0.3826834f, -0.3598950f, -0.3368897f, -0.3136815f, -0.2902848f, -0.2667129f, -0.2429802f, -0.2191012f,
-0.1950902f, -0.1709617f, -0.1467302f, -0.1224108f, -0.0980172f, -0.0735646f, -0.0490676f, -0.0245411f
};

float cos_table[256] = {
 1.0000000f,  0.9996988f,  0.9987954f,  0.9972904f,  0.9951847f,  0.9924796f,  0.9891765f,  0.9852777f,
 0.9807853f,  0.9757021f,  0.9700313f,  0.9637761f,  0.9569404f,  0.9495282f,  0.9415441f,  0.9329928f,
 0.9238795f,  0.9142098f,  0.9039893f,  0.8932243f,  0.8819213f,  0.8700870f,  0.8577286f,  0.8448536f,
 0.8314696f,  0.8175848f,  0.8032075f,  0.7883465f,  0.7730105f,  0.7572088f,  0.7409511f,  0.7242471f,
 0.7071068f,  0.6895406f,  0.6715590f,  0.6531729f,  0.6343933f,  0.6152316f,  0.5956993f,  0.5758082f,
 0.5555702f,  0.5349976f,  0.5141028f,  0.4928982f,  0.4713968f,  0.4496113f,  0.4275551f,  0.4052413f,
 0.3826834f,  0.3598951f,  0.3368898f,  0.3136818f,  0.2902846f,  0.2667128f,  0.2429802f,  0.2191012f,
 0.1950904f,  0.1709619f,  0.1467305f,  0.1224106f,  0.0980171f,  0.0735646f,  0.0490676f,  0.0245413f,
-0.0000000f, -0.0245412f, -0.0490676f, -0.0735646f, -0.0980171f, -0.1224107f, -0.1467305f, -0.1709619f,
-0.1950903f, -0.2191012f, -0.2429802f, -0.2667127f, -0.2902847f, -0.3136817f, -0.3368898f, -0.3598951f,
-0.3826834f, -0.4052413f, -0.4275551f, -0.4496114f, -0.4713966f, -0.4928982f, -0.5141028f, -0.5349977f,
-0.5555702f, -0.5758082f, -0.5956994f, -0.6152315f, -0.6343933f, -0.6531729f, -0.6715590f, -0.6895405f,
-0.7071068f, -0.7242472f, -0.7409511f, -0.7572088f, -0.7730105f, -0.7883465f, -0.8032075f, -0.8175848f,
-0.8314697f, -0.8448535f, -0.8577286f, -0.8700870f, -0.8819212f, -0.8932243f, -0.9039893f, -0.9142098f,
-0.9238795f, -0.9329928f, -0.9415441f, -0.9495282f, -0.9569404f, -0.9637761f, -0.9700313f, -0.9757021f,
-0.9807853f, -0.9852777f, -0.9891765f, -0.9924795f, -0.9951847f, -0.9972905f, -0.9987954f, -0.9996988f,
-1.0000000f, -0.9996988f, -0.9987954f, -0.9972904f, -0.9951847f, -0.9924796f, -0.9891765f, -0.9852777f,
-0.9807853f, -0.9757021f, -0.9700313f, -0.9637761f, -0.9569404f, -0.9495282f, -0.9415441f, -0.9329928f,
-0.9238795f, -0.9142097f, -0.9039893f, -0.8932243f, -0.8819212f, -0.8700869f, -0.8577287f, -0.8448536f,
-0.8314695f, -0.8175849f, -0.8032075f, -0.7883464f, -0.7730106f, -0.7572089f, -0.7409511f, -0.7242470f,
-0.7071068f, -0.6895406f, -0.6715589f, -0.6531729f, -0.6343933f, -0.6152316f, -0.5956992f, -0.5758080f,
-0.5555704f, -0.5349978f, -0.5141028f, -0.4928982f, -0.4713967f, -0.4496112f, -0.4275549f, -0.4052415f,
-0.3826836f, -0.3598951f, -0.3368899f, -0.3136817f, -0.2902845f, -0.2667126f, -0.2429804f, -0.2191014f,
-0.1950904f, -0.1709619f, -0.1467304f, -0.1224105f, -0.0980169f, -0.0735648f, -0.0490678f, -0.0245413f,
 0.0000000f,  0.0245413f,  0.0490678f,  0.0735648f,  0.0980170f,  0.1224106f,  0.1467304f,  0.1709619f,
 0.1950904f,  0.2191014f,  0.2429804f,  0.2667126f,  0.2902846f,  0.3136817f,  0.3368899f,  0.3598951f,
 0.3826836f,  0.4052411f,  0.4275549f,  0.4496112f,  0.4713967f,  0.4928982f,  0.5141028f,  0.5349978f,
 0.5555701f,  0.5758080f,  0.5956993f,  0.6152316f,  0.6343933f,  0.6531729f,  0.6715591f,  0.6895404f,
 0.7071066f,  0.7242470f,  0.7409511f,  0.7572089f,  0.7730106f,  0.7883465f,  0.8032074f,  0.8175848f,
 0.8314696f,  0.8448536f,  0.8577287f,  0.8700871f,  0.8819214f,  0.8932242f,  0.9039893f,  0.9142097f,
 0.9238796f,  0.9329928f,  0.9415441f,  0.9495283f,  0.9569403f,  0.9637761f,  0.9700313f,  0.9757021f,
 0.9807853f,  0.9852777f,  0.9891766f,  0.9924795f,  0.9951847f,  0.9972904f,  0.9987954f,  0.9996988f
};

void game_draw_get_oscillating_position(struct DrawObject *draw, float *x, float *y)
{
    *x = draw->x;
    *y = draw->y;

    if (g_settings.move_cards && !g_freeze_cards)
    {
        float t = (float)(g_time + draw->r) / 40.0f;
        float t2 = t / (2 * M_PI);
        int t3 = (t2 - (float)((int)t2)) * 256;
        t3 = CLAMP(t3, 0, 255);
        *x = draw->x + cos_table[t3] * 1.0f;
        *y = draw->y + sin_table[t3] * 1.1f;
    }
}

uint32_t game_draw_lerp_colour(uint32_t colour_a, uint32_t colour_b, float t)
{
    t = CLAMP(t, 0.0f, 1.0f);
    int a_a = (colour_a >> 24) & 0xFF;
    int r_a = colour_a & 0xFF;
    int g_a = (colour_a >> 8) & 0xFF;
    int b_a = (colour_a >> 16) & 0xFF;
    int a_b = (colour_b >> 24) & 0xFF;
    int r_b = colour_b & 0xFF;
    int g_b = (colour_b >> 8) & 0xFF;
    int b_b = (colour_b >> 16) & 0xFF;
    int a = a_a + (int)((float)(a_b - a_a) * t);
    int r = r_a + (int)((float)(r_b - r_a) * t);
    int g = g_a + (int)((float)(g_b - g_a) * t);
    int b = b_a + (int)((float)(b_b - b_a) * t);
	    return ((uint32_t)a << 24) | ((uint32_t)b << 16) | ((uint32_t)g << 8) | (uint32_t)r;
	}

	void game_draw_card_effect_quad(float card_x, float card_y, float card_w, float card_h, float local_x, float local_y, float w, float h, uint32_t colour, float angle)
	{
	    float x = card_x + local_x;
	    float y = card_y + local_y;
	    float right = x + w;
	    float bottom = y + h;
	    float card_right = card_x + card_w;
	    float card_bottom = card_y + card_h;

	    if (x < card_x)
	    {
		w -= card_x - x;
		x = card_x;
	    }
	    if (y < card_y)
	    {
		h -= card_y - y;
		y = card_y;
	    }
	    if (right > card_right) w -= right - card_right;
	    if (bottom > card_bottom) h -= bottom - card_bottom;
	    if (w <= 0.0f || h <= 0.0f) return;

	    graphics_draw_rotated_quad(x, y, w, h, 0, 0, 0, 0, colour, angle);
	}

	void game_draw_edition_shader(int edition, float x, float y, float w, float h, float angle, float seed)
	{
	    if (edition == CARD_EDITION_BASE) return;

	    float time = (float)g_time * 0.035f + seed * 0.17f;
	    graphics_set_no_texture();

	    if (edition == CARD_EDITION_NEGATIVE)
	    {
		graphics_draw_rotated_quad(x + 1.0f, y + 1.0f, w - 2.0f, h - 2.0f, 0, 0, 0, 0, 0x70453B34, angle);

		for (int i = 0; i < 5; i++)
		{
		    float phase = time + (float)i * 1.37f;
		    float px = 3.0f + fmodf((phase * 9.0f + (float)i * 13.0f), w - 10.0f);
		    uint32_t colour = (i & 1) ? 0x385E5EBC : 0x3838599A;
		    game_draw_card_effect_quad(x, y, w, h, px, 5.0f, 2.0f, h - 10.0f, colour, angle);
		}
		return;
	    }

	    if (edition == CARD_EDITION_FOIL)
	    {
		float pulse = 0.5f + 0.5f * sinf(time * 1.8f);
		uint32_t cool_tint = game_draw_lerp_colour(0x1AB6CAD8, 0x26FFFFFF, pulse);
		graphics_draw_rotated_quad(x + 2.0f, y + 2.0f, w - 4.0f, h - 4.0f, 0, 0, 0, 0, cool_tint, angle);
		graphics_draw_rotated_quad(x + 6.0f, y + 6.0f, w - 12.0f, h - 12.0f, 0, 0, 0, 0, 0x12FFFFFF, angle);
		return;
	    }

	    if (edition == CARD_EDITION_HOLOGRAPHIC)
	    {
		float pulse_a = 0.5f + 0.5f * sinf(time * 1.35f);
		float pulse_b = 0.5f + 0.5f * cosf(time * 1.07f + 1.4f);
		graphics_draw_rotated_quad(x + 2.0f, y + 2.0f, w - 4.0f, h - 4.0f, 0, 0, 0, 0, game_draw_lerp_colour(0x26FFC7EE, 0x2CE6F1FF, pulse_a), angle);
		graphics_draw_rotated_quad(x + 4.0f, y + 4.0f, w - 8.0f, h - 8.0f, 0, 0, 0, 0, game_draw_lerp_colour(0x18B6E9FF, 0x20FFDBF5, pulse_b), angle);

		float pattern_left = 5.0f;
		float pattern_top = 6.0f;
		float pattern_w = w - 10.0f;
		float pattern_h = h - 12.0f;
		int cols = 5;
		int rows = 8;
		float cell_w = pattern_w / (float)cols;
		float cell_h = pattern_h / (float)rows;
		for (int row = 0; row < rows; row++)
		{
		    for (int col = 0; col < cols; col++)
		    {
			float local_x = pattern_left + (float)col * cell_w;
			float local_y = pattern_top + (float)row * cell_h;
			float shimmer = 0.5f + 0.5f * sinf(time * 1.4f + (float)(row * 3 + col) * 0.73f);
			uint32_t colour = game_draw_lerp_colour(0x18FFFFFF, 0x26FFB9F1, shimmer);
			game_draw_card_effect_quad(x, y, w, h, local_x + cell_w * 0.45f, local_y, 1.0f, cell_h * 0.8f, colour, angle);
			game_draw_card_effect_quad(x, y, w, h, local_x, local_y + cell_h * 0.45f, cell_w * 0.8f, 1.0f, colour, angle);
			if (((row + col) & 1) == 0)
			{
			    game_draw_card_effect_quad(x, y, w, h, local_x + cell_w * 0.20f, local_y + cell_h * 0.20f, 2.0f, 2.0f, 0x22FFFFFF, angle);
			    game_draw_card_effect_quad(x, y, w, h, local_x + cell_w * 0.65f, local_y + cell_h * 0.65f, 2.0f, 2.0f, 0x1C8DEBFF, angle);
			}
		    }
		}
		graphics_draw_rotated_quad(x + 8.0f, y + 8.0f, w - 16.0f, h - 16.0f, 0, 0, 0, 0, 0x10FFFFFF, angle);
		return;
	    }

	    if (edition == CARD_EDITION_POLYCHROME)
	    {
		float pulse_a = 0.5f + 0.5f * sinf(time * 1.12f);
		float pulse_b = 0.5f + 0.5f * sinf(time * 0.87f + 2.1f);
		uint32_t rainbow_a = game_draw_lerp_colour(0x22FF4D72, 0x22FFE04D, pulse_a);
		uint32_t rainbow_b = game_draw_lerp_colour(0x224DBDFF, 0x22B84DFF, pulse_b);
		graphics_draw_rotated_quad(x + 2.0f, y + 2.0f, w - 4.0f, h - 4.0f, 0, 0, 0, 0, rainbow_a, angle);
		graphics_draw_rotated_quad(x + 4.0f, y + 4.0f, w - 8.0f, h - 8.0f, 0, 0, 0, 0, rainbow_b, angle);
		graphics_draw_rotated_quad(x + 8.0f, y + 8.0f, w - 16.0f, h - 16.0f, 0, 0, 0, 0, 0x14FFFFFF, angle);
	    }
	}


static const float *g_ghost_field = NULL;
static float g_ghost_d = 0.0f;
static uint32_t g_ghost_id = 0;

static void card_effects_begin(const struct DrawObject *d, float damping)
{
    float w = CARD_WIDTH * d->scale, h = CARD_HEIGHT * d->scale;
    float x = d->x - (w - CARD_WIDTH) * 0.5f, y = d->y - (h - CARD_HEIGHT) * 0.5f;
    float cx = x + w * 0.5f;
    float mx, my;
    bool hot;
    if (g_mouse.active)
    {
        hot = g_mouse.x >= x && g_mouse.x < x + w && g_mouse.y >= y && g_mouse.y < y + h;
        mx = g_mouse.x;
        my = g_mouse.y;
    }
    else
    {
        hot = g_time - g_focus_time <= 2 && fabsf(g_focus_tx - cx) < w * 0.5f && g_focus_ty > y - 14.0f && g_focus_ty < y + h * 0.5f;
        mx = cx;
        my = y + h * 0.5f;
    }
    if (!hot)
    {
        uint32_t id = g_ghost_field ? g_ghost_id : (uint32_t)(((uintptr_t)d >> 4) % 997u) + 1u;
        float a = ((float)g_time / 60.0f) * (1.56f + fmodf((float)id / 1.14212f, 1.0f)) + (float)id / 1.35122f;
        mx = x + w * (0.5f + 0.1f * cosf(a));
        my = y + h * (0.5f + 0.1f * sinf(a));
    }
    graphics_set_tilt(mx, my, CARD_WIDTH / 2.049f * damping);
    if (g_ghost_field) graphics_set_dissolve(x, y, w, h, g_ghost_d, g_ghost_field);
}

static void game_draw_negative_pass(float x, float y, float w, float h, float angle)
{
    static const float rows[7][3] = {
        { 0.0f, 1.0f, 3.0f }, { 1.0f, 1.0f, 2.0f }, { 2.0f, 2.0f, 1.0f }, { 4.0f, -8.0f, 0.0f },
        { -4.0f, 2.0f, 1.0f }, { -2.0f, 1.0f, 2.0f }, { -1.0f, 1.0f, 3.0f }
    };
    float s = w / CARD_WIDTH;
    graphics_flush_quads();
    graphics_set_no_texture();
    for (int pass = 0; pass < 2; pass++)
    {
        graphics_set_blend(pass == 0 ? 1 : 2);
        uint32_t color = pass == 0 ? 0xFFFFFFFF : 0xFF524F3F;
        for (int i = 0; i < 7; i++)
        {
            float oy = rows[i][0] < 0.0f ? h + rows[i][0] * s : rows[i][0] * s;
            float rh = rows[i][1] < 0.0f ? h + rows[i][1] * s : rows[i][1] * s;
            if (i == 3) { oy = 4.0f * s; rh = h - 8.0f * s; }
            graphics_draw_rotated_quad(x + rows[i][2] * s, y + oy, w - 2.0f * rows[i][2] * s, rh, 0, 0, 0, 0, color, angle);
        }
        graphics_flush_quads();
    }
    graphics_set_blend(0);
}

static void game_draw_card_impl(struct Card *card, struct DrawObject *draw_override)
	{
	    struct DrawObject *draw = &card->draw;
	    if (draw_override != NULL)
	    {
		draw = draw_override;
	    }

	    float x, y;
	    game_draw_get_oscillating_position(draw, &x, &y);

	    x -= ((CARD_WIDTH * draw->scale) - CARD_WIDTH) / 2.0f;
	    y -= ((CARD_HEIGHT * draw->scale) - CARD_HEIGHT) / 2.0f;
	    float w = CARD_WIDTH * draw->scale;
	    float h = CARD_HEIGHT * draw->scale;
	    card->draw.angle = -(SCREEN_WIDTH/2-x)/2000.0f + game_extra_rotation(&card->draw);

	    if (card->face_down)
    {
        graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_rotated_quad(
            x, y, w, h,
            1 + g_deck_types[g_game_state.deck_type].u * (TEXTURE_CARD_WIDTH + 2),
            1 + g_deck_types[g_game_state.deck_type].v * (TEXTURE_CARD_HEIGHT + 2),
            TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, card->draw.angle);
        if (card->draw.white_factor > 0.0f)
        {
            uint32_t color = 0xFFFFFF | ((uint32_t)(255.0f * (card->draw.white_factor > 1.0f ? 1.0f : card->draw.white_factor))<<24);
            graphics_draw_rotated_quad(x, y, w, h, 0, 0, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, color, card->draw.angle);
        }
        return;
    }

    graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_rotated_quad(x, y, w, h, g_enhancement_tex_coords[card->enhancement].x, g_enhancement_tex_coords[card->enhancement].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, card->draw.angle);

    if (card->enhancement != CARD_ENHANCEMENT_STONE)
    {
        if (card->rank < 7)
        {
            graphics_set_texture(tex_deck, GRAPHICS_TEXTURE_FILTER_LINEAR);
            graphics_draw_rotated_quad(x, y, w, h, 1 + (TEXTURE_CARD_WIDTH + 2) * card->rank, 1 + (TEXTURE_CARD_HEIGHT + 2) * card->suit, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, card->draw.angle);
        }
        else
        {
            graphics_set_texture(tex_deck2, GRAPHICS_TEXTURE_FILTER_LINEAR);
            graphics_draw_rotated_quad(x, y, w, h, 1 + (TEXTURE_CARD_WIDTH + 2) * (card->rank - 7), 1 + (TEXTURE_CARD_HEIGHT + 2) * card->suit, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, card->draw.angle);
        }
    }

    if (card->edition == CARD_EDITION_NEGATIVE) game_draw_negative_pass(x, y, w, h, card->draw.angle);

    if (card->edition != CARD_EDITION_BASE && card->edition != CARD_EDITION_NEGATIVE)
    {
        graphics_set_texture(tex_editions, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_rotated_quad(x, y, w, h, g_editions_tex_coords[card->edition].x, g_editions_tex_coords[card->edition].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, 0x7FFFFFFF, card->draw.angle);
    }
    game_draw_edition_shader(card->edition, x, y, w, h, card->draw.angle, card->draw.r);

    if (card->seal != CARD_SEAL_NONE)
    {
        graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_rotated_quad(x, y, w, h, g_seal_tex_coords[card->seal].x, g_seal_tex_coords[card->seal].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, card->draw.angle);
    }

    if (game_util_is_card_debuffed(card))
    {
        graphics_set_no_texture();
        float s = draw->scale;
        const uint32_t shade = 0x90000000;
        game_draw_card_effect_quad(x, y, w, h, 3.0f * s, 0.0f, w - 6.0f * s, s, shade, card->draw.angle);
        game_draw_card_effect_quad(x, y, w, h, s, s, w - 2.0f * s, 2.0f * s, shade, card->draw.angle);
        game_draw_card_effect_quad(x, y, w, h, 0.0f, 3.0f * s, w, h - 6.0f * s, shade, card->draw.angle);
        game_draw_card_effect_quad(x, y, w, h, s, h - 3.0f * s, w - 2.0f * s, 2.0f * s, shade, card->draw.angle);
        game_draw_card_effect_quad(x, y, w, h, 3.0f * s, h - s, w - 6.0f * s, s, shade, card->draw.angle);
        game_draw_card_effect_quad(x, y, w, h, 4.0f * draw->scale, 27.0f * draw->scale, 40.0f * draw->scale, 9.0f * draw->scale, 0xCC0000FF, card->draw.angle + 0.78f);
        game_draw_card_effect_quad(x, y, w, h, 4.0f * draw->scale, 29.0f * draw->scale, 40.0f * draw->scale, 9.0f * draw->scale, 0xCC0000FF, card->draw.angle - 0.78f);
    }

    if (card->draw.white_factor > 0.0f)
    {
        graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        uint32_t color = 0xFFFFFF | ((uint32_t)(255.0f * (card->draw.white_factor > 1.0f ? 1.0f : card->draw.white_factor))<<24);
        graphics_draw_quad(x, y, w, h, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].x, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, color);
    }
}

static void game_draw_joker_impl(struct Joker *joker)
{
    joker->draw.angle = game_extra_rotation(&joker->draw);
    int tex_joker_x, tex_joker_y = 0;
    struct JokerType *joker_type = &g_joker_types[joker->type];
    tex_joker_x = joker_type->u / 7;
    tex_joker_y = joker_type->v / 5;

    float x, y;
    game_draw_get_oscillating_position(&(joker->draw), &x, &y);

    x -= ((CARD_WIDTH * joker->draw.scale) - CARD_WIDTH) / 2.0f;
    y -= ((CARD_HEIGHT * joker->draw.scale) - CARD_HEIGHT) / 2.0f;
    float w = CARD_WIDTH * joker->draw.scale;
    float h = CARD_HEIGHT * joker->draw.scale;

    if (joker->face_down)
    {
        graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_rotated_quad(
            x, y, w, h,
            1 + g_deck_types[g_game_state.deck_type].u * (TEXTURE_CARD_WIDTH + 2),
            1 + g_deck_types[g_game_state.deck_type].v * (TEXTURE_CARD_HEIGHT + 2),
            TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, joker->draw.angle);
        return;
    }

    graphics_set_texture(tex_jokers[tex_joker_x][tex_joker_y], GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_rotated_quad(
        x, y, w, h,
        1 + (joker_type->u - tex_joker_x * 7) * (TEXTURE_CARD_WIDTH + 2),
        1 + (joker_type->v - tex_joker_y * 5) * (TEXTURE_CARD_HEIGHT + 2),
        TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, 0xFFFFFFFF, joker->draw.angle);

    if (joker_type->rarity == JOKER_RARITY_LEGENDARY || joker->type == JOKER_TYPE_HOLOGRAM)
    {
        int soul_v = joker_type->v + 1;
        graphics_set_texture(tex_jokers[tex_joker_x][soul_v / 5], GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_rotated_quad(
            x, y + sinf((float)g_time * 0.05f) * 0.8f * joker->draw.scale, w, h,
            1 + (joker_type->u - tex_joker_x * 7) * (TEXTURE_CARD_WIDTH + 2),
            1 + (soul_v - (soul_v / 5) * 5) * (TEXTURE_CARD_HEIGHT + 2),
            TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, 0xFFFFFFFF, joker->draw.angle);
    }

    if (joker->edition == CARD_EDITION_NEGATIVE) game_draw_negative_pass(x, y, w, h, joker->draw.angle);

    if (joker->edition != CARD_EDITION_BASE && joker->edition != CARD_EDITION_NEGATIVE)
    {
        graphics_set_texture(tex_editions, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_rotated_quad(x, y, w, h, g_editions_tex_coords[joker->edition].x, g_editions_tex_coords[joker->edition].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, 0x7FFFFFFF, joker->draw.angle);
    }
    game_draw_edition_shader(joker->edition, x, y, w, h, joker->draw.angle, joker->draw.r);

    if (joker->stickers && tex_stickers >= 0)
    {
        graphics_set_texture(tex_stickers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        for (int i = 0; i < 3; i++)
        {
            if (joker->stickers & (1 << i))
            {
                graphics_draw_rotated_quad(x, y, w, h, i * (TEXTURE_CARD_WIDTH + 2) + 1, 1, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, 0xFFFFFFFF, joker->draw.angle);
            }
        }
    }

    int stake = joker_stake_shown(joker);
    if (stake > 0 && tex_stake_stickers >= 0)
    {
        graphics_set_texture(tex_stake_stickers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_rotated_quad(x, y, w, h, (stake - 1) * (TEXTURE_CARD_WIDTH + 2) + 1, 1, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, 0xFFFFFFFF, joker->draw.angle);
    }

    if (game_joker_is_off(joker))
    {
        graphics_set_no_texture();
        game_draw_card_effect_quad(x, y, w, h, 4.0f * joker->draw.scale, 27.0f * joker->draw.scale, 40.0f * joker->draw.scale, 9.0f * joker->draw.scale, 0xCC0000FF, joker->draw.angle + 0.78f);
        game_draw_card_effect_quad(x, y, w, h, 4.0f * joker->draw.scale, 29.0f * joker->draw.scale, 40.0f * joker->draw.scale, 9.0f * joker->draw.scale, 0xCC0000FF, joker->draw.angle - 0.78f);
    }
}

void game_draw_card_frame(struct DrawObject *draw)
{
    float card_x = draw->x, card_y = draw->y;
    game_cursor_target(card_x + CARD_WIDTH / 2.0f, card_y - 3.0f);
    graphics_set_no_texture();
    graphics_draw_quad(card_x - 3.0f, card_y - 3.0f, CARD_WIDTH + 6.0f, 2.0f, 0, 0, 0, 0, COLOR_WHITE);
    graphics_draw_quad(card_x - 3.0f, card_y - 3.0f, 2.0f, CARD_HEIGHT + 6.0f, 0, 0, 0, 0, COLOR_WHITE);
    graphics_draw_quad(card_x - 3.0f, card_y + CARD_HEIGHT + 1.0f, CARD_WIDTH + 6.0f, 2.0f, 0, 0, 0, 0, COLOR_WHITE);
    graphics_draw_quad(card_x + CARD_WIDTH + 1.0f, card_y - 3.0f, 2.0f, CARD_HEIGHT + 6.0f, 0, 0, 0, 0, COLOR_WHITE);
}

void game_draw_booster_frame(struct DrawObject *draw)
{
    float card_x = draw->x, card_y = draw->y;
    graphics_set_no_texture();
    graphics_draw_quad(card_x - 3.0f, card_y - 3.0f, BOOSTER_WIDTH + 6.0f, 2.0f, 0, 0, 0, 0, COLOR_WHITE);
    graphics_draw_quad(card_x - 3.0f, card_y - 3.0f, 2.0f, BOOSTER_HEIGHT + 6.0f, 0, 0, 0, 0, COLOR_WHITE);
    graphics_draw_quad(card_x - 3.0f, card_y + BOOSTER_HEIGHT + 1.0f, BOOSTER_WIDTH + 6.0f, 2.0f, 0, 0, 0, 0, COLOR_WHITE);
    graphics_draw_quad(card_x + BOOSTER_WIDTH + 1.0f, card_y - 3.0f, 2.0f, BOOSTER_HEIGHT + 6.0f, 0, 0, 0, 0, COLOR_WHITE);
}

void game_draw_item_button(struct DrawObject *draw, int gamepad_ui, char *text, char *text2, uint32_t button_color, bool left)
{
    float item_x = draw->x, item_y = draw->y;
    float x = left ? item_x - 40.0f : item_x + CARD_WIDTH;
    float height = text2 != NULL ? 35.0f : 30.0f;
    graphics_set_no_texture();
    ui_round_rect(x, item_y + (CARD_HEIGHT / 2.0f) - 20.0f, 40.0f, height, button_color);
    graphics_set_texture(tex_gamepad_ui, GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_quad(x + 7.0f, item_y + (CARD_HEIGHT / 2.0f) - 22.0f, 18.0f, 18.0f,
        g_gamepad_ui_text_coords[gamepad_ui].x,
        g_gamepad_ui_text_coords[gamepad_ui].y,
        32, 32, COLOR_WHITE);
    graphics_draw_text_center(font_small, text, x + 20.0f, item_y + (CARD_HEIGHT / 2.0f), 1.0f, COLOR_WHITE);
    if (text2 != NULL) graphics_draw_text_center(font_small, text2, x + 20.0f, item_y + (CARD_HEIGHT / 2.0f) + 10.0f, 1.0f, COLOR_WHITE);
}

void game_draw_price_tag(struct DrawObject *draw, int price)
{
    float card_x = draw->x, card_y = draw->y;
    graphics_set_no_texture();
    graphics_draw_quad(card_x + (CARD_WIDTH / 2.0f) - 15.0f, card_y - 15.0f, 30.0f, 16.0f, 0, 0, 0, 0, COLOR_DARK_GREY_2);
    char str[16];
    if (price == 0) strcpy(str, "Free");
    else sprintf(str, "$%d", price);
    graphics_draw_text_center(font_small, str, card_x + (CARD_WIDTH / 2.0f), card_y - 7.0f, 1.0f, COLOR_SCORE_NUMBER_TEXT_MONEY);
}

static void game_draw_tarot_impl(struct Tarot *tarot)
{
    int tex_tarot_x, tex_tarot_y = 0;
    struct TarotType *tarot_type = &g_tarot_types[tarot->type];
    tex_tarot_x = tarot_type->u / 7;
    tex_tarot_y = tarot_type->v / 5;

    float x, y;
    game_draw_get_oscillating_position(&(tarot->draw), &x, &y);
    x -= ((CARD_WIDTH * tarot->draw.scale) - CARD_WIDTH) / 2.0f;
    y -= ((CARD_HEIGHT * tarot->draw.scale) - CARD_HEIGHT) / 2.0f;
    float w = CARD_WIDTH * tarot->draw.scale;
    float h = CARD_HEIGHT * tarot->draw.scale;

    graphics_set_texture(tex_tarots[tex_tarot_x][tex_tarot_y], GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_rotated_quad(
        x, y, w, h,
        1 + (tarot_type->u - tex_tarot_x * 7) * (TEXTURE_CARD_WIDTH + 2),
        1 + (tarot_type->v - tex_tarot_y * 5) * (TEXTURE_CARD_HEIGHT + 2),
        TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, tarot->draw.angle);

    if (tarot->draw.white_factor > 0.0f)
    {
        graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        uint32_t color = 0xFFFFFF | ((uint32_t)(255.0f * (tarot->draw.white_factor > 1.0f ? 1.0f : tarot->draw.white_factor))<<24);
        graphics_draw_quad(x, y, w, h, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].x, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, color);
    }
}

static void game_draw_spectral_impl(struct Spectral *spectral)
{
    int tex_spectral_x, tex_spectral_y = 0;
    struct SpectralType *spectral_type = &g_spectral_types[spectral->type];
    tex_spectral_x = spectral_type->u / 7;
    tex_spectral_y = spectral_type->v / 5;

    float x, y;
    game_draw_get_oscillating_position(&(spectral->draw), &x, &y);
    x -= ((CARD_WIDTH * spectral->draw.scale) - CARD_WIDTH) / 2.0f;
    y -= ((CARD_HEIGHT * spectral->draw.scale) - CARD_HEIGHT) / 2.0f;
    float w = CARD_WIDTH * spectral->draw.scale;
    float h = CARD_HEIGHT * spectral->draw.scale;

    graphics_set_texture(tex_tarots[tex_spectral_x][tex_spectral_y], GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_rotated_quad(
        x, y, w, h,
        1 + (spectral_type->u - tex_spectral_x * 7) * (TEXTURE_CARD_WIDTH + 2),
        1 + (spectral_type->v - tex_spectral_y * 5) * (TEXTURE_CARD_HEIGHT + 2),
        TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, spectral->draw.angle);

    if (spectral->draw.white_factor > 0.0f)
    {
        graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        uint32_t color = 0xFFFFFF | ((uint32_t)(255.0f * (spectral->draw.white_factor > 1.0f ? 1.0f : spectral->draw.white_factor))<<24);
        graphics_draw_quad(x, y, w, h, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].x, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, color);
    }
}

static void game_draw_planet_impl(struct Planet *planet)
{
    int tex_planet_x, tex_planet_y = 0;
    struct PlanetType *planet_type = &g_planet_types[planet->type];
    tex_planet_x = planet_type->u / 7;
    tex_planet_y = planet_type->v / 5;

    float x, y;
    game_draw_get_oscillating_position(&(planet->draw), &x, &y);
    x -= ((CARD_WIDTH * planet->draw.scale) - CARD_WIDTH) / 2.0f;
    y -= ((CARD_HEIGHT * planet->draw.scale) - CARD_HEIGHT) / 2.0f;
    float w = CARD_WIDTH * planet->draw.scale;
    float h = CARD_HEIGHT * planet->draw.scale;

    graphics_set_texture(tex_tarots[tex_planet_x][tex_planet_y], GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_rotated_quad(
        x, y, w, h,
        1 + (planet_type->u - tex_planet_x * 7) * (TEXTURE_CARD_WIDTH + 2),
        1 + (planet_type->v - tex_planet_y * 5) * (TEXTURE_CARD_HEIGHT + 2),
        TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, planet->draw.angle);

    if (planet->draw.white_factor > 0.0f)
    {
        graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        uint32_t color = 0xFFFFFF | ((uint32_t)(255.0f * (planet->draw.white_factor > 1.0f ? 1.0f : planet->draw.white_factor))<<24);
        graphics_draw_quad(x, y, w, h, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].x, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, color);
    }
}

static void game_draw_booster_impl(struct BoosterPack *booster)
{
    int tex_booster_y = 0;
    struct BoosterPackType *booster_type = &(g_booster_types[booster->type][booster->size][booster->image]);
    tex_booster_y = booster_type->v / 5;

    float x, y;
    game_draw_get_oscillating_position(&(booster->draw), &x, &y);

    graphics_set_texture(tex_boosters[tex_booster_y], GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_rotated_quad(
        x, y, BOOSTER_WIDTH, BOOSTER_HEIGHT,
        1 + (booster_type->u) * (TEXTURE_CARD_WIDTH + 2),
        1 + (booster_type->v - tex_booster_y * 5) * (TEXTURE_CARD_HEIGHT + 2),
        TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, booster->draw.angle);
    game_draw_price_tag(&(booster->draw), game_util_get_booster_price(booster));
}

void game_draw_card(struct Card *card, struct DrawObject *draw_override)
{
    card_effects_begin(draw_override ? draw_override : &card->draw, 1.0f);
    game_draw_card_impl(card, draw_override);
    graphics_clear_effects();
}

void game_draw_joker(struct Joker *joker)
{
    card_effects_begin(&joker->draw, 1.0f);
    game_draw_joker_impl(joker);
    graphics_clear_effects();
}

void game_draw_tarot(struct Tarot *tarot)
{
    card_effects_begin(&tarot->draw, 1.0f);
    game_draw_tarot_impl(tarot);
    graphics_clear_effects();
}

void game_draw_spectral(struct Spectral *spectral)
{
    card_effects_begin(&spectral->draw, 1.0f);
    game_draw_spectral_impl(spectral);
    graphics_clear_effects();
}

void game_draw_planet(struct Planet *planet)
{
    card_effects_begin(&planet->draw, 1.0f);
    game_draw_planet_impl(planet);
    graphics_clear_effects();
}

void game_draw_booster(struct BoosterPack *booster)
{
    card_effects_begin(&booster->draw, 1.5f);
    game_draw_booster_impl(booster);
    graphics_clear_effects();
}

#define GHOST_MAX 12
#define GHOST_FRAMES 42

struct Ghost
{
    bool active;
    int kind;
    int age;
    uint32_t id;
    float field[DISSOLVE_W * DISSOLVE_H];
    union { struct Joker joker; struct Card card; struct ConsumableItem item; } u;
};

static struct Ghost g_ghosts[GHOST_MAX];
static uint32_t g_ghost_seq = 0;

static struct Ghost *game_ghost_new(int kind)
{
    struct Ghost *g = NULL;
    for (int i = 0; i < GHOST_MAX && !g; i++) if (!g_ghosts[i].active) g = &g_ghosts[i];
    if (!g) return NULL;
    g->active = true;
    g->kind = kind;
    g->age = 0;
    g->id = ++g_ghost_seq;
    graphics_dissolve_field(g->id, g->field);
    return g;
}

void game_ghost_joker(const struct Joker *joker)
{
    struct Ghost *g = game_ghost_new(0);
    if (g) g->u.joker = *joker;
}

void game_ghost_card(const struct Card *card)
{
    struct Ghost *g = game_ghost_new(1);
    if (g) g->u.card = *card;
}

void game_ghost_item(const struct ConsumableItem *item)
{
    struct Ghost *g = game_ghost_new(2);
    if (g) g->u.item = *item;
}

static void game_draw_ghost_particles(const struct DrawObject *d, const struct Ghost *g)
{
    static const uint32_t colors[5] = { 0xFF000000, 0xFF00A2FD, 0xFF555FFE, 0xFF58C0EA, 0xFFD5C7BF };
    uint32_t seed = g->id * 2654435761u;
    graphics_set_no_texture();
    for (int i = 0; i < 24; i++)
    {
        seed = seed * 1664525u + 1013904223u;
        int birth = (int)((seed >> 8) % 24u);
        int life = g->age - birth;
        float fx = (float)((seed >> 4) & 255u) / 255.0f;
        float fy = (float)((seed >> 12) & 255u) / 255.0f;
        float vx = ((float)((seed >> 16) & 255u) / 255.0f - 0.5f) * 0.6f;
        float vy = -0.3f - (float)((seed >> 20) & 15u) / 40.0f;
        if (life < 0 || life > 20) continue;
        float size = 3.0f * (1.0f - (float)life / 20.0f);
        graphics_draw_solid_quad(d->x + fx * CARD_WIDTH + vx * life, d->y + fy * CARD_HEIGHT + vy * life, size, size, colors[(seed >> 24) % 5u]);
    }
}

void game_draw_ghosts()
{
    for (int i = 0; i < GHOST_MAX; i++)
    {
        struct Ghost *g = &g_ghosts[i];
        if (!g->active) continue;
        float d = (float)g->age / GHOST_FRAMES;
        g_ghost_field = g->field;
        g_ghost_d = d > 1.0f ? 1.0f : d;
        g_ghost_id = g->id;
        const struct DrawObject *draw = NULL;
        switch (g->kind)
        {
            case 0: game_draw_joker(&g->u.joker); draw = &g->u.joker.draw; break;
            case 1: game_draw_card(&g->u.card, NULL); draw = &g->u.card.draw; break;
            default:
                switch (g->u.item.type)
                {
                    case ITEM_TYPE_PLANET: game_draw_planet(&g->u.item.planet); draw = &g->u.item.planet.draw; break;
                    case ITEM_TYPE_TAROT: game_draw_tarot(&g->u.item.tarot); draw = &g->u.item.tarot.draw; break;
                    default: game_draw_spectral(&g->u.item.spectral); draw = &g->u.item.spectral.draw; break;
                }
        }
        g_ghost_field = NULL;
        if (draw) game_draw_ghost_particles(draw, g);
        if (++g->age >= GHOST_FRAMES + 2) g->active = false;
    }
}

void game_draw_shop_singles()
{
    for (int i = 0; i < game_shop_item_total(); i++)
    {
        if (!g_game_state.shop.items[i].available) continue;

        {
            int t = g_game_state.shop.items[i].type;
            struct DrawObject *sd = t == ITEM_TYPE_JOKER ? &g_game_state.shop.items[i].info.joker.draw :
                t == ITEM_TYPE_PLANET ? &g_game_state.shop.items[i].info.planet.draw :
                t == ITEM_TYPE_TAROT ? &g_game_state.shop.items[i].info.tarot.draw :
                &g_game_state.shop.items[i].info.spectral.draw;
            mouse_register(INPUT_FOCUSED_ZONE_SHOP_SINGLES, i, sd->x, sd->y, CARD_WIDTH, CARD_HEIGHT);
        }

        if (g_game_state.shop.items[i].type == ITEM_TYPE_JOKER)
        {
            struct Joker *joker = &(g_game_state.shop.items[i].info.joker);
            game_draw_joker(joker);
            game_draw_price_tag(&joker->draw, game_util_get_joker_buy_price(joker));
        }
        else if (g_game_state.shop.items[i].type == ITEM_TYPE_PLANET)
        {
            struct Planet *planet = &(g_game_state.shop.items[i].info.planet);
            game_draw_planet(planet);
            game_draw_price_tag(&planet->draw, game_util_get_planet_buy_price(planet));
        }
        else if (g_game_state.shop.items[i].type == ITEM_TYPE_TAROT)
        {
            struct Tarot *tarot = &(g_game_state.shop.items[i].info.tarot);
            game_draw_tarot(tarot);
            game_draw_price_tag(&tarot->draw, game_util_get_tarot_buy_price(tarot));
        }
        else if (g_game_state.shop.items[i].type == ITEM_TYPE_SPECTRAL)
        {
            struct Spectral *spectral = &(g_game_state.shop.items[i].info.spectral);
            game_draw_spectral(spectral);
            game_draw_price_tag(&spectral->draw, game_util_get_spectral_buy_price(spectral));
        }
        else if (g_game_state.shop.items[i].type == ITEM_TYPE_CARD)
        {
            struct Card *card = &(g_game_state.shop.items[i].info.card);
            game_draw_card(card, NULL);
            game_draw_price_tag(&card->draw, game_util_get_card_buy_price(card));
        }
    }
}
void game_draw_shop_boosters()
{
    for (int i = 0; i < game_shop_booster_total(); i++)
    {
        if (!g_game_state.shop.boosters[i].available) continue;

        struct BoosterPack *booster = &(g_game_state.shop.boosters[i].booster);
        mouse_register(INPUT_FOCUSED_ZONE_SHOP_BOOSTERS, i, booster->draw.x, booster->draw.y, CARD_WIDTH, CARD_HEIGHT);
        game_draw_booster(booster);
    }
}

void game_draw_shop_selected_single()
{
    if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_SHOP_SINGLES)
    {
        struct DrawObject *draw = NULL;
        switch (g_game_state.shop.items[g_game_state.highlighted_item].type)
        {
            case ITEM_TYPE_JOKER:
                game_draw_joker_hint(&(g_game_state.shop.items[g_game_state.highlighted_item].info.joker));
                draw = &g_game_state.shop.items[g_game_state.highlighted_item].info.joker.draw;
                break;
            case ITEM_TYPE_CARD:
                game_draw_card_hint(&(g_game_state.shop.items[g_game_state.highlighted_item].info.card));
                draw = &g_game_state.shop.items[g_game_state.highlighted_item].info.card.draw;
                break;
            case ITEM_TYPE_PLANET:
                game_draw_planet_hint(&(g_game_state.shop.items[g_game_state.highlighted_item].info.planet));
                draw = &g_game_state.shop.items[g_game_state.highlighted_item].info.planet.draw;
                break;
            case ITEM_TYPE_TAROT:
                game_draw_tarot_hint(&(g_game_state.shop.items[g_game_state.highlighted_item].info.tarot));
                draw = &g_game_state.shop.items[g_game_state.highlighted_item].info.tarot.draw;
                break;
            case ITEM_TYPE_SPECTRAL:
                game_draw_spectral_hint(&(g_game_state.shop.items[g_game_state.highlighted_item].info.spectral));
                draw = &g_game_state.shop.items[g_game_state.highlighted_item].info.spectral.draw;
                break;
            default:
                break;
        }

        game_draw_card_frame(draw);
        game_draw_item_button(draw, GAMEPAD_UI_RIGHT_TRIGGER, "Buy", NULL, COLOR_RED_BUTTON, false);
        if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_PLANET ||
            g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_TAROT ||
            g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_SPECTRAL)
        {
            game_draw_item_button(draw, GAMEPAD_UI_LEFT_TRIGGER, "Buy", "&Use", COLOR_GREEN_BUTTON, true);
        }
    }
}

static void game_draw_voucher_art(const struct DrawObject *draw, int type)
{
    const struct VoucherType *vt = &g_voucher_types[type];
    int col = vt->u, tex = 0;
    if (col >= 7) { col -= 7; tex = 1; }
    float w = CARD_WIDTH * draw->scale, h = CARD_HEIGHT * draw->scale;
    float x = draw->x - (w - CARD_WIDTH) / 2.0f, y = draw->y - (h - CARD_HEIGHT) / 2.0f;
    card_effects_begin(draw, 1.0f);
    graphics_set_texture(tex_vouchers[tex], GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_quad(x, y, w, h, 1 + (TEXTURE_CARD_WIDTH + 2) * col, 1 + (TEXTURE_CARD_HEIGHT + 2) * vt->v, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE);
    graphics_clear_effects();
}

static void game_draw_voucher_hint(const struct DrawObject *draw, int type)
{
    const struct VoucherType *vt = &g_voucher_types[type];
    int lines = 0;
    for (int i = 0; i < HINT_VOUCHER_LENGTH; i++) if (vt->hint_lines[i][0] != '\0') lines++;

    float height = 30.0f + CARD_HINT_LINE_HEIGHT * lines + 10.0f;
    float left = CLAMP(draw->x + CARD_WIDTH / 2.0f - CARD_HINT_WIDTH / 2.0f, 2.0f, SCREEN_WIDTH - CARD_HINT_WIDTH - 2.0f);
    float top = draw->y - height - 4.0f;
    if (top < 2.0f) top = draw->y + CARD_HEIGHT + 4.0f;

    ui_round_rect(left, top, CARD_HINT_WIDTH, height, COLOR_DARK_GREY);
    ui_round_rect(left + 2.0f, top + 18.0f, CARD_HINT_WIDTH - 4.0f, height - 20.0f, COLOR_WHITE);
    graphics_draw_text_center(font_small, vt->name, left + CARD_HINT_WIDTH / 2.0f, top + 10.0f, 1.0f, COLOR_WHITE);
    float y = top + 26.0f;
    for (int i = 0; i < HINT_VOUCHER_LENGTH; i++)
    {
        if (vt->hint_lines[i][0] == '\0') continue;
        graphics_draw_text_formatted_center(font_small, vt->hint_lines[i], NULL, left + CARD_HINT_WIDTH / 2.0f, y, 1.0f, COLOR_BLACK);
        y += CARD_HINT_LINE_HEIGHT;
    }
    g_hint_kind = 5;
    g_hint_item = (void *)(intptr_t)type;
    game_draw_read_button(left, top);
}

void game_draw_shop_voucher()
{
    graphics_draw_solid_quad(110.0f, 182.0f, 114.0f, 80.0f, COLOR_DARK_GREY);
    if (!g_game_state.voucher_available) return;

    struct DrawObject *draw = &g_game_state.voucher_draw;
    mouse_register(INPUT_FOCUSED_ZONE_SHOP_VOUCHER, 0, draw->x, draw->y, CARD_WIDTH, CARD_HEIGHT);
    game_draw_voucher_art(draw, g_game_state.voucher_type);
    game_draw_price_tag(draw, game_util_get_voucher_price());
}

void game_draw_shop_selected_voucher()
{
    if (g_game_state.input_focused_zone != INPUT_FOCUSED_ZONE_SHOP_VOUCHER || !g_game_state.voucher_available) return;
    struct DrawObject *draw = &g_game_state.voucher_draw;
    game_draw_card_frame(draw);
    game_draw_item_button(draw, GAMEPAD_UI_RIGHT_TRIGGER, "Redeem", NULL, COLOR_RED_BUTTON, false);
    game_draw_voucher_hint(draw, g_game_state.voucher_type);
}

void game_draw_shop_selected_booster()
{
    if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_SHOP_BOOSTERS)
    {
        struct DrawObject *draw = &(g_game_state.shop.boosters[g_game_state.highlighted_item].booster.draw);

        game_draw_booster_frame(draw);
        game_draw_item_button(draw, GAMEPAD_UI_RIGHT_TRIGGER, "Open", NULL, COLOR_GREEN_BUTTON, false);
        game_draw_booster_hint(&(g_game_state.shop.boosters[g_game_state.highlighted_item].booster));
    }
}

static void game_draw_slot_outline(float x, float y)
{
    const uint32_t c = 0x38FFFFFF;
    graphics_draw_solid_quad(x, y, CARD_WIDTH, 1.0f, c);
    graphics_draw_solid_quad(x, y + CARD_HEIGHT - 1.0f, CARD_WIDTH, 1.0f, c);
    graphics_draw_solid_quad(x, y + 1.0f, 1.0f, CARD_HEIGHT - 2.0f, c);
    graphics_draw_solid_quad(x + CARD_WIDTH - 1.0f, y + 1.0f, 1.0f, CARD_HEIGHT - 2.0f, c);
}

static void game_draw_empty_slots(float x0, float y, float width, int count, int slots)
{
    for (int k = 0; k < slots - count; k++)
    {
        float x;
        if (count == 0)
        {
            x = game_util_get_item_position(k, slots, x0, width, CARD_WIDTH);
        }
        else
        {
            x = game_util_get_item_position(count - 1, count, x0, width, CARD_WIDTH) + (k + 1) * (CARD_WIDTH + 4.0f);
            if (x > x0 + width - CARD_WIDTH) x = x0 + width - CARD_WIDTH;
        }
        game_draw_slot_outline(x, y);
    }
}

void game_draw_consumables()
{
    game_draw_empty_slots(DRAW_CONSUMABLES_X, DRAW_CONSUMABLES_y, DRAW_CONSUMABLES_WIDTH, g_game_state.consumables.item_count, g_game_state.consumable_slots);

    for (int i = 0; i < g_game_state.consumables.item_count; i++)
    {
        {
            struct DrawObject *cd = g_game_state.consumables.items[i].type == ITEM_TYPE_PLANET ? &g_game_state.consumables.items[i].planet.draw :
                g_game_state.consumables.items[i].type == ITEM_TYPE_TAROT ? &g_game_state.consumables.items[i].tarot.draw :
                &g_game_state.consumables.items[i].spectral.draw;
            mouse_register(INPUT_FOCUSED_ZONE_CONSUMABLES, i, cd->x, cd->y, CARD_WIDTH, CARD_HEIGHT);
        }
        if (i == g_game_state.highlighted_item && g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_CONSUMABLES) continue;
        if (g_game_state.consumables.items[i].type == ITEM_TYPE_PLANET) game_draw_planet(&(g_game_state.consumables.items[i].planet));
        if (g_game_state.consumables.items[i].type == ITEM_TYPE_TAROT) game_draw_tarot(&(g_game_state.consumables.items[i].tarot));
        if (g_game_state.consumables.items[i].type == ITEM_TYPE_SPECTRAL) game_draw_spectral(&(g_game_state.consumables.items[i].spectral));
    }

    char str[24];
    sprintf(str, "%d/%d", g_game_state.consumables.item_count, g_game_state.consumable_slots);
    graphics_draw_text(font_small, str, DRAW_CONSUMABLES_X + 2.0f, DRAW_CONSUMABLES_y + CARD_HEIGHT + 1.0f, 1.0f, COLOR_WHITE);

    if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_CONSUMABLES)
    {
        if (g_game_state.consumables.items[g_game_state.highlighted_item].type == ITEM_TYPE_PLANET)
        {
            struct Planet *selected_planet = &(g_game_state.consumables.items[g_game_state.highlighted_item].planet);
            game_draw_card_frame(&selected_planet->draw);
            game_draw_planet(selected_planet);
            sprintf(str, "$%d", game_util_get_planet_sell_price(selected_planet));
            game_draw_item_button(&selected_planet->draw, GAMEPAD_UI_LEFT_TRIGGER, "Sell", str, COLOR_GREEN_BUTTON, true);
            game_draw_item_button(&selected_planet->draw, GAMEPAD_UI_RIGHT_TRIGGER, "Use", NULL, COLOR_RED_BUTTON, false);
            game_draw_planet_hint(selected_planet);
        }
        else if (g_game_state.consumables.items[g_game_state.highlighted_item].type == ITEM_TYPE_TAROT)
        {
            struct Tarot *selected_tarot = &(g_game_state.consumables.items[g_game_state.highlighted_item].tarot);
            game_draw_card_frame(&selected_tarot->draw);
            game_draw_tarot(selected_tarot);
            sprintf(str, "$%d", game_util_get_tarot_sell_price(selected_tarot));
            game_draw_item_button(&selected_tarot->draw, GAMEPAD_UI_LEFT_TRIGGER, "Sell", str, COLOR_GREEN_BUTTON, true);
            game_draw_item_button(&selected_tarot->draw, GAMEPAD_UI_RIGHT_TRIGGER, "Use", NULL, COLOR_RED_BUTTON, false);
            game_draw_tarot_hint(selected_tarot);
        }
        else if (g_game_state.consumables.items[g_game_state.highlighted_item].type == ITEM_TYPE_SPECTRAL)
        {
            struct Spectral *selected_spectral = &(g_game_state.consumables.items[g_game_state.highlighted_item].spectral);
            game_draw_card_frame(&selected_spectral->draw);
            game_draw_spectral(selected_spectral);
            sprintf(str, "$%d", game_util_get_spectral_sell_price(selected_spectral));
            game_draw_item_button(&selected_spectral->draw, GAMEPAD_UI_LEFT_TRIGGER, "Sell", str, COLOR_GREEN_BUTTON, true);
            game_draw_item_button(&selected_spectral->draw, GAMEPAD_UI_RIGHT_TRIGGER, "Use", NULL, COLOR_RED_BUTTON, false);
            game_draw_spectral_hint(selected_spectral);
        }
    }
}

void game_draw_top_jokers()
{
    game_draw_empty_slots(DRAW_JOKERS_X, DRAW_JOKERS_Y, DRAW_JOKERS_WIDTH, g_game_state.jokers.joker_count, g_game_state.joker_slots + g_game_state.jokers.negative_count);

    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        mouse_register(INPUT_FOCUSED_ZONE_JOKERS, i, g_game_state.jokers.jokers[i].draw.x, g_game_state.jokers.jokers[i].draw.y, CARD_WIDTH, CARD_HEIGHT);
        if (i == g_game_state.highlighted_item && g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_JOKERS) continue;
        game_draw_joker(&g_game_state.jokers.jokers[i]);
    }

    char str[24];
    sprintf(str, "%d/%d", g_game_state.jokers.joker_count, g_game_state.joker_slots + g_game_state.jokers.negative_count);
    graphics_draw_text(font_small, str, DRAW_JOKERS_X + 2.0f, DRAW_JOKERS_Y + CARD_HEIGHT + 1.0f, 1.0f, COLOR_WHITE);

    if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_JOKERS)
    {
        struct Joker *selected_joker = &g_game_state.jokers.jokers[g_game_state.highlighted_item];
        game_draw_card_frame(&selected_joker->draw);
        game_draw_joker(selected_joker);
        sprintf(str, "$%d", game_util_get_joker_sell_price(selected_joker));
        if (!(selected_joker->stickers & STICKER_ETERNAL)) game_draw_item_button(&selected_joker->draw, GAMEPAD_UI_LEFT_TRIGGER, "Sell", str, COLOR_GREEN_BUTTON, true);
        game_draw_joker_hint(&(g_game_state.jokers.jokers[g_game_state.highlighted_item]));
    }
}

void game_draw_ingame_hand()
{
    graphics_set_no_texture();
    graphics_draw_quad(DRAW_HAND_X, game_get_hand_y(), DRAW_HAND_WIDTH, CARD_HEIGHT, 0, 0, 0, 0, COLOR_SHADOW);

    for (int i = 0; i < g_game_state.hand.card_count; i++)
    {
        game_draw_card(g_game_state.hand.cards[i], NULL);
        mouse_register(INPUT_FOCUSED_ZONE_HAND, i, g_game_state.hand.cards[i]->draw.x, g_game_state.hand.cards[i]->draw.y, CARD_WIDTH, CARD_HEIGHT);
    }

    if (g_game_state.show_highlighted_card && g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_HAND)
    {
        if (g_game_state.highlighted_item > -1 && g_game_state.highlighted_item < g_game_state.hand.card_count)
        {
            game_draw_card_hint(g_game_state.hand.cards[g_game_state.highlighted_item]);
        }
    }

    for (int i = 0; i < g_game_state.played_hand.card_count; i++)
    {
        game_draw_card(g_game_state.played_hand.cards[i], NULL);
    }

    // Draw card count
    char str[24];
    sprintf(str, "%d/%d", g_game_state.hand.card_count, game_util_get_hand_size());
    graphics_draw_text(font_small, str, DRAW_HAND_X + 2.0f, game_get_hand_y() + CARD_HEIGHT + 1.0f, 1.0f, COLOR_WHITE);

    // Draw other buttons
    if (game_get_hand_y() == DRAW_HAND_Y)
    {
        graphics_set_no_texture();
        float x = DRAW_HAND_X + (DRAW_HAND_WIDTH / 2.0f) - 40.0f;
        float y = DRAW_HAND_Y + CARD_HEIGHT;
        ui_round_rect(x, y, 80.0f, 30.0f, COLOR_DARK_GREY);
        graphics_draw_text_center(font_small, "Sort Hand", x + 40.0f, y + 7.0f, 1.0f, COLOR_WHITE);
        graphics_set_no_texture();
        if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_SORT_HAND_RANK)
        {
            ui_round_rect(x + 1.0f, y + 13.0f, 37.0f, 16.0f, COLOR_WHITE);
            game_cursor_target(x + 20.0f, y + 13.0f);
        }
        mouse_register(INPUT_FOCUSED_ZONE_SORT_HAND_RANK, 0, x + 3.0f, y + 14.0f, 34.0f, 14.0f);
        mouse_register(INPUT_FOCUSED_ZONE_SORT_HAND_SUIT, 0, x + 43.0f, y + 14.0f, 34.0f, 14.0f);
        ui_round_rect(x + 3.0f, y + 14.0f, 34.0f, 14.0f, 0xFF0097FC);
        graphics_draw_text_center(font_small, "Rank", x + 20.0f, y + 20.0f, 1.0f, COLOR_WHITE);
        graphics_set_no_texture();
        if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_SORT_HAND_SUIT)
        {
            ui_round_rect(x + 41.0f, y + 13.0f, 37.0f, 16.0f, COLOR_WHITE);
            game_cursor_target(x + 60.0f, y + 13.0f);
        }
        ui_round_rect(x + 43.0f, y + 14.0f, 34.0f, 14.0f, 0xFF0097FC);
        graphics_draw_text_center(font_small, "Suit", x + 62.0f, y + 20.0f, 1.0f, COLOR_WHITE);

        // Play Hand
        x = DRAW_HAND_X + (DRAW_HAND_WIDTH / 2.0f) - 120.0f;
        y = DRAW_HAND_Y + CARD_HEIGHT + 2.0f;
        graphics_set_no_texture();
        if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_HAND_PLAY)
        {
            ui_round_rect(x - 2.0f, y - 2.0f, 82.0f, 30.0f, COLOR_WHITE);
            game_cursor_target(x + 39.0f, y - 2.0f);
        }
        mouse_register(INPUT_FOCUSED_ZONE_HAND_PLAY, 0, x, y, 78.0f, 26.0f);
        mouse_register(INPUT_FOCUSED_ZONE_HAND_DISCARD, 0, x + 162.0f, y, 78.0f, 26.0f);
        ui_round_rect(x, y, 78.0f, 26.0f, COLOR_LIGHT_BLUE);
        graphics_draw_text_center(font_small, "Play Hand", x + 48.0f, y + 12.0f, 1.0f, COLOR_WHITE);
        graphics_set_texture(tex_gamepad_ui, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_quad(x + 2.0f, y + 4.0f, 16.0f, 16.0f,
            g_gamepad_ui_text_coords[GAMEPAD_UI_SQUARE].x,
            g_gamepad_ui_text_coords[GAMEPAD_UI_SQUARE].y,
            32, 32, COLOR_WHITE);

        // Discard
        x = DRAW_HAND_X + (DRAW_HAND_WIDTH / 2.0f) + 42.0f;
        graphics_set_no_texture();
        if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_HAND_DISCARD)
        {
            ui_round_rect(x - 2.0f, y - 2.0f, 82.0f, 30.0f, COLOR_WHITE);
            game_cursor_target(x + 39.0f, y - 2.0f);
        }
        bool no_discards = g_game_state.current_discards <= 0;
        ui_round_rect(x, y, 78.0f, 26.0f, no_discards ? 0xFF222665 : COLOR_LIGHT_RED);
        graphics_draw_text_center(font_small, "Discard", x + 30.0f, y + 12.0f, 1.0f, no_discards ? 0xFF8C8C8C : COLOR_WHITE);
        graphics_set_texture(tex_gamepad_ui, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_quad(x + 60.0f, y + 4.0f, 16.0f, 16.0f,
            g_gamepad_ui_text_coords[GAMEPAD_UI_TRIANGLE].x,
            g_gamepad_ui_text_coords[GAMEPAD_UI_TRIANGLE].y,
            32, 32, COLOR_WHITE);
    }
}

void game_draw_booster_hand()
{
    graphics_set_no_texture();
    graphics_draw_quad(DRAW_HAND_X, DRAW_HAND_Y_IN_BOOSTER, DRAW_HAND_WIDTH, CARD_HEIGHT, 0, 0, 0, 0, COLOR_SHADOW);

    for (int i = 0; i < g_game_state.hand.card_count; i++)
    {
        game_draw_card(g_game_state.hand.cards[i], NULL);
        mouse_register(INPUT_FOCUSED_ZONE_HAND, i, g_game_state.hand.cards[i]->draw.x, g_game_state.hand.cards[i]->draw.y, CARD_WIDTH, CARD_HEIGHT);
    }
}

void game_draw_booster_hand_selected_card()
{
    if (g_game_state.show_highlighted_card && g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_HAND)
    {
        if (g_game_state.highlighted_item > -1 && g_game_state.highlighted_item < g_game_state.hand.card_count)
        {
            game_draw_card_hint(g_game_state.hand.cards[g_game_state.highlighted_item]);
        }
    }
}

void game_draw_deck()
{
    char str[24];

    if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_DECK)
    {
        struct DrawObject draw;
        draw.x = DRAW_DECK_X;
        draw.y = DRAW_DECK_Y;
        game_draw_card_frame(&(draw));
    }

    mouse_register(INPUT_FOCUSED_ZONE_DECK, 0, DRAW_DECK_X, DRAW_DECK_Y, CARD_WIDTH, CARD_HEIGHT);
    // Draw deck
    graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_quad(DRAW_DECK_X, DRAW_DECK_Y, CARD_WIDTH, CARD_HEIGHT, 0, 0, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE);
    // Deck size
    sprintf(str, "%d/%d", g_game_state.current_deck.card_count, g_game_state.full_deck.card_count);
    graphics_draw_text_center(font_small, str, DRAW_DECK_X + (CARD_WIDTH / 2.0f), DRAW_DECK_Y + CARD_HEIGHT + 8.0f, 1.0f, COLOR_WHITE);
}

#define DRAW_LEFT_INFO_WIDTH 96

static void game_draw_format_score_value(char *str, size_t size, double value)
{
    if (value < 1000000.0)
    {
        snprintf(str, size, "%.0f", value);
    }
    else
    {
        snprintf(str, size, "%.4g", value);
    }
}

static float game_draw_fit_scale(int font, const char *text, float max_width, float size, float min_scale)
{
    for (float scale = size; scale > min_scale; scale -= 0.25f)
    {
        if (graphics_get_text_width(font, text, scale) <= max_width) return scale;
    }
    return min_scale;
}

static void game_draw_text_fit(int font, const char *text, float x, float y, float max_width, float size, uint32_t color)
{
    graphics_draw_text(font, text, x, y, game_draw_fit_scale(font, text, max_width, size, 0.60f), color);
}

static void game_draw_text_fit_min(int font, const char *text, float x, float y, float max_width, float size, float min_scale, uint32_t color)
{
    graphics_draw_text(font, text, x, y, game_draw_fit_scale(font, text, max_width, size, min_scale), color);
}

static void game_draw_text_fit_center(int font, const char *text, float x, float y, float max_width, float size, uint32_t color)
{
    graphics_draw_text_center(font, text, x, y, game_draw_fit_scale(font, text, max_width, size, 0.60f), color);
}

static void game_draw_text_fit_center_min(int font, const char *text, float x, float y, float max_width, float size, float min_scale, uint32_t color)
{
    graphics_draw_text_center(font, text, x, y, game_draw_fit_scale(font, text, max_width, size, min_scale), color);
}

static uint32_t ui_shade(uint32_t c, float k)
{
    float r = (c & 0xFF) * k, g = ((c >> 8) & 0xFF) * k, b = ((c >> 16) & 0xFF) * k;
    if (r > 255.0f) r = 255.0f;
    if (g > 255.0f) g = 255.0f;
    if (b > 255.0f) b = 255.0f;
    return (c & 0xFF000000) | ((uint32_t)b << 16) | ((uint32_t)g << 8) | (uint32_t)r;
}

static void ui_rounded_quad(float x, float y, float w, float h, uint32_t color)
{
    ui_round_rect(x, y, w, h, color);
}

void game_draw_ui_button(float x, float y, float w, float h, uint32_t color, bool focused)
{
    if (focused)
    {
        ui_rounded_quad(x - 2.0f, y - 2.0f, w + 4.0f, h + 6.0f, COLOR_WHITE);
        game_cursor_target(x + w / 2.0f, y - 2.0f);
    }
    ui_rounded_quad(x, y + 2.0f, w, h, ui_shade(color, 0.6f));
    ui_rounded_quad(x, y, w, h, color);
}

static void ui_button_label(int font, const char *label, float x, float y, float w, float h, float size, uint32_t color)
{
    float cx = x + w * 0.5f, cy = y + h * 0.5f;
    game_draw_text_fit_center_min(font, label, cx, cy + 1.0f, w - 4.0f, size, 0.75f, 0x66000000);
    game_draw_text_fit_center_min(font, label, cx, cy, w - 4.0f, size, 0.75f, color);
}

bool game_draw_should_burn_score()
{
    if (g_debug_info.force_score_flames && g_game_state.stage == GAME_STAGE_INGAME)
    {
        return true;
    }

    if (g_game_state.stage != GAME_STAGE_INGAME ||
        g_game_state.sub_stage != GAME_SUBSTAGE_INGAME_PICK_HAND ||
        g_game_state.current_poker_hand == GAME_POKER_HAND_NONE)
    {
        return false;
    }

    double hand_score = g_game_state.current_base_chips * g_game_state.current_base_mult;
    return hand_score > 0.0 && hand_score >= game_get_current_blind_score();
}

float game_draw_get_score_flame_intensity()
{
    if (!game_draw_should_burn_score()) return 0.0f;

    if (g_debug_info.force_score_flames)
    {
        return 1.5f + (float)((g_time / 16) % 4);
    }

    double hand_score = g_game_state.current_base_chips * g_game_state.current_base_mult;
    float intensity = (float)(log(hand_score) / log(5.0) - 2.0);
    return CLAMP(intensity, 0.35f, 10.0f);
}

#define FLAME_CELLS 24
#define FLAME_TAB   4096

struct FlameState
{
    float timer, real_intensity, vel;
    unsigned frame;
    bool ready;
    uint32_t cell[FLAME_CELLS * FLAME_CELLS];
};

static float g_flame_sin[FLAME_TAB];
static bool g_flame_tab_ready = false;
static struct FlameState g_flames[2];

static inline float flame_sin(float x)
{
    return g_flame_sin[(int)(x * (FLAME_TAB / 6.28318530718f)) & (FLAME_TAB - 1)];
}

static inline float flame_cos(float x)
{
    return flame_sin(x + 1.57079632679f);
}

static void game_draw_flame_compute(struct FlameState *f, float id, uint32_t col1, uint32_t col2)
{
    float c1[3] = { (col1 & 0xFF) / 255.0f, ((col1 >> 8) & 0xFF) / 255.0f, ((col1 >> 16) & 0xFF) / 255.0f };
    float c2[3] = { (col2 & 0xFF) / 255.0f, ((col2 >> 8) & 0xFF) / 255.0f, ((col2 >> 16) & 0xFF) / 255.0f };

    float intensity = f->real_intensity > 10.0f ? 10.0f : f->real_intensity;
    float time = f->timer;
    float up_y = fmodf(4.0f * time, 10000.0f) - 5000.0f + fmodf(1.781f * id, 1000.0f);
    float scale_fac = 7.5f + 3.0f / (2.0f + 2.0f * intensity);
    float speed = fmodf(20.781f * id, 100.0f) + flame_sin(time + id) * flame_cos(time * 0.151f + id);
    float damp = 2.0f / (2.0f + intensity * 0.2f);
    float top_k = 2.0f - 0.3f * intensity;
    if (top_k < 0.0f) top_k = 0.0f;
    float core_r = intensity * 0.5f < 0.1f ? intensity * 0.5f : 0.1f;
    float core_k = intensity * 10.0f < 8.5f ? intensity * 10.0f : 8.5f;

    for (int y = 0; y < FLAME_CELLS; y++)
    {
        for (int x = 0; x < FLAME_CELLS; x++)
        {
            float ux = ((x + 0.5f) / FLAME_CELLS) - 0.5f;
            float uy = ((y + 0.5f) / FLAME_CELLS) - 0.5f;
            float wob = 0.01f * flame_sin(-1.123f * ux + 0.2f * time) * flame_cos(5.3332f * uy + time * 0.931f);
            float cx = ux + ux * wob, cy = uy + uy * wob;

            float svx = cx * scale_fac, svy = cy * scale_fac + up_y;
            float s2x = 0.0f, s2y = 0.0f;
            for (int i = 0; i < 5; i++)
            {
                float len = sqrtf(svx * svx + svy * svy);
                float k = 0.3f * (flame_cos(len * 0.411f) + 0.3344f * flame_sin(len) - 0.23f * flame_cos(len));
                float nx = s2x + svx + 0.05f * s2y + k;
                float ny = s2y + svy + 0.05f * s2x + k;
                s2x = nx;
                s2y = ny;
                svx += 0.5f * flame_cos(flame_cos(s2y) + speed * 0.0812f) * flame_sin(3.22f + s2x - speed * 0.1531f);
                svy += 0.5f * flame_sin(-s2x * 1.21222f + 0.113785f * speed) * flame_cos(s2y * 0.91213f - 0.13582f * speed);
            }

            float dx = svx / scale_fac * 5.0f, dy = (svy - up_y) / scale_fac * 5.0f;
            float smoke = (sqrtf(dx * dx + dy * dy) + 0.1f * (sqrtf(cx * cx + cy * cy) - 0.5f)) * damp;
            if (smoke < 0.0f) smoke = 0.0f;
            float t = cy - 0.5f;
            smoke += top_k * (2.0f * t * t);
            if (fabsf(ux) > 0.4f) smoke += 10.0f * (fabsf(ux) - 0.4f);
            float lx = ux * 0.19f, ly = uy - 0.1f;
            float ll = sqrtf(lx * lx + ly * ly);
            if (ll < core_r && smoke > 1.0f) smoke += core_k * (ll - 0.1f);

            uint32_t *out = &f->cell[y * FLAME_CELLS + x];
            if (smoke > 1.0f) { *out = 0; continue; }

            uint32_t packed = 0xFF000000;
            for (int k = 0; k < 3; k++)
            {
                float v = c1[k];
                if (uy < 0.12f)
                {
                    float d = 0.12f - uy;
                    v = v * (1.0f - 0.5f * d) + 2.5f * d * c2[k];
                    v += v * (-2.0f + 0.5f * intensity * smoke) * d;
                }
                v = v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
                packed |= (uint32_t)(v * 255.0f) << (8 * k);
            }
            *out = packed;
        }
    }
}

void game_draw_score_flames(float x, float y, float w, float h, uint32_t colour_1, uint32_t colour_2)
{
    if (!g_flame_tab_ready)
    {
        for (int i = 0; i < FLAME_TAB; i++) g_flame_sin[i] = sinf(i * (6.28318530718f / FLAME_TAB));
        g_flame_tab_ready = true;
    }

    int slot = x < 30.0f ? 0 : 1;
    struct FlameState *f = &g_flames[slot];
    float target = game_draw_get_score_flame_intensity();

    const float dt = 1.0f / 60.0f;
    float e = expf(-0.4f * dt);
    if (f->vel < 0.0f) f->vel *= (1.0f - 10.0f * dt);
    f->vel = (1.0f - e) * (target - f->real_intensity) * dt * 25.0f + e * f->vel;
    f->real_intensity += f->vel;
    if (f->real_intensity < 0.0f) f->real_intensity = 0.0f;
    f->timer += dt * (1.0f + target * 0.2f);

    if (f->real_intensity < 0.1f)
    {
        f->ready = false;
        return;
    }
    if (!f->ready || (f->frame++ & 1) == 0)
    {
        game_draw_flame_compute(f, slot == 0 ? 5.0f : 9.0f, colour_1, colour_2);
        f->ready = true;
    }

    float size = w * 1.7f;
    float cell = size / FLAME_CELLS;
    float ox = x + w * 0.5f - size * 0.5f;
    float oy = y + h - size;

    graphics_set_no_texture();
    for (int cy = 0; cy < FLAME_CELLS; cy++)
    {
        for (int cx = 0; cx < FLAME_CELLS; cx++)
        {
            uint32_t c = f->cell[cy * FLAME_CELLS + cx];
            if (c) graphics_draw_solid_quad(ox + cx * cell, oy + cy * cell, cell + 0.5f, cell + 0.5f, c);
        }
    }
}

static void game_draw_blind_tag_icon(int tag_type, float x, float y, float size, uint32_t color);

static float ui_spring(float age)
{
    static const float table[14] = { 0.0f, 0.330f, 0.694f, 0.953f, 1.081f, 1.110f, 1.086f, 1.048f, 1.015f, 0.996f, 0.989f, 0.990f, 0.993f, 1.0f };
    float n = age * 0.5f;
    if (n >= 13.0f) return 1.0f;
    int i = (int)n;
    return table[i] + (table[i + 1] - table[i]) * (n - (float)i);
}

static int g_shop_age = 100, g_shop_sub = -1, g_shop_seen = -10;
int g_shop_exit = 0;

static float shop_panel_dy()
{
    if (g_shop_exit)
    {
        float p = (float)g_shop_exit / SHOP_EXIT_FRAMES;
        return 300.0f * p * p;
    }
    return 300.0f * (1.0f - ui_spring((float)g_shop_age));
}

static float shop_sign_dy()
{
    if (g_shop_exit)
    {
        float p = (float)g_shop_exit / SHOP_EXIT_FRAMES;
        return -350.0f * p * p;
    }
    return -350.0f * (1.0f - ui_spring((float)g_shop_age));
}

void game_draw_left_info()
{
    static int shop_anim = 0;
    char str[24];
    float score_flame_intensity = game_draw_get_score_flame_intensity();
    audio_set_score_flame_intensity(score_flame_intensity);

    graphics_set_no_texture();
    graphics_draw_quad(2, -graphics_get_bar_height(), DRAW_LEFT_INFO_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 0, 0, 0, 0, COLOR_DARK_GREY);

    int y = 10.0f;

    switch (g_game_state.stage)
    {
        case GAME_STAGE_BLINDS:
        {
            graphics_draw_text(font_big, "Choose your", 6, y, 1.0f, COLOR_WHITE);
            y += 16;
            graphics_draw_text(font_big, "next Blind", 6, y, 1.0f, COLOR_WHITE);
            y += 28;
            break;
        }
        case GAME_STAGE_INGAME:
        {
            int blind_row = 0;
            if (g_game_state.blind == GAME_BLIND_SMALL) blind_row = 0;
            else if (g_game_state.blind == GAME_BLIND_LARGE) blind_row = 1;
            else if (g_game_state.blind == GAME_BLIND_BOSS) {
                if (g_game_state.boss_blind_type >= 0 && g_game_state.boss_blind_type < BOSS_BLIND_COUNT) {
                    blind_row = g_boss_blind_tex_rows[g_game_state.boss_blind_type];
                } else {
                    blind_row = g_boss_blind_tex_rows[0];
                }
            }
            int frame = (g_game_counter / 4) % 21;
            graphics_set_texture(tex_blind_chips[frame/15][blind_row/15], GRAPHICS_TEXTURE_FILTER_NEAREST);
            graphics_draw_quad((DRAW_LEFT_INFO_WIDTH / 2.0f) - 17.0f + 2.0f, y, 34, 34, (frame % 15) * 34, (blind_row % 15) * 34, 34, 34, COLOR_WHITE);
            graphics_set_no_texture();
            y += 38;

            switch (g_game_state.blind)
            {
                case GAME_BLIND_SMALL:
                case GAME_BLIND_LARGE:
                case GAME_BLIND_BOSS:
                    game_draw_text_fit_min(font_big, game_util_get_blind_name(g_game_state.blind), 6, y, DRAW_LEFT_INFO_WIDTH - 10.0f, 1.0f, 0.85f, COLOR_WHITE);
                    break;
            }
            y += 12;
            graphics_draw_text(font_small, "Score at least", 6, y, 1.0f, COLOR_WHITE);
            y += 8;
            graphics_set_texture(tex_ui_assets, GRAPHICS_TEXTURE_FILTER_NEAREST);
            graphics_draw_quad(6, y - 1, 10, 10, g_ui_assets_tex_coords[UI_ASSETS_CHIP].x, g_ui_assets_tex_coords[UI_ASSETS_CHIP].y, 18, 18, COLOR_WHITE);
            game_draw_format_score_value(str, sizeof(str), game_get_current_blind_score());
            game_draw_text_fit(font_small, str, 18, y, DRAW_LEFT_INFO_WIDTH - 22.0f, 1.0f, COLOR_LIGHT_RED);
            y += 20;

            break;
        }
        case GAME_STAGE_SHOP:
        {
            if (g_game_counter % 10 == 0) shop_anim++;
            if (shop_anim > 3) shop_anim = 0;

            graphics_set_texture(tex_shop, GRAPHICS_TEXTURE_FILTER_LINEAR);
            graphics_set_shift(0.0f, shop_sign_dy());
            graphics_draw_quad(4.0f, y - 8.0f, DRAW_LEFT_INFO_WIDTH - 4.0f, 50.0f, 113 * shop_anim, 0, 113, 57, COLOR_WHITE);
            graphics_set_shift(0.0f, 0.0f);
            y += 44;
            break;
        }
        default:
        {
            y += 44;
            break;
        }
    }

    graphics_set_no_texture();
    graphics_draw_quad(4, y - 2, DRAW_LEFT_INFO_WIDTH - 4, 30, 0, 0, 0, 0, COLOR_DARK_GREY_2);

    graphics_draw_text(font_big, "Round Score", 6, y, 1.0f, COLOR_WHITE);

    y += 12;
    graphics_set_no_texture();
    graphics_draw_quad(6, y, 88, 12, 0, 0, 0, 0, COLOR_DARK_GREY);
    y += 2;
    sprintf(str, "%g", g_game_state.score);
    graphics_draw_text_center(font_big, str, 2.0f + (DRAW_LEFT_INFO_WIDTH / 2.0f), y + 4, 1.0f, COLOR_WHITE);


    y += 22;

    graphics_set_no_texture();
    graphics_draw_quad(4, y - 2, DRAW_LEFT_INFO_WIDTH - 4, 36, 0, 0, 0, 0, COLOR_DARK_GREY_2);
    // Draw poker hand
    graphics_draw_text_center(font_small, g_poker_hand_names[g_game_state.current_poker_hand], DRAW_LEFT_INFO_WIDTH / 2.0f, y + 4.0f, 1.0f, COLOR_WHITE);
    // Draw poker hand level
    y += 10;
    if (g_game_state.current_poker_hand != GAME_POKER_HAND_NONE)
    {
        sprintf(str, T("Level %d"), g_game_state.poker_hand_level[g_game_state.current_poker_hand]);
        graphics_draw_text_center(font_small, str, DRAW_LEFT_INFO_WIDTH / 2.0f, y + 4.0f, 1.0f, COLOR_WHITE);
    }

    y += 10;
    graphics_set_no_texture();
    if (game_draw_should_burn_score())
    {
        int chip_dx = ((g_time * 3) % 5) - 2;
        int chip_dy = ((g_time * 5) % 5) - 2;
        int mult_dx = ((g_time * 7) % 5) - 2;
        int mult_dy = ((g_time * 11) % 5) - 2;
        game_draw_score_flames(6.0f, (float)y, 38.0f, 12.0f, 0xDDEF8700, 0xFF49B3EF);
        game_draw_score_flames(56.0f, (float)y, 38.0f, 12.0f, 0xDD4040FF, 0xFF008FFF);
        graphics_draw_quad(6 + chip_dx, y + chip_dy, 38, 12, 0, 0, 0, 0, COLOR_LIGHT_BLUE);
        graphics_draw_quad(56 + mult_dx, y + mult_dy, 38, 12, 0, 0, 0, 0, COLOR_LIGHT_RED);
    }
    else
    {
        graphics_draw_quad(6, y, 38, 12, 0, 0, 0, 0, COLOR_LIGHT_BLUE);
        graphics_draw_quad(56, y, 38, 12, 0, 0, 0, 0, COLOR_LIGHT_RED);
    }

    y += 2;
    game_draw_format_score_value(str, sizeof(str), g_game_state.current_base_chips);
    graphics_draw_text_center(font_small, str, DRAW_LEFT_INFO_WIDTH / 4.0f, y + 4.0f, 1.0f, COLOR_WHITE);
    sprintf(str, "x");
    graphics_draw_text(font_small, str, 47, y, 1.0f, 0xFF8888FF);
    game_draw_format_score_value(str, sizeof(str), g_game_state.current_base_mult);
    graphics_draw_text_center(font_small, str, 2.0f + 3.0f * (DRAW_LEFT_INFO_WIDTH / 4.0f), y + 4.0f, 1.0f, COLOR_WHITE);

    y += 22;
    graphics_set_no_texture();
    graphics_draw_quad(4, y - 4, DRAW_LEFT_INFO_WIDTH - 4, 32, 0, 0, 0, 0, COLOR_DARK_GREY_2);

    game_draw_text_fit_center(font_small, "Hands", 2.0f + DRAW_LEFT_INFO_WIDTH / 4.0f, y + 4, 42.0f, 1.0f, COLOR_WHITE);
    game_draw_text_fit_center_min(font_small, "Discards", 3.0f * (DRAW_LEFT_INFO_WIDTH / 4.0f), y + 4, 46.0f, 1.0f, 0.90f, COLOR_WHITE);
    y += 15;
    graphics_set_no_texture();
    graphics_draw_quad(8, y - 2, (DRAW_LEFT_INFO_WIDTH / 2.0f) - 8, 11, 0, 0, 0, 0, COLOR_DARK_GREY);
    graphics_draw_quad((DRAW_LEFT_INFO_WIDTH / 2.0f) + 4, y - 2, (DRAW_LEFT_INFO_WIDTH / 2.0f) - 8, 11, 0, 0, 0, 0, COLOR_DARK_GREY);

    sprintf(str, "%d", g_game_state.current_hands);
    graphics_draw_text_center(font_small, str, 2.0f + DRAW_LEFT_INFO_WIDTH / 4.0f, y + 4, 1.0f, COLOR_TEXT_BLUE);
    sprintf(str, "%d", g_game_state.current_discards);
    graphics_draw_text_center(font_small, str, 3.0f * (DRAW_LEFT_INFO_WIDTH / 4.0f), y + 4, 1.0f, COLOR_LIGHT_RED);

    y += 21;
    graphics_set_no_texture();
    graphics_draw_quad(4, y - 6, DRAW_LEFT_INFO_WIDTH - 4, 19, 0, 0, 0, 0, COLOR_DARK_GREY_2);
    graphics_draw_quad(8, y - 2, DRAW_LEFT_INFO_WIDTH - 12, 11, 0, 0, 0, 0, COLOR_DARK_GREY);

    sprintf(str, "$%d", g_game_state.wealth);
    graphics_draw_text_center(font_big, str, DRAW_LEFT_INFO_WIDTH / 2, y + 4.0f, 1.0f, COLOR_TEXT_YELLOW);

    y += 20;
    graphics_set_no_texture();
    graphics_draw_quad(4, y - 4, DRAW_LEFT_INFO_WIDTH - 4, 32, 0, 0, 0, 0, COLOR_DARK_GREY_2);

    graphics_draw_text_center(font_small, "Ante", 2.0f + DRAW_LEFT_INFO_WIDTH / 4.0f, y + 4, 1.0f, COLOR_WHITE);
    graphics_draw_text_center(font_small, "Round", 3.0f * (DRAW_LEFT_INFO_WIDTH / 4.0f), y + 4, 1.0f, COLOR_WHITE);
    y += 15;
    graphics_set_no_texture();
    graphics_draw_quad(8, y - 2, (DRAW_LEFT_INFO_WIDTH / 2.0f) - 8, 11, 0, 0, 0, 0, COLOR_DARK_GREY);
    graphics_draw_quad((DRAW_LEFT_INFO_WIDTH / 2.0f) + 4, y - 2, (DRAW_LEFT_INFO_WIDTH / 2.0f) - 8, 11, 0, 0, 0, 0, COLOR_DARK_GREY);

    sprintf(str, "#5%d#-/8", g_game_state.ante);
    graphics_draw_text_formatted_center(font_small, str, NULL, 2.0f + DRAW_LEFT_INFO_WIDTH / 4.0f, y + 4, 1.0f, COLOR_WHITE);
    sprintf(str, "%d", g_game_state.round);
    graphics_draw_text_center(font_small, str, 3.0f * (DRAW_LEFT_INFO_WIDTH / 4.0f), y + 4, 1.0f, COLOR_TEXT_ORANGE);

    y += 15;
    {
        bool focus = g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_RUN_INFO;
        float bw = (DRAW_LEFT_INFO_WIDTH - 14.0f) / 2.0f;
        float bx1 = 6.0f, bx2 = 8.0f + bw;
        mouse_register(INPUT_FOCUSED_ZONE_RUN_INFO, 0, bx1, (float)y, bw, 18.0f);
        mouse_register(INPUT_FOCUSED_ZONE_RUN_INFO, 1, bx2, (float)y, bw, 18.0f);
        game_draw_ui_button(bx1, (float)y, bw, 18.0f, UI_RED, focus && g_left_button == 0);
        game_draw_ui_button(bx2, (float)y, bw, 18.0f, UI_ORANGE, focus && g_left_button == 1);
        game_draw_text_fit_center(font_small, "Run", bx1 + bw / 2.0f, y + 5.0f, bw - 2.0f, 0.9f, COLOR_WHITE);
        game_draw_text_fit_center(font_small, "Info", bx1 + bw / 2.0f, y + 13.0f, bw - 2.0f, 0.9f, COLOR_WHITE);
        game_draw_text_fit_center(font_small, "Options", bx2 + bw / 2.0f, y + 9.0f, bw - 2.0f, 0.9f, COLOR_WHITE);
    }

    for (int i = 0; i < g_game_state.active_tag_count; i++)
    {
        float tag_y = y + 23.0f + (i / 5) * 18.0f;
        if (tag_y + 16.0f > SCREEN_HEIGHT) break;
        game_draw_blind_tag_icon(g_game_state.active_tags[i], 6.0f + (i % 5) * 18.0f, tag_y, 16.0f, COLOR_WHITE);
    }
}

static int g_co_show[3], g_co_hop[3], g_co_age[4] = { -1, -1, -1, -1 }, g_co_btn_age = -1;
static int g_co_target;

void game_cash_out_anim_reset()
{
    for (int i = 0; i < 3; i++) g_co_show[i] = 0, g_co_hop[i] = 99;
    for (int i = 0; i < 4; i++) g_co_age[i] = -1;
    g_co_btn_age = -1;
    g_co_target = 0;
}

static float co_ease_out(float t)
{
    t = CLAMP(t, 0.0f, 1.0f);
    return 1.0f - (1.0f - t) * (1.0f - t);
}

static float co_ease_back(float t)
{
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    const float c1 = 1.4f, u = t - 1.0f;
    return 1.0f + (c1 + 1.0f) * u * u * u + c1 * u * u;
}

static uint32_t co_fade(uint32_t c, float a)
{
    return (c & 0x00FFFFFF) | ((uint32_t)((float)(c >> 24) * CLAMP(a, 0.0f, 1.0f)) << 24);
}

static float co_hop(int row)
{
    return g_co_hop[row] < 6 ? 3.0f * (1.0f - g_co_hop[row] / 6.0f) : 0.0f;
}

void game_draw_cash_out_panel()
{
    char str[32];

    for (int i = 0; i < 4; i++) if (g_co_age[i] >= 0 && g_co_age[i] < 255) g_co_age[i]++;
    for (int i = 0; i < 3; i++) if (g_co_hop[i] < 99) g_co_hop[i]++;
    if (g_co_btn_age >= 0 && g_co_btn_age < 255) g_co_btn_age++;
    if (g_game_state.cash_out_done && g_co_btn_age < 0) g_co_btn_age = 0;
    if (g_game_state.cash_out_jokers > 0 && g_co_age[3] < 0) g_co_age[3] = 0;

    const float x = 140.0f;
    float t = ((float)SCREEN_HEIGHT - g_game_state.cash_out_panel_y) / (float)(SCREEN_HEIGHT - 100);
    float top = (float)SCREEN_HEIGHT - (float)(SCREEN_HEIGHT - 100) * co_ease_back(t);
    float h = (float)(SCREEN_HEIGHT - 100) + 40.0f;

    ui_rounded_quad(x - 2.0f, top - 2.0f, 254.0f, h + 4.0f, UI_FRAME);
    ui_rounded_quad(x, top, 250.0f, h, COLOR_DARK_GREY);

    if (g_co_btn_age >= 0)
    {
        float tb = g_co_btn_age / 14.0f;
        float k = 0.5f + 0.5f * co_ease_back(tb);
        sprintf(str, T("Cash Out: $%d"), g_game_state.cash_out_value);
        float sw = graphics_get_text_width(font_big, str, 1.0f);
        float cx = x + 125.0f, cy = top + 16.0f;
        graphics_draw_solid_quad(cx - (sw + 12.0f) * k / 2.0f, cy - 10.0f * k, (sw + 12.0f) * k, 20.0f * k, COLOR_WHITE);
        graphics_draw_solid_quad(cx - (sw + 8.0f) * k / 2.0f, cy - 8.0f * k, (sw + 8.0f) * k, 16.0f * k, COLOR_TEXT_ORANGE);
        graphics_draw_text_center(font_big, str, cx, cy, 1.0f, co_fade(COLOR_WHITE, co_ease_out(tb * 1.5f)));
    }

    float y = top + 36.0f;
    if (g_co_age[0] >= 0)
    {
        float a = co_ease_out(g_co_age[0] / 10.0f), ox = -30.0f * (1.0f - a);
        graphics_draw_text(font_small, game_util_get_blind_name(g_game_state.blind), x + 4 + ox, y, 1.0f, co_fade(COLOR_WHITE, a));
        if (g_co_show[0] > 0)
        {
            sprintf(str, "$%d", g_co_show[0]);
            graphics_draw_text(font_small, str, x + 200 + ox, y - co_hop(0), 1.0f, co_fade(COLOR_SCORE_NUMBER_TEXT_MONEY, a));
        }
        y += BLIND_CHIP_HEIGHT;
        graphics_draw_text(font_small, "........................................", x + 4 + ox, y, 1.0f, co_fade(COLOR_WHITE, a));
        y += 16;
    }
    if (g_co_age[1] >= 0)
    {
        float a = co_ease_out(g_co_age[1] / 10.0f), ox = -30.0f * (1.0f - a);
        sprintf(str, "%d", g_game_state.cash_out_hands);
        graphics_draw_text(font_big, str, x + 4 + ox, y, 1.0f, co_fade(COLOR_TEXT_BLUE, a));
        graphics_draw_text(font_small, "Remaining hands ($1 each)", x + 4 + 16 + ox, y, 1.0f, co_fade(COLOR_WHITE, a));
        if (g_co_show[1] > 0)
        {
            sprintf(str, "$%d", g_co_show[1]);
            graphics_draw_text(font_small, str, x + 200 + ox, y - co_hop(1), 1.0f, co_fade(COLOR_SCORE_NUMBER_TEXT_MONEY, a));
        }
        y += 16;
    }
    if (g_co_age[2] >= 0)
    {
        float a = co_ease_out(g_co_age[2] / 10.0f), ox = -30.0f * (1.0f - a);
        sprintf(str, "%d", g_game_state.cash_out_interest);
        graphics_draw_text(font_big, str, x + 4 + ox, y, 1.0f, co_fade(COLOR_SCORE_NUMBER_TEXT_MONEY, a));
        graphics_draw_text(font_small, g_game_state.deck_type == DECK_TYPE_GREEN ? "Discards" : "Interest", x + 4 + 16 + ox, y, 1.0f, co_fade(COLOR_WHITE, a));
        if (g_co_show[2] > 0)
        {
            sprintf(str, "$%d", g_co_show[2]);
            graphics_draw_text(font_small, str, x + 200 + ox, y - co_hop(2), 1.0f, co_fade(COLOR_SCORE_NUMBER_TEXT_MONEY, a));
        }
        y += 16;
    }
    if (g_co_age[3] >= 0 && g_game_state.cash_out_jokers > 0)
    {
        float a = co_ease_out(g_co_age[3] / 10.0f), ox = -30.0f * (1.0f - a);
        graphics_draw_text(font_small, "Jokers", x + 4 + ox, y, 1.0f, co_fade(COLOR_WHITE, a));
        sprintf(str, "$%d", g_game_state.cash_out_jokers);
        graphics_draw_text(font_small, str, x + 200 + ox, y, 1.0f, co_fade(COLOR_SCORE_NUMBER_TEXT_MONEY, a));
    }
}

void game_draw_booster_items()
{
    graphics_set_no_texture();
    graphics_draw_quad(DRAW_BOOSTER_ITEMS_X, DRAW_BOOSTER_ITEMS_Y, DRAW_BOOSTER_ITEMS_WIDTH, CARD_HEIGHT, 0, 0, 0, 0, COLOR_SHADOW);

    for (int i = 0; i < g_game_state.shop.booster_total_items; i++)
    {
        if (g_game_state.shop.booster_items[i].available)
        {
            {
                int t = g_game_state.shop.booster_items[i].type;
                struct DrawObject *bd = t == ITEM_TYPE_CARD ? &g_game_state.shop.booster_items[i].info.card.draw :
                    t == ITEM_TYPE_JOKER ? &g_game_state.shop.booster_items[i].info.joker.draw :
                    t == ITEM_TYPE_PLANET ? &g_game_state.shop.booster_items[i].info.planet.draw :
                    t == ITEM_TYPE_TAROT ? &g_game_state.shop.booster_items[i].info.tarot.draw :
                    &g_game_state.shop.booster_items[i].info.spectral.draw;
                mouse_register(INPUT_FOCUSED_ZONE_BOOSTER_ITEMS, i, bd->x, bd->y, CARD_WIDTH, CARD_HEIGHT);
            }
            switch (g_game_state.shop.booster_items[i].type)
            {
                case ITEM_TYPE_CARD:
                    game_draw_card(&(g_game_state.shop.booster_items[i].info.card), NULL);
                    break;
                case ITEM_TYPE_JOKER:
                    game_draw_joker(&(g_game_state.shop.booster_items[i].info.joker));
                    break;
                case ITEM_TYPE_PLANET:
                    game_draw_planet(&(g_game_state.shop.booster_items[i].info.planet));
                    break;
                case ITEM_TYPE_TAROT:
                    game_draw_tarot(&(g_game_state.shop.booster_items[i].info.tarot));
                    break;
                case ITEM_TYPE_SPECTRAL:
                    game_draw_spectral(&(g_game_state.shop.booster_items[i].info.spectral));
                    break;
            }
        }
    }

    if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_BOOSTER_ITEMS)
    {
        if (g_game_state.highlighted_item > -1 && g_game_state.highlighted_item < g_game_state.shop.booster_total_items)
        {
            struct DrawObject *draw = &(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.card.draw);
            game_draw_card_frame(draw);
            game_draw_item_button(draw, GAMEPAD_UI_RIGHT_TRIGGER, "Select", NULL, COLOR_RED_BUTTON, false);
            switch(g_game_state.shop.booster_items[g_game_state.highlighted_item].type)
            {
                case ITEM_TYPE_CARD:
                    game_draw_card_hint(&(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.card));
                    break;
                case ITEM_TYPE_JOKER:
                    game_draw_joker_hint(&(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.joker));
                    break;
                case ITEM_TYPE_PLANET:
                    game_draw_planet_hint(&(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.planet));
                    break;
                case ITEM_TYPE_TAROT:
                    game_draw_tarot_hint(&(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.tarot));
                    break;
                case ITEM_TYPE_SPECTRAL:
                    game_draw_spectral_hint(&(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.spectral));
                    break;
            }
        }
    }
}

void game_draw_shop()
{
    if (g_time - g_shop_seen > 1 || g_game_state.sub_stage != g_shop_sub) g_shop_age = 0;
    else if (g_shop_age < 100) g_shop_age++;
    g_shop_seen = g_time;
    g_shop_sub = g_game_state.sub_stage;

    game_draw_left_info();

    game_draw_deck();

    switch (g_game_state.sub_stage)
    {
        case GAME_SUBSTAGE_SHOP_MAIN:
        {
            float x = 106.0f;
            float y = 90.0f;
            graphics_set_shift(0.0f, shop_panel_dy());

            graphics_draw_solid_quad(x, y, 300.0f, SCREEN_HEIGHT - y - 2.0f, COLOR_DARK_GREY_2);

            // Buttons
            bool can_reroll = game_util_can_buy((float)game_util_get_reroll_cost());
            uint32_t reroll_color = can_reroll ? COLOR_GREEN_BUTTON : 0xFF666666;
            if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND)
            {
                ui_round_rect(x + 2.0f, y + 2.0f, 84.0f, 36.0f, COLOR_WHITE);
                game_cursor_target(x + 44.0f, y + 2.0f);
            }
            mouse_register(INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND, 0, x + 4.0f, y + 4.0f, 80.0f, 32.0f);
            mouse_register(INPUT_FOCUSED_ZONE_SHOP_REROLL, 0, x + 4.0f, y + 42.0f, 80.0f, 32.0f);
            ui_round_rect(x + 4.0f, y + 7.0f, 80.0f, 32.0f, 0x66000000);
            ui_round_rect(x + 4.0f, y + 4.0f, 80.0f, 32.0f, COLOR_RED_BUTTON);
            graphics_draw_text_center(font_small, "Next", x + 44.0f, y + 15.0f, 1.0f, COLOR_WHITE);
            graphics_draw_text_center(font_small, "Round", x + 44.0f, y + 26.0f, 1.0f, COLOR_WHITE);

            if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_SHOP_REROLL)
            {
                ui_round_rect(x + 2.0f, y + 40.0f, 84.0f, 36.0f, COLOR_WHITE);
                game_cursor_target(x + 44.0f, y + 40.0f);
            }
            ui_round_rect(x + 4.0f, y + 45.0f, 80.0f, 32.0f, 0x66000000);
            ui_round_rect(x + 4.0f, y + 42.0f, 80.0f, 32.0f, reroll_color);
            graphics_draw_text_center(font_small, "Reroll", x + 44.0f, y + 51.0f, 1.0f, COLOR_WHITE);
            char str[16];
            sprintf(str, "$%d", game_util_get_reroll_cost());
            graphics_draw_text_center(font_big, str, x + 44.0f, y + 64.0f, 1.0f, COLOR_WHITE);

            // Singles
            graphics_draw_solid_quad(x + 92.0f, y + 4.0f, 200.0f, 80.0f, COLOR_DARK_GREY);
            game_draw_shop_singles();

            // Boosters
            graphics_draw_solid_quad(x + 122.0f, y + 92.0f, 170.0f, 80.0f, COLOR_DARK_GREY);
            game_draw_shop_boosters();
            game_draw_shop_voucher();

            game_draw_shop_selected_single();

            game_draw_shop_selected_booster();
            game_draw_shop_selected_voucher();

            graphics_set_shift(0.0f, 0.0f);
            break;
        }
        case GAME_SUBSTAGE_SHOP_BOOSTER_HAND:
        {
            game_draw_booster_hand();
        }
        case GAME_SUBSTAGE_SHOP_BOOSTER_NO_HAND:
        {
            graphics_draw_solid_quad(DRAW_BOOSTER_ITEMS_X + (DRAW_BOOSTER_ITEMS_WIDTH / 2.0f) - 50.0f, DRAW_BOOSTER_ITEMS_Y + CARD_HEIGHT, 100.0f, 30.0f, COLOR_DARK_GREY_2);
            graphics_draw_text_center(font_big, g_game_state.shop.opened_booster.size == BOOSTER_PACK_SIZE_MEGA ? "Choose 2" : "Choose 1",
                DRAW_BOOSTER_ITEMS_X + (DRAW_BOOSTER_ITEMS_WIDTH / 2.0f), DRAW_BOOSTER_ITEMS_Y + CARD_HEIGHT + 15.0f, 1.0f, COLOR_WHITE);

            game_draw_booster_items();

            break;
        }
    }

    game_draw_top_jokers();

    game_draw_consumables();

    switch (g_game_state.sub_stage)
    {
        case GAME_SUBSTAGE_SHOP_BOOSTER_HAND:
        {
            game_draw_booster_hand_selected_card();
            break;
        }
    }
}

void game_draw_score_number()
{
    if (g_game_state.score_number.show_score_number)
    {
        float x = 0.0f, y = 0.0f;
        if (g_game_state.score_number.card != NULL)
        {
            x = g_game_state.score_number.card->draw.x + CARD_WIDTH / 2.0f;
            y = g_game_state.score_number.card->draw.y - 16.0f;
        }
        else if (g_game_state.score_number.joker != NULL)
        {
            x = g_game_state.score_number.joker->draw.x + CARD_WIDTH / 2.0f;
            y = g_game_state.score_number.joker->draw.y + CARD_HEIGHT + 10.0f;
        }

        graphics_set_no_texture();
        float quad_size = 16.0f * g_game_state.score_number.back_quad_scale;

        switch (g_game_state.score_number.score_number_type)
        {
            case SCORE_NUMBER_ADD_CHIPS:
                graphics_draw_rotated_quad(x - quad_size / 2.0f, y - quad_size / 2.0f, quad_size, quad_size, 0, 0, 0, 0, COLOR_SCORE_NUMBER_TEXT_CHIPS, g_game_state.score_number.back_quad_angle);
                graphics_draw_text_center(font_big, g_game_state.score_number.text, x, y, g_game_state.score_number.text_scale, COLOR_WHITE);
                break;
            case SCORE_NUMBER_ADD_MULT:
                graphics_draw_rotated_quad(x - quad_size / 2.0f, y - quad_size / 2.0f, quad_size, quad_size, 0, 0, 0, 0, COLOR_SCORE_NUMBER_TEXT_ADD_MULT, g_game_state.score_number.back_quad_angle);
                graphics_draw_text_center(font_big, g_game_state.score_number.text, x, y, g_game_state.score_number.text_scale * 0.8, COLOR_WHITE);
                break;
            case SCORE_NUMBER_MULT_MULT:
            case SCORE_NUMBER_AGAIN:
                graphics_draw_rotated_quad(x - quad_size / 2.0f, y - quad_size / 2.0f, quad_size, quad_size, 0, 0, 0, 0, COLOR_SCORE_NUMBER_TEXT_MULT_MULT, g_game_state.score_number.back_quad_angle);
                graphics_draw_text_center(font_big, g_game_state.score_number.text, x, y, g_game_state.score_number.text_scale * 0.8, COLOR_WHITE);
                break;
            case SCORE_NUMBER_ADD_MONEY:
                graphics_draw_rotated_quad(x - quad_size / 2.0f, y - quad_size / 2.0f, quad_size, quad_size, 0, 0, 0, 0, COLOR_SCORE_NUMBER_TEXT_MONEY, g_game_state.score_number.back_quad_angle);
                graphics_draw_text_center(font_big, g_game_state.score_number.text, x, y, g_game_state.score_number.text_scale, COLOR_WHITE);
            default:
                break;
        }
    }
}

#define END_GAME_WIDTH 240
#define END_GAME_HEIGHT 220

#define CASCADE_CARDS 28
static struct { float x, y, vx, vy, angle, spin; int rank, suit; } g_cascade[CASCADE_CARDS];
static int g_end_last_zone = -1;
static uint32_t g_end_start = 0;

static void game_cascade_init()
{
    for (int i = 0; i < CASCADE_CARDS; i++)
    {
        g_cascade[i].x = 20.0f + (float)((i * 97) % 440);
        g_cascade[i].y = -70.0f - (float)((i * 53) % 260);
        g_cascade[i].vx = ((float)((i * 37) % 11) - 5.0f) * 0.25f;
        g_cascade[i].vy = 0.5f + (float)(i % 5) * 0.2f;
        g_cascade[i].angle = ((float)((i * 29) % 13) - 6.0f) * 0.1f;
        g_cascade[i].spin = ((float)((i * 17) % 9) - 4.0f) * 0.01f;
        g_cascade[i].rank = (i * 5) % 13;
        g_cascade[i].suit = i % 4;
    }
}

static void game_draw_cascade()
{
    for (int i = 0; i < CASCADE_CARDS; i++)
    {
        g_cascade[i].vy += 0.22f;
        g_cascade[i].x += g_cascade[i].vx;
        g_cascade[i].y += g_cascade[i].vy;
        g_cascade[i].angle += g_cascade[i].spin;
        float floor_y = SCREEN_HEIGHT - CARD_HEIGHT - 4.0f;
        if (g_cascade[i].y > floor_y)
        {
            g_cascade[i].y = floor_y;
            g_cascade[i].vy = -g_cascade[i].vy * 0.55f;
            g_cascade[i].vx *= 0.9f;
            g_cascade[i].spin *= 0.8f;
            if (g_cascade[i].vy > -0.8f) g_cascade[i].vy = 0.0f;
        }
        if (g_cascade[i].x < 0.0f || g_cascade[i].x > SCREEN_WIDTH - CARD_WIDTH) g_cascade[i].vx = -g_cascade[i].vx;

        graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_rotated_quad(g_cascade[i].x, g_cascade[i].y, CARD_WIDTH, CARD_HEIGHT, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].x, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].y,
            TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, g_cascade[i].angle);
        int rank = g_cascade[i].rank;
        graphics_set_texture(rank < 7 ? tex_deck : tex_deck2, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_rotated_quad(g_cascade[i].x, g_cascade[i].y, CARD_WIDTH, CARD_HEIGHT, 1 + (TEXTURE_CARD_WIDTH + 2) * (rank % 7), 1 + (TEXTURE_CARD_HEIGHT + 2) * g_cascade[i].suit,
            TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, g_cascade[i].angle);
    }
}

static void game_draw_end_row(float x, float y, float w, const char *label, const char *value, uint32_t color, bool shade)
{
    ui_rounded_quad(x, y, w, 14.0f, shade ? ui_shade(UI_BLACK, 0.7f) : ui_shade(UI_BLACK, 0.55f));
    graphics_draw_text(font_small, label, x + 6.0f, y + 2.0f, 1.0f, COLOR_WHITE);
    graphics_draw_text(font_small, value, x + w - 6.0f - graphics_get_text_width(font_small, value, 1.0f), y + 2.0f, 1.0f, color);
}

void game_draw_end_game_info(const char *title, int color)
{
    bool win = g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_YOU_WIN_PANEL;
    if (g_end_last_zone != g_game_state.input_focused_zone)
    {
        g_end_last_zone = g_game_state.input_focused_zone;
        g_end_start = g_game_counter;
        game_cascade_init();
    }
    float t = (g_game_counter - g_end_start) / 60.0f;

    float veil = t * 160.0f;
    if (veil > 140.0f) veil = 140.0f;
    graphics_draw_solid_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), win ? ((uint32_t)veil << 24) | 0x00301000 : ((uint32_t)veil << 24) | 0x00000060);

    if (win) game_draw_cascade();

    float drop = t > 1.6f ? 0.0f : -300.0f * expf(-5.5f * t) * cosf(9.0f * t);
    float x = 90.0f, y = 14.0f + drop, w = 300.0f, h = 244.0f;
    g_mouse_hit_count = 0;
    ui_rounded_quad(x - 2.0f, y - 2.0f, w + 4.0f, h + 4.0f, UI_FRAME);
    ui_rounded_quad(x, y, w, h, UI_BLACK);

    const char *name = win ? "YOU WIN!" : "GAME OVER";
    int shown = (int)(t * 18.0f);
    int len = (int)strlen(name);
    float cx = 240.0f - graphics_get_text_width(font_big, name, 3.0f) / 2.0f;
    char one[2] = { 0, 0 };
    for (int i = 0; i < len && i < shown; i++)
    {
        one[0] = name[i];
        float age = t - i / 18.0f;
        float bounce = age < 0.4f ? -8.0f * expf(-7.0f * age) * fabsf(cosf(14.0f * age)) : 0.0f;
        graphics_draw_text(font_big, one, cx, y + 12.0f + bounce, 3.0f, color);
        cx += graphics_get_text_width(font_big, one, 3.0f);
    }

    char str[40];
    float ry = y + 52.0f;
    if (!win)
    {
        sprintf(str, "%s", game_util_get_blind_name(g_game_state.blind));
        game_draw_end_row(x + 10.0f, ry, w - 20.0f, "Defeated by", str, UI_RED, false);
        ry += 16.0f;
    }
    sprintf(str, "%g", g_game_state.stats.max_score);
    game_draw_end_row(x + 10.0f, ry, w - 20.0f, "Best Hand", str, UI_RED, true); ry += 16.0f;
    game_draw_end_row(x + 10.0f, ry, w - 20.0f, "Most Played Hand", g_poker_hand_names[g_game_state.stats.most_played_poker_hand], UI_ORANGE, false); ry += 16.0f;
    sprintf(str, "%d", g_game_state.stats.cards_played);
    game_draw_end_row(x + 10.0f, ry, w - 20.0f, "Cards Played", str, UI_BLUE, true); ry += 16.0f;
    sprintf(str, "%d", g_game_state.stats.cards_discarded);
    game_draw_end_row(x + 10.0f, ry, w - 20.0f, "Cards Discarded", str, UI_RED, false); ry += 16.0f;
    sprintf(str, "%d", g_game_state.stats.cards_purchased);
    game_draw_end_row(x + 10.0f, ry, w - 20.0f, "Cards Purchased", str, UI_ORANGE, true); ry += 16.0f;
    sprintf(str, "%d", g_game_state.stats.times_rerolled);
    game_draw_end_row(x + 10.0f, ry, w - 20.0f, "Rerolls", str, UI_GREEN, false); ry += 16.0f;
    sprintf(str, "%d", g_game_state.ante);
    game_draw_end_row(x + 10.0f, ry, w - 20.0f, "Ante", str, UI_BLUE, true); ry += 16.0f;
    sprintf(str, "%d", g_game_state.round);
    game_draw_end_row(x + 10.0f, ry, w - 20.0f, "Round", str, UI_RED, false);

    float by = y + h - 34.0f;
    int sel = g_game_state.highlighted_item;
    mouse_register(g_game_state.input_focused_zone, 0, x + 14.0f, by + drop * 0.0f, 128.0f, 22.0f);
    mouse_register(g_game_state.input_focused_zone, 1, x + w - 142.0f, by, 128.0f, 22.0f);
    game_draw_ui_button(x + 14.0f, by, 128.0f, 22.0f, UI_RED, sel == 0);
    ui_button_label(font_big, "New Run", x + 14.0f, by, 128.0f, 22.0f, 1.0f, COLOR_WHITE);
    game_draw_ui_button(x + w - 142.0f, by, 128.0f, 22.0f, UI_ORANGE, sel == 1);
    ui_button_label(font_big, "Main Menu", x + w - 142.0f, by, 128.0f, 22.0f, 1.0f, COLOR_WHITE);
}
void game_draw_you_win_panel()
{
    game_draw_end_game_info("", COLOR_LIGHT_BLUE);
}

void game_draw_game_over_panel()
{
    game_draw_end_game_info("", COLOR_LIGHT_RED);
}

void game_draw_ingame()
{
    game_draw_left_info();

    game_draw_deck();

    game_draw_top_jokers();

    game_draw_consumables();

    switch (g_game_state.sub_stage)
    {
        case GAME_SUBSTAGE_INGAME_PICK_HAND:
        {
            game_draw_ingame_hand();
            break;
        }
        case GAME_SUBSTAGE_INGAME_WON:
        {
            game_draw_cash_out_panel();
            break;
        }
        case GAME_SUBSTAGE_INGAME_WON_END:
        {
            game_draw_you_win_panel();
            break;
        }
        case GAME_SUBSTAGE_INGAME_LOST_END:
        {
            game_draw_game_over_panel();
            break;
        }
    }

    game_draw_score_number();
}

int game_draw_get_blind_reward(int blind)
{
    return game_blind_reward(blind);
}

static void game_draw_blind_tag_icon(int tag_type, float x, float y, float size, uint32_t color)
{
    if (tag_type < 0 || tag_type >= BLIND_TAG_COUNT) return;

    graphics_set_texture(tex_tags, GRAPHICS_TEXTURE_FILTER_NEAREST);
    graphics_draw_quad(x, y, size, size, g_blind_tag_types[tag_type].tex_x * 34, g_blind_tag_types[tag_type].tex_y * 34, 34, 34, color);
}

static void game_draw_blind_action_button(float x, float y, float w, const char *text, bool selected, bool enabled)
{
    uint32_t color = enabled ? COLOR_RED_BUTTON : COLOR_DARK_GREY;
    graphics_set_no_texture();
    if (selected)
    {
        ui_round_rect(x - 2.0f, y - 2.0f, w + 4.0f, 22.0f, COLOR_WHITE);
        game_cursor_target(x + w / 2.0f, y - 2.0f);
    }
    ui_round_rect(x, y, w, 18.0f, color);
    game_draw_text_fit_center(font_small, text, x + w / 2.0f, y + 9.0f, w - 4.0f, 1.0f, enabled ? COLOR_WHITE : COLOR_LIGHT_GREY_2);
}

static void game_draw_blind_tag_popup()
{
    if (!g_game_state.blind_tag_description_open || g_game_state.blind == GAME_BLIND_BOSS) return;

    int tag_type = g_game_state.blind_tags[g_game_state.blind];
    if (tag_type < 0 || tag_type >= BLIND_TAG_COUNT) return;

    g_mouse_hit_count = 0;
    float x = 112.0f, y = 56.0f, w = 352.0f, h = 156.0f;
    graphics_draw_solid_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 0x88000000);
    ui_rounded_quad(x - 2.0f, y - 2.0f, w + 4.0f, h + 4.0f, UI_FRAME);
    ui_rounded_quad(x, y, w, h, UI_BLACK);

    game_draw_blind_tag_icon(tag_type, x + 12.0f, y + 12.0f, 40.0f, COLOR_WHITE);
    game_draw_text_fit_min(font_big, g_blind_tag_types[tag_type].name, x + 62.0f, y + 20.0f, w - 74.0f, 2.0f, 1.0f, COLOR_WHITE);

    for (int i = 0; i < 3; i++)
    {
        if (g_blind_tag_types[tag_type].description[i][0] == '\0') continue;
        game_draw_text_fit_min(font_big, g_blind_tag_types[tag_type].description[i], x + 16.0f, y + 66.0f + i * 26.0f, w - 32.0f, 2.0f, 1.0f, COLOR_WHITE);
    }
    graphics_draw_text_center(font_small, "Close (O)", x + w / 2.0f, y + h - 9.0f, 1.0f, COLOR_LIGHT_GREY_2);
}

void game_draw_blind_select()
{
    char str[32];

    game_draw_left_info();

    game_draw_deck();

    int x = 106;
    for(int i = 0; i < 3; i++)
    {
        graphics_set_no_texture();

        int y = 84;

        if (i == g_game_state.blind && g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_BLIND)
        {
            graphics_draw_quad(x - 2, y - 2, 94, SCREEN_HEIGHT - 82, 0, 0, 0, 0, COLOR_WHITE);
            game_cursor_target(x + 45.0f, y - 2.0f);
        }

        if (i == g_game_state.blind) mouse_register(INPUT_FOCUSED_ZONE_BLIND, BLIND_ACTION_SELECT, (float)x, (float)y, 90.0f, SCREEN_HEIGHT - 84.0f);
        graphics_draw_quad(x, y, 90, SCREEN_HEIGHT - 84, 0, 0, 0, 0, COLOR_DARK_GREY);

        y += 5;
        int blind_row = 0;
        if (i == GAME_BLIND_SMALL) blind_row = 0;
        else if (i == GAME_BLIND_LARGE) blind_row = 1;
        else if (i == GAME_BLIND_BOSS) {
            if (g_game_state.boss_blind_type >= 0 && g_game_state.boss_blind_type < BOSS_BLIND_COUNT) {
                blind_row = g_boss_blind_tex_rows[g_game_state.boss_blind_type];
            } else {
                blind_row = g_boss_blind_tex_rows[0];
            }
        }

        int frame = (g_game_counter / 4) % 21;
        graphics_set_texture(tex_blind_chips[frame/15][blind_row/15], GRAPHICS_TEXTURE_FILTER_NEAREST);
        graphics_draw_quad(x + 30, y, 30, 30, (frame % 15) * 34, (blind_row % 15) * 34, 34, 34, COLOR_WHITE);
        graphics_set_no_texture();

        y += 34;
        game_draw_text_fit(font_small, game_util_get_blind_name(i), x + 2, y, 84.0f, i == GAME_BLIND_BOSS ? 1.1f : 1.0f, COLOR_WHITE);

        y += 11;
        graphics_draw_text(font_small, "Score at least", x + 2, y, 1.0f, COLOR_WHITE);

        y += 9;
        graphics_set_texture(tex_ui_assets, GRAPHICS_TEXTURE_FILTER_NEAREST);
        graphics_draw_quad(x + 2, y - 1, 10, 10, g_ui_assets_tex_coords[UI_ASSETS_CHIP].x, g_ui_assets_tex_coords[UI_ASSETS_CHIP].y, 18, 18, COLOR_WHITE);
        game_draw_format_score_value(str, sizeof(str), game_get_blind_score(i));
        game_draw_text_fit(font_small, str, x + 14, y, 72.0f, 1.0f, COLOR_LIGHT_RED);

        y += 14;
        if (game_draw_get_blind_reward(i) > 0) sprintf(str, T("Reward $%d"), game_draw_get_blind_reward(i));
        else strcpy(str, "No reward");
        game_draw_text_fit(font_small, str, x + 2, y, 84.0f, 1.0f, COLOR_YELLOW);

        y += 16;
        const char *effect_line_1 = "";
        const char *effect_line_2 = "";
        if (i == GAME_BLIND_BOSS &&
            g_game_state.boss_blind_type >= 0 &&
            g_game_state.boss_blind_type < BOSS_BLIND_COUNT)
        {
            effect_line_1 = g_boss_blind_types[g_game_state.boss_blind_type].effect_line_1;
            effect_line_2 = g_boss_blind_types[g_game_state.boss_blind_type].effect_line_2;
        }
        if (i == GAME_BLIND_BOSS)
        {
            game_draw_text_fit(font_small, effect_line_1, x + 2, y, 84.0f, 1.0f, COLOR_WHITE);
            y += 10;
            game_draw_text_fit(font_small, effect_line_2, x + 2, y, 84.0f, 1.0f, COLOR_WHITE);
        }
        else
        {
            y += 10;
        }

        if (i != GAME_BLIND_BOSS)
        {
            int tag_type = g_game_state.blind_tags[i];
            if (tag_type >= 0 && tag_type < BLIND_TAG_COUNT)
            {
                bool current = i == g_game_state.blind && g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_BLIND;
                bool enabled = i == g_game_state.blind;
                float action_y = 233.0f;
                if (enabled)
                {
                    mouse_register(INPUT_FOCUSED_ZONE_BLIND, BLIND_ACTION_TAG, x + 7.0f, action_y - 2.0f, 24.0f, 24.0f);
                    mouse_register(INPUT_FOCUSED_ZONE_BLIND, BLIND_ACTION_SKIP, x + 34.0f, action_y + 3.0f, 48.0f, 18.0f);
                }

                graphics_draw_text_center(font_small, "or", x + 45.0f, action_y - 8.0f, 1.0f, enabled ? COLOR_WHITE : COLOR_LIGHT_GREY_2);

                if (current && g_game_state.blind_focused_action == BLIND_ACTION_TAG)
                {
                    graphics_set_no_texture();
                    graphics_draw_solid_quad(x + 7.0f, action_y - 2.0f, 24.0f, 24.0f, COLOR_WHITE);
                }
                graphics_set_no_texture();
                graphics_draw_solid_quad(x + 9.0f, action_y, 20.0f, 20.0f, enabled ? COLOR_LIGHT_GREY_2 : COLOR_DARK_GREY_2);
                game_draw_blind_tag_icon(tag_type, x + 10.0f, action_y + 1.0f, 18.0f, enabled ? COLOR_WHITE : 0x88666666);

                game_draw_blind_action_button(
                    x + 34.0f,
                    action_y + 3.0f,
                    48.0f,
                    "Skip",
                    current && g_game_state.blind_focused_action == BLIND_ACTION_SKIP,
                    enabled);
            }
        }

        if (i == GAME_BLIND_BOSS && i == g_game_state.blind && game_voucher_has(VOUCHER_DIRECTORS_CUT))
        {
            bool available = game_boss_reroll_available();
            bool focused = g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_BLIND && g_game_state.blind_focused_action == BLIND_ACTION_REROLL;
            float action_y = 233.0f;
            if (available) mouse_register(INPUT_FOCUSED_ZONE_BLIND, BLIND_ACTION_REROLL, x + 4.0f, action_y, 82.0f, 18.0f);
            game_draw_blind_action_button(x + 4.0f, action_y, 82.0f, "Reroll $10", focused, available && game_util_can_buy(10));
        }

        if (i != g_game_state.blind)
        {
            graphics_set_no_texture();
            graphics_draw_quad(x, 84, 90, SCREEN_HEIGHT - 84, 0, 0, 0, 0, 0xAA666666);
        }

        x += 108;
    }

    game_draw_top_jokers();

    game_draw_consumables();

    game_draw_blind_tag_popup();

    game_draw_score_number();
}

int inner_game_draw_offscreen_deck_info_rank_func(const void *a, const void *b)
{
    struct Card *card_a = *((struct Card **)a);
    struct Card *card_b = *((struct Card **)b);

    if (card_a == NULL) return 1;
    if (card_b == NULL) return -1;

    int rank_a = card_a->enhancement == CARD_ENHANCEMENT_STONE ? -1 : card_a->rank;
    int rank_b = card_b->enhancement == CARD_ENHANCEMENT_STONE ? -1 : card_b->rank;

    return rank_b - rank_a;
}

void game_draw_offscreen_deck_info()
{
    graphics_set_offscreen_render_target();

    graphics_draw_solid_quad(0, 0, DRAW_DECK_INFO_WIDTH, DRAW_DECK_INFO_HEIGHT, COLOR_DARK_GREY_2);
    graphics_draw_solid_quad(2, 2, DRAW_DECK_INFO_WIDTH - 4.0f, DRAW_DECK_INFO_HEIGHT - 4.0f, COLOR_DARK_GREY);

    for (int i = 0; i < 4; i++)
    {
        g_game_state.deck_info.card_count[i] = 0;
    }

    for (int j = 0; j < CARD_RANK_COUNT; j++) { g_game_state.deck_info.rank_count[j] = 0; g_game_state.deck_info.effective_rank_count[j] = 0; }
    for (int j = 0; j < 4; j++) { g_game_state.deck_info.suit_count[j] = 0; g_game_state.deck_info.effective_suit_count[j] = 0; }

    g_game_state.deck_info.face_count = 0;
    g_game_state.deck_info.effective_face_count = 0;
    g_game_state.deck_info.number_count = 0;
    g_game_state.deck_info.effective_number_count = 0;

    for (int i = 0; i < (g_game_state.deck_info.partial ? g_game_state.current_deck.card_count : g_game_state.full_deck.card_count); i++)
    {
        struct Card *card = g_game_state.full_deck.cards[i];
        if (g_game_state.deck_info.partial)
        {
            card = g_game_state.current_deck.cards[i];
        }

        for (int j = 0; j < CARD_RANK_COUNT; j++)
        {
            if (card->rank == j)
            {
                g_game_state.deck_info.rank_count[j]++;
            }

            if (game_util_is_card_rank(card, j))
            {
                g_game_state.deck_info.effective_rank_count[j]++;
            }
        }

        for (int j = 0; j < 4; j++)
        {
            if (card->suit == j)
            {
                g_game_state.deck_info.suit_count[j]++;
            }

            if (game_util_is_card_suit(card, j))
            {
                g_game_state.deck_info.effective_suit_count[j]++;
            }
        }

        if (card->rank == CARD_RANK_JACK || card->rank == CARD_RANK_QUEEN || card->rank == CARD_RANK_KING)
        {
            g_game_state.deck_info.face_count++;
        }
        else
        {
            g_game_state.deck_info.number_count++;
        }

        if (game_util_is_card_face(card))
        {
            g_game_state.deck_info.effective_face_count++;
        }
        else
        {
            g_game_state.deck_info.effective_number_count++;
        }
    }

    for (int i = 0; i < g_game_state.full_deck.card_count; i++)
    {
        struct Card *card = g_game_state.full_deck.cards[i];

        g_game_state.deck_info.cards[card->suit][g_game_state.deck_info.card_count[card->suit]] = card;
        g_game_state.deck_info.card_count[card->suit]++;
    }

    for (int i = 0; i < 4; i++)
    {
        qsort((void*)(g_game_state.deck_info.cards[i]), g_game_state.deck_info.card_count[i], sizeof(struct Card *), inner_game_draw_offscreen_deck_info_rank_func);
    }

    bool in_current_deck = false;

    g_freeze_cards = true;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < g_game_state.deck_info.card_count[i]; j++)
        {
            struct Card *card = g_game_state.deck_info.cards[i][j];
            struct DrawObject *draw = &(g_game_state.deck_info.draw[i][j]);
            game_init_draw_object(draw);
            draw->x = game_util_get_item_position(j, g_game_state.deck_info.card_count[i], 90.0f, DRAW_DECK_INFO_WIDTH - 96.0f, CARD_WIDTH);
            draw->y = 6.0f + 50.0f * i;

            game_draw_card(card, draw);

            in_current_deck = false;
            for(int w = 0; w < g_game_state.current_deck.card_count; w++)
            {
                if (g_game_state.current_deck.cards[w] == card)
                {
                    in_current_deck = true;
                    break;
                }
            }

            g_game_state.deck_info.in_current_deck[i][j] = in_current_deck;

            if (g_game_state.deck_info.partial && !in_current_deck)
            {
                graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
                graphics_draw_quad(draw->x, draw->y, CARD_WIDTH, CARD_HEIGHT, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].x, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, 0xC0FFFFFF & COLOR_DARK_GREY);
            }

            draw->x += (SCREEN_WIDTH - DRAW_DECK_INFO_WIDTH) / 2.0f;
            draw->y += (SCREEN_HEIGHT - DRAW_DECK_INFO_HEIGHT) / 2.0f;
        }
    }

    graphics_unset_offscreen_render_target();
}

// void game_draw_deck_draw_cards()
// {
//     float left = (SCREEN_WIDTH - DRAW_DECK_INFO_WIDTH) / 2.0f;
//     float top = (SCREEN_HEIGHT - DRAW_DECK_INFO_HEIGHT) / 2.0f;

//     graphics_draw_solid_quad(left + 0, top + 0, DRAW_DECK_INFO_WIDTH, DRAW_DECK_INFO_HEIGHT, COLOR_DARK_GREY_2);
//     graphics_draw_solid_quad(left + 2, top + 2, DRAW_DECK_INFO_WIDTH - 4.0f, DRAW_DECK_INFO_HEIGHT - 4.0f, COLOR_DARK_GREY);

//     for (int i = 0; i < 4; i++)
//     {
//         for (int j = 0; j < g_game_state.deck_info.card_count[i]; j++)
//         {
//             struct Card *card = g_game_state.deck_info.cards[i][j];
//             struct DrawObject *draw = &(g_game_state.deck_info.draw[i][j]);

//             game_draw_card(card, draw);

//             if (g_game_state.deck_info.partial && !g_game_state.deck_info.in_current_deck[i][j])
//             {
//                 graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
//                 graphics_draw_quad(draw->x, draw->y, CARD_WIDTH, CARD_HEIGHT, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].x, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, 0xC0FFFFFF & COLOR_DARK_GREY);
//             }
//         }
//     }
// }

void game_draw_deck_info()
{
    g_mouse_hit_count = 0;
    char str[16];
    float left = (SCREEN_WIDTH - DRAW_DECK_INFO_WIDTH) / 2.0f;
    float top = (SCREEN_HEIGHT - DRAW_DECK_INFO_HEIGHT) / 2.0f;

    g_deck_info_direct = true;
    game_draw_offscreen_deck_info();
    g_deck_info_direct = false;

    graphics_draw_solid_quad(left + 4.0f, top + 6.0f, 80.0f, 14.0f, COLOR_DARK_GREY_2);
    if (g_game_state.deck_info.partial)
    {
        graphics_draw_text_center(font_small, "Remaining", left + 35.0f, top + 7.0f + 6.0f, 1.0f, COLOR_WHITE);
    }
    else
    {
        graphics_draw_text_center(font_small, "Full", left + 35.0f, top + 7.0f + 6.0f, 1.0f, COLOR_WHITE);
    }
    graphics_set_texture(tex_gamepad_ui, GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_quad(left + 4.0f + 60.0f, top + 5.0f, 18.0f, 18.0f, g_gamepad_ui_text_coords[GAMEPAD_UI_LEFT_TRIGGER].x, g_gamepad_ui_text_coords[GAMEPAD_UI_LEFT_TRIGGER].y, 32, 32, COLOR_WHITE);

    graphics_draw_solid_quad(left + 4.0f, top + 4.0f + 20.0f, 80.0f, 14.0f, COLOR_DARK_GREY_2);
    if (g_game_state.deck_info.effective)
    {
        graphics_draw_text_center(font_small, "Effective", left + 35.0f, top + 20.0f + 4.0f + 7.0f, 1.0f, COLOR_LIGHT_BLUE);
    }
    else
    {
        graphics_draw_text_center(font_small, "Base", left + 35.0f, top + 20.0f + 4.0f + 7.0f, 1.0f, COLOR_WHITE);
    }
    graphics_set_texture(tex_gamepad_ui, GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_quad(left + 4.0f + 60.0f, top + 5.0f + 18.0f, 18.0f, 18.0f, g_gamepad_ui_text_coords[GAMEPAD_UI_RIGHT_TRIGGER].x, g_gamepad_ui_text_coords[GAMEPAD_UI_RIGHT_TRIGGER].y, 32, 32, COLOR_WHITE);

    float suit_left = 60.0f;
    float suit_top = 48.0f;

    int c = 0;
    for (int i = CARD_RANK_COUNT - 1; i >= 0; i--, c++)
    {
        graphics_draw_solid_quad(left + suit_left - 7.0f, top + suit_top - 6.0f + c * 14.0f, 14.0f, 12.0f, COLOR_DARK_GREY_2);
        graphics_draw_text_center(font_small, g_short_rank_name[i], left + suit_left, top + suit_top + c * 14.0f, 1.0f, COLOR_LIGHT_GREY);
        if (g_game_state.deck_info.effective)
        {
            sprintf(str, "%d", g_game_state.deck_info.effective_rank_count[i]);
        }
        else
        {
            sprintf(str, "%d", g_game_state.deck_info.rank_count[i]);
        }
        graphics_draw_text_center(font_small, str, left + suit_left + 18.0f, top + suit_top + c * 14.0f, 1.0f, g_game_state.deck_info.effective ? COLOR_LIGHT_BLUE : COLOR_WHITE);
    }

    float other_left = 8.0f;
    float other_top = 54.0f;

    for (int i = 0; i < UI_ASSETS_COUNT - 2; i++)
    {
        graphics_draw_solid_quad(left + other_left - 2.0f, top + other_top - 2.0f + i * 28.0f, 22.0f, 22.0f, COLOR_LIGHT_GREY_2);
        graphics_set_texture(tex_ui_assets, GRAPHICS_TEXTURE_FILTER_NEAREST);

        int asset = i+2;
        if (asset == 5) { asset = 6; }
        else if (asset == 6) { asset = 5; }
        graphics_draw_quad(left + other_left, top + other_top + i * 28.0f, 18, 18, g_ui_assets_tex_coords[asset].x, g_ui_assets_tex_coords[asset].y, 18, 18, COLOR_WHITE);
        if (g_game_state.deck_info.effective)
        {
            if (i == 0) { sprintf(str, "%d", g_game_state.deck_info.effective_face_count); }
            else if (i == 1) { sprintf(str, "%d", g_game_state.deck_info.effective_number_count); }
            else { sprintf(str, "%d", g_game_state.deck_info.effective_suit_count[i - 2]); }
        }
        else
        {
            if (i == 0) { sprintf(str, "%d", g_game_state.deck_info.face_count); }
            else if (i == 1) { sprintf(str, "%d", g_game_state.deck_info.number_count); }
            else { sprintf(str, "%d", g_game_state.deck_info.suit_count[i - 2]); }
        }
        graphics_draw_text_center(font_small, str, left + other_left + 32.0f, top + other_top + i * 28.0f + 9.0f, 1.0f, g_game_state.deck_info.effective ? COLOR_LIGHT_BLUE : COLOR_WHITE);
    }

    if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_DECK_INFO_CARD)
    {
        g_freeze_cards = true;
        game_draw_card(&g_game_state.deck_info.current_card, NULL);
        if (g_game_state.deck_info.partial && !g_game_state.deck_info.in_current_deck[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x])
        {
            graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
            graphics_draw_quad(g_game_state.deck_info.current_card.draw.x, g_game_state.deck_info.current_card.draw.y, CARD_WIDTH, CARD_HEIGHT, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].x, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].y, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, 0xC0FFFFFF & COLOR_DARK_GREY);
        }
        game_draw_card_frame(&(g_game_state.deck_info.current_card.draw));
        game_draw_card_hint(&g_game_state.deck_info.current_card);
    }

    if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_DECK_INFO_CLOSE)
    {
        graphics_draw_solid_quad((SCREEN_WIDTH - 50.0f) / 2.0f - 2.0f, 237.0f - 2.0f, 50.0f + 4.0f, 15.0f + 4.0f, COLOR_WHITE);
    }
    graphics_draw_solid_quad((SCREEN_WIDTH - 50.0f) / 2.0f, 237.0f, 50.0f, 15.0f, COLOR_RED_BUTTON);
    graphics_draw_text_center(font_small, "Close", (SCREEN_WIDTH) / 2.0f, 244.0f, 1.0f, COLOR_WHITE);

}

void game_draw_run_info()
{
    g_mouse_hit_count = 0;
    float left = (SCREEN_WIDTH - DRAW_RUN_INFO_WIDTH) / 2.0f;
    float top = (SCREEN_HEIGHT - DRAW_RUN_INFO_HEIGHT) / 2.0f;

    graphics_draw_solid_quad(left, top, DRAW_RUN_INFO_WIDTH, DRAW_RUN_INFO_HEIGHT, COLOR_DARK_GREY_2);
    graphics_draw_solid_quad(left + 2, top + 2, DRAW_RUN_INFO_WIDTH - 4.0f, DRAW_RUN_INFO_HEIGHT - 4.0f, COLOR_DARK_GREY);

    graphics_draw_text_center(font_big, "Poker Hands", SCREEN_WIDTH / 2.0f, top + 12.0f, 1.0f, COLOR_WHITE);

    float y = 8.0f;
    char str[16];
    top += 20.0f;
    for (int i = 1; i < GAME_POKER_HAND_COUNT; i++)
    {
        graphics_draw_solid_quad(left + 4.0f, top + y - 2.0f, 304.0f, 12.0f, COLOR_LIGHT_GREY);

        graphics_draw_solid_quad(left + 179.0f, top + y - 2.0f, 92.0f, 12.0f, COLOR_DARK_GREY_2);
        graphics_draw_solid_quad(left + 180.0f, top + y - 1.0f, 40.0f, 10.0f, COLOR_LIGHT_BLUE);
        graphics_draw_solid_quad(left + 230.0f, top + y - 1.0f, 40.0f, 10.0f, COLOR_LIGHT_RED);

        graphics_draw_solid_quad(left + 285.0f, top + y - 1.0f, 20.0f, 10.0f, COLOR_DARK_GREY_2);

        graphics_draw_text_center(font_small, "Lvl.", left + 20.0f, top + y + 4.0f, 1.0f, COLOR_WHITE);

        sprintf(str, "%d", g_game_state.poker_hand_level[i]);
        graphics_draw_text_center(font_small, str, left + 40.0f, top + y + 4.0f, 1.0f, COLOR_WHITE);

        graphics_draw_text_center(font_small, g_poker_hand_names[i], left + 110.0f, top + y + 4.0f, 1.0f, COLOR_WHITE);

        sprintf(str, "%d", g_game_state.poker_hand_base_chips[i]);
        graphics_draw_text_center(font_small, str, left + 200.0f, top + y + 4.0f, 1.0f, COLOR_WHITE);

        graphics_draw_text_center(font_small, "x", left + 226.0f, top + y + 4.0f, 1.0f, COLOR_LIGHT_RED);

        sprintf(str, "%d", g_game_state.poker_hand_base_mult[i]);
        graphics_draw_text_center(font_small, str, left + 250.0f, top + y + 4.0f, 1.0f, COLOR_WHITE);

        graphics_draw_text_center(font_small, "#", left + 280.0f, top + y + 4.0f, 1.0f, COLOR_WHITE);
        sprintf(str, "%d", g_game_state.stats.poker_hands_played[i]);
        graphics_draw_text_center(font_small, str, left + 295.0f, top + y + 4.0f, 1.0f, COLOR_TEXT_ORANGE);

        y += 17.0f;
    }

    if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_RUN_INFO_CLOSE)
    {
        graphics_draw_solid_quad((SCREEN_WIDTH - 50.0f) / 2.0f - 2.0f, 240.0f - 2.0f, 50.0f + 4.0f, 15.0f + 4.0f, COLOR_WHITE);
    }
    graphics_draw_solid_quad((SCREEN_WIDTH - 50.0f) / 2.0f, 240.0f, 50.0f, 15.0f, COLOR_RED_BUTTON);
    graphics_draw_text_center(font_small, "Close", (SCREEN_WIDTH) / 2.0f, 247.0f, 1.0f, COLOR_WHITE);
}

uint64_t last_tick = 0;
uint32_t tick_res = 0;
float curr_ms = 1.0f;
float curr_fps = 0.0f;
int g_frame_count;

void game_draw_debug_info()
{
    g_time++;

    if (last_tick == 0) { sceRtcGetCurrentTick(&last_tick); }
    if (tick_res == 0) { tick_res = sceRtcGetTickResolution(); }

    g_frame_count++;

    uint64_t curr_tick;
	sceRtcGetCurrentTick(&curr_tick);

    if ((curr_tick-last_tick) >= tick_res)
    {
        curr_fps = 1.0f / curr_ms;

        double time_span = ((curr_tick-last_tick)) / (float)tick_res;
        curr_ms = time_span / g_frame_count;
        g_frame_count = 0;
        sceRtcGetCurrentTick(&last_tick);
    }

    #ifdef DEBUG
    char str[32];
    sprintf(str, "FPS: %0.2f", curr_fps);
    graphics_draw_text(font_small, str, 400, 0, 1.0f, COLOR_WHITE);
    if (g_settings.audio)
    {
        sprintf(str, "audio w read: %d", g_debug_info.audio_wait_read);
        graphics_draw_text(font_small, str, 370, 8, 1.0f, COLOR_WHITE);
        sprintf(str, "audio w write: %d", g_debug_info.audio_wait_write);
        graphics_draw_text(font_small, str, 364, 16, 1.0f, COLOR_WHITE);
    }
    #endif
}

void game_draw_pause_menu()
{
    g_mouse_hit_count = 0;
    graphics_draw_solid_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 0x88000000);

    float bx = 140.0f, by = 47.0f, bw = 200.0f, bh = 178.0f;
    ui_rounded_quad(bx - 2.0f, by - 2.0f, bw + 4.0f, bh + 4.0f, UI_FRAME);
    ui_rounded_quad(bx, by, bw, bh, UI_BLACK);
    graphics_draw_text_center(font_big, "Options", 240.0f, by + 14.0f, 1.0f, COLOR_WHITE);

    static const char *labels[5] = { "Resume", "Save", "Save & Quit", "Settings", "Main Menu" };
    static const uint32_t colors[5] = { UI_BLUE, UI_GREEN, UI_RED, UI_ORANGE, UI_RED };
    for (int i = 0; i < 5; i++)
    {
        float y = by + 28.0f + i * 28.0f;
        mouse_register(INPUT_FOCUSED_ZONE_PAUSE_MENU, i, bx + 20.0f, y, bw - 40.0f, 22.0f);
        game_draw_ui_button(bx + 20.0f, y, bw - 40.0f, 22.0f, colors[i], g_game_state.highlighted_item == i);
        ui_button_label(font_big, labels[i], bx + 20.0f, y, bw - 40.0f, 22.0f, 2.0f, COLOR_WHITE);
    }
}

void game_draw_settings_menu()
{
    g_mouse_hit_count = 0;
    graphics_draw_solid_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 0x88000000);

    float box_w = 300.0f;
    float box_h = 256.0f;
    float box_x = (480.0f - box_w) / 2.0f;
    float box_y = (272.0f - box_h) / 2.0f;

    ui_rounded_quad(box_x - 2.0f, box_y - 2.0f, box_w + 4.0f, box_h + 4.0f, UI_FRAME);
    ui_rounded_quad(box_x, box_y, box_w, box_h, UI_BLACK);

    graphics_draw_text_center(font_big, "Settings", 240.0f, box_y + 14.0f, 2.0f, COLOR_WHITE);

    const char *labels[] = { "Audio", "Music Vol", "SFX Vol", "Card Motion", "Debug Tools", "Score Speed", "Ante Scaling", "Cursor", "Screen", "Stake Stickers", "Language", "Video", "Back" };
    char values[13][24];
    strcpy(values[0], g_settings.audio ? "On" : "Off");
    sprintf(values[1], "%d", g_settings.music_volume);
    sprintf(values[2], "%d", g_settings.sfx_volume);
    strcpy(values[3], g_settings.move_cards ? "On" : "Off");
    strcpy(values[4], g_settings.debug_tools ? "On" : "Off");
    sprintf(values[5], "%d", g_settings.speed);
    sprintf(values[6], "%d", g_settings.ante_score_scaling);
    strcpy(values[7], g_settings.cursor == 0 ? "Mouse" : (g_settings.cursor == 1 ? "Square" : "None"));
    strcpy(values[8], g_settings.screen ? "Fill" : "4:3");
    strcpy(values[9], g_settings.stake_stickers ? "On" : "Off");
    strcpy(values[10], g_language ? "Espa\244ol" : "English");
    strcpy(values[11], graphics_get_signal() == 2 ? "PAL 50 Hz" : "NTSC 60 Hz");
    values[12][0] = '\0';

    for (int i = 0; i < 13; i++)
    {
        float y = box_y + 32.0f + 16.0f * i;
        mouse_register(INPUT_FOCUSED_ZONE_SETTINGS_MENU, i, box_x + 10.0f, y - 3.0f, box_w - 20.0f, 14.0f);
        uint32_t color = (g_game_state.highlighted_item == i) ? COLOR_TEXT_YELLOW : COLOR_WHITE;
        graphics_draw_text(font_small, labels[i], box_x + 24.0f, y, 1.0f, color);
        if (values[i][0] != '\0')
        {
            graphics_draw_text_center(font_small, values[i], box_x + box_w - 58.0f, y + 4.0f, 1.0f, color);
        }
    }
}

static void game_menu_assets_load()
{
    tex_menu_logo = graphics_load_texture("resources/textures/1x/balatro.png", 0, 0);
    for (int i = 0; i < 8; i++)
    {
        char name[16];
        sprintf(name, "menu_bg%d", i);
        tex_menu_bg[i] = graphics_load_texture(name, 0, 0);
    }
    g_menu_assets_loaded = true;
}

static void game_menu_assets_unload()
{
    if (tex_menu_logo >= 0) graphics_destroy_texture(tex_menu_logo);
    tex_menu_logo = -1;
    for (int i = 0; i < 8; i++)
    {
        if (tex_menu_bg[i] >= 0) graphics_destroy_texture(tex_menu_bg[i]);
        tex_menu_bg[i] = -1;
    }
    g_menu_assets_loaded = false;
}

static void game_draw_menu_background()
{
    float t = g_game_counter * (1.0f / 6.0f);
    int step = (int)t;
    float frac = t - (float)step;
    int c0 = step % 14, c1 = (step + 1) % 14;
    int a = c0 < 8 ? c0 : 14 - c0;
    int b = c1 < 8 ? c1 : 14 - c1;

    if (tex_menu_bg[a] < 0 || tex_menu_bg[b] < 0)
    {
        graphics_draw_solid_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), UI_BLACK);
        return;
    }
    graphics_set_texture(tex_menu_bg[a], GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 1, 1, 190, 106, COLOR_WHITE);
    if (b != a)
    {
        graphics_set_texture(tex_menu_bg[b], GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 1, 1, 190, 106, 0x00FFFFFF | ((uint32_t)(frac * 255.0f) << 24));
    }
}

static void game_draw_menu_card(float cx, float cy)
{
    float w = 54.0f, h = 72.0f;
    float x = cx - w / 2.0f, y = cy - h / 2.0f + sinf(g_game_counter * 0.04f) * 2.0f;
    float ang = sinf(g_game_counter * 0.025f) * 0.03f;

    graphics_set_no_texture();
    graphics_draw_solid_quad(x + 3.0f, y + 4.0f, w, h, 0x44000000);
    graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_rotated_quad(x, y, w, h, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].x, g_enhancement_tex_coords[CARD_ENHANCEMENT_NONE].y,
        TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, ang);
    graphics_set_texture(tex_deck2, GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_rotated_quad(x, y, w, h, 1 + (TEXTURE_CARD_WIDTH + 2) * (CARD_RANK_ACE - 7), 1 + (TEXTURE_CARD_HEIGHT + 2) * CARD_SUIT_SPADES,
        TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE, ang);
}

void game_draw_title_menu()
{
    game_draw_menu_background();

    if (tex_menu_logo >= 0)
    {
        graphics_set_texture(tex_menu_logo, GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_quad(94, 12, 291, 189, 0, 0, 333, 216, COLOR_WHITE);
        game_draw_menu_card(240.0f, 106.0f);
    }
    else
    {
        graphics_draw_text_center(font_big, "Balatro", 240.0f, 100.0f, 3.0f, COLOR_WHITE);
    }

    graphics_set_no_texture();
    graphics_draw_text(font_small, "PS2 port", 452.0f - graphics_get_text_width(font_small, "PS2 port", 1.0f), 14.0f, 1.0f, COLOR_LIGHT_GREY_2);

    ui_rounded_quad(34.0f, 220.0f, 56.0f, 40.0f, ui_shade(UI_BLACK, 0.6f));
    ui_rounded_quad(34.0f, 218.0f, 56.0f, 40.0f, UI_BLACK);
    graphics_draw_text_center(font_small, "Profile", 62.0f, 227.0f, 1.0f, COLOR_LIGHT_GREY_2);
    ui_rounded_quad(40.0f, 236.0f, 44.0f, 16.0f, UI_GREY);
    graphics_draw_text_center(font_small, "P1", 62.0f, 244.0f, 1.0f, COLOR_WHITE);

    ui_rounded_quad(101.0f, 216.0f, 285.0f, 44.0f, ui_shade(UI_BLACK, 0.6f));
    ui_rounded_quad(101.0f, 214.0f, 285.0f, 44.0f, UI_BLACK);

    static const char *labels[4] = { "Play", "Options", "Quit", "Collection" };
    static const uint32_t colors[4] = { UI_BLUE, UI_ORANGE, UI_RED, UI_PALE_GREEN };
    static const float xs[4] = { 105.0f, 180.0f, 247.0f, 314.0f };
    static const float ws[4] = { 70.0f, 62.0f, 62.0f, 70.0f };
    for (int i = 0; i < 4; i++)
    {
        float h = i == 0 ? 33.0f : 29.0f;
        float y = i == 0 ? 217.0f : 219.0f;
        bool focused = g_game_state.highlighted_item == i;
        uint32_t color = colors[i];
        float bob = focused ? (((g_game_counter / 20) & 1) ? -1.0f : 0.0f) : 0.0f;
        game_draw_ui_button(xs[i], y + bob, ws[i], h, color, focused);
        mouse_register(INPUT_FOCUSED_ZONE_TITLE_MENU, i, xs[i], y, ws[i], h);
        ui_button_label(font_big, labels[i], xs[i], y + bob, ws[i], h, 2.0f, COLOR_WHITE);
    }
}

static const char *s_deck_names_es[DECK_TYPE_COUNT + 1] = {
    "Red Deck", "Blue Deck", "Yellow Deck", "Green Deck", "Black Deck",
    "Magic Deck", "Nebula Deck", "Ghost Deck", "Abandoned Deck", "Checkered Deck",
    "Zodiac Deck", "Painted Deck", "Anaglyph Deck", "Plasma Deck", "Erratic Deck",
    "Challenge Deck"
};

static void game_draw_play_stat(const char *label, const char *value, float y, uint32_t color)
{
    graphics_draw_text(font_small, label, 207.0f, y, 1.0f, UI_BLACK);
    graphics_draw_text(font_small, value, 309.0f - graphics_get_text_width(font_small, value, 1.0f), y, 1.0f, color);
}

#define CH_LIST_X       131.0f
#define CH_LIST_Y       50.0f
#define CH_LIST_W       92.0f
#define CH_ROW_H        14.0f
#define CH_ROWS         10
#define CH_DETAIL_X     227.0f
#define CH_DETAIL_W     123.0f

static void game_draw_challenges_tab()
{
    int unlocked = profile_get_challenges_unlocked();
    if (unlocked == 0)
    {
        char str[48];
        ui_rounded_quad(CH_LIST_X, CH_LIST_Y, 219.0f, 100.0f, ui_shade(UI_BLACK, 0.55f));
        graphics_draw_text_center(font_small, "Locked challenges", 240.5f, 72.0f, 1.0f, COLOR_WHITE);
        graphics_draw_text_center(font_small, "Win with 5 different Decks", 240.5f, 92.0f, 1.0f, COLOR_LIGHT_GREY_2);
        sprintf(str, "%d/5", MIN(profile_get_decks_won_count(), 5));
        graphics_draw_text_center(font_small, str, 240.5f, 106.0f, 1.0f, UI_ORANGE);
        game_draw_ui_button(188.0f, 201.0f, 104.0f, 20.0f, ui_shade(UI_BLUE, 0.5f), false);
        ui_button_label(font_big, "Play", 188.0f, 201.0f, 104.0f, 20.0f, 2.0f, COLOR_LIGHT_GREY);
        return;
    }
    int sel = CLAMP(g_panel_challenge, 0, CHALLENGE_COUNT - 1);
    bool sel_locked = sel >= unlocked;
    g_panel_challenge_scroll = CLAMP(g_panel_challenge_scroll, 0, CHALLENGE_COUNT - CH_ROWS);

    ui_rounded_quad(CH_LIST_X, CH_LIST_Y, CH_LIST_W, CH_ROW_H * CH_ROWS + 4.0f, ui_shade(UI_BLACK, 0.55f));
    for (int r = 0; r < CH_ROWS; r++)
    {
        int i = g_panel_challenge_scroll + r;
        float y = CH_LIST_Y + 2.0f + r * CH_ROW_H;
        if (i == sel) ui_rounded_quad(CH_LIST_X + 2.0f, y, CH_LIST_W - 4.0f, CH_ROW_H - 1.0f, UI_RED);
        game_draw_text_fit(font_small, i < unlocked ? g_challenges[i].name : "Locked", CH_LIST_X + 5.0f, y + 2.0f, CH_LIST_W - 22.0f, 1.0f, i < unlocked ? COLOR_WHITE : COLOR_LIGHT_GREY);
        if (g_profile.challenges_done & (1u << i))
        {
            ui_rounded_quad(CH_LIST_X + CH_LIST_W - 13.0f, y + 2.0f, 9.0f, 9.0f, UI_GREEN);
            graphics_draw_text_center(font_small, "x", CH_LIST_X + CH_LIST_W - 8.5f, y + 2.0f, 1.0f, COLOR_WHITE);
        }
    }

    ui_rounded_quad(CH_DETAIL_X, CH_LIST_Y, CH_DETAIL_W, CH_ROW_H * CH_ROWS + 4.0f, COLOR_WHITE);
    static char lines[24][256];
    int count = 0;
    if (sel_locked) strcpy(lines[count++], "Complete more challenges to unlock this one");
    else count = game_challenge_describe(sel, lines, 24);
    float y = CH_LIST_Y + 4.0f;
    float limit = CH_LIST_Y + CH_ROW_H * CH_ROWS;
    for (int i = 0; i < count && y < limit; i++)
    {
        char *p = lines[i];
        while (*p && y < limit)
        {
            char buf[96];
            int total = (int)strlen(p), fit = 0;
            for (int k = 1; k <= total && k < 90; k++)
            {
                memcpy(buf, p, k);
                buf[k] = 0;
                if (graphics_get_text_width(font_small, buf, 1.0f) > CH_DETAIL_W - 10.0f) break;
                fit = k;
            }
            int len = fit;
            if (fit < total)
            {
                for (int k = fit; k > 0; k--)
                {
                    if (p[k] == ' ') { len = k; break; }
                }
            }
            if (len <= 0) len = 1;
            memcpy(buf, p, len);
            buf[len] = 0;
            graphics_draw_text(font_small, buf, CH_DETAIL_X + 5.0f, y, 1.0f, UI_BLACK);
            y += 9.0f;
            p += len;
            while (*p == ' ') p++;
        }
        y += 2.0f;
    }

    game_draw_ui_button(188.0f, 201.0f, 104.0f, 20.0f, sel_locked ? ui_shade(UI_BLUE, 0.5f) : UI_BLUE, !sel_locked);
    ui_button_label(font_big, "Play", 188.0f, 201.0f, 104.0f, 20.0f, 2.0f, sel_locked ? COLOR_LIGHT_GREY : COLOR_WHITE);
}

static const char *s_deck_desc_es[DECK_TYPE_COUNT][4] = {
    { "#2+1#- discard", "every round", "", "" },
    { "#3+1#- hand", "every round", "", "" },
    { "Start with", "extra #5$10#-", "", "" },
    { "At end of round:", "#5$2#- per remaining #3Hand#-", "#5$1#- per remaining #2Discard#-", "Earn no #5Interest#-" },
    { "#5+1#- Joker slot", "#3-1#- hand", "every round", "" },
    { "Start with the voucher", "#6Crystal Ball#- and 2 copies", "of #6The Fool", "" },
    { "Start with the voucher", "#7Telescope", "#2-1#- consumable slot", "" },
    { "#6Spectral#- cards can", "appear in the shop,", "start with #6Hex", "" },
    { "Start with no", "#5Face#- cards in", "your deck", "" },
    { "Start with #526#- Spades", "and #526#- Hearts in", "the deck", "" },
    { "Start with the vouchers", "#6Tarot Merchant#-, #7Planet", "#7Merchant#- and #5Overstock", "" },
    { "#5+2#- hand size", "#2-1#- Joker slot", "", "" },
    { "After each Boss Blind,", "gain 1 #5Double Tag", "#2(not yet available)", "" },
    { "Balance #3Chips#- and #2Mult", "when scoring each hand", "#2X2#- base Blind size", "" },
    { "All Ranks and Suits", "in the deck are", "randomized", "" }
};

static const char *s_deck_unlock_es[DECK_TYPE_COUNT] = {
    "Unlocked from the start", "Discover 20 items", "Discover 50 items", "Discover 75 items", "Discover 100 items",
    "Win with the Red Deck", "Win with the Blue Deck", "Win with the Yellow Deck", "Win with the Green Deck", "Win with the Black Deck",
    "Win on Red Stake", "Win on Green Stake", "Win on Black Stake", "Win on Blue Stake", "Win on Orange Stake"
};

#define PANEL_ARROW_Y   73.0f
#define PANEL_ARROW_H   24.0f
#define PANEL_ARROW_LX  130.0f
#define PANEL_ARROW_RX  328.0f
#define PANEL_ARROW_W   20.0f

void game_draw_play_panel()
{
    g_mouse_hit_count = 0;
    graphics_draw_solid_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 0x99000000);

    ui_rounded_quad(124.0f, 15.0f, 234.0f, 237.0f, UI_FRAME);
    ui_rounded_quad(126.0f, 17.0f, 230.0f, 233.0f, UI_BLACK);

    int tab = g_game_state.highlighted_item;
    static const char *tabs[3] = { "New Run", "Continue", "Challenges" };
    static const float tx[3] = { 133.0f, 223.0f, 289.0f };
    static const float tw[3] = { 84.0f, 60.0f, 60.0f };
    for (int i = 0; i < 3; i++)
    {
        mouse_register(INPUT_FOCUSED_ZONE_PLAY_PANEL, i, tx[i], 29.0f, tw[i], 15.0f);
        game_draw_ui_button(tx[i], 29.0f, tw[i], 15.0f, UI_RED, false);
        ui_button_label(font_small, tabs[i], tx[i], 29.0f, tw[i], 15.0f, 1.0f, COLOR_WHITE);
    }
    float tcx = tx[tab] + tw[tab] * 0.5f;
    for (int i = 0; i < 4; i++)
    {
        graphics_draw_solid_quad(tcx - (4 - i), 21.0f + i, (4 - i) * 2 + 1, 1.0f, UI_RED);
    }

    if (tab == 0)
    {
        int deck = CLAMP(g_panel_deck, 0, DECK_TYPE_COUNT - 1);
        bool unlocked = profile_is_deck_unlocked(deck);

        game_draw_ui_button(PANEL_ARROW_LX, PANEL_ARROW_Y, PANEL_ARROW_W, PANEL_ARROW_H, UI_BLUE, false);
        ui_button_label(font_big, "<", PANEL_ARROW_LX, PANEL_ARROW_Y, PANEL_ARROW_W, PANEL_ARROW_H, 2.0f, COLOR_WHITE);
        game_draw_ui_button(PANEL_ARROW_RX, PANEL_ARROW_Y, PANEL_ARROW_W, PANEL_ARROW_H, UI_BLUE, false);
        ui_button_label(font_big, ">", PANEL_ARROW_RX, PANEL_ARROW_Y, PANEL_ARROW_W, PANEL_ARROW_H, 2.0f, COLOR_WHITE);

        ui_rounded_quad(154.0f, 52.0f, 172.0f, 60.0f, ui_shade(UI_BLACK, 0.55f));
        game_draw_deck_back_preview(deck, 160.0f, 56.0f, 38.0f, 51.0f, COLOR_WHITE);
        ui_rounded_quad(204.0f, 58.0f, 116.0f, 16.0f, UI_BLACK);
        game_draw_text_fit_center_min(font_small, s_deck_names_es[deck], 262.0f, 66.0f, 112.0f, 1.0f, 0.75f, unlocked ? COLOR_WHITE : COLOR_LIGHT_GREY);
        char count[16];
        sprintf(count, "%d/%d", deck + 1, DECK_TYPE_COUNT);
        graphics_draw_text_center(font_small, count, 262.0f, 88.0f, 1.0f, COLOR_LIGHT_GREY);
        if (!unlocked) graphics_draw_text_center(font_small, "Locked", 262.0f, 101.0f, 1.0f, COLOR_LIGHT_RED);

        ui_rounded_quad(146.0f, 116.0f, 188.0f, 54.0f, COLOR_WHITE);
        if (unlocked)
        {
            for (int i = 0; i < 4; i++)
            {
                if (s_deck_desc_es[deck][i][0] == '\0') continue;
                graphics_draw_text_formatted_center(font_small, s_deck_desc_es[deck][i], NULL, 240.0f, 125.0f + i * 11.0f, 1.0f, UI_BLACK);
            }
        }
        else
        {
            char progress[32];
            game_get_deck_progress_text(deck, progress);
            graphics_draw_text_center(font_small, s_deck_unlock_es[deck], 240.0f, 131.0f, 1.0f, UI_BLACK);
            graphics_draw_text_center(font_small, progress, 240.0f, 147.0f, 1.0f, UI_RED);
        }

        int stake = CLAMP(g_panel_stake, 1, profile_get_deck_max_stake(deck)) - 1;
        ui_rounded_quad(146.0f, 175.0f, 188.0f, 24.0f, ui_shade(UI_BLACK, 0.55f));
        ui_rounded_quad(150.0f, 180.0f, 14.0f, 14.0f, COLOR_WHITE);
        ui_rounded_quad(153.0f, 183.0f, 8.0f, 8.0f, s_stake_colors[stake]);
        graphics_draw_text(font_small, s_stake_names_es[stake], 170.0f, 177.0f, 1.0f, COLOR_WHITE);
        game_draw_text_fit(font_small, s_stake_desc_es[stake], 170.0f, 187.0f, 140.0f, 1.0f, COLOR_LIGHT_GREY_2);
        if (profile_get_deck_max_stake(deck) > 1)
        {
            for (int i = 0; i < 3; i++)
            {
                graphics_draw_solid_quad(325.0f - i, 179.0f + i, 1.0f + i * 2, 1.0f, stake < profile_get_deck_max_stake(deck) - 1 ? COLOR_WHITE : COLOR_LIGHT_GREY);
                graphics_draw_solid_quad(325.0f - i, 193.0f - i, 1.0f + i * 2, 1.0f, stake > 0 ? COLOR_WHITE : COLOR_LIGHT_GREY);
            }
        }

        game_draw_ui_button(188.0f, 201.0f, 104.0f, 20.0f, unlocked ? UI_BLUE : ui_shade(UI_BLUE, 0.5f), unlocked);
        ui_button_label(font_big, "Play", 188.0f, 201.0f, 104.0f, 20.0f, 2.0f, unlocked ? COLOR_WHITE : COLOR_LIGHT_GREY);
    }
    else if (tab == 2)
    {
        game_draw_challenges_tab();
    }
    else
    {
        ui_rounded_quad(165.0f, 57.0f, 152.0f, 76.0f, ui_shade(UI_BLACK, 0.55f));
        if (g_play_info_valid)
        {
            int type = CLAMP(g_play_info.deck_type, 0, DECK_TYPE_CHALLENGE);
            graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
            graphics_draw_quad(169.0f, 65.0f, 30.0f, 40.0f,
                1 + g_deck_types[type].u * (TEXTURE_CARD_WIDTH + 2), 1 + g_deck_types[type].v * (TEXTURE_CARD_HEIGHT + 2),
                TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE);

            ui_rounded_quad(203.0f, 60.0f, 109.0f, 14.0f, UI_BLACK);
            game_draw_text_fit_center_min(font_small, s_deck_names_es[type], 257.5f, 67.0f, 105.0f, 1.0f, 0.75f, COLOR_WHITE);

            ui_rounded_quad(203.0f, 76.0f, 109.0f, 53.0f, COLOR_WHITE);
            char str[24];
            sprintf(str, "%d", g_play_info.round);
            game_draw_play_stat("Round", str, 79.0f, UI_RED);
            sprintf(str, "%d", g_play_info.ante);
            game_draw_play_stat("Ante", str, 92.0f, UI_BLUE);
            sprintf(str, "$%d", g_play_info.wealth);
            game_draw_play_stat("Money", str, 105.0f, UI_ORANGE);
            game_draw_format_score_value(str, sizeof(str), g_play_info.best_score);
            game_draw_play_stat("Best Hand", str, 118.0f, UI_RED);
        }
        else
        {
            graphics_draw_text_center(font_small, "No saved run", 241.0f, 82.0f, 1.0f, COLOR_LIGHT_GREY_2);
            graphics_draw_text_center(font_small, "guardada", 241.0f, 94.0f, 1.0f, COLOR_LIGHT_GREY_2);
        }

        ui_rounded_quad(165.0f, 139.0f, 152.0f, 40.0f, ui_shade(UI_BLACK, 0.55f));
        ui_rounded_quad(170.0f, 152.0f, 16.0f, 16.0f, COLOR_WHITE);
        ui_rounded_quad(174.0f, 156.0f, 8.0f, 8.0f, UI_GREY);
        int saved_stake = CLAMP(g_play_info_valid ? g_play_info.stake : 1, 1, STAKE_COUNT) - 1;
        ui_rounded_quad(174.0f, 156.0f, 8.0f, 8.0f, s_stake_colors[saved_stake]);
        bool saved_challenge = g_play_info_valid && g_play_info.challenge > 0;
        game_draw_text_fit_center_min(font_small, saved_challenge ? g_challenges[g_play_info.challenge - 1].name : s_stake_names_es[saved_stake], 250.0f, 146.0f, 118.0f, 1.0f, 0.75f, COLOR_WHITE);
        ui_rounded_quad(192.0f, 153.0f, 120.0f, 20.0f, COLOR_WHITE);
        game_draw_text_fit_center_min(font_small, saved_challenge ? "Challenge" : s_stake_desc_es[saved_stake], 252.0f, 163.0f, 114.0f, 1.0f, 0.75f, UI_BLACK);

        game_draw_ui_button(188.0f, 190.0f, 104.0f, 22.0f, g_play_info_valid ? UI_BLUE : ui_shade(UI_BLUE, 0.5f), g_play_info_valid);
        ui_button_label(font_big, "Play", 188.0f, 190.0f, 104.0f, 22.0f, 2.0f, g_play_info_valid ? COLOR_WHITE : COLOR_LIGHT_GREY);
    }

    game_draw_ui_button(131.0f, 228.0f, 219.0f, 13.0f, UI_ORANGE, false);
    ui_button_label(font_small, "Back", 131.0f, 228.0f, 219.0f, 13.0f, 1.0f, COLOR_WHITE);
}

static void game_draw_deck_back_preview(int deck_type, float x, float y, float w, float h, uint32_t color)
{
    int u = g_deck_types[deck_type].u;
    int v = g_deck_types[deck_type].v;
    if (!profile_is_deck_unlocked(deck_type))
    {
        u = 4;
        v = 0;
    }

    graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_quad(
        x, y, w, h,
        1 + u * (TEXTURE_CARD_WIDTH + 2),
        1 + v * (TEXTURE_CARD_HEIGHT + 2),
        TEXTURE_CARD_WIDTH,
        TEXTURE_CARD_HEIGHT,
        color);
    if (w >= 30.0f && profile_is_deck_unlocked(deck_type)) game_draw_stake_sticker(profile_get_deck_stake(deck_type), x, y, w, h);
}

static void game_get_deck_progress_text(int deck_type, char *dst)
{
    int discovered = profile_get_discovered_items_count();

    switch (deck_type)
    {
        case DECK_TYPE_RED:
            strcpy(dst, "Unlocked");
            break;
        case DECK_TYPE_BLUE:
            sprintf(dst, T("Items %d/20"), MIN(discovered, 20));
            break;
        case DECK_TYPE_YELLOW:
            sprintf(dst, T("Items %d/50"), MIN(discovered, 50));
            break;
        case DECK_TYPE_GREEN:
            sprintf(dst, T("Items %d/75"), MIN(discovered, 75));
            break;
        case DECK_TYPE_BLACK:
            sprintf(dst, T("Items %d/100"), MIN(discovered, 100));
            break;
        case DECK_TYPE_MAGIC:
            sprintf(dst, T("Red win %d/1"), (g_profile.won_decks & (1u << DECK_TYPE_RED)) ? 1 : 0);
            break;
        case DECK_TYPE_NEBULA:
            sprintf(dst, T("Blue win %d/1"), (g_profile.won_decks & (1u << DECK_TYPE_BLUE)) ? 1 : 0);
            break;
        case DECK_TYPE_GHOST:
            sprintf(dst, T("Yellow win %d/1"), (g_profile.won_decks & (1u << DECK_TYPE_YELLOW)) ? 1 : 0);
            break;
        case DECK_TYPE_ABANDONED:
            sprintf(dst, T("Green win %d/1"), (g_profile.won_decks & (1u << DECK_TYPE_GREEN)) ? 1 : 0);
            break;
        case DECK_TYPE_CHECKERED:
            sprintf(dst, T("Black win %d/1"), (g_profile.won_decks & (1u << DECK_TYPE_BLACK)) ? 1 : 0);
            break;
        case DECK_TYPE_ZODIAC:
            sprintf(dst, T("Stake %d/2"), MIN(g_profile.highest_stake_win, 2));
            break;
        case DECK_TYPE_PAINTED:
            sprintf(dst, T("Stake %d/3"), MIN(g_profile.highest_stake_win, 3));
            break;
        case DECK_TYPE_ANAGLYPH:
            sprintf(dst, T("Stake %d/4"), MIN(g_profile.highest_stake_win, 4));
            break;
        case DECK_TYPE_PLASMA:
            sprintf(dst, T("Stake %d/5"), MIN(g_profile.highest_stake_win, 5));
            break;
        case DECK_TYPE_ERRATIC:
            sprintf(dst, T("Stake %d/7"), MIN(g_profile.highest_stake_win, 7));
            break;
        default:
            strcpy(dst, "");
            break;
    }
}

void game_draw_deck_select()
{
    graphics_clear(COLOR_BACKGROUND);

    graphics_draw_solid_quad(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, COLOR_BACKGROUND_2);
    graphics_draw_text_center(font_big, "Choose Deck", SCREEN_WIDTH / 2.0f, 10.0f, 1.0f, COLOR_WHITE);
    char summary[32];
    sprintf(summary, T("Items %d"), profile_get_discovered_items_count());
    graphics_draw_text(font_small, summary, 390.0f, 12.0f, 1.0f, COLOR_LIGHT_GREY);

    int selected = CLAMP(g_game_state.highlighted_item, 0, DECK_TYPE_COUNT - 1);
    for (int i = 0; i < DECK_TYPE_COUNT; i++)
    {
        int col = i % 3;
        int row = i / 3;
        float x = 24.0f + col * 144.0f;
        float y = 34.0f + row * 30.0f;
        bool unlocked = profile_is_deck_unlocked(i);
        uint32_t box_color = (selected == i) ? COLOR_DARK_GREY : COLOR_DARK_GREY_2;
        uint32_t text_color = unlocked ? COLOR_WHITE : COLOR_LIGHT_GREY;

        graphics_draw_solid_quad(x, y, 128.0f, 24.0f, box_color);
        if (selected == i)
        {
            graphics_draw_solid_quad(x - 2.0f, y - 2.0f, 132.0f, 2.0f, COLOR_TEXT_YELLOW);
            graphics_draw_solid_quad(x - 2.0f, y + 24.0f, 132.0f, 2.0f, COLOR_TEXT_YELLOW);
            graphics_draw_solid_quad(x - 2.0f, y, 2.0f, 24.0f, COLOR_TEXT_YELLOW);
            graphics_draw_solid_quad(x + 128.0f, y, 2.0f, 24.0f, COLOR_TEXT_YELLOW);
        }
        game_draw_deck_back_preview(i, x + 5.0f, y + 3.0f, 12.0f, 16.0f, unlocked ? COLOR_WHITE : COLOR_WHITE);
        graphics_draw_text_center(font_small, g_deck_types[i].name, x + 64.0f, y + 5.0f, 1.0f, text_color);
        if (!unlocked)
        {
            graphics_draw_text_center(font_small, "Locked", x + 64.0f, y + 15.0f, 1.0f, COLOR_LIGHT_RED);
        }
    }

    float info_x = 24.0f;
    float info_y = 194.0f;
    bool unlocked = profile_is_deck_unlocked(selected);
    graphics_draw_solid_quad(info_x, info_y, SCREEN_WIDTH - 48.0f, 56.0f, COLOR_DARK_GREY_2);
    game_draw_deck_back_preview(selected, info_x + 8.0f, info_y + 5.0f, 34.0f, 46.0f, COLOR_WHITE);

    char progress[32];
    game_get_deck_progress_text(selected, progress);

    graphics_draw_text(font_small, g_deck_types[selected].name, info_x + 50.0f, info_y + 6.0f, 1.0f, unlocked ? COLOR_TEXT_YELLOW : COLOR_LIGHT_GREY);
    for (int i = 0; i < 3; i++)
    {
        if (g_deck_types[selected].effect_lines[i][0] != '\0')
        {
            graphics_draw_text(font_small, g_deck_types[selected].effect_lines[i], info_x + 50.0f, info_y + 20.0f + i * 10.0f, 1.0f, COLOR_WHITE);
        }
    }

    graphics_draw_text(font_small, progress, info_x + 238.0f, info_y + 8.0f, 1.0f, unlocked ? COLOR_LIGHT_BLUE : COLOR_LIGHT_RED);
    graphics_draw_text(font_small, unlocked ? "X Start  O Back" : g_deck_types[selected].unlock_line, info_x + 238.0f, info_y + 30.0f, 1.0f, unlocked ? COLOR_LIGHT_GREY : COLOR_LIGHT_RED);
    if (g_settings.debug_tools)
    {
        graphics_draw_text(font_small, "DBG L+R+X tier  L+R+O reset", 186.0f, 254.0f, 1.0f, COLOR_LIGHT_GREY);
    }
}

static void game_draw_read_button(float hint_left, float hint_top)
{
    float x = hint_left + CARD_HINT_WIDTH + 5.0f;
    if (x + 66.0f > SCREEN_WIDTH) x = hint_left - 71.0f;
    g_read_btn_x = x;
    g_read_btn_y = hint_top + 4.0f;
    g_read_btn_valid = true;
}

static void game_draw_read_button_layer()
{
    if (!g_read_btn_valid || g_read_open) return;
    float x = g_read_btn_x, y = g_read_btn_y + sinf(g_game_counter * 0.12f) * 2.0f;
    game_draw_ui_button(x, y, 66.0f, 16.0f, UI_BLUE, false);
    ui_button_label(font_big, "Read text", x, y, 66.0f, 16.0f, 1.0f, COLOR_WHITE);
    graphics_draw_text_center(font_small, "SELECT", x + 33.0f, y + 25.0f, 1.0f, COLOR_LIGHT_GREY_2);
}

static void game_draw_read_text()
{
    if (!g_read_open) return;

    const char *title = "";
    const char *lines[8];
    char buf[4][48];
    int n = 0;

    switch (g_read_kind)
    {
        case 1:
        {
            struct Joker *joker = (struct Joker *)g_read_item;
            struct JokerType *type = &g_joker_types[joker->type];
            title = type->name;
            for (int i = 0; i < HINT_JOKER_TYPE_LENGTH && n < 6 && type->hint_lines[i][0] != '\0'; i++) lines[n++] = type->hint_lines[i];
            if (joker->edition != CARD_EDITION_BASE) lines[n++] = g_edition_hint[joker->edition];
            lines[n++] = g_rarity_hint[type->rarity];
            break;
        }
        case 2:
        {
            struct Tarot *tarot = (struct Tarot *)g_read_item;
            title = g_tarot_types[tarot->type].name;
            for (int i = 0; i < HINT_TAROT_TYPE_LENGTH && n < 8 && g_tarot_types[tarot->type].hint_lines[i][0] != '\0'; i++) lines[n++] = g_tarot_types[tarot->type].hint_lines[i];
            break;
        }
        case 3:
        {
            struct Planet *planet = (struct Planet *)g_read_item;
            struct PlanetType *type = &g_planet_types[planet->type];
            title = type->name;
            sprintf(buf[0], T("[lvl.%d] Level Up"), g_game_state.poker_hand_level[type->poker_hand]);
            sprintf(buf[1], "#5%s", g_poker_hand_names[type->poker_hand]);
            sprintf(buf[2], T("#2+%d#- Mult and"), type->mult);
            sprintf(buf[3], T("#3+%d#- chips"), type->chips);
            for (int i = 0; i < 4; i++) lines[n++] = buf[i];
            break;
        }
        case 4:
        {
            struct Spectral *spectral = (struct Spectral *)g_read_item;
            title = g_spectral_types[spectral->type].name;
            for (int i = 0; i < HINT_SPECTRAL_TYPE_LENGTH && n < 8 && g_spectral_types[spectral->type].hint_lines[i][0] != '\0'; i++) lines[n++] = g_spectral_types[spectral->type].hint_lines[i];
            break;
        }
        case 5:
        {
            const struct VoucherType *vt = &g_voucher_types[(int)(intptr_t)g_read_item];
            title = vt->name;
            for (int i = 0; i < HINT_VOUCHER_LENGTH && n < 6 && vt->hint_lines[i][0] != '\0'; i++) lines[n++] = vt->hint_lines[i];
            break;
        }
        default:
            g_read_open = false;
            return;
    }

    g_mouse_hit_count = 0;
    graphics_draw_solid_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 0xB0000000);

    float pw = 360.0f, ph = 54.0f + n * 24.0f + 18.0f;
    float px = (SCREEN_WIDTH - pw) / 2.0f, py = (SCREEN_HEIGHT - ph) / 2.0f;
    ui_rounded_quad(px - 2.0f, py - 2.0f, pw + 4.0f, ph + 4.0f, UI_FRAME);
    ui_rounded_quad(px, py, pw, ph, COLOR_WHITE);
    ui_rounded_quad(px, py, pw, 34.0f, UI_BLACK);
    game_draw_text_fit_center_min(font_big, title, SCREEN_WIDTH / 2.0f, py + 17.0f, pw - 20.0f, 2.0f, 1.0f, COLOR_WHITE);

    for (int i = 0; i < n; i++)
    {
        graphics_draw_text_formatted_center(font_big, lines[i], g_read_item, SCREEN_WIDTH / 2.0f, py + 54.0f + i * 24.0f, 2.0f, COLOR_BLACK);
    }
    graphics_draw_text_center(font_small, "Close (O)", SCREEN_WIDTH / 2.0f, py + ph - 10.0f, 1.0f, UI_GREY);
}

static void game_draw_mouse_arrow(float x, float y)
{
    static const uint8_t w[14] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 5, 5, 3 };
    graphics_draw_solid_quad(x - 1.0f, y - 1.0f, 3.0f, 1.0f, COLOR_BLACK);
    for (int r = 0; r < 14; r++)
    {
        graphics_draw_solid_quad(x - 1.0f, y + r, w[r] + 2.0f, 1.0f, COLOR_BLACK);
    }
    graphics_draw_solid_quad(x - 1.0f, y + 14.0f, 5.0f, 1.0f, COLOR_BLACK);
    for (int r = 0; r < 14; r++)
    {
        graphics_draw_solid_quad(x, y + r, (float)w[r], 1.0f, COLOR_WHITE);
    }
}

static void game_draw_cursor()
{
    static float cx = 0.0f, cy = 0.0f, vx = 0.0f, vy = 0.0f;
    static bool shown = false;

    if (g_settings.cursor == 0)
    {
        g_cursor_active = false;
        shown = false;
        if (g_mouse.active && !g_read_open) game_draw_mouse_arrow(g_mouse.x, g_mouse.y);
        return;
    }

    if (!g_cursor_active || g_settings.cursor != 1 || g_read_open)
    {
        shown = false;
        g_cursor_active = false;
        return;
    }

    float tx = g_cursor_tx, ty = g_cursor_ty - 18.0f;
    if (ty < 2.0f) ty = 2.0f;
    if (!shown)
    {
        cx = tx;
        cy = ty;
        vx = vy = 0.0f;
        shown = true;
    }

    const float e = 0.4346f, k = 0.3298f;
    vx = CLAMP(e * vx + k * (tx - cx), -30.0f, 30.0f);
    vy = CLAMP(e * vy + k * (ty - cy), -30.0f, 30.0f);
    cx += vx;
    cy += vy;

    float x = cx - 7.0f, y = cy + sinf(g_game_counter * 0.15f) * 1.5f;
    graphics_draw_solid_quad(x - 1.0f, y - 1.0f, 16.0f, 16.0f, COLOR_BLACK);
    graphics_draw_solid_quad(x, y, 14.0f, 14.0f, COLOR_WHITE);
    g_cursor_active = false;
}

static const uint32_t s_boss_colours[BOSS_BLIND_COUNT] = {
    0xa84024, 0xb95b08, 0x5186a8, 0x8a59a5, 0x50bf7c, 0x6865f3, 0xb9cb92, 0x3e85bd, 0xefc03c, 0xb95c96,
    0xc6e0eb, 0xa9a295, 0x575757, 0x4b71e4, 0xae718e, 0x709284, 0x439a4f, 0x7e6752, 0x5c6e31, 0xac9db4,
    0xb52d2d, 0xe56a2f, 0x6a3847, 0xfda200, 0x56a786, 0x8a71e1, 0xac3232, 0x009cfd
};

// Background colours: 0-2 main (colour_1), 3-5 light (colour_2), 6-8 dark (colour_3), 9 contrast
static float g_bg_cur[10], g_bg_tgt[10];
static bool g_bg_ready = false;

static void game_bg_hex(uint32_t hex, float *out)
{
    out[0] = ((hex >> 16) & 0xFF) / 255.0f;
    out[1] = ((hex >> 8) & 0xFF) / 255.0f;
    out[2] = (hex & 0xFF) / 255.0f;
}

static void game_bg_target(const float *n, const float *s, const float *t, float contrast)
{
    for (int i = 0; i < 3; i++)
    {
        if (s && t)
        {
            g_bg_tgt[3 + i] = n[i];
            g_bg_tgt[0 + i] = s[i];
            g_bg_tgt[6 + i] = t[i];
        }
        else
        {
            g_bg_tgt[3 + i] = n[i] * 1.3f;
            g_bg_tgt[6 + i] = n[i] * (s ? 0.4f : 0.7f);
            g_bg_tgt[0 + i] = s ? s[i] : n[i] * 0.9f;
        }
    }
    g_bg_tgt[9] = contrast;
}

static void game_bg_choose()
{
    static const float black[3] = { 0.2157f, 0.2588f, 0.2667f };
    float n[3], s[3], t[3], dk[3], boss[3], red[3], blue[3];
    for (int i = 0; i < 3; i++) dk[i] = black[i] * 0.8f;
    game_bg_hex(0xFE5F55, red);
    game_bg_hex(0x009dff, blue);

    int stage = g_game_state.stage == GAME_STAGE_PAUSE_MENU ? g_game_state.previous_stage : g_game_state.stage;
    bool booster = stage == GAME_STAGE_SHOP && (g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_BOOSTER_HAND || g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_BOOSTER_NO_HAND);

    if (booster)
    {
        switch (g_game_state.shop.opened_booster.type)
        {
            case BOOSTER_PACK_TYPE_ARCANA: game_bg_hex(0x8867a5, n); game_bg_target(n, dk, NULL, 1.5f); return;
            case BOOSTER_PACK_TYPE_SPECTRAL: game_bg_hex(0x4584fa, n); game_bg_target(n, dk, NULL, 2.0f); return;
            case BOOSTER_PACK_TYPE_STANDARD: game_bg_target(dk, red, NULL, 3.0f); return;
            case BOOSTER_PACK_TYPE_BUFFOON: game_bg_hex(0xff9a00, n); game_bg_target(n, black, NULL, 2.0f); return;
            case BOOSTER_PACK_TYPE_CELESTIAL: game_bg_target(black, NULL, NULL, 3.0f); return;
        }
    }

    if (stage == GAME_STAGE_INGAME && g_game_state.blind == GAME_BLIND_BOSS)
    {
        int type = CLAMP(g_game_state.boss_blind_type, 0, BOSS_BLIND_COUNT - 1);
        if (g_boss_blind_types[type].showdown)
        {
            for (int i = 0; i < 3; i++) t[i] = black[i] * 0.6f;
            game_bg_target(blue, red, t, 3.0f);
            return;
        }
        game_bg_hex(s_boss_colours[type], boss);
        for (int i = 0; i < 3; i++)
        {
            float mixed = boss[i] * 0.3f + black[i] * 0.7f;
            n[i] = mixed * 0.9f + 0.1f;
        }
        game_bg_target(n, boss, NULL, 2.0f);
        return;
    }

    game_bg_hex(0x50846e, n);
    (void)s;
    game_bg_target(n, NULL, NULL, 1.0f);
}

static void game_bg_build_palette()
{
    float contrast = g_bg_cur[9] < 0.5f ? 0.5f : g_bg_cur[9];
    float mod = 0.25f * contrast + 0.5f * 0.35f + 1.2f;
    float k = 0.3f / contrast;
    uint32_t pal[256];

    for (int i = 0; i < 256; i++)
    {
        float paint = i / 255.0f * 1.4f * mod;
        paint = paint > 2.0f ? 2.0f : paint;
        float c1p = 1.0f - mod * fabsf(1.0f - paint);
        float c2p = 1.0f - mod * fabsf(paint);
        c1p = c1p < 0.0f ? 0.0f : c1p;
        c2p = c2p < 0.0f ? 0.0f : c2p;
        float c3p = 1.0f - (c1p + c2p > 1.0f ? 1.0f : c1p + c2p);

        uint32_t out = 0xFF000000;
        for (int ch = 0; ch < 3; ch++)
        {
            float v = k * g_bg_cur[ch] + (1.0f - k) * (g_bg_cur[ch] * c1p + g_bg_cur[3 + ch] * c2p + g_bg_cur[6 + ch] * c3p);
            v = v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
            out |= (uint32_t)(v * 255.0f) << (8 * ch);
        }
        pal[i] = out;
    }
    for (int i = 0; i < 8; i++)
    {
        if (tex_game_bg[i] >= 0) graphics_set_palette(tex_game_bg[i], pal);
    }
}

static void game_draw_game_background()
{
    if (tex_game_bg[0] < 0 || tex_game_bg[7] < 0) return;

    game_bg_choose();
    bool changed = !g_bg_ready;
    for (int i = 0; i < 10; i++)
    {
        float delta = g_bg_tgt[i] - g_bg_cur[i];
        if (!g_bg_ready) g_bg_cur[i] = g_bg_tgt[i];
        else if (delta > 0.0005f || delta < -0.0005f)
        {
            g_bg_cur[i] += delta * 0.12f;
            changed = true;
        }
        else g_bg_cur[i] = g_bg_tgt[i];
    }
    g_bg_ready = true;
    if (changed) game_bg_build_palette();

    float t = g_game_counter * (1.0f / 10.0f);
    int step = (int)t;
    float frac = t - (float)step;
    int c0 = step % 14, c1 = (step + 1) % 14;
    int a = c0 < 8 ? c0 : 14 - c0;
    int b = c1 < 8 ? c1 : 14 - c1;

    graphics_set_texture(tex_game_bg[a], GRAPHICS_TEXTURE_FILTER_LINEAR);
    graphics_draw_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 1, 1, 190, 106, COLOR_WHITE);
    if (b != a)
    {
        graphics_set_texture(tex_game_bg[b], GRAPHICS_TEXTURE_FILTER_LINEAR);
        graphics_draw_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 1, 1, 190, 106, 0x00FFFFFF | ((uint32_t)(frac * 255.0f) << 24));
    }
}

int g_coll_tab = 0;

int collection_count(int tab)
{
    static const int counts[5] = { JOKER_TYPE_COUNT, TAROT_TYPE_COUNT, PLANET_TYPE_COUNT, SPECTRAL_TYPE_COUNT, VOUCHER_COUNT };
    return counts[tab];
}

static bool collection_has(int tab, int i)
{
    switch (tab)
    {
        case 0: return (g_profile.discovered_jokers[i / 32] >> (i % 32)) & 1;
        case 1: return (g_profile.discovered_tarots >> i) & 1;
        case 2: return (g_profile.discovered_planets >> i) & 1;
        case 3: return (g_profile.discovered_spectrals >> i) & 1;
        default: return (g_profile.discovered_vouchers >> i) & 1;
    }
}

static void game_draw_plain_hint(const char *title, const char *lines[], int line_count, float card_x, float card_y)
{
    float top = card_y + CARD_HEIGHT + 4.0f;
    float height = CARD_HINT_MIN_HEIGHT + CARD_HINT_LINE_HEIGHT * line_count + 10.0f;
    float left = card_x - CARD_HINT_WIDTH / 2.0f + CARD_WIDTH / 2.0f;
    if (left > SCREEN_WIDTH - CARD_HINT_WIDTH) left = SCREEN_WIDTH - CARD_HINT_WIDTH;
    if (left < 0.0f) left = 0.0f;
    if (top + height > SCREEN_HEIGHT) top = card_y - height - 4.0f;
    graphics_set_texture(-1, -1);
    graphics_draw_quad(left, top, CARD_HINT_WIDTH, height, 0, 0, 0, 0, COLOR_DARK_GREY);
    graphics_draw_quad(left + 2, top + CARD_HINT_MIN_HEIGHT - 12.0f, CARD_HINT_WIDTH - 4, height - CARD_HINT_MIN_HEIGHT + 8.0f, 0, 0, 0, 0, COLOR_WHITE);
    graphics_draw_text_center(font_small, title, left + CARD_HINT_WIDTH / 2.0f, top + 10.0f, 1.0f, COLOR_WHITE);
    for (int i = 0; i < line_count; i++)
        graphics_draw_text_formatted_center(font_small, lines[i], NULL, left + CARD_HINT_WIDTH / 2.0f, top + 14.0f + 12.0f + (CARD_HINT_LINE_HEIGHT * i), 1.0f, COLOR_BLACK);
}

static void game_draw_collection()
{
    static const char *tabs[5] = { "Jokers", "Tarots", "Planets", "Spectrals", "Vouchers" };
    static struct Joker s_joker;
    static struct Tarot s_tarot;
    static struct Planet s_planet;
    static struct Spectral s_spectral;
    static struct DrawObject s_voucher;

    g_mouse_hit_count = 0;
    graphics_draw_solid_quad(0, -graphics_get_bar_height(), SCREEN_WIDTH, SCREEN_HEIGHT + 2.0f * graphics_get_bar_height(), 0x99000000);
    ui_rounded_quad(20.0f, 8.0f, 440.0f, 256.0f, UI_FRAME);
    ui_rounded_quad(22.0f, 10.0f, 436.0f, 252.0f, UI_BLACK);

    for (int t = 0; t < 5; t++)
    {
        bool on = t == g_coll_tab;
        game_draw_ui_button(COLL_TAB_X(t), COLL_TAB_Y, COLL_TAB_W, COLL_TAB_H, on ? UI_RED : UI_GREY, false);
        ui_button_label(font_small, tabs[t], COLL_TAB_X(t), COLL_TAB_Y, COLL_TAB_W, COLL_TAB_H, 1.0f, COLOR_WHITE);
    }

    int tab = g_coll_tab;
    int count = collection_count(tab);
    int sel = g_game_state.highlighted_item;
    if (sel >= count) sel = count - 1;
    int page = sel / COLL_PAGE;
    int found = 0;
    for (int i = 0; i < count; i++) found += collection_has(tab, i);

    const float scale = 0.75f;
    const float cw = CARD_WIDTH * scale, ch = CARD_HEIGHT * scale;
    float sel_x = 0.0f, sel_y = 0.0f;
    for (int i = page * COLL_PAGE; i < count && i < (page + 1) * COLL_PAGE; i++)
    {
        int k = i - page * COLL_PAGE;
        float x = 34.0f + (k % COLL_COLS) * 52.0f;
        float y = 42.0f + (k / COLL_COLS) * 57.0f;
        mouse_register(INPUT_FOCUSED_ZONE_COLLECTION, i, x, y, cw, ch);
        if (i == sel)
        {
            ui_round_rect(x - 2.0f, y - 2.0f, cw + 4.0f, ch + 4.0f, COLOR_WHITE);
            sel_x = x;
            sel_y = y;
        }
        if (!collection_has(tab, i))
        {
            if (tab == 0 && !profile_joker_unlocked(i))
            {
                graphics_set_texture(tex_jokers[1][1], GRAPHICS_TEXTURE_FILTER_LINEAR);
                graphics_draw_quad(x, y, cw, ch, 1 + 1 * (TEXTURE_CARD_WIDTH + 2), 1 + 4 * (TEXTURE_CARD_HEIGHT + 2), TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE);
                continue;
            }
            graphics_set_texture(tex_enhancers, GRAPHICS_TEXTURE_FILTER_LINEAR);
            graphics_draw_quad(x, y, cw, ch, tab == 0 ? 355 : 426, 283, TEXTURE_CARD_WIDTH, TEXTURE_CARD_HEIGHT, COLOR_WHITE);
            continue;
        }
        struct DrawObject *d;
        switch (tab)
        {
            case 0: memset(&s_joker, 0, sizeof(s_joker)); s_joker.type = i; d = &s_joker.draw; break;
            case 1: memset(&s_tarot, 0, sizeof(s_tarot)); s_tarot.type = i; d = &s_tarot.draw; break;
            case 2: memset(&s_planet, 0, sizeof(s_planet)); s_planet.type = i; d = &s_planet.draw; break;
            case 3: memset(&s_spectral, 0, sizeof(s_spectral)); s_spectral.type = i; d = &s_spectral.draw; break;
            default: d = &s_voucher; break;
        }
        game_init_draw_object(d);
        d->scale = scale;
        d->x = d->initial_x = d->final_x = x - (CARD_WIDTH - cw) * 0.5f;
        d->y = d->initial_y = d->final_y = y - (CARD_HEIGHT - ch) * 0.5f;
        switch (tab)
        {
            case 0: s_collection_view = true; game_draw_joker(&s_joker); s_collection_view = false; break;
            case 1: game_draw_tarot(&s_tarot); break;
            case 2: game_draw_planet(&s_planet); break;
            case 3: game_draw_spectral(&s_spectral); break;
            default: game_draw_voucher_art(&s_voucher, i); break;
        }
    }

    char str[48];
    sprintf(str, T("Discovered %d/%d"), found, count);
    graphics_draw_text(font_small, str, 34.0f, 247.0f, 1.0f, COLOR_WHITE);
    sprintf(str, T("Page %d/%d"), page + 1, (count + COLL_PAGE - 1) / COLL_PAGE);
    graphics_draw_text(font_small, str, 446.0f - graphics_get_text_width(font_small, str, 1.0f), 247.0f, 1.0f, COLOR_WHITE);
    graphics_draw_text_center(font_small, "L1/R1 category", 240.0f, 247.0f, 1.0f, COLOR_LIGHT_GREY_2);

    if (tab == 0 && !collection_has(tab, sel))
    {
        float hx = sel_x - (CARD_WIDTH - cw) * 0.5f, hy = sel_y - (CARD_HEIGHT - ch) * 0.5f;
        if (!profile_joker_unlocked(sel))
        {
            char buf[4][40];
            const char *lines[4];
            int n = unlock_get_lines(sel, buf);
            for (int i = 0; i < n; i++) lines[i] = buf[i];
            game_draw_plain_hint("Locked", lines, n, hx, hy);
        }
        else
        {
            const char *src[4] = { "Purchase or use", "this card in an", "unseeded run to", "learn what it does" };
            const char *lines[6];
            int n = T_lines(src, 4, lines, 6);
            game_draw_plain_hint("Not Discovered", lines, n, hx, hy);
        }
    }
    if (collection_has(tab, sel))
    {
        game_cursor_target(sel_x + cw * 0.5f, sel_y);
        switch (tab)
        {
            case 0: memset(&s_joker, 0, sizeof(s_joker)); s_joker.type = sel; game_init_draw_object(&s_joker.draw);
                s_joker.draw.x = sel_x - (CARD_WIDTH - cw) * 0.5f; s_joker.draw.y = sel_y - (CARD_HEIGHT - ch) * 0.5f;
                s_collection_view = true; game_draw_joker_hint(&s_joker); s_collection_view = false; break;
            case 1: memset(&s_tarot, 0, sizeof(s_tarot)); s_tarot.type = sel; game_init_draw_object(&s_tarot.draw);
                s_tarot.draw.x = sel_x - (CARD_WIDTH - cw) * 0.5f; s_tarot.draw.y = sel_y - (CARD_HEIGHT - ch) * 0.5f;
                game_draw_tarot_hint(&s_tarot); break;
            case 2: memset(&s_planet, 0, sizeof(s_planet)); s_planet.type = sel; game_init_draw_object(&s_planet.draw);
                s_planet.draw.x = sel_x - (CARD_WIDTH - cw) * 0.5f; s_planet.draw.y = sel_y - (CARD_HEIGHT - ch) * 0.5f;
                game_draw_planet_hint(&s_planet); break;
            case 3: memset(&s_spectral, 0, sizeof(s_spectral)); s_spectral.type = sel; game_init_draw_object(&s_spectral.draw);
                s_spectral.draw.x = sel_x - (CARD_WIDTH - cw) * 0.5f; s_spectral.draw.y = sel_y - (CARD_HEIGHT - ch) * 0.5f;
                game_draw_spectral_hint(&s_spectral); break;
            default: game_init_draw_object(&s_voucher);
                s_voucher.x = sel_x - (CARD_WIDTH - cw) * 0.5f; s_voucher.y = sel_y - (CARD_HEIGHT - ch) * 0.5f;
                game_draw_voucher_hint(&s_voucher, sel); break;
        }
    }
}

void game_draw()
{
    graphics_begin_draw();
    g_hint_kind = 0;
    g_read_btn_valid = false;
    g_mouse_hit_count = 0;
    if (g_game_state.input_focused_zone != INPUT_FOCUSED_ZONE_YOU_WIN_PANEL && g_game_state.input_focused_zone != INPUT_FOCUSED_ZONE_GAME_OVER_PANEL) g_end_last_zone = -1;

    graphics_clear(COLOR_BACKGROUND_2);

    if (g_game_state.stage == GAME_STAGE_TITLE && !g_menu_assets_loaded) game_menu_assets_load();
    else if (g_game_state.stage != GAME_STAGE_TITLE && g_menu_assets_loaded) game_menu_assets_unload();

    if (g_game_state.stage == GAME_STAGE_TITLE)
    {
        if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_DECK_SELECT)
        {
            game_draw_deck_select();
        }
        else
        {
            game_draw_title_menu();
            if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_PLAY_PANEL)
            {
                game_draw_play_panel();
            }
        }
        if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_SETTINGS_MENU)
        {
            game_draw_settings_menu();
        }
        if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_COLLECTION)
        {
            game_draw_collection();
        }
        game_draw_read_button_layer();
        game_draw_cursor();
        game_draw_debug_info();
        graphics_end_draw();
        return;
    }

    game_draw_game_background();

    int draw_stage = (g_game_state.stage == GAME_STAGE_PAUSE_MENU) ? g_game_state.previous_stage : g_game_state.stage;

    switch (draw_stage)
    {
        case GAME_STAGE_BLINDS:
            game_draw_blind_select();
            break;
        case GAME_STAGE_INGAME:
            game_draw_ingame();
            break;
        case GAME_STAGE_SHOP:
        {
            game_draw_shop();
            break;
        }
    }

    game_draw_ghosts();

    if (g_game_state.sub_stage == GAME_SUBSTAGE_DECK_INFO)
    {
        game_draw_deck_info();
    }

    if (g_game_state.sub_stage == GAME_SUBSTAGE_RUN_INFO)
    {
        game_draw_run_info();
    }

    if (g_game_state.stage == GAME_STAGE_PAUSE_MENU)
    {
        if (g_game_state.input_focused_zone == INPUT_FOCUSED_ZONE_SETTINGS_MENU)
            game_draw_settings_menu();
        else
            game_draw_pause_menu();
    }

    game_draw_read_button_layer();
    game_draw_read_text();
    unlock_draw_toast();
    game_draw_cursor();
    game_draw_debug_info();

    graphics_end_draw();
}

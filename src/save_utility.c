#include <string.h>
#include <stdio.h>
#include <malloc.h>
#include "global.h"

static const char save_key[] = "BALATRO_KEY_001"; // Encryption key for savedata
static char usb_base_path[160] = "mass:/";
static int g_save_dev = SAVE_DEV_NONE;

void save_init_paths(const char *base)
{
    if (strncmp(base, "mass", 4) == 0) snprintf(usb_base_path, sizeof(usb_base_path), "%s", base);
}
static int autosave_exists_cache = -1;

#define MC_RLE_MAGIC "BRLE"

static size_t save_rle_pack(const uint8_t *src, size_t n, uint8_t *dst)
{
    size_t o = 0, i = 0;
    while (i < n)
    {
        size_t run = 1;
        while (i + run < n && src[i + run] == src[i] && run < 130) run++;
        if (run >= 3)
        {
            dst[o++] = (uint8_t)(128 + run - 3);
            dst[o++] = src[i];
            i += run;
            continue;
        }
        size_t start = i, len = 0;
        while (i < n && len < 128)
        {
            if (i + 2 < n && src[i] == src[i + 1] && src[i] == src[i + 2]) break;
            i++;
            len++;
        }
        dst[o++] = (uint8_t)(len - 1);
        memcpy(dst + o, src + start, len);
        o += len;
    }
    return o;
}

static bool save_rle_unpack(const uint8_t *src, size_t n, uint8_t *dst, size_t out_size)
{
    size_t i = 0, o = 0;
    while (i < n && o < out_size)
    {
        uint8_t c = src[i++];
        if (c < 128)
        {
            size_t len = (size_t)c + 1;
            if (i + len > n || o + len > out_size) return false;
            memcpy(dst + o, src + i, len);
            i += len;
            o += len;
        }
        else
        {
            size_t len = (size_t)c - 128 + 3;
            if (i >= n || o + len > out_size) return false;
            memset(dst + o, src[i++], len);
            o += len;
        }
    }
    return o == out_size;
}

static int save_mc_port() { return g_save_dev == SAVE_DEV_MC1 ? 1 : 0; }

void save_set_device(int dev)
{
    g_save_dev = dev;
    autosave_exists_cache = -1;
}

// Returns a 64-byte aligned buffer the caller frees, or NULL.
static void *save_read_all(const char *name, size_t *size)
{
    *size = 0;
    if (g_save_dev == SAVE_DEV_USB)
    {
        char path[192];
        snprintf(path, sizeof(path), "%s%s", usb_base_path, name);
        FILE *file = fopen(path, "rb");
        if (!file) return NULL;
        fseek(file, 0, SEEK_END);
        long len = ftell(file);
        fseek(file, 0, SEEK_SET);
        void *buf = len > 0 ? memalign(64, len) : NULL;
        bool ok = buf && fread(buf, 1, len, file) == (size_t)len;
        fclose(file);
        if (!ok)
        {
            free(buf);
            return NULL;
        }
        *size = len;
        return buf;
    }
    if (g_save_dev != SAVE_DEV_MC0 && g_save_dev != SAVE_DEV_MC1) return NULL;

    size_t stored = 0;
    uint8_t *raw = platform_mc_read(save_mc_port(), name, &stored);
    if (!raw) return NULL;
    if (stored < 8 || memcmp(raw, MC_RLE_MAGIC, 4) != 0)
    {
        *size = stored;
        return raw;
    }
    uint32_t out_size;
    memcpy(&out_size, raw + 4, 4);
    uint8_t *out = out_size > 0 && out_size <= (1u << 22) ? memalign(64, out_size) : NULL;
    bool ok = out && save_rle_unpack(raw + 8, stored - 8, out, out_size);
    free(raw);
    if (!ok)
    {
        free(out);
        return NULL;
    }
    *size = out_size;
    return out;
}

static bool save_write_all(const char *name, const void *data, size_t size)
{
    if (g_save_dev == SAVE_DEV_USB)
    {
        char path[192];
        snprintf(path, sizeof(path), "%s%s", usb_base_path, name);
        FILE *file = fopen(path, "wb");
        if (!file) return false;
        bool ok = fwrite(data, 1, size, file) == size;
        fclose(file);
        return ok;
    }
    if (g_save_dev != SAVE_DEV_MC0 && g_save_dev != SAVE_DEV_MC1) return false;

    uint8_t *packed = memalign(64, size + size / 64 + 64);
    if (!packed) return false;
    memcpy(packed, MC_RLE_MAGIC, 4);
    uint32_t out_size = (uint32_t)size;
    memcpy(packed + 4, &out_size, 4);
    size_t n = 8 + save_rle_pack(data, size, packed + 8);
    bool ok = platform_mc_write(save_mc_port(), name, packed, n);
    free(packed);
    return ok;
}

static void save_remove_file(const char *name)
{
    if (g_save_dev == SAVE_DEV_USB)
    {
        char path[192];
        snprintf(path, sizeof(path), "%s%s", usb_base_path, name);
        remove(path);
    }
    else if (g_save_dev == SAVE_DEV_MC0 || g_save_dev == SAVE_DEV_MC1)
    {
        platform_mc_remove(save_mc_port(), name);
    }
}

#define SAVE_MAGIC "PSPALTRO"
#define SAVE_MAGIC_SIZE 8
#define SAVE_VERSION 3
#define PROFILE_MAGIC "PSPAPROF"
#define PROFILE_VERSION 1

struct SaveHeader
{
    char magic[SAVE_MAGIC_SIZE];
    int version;
    void *base_addr;
    unsigned int state_size;
};

struct ProfileHeader
{
    char magic[SAVE_MAGIC_SIZE];
    int version;
    unsigned int profile_size;
};

int profile_get_discovered_items_count();

static int profile_popcount(uint32_t value)
{
    int count = 0;
    while (value)
    {
        count += value & 1;
        value >>= 1;
    }
    return count;
}

static void profile_init_defaults()
{
    memset(&g_profile, 0, sizeof(g_profile));
    g_profile.unlocked_decks = 1u << DECK_TYPE_RED;
    unlock_default_mask(g_profile.unlocked_jokers);
}

static void profile_update_deck_unlocks()
{
    int discovered = profile_get_discovered_items_count();
    g_profile.unlocked_decks |= 1u << DECK_TYPE_RED;

    if (discovered >= 20) g_profile.unlocked_decks |= 1u << DECK_TYPE_BLUE;
    if (discovered >= 50) g_profile.unlocked_decks |= 1u << DECK_TYPE_YELLOW;
    if (discovered >= 75) g_profile.unlocked_decks |= 1u << DECK_TYPE_GREEN;
    if (discovered >= 100) g_profile.unlocked_decks |= 1u << DECK_TYPE_BLACK;

    if (g_profile.won_decks & (1u << DECK_TYPE_RED)) g_profile.unlocked_decks |= 1u << DECK_TYPE_MAGIC;
    if (g_profile.won_decks & (1u << DECK_TYPE_BLUE)) g_profile.unlocked_decks |= 1u << DECK_TYPE_NEBULA;
    if (g_profile.won_decks & (1u << DECK_TYPE_YELLOW)) g_profile.unlocked_decks |= 1u << DECK_TYPE_GHOST;
    if (g_profile.won_decks & (1u << DECK_TYPE_GREEN)) g_profile.unlocked_decks |= 1u << DECK_TYPE_ABANDONED;
    if (g_profile.won_decks & (1u << DECK_TYPE_BLACK)) g_profile.unlocked_decks |= 1u << DECK_TYPE_CHECKERED;

    if (g_profile.highest_stake_win >= 2) g_profile.unlocked_decks |= 1u << DECK_TYPE_ZODIAC;
    if (g_profile.highest_stake_win >= 3) g_profile.unlocked_decks |= 1u << DECK_TYPE_PAINTED;
    if (g_profile.highest_stake_win >= 4) g_profile.unlocked_decks |= 1u << DECK_TYPE_ANAGLYPH;
    if (g_profile.highest_stake_win >= 5) g_profile.unlocked_decks |= 1u << DECK_TYPE_PLASMA;
    if (g_profile.highest_stake_win >= 7) g_profile.unlocked_decks |= 1u << DECK_TYPE_ERRATIC;
}

bool profile_save()
{
    struct ProfileHeader header;
    memset(&header, 0, sizeof(header));
    memcpy(header.magic, PROFILE_MAGIC, SAVE_MAGIC_SIZE);
    header.version = PROFILE_VERSION;
    header.profile_size = sizeof(g_profile);

    uint8_t buf[sizeof(header) + sizeof(g_profile)];
    memcpy(buf, &header, sizeof(header));
    memcpy(buf + sizeof(header), &g_profile, sizeof(g_profile));
    return save_write_all("profile.bin", buf, sizeof(buf));
}

void profile_load()
{
    profile_init_defaults();

    size_t file_size = 0;
    uint8_t *data = save_read_all("profile.bin", &file_size);
    if (!data)
    {
        profile_save();
        return;
    }

    struct ProfileHeader header;
    unsigned int loaded_size = 0;
    bool ok = file_size >= sizeof(header);
    if (ok) memcpy(&header, data, sizeof(header));
    if (ok &&
        memcmp(header.magic, PROFILE_MAGIC, SAVE_MAGIC_SIZE) == 0 &&
        header.version == PROFILE_VERSION &&
        header.profile_size > 0 && header.profile_size <= sizeof(g_profile))
    {
        ok = file_size >= sizeof(header) + header.profile_size;
        if (ok) memcpy(&g_profile, data + sizeof(header), header.profile_size);
        loaded_size = header.profile_size;
    }
    free(data);

    if (!ok) profile_init_defaults();
    else if (loaded_size <= offsetof(struct Profile, unlocked_jokers))
    {
        unlock_default_mask(g_profile.unlocked_jokers);
        for (int i = 0; i < 5; i++) g_profile.unlocked_jokers[i] |= g_profile.discovered_jokers[i];
    }
    for (int d = 0; d < DECK_TYPE_COUNT; d++)
    {
        if ((g_profile.won_decks & (1u << d)) && g_profile.deck_stake_win[d] == 0) g_profile.deck_stake_win[d] = 1;
        if (g_profile.deck_stake_win[d] > g_profile.highest_stake_win) g_profile.highest_stake_win = g_profile.deck_stake_win[d];
    }
    profile_update_deck_unlocks();
    profile_save();
}

bool profile_is_deck_unlocked(int deck_type)
{
    if (deck_type < 0 || deck_type >= DECK_TYPE_COUNT) return false;
    profile_update_deck_unlocks();
    return (g_profile.unlocked_decks & (1u << deck_type)) != 0;
}

int profile_get_discovered_items_count()
{
    int count = 0;
    for (int i = 0; i < 5; i++) count += profile_popcount(g_profile.discovered_jokers[i]);
    count += profile_popcount(g_profile.discovered_tarots);
    count += profile_popcount(g_profile.discovered_planets);
    count += profile_popcount(g_profile.discovered_spectrals);
    count += profile_popcount(g_profile.discovered_boosters);
    count += profile_popcount(g_profile.discovered_decks);
    return count;
}

void profile_discover_joker(int joker_type)
{
    if (joker_type < 0 || joker_type >= 160) return;
    uint32_t mask = 1u << (joker_type % 32);
    if (!(g_profile.discovered_jokers[joker_type / 32] & mask))
    {
        g_profile.discovered_jokers[joker_type / 32] |= mask;
        profile_update_deck_unlocks();
        profile_save();
    }
}

void profile_discover_tarot(int tarot_type)
{
    if (tarot_type < 0 || tarot_type >= 32) return;
    uint32_t mask = 1u << tarot_type;
    if (!(g_profile.discovered_tarots & mask))
    {
        g_profile.discovered_tarots |= mask;
        profile_update_deck_unlocks();
        profile_save();
        unlock_event(UL_EVT_DISCOVER, 0);
    }
}

void profile_discover_planet(int planet_type)
{
    if (planet_type < 0 || planet_type >= 32) return;
    uint32_t mask = 1u << planet_type;
    if (!(g_profile.discovered_planets & mask))
    {
        g_profile.discovered_planets |= mask;
        profile_update_deck_unlocks();
        profile_save();
        unlock_event(UL_EVT_DISCOVER, 0);
    }
}

void profile_discover_spectral(int spectral_type)
{
    if (spectral_type < 0 || spectral_type >= 32) return;
    uint32_t mask = 1u << spectral_type;
    if (!(g_profile.discovered_spectrals & mask))
    {
        g_profile.discovered_spectrals |= mask;
        profile_update_deck_unlocks();
        profile_save();
    }
}

void profile_discover_booster(int booster_type)
{
    if (booster_type < 0 || booster_type >= 32) return;
    uint32_t mask = 1u << booster_type;
    if (!(g_profile.discovered_boosters & mask))
    {
        g_profile.discovered_boosters |= mask;
        profile_update_deck_unlocks();
        profile_save();
    }
}

void profile_discover_voucher(int voucher_type)
{
    if (voucher_type < 0 || voucher_type >= 32) return;
    uint32_t mask = 1u << voucher_type;
    if (!(g_profile.discovered_vouchers & mask))
    {
        g_profile.discovered_vouchers |= mask;
        profile_save();
    }
}

void profile_discover_deck(int deck_type)
{
    if (deck_type < 0 || deck_type >= DECK_TYPE_COUNT) return;
    uint32_t mask = 1u << deck_type;
    if (!(g_profile.discovered_decks & mask))
    {
        g_profile.discovered_decks |= mask;
        profile_update_deck_unlocks();
        profile_save();
    }
}

void profile_mark_run_won(int deck_type)
{
    profile_mark_run_won_stake(deck_type, 1);
}

int profile_get_deck_max_stake(int deck_type)
{
    if (deck_type < 0 || deck_type >= DECK_TYPE_COUNT) return 1;
    return CLAMP(g_profile.deck_stake_win[deck_type] + 1, 1, STAKE_COUNT);
}

int profile_get_joker_stake(int joker_type)
{
    if (joker_type < 0 || joker_type >= JOKER_TYPE_COUNT) return 0;
    return g_profile.joker_stake_win[joker_type];
}

int profile_get_deck_stake(int deck_type)
{
    if (deck_type < 0 || deck_type >= DECK_TYPE_COUNT) return 0;
    return g_profile.deck_stake_win[deck_type];
}

void profile_mark_jokers_won(int stake)
{
    stake = CLAMP(stake, 1, STAKE_COUNT);
    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        int type = g_game_state.jokers.jokers[i].type;
        if (type >= 0 && type < JOKER_TYPE_COUNT && g_profile.joker_stake_win[type] < stake) g_profile.joker_stake_win[type] = stake;
    }
    profile_save();
}

void profile_mark_run_won_stake(int deck_type, int stake)
{
    if (deck_type < 0 || deck_type >= DECK_TYPE_COUNT) return;
    stake = CLAMP(stake, 1, STAKE_COUNT);
    if (g_profile.deck_stake_win[deck_type] < stake) g_profile.deck_stake_win[deck_type] = stake;
    if (g_profile.highest_stake_win < stake) g_profile.highest_stake_win = stake;
    g_profile.won_decks |= 1u << deck_type;
    profile_discover_deck(deck_type);
    profile_update_deck_unlocks();
    profile_save();
}

void profile_debug_lock_all_progress()
{
    profile_init_defaults();
    profile_save();
}

int profile_get_decks_won_count()
{
    int wins = 0;
    for (int d = 0; d < DECK_TYPE_COUNT; d++)
    {
        if (g_profile.won_decks & (1u << d)) wins++;
    }
    return wins;
}

int profile_get_challenges_unlocked()
{
    if (g_profile.challenges_done & CH_ALL_UNLOCKED_FLAG) return CHALLENGE_COUNT;
    if (profile_get_decks_won_count() < 5) return 0;
    int done = 0;
    for (int i = 0; i < CHALLENGE_COUNT; i++)
    {
        if (g_profile.challenges_done & (1u << i)) done++;
    }
    return MIN(CHALLENGE_COUNT, done + 5);
}

void profile_debug_unlock_next_deck_tier()
{
    int discovered = profile_get_discovered_items_count();

    if (discovered < 20)
    {
        for (int i = 0; i < 20; i++) profile_discover_joker(i);
    }
    else if (discovered < 50)
    {
        for (int i = 20; i < 50; i++) profile_discover_joker(i);
    }
    else if (discovered < 75)
    {
        for (int i = 50; i < 75; i++) profile_discover_joker(i);
    }
    else if (discovered < 100)
    {
        for (int i = 75; i < 100; i++) profile_discover_joker(i);
    }
    else if (!(g_profile.won_decks & (1u << DECK_TYPE_RED)))
    {
        profile_mark_run_won(DECK_TYPE_RED);
    }
    else if (!(g_profile.won_decks & (1u << DECK_TYPE_BLUE)))
    {
        profile_mark_run_won(DECK_TYPE_BLUE);
    }
    else if (!(g_profile.won_decks & (1u << DECK_TYPE_YELLOW)))
    {
        profile_mark_run_won(DECK_TYPE_YELLOW);
    }
    else if (!(g_profile.won_decks & (1u << DECK_TYPE_GREEN)))
    {
        profile_mark_run_won(DECK_TYPE_GREEN);
    }
    else if (!(g_profile.won_decks & (1u << DECK_TYPE_BLACK)))
    {
        profile_mark_run_won(DECK_TYPE_BLACK);
    }
    else if (g_profile.highest_stake_win < STAKE_COUNT)
    {
        g_profile.highest_stake_win++;
        profile_update_deck_unlocks();
        profile_save();
    }
    else
    {
        g_profile.unlocked_decks = (1u << DECK_TYPE_COUNT) - 1;
        g_profile.challenges_done |= CH_ALL_UNLOCKED_FLAG;
        profile_save();
    }
}

static char *titleShow = "New Save";

static size_t save_payload_size()
{
    return sizeof(struct SaveHeader) + sizeof(g_game_state);
}

static size_t save_aligned_payload_size()
{
    return (save_payload_size() + 63) & ~63;
}

static void save_relocate_game_state_pointers(void *old_base_addr)
{
    long ptr_diff = (long)(&g_game_state.all_cards.cards[0]) - (long)old_base_addr;

    if (ptr_diff == 0) return;

    for(int i=0; i<g_game_state.full_deck.card_count; i++)
        g_game_state.full_deck.cards[i] = (struct Card*)((char*)g_game_state.full_deck.cards[i] + ptr_diff);

    for(int i=0; i<g_game_state.current_deck.card_count; i++)
        g_game_state.current_deck.cards[i] = (struct Card*)((char*)g_game_state.current_deck.cards[i] + ptr_diff);

    for(int i=0; i<g_game_state.hand.card_count; i++)
        g_game_state.hand.cards[i] = (struct Card*)((char*)g_game_state.hand.cards[i] + ptr_diff);

    for(int i=0; i<g_game_state.played_hand.card_count; i++)
        g_game_state.played_hand.cards[i] = (struct Card*)((char*)g_game_state.played_hand.cards[i] + ptr_diff);

    if (g_game_state.boss_forced_selected_card != NULL)
        g_game_state.boss_forced_selected_card = (struct Card*)((char*)g_game_state.boss_forced_selected_card + ptr_diff);

    for(int k=0; k<4; k++)
    {
        for(int i=0; i<g_game_state.deck_info.card_count[k]; i++)
        {
            g_game_state.deck_info.cards[k][i] = (struct Card*)((char*)g_game_state.deck_info.cards[k][i] + ptr_diff);
        }
    }
}

static bool save_pack_game_state(void *buffer, size_t buffer_size, size_t *data_size)
{
    size_t payload_size = save_payload_size();
    if (!buffer || buffer_size < payload_size) return false;

    struct SaveHeader header;
    memset(&header, 0, sizeof(header));
    memcpy(header.magic, SAVE_MAGIC, SAVE_MAGIC_SIZE);
    header.version = SAVE_VERSION;
    header.base_addr = &g_game_state.all_cards.cards[0];
    header.state_size = sizeof(g_game_state);

    memcpy(buffer, &header, sizeof(header));
    memcpy((char*)buffer + sizeof(header), &g_game_state, sizeof(g_game_state));
    if (data_size) *data_size = payload_size;
    return true;
}

static bool save_unpack_game_state(const void *buffer, size_t data_size)
{
    if (!buffer) return false;

    const struct SaveHeader *header = (const struct SaveHeader*)buffer;
    if (data_size >= sizeof(struct SaveHeader) &&
        memcmp(header->magic, SAVE_MAGIC, SAVE_MAGIC_SIZE) == 0 &&
        header->version > 0 &&
        header->version <= SAVE_VERSION &&
        header->state_size <= sizeof(g_game_state) &&
        data_size >= sizeof(struct SaveHeader) + header->state_size)
    {
        bool old_state_layout = header->state_size < sizeof(g_game_state);
        memset(&g_game_state, 0, sizeof(g_game_state));
        memcpy(&g_game_state, (const char*)buffer + sizeof(struct SaveHeader), header->state_size);
        save_relocate_game_state_pointers(header->base_addr);
        game_repair_loaded_state(old_state_layout);
        return true;
    }

    if (data_size > sizeof(void*))
    {
        void *old_base_addr;
        size_t state_size = MIN(data_size - sizeof(void*), sizeof(g_game_state));
        bool old_state_layout = state_size < sizeof(g_game_state);
        memcpy(&old_base_addr, buffer, sizeof(void*));
        memset(&g_game_state, 0, sizeof(g_game_state));
        memcpy(&g_game_state, (const char*)buffer + sizeof(void*), state_size);
        save_relocate_game_state_pointers(old_base_addr);
        game_repair_loaded_state(old_state_layout);
        return true;
    }

    return false;
}

bool save_autosave_exists()
{
    if (autosave_exists_cache >= 0) return autosave_exists_cache != 0;

    size_t size = 0;
    void *data = save_read_all("autosave.bin", &size);
    bool found = data != NULL;
    free(data);
    autosave_exists_cache = found ? 1 : 0;
    return found;
}

bool save_write_autosave()
{
    size_t data_size = 0;
    size_t buffer_size = save_aligned_payload_size();
    void *buffer = memalign(64, buffer_size);
    if (!buffer) return false;

    memset(buffer, 0, buffer_size);
    if (!save_pack_game_state(buffer, buffer_size, &data_size))
    {
        free(buffer);
        return false;
    }

    bool ok = save_write_all("autosave.bin", buffer, data_size);
    free(buffer);
    if (ok) autosave_exists_cache = 1;
    save_debug_log("autosave write: %s", ok ? "ok" : "failed");
    return ok;
}

bool save_load_autosave()
{
    size_t file_size = 0;
    void *buffer = save_read_all("autosave.bin", &file_size);
    if (!buffer)
    {
        autosave_exists_cache = 0;
        return false;
    }

    bool ok = save_unpack_game_state(buffer, file_size);
    free(buffer);
    save_debug_log("autosave load: %s", ok ? "ok" : "failed");
    return ok;
}

void save_delete_autosave()
{
    save_remove_file("autosave.bin");
}

bool save_peek_autosave(struct SaveInfo *info)
{
    size_t file_size = 0;
    uint8_t *data = save_read_all("autosave.bin", &file_size);
    if (!data) return false;

    struct SaveHeader header;
    bool ok = file_size >= sizeof(header);
    if (ok) memcpy(&header, data, sizeof(header));
    ok = ok && memcmp(header.magic, SAVE_MAGIC, SAVE_MAGIC_SIZE) == 0 &&
        header.version == SAVE_VERSION &&
        header.state_size > 0 && header.state_size <= sizeof(g_game_state) &&
        file_size >= sizeof(header) + header.state_size;

    struct GameState *state = NULL;
    if (ok)
    {
        state = calloc(1, sizeof(struct GameState));
        ok = state != NULL;
        if (ok) memcpy(state, data + sizeof(header), header.state_size);
    }
    free(data);

    if (ok)
    {
        info->deck_type = state->deck_type;
        info->ante = state->ante;
        info->round = state->round;
        info->wealth = state->wealth;
        info->best_score = state->stats.max_score;
        info->stake = CLAMP(state->stake, 1, STAKE_COUNT);
        info->challenge = (state->challenge >= 1 && state->challenge <= CHALLENGE_COUNT) ? state->challenge : 0;
    }
    free(state);
    return ok;
}

void run_save_utility()
{
    save_write_autosave();
}

bool run_load_utility()
{
    return save_load_autosave();
}

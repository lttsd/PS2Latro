int g_language = 0;

struct LangEntry
{
    const char *key;
    const char *val;
    int lines;
};

static struct LangEntry *s_lang_tab = NULL;
static uint32_t s_lang_cap = 0;
static char *s_lang_buf = NULL;

static const char *s_orig_joker[JOKER_TYPE_COUNT][HINT_JOKER_TYPE_LENGTH];
static const char *s_orig_tarot[TAROT_TYPE_COUNT][HINT_TAROT_TYPE_LENGTH];
static const char *s_orig_spectral[SPECTRAL_TYPE_COUNT][HINT_SPECTRAL_TYPE_LENGTH];
static const char *s_orig_voucher[VOUCHER_COUNT][HINT_VOUCHER_LENGTH];
static const char *s_orig_booster[BOOSTER_PACK_TYPE_COUNT][BOOSTER_PACK_SIZE_COUNT][BOOSTER_PACK_MAX_IMAGES][HINT_TAROT_TYPE_LENGTH];
static const char *s_orig_tag[BLIND_TAG_COUNT][3];
static const char *s_orig_blind[BOSS_BLIND_COUNT][3];

static uint32_t lang_hash(const char *s)
{
    uint32_t h = 2166136261u;
    while (*s) h = (h ^ (uint8_t)*s++) * 16777619u;
    return h;
}

static const struct LangEntry *lang_find(const char *key)
{
    if (!s_lang_tab) return NULL;
    uint32_t i = lang_hash(key) & (s_lang_cap - 1);
    while (s_lang_tab[i].key)
    {
        if (!strcmp(s_lang_tab[i].key, key)) return &s_lang_tab[i];
        i = (i + 1) & (s_lang_cap - 1);
    }
    return NULL;
}

const char *T(const char *en)
{
    if (!g_language || !en || !*en) return en;
    const struct LangEntry *e = lang_find(en);
    return e ? e->val : en;
}

static int lang_build_key(const char *const *lines, int n, char *key, int size)
{
    int len = 0, count = 0;
    for (int i = 0; i < n; i++)
    {
        if (!lines[i] || !lines[i][0]) continue;
        int l = (int)strlen(lines[i]);
        if (len + l + 2 >= size) return 0;
        if (count++) key[len++] = '\x1f';
        memcpy(key + len, lines[i], l);
        len += l;
    }
    key[len] = '\0';
    return count;
}

static const char *lang_part(const struct LangEntry *e, int i)
{
    const char *p = e->val;
    while (i-- > 0) p += strlen(p) + 1;
    return p;
}

int T_lines(const char *const *en, int n, const char **out, int max)
{
    char key[512];
    int count = lang_build_key(en, n, key, sizeof(key));
    const struct LangEntry *e = (g_language && count) ? lang_find(key) : NULL;
    if (e)
    {
        int m = MIN(e->lines, max);
        for (int i = 0; i < m; i++) out[i] = lang_part(e, i);
        return m;
    }
    int m = 0;
    for (int i = 0; i < n && m < max; i++) if (en[i] && en[i][0]) out[m++] = en[i];
    return m;
}

static void lang_patch_lines(const char **dst, int cap, const char *const *orig, int orig_n)
{
    const struct LangEntry *e = NULL;
    char key[512];
    if (g_language && lang_build_key(orig, orig_n, key, sizeof(key))) e = lang_find(key);
    for (int i = 0; i < cap; i++)
    {
        if (e) dst[i] = i < e->lines ? lang_part(e, i) : "";
        else dst[i] = i < orig_n ? orig[i] : "";
    }
}

static void lang_patch_tables()
{
    static bool saved = false;
    if (!saved)
    {
        saved = true;
        for (int i = 0; i < JOKER_TYPE_COUNT; i++) for (int j = 0; j < HINT_JOKER_TYPE_LENGTH; j++) s_orig_joker[i][j] = g_joker_types[i].hint_lines[j] ? g_joker_types[i].hint_lines[j] : "";
        for (int i = 0; i < TAROT_TYPE_COUNT; i++) for (int j = 0; j < HINT_TAROT_TYPE_LENGTH; j++) s_orig_tarot[i][j] = g_tarot_types[i].hint_lines[j] ? g_tarot_types[i].hint_lines[j] : "";
        for (int i = 0; i < SPECTRAL_TYPE_COUNT; i++) for (int j = 0; j < HINT_SPECTRAL_TYPE_LENGTH; j++) s_orig_spectral[i][j] = g_spectral_types[i].hint_lines[j] ? g_spectral_types[i].hint_lines[j] : "";
        for (int i = 0; i < VOUCHER_COUNT; i++) for (int j = 0; j < HINT_VOUCHER_LENGTH; j++) s_orig_voucher[i][j] = g_voucher_types[i].hint_lines[j] ? g_voucher_types[i].hint_lines[j] : "";
        for (int a = 0; a < BOOSTER_PACK_TYPE_COUNT; a++) for (int b = 0; b < BOOSTER_PACK_SIZE_COUNT; b++) for (int c = 0; c < BOOSTER_PACK_MAX_IMAGES; c++) for (int j = 0; j < HINT_TAROT_TYPE_LENGTH; j++)
            s_orig_booster[a][b][c][j] = g_booster_types[a][b][c].hint_lines[j] ? g_booster_types[a][b][c].hint_lines[j] : "";
        for (int i = 0; i < BLIND_TAG_COUNT; i++) for (int j = 0; j < 3; j++) s_orig_tag[i][j] = g_blind_tag_types[i].description[j] ? g_blind_tag_types[i].description[j] : "";
        for (int i = 0; i < BOSS_BLIND_COUNT; i++)
        {
            s_orig_blind[i][0] = g_boss_blind_types[i].effect;
            s_orig_blind[i][1] = g_boss_blind_types[i].effect_line_1;
            s_orig_blind[i][2] = g_boss_blind_types[i].effect_line_2;
        }
    }

    for (int i = 0; i < JOKER_TYPE_COUNT; i++) lang_patch_lines(g_joker_types[i].hint_lines, HINT_JOKER_TYPE_LENGTH, s_orig_joker[i], HINT_JOKER_TYPE_LENGTH);
    for (int i = 0; i < TAROT_TYPE_COUNT; i++) lang_patch_lines(g_tarot_types[i].hint_lines, HINT_TAROT_TYPE_LENGTH, s_orig_tarot[i], HINT_TAROT_TYPE_LENGTH);
    for (int i = 0; i < SPECTRAL_TYPE_COUNT; i++) lang_patch_lines(g_spectral_types[i].hint_lines, HINT_SPECTRAL_TYPE_LENGTH, s_orig_spectral[i], HINT_SPECTRAL_TYPE_LENGTH);
    for (int i = 0; i < VOUCHER_COUNT; i++) lang_patch_lines(g_voucher_types[i].hint_lines, HINT_VOUCHER_LENGTH, s_orig_voucher[i], HINT_VOUCHER_LENGTH);
    for (int a = 0; a < BOOSTER_PACK_TYPE_COUNT; a++) for (int b = 0; b < BOOSTER_PACK_SIZE_COUNT; b++) for (int c = 0; c < BOOSTER_PACK_MAX_IMAGES; c++)
        lang_patch_lines(g_booster_types[a][b][c].hint_lines, HINT_TAROT_TYPE_LENGTH, s_orig_booster[a][b][c], HINT_TAROT_TYPE_LENGTH);
    for (int i = 0; i < BLIND_TAG_COUNT; i++) lang_patch_lines(g_blind_tag_types[i].description, 3, s_orig_tag[i], 3);
    for (int i = 0; i < BOSS_BLIND_COUNT; i++)
    {
        const struct LangEntry *e = g_language ? lang_find(s_orig_blind[i][0]) : NULL;
        g_boss_blind_types[i].effect = e && e->lines >= 3 ? lang_part(e, 0) : s_orig_blind[i][0];
        g_boss_blind_types[i].effect_line_1 = e && e->lines >= 3 ? lang_part(e, 1) : s_orig_blind[i][1];
        g_boss_blind_types[i].effect_line_2 = e && e->lines >= 3 ? lang_part(e, 2) : s_orig_blind[i][2];
    }
}

static void lang_unload()
{
    free(s_lang_tab);
    free(s_lang_buf);
    s_lang_tab = NULL;
    s_lang_buf = NULL;
    s_lang_cap = 0;
}

static bool lang_load()
{
    size_t size = 0;
    char *buf = (char *)archive_load_file_entry("lang_es", &size);
    if (!buf || size < 4) { free(buf); return false; }
    buf[size] = '\0';

    int count = atoi(buf);
    char *p = strchr(buf, '\n');
    if (count <= 0 || !p) { free(buf); return false; }
    p++;

    uint32_t cap = 1;
    while (cap < (uint32_t)count * 2) cap <<= 1;
    struct LangEntry *tab = (struct LangEntry *)calloc(cap, sizeof(struct LangEntry));
    if (!tab) { free(buf); return false; }

    while (*p)
    {
        char *line = p;
        char *end = strchr(p, '\n');
        if (end) { *end = '\0'; p = end + 1; } else p += strlen(p);
        char *tab_pos = strchr(line, '\t');
        if (!tab_pos) continue;
        *tab_pos = '\0';
        char *val = tab_pos + 1;
        int lines = 1;
        for (char *q = val; *q; q++) if (*q == '\x1f') { *q = '\0'; lines++; }

        uint32_t i = lang_hash(line) & (cap - 1);
        while (tab[i].key) i = (i + 1) & (cap - 1);
        tab[i].key = line;
        tab[i].val = val;
        tab[i].lines = lines;
    }

    lang_unload();
    s_lang_tab = tab;
    s_lang_cap = cap;
    s_lang_buf = buf;
    return true;
}

void lang_set(int lang)
{
    static bool first = true;
    if (first)
    {
        first = false;
        lang_patch_tables();
    }
    if (lang == 1)
    {
        if (!lang_load()) lang = 0;
    }
    g_language = lang;
    lang_patch_tables();
    if (!g_language) lang_unload();
    g_profile.language = (uint8_t)g_language;
}

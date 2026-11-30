#include "global.h"

struct PakHeader { char magic[4]; uint32_t version, count, pad; };
struct PakEntry { char name[56]; uint32_t offset, size, kind, w, h, pad; };

static FILE *g_pak = NULL;
static struct PakEntry *g_pak_entries = NULL;
static uint32_t g_pak_count = 0;

bool archive_open(const char *filename)
{
    char str[96];
    snprintf(str, sizeof(str), "Opening \"%s\"", filename);
    game_draw_loading_text(str, COLOR_WHITE, COLOR_BLACK);

    platform_wait_storage(filename);
    g_pak = platform_fopen(filename, "rb");
    if (!g_pak)
    {
        snprintf(str, sizeof(str), "Can't open \"%s\"", filename);
        game_draw_loading_text(str, COLOR_TEXT_RED, COLOR_BLACK);
        return false;
    }

    struct PakHeader h;
    if (fread(&h, sizeof(h), 1, g_pak) != 1 || memcmp(h.magic, "BPAK", 4) != 0 || h.version != 1)
    {
        game_draw_loading_text("Invalid pak file", COLOR_TEXT_RED, COLOR_BLACK);
        return false;
    }
    g_pak_count = h.count;
    g_pak_entries = malloc(sizeof(struct PakEntry) * h.count);
    if (!g_pak_entries || fread(g_pak_entries, sizeof(struct PakEntry), h.count, g_pak) != h.count)
    {
        game_draw_loading_text("Invalid pak index", COLOR_TEXT_RED, COLOR_BLACK);
        return false;
    }
    return true;
}

void archive_close() {}

static struct PakEntry *pak_find(const char *name)
{
    for (uint32_t i = 0; i < g_pak_count; i++)
        if (!strcmp(g_pak_entries[i].name, name)) return &g_pak_entries[i];
    return NULL;
}

static void *pak_read(struct PakEntry *e)
{
    void *buf = memalign(64, e->size + 1);
    if (!buf) return NULL;
    fseek(g_pak, e->offset, SEEK_SET);
    if (fread(buf, 1, e->size, g_pak) != e->size) { free(buf); return NULL; }
    return buf;
}

uint8_t *archive_load_file_entry(const char *filename, size_t *file_size)
{
    struct PakEntry *e = pak_find(filename);
    if (!e || e->size == 0) { *file_size = 0; return NULL; }
    *file_size = e->size;
    return pak_read(e);
}

size_t archive_get_file_entry_size(const char *filename)
{
    struct PakEntry *e = pak_find(filename);
    return e ? e->size : 0;
}

bool archive_get_file_range(const char *filename, long *offset, size_t *size)
{
    struct PakEntry *e = pak_find(filename);
    if (!e) return false;
    *offset = e->offset;
    *size = e->size;
    return true;
}

bool pak_load_image(const char *name, struct Image *image)
{
    memset(image, 0, sizeof(*image));
    struct PakEntry *e = pak_find(name);
    if (!e || (e->kind != 1 && e->kind != 2)) return false;
    uint8_t *buf = pak_read(e);
    if (!buf) return false;
    image->w = e->w;
    image->h = e->h;
    if (e->kind == 1)
    {
        image->data = buf;
        image->channels = 4;
    }
    else
    {
        size_t n = (size_t)e->w * e->h;
        image->palette = memalign(64, 1024);
        memcpy(image->palette, buf + n, 1024);
        image->data = buf;
        image->channels = 1;
    }
    return true;
}

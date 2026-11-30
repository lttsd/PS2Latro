#define NEWLIB_PORT_AWARE
#include "global.h"
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <iopcontrol.h>
#include <sbv_patches.h>
#include <fileXio_rpc.h>
#include <audsrv.h>
#include <libmc.h>
#include <fileio.h>
#include <unistd.h>
#include <time.h>

#define IRX(n) extern unsigned char n##_irx[]; extern unsigned int size_##n##_irx;
IRX(iomanX) IRX(fileXio) IRX(usbd) IRX(bdm) IRX(bdmfs_fatfs) IRX(usbmass_bd) IRX(audsrv)
extern unsigned char card_icn[], icon_sys[];
extern unsigned int size_card_icn, size_icon_sys;

static char g_base_path[160] = "mass:/";

uint64_t platform_ticks(void)
{
    return (uint64_t)clock() * (1000000ull / CLOCKS_PER_SEC);
}

const char *platform_base_path(void) { return g_base_path; }

FILE *platform_fopen(const char *name, const char *mode)
{
    char path[256];
    snprintf(path, sizeof(path), "%s%s", g_base_path, name);
    FILE *f = fopen(path, mode);
    if (!f && strncmp(g_base_path, "mass:/", 6) != 0)
    {
        snprintf(path, sizeof(path), "mass:/%s", name);
        f = fopen(path, mode);
    }
    return f;
}

static void load_buf(void *irx, unsigned int size)
{
    SifExecModuleBuffer(irx, size, 0, NULL, NULL);
}

void platform_init(int argc, char **argv)
{
    if (argc > 0 && argv[0] && strchr(argv[0], ':'))
    {
        strncpy(g_base_path, argv[0], sizeof(g_base_path) - 1);
        char *end = strrchr(g_base_path, '/');
        if (!end) end = strrchr(g_base_path, '\\');
        if (!end) end = strchr(g_base_path, ':');
        if (end) end[1] = 0;
    }

    SifInitRpc(0);
    SifIopReset("", 0);
    while (!SifIopSync()) {}
    SifInitRpc(0);
    SifLoadFileInit();
    sbv_patch_enable_lmb();
    sbv_patch_disable_prefix_check();

    load_buf(iomanX_irx, size_iomanX_irx);
    load_buf(fileXio_irx, size_fileXio_irx);
    SifLoadModule("rom0:SIO2MAN", 0, NULL);
    SifLoadModule("rom0:PADMAN", 0, NULL);
    SifLoadModule("rom0:MCMAN", 0, NULL);
    SifLoadModule("rom0:MCSERV", 0, NULL);
    SifLoadModule("rom0:LIBSD", 0, NULL);
    load_buf(audsrv_irx, size_audsrv_irx);
    load_buf(bdm_irx, size_bdm_irx);
    load_buf(bdmfs_fatfs_irx, size_bdmfs_fatfs_irx);
    load_buf(usbd_irx, size_usbd_irx);
    load_buf(usbmass_bd_irx, size_usbmass_bd_irx);

    fileXioInit();
    mcInit(MC_TYPE_MC);
    audsrv_init();
    ChangeThreadPriority(GetThreadId(), 40);
}

void platform_wait_storage(const char *name)
{
    for (int i = 0; i < 100; i++)
    {
        FILE *f = platform_fopen(name, "rb");
        if (f) { fclose(f); return; }
        usleep(100000);
    }
}

void platform_wait_ready(void)
{
    static const char *probe[] = { "settings.ini", "Balatro.pak" };
    for (int i = 0; i < 100; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            FILE *f = platform_fopen(probe[j], "rb");
            if (f) { fclose(f); return; }
        }
        usleep(100000);
    }
}

bool platform_usb_present(void)
{
    for (int i = 0; i < 30; i++)
    {
        int fd = fileXioDopen("mass:/");
        if (fd >= 0) { fileXioDclose(fd); return true; }
        usleep(100000);
    }
    return false;
}

#define MC_DIR "/BALATRO"
#define MC_CHUNK 8192

static int mc_sync(void)
{
    int cmd, res = -1;
    mcSync(0, &cmd, &res);
    return res;
}

static void mc_path(char *dst, size_t n, const char *name)
{
    snprintf(dst, n, MC_DIR "/%s", name);
}

bool platform_mc_probe(int port)
{
    int type = 0, free_clusters = 0, format = 0;
    if (mcGetInfo(port, 0, &type, &free_clusters, &format) != 0) return false;
    return mc_sync() >= -1 && type == MC_TYPE_PS2;
}

static bool mc_exists(int port, const char *name)
{
    char path[64];
    mc_path(path, sizeof(path), name);
    if (mcOpen(port, 0, path, FIO_O_RDONLY) != 0) return false;
    int fd = mc_sync();
    if (fd < 0) return false;
    mcClose(fd);
    mc_sync();
    return true;
}

bool platform_mc_write(int port, const char *name, const void *data, size_t size)
{
    char path[64];
    mc_path(path, sizeof(path), name);
    if (mcOpen(port, 0, path, FIO_O_WRONLY | FIO_O_CREAT | FIO_O_TRUNC) != 0) return false;
    int fd = mc_sync();
    if (fd < 0) return false;

    bool ok = true;
    for (size_t off = 0; off < size && ok; off += MC_CHUNK)
    {
        size_t n = size - off < MC_CHUNK ? size - off : MC_CHUNK;
        ok = mcWrite(fd, (const char *)data + off, (int)n) == 0 && mc_sync() == (int)n;
    }
    mcClose(fd);
    mc_sync();
    return ok;
}

void *platform_mc_read(int port, const char *name, size_t *size)
{
    char path[64];
    *size = 0;
    mc_path(path, sizeof(path), name);
    if (mcOpen(port, 0, path, FIO_O_RDONLY) != 0) return NULL;
    int fd = mc_sync();
    if (fd < 0) return NULL;

    int len = 0;
    if (mcSeek(fd, 0, FIO_SEEK_END) == 0) len = mc_sync();
    if (len > 0 && mcSeek(fd, 0, FIO_SEEK_SET) == 0 && mc_sync() != 0) len = 0;

    uint8_t *buf = len > 0 ? memalign(64, len) : NULL;
    bool ok = buf != NULL;
    for (int off = 0; ok && off < len; off += MC_CHUNK)
    {
        int n = len - off < MC_CHUNK ? len - off : MC_CHUNK;
        ok = mcRead(fd, buf + off, n) == 0 && mc_sync() == n;
    }
    mcClose(fd);
    mc_sync();
    if (!ok)
    {
        free(buf);
        return NULL;
    }
    *size = len;
    return buf;
}

void platform_mc_remove(int port, const char *name)
{
    char path[64];
    mc_path(path, sizeof(path), name);
    if (mcDelete(port, 0, path) == 0) mc_sync();
}

bool platform_mc_prepare(int port)
{
    if (mcMkDir(port, 0, MC_DIR) == 0) mc_sync();
    if (!mc_exists(port, "icon.sys") && !platform_mc_write(port, "icon.sys", icon_sys, size_icon_sys)) return false;
    if (!mc_exists(port, "card.icn") && !platform_mc_write(port, "card.icn", card_icn, size_card_icn)) return false;
    return true;
}

int running(void) { return 1; }

void platform_quit(void)
{
    audsrv_quit();
    SifExitRpc();
    Exit(0);
}

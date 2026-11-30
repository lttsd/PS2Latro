#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <malloc.h>
#include <math.h>
#include <time.h>
#include <libpad.h>

#define sceKernelDcacheWritebackInvalidateAll() ((void)0)
#define scePowerSetClockFrequency(a, b, c) ((void)0)
#define sceRtcGetCurrentTick(p) (*(p) = platform_ticks())
#define sceRtcGetTickResolution() 1000000u

uint64_t platform_ticks(void);
FILE *platform_fopen(const char *name, const char *mode);
const char *platform_base_path(void);
void platform_init(int argc, char **argv);
void platform_wait_storage(const char *name);
void platform_wait_ready(void);
int running(void);
static inline void save_debug_log(const char *format, ...) { (void)format; }

bool platform_usb_present(void);
bool platform_mc_probe(int port);
bool platform_mc_prepare(int port);
void *platform_mc_read(int port, const char *name, size_t *size);
bool platform_mc_write(int port, const char *name, const void *data, size_t size);
void platform_mc_remove(int port, const char *name);

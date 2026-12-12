// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <stdint.h>

#define SNIPERS_INGAME_MAGIC    0x534E495045523656ULL /* "SNIPER6V" */
#define SNIPERS_PLVAR5_GLOBAL   0x0EAB70A0ULL
#define SNIPERS_ORIG_VTABLE     0x0A7B7F28ULL
#define SNIPERS_ORIG_SLOT3_FN   0x066F56D0ULL
#define SNIPERS_CODE_CAVE       0x0936BE00ULL
#define SNIPERS_CODE_CAVE_PAGE  0x09368000ULL
#define SNIPERS_WHEEL_CAVE_BASE 0x0936BF00ULL
#define SNIPERS_SHADOW_VTABLE   0x0EBC7E00ULL
#define SNIPERS_CTRL_BLOCK      0x0EBC7E40ULL
#define SNIPERS_WHEEL_PATCH_FLAG 0x0EBC7EC0ULL /* uint32_t: 1 = GTA V Weapon Wheel .text hooks active */
#define SNIPERS_ENV_OFFSET      0x001E0000ULL /* inside 2 MiB RWX region at 0x400000000 */
#define SNIPERS_MAP_HINT        0x0000000400000000ULL
#define SNIPERS_MAP_SIZE        0x00200000ULL /* 2 MiB */

typedef struct {
    uint64_t orig_fn;     // +0x00
    uint64_t mmap_fn;     // +0x08
    uint64_t mmap_hint;   // +0x10
    uint64_t mmap_size;   // +0x18
    uint64_t mapped_addr; // +0x20
    uint64_t tick_count;  // +0x28
    uint64_t hook_fn;     // +0x30
    uint32_t alloc_done;  // +0x38
    uint32_t pad;         // +0x3c
} SnipersBootstrapCtrl;

typedef struct {
    uint64_t magic;
    uint64_t base_addr; // 0x400000000

    // Resolved PS5 system functions in GTA VI's address space
    uint64_t fn_map_flexible_mem;     // sceKernelMapFlexibleMemory
    uint64_t fn_alloc_direct_mem;     // sceKernelAllocateMainDirectMemory
    uint64_t fn_map_direct_mem;       // sceKernelMapDirectMemory
    uint64_t fn_pad_read_state;       // scePadReadState
    uint64_t fn_pad_get_handle;       // scePadGetHandle
    uint64_t fn_user_get_initial;     // sceUserServiceGetInitialUser

    // Staged bring-up mask: bit0=tick, bit1=gpu_init, bit2=pad, bit3=raster+push, bit4=controls+features
    volatile uint32_t enable_mask;
    volatile uint32_t last_stage;

    // Live diagnostics readable from outside via PS5Debug / loader
    volatile uint64_t frames;
    volatile uint64_t gpu_mem;
    volatile uint64_t gpu_mem_size;
    volatile int32_t  gpu_init_rc;
    volatile int32_t  pad_handle;
    volatile uint32_t last_buttons;
    volatile uint32_t menu_open;
    volatile uint32_t gpu_ready;
    volatile uint32_t pushes;
    volatile uint32_t rasters;
    volatile uint32_t last_action_ok;
    char status_line[96];
} SnipersInGameEnv;

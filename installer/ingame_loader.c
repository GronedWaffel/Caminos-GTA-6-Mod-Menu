// SPDX-License-Identifier: GPL-3.0-or-later
// CAMINOS (By: GronnedWaffel) — Zero-Ptrace In-Game Menu Loader for PS5 GTA VI (PPSA38500 01.002.001).
// Supports initial injection AND seamless hot-reload without restarting GTA VI.
#include <ps5/kernel.h>
#include <ps5/mdbg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/sysctl.h>
#include <sys/user.h>
#include <unistd.h>
#include "target_profile.h"
#include "sha256.h"
#include "ingame_env.h"
#include "ingame_menu_bin.h"

extern const uint8_t bootstrap_stub_start[];
extern const uint8_t bootstrap_stub_end[];

__asm__(
    ".text\n"
    ".p2align 4\n"
    ".globl bootstrap_stub_start\n"
    "bootstrap_stub_start:\n"
    "    push %rbp\n"
    "    mov %rsp, %rbp\n"
    "    push %rdi\n"
    "    sub $8, %rsp\n"
    "    movabs $0x0EBC7E40, %r11\n"
    "    lock incq 0x28(%r11)\n"
    "    cmpl $0, 0x38(%r11)\n"
    "    jne 1f\n"
    "    movl $1, 0x38(%r11)\n"
    "    mov 0x10(%r11), %rdi\n"
    "    mov 0x18(%r11), %rsi\n"
    "    mov $3, %edx\n"
    "    mov $0x1002, %ecx\n"
    "    mov $-1, %r8\n"
    "    xor %r9d, %r9d\n"
    "    call *0x08(%r11)\n"
    "    movabs $0x0EBC7E40, %r11\n"
    "    mov %rax, 0x20(%r11)\n"
    "1:\n"
    "    mov 0x30(%r11), %rax\n"
    "    test %rax, %rax\n"
    "    jz 2f\n"
    "    mov -8(%rbp), %rdi\n"
    "    call *%rax\n"
    "    movabs $0x0EBC7E40, %r11\n"
    "2:\n"
    "    mov 0x00(%r11), %rax\n"
    "    add $8, %rsp\n"
    "    pop %rdi\n"
    "    pop %rbp\n"
    "    jmp *%rax\n"
    ".globl bootstrap_stub_end\n"
    "bootstrap_stub_end:\n"
);

static int rd_chunk(pid_t pid, uint64_t addr, void *buf, size_t len) {
    if (mdbg_copyout(pid, (intptr_t)addr, buf, len) == 0) return 1;
    uint8_t *d = (uint8_t *)buf;
    while (len) {
        size_t page_rem = 0x4000U - (size_t)(addr & 0x3FFFU);
        size_t n = len < page_rem ? len : page_rem;
        if (kernel_proc_copyout(pid, (intptr_t)addr, d, n) != 0) return 0;
        d += n; addr += n; len -= n;
    }
    return 1;
}

static int wr_chunk(pid_t pid, uint64_t addr, const void *buf, size_t len) {
    if (mdbg_copyin(pid, buf, (intptr_t)addr, len) == 0) return 1;
    const uint8_t *s = (const uint8_t *)buf;
    while (len) {
        size_t page_rem = 0x4000U - (size_t)(addr & 0x3FFFU);
        size_t n = len < page_rem ? len : page_rem;
        if (kernel_proc_copyin(pid, s, (intptr_t)addr, n) != 0) return 0;
        s += n; addr += n; len -= n;
    }
    return 1;
}

static uint64_t resolve_sym(pid_t pid, const char *mod, const char *sym) {
    uint32_t h = 0;
    if (kernel_dynlib_handle(pid, mod, &h) != 0) return 0;
    intptr_t a = kernel_dynlib_dlsym(pid, h, sym);
    return a ? (uint64_t)a : 0;
}

static int game_matches(pid_t pid) {
    static const struct { uint64_t rva; uint8_t hash[32]; } checks[] = {
        {0x124f3dc, {0xb6,0x93,0x87,0x9c,0xf1,0xc3,0xe6,0x66,0x97,0x83,0xc2,0x0b,0xb2,0xa6,0x53,0xb2,0x7b,0x32,0x64,0xa0,0x6e,0xd2,0x80,0xf3,0x07,0xe7,0x6b,0x2b,0xae,0x59,0xae,0xa4}},
        {0x13842b0, {0x2d,0x1a,0x04,0xe9,0xff,0xbc,0xbd,0x47,0xf4,0x11,0x3f,0xc3,0x27,0x8f,0xf1,0xb7,0x7d,0xd6,0xd4,0xa1,0x6c,0x77,0x79,0x55,0x5f,0x18,0x77,0xfc,0xbb,0x54,0xd6,0xc7}},
        {0x6f7f5f0, {0x72,0x69,0xfd,0xa4,0xda,0x6f,0x5c,0x61,0x8f,0xc9,0xe4,0x2c,0x7b,0x2e,0x0e,0x1e,0x95,0x0e,0x3d,0x4a,0x95,0x24,0xd4,0x57,0xaa,0x2b,0x77,0x47,0x50,0xd9,0x96,0x87}}
    };
    for (size_t i = 0; i < 3; i++) {
        uint8_t bytes[256], hash[32];
        if (!rd_chunk(pid, GTA_VI_CODE_BASE + checks[i].rva, bytes, sizeof(bytes))) return 0;
        SHA256_CTX ctx;
        sha256_init(&ctx);
        sha256_update(&ctx, bytes, sizeof(bytes));
        sha256_final(&ctx, hash);
        if (memcmp(hash, checks[i].hash, 32) != 0) return 0;
    }
    return 1;
}

static pid_t find_gta(void) {
    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PROC, 0};
    size_t size = 0;
    if (sysctl(mib, 4, NULL, &size, NULL, 0) || !size) return 0;
    size += size / 4;
    uint8_t *buf = malloc(size);
    if (!buf) return 0;
    if (sysctl(mib, 4, buf, &size, NULL, 0)) { free(buf); return 0; }
    pid_t found = 0;
    for (size_t off = 0; off + sizeof(struct kinfo_proc) <= size;) {
        struct kinfo_proc *p = (struct kinfo_proc *)(buf + off);
        if (p->ki_structsize < (int)sizeof(*p) || (size_t)p->ki_structsize > size - off) break;
        if (!strcmp(p->ki_comm, "eboot.bin") && game_matches(p->ki_pid)) {
            found = p->ki_pid;
            break;
        }
        off += (size_t)p->ki_structsize;
    }
    free(buf);
    return found;
}

static int patch_text_site(pid_t pid, uint64_t site, const uint8_t *orig,
                           const uint8_t *patch, size_t len, const char *name) {
    uint8_t cur[16] = {0};
    if (len > sizeof(cur) || !rd_chunk(pid, site, cur, len)) {
        printf("snipers-ingame: %s read failed at 0x%llx\n", name, (unsigned long long)site);
        return 0;
    }
    if (memcmp(cur, patch, len) == 0) {
        return 1; /* already patched */
    }
    if (memcmp(cur, orig, len) != 0) {
        printf("snipers-ingame: %s bytes mismatch at 0x%llx\n", name, (unsigned long long)site);
        return 0;
    }
    uint64_t page = site & ~0x3FFFULL;
    size_t span = ((site + len - 1ULL) & ~0x3FFFULL) != page ? 0x8000U : 0x4000U;
    if (kernel_set_vmem_protection(pid, (intptr_t)page, span,
                                   PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        printf("snipers-ingame: %s RWX failed at 0x%llx\n", name, (unsigned long long)page);
        return 0;
    }
    int ok = wr_chunk(pid, site, patch, len);
    kernel_set_vmem_protection(pid, (intptr_t)page, span, PROT_READ | PROT_EXEC);
    if (!ok) {
        printf("snipers-ingame: %s write failed at 0x%llx\n", name, (unsigned long long)site);
        return 0;
    }
    return 1;
}

static void put_rel32(uint8_t *dst, uint64_t next_rip, uint64_t target) {
    int32_t rel = (int32_t)((int64_t)target - (int64_t)next_rip);
    memcpy(dst, &rel, 4);
}

static int install_wheel_code_patches(pid_t pid) {
    /* Zero the toggle flag first so vanilla behavior stays intact until GTA V Weapon Wheel is ON */
    uint32_t zero_flag = 0;
    if (!wr_chunk(pid, SNIPERS_WHEEL_PATCH_FLAG, &zero_flag, sizeof(zero_flag))) {
        printf("snipers-ingame: wheel flag zero failed\n");
        return 0;
    }

    /* Build all 4 toggleable hook caves inside 0x0936BF00..0x0936BFFF (256 bytes) */
    uint8_t caves[256];
    memset(caves, 0xCC, sizeof(caves));

    const uint64_t cave1 = 0x0936BF00ULL;
    const uint64_t cave2 = 0x0936BF30ULL;
    const uint64_t cave3 = 0x0936BF60ULL;
    const uint64_t cave4 = 0x0936BFA0ULL;
    const uint64_t cave5 = 0x0936BFC0ULL;

    /* Cave 1 (0x0936BF00): FUN_03d8f230 (CanPedCarryWeaponCategory) -> return 1 when flag != 0 */
    {
        uint8_t *p = caves + (cave1 - SNIPERS_WHEEL_CAVE_BASE);
        /* +0x00: cmp dword ptr [rip+rel32], 0 (7 bytes, next=+0x07) */
        p[0] = 0x83; p[1] = 0x3D; put_rel32(p + 2, cave1 + 7, SNIPERS_WHEEL_PATCH_FLAG); p[6] = 0x00;
        /* +0x07: jz +6 (-> +0x0F) */
        p[7] = 0x74; p[8] = 0x06;
        /* +0x09: mov eax, 1; ret (6 bytes) */
        p[9] = 0xB8; p[10] = 0x01; p[11] = 0x00; p[12] = 0x00; p[13] = 0x00; p[14] = 0xC3;
        /* +0x0F: push rbp; mov rbp, rsp; push r15 (6 bytes) */
        p[15] = 0x55; p[16] = 0x48; p[17] = 0x89; p[18] = 0xE5; p[19] = 0x41; p[20] = 0x57;
        /* +0x15: jmp 0x03d8f236 (5 bytes, next=+0x1A) */
        p[21] = 0xE9; put_rel32(p + 22, cave1 + 26, 0x03D8F236ULL);
    }

    /* Cave 2 (0x0936BF30): FUN_022d0520 (GetWeaponToDropOrSwap) -> return &DAT_0e0ece20 (EMPTY GUID) */
    {
        uint8_t *p = caves + (cave2 - SNIPERS_WHEEL_CAVE_BASE);
        /* +0x00: cmp dword ptr [rip+rel32], 0 (7 bytes, next=+0x07) */
        p[0] = 0x83; p[1] = 0x3D; put_rel32(p + 2, cave2 + 7, SNIPERS_WHEEL_PATCH_FLAG); p[6] = 0x00;
        /* +0x07: jz +8 (-> +0x11) */
        p[7] = 0x74; p[8] = 0x08;
        /* +0x09: lea rax, [rip+rel32] (7 bytes, next=+0x10); ret (1 byte) */
        p[9] = 0x48; p[10] = 0x8D; p[11] = 0x05; put_rel32(p + 12, cave2 + 16, 0x0E0ECE20ULL);
        p[16] = 0xC3;
        /* +0x11: push rbp; mov rbp, rsp; push r15 (6 bytes) */
        p[17] = 0x55; p[18] = 0x48; p[19] = 0x89; p[20] = 0xE5; p[21] = 0x41; p[22] = 0x57;
        /* +0x17: jmp 0x022d0526 (5 bytes, next=+0x1C) */
        p[23] = 0xE9; put_rel32(p + 24, cave2 + 28, 0x022D0526ULL);
    }

    /* Cave 3 (0x0936BF60): FUN_044490b0 (CInventory::MoveOrUnEquipItem) -> block auto-evict/prune */
    {
        uint8_t *p = caves + (cave3 - SNIPERS_WHEEL_CAVE_BASE);
        /* +0x00: cmp dword ptr [rip+rel32], 0 (7 bytes, next=+0x07) */
        p[0] = 0x83; p[1] = 0x3D; put_rel32(p + 2, cave3 + 7, SNIPERS_WHEEL_PATCH_FLAG); p[6] = 0x00;
        /* +0x07: jz fallback (+0x28 - +0x09 = +0x1F) */
        p[7] = 0x74; p[8] = 0x1F;
        /* +0x09: test ecx, ecx (2 bytes, next=+0x0B) */
        p[9] = 0x85; p[10] = 0xC9;
        /* +0x0B: jnz fallback (+0x28 - +0x0D = +0x1B) */
        p[11] = 0x75; p[12] = 0x1B;
        /* +0x0D: cmp r8d, 0x8F86DE4F (7 bytes, next=+0x14) */
        p[13] = 0x41; p[14] = 0x81; p[15] = 0xF8; p[16] = 0x4F; p[17] = 0xDE; p[18] = 0x86; p[19] = 0x8F;
        /* +0x14: jz block (+0x1F - +0x16 = +0x09) */
        p[20] = 0x74; p[21] = 0x09;
        /* +0x16: cmp r8d, 0x8C646009 (7 bytes, next=+0x1D) */
        p[22] = 0x41; p[23] = 0x81; p[24] = 0xF8; p[25] = 0x09; p[26] = 0x60; p[27] = 0x64; p[28] = 0x8C;
        /* +0x1D: jnz fallback (+0x28 - +0x1F = +0x09) */
        p[29] = 0x75; p[30] = 0x09;
        /* +0x1F (block): mov eax, [rip+rel32 -> 0x0DB96260] (6 bytes, next=+0x25); mov [rdi], eax; ret */
        p[31] = 0x8B; p[32] = 0x05; put_rel32(p + 33, cave3 + 37, 0x0DB96260ULL);
        p[37] = 0x89; p[38] = 0x07; p[39] = 0xC3;
        /* +0x28 (fallback): push rbp; mov rbp, rsp; push r15 (6 bytes) */
        p[40] = 0x55; p[41] = 0x48; p[42] = 0x89; p[43] = 0xE5; p[44] = 0x41; p[45] = 0x57;
        /* +0x2E: jmp 0x044490b6 (5 bytes, next=+0x33) */
        p[46] = 0xE9; put_rel32(p + 47, cave3 + 51, 0x044490B6ULL);
    }

    /* Cave 4 (0x0936BFA0): 0x01ed7777 inside FUN_01ed7500 -> don't set *param_2 = 1 when flag != 0 */
    {
        uint8_t *p = caves + (cave4 - SNIPERS_WHEEL_CAVE_BASE);
        /* +0x00: jnz done (+0x0E - +0x02 = +0x0C) */
        p[0] = 0x75; p[1] = 0x0C;
        /* +0x02: cmp dword ptr [rip+rel32], 0 (7 bytes, next=+0x09) */
        p[2] = 0x83; p[3] = 0x3D; put_rel32(p + 4, cave4 + 9, SNIPERS_WHEEL_PATCH_FLAG); p[8] = 0x00;
        /* +0x09: jnz done (+0x0E - +0x0B = +0x03) */
        p[9] = 0x75; p[10] = 0x03;
        /* +0x0B: mov byte ptr [rbx], 1 (3 bytes, next=+0x0E) */
        p[11] = 0xC6; p[12] = 0x03; p[13] = 0x01;
        /* +0x0E (done): jmp 0x01ed777c (5 bytes, next=+0x13) */
        p[14] = 0xE9; put_rel32(p + 15, cave4 + 19, 0x01ED777CULL);
    }

    /* Cave 5 (0x0936BFC0): FUN_042c42c0 (ShouldConcealWeaponOnHolster) -> return 1 when flag != 0
     * Stops FUN_03930ad0 from dropping firearms on the ground when switching weapons! */
    {
        uint8_t *p = caves + (cave5 - SNIPERS_WHEEL_CAVE_BASE);
        /* +0x00: cmp dword ptr [rip+rel32], 0 (7 bytes, next=+0x07) */
        p[0] = 0x83; p[1] = 0x3D; put_rel32(p + 2, cave5 + 7, SNIPERS_WHEEL_PATCH_FLAG); p[6] = 0x00;
        /* +0x07: jz +6 (-> +0x0F) */
        p[7] = 0x74; p[8] = 0x06;
        /* +0x09: mov eax, 1; ret (6 bytes) */
        p[9] = 0xB8; p[10] = 0x01; p[11] = 0x00; p[12] = 0x00; p[13] = 0x00; p[14] = 0xC3;
        /* +0x0F: push rbp; mov rbp, rsp; push r15 (6 bytes) */
        p[15] = 0x55; p[16] = 0x48; p[17] = 0x89; p[18] = 0xE5; p[19] = 0x41; p[20] = 0x57;
        /* +0x15: jmp 0x042c42c6 (5 bytes, next=+0x1A) */
        p[21] = 0xE9; put_rel32(p + 22, cave5 + 26, 0x042C42C6ULL);
    }

    /* Write all 5 caves into SNIPERS_WHEEL_CAVE_BASE (same page 0x09368000 as bootstrap stub) */
    if (kernel_set_vmem_protection(pid, (intptr_t)SNIPERS_CODE_CAVE_PAGE, 0x4000,
                                   PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        printf("snipers-ingame: wheel caves RWX failed\n");
        return 0;
    }
    int ok = wr_chunk(pid, SNIPERS_WHEEL_CAVE_BASE, caves, sizeof(caves));
    kernel_set_vmem_protection(pid, (intptr_t)SNIPERS_CODE_CAVE_PAGE, 0x4000,
                               PROT_READ | PROT_EXEC);
    if (!ok) {
        printf("snipers-ingame: wheel caves write failed\n");
        return 0;
    }

    /* Now patch the 4 .text sites to jump into their respective caves */
    static const uint8_t orig_prolog[6] = { 0x55, 0x48, 0x89, 0xE5, 0x41, 0x57 };
    static const uint8_t orig_1ed7777[5] = { 0x75, 0x03, 0xC6, 0x03, 0x01 };
    uint8_t jmp6[6] = { 0xE9, 0, 0, 0, 0, 0x90 };
    uint8_t jmp5[5] = { 0xE9, 0, 0, 0, 0 };

    put_rel32(jmp6 + 1, 0x03D8F235ULL, cave1);
    if (!patch_text_site(pid, 0x03D8F230ULL, orig_prolog, jmp6, 6, "CanCarry")) return 0;

    put_rel32(jmp6 + 1, 0x022D0525ULL, cave2);
    if (!patch_text_site(pid, 0x022D0520ULL, orig_prolog, jmp6, 6, "DropSwap")) return 0;

    put_rel32(jmp6 + 1, 0x044490B5ULL, cave3);
    if (!patch_text_site(pid, 0x044490B0ULL, orig_prolog, jmp6, 6, "MoveUnEq")) return 0;

    put_rel32(jmp5 + 1, 0x01ED777CULL, cave4);
    if (!patch_text_site(pid, 0x01ED7777ULL, orig_1ed7777, jmp5, 5, "AttachDrop")) return 0;

    put_rel32(jmp6 + 1, 0x042C42C5ULL, cave5);
    if (!patch_text_site(pid, 0x042C42C0ULL, orig_prolog, jmp6, 6, "ConcealSw")) return 0;

    printf("snipers-ingame: installed 5 GTA V Weapon Wheel .text patches\n");
    return 1;
}

int main(void) {
    pid_t pid = find_gta();
    if (!pid) {
        printf("snipers-ingame: GTA VI not found\n");
        return 1;
    }
    printf("snipers-ingame: matched GTA VI pid=%d (bin=%zu bytes)\n", pid, sizeof(snipers_ingame_menu_bin));

    uint64_t plvar5 = 0, vtbl = 0;
    if (!rd_chunk(pid, SNIPERS_PLVAR5_GLOBAL, &plvar5, 8) ||
        plvar5 < 0x1000000000ULL || plvar5 >= 0x2000000000ULL) {
        printf("snipers-ingame: invalid plVar5=0x%llx\n", (unsigned long long)plvar5);
        return 1;
    }
    if (!rd_chunk(pid, plvar5, &vtbl, 8) ||
        (vtbl != SNIPERS_ORIG_VTABLE && vtbl != SNIPERS_SHADOW_VTABLE)) {
        printf("snipers-ingame: unexpected vtbl=0x%llx\n", (unsigned long long)vtbl);
        return 1;
    }

    uint64_t fn_mmap = resolve_sym(pid, "libkernel.sprx", "mmap");
    uint64_t fn_flex = resolve_sym(pid, "libkernel.sprx", "sceKernelMapFlexibleMemory");
    uint64_t fn_alloc_dm = resolve_sym(pid, "libkernel.sprx", "sceKernelAllocateMainDirectMemory");
    uint64_t fn_map_dm   = resolve_sym(pid, "libkernel.sprx", "sceKernelMapDirectMemory");
    uint64_t fn_pad_read = resolve_sym(pid, "libScePad.sprx", "scePadReadState");
    uint64_t fn_pad_get  = resolve_sym(pid, "libScePad.sprx", "scePadGetHandle");
    uint64_t fn_user_ini = resolve_sym(pid, "libSceUserService.sprx", "sceUserServiceGetInitialUser");
    if (!fn_mmap || !fn_flex || !fn_pad_read || !fn_pad_get || !fn_user_ini) {
        printf("snipers-ingame: resolve failed mmap=%llx flex=%llx pad=%llx/%llx user=%llx\n",
               (unsigned long long)fn_mmap, (unsigned long long)fn_flex,
               (unsigned long long)fn_pad_read, (unsigned long long)fn_pad_get,
               (unsigned long long)fn_user_ini);
        return 1;
    }

    SnipersBootstrapCtrl ctrl = {0};
    rd_chunk(pid, SNIPERS_CTRL_BLOCK, &ctrl, sizeof(ctrl));

    // Pause active hook if hot-reloading
    if (ctrl.hook_fn) {
        uint64_t zero = 0;
        wr_chunk(pid, SNIPERS_CTRL_BLOCK + offsetof(SnipersBootstrapCtrl, hook_fn), &zero, 8);
        usleep(80000);
    }

    // Install bootstrap stub & shadow vtable if not already active
    uint64_t orig_slots[4] = {0};
    if (!rd_chunk(pid, SNIPERS_ORIG_VTABLE, orig_slots, sizeof(orig_slots)) ||
        orig_slots[3] != SNIPERS_ORIG_SLOT3_FN) {
        printf("snipers-ingame: orig vtable mismatch\n");
        return 1;
    }

    size_t stub_len = (size_t)(bootstrap_stub_end - bootstrap_stub_start);
    if (kernel_set_vmem_protection(pid, (intptr_t)SNIPERS_CODE_CAVE_PAGE, 0x4000,
                                   PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        printf("snipers-ingame: RWX cave failed\n");
        return 1;
    }
    int stub_ok = wr_chunk(pid, SNIPERS_CODE_CAVE, bootstrap_stub_start, stub_len);
    kernel_set_vmem_protection(pid, (intptr_t)SNIPERS_CODE_CAVE_PAGE, 0x4000,
                               PROT_READ | PROT_EXEC);
    if (!stub_ok) {
        printf("snipers-ingame: stub write failed\n");
        return 1;
    }

    if (!install_wheel_code_patches(pid)) {
        printf("snipers-ingame: WARNING wheel .text patches failed (continuing)\n");
    }

    uint64_t shadow_vtbl[4] = {
        orig_slots[0], orig_slots[1], orig_slots[2], SNIPERS_CODE_CAVE
    };
    if (!wr_chunk(pid, SNIPERS_SHADOW_VTABLE, shadow_vtbl, sizeof(shadow_vtbl))) {
        printf("snipers-ingame: shadow vtable write failed\n");
        return 1;
    }

    // Keep existing mapped_addr if already allocated in this session!
    ctrl.orig_fn = SNIPERS_ORIG_SLOT3_FN;
    ctrl.mmap_fn = fn_mmap;
    ctrl.mmap_hint = SNIPERS_MAP_HINT;
    ctrl.mmap_size = SNIPERS_MAP_SIZE;
    ctrl.hook_fn = 0;
    if (ctrl.mapped_addr != SNIPERS_MAP_HINT) {
        ctrl.mapped_addr = 0;
        ctrl.alloc_done = 0;
    } else {
        ctrl.alloc_done = 1;
    }
    if (!wr_chunk(pid, SNIPERS_CTRL_BLOCK, &ctrl, sizeof(ctrl))) {
        printf("snipers-ingame: ctrl write failed\n");
        return 1;
    }

    // Activate shadow vtable if not already active
    if (vtbl != SNIPERS_SHADOW_VTABLE) {
        uint64_t sv = SNIPERS_SHADOW_VTABLE;
        if (!wr_chunk(pid, plvar5, &sv, 8)) {
            printf("snipers-ingame: vtable swap failed\n");
            return 1;
        }
    }

    // Wait for mapped_addr (up to 1 second)
    for (int i = 0; i < 50 && ctrl.mapped_addr == 0; i++) {
        usleep(20000);
        rd_chunk(pid, SNIPERS_CTRL_BLOCK, &ctrl, sizeof(ctrl));
    }
    if (ctrl.mapped_addr != SNIPERS_MAP_HINT) {
        printf("snipers-ingame: mmap failed (got 0x%llx, ticks=%llu)\n",
               (unsigned long long)ctrl.mapped_addr, (unsigned long long)ctrl.tick_count);
        return 1;
    }

    // Preserve previous GPU flexible memory if hot-reloading so we don't leak it!
    SnipersInGameEnv old_env = {0};
    rd_chunk(pid, ctrl.mapped_addr + SNIPERS_ENV_OFFSET, &old_env, sizeof(old_env));

    // Upload flat menu binary at 0x400000000 (also zero-fill BSS area up to ENV_OFFSET)
    if (sizeof(snipers_ingame_menu_bin) > SNIPERS_ENV_OFFSET - 0x10000) {
        printf("snipers-ingame: menu binary too large!\n");
        return 1;
    }
    if (!wr_chunk(pid, ctrl.mapped_addr, snipers_ingame_menu_bin, sizeof(snipers_ingame_menu_bin))) {
        printf("snipers-ingame: menu binary upload failed\n");
        return 1;
    }
    uint8_t verify_head[32] = {0};
    if (!rd_chunk(pid, ctrl.mapped_addr, verify_head, sizeof(verify_head)) ||
        memcmp(verify_head, snipers_ingame_menu_bin, sizeof(verify_head)) != 0) {
        printf("snipers-ingame: menu binary readback mismatch!\n");
        return 1;
    }
    // Zero 16 KiB immediately after binary for BSS (g_st etc.)
    uint8_t zeros[4096];
    memset(zeros, 0, sizeof(zeros));
    uint64_t bss_start = ctrl.mapped_addr + sizeof(snipers_ingame_menu_bin);
    for (uint64_t off = 0; off < 0x10000ULL && bss_start + off < ctrl.mapped_addr + SNIPERS_ENV_OFFSET; off += sizeof(zeros)) {
        size_t chunk = sizeof(zeros);
        if (bss_start + off + chunk > ctrl.mapped_addr + SNIPERS_ENV_OFFSET)
            chunk = (size_t)((ctrl.mapped_addr + SNIPERS_ENV_OFFSET) - (bss_start + off));
        wr_chunk(pid, bss_start + off, zeros, chunk);
    }

    SnipersInGameEnv env = {0};
    env.magic = SNIPERS_INGAME_MAGIC;
    env.base_addr = ctrl.mapped_addr;
    env.fn_map_flexible_mem = fn_flex;
    env.fn_alloc_direct_mem = fn_alloc_dm;
    env.fn_map_direct_mem = fn_map_dm;
    env.fn_pad_read_state = fn_pad_read;
    env.fn_pad_get_handle = fn_pad_get;
    env.fn_user_get_initial = fn_user_ini;
    env.enable_mask = 0x01U; /* Start with stage 1 only! */
    uint64_t saved_gpu[2] = {0, 0};
    rd_chunk(pid, SNIPERS_CTRL_BLOCK + 0x50ULL, saved_gpu, sizeof(saved_gpu));
    if (old_env.magic == SNIPERS_INGAME_MAGIC &&
        old_env.gpu_mem >= 0x100000000ULL && old_env.gpu_mem < 0x10000000000ULL &&
        (old_env.gpu_mem & 0x3FFFULL) == 0 &&
        (old_env.gpu_mem_size == 0x210000ULL || old_env.gpu_mem_size == 0x110000ULL)) {
        env.gpu_mem = old_env.gpu_mem;
        env.gpu_mem_size = old_env.gpu_mem_size;
    } else if (saved_gpu[0] >= 0x100000000ULL && saved_gpu[0] < 0x10000000000ULL &&
               (saved_gpu[0] & 0x3FFFULL) == 0 &&
               (saved_gpu[1] == 0x210000ULL || saved_gpu[1] == 0x110000ULL)) {
        env.gpu_mem = saved_gpu[0];
        env.gpu_mem_size = saved_gpu[1];
    } else {
        uint32_t tsharp_check[4] = {0};
        if (rd_chunk(pid, 0x20015C000ULL, tsharp_check, sizeof(tsharp_check)) &&
            tsharp_check[3] == 0x90000FACU) {
            env.gpu_mem = 0x20015C000ULL;
            env.gpu_mem_size = 0x110000ULL; /* safe single-buffer size */
        }
    }
    if (!wr_chunk(pid, ctrl.mapped_addr + SNIPERS_ENV_OFFSET, &env, sizeof(env))) {
        printf("snipers-ingame: env write failed\n");
        return 1;
    }

    // PS5 W^X: mmap maps anon memory RW only; kernel_mprotect marks the 2 MiB region RWX!
    if (kernel_mprotect(pid, (intptr_t)ctrl.mapped_addr, SNIPERS_MAP_SIZE,
                        PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        printf("snipers-ingame: kernel_mprotect RWX failed\n");
        return 1;
    }
    int prot_after = kernel_get_vmem_protection(pid, (intptr_t)ctrl.mapped_addr, 0x4000);
    printf("snipers-ingame: mapped 0x%llx prot_after=%d\n", (unsigned long long)ctrl.mapped_addr, prot_after);
    fflush(stdout);
    if ((prot_after & PROT_EXEC) == 0) {
        printf("snipers-ingame: EXEC bit not set, aborting before hook!\n");
        return 1;
    }

    // Activate in-game menu hook!
    uint64_t entry = ctrl.mapped_addr;
    if (!wr_chunk(pid, SNIPERS_CTRL_BLOCK + offsetof(SnipersBootstrapCtrl, hook_fn), &entry, 8)) {
        printf("snipers-ingame: hook_fn publish failed\n");
        return 1;
    }

    static const uint32_t masks[] = { 0x01U, 0x03U, 0x07U, 0x0FU, 0x1FU };
    for (size_t s = 0; s < sizeof(masks)/sizeof(masks[0]); s++) {
        uint32_t m = masks[s];
        wr_chunk(pid, ctrl.mapped_addr + SNIPERS_ENV_OFFSET + offsetof(SnipersInGameEnv, enable_mask), &m, 4);
        usleep(250000);
        SnipersInGameEnv live = {0};
        if (!rd_chunk(pid, ctrl.mapped_addr + SNIPERS_ENV_OFFSET, &live, sizeof(live)) || live.magic != SNIPERS_INGAME_MAGIC) {
            printf("snipers-ingame: LOST PROCESS at mask=0x%x\n", m);
            return 1;
        }
        printf("snipers-ingame: mask=0x%x stage=%u frames=%llu gpu_ready=%u gpu_mem=0x%llx rc=0x%x pad_h=%d open=%u rasters=%u pushes=%u\n",
               m, live.last_stage, (unsigned long long)live.frames, live.gpu_ready,
               (unsigned long long)live.gpu_mem, (unsigned)live.gpu_init_rc,
               live.pad_handle, live.menu_open, live.rasters, live.pushes);
        fflush(stdout);
        if (live.gpu_mem) {
            uint64_t sg[2] = { live.gpu_mem, live.gpu_mem_size };
            wr_chunk(pid, SNIPERS_CTRL_BLOCK + 0x50ULL, sg, sizeof(sg));
        }
    }
    return 0;
}

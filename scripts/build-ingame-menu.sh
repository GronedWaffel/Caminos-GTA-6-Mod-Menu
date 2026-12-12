#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
sdk="${PS5_PAYLOAD_SDK:-/opt/ps5-payload-sdk}"
out="$root/build"
mkdir -p "$out"

# 1. Compile freestanding PIC flat in-game menu binary (zero relocations)
zig cc -target x86_64-linux-none -march=znver2 -fPIC -ffreestanding -fno-stack-protector \
    -fno-plt -fno-asynchronous-unwind-tables -O2 -std=c11 -Wall -Wextra -Werror \
    -I"$root/resident" \
    -c "$root/resident/ingame_menu.c" -o "$out/ingame_menu.o"

zig ld.lld -nostdlib -static --no-dynamic-linker -T "$root/resident/ingame_menu.ld" \
    "$out/ingame_menu.o" -o "$out/ingame_menu.elf"

# Extract flat raw binary and embed as C byte array
objcopy -O binary "$out/ingame_menu.elf" "$out/ingame_menu.bin"

python3 - "$out/ingame_menu.bin" "$out/ingame_menu_bin.h" <<'PY'
import sys
data = open(sys.argv[1], "rb").read()
with open(sys.argv[2], "w") as f:
    f.write("#pragma once\n#include <stdint.h>\nstatic const uint8_t snipers_ingame_menu_bin[] = {\n")
    for i in range(0, len(data), 16):
        f.write("    " + ", ".join(f"0x{b:02x}" for b in data[i:i+16]) + ",\n")
    f.write("};\n")
print(f"Embedded ingame_menu.bin: {len(data)} bytes")
PY

# 2. Compile PS5 loader ELF
common=(-target x86_64-linux-none -U__linux__ -D__FreeBSD__=11 -D__PS5__
        -isystem "$sdk/target/include" -march=znver2 -fPIC -fno-stack-protector
        -fno-plt -ffunction-sections -fdata-sections -O2 -std=c11 -Wall -Wextra -Werror)
zig cc "${common[@]}" -I"$out" -I"$root/installer" -I"$root/resident" \
    -c "$root/installer/ingame_loader.c" -o "$out/ingame_loader.o"
zig cc "${common[@]}" -I"$root/installer" \
    -c "$root/installer/sha256.c" -o "$out/sha256.o"
zig ld.lld --no-dependent-libraries --eh-frame-hdr --gc-sections \
    -pie --hash-style=gnu -z max-page-size=0x4000 \
    -T "$sdk/ldscripts/elf_x86_64.x" \
    "$out/ingame_loader.o" "$out/sha256.o" \
    "$sdk/target/lib/crt1.o" -L "$sdk/target/lib" \
    --start-group "$sdk/target/lib/libc.a" -ldl --end-group \
    -lkernel_web -lSceLibcInternal \
    -o "$out/Caminos.elf"

file "$out/Caminos.elf"

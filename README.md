<img width="365" height="372" alt="Screenshot 2026-12-12 020610" src="https://github.com/user-attachments/assets/7b2dc087-9cca-449a-82aa-7e51fbfb6878" />

 
 CAMINOS — GTA VI Story Trainer (PS5)

**By: GronnedWaffel**

A zero-`ptrace`, freestanding in-game Story Trainer & GPU-rendered overlay menu for **Grand Theft Auto VI** on PS5 (`PPSA38500` `01.002.001`).

## Features

### Player
- **Clear Wanted Level** — Instantly wipes stars, active law incidents, regional wanted zones, and witness recognition
- **Never Wanted** — Locks wanted level at 0 and auto-clears law incidents
- **Set Wanted Stars** — Cycle wanted level (`0–5` stars)
- **Police Ignore Me** & **Forget Outfit & Face**
- **God Mode**, **Full Heal**, **Unlimited Focus**, **Unlimited Stamina**, **Infinite Breath**
- **Super Jump**, **Slow Motion** (`1.0x / 0.6x / 0.35x / 0.15x`), **Invisible**, **Everyone Ignores You**, **Seatbelt**

### Weapons
- **Unlimited Ammo** & **No Reload**
- **Carry Every Gun** — Raises inventory firearm carry cap to 64
- **Pick a Gun** — Browse all 111 GTA VI weapons with official in-game names and spawn & equip any weapon directly into your hand
- **Next Carried Gun** — Cycle carried weapons from the menu or via **L1 + R1** in-game
- **Invisible Weapon**

### Weapon Editor (Gun Store)
- Dedicated 2-level Gun Store tab that auto-scans your currently held firearm
- **Max All Attachments** & **Reset To Stock**
- Browse every functional slot (`Optic`, `Scope`, `Muzzle`, `Barrel`, `Magazine`, `Grip`, `Stock`, `Underbarrel`, `Laser`, `Flashlight`, etc.) and cosmetic slot (`Primary/Secondary/Tertiary/Inner Metal`, `Polymer`, `Camo`, `Wood`, `Reticle`, etc.)
- Displays official in-game names with `ACTIVE` badges and automatically equips & rebuilds the weapon model in-hand

### Vehicle
- **Vehicle Protection** (invincible + zero cosmetic damage), **Fix Current Car**, **Flip Car**
- **Max Car Upgrades**, **Bulletproof Tyres**, **Remove Car Tracker**

### World
- **Reveal Map** (clears fog of war across Leonida), **Teleport to Waypoint**, **Force HUD Active**
- **Time of Day** (`06:00–03:00`), **Freeze Time**, **Weather** (Sunny → Hurricane / Sandstorm), **Hold Weather**
- **Blackout**, **Ghost Town**, **Night Vision**

### Story & Stats
- **Max Stats (Muscle / Cardio / Focus)** — Sets real 4/4 progression tiers for both Jason and Lucia
- **Skip Crash-Out Scene** — Blocks free-roam hard crash cinematics
- **Pin Relationship** (`0–100%`) & **Pin Criminal Profile** (`Professional` → `Reckless`)

### Outfits
- Dedicated scrollable outfit browser with **1,780 named GTA VI outfits** and async drawable streaming

## Controls
- **L1 + R3** — Toggle **CAMINOS** menu
- **D-Pad Left / Right** — Switch category tabs
- **D-Pad Up / Down** — Navigate options (`L2 / R2` jumps 10 rows in long lists)
- **Cross (X)** — Toggle / Select / Equip
- **Circle (O)** — Go back / Close menu
- **L1 + R1** (menu closed) — Cycle **Next Carried Gun**

## Repository Layout
```
├── installer/
│   ├── ingame_loader.c      # Zero-ptrace PS5 loader & vtable hook installer
│   ├── target_profile.h     # Target game build verification (PPSA38500 01.002.001)
│   ├── sha256.c / sha256.h  # Build hash verification
├── resident/
│   ├── ingame_menu.c        # Freestanding PIC in-game trainer & GPU HUD renderer
│   ├── ingame_env.h         # Loader <-> resident shared environment struct
│   ├── ingame_menu.ld       # Flat PIC linker script
│   ├── menu_font.inc        # Baked anti-aliased UI font
│   ├── outfit_names.inc     # PIC outfit name lookup table (1,780 entries)
│   └── wep_editor_tables.inc# PIC weapon catalog & attachment slot tables
└── scripts/
    ├── build-ingame-menu.sh # Build script (outputs build/Caminos.elf)
    └── send-elf.py          # TCP sender for PS5 elfldr
```

## Building

Requires [Zig](https://ziglang.org/), `objcopy`, `python3`, and the [PS5 Payload SDK](https://github.com/ps5-payload-dev/sdk) (defaults to `/opt/ps5-payload-sdk`, override with `PS5_PAYLOAD_SDK`).

```bash
bash scripts/build-ingame-menu.sh
```

This produces `build/Caminos.elf`.

## Usage

1. Launch GTA VI (`PPSA38500` `01.002.001`) on your PS5 and load into gameplay.
2. Send `build/Caminos.elf` to `elfldr` (port `9021`):
   ```bash
   python3 scripts/send-elf.py <PS5_IP>
   ```
3. Press **L1 + R3** to toggle the **CAMINOS** menu.

## License

GPL-3.0-or-later

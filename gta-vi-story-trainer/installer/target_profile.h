// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// Target PS5 GTA VI build profile (PPSA38500 01.002.001).
// The loader verifies title ID, code SHA-256, and map base before patching.
#define GTA_VI_TITLE_ID         "PPSA38500"
#define GTA_VI_CONTENT_ID       "EP1004-PPSA38500_00-GRANDTHEFTAUTO00"
#define GTA_VI_CODE_SHA256      "39c00840a1468e1bd098ef3279c7f4fc8127484f29a25f98a08ca08640f2baff"
#define GTA_VI_CODE_BASE        0x400000ULL
#define GTA_VI_CODE_LENGTH      150388736ULL
#define GTA_VI_SELF_CODE_OFFSET 0x485D0ULL

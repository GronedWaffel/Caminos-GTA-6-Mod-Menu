// SPDX-License-Identifier: GPL-3.0-or-later
// CAMINOS (By: GronnedWaffel) — Zero-Ptrace In-Game Story Trainer for PS5 GTA VI (PPSA38500 01.002.001).
// Runs directly on GTA VI's main update thread right before the 2D HUD graphics-list flip.
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "ingame_env.h"

/* ---- Baked DroidSans 32px font (4-bit coverage) ---- */
typedef struct {
    uint32_t offset;
    uint8_t w, h;
    int8_t xoff, yoff;
    uint16_t advance;
} BakedGlyph;

#include "menu_font.inc"
#include "outfit_names.inc"
#include "wep_editor_tables.inc"

/* ---- Exact GTA VI (000_400000.bin) addresses ---- */
#define VA_NATIVE_LOCK           0x0EAB6F10ULL
#define VA_NATIVE_LOCK_ACQUIRE   0x00401050ULL
#define VA_NATIVE_LOCK_RELEASE   0x00401000ULL
#define VA_TXD_LOOKUP            0x06FA2B50ULL
#define VA_GFX_LIST              0x0C742EE0ULL
#define VA_GFX_LIST_INDEX        0x0EAB6FE8ULL

#define VA_PLAYER_MGR_PTR        0x0E0DBCB0ULL
#define VA_ECS_TABLE_STRIDE      0x0E0ECE4CULL
#define VA_ECS_TABLE_PTR         0x0E0ECE58ULL
#define VA_ECS_POOLS_PTR         0x0E0ECE68ULL
#define VA_ECS_GROUP_BASE        0x0EB6F704ULL

#define VA_NATIVE_PLAYER_PED_ID            0x0707C1D0ULL
#define VA_NATIVE_GET_VEH_PED_IS_USING     0x06EEEB50ULL
#define VA_NATIVE_GET_ENTITY_COORDS        0x06F5D2E0ULL
#define VA_NATIVE_GET_CLOSEST_VEHICLE      0x07197290ULL
#define VA_NATIVE_CLEAR_WANTED             0x06FBAD60ULL
#define VA_NATIVE_CLEAR_LAW_ALT            0x06FBB980ULL
#define VA_NATIVE_CLEAR_LAW_REGION_PED     0x06FC1B30ULL
#define VA_NATIVE_CLEAR_LAW_AREA           0x06FC3E80ULL
#define VA_NATIVE_CLEAR_LAW_PED_STATE      0x06FC1E60ULL
#define VA_NATIVE_CLEAR_LAW_PED_FLAGS      0x06FC1F80ULL
#define VA_NATIVE_CLEAR_CRIME_EVENT        0x06F940C0ULL
#define VA_NATIVE_GET_PED_INCIDENT         0x06FBDF40ULL
#define VA_NATIVE_DOES_INCIDENT_EXIST      0x06FC5700ULL
#define VA_NATIVE_WANTED_AREA_SET          0x06FBBF50ULL
#define VA_NATIVE_DELETE_INCIDENT          0x06FC4C80ULL
#define VA_NATIVE_CANCEL_POLICE_REPORTS    0x06ECF390ULL
#define VA_NATIVE_SET_MAX_WANTED           0x06FBBEA0ULL
#define VA_NATIVE_SET_POLICE_IGNORE        0x06FBA9D0ULL
#define VA_NATIVE_SET_DISABLE_WANTED       0x06FBF3E0ULL
#define VA_NATIVE_SET_ATTR_BASE_RANK       0x06EE5490ULL
#define VA_NATIVE_STAT_ID_SET_INT          0x070BC4D0ULL
#define VA_NATIVE_PROGRESS_SKILL_SET       0x070C1F60ULL
#define VA_LAW_INCIDENT_POOL_PTR           0x0D174880ULL
#define VA_SKILL_PROGRESSION_CFG_PTR       0x0C71F3B0ULL
#define VA_SCRIPT_THREAD_HASH_CAP          0x0E946310ULL
#define VA_SCRIPT_THREAD_HASH_TBL          0x0E946318ULL
#define VA_NATIVE_SET_VEHICLE_FIXED        0x07195430ULL
#define VA_NATIVE_SET_VEH_ON_GROUND        0x071B2690ULL
#define VA_NATIVE_SET_VEHICLE_TYRE_FIXED   0x0719EA20ULL
#define VA_NATIVE_SET_VEHICLE_STRONG       0x07196F10ULL
#define VA_NATIVE_SET_VEH_VISIBLY_DAMAGED  0x071BA9A0ULL
#define VA_NATIVE_SET_VEHICLE_MOD_KIT      0x07196DE0ULL
#define VA_NATIVE_SET_VEH_TYRES_CAN_BURST  0x071AA5B0ULL
#define VA_NATIVE_SET_VEH_CHEAT_POWER      0x071B8C00ULL
#define VA_NATIVE_MOD_VEH_TOP_SPEED        0x071A3360ULL
#define VA_NATIVE_SET_VEH_STRONG_AXLES     0x071ADEF0ULL
#define VA_NATIVE_SET_VEH_NO_ENG_FIRES     0x07199180ULL
#define VA_NATIVE_SET_VEH_NO_TANK_DMG      0x071A6F70ULL
#define VA_NATIVE_SET_VEH_NO_EXPLODE       0x071C6B50ULL
#define VA_NATIVE_SET_VEH_CRASH_FLAG       0x071AA800ULL
#define VA_NATIVE_CLEAR_VEH_CRASH_TASK     0x0713D470ULL
#define VA_NATIVE_IS_CINEMATIC_CAM         0x06F1D0C0ULL
#define VA_NATIVE_STOP_GAMEPLAY_CAM_SHAKE  0x06F1CD30ULL
#define VA_NATIVE_STOP_CINEMATIC_SHOT      0x070BF720ULL
#define VA_NATIVE_SET_RELATIONSHIP         0x070AFBC0ULL
#define VA_NATIVE_HIDE_PED_WEAPONS         0x07177E70ULL
#define VA_NATIVE_IS_PED_WEP_HOLSTERED     0x0718A3E0ULL
#define VA_NATIVE_GIVE_WEAPON_COLLECTION   0x0717A0B0ULL
#define VA_GIVE_WEP_COLL_INTERNAL          0x01EDC2B0ULL
#define VA_PED_INV_COMP_GET                0x01EDFF60ULL
#define VA_PED_WEP_COMP_GET                0x00796CC0ULL
#define VA_OBJECT_POOL_PTR                 0x0E0EBCB0ULL
#define VA_ENTITY_VIS_COMP_GET             0x00897140ULL
#define VA_INV_ADD_ITEM                    0x03D14BF0ULL
#define VA_WEAPON_INFO_MGR_PTR             0x0DC27420ULL
#define VA_WEAPON_INFO_BASE_PTR            0x0EA7DAC0ULL
#define VA_NATIVE_GET_WARDROBE_HANDLE      0x06FB1360ULL
#define VA_NATIVE_APPLY_WARDROBE_HANDLE    0x06FB3E90ULL
#define VA_NATIVE_SET_WARDROBE_OUTFIT      0x06FB4010ULL
#define VA_EVENT_MGR_PTR                   0x0E0EBCB8ULL
#define VA_EVENT_INIT                      0x0206C930ULL
#define VA_EVENT_DISPATCH                  0x0087CCA0ULL
#define VA_EVENT_CLEANUP                   0x008786D0ULL
#define VA_TEMP_EVENT_VTABLE               0x0A434AC0ULL
#define VA_NATIVE_IS_WAYPOINT_ACTIVE       0x07115650ULL
#define VA_NATIVE_GET_WAYPOINT_COORDS      0x07116CB0ULL
#define VA_NATIVE_SET_ENTITY_COORDS        0x06F5E540ULL
#define VA_NATIVE_GET_GROUND_Z             0x06FCFE30ULL
#define VA_NATIVE_REQUEST_COLLISION        0x070D23B0ULL
#define VA_NATIVE_SET_MINIMAP_MODE         0x071171D0ULL
#define VA_NATIVE_SET_CTRL_VAL_NEXT        0x07032B60ULL
#define VA_HUD_REVEAL_CTRL_PTR             0x0B3AB5C0ULL
#define VA_HUD_MGR_PTR                     0x0B3AEF78ULL
#define VA_HUD_REVEAL_STATE_FN             0x0570B0B0ULL
#define VA_HUD_REVEAL_RESET_FN             0x0570AF40ULL
#define VA_UI_FLAGS_MGR_PTR                0x0D036080ULL
#define VA_UI_FLAGS_ALLOC_FN               0x033A8B20ULL
#define VA_UI_FLAGS_SET_FN                 0x033A89C0ULL
#define VA_HUD_VITALS_TIMER1               0x0AD5EC6CULL
#define VA_HUD_VITALS_TIMER2               0x0AD5EC70ULL
#define VA_GAME_TIME_MS                    0x0EB91160ULL
#define VA_INV_INVALID_TX                  0x0DB96260ULL
#define VA_CAM_CIN_DIRECTOR_PTR            0x0B1B7128ULL
#define VA_CAM_CIN_VTABLE                  0x0A31BC00ULL
#define VA_CAM_CIN_UPDATE                  0x04A96030ULL
#define VA_OUTFIT_STREAM_REQ               0x01D07E80ULL
#define VA_OUTFIT_APPLY_PED                0x01F5C5E0ULL
#define VA_NATIVE_GET_PLAYER_CHAR_HASH     0x0707C8D0ULL
#define VA_NATIVE_SET_PERSCHAR_OUTFIT      0x07071B10ULL
#define VA_OUTFIT_DB_PTR                   0x0B50C730ULL
#define VA_PERSCHAR_CAP                    0x0B5424A0ULL
#define VA_PERSCHAR_TBL                    0x0B5424A8ULL
#define VA_PERSCHAR_META_DB                0x0CF1FA38ULL
#define VA_PERSCHAR_MODEL_KEY              0x02454580ULL
#define VA_MODEL_MAP_MOD                   0x0E961804ULL
#define VA_MODEL_MAP_BASE                  0x0E96180CULL
#define VA_MODEL_POOL_BASE                 0x0EB58058ULL
#define VA_MODEL_POOL_STRIDE               0x0EB58060ULL
#define VA_MODEL_POOL_BITS                 0x0EB58078ULL
#define VA_REL_TEMP_MGR_PTR                0x0C71F340ULL
#define VA_TEMPERAMENT_LOOKUP              0x06235E30ULL
#define VA_TEMP_NOTIFY                     0x0420BB50ULL
#define VA_ITEM_DATABASE_PTR               0x0E0EDB10ULL
#define VA_NATIVE_SET_ENTITY_INVINCIBLE    0x06F63A70ULL
#define VA_NATIVE_FOW_REVEAL_COORD         0x07115A90ULL
#define VA_NATIVE_DISABLE_CONTROL_ACTION   0x07032120ULL

#define VA_WANTED_CLEAR_CORE               0x033549C0ULL
#define VA_WANTED_AREA_REMOVE              0x05FC8170ULL
#define VA_LAW_CLEAR_ALL_INCIDENTS         0x058CF5A0ULL
#define VA_LAW_CLEAR_DISPATCH_REPORTS      0x058CFC90ULL
#define VA_LAW_CLEAR_COP_TASKS             0x0657D2A0ULL
#define VA_LAW_CLEAR_RESPONSE_SQUADS       0x05D85300ULL

/* ---- Verified GTA VI 01.002.001 natives ported from LeonidaMenu v0.6 ---- */
#define VA_NATIVE_GET_PARTNER_PED_ID       0x0707C390ULL
#define VA_NATIVE_GET_WANTED_LEVEL         0x06FB9B40ULL
#define VA_NATIVE_SET_WANTED_LEVEL         0x06FB9F60ULL
#define VA_NATIVE_GET_MAX_WANTED_LEVEL     0x06FBBB20ULL
#define VA_NATIVE_GET_WANTED_THRESHOLD     0x06FBE9A0ULL
#define VA_NATIVE_SET_WANTED_POINTS_CAP    0x06FBBF00ULL
#define VA_NATIVE_FORGET_OUTFIT_FACE       0x06FC01A0ULL
#define VA_NATIVE_END_INCIDENT             0x06FBEF90ULL
#define VA_NATIVE_SET_INF_AMMO_NATIVE      0x0717CBC0ULL
#define VA_NATIVE_SET_NO_RELOAD            0x07183800ULL
#define VA_NATIVE_SET_WEP_VISIBLE          0x0718AA10ULL
#define VA_NATIVE_EQUIP_WEAPON_BY_GUID     0x07189450ULL
#define VA_NATIVE_SET_ENTITY_HEALTH        0x06F5E690ULL
#define VA_NATIVE_GET_ENTITY_MAX_HEALTH    0x06F5D3F0ULL
#define VA_NATIVE_SET_PED_MAX_TIME_UW      0x070534C0ULL
#define VA_NATIVE_IS_PED_JUMPING           0x070373F0ULL
#define VA_NATIVE_GET_ENTITY_VELOCITY      0x06F64340ULL
#define VA_NATIVE_SET_ENTITY_VELOCITY      0x06F641E0ULL
#define VA_NATIVE_SET_TIME_SCALE           0x06FC4840ULL
#define VA_NATIVE_SET_ENTITY_VISIBLE       0x06F60110ULL
#define VA_NATIVE_SET_EVERYONE_IGNORE_1    0x06F57B80ULL
#define VA_NATIVE_SET_EVERYONE_IGNORE_2    0x06F59930ULL
#define VA_NATIVE_SET_EVERYONE_IGNORE_3    0x06F58D00ULL
#define VA_NATIVE_SET_EVERYONE_IGNORE_4    0x070337B0ULL
#define VA_NATIVE_SET_VEHICLE_FIXED_ALT    0x07191510ULL
#define VA_NATIVE_SET_BLACKOUT             0x06F80110ULL
#define VA_NATIVE_SET_PED_DENSITY          0x07065DA0ULL
#define VA_NATIVE_SET_SCENARIO_PED_DENS    0x0706A230ULL
#define VA_NATIVE_SET_AMBIENT_PED_DENS     0x0706ABE0ULL
#define VA_NATIVE_SET_VEH_DENSITY          0x071C3B10ULL
#define VA_NATIVE_SET_NIGHTVISION          0x070C7E20ULL
#define VA_NATIVE_SET_CLOCK_TIME           0x06F144D0ULL
#define VA_NATIVE_SET_WEATHER              0x06FC52E0ULL
#define VA_NATIVE_SET_WEATHER_TRANS        0x06FC57E0ULL
#define VA_NATIVE_GET_HELD_WEAPON_GUID     0x0718CA90ULL
#define VA_NATIVE_SET_CURRENT_PED_WEAPON   0x0717EBC0ULL
#define VA_NATIVE_REBUILD_PED_WEAPONS      0x07181B10ULL
#define VA_NATIVE_GET_CUR_PED_WEAPON       0x0717D7E0ULL
#define VA_NATIVE_INV_GET_SLOT_COUNT       0x06FEB350ULL
#define VA_NATIVE_INV_GET_SLOT_ITEM        0x06FE5510ULL
#define VA_NATIVE_INV_SET_EQUIPPED         0x06FE6370ULL
#define VA_NATIVE_INV_TX_CHECK             0x06FE23E0ULL
#define VA_NATIVE_INV_TX_CREATE            0x06FE3B90ULL
#define VA_NATIVE_INV_TX_ADD_ACTION        0x06FE8EB0ULL
#define VA_NATIVE_INV_TX_COMMIT            0x06FE1F00ULL
#define VA_NATIVE_INV_TX_CANCEL            0x06FE3DA0ULL
#define VA_GXT2_LOOKUP                     0x03D1DC90ULL
#define VA_UI_ITEM_CATALOG_PTR             0x0E0F0030ULL
#define VA_LAW_CLEAR_WITNESS_MEMORY        0x06240B80ULL
#define VA_LAW_CLEAR_AUDIO_QUEUE           0x04115C00ULL
#define VA_LAW_CLEAR_BLIPS_ZONES           0x054E0160ULL
#define VA_LAW_CLEAR_PURSUIT_MARKERS       0x054DFFC0ULL
#define VA_LAW_CLEAR_REGION_ZONE           0x05848720ULL
#define VA_LAW_COP_MGR_PTR                 0x0DC3C188ULL
#define VA_LAW_SQUAD_MGR_PTR               0x0E0D5A88ULL
#define VA_LAW_AUDIO_MGR_PTR               0x0DC270F8ULL
#define VA_LAW_REGIONS_ARRAY               0x0C96BB70ULL
#define VA_LAW_REGIONS_COUNT               0x0C96BCF0ULL
#define VA_CCONTROL_PLAYER                 0x0DBB30A0ULL
#define VA_CCONTROL_FRONTEND               0x0DBB69B0ULL
#define VA_CCONTROL_DISABLE_ENTRY          0x025D94F0ULL
#define VA_ENTITY_RESOLVE                  0x00ACCC70ULL
#define VA_VEH_COMP_MGR_GET                0x00A9CB50ULL
#define VA_VEH_COMP_REMOVE                 0x03143BE0ULL

#define TEMPLATE_TXD_HASH        0xFEE7DFDA875924C4ULL
#define TEMPLATE_NAME_HASH       0x82079169U

#define TEX_W                    512U
#define TEX_H                    512U
#define TEX_BYTES                (TEX_W * TEX_H * 4ULL) /* 1 MiB */
#define GPU_HEADER_BYTES         0x10000ULL
#define GPU_BLOCK_BYTES_2        (GPU_HEADER_BYTES + 2ULL * TEX_BYTES) /* 2.06 MiB */
#define GPU_BLOCK_BYTES_1        (GPU_HEADER_BYTES + 1ULL * TEX_BYTES) /* 1.06 MiB */
#define GFX_BUFFER_STRIDE        0x7D08ULL
#define GFX_COUNT_OFFSET         0x7D00ULL
#define GFX_ITEM_BYTES           80U
#define GFX_MAX_ITEMS            400U
#define GFX_ORDER_AFTER_HUD      0x24U

/* DualSense ScePadData button masks */
#define PAD_L2        0x00000100U
#define PAD_R2        0x00000200U
#define PAD_L1        0x00000400U
#define PAD_R1        0x00000800U
#define PAD_R3        0x00000004U
#define PAD_UP        0x00000010U
#define PAD_RIGHT     0x00000020U
#define PAD_DOWN      0x00000040U
#define PAD_LEFT      0x00000080U
#define PAD_TRIANGLE  0x00001000U
#define PAD_CIRCLE    0x00002000U
#define PAD_CROSS     0x00004000U
#define PAD_SQUARE    0x00008000U

typedef struct {
    uint64_t lo;
    uint64_t hi;
} EntityRef;

typedef struct {
    uint64_t *args;
    uint64_t *ret;
    int32_t   argc;
    int32_t   pad;
} GtaNativeCtx;

typedef int32_t (*fn_map_flex_t)(void **addr, uint64_t len, int32_t prot, int32_t flags);
typedef int32_t (*fn_alloc_dm_t)(uint64_t len, uint64_t align, int32_t mem_type, int64_t *phys_out);
typedef int32_t (*fn_map_dm_t)(void **addr, uint64_t len, int32_t prot, int32_t flags, int64_t phys, uint64_t align);
typedef int32_t (*fn_pad_read_t)(int32_t handle, void *data);
typedef int32_t (*fn_pad_get_handle_t)(int32_t user_id, int32_t type, int32_t index);
typedef int32_t (*fn_user_initial_t)(int32_t *user_id);
typedef void    (*fn_lock_t)(void *lock);
typedef uint64_t (*fn_txd_lookup_t)(uint64_t txd, uint32_t name);
typedef void    (*fn_native_t)(GtaNativeCtx *ctx);
typedef void    (*fn_wanted_clear_t)(uint64_t wanted_comp, uint32_t reason, uint8_t flag);
typedef void    (*fn_hud_reveal_state_t)(uint64_t ctrl, int32_t state);
typedef void    (*fn_hud_reveal_reset_t)(uint64_t ctrl);
typedef uint32_t (*fn_ui_flags_alloc_t)(uint64_t ui_mgr);
typedef uint8_t  (*fn_ui_flags_set_t)(uint64_t ui_mgr, uint32_t handle, uint32_t hash, uint8_t excl);
typedef void    (*fn_vis_set_visible_t)(uint64_t vis_comp, uint8_t visible, int32_t a3, int32_t a4);
typedef uint32_t (*fn_cam_cin_update_t)(uint64_t cam_cin);
typedef struct { uint64_t q[8]; } OutfitCb64;
typedef uint64_t (*fn_outfit_stream_req_t)(uint32_t *desc, uint64_t prio, uint8_t *zero16, OutfitCb64 cb);
typedef uint8_t (*fn_outfit_apply_ped_t)(
    uint64_t ped_ptr, uint64_t desc_lo, uint32_t desc_hi,
    uint8_t mode, int32_t p5, uint64_t p6, uint64_t p7,
    uint64_t s1, uint64_t s2, uint64_t s3, uint64_t s4,
    uint64_t s5, uint64_t s6, uint64_t s7, uint64_t s8);
typedef void    (*fn_wanted_area_rm_t)(uint64_t wanted_comp, uint32_t area_hash);
typedef void    (*fn_law_clear_incidents_t)(void);
typedef void    (*fn_law_clear_dispatch_t)(int32_t flag);
typedef void    (*fn_law_clear_cop_tasks_t)(uint64_t mgr, uint8_t force_all);
typedef void    (*fn_law_clear_squads_t)(uint64_t mgr, uint8_t p2, uint8_t p3);
typedef void    (*fn_law_clear_witness_t)(void);
typedef void    (*fn_law_clear_audio_t)(uint64_t queue);
typedef void    (*fn_law_clear_blips_t)(uint8_t all_flag);
typedef void    (*fn_law_clear_pursuit_t)(void);
typedef void    (*fn_law_clear_region_t)(uint32_t region_id, uint8_t p2, uint8_t p3, uint8_t p4);
typedef void    (*fn_ccontrol_dis_t)(uint64_t ctrl, const void *handle, uint8_t disable_bindings);
typedef uint64_t (*fn_entity_resolve_t)(const EntityRef *ref);
typedef uint64_t (*fn_veh_comp_mgr_t)(uint32_t handle);
typedef void    (*fn_veh_comp_remove_t)(uint64_t veh_mgr, uint64_t comp_obj, uint64_t arg3);
typedef uint64_t (*fn_temp_lookup_t)(uint32_t char_hash);
typedef void    (*fn_temp_notify_t)(uint32_t char_id, int32_t delta, int32_t reason);
typedef void    (*fn_event_init_t)(void *ev);
typedef void    (*fn_event_dispatch_t)(uint64_t mgr, void *ev, uint32_t flag);
typedef void    (*fn_event_cleanup_t)(void *ev);
typedef uint64_t (*fn_perschar_model_key_t)(uint64_t meta_ptr);
typedef uint64_t (*fn_ped_comp_get_t)(uint32_t ped_handle);
typedef void    (*fn_outfit_commit_t)(uint64_t outfit_obj);
typedef void    (*fn_inv_add_item_t)(int32_t *out_tx, uint64_t inv_list, void *req, void *cb);
typedef void    (*fn_give_wep_coll_int_t)(int32_t *out_id, uint64_t ped_ptr, uint32_t coll_hash,
                                          uint64_t type_hash, uint8_t replace_existing,
                                          uint32_t p6, void *cb1, void *cb2, void *cb3);

/* ---- Minimal freestanding helpers (no libc calls!) ---- */
static void mset(void *dst, uint8_t v, size_t n) {
    uint8_t *p = (uint8_t *)dst;
    for (size_t i = 0; i < n; i++) p[i] = v;
}
static void mcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void scpy(char *dst, const char *src, size_t max) {
    size_t i = 0;
    while (i + 1 < max && src[i]) { dst[i] = src[i]; i++; }
    if (max) dst[i] = '\0';
}
static bool is_heap(uint64_t p) {
    return p >= 0x1000000000ULL && p < 0x2000000000ULL && (p & 7ULL) == 0;
}
static bool is_rw_ptr(uint64_t p) {
    return (p >= 0x1000000000ULL && p < 0x2000000000ULL && (p & 3ULL) == 0) ||
           (p >= 0x080000000000ULL && p < 0x090000000000ULL && (p & 3ULL) == 0);
}

static bool is_data_or_heap(uint64_t p) {
    return is_rw_ptr(p) || (p >= 0x0A000000ULL && p < 0x10000000ULL && (p & 3ULL) == 0);
}

/* ---- Native caller ---- */
static void call_native(uint64_t va, uint64_t *args, int32_t argc, uint64_t *ret) {
    uint64_t dummy_args[4] = {0};
    uint64_t dummy_ret[4] = {0};
    GtaNativeCtx ctx;
    ctx.args = args ? args : dummy_args;
    ctx.ret  = ret  ? ret  : dummy_ret;
    ctx.argc = argc;
    ctx.pad  = 0;
    ((fn_native_t)va)(&ctx);
}

static EntityRef native_player_ped_id(void) {
    uint64_t ret[2] = {0, 0};
    call_native(VA_NATIVE_PLAYER_PED_ID, NULL, 0, ret);
    EntityRef e = { ret[0], ret[1] };
    return e;
}

static EntityRef native_get_veh_using(EntityRef ped) {
    uint64_t args[2] = { ped.lo, ped.hi };
    uint64_t ret[2] = { 0, 0 };
    call_native(VA_NATIVE_GET_VEH_PED_IS_USING, args, 2, ret);
    EntityRef e = { ret[0], ret[1] };
    return e;
}

static bool is_menu_pad_source(uint32_t code) {
    /* Exact RAGE IOMS_PAD_DIGITALBUTTON codes verified live in CControl:
     * 0x3000..0x3003 = D-Pad Up/Down/Left/Right
     * 0x3005         = Circle (RRIGHT)
     * 0x3006         = Cross  (RDOWN)
     * Leaves Left/Right sticks, L2/R2, L1/R1, Square, Triangle, Start, Touchpad 100% free! */
    return (code >= 0x3000U && code <= 0x3003U) || code == 0x3005U || code == 0x3006U;
}

static void disable_ccontrol_menu_buttons(uint64_t ctrl) {
    uint32_t cnt = *(volatile uint32_t *)(ctrl + 0x4CULL);
    uint64_t arr = *(volatile uint64_t *)(ctrl + 0x50ULL);
    uint8_t  gen = *(volatile uint8_t  *)(ctrl + 0x27C5ULL);
    if (!is_heap(arr) || cnt < 2U || cnt > 1024U || gen == 0U) return;

    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    for (uint32_t i = 1U; i < cnt; i++) {
        uint64_t entry = arr + (uint64_t)i * 0x160ULL;
        uint32_t b_cnt = *(volatile uint32_t *)(entry + 0x04ULL);
        uint64_t b_arr = *(volatile uint64_t *)(entry + 0x08ULL);
        if (!is_heap(b_arr) || b_cnt == 0U || b_cnt > 16U) continue;
        bool match = false;
        for (uint32_t j = 0U; j < b_cnt && !match; j++) {
            uint64_t b = *(volatile uint64_t *)(b_arr + (uint64_t)j * 8ULL);
            if (!is_heap(b)) continue;
            uint64_t src_list = *(volatile uint64_t *)(b + 0x10ULL);
            if (!is_heap(src_list)) continue;
            uint32_t s_cnt = *(volatile uint32_t *)(src_list + 0x04ULL);
            uint64_t s_arr = *(volatile uint64_t *)(src_list + 0x08ULL);
            if (!is_heap(s_arr) || s_cnt == 0U || s_cnt > 16U) continue;
            for (uint32_t k = 0U; k < s_cnt; k++) {
                uint32_t code = *(volatile uint32_t *)(s_arr + (uint64_t)k * 8ULL);
                if (is_menu_pad_source(code)) {
                    match = true;
                    break;
                }
            }
        }
        if (match) {
            uint8_t h[4] = { (uint8_t)(i & 0xFFU), (uint8_t)((i >> 8) & 0xFFU), gen, 0U };
            ((fn_ccontrol_dis_t)VA_CCONTROL_DISABLE_ENTRY)(ctrl, h, 1U);
        }
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
}

static void disable_menu_controls_only(void) {
    /* Dynamically block 100% of CControl actions bound to D-Pad, Cross, and Circle
     * on both PLAYER_CONTROL and FRONTEND_CONTROL, leaving walking/driving/camera free! */
    disable_ccontrol_menu_buttons(VA_CCONTROL_PLAYER);
    disable_ccontrol_menu_buttons(VA_CCONTROL_FRONTEND);
    uint64_t phone_args[3] = { 0ULL, 0x4CF871D0ULL, 1ULL };
    call_native(VA_NATIVE_DISABLE_CONTROL_ACTION, phone_args, 3, NULL);
}

/* ---- Direct ECS helpers (exact verified offsets) ---- */
static uint64_t get_player_mgr(uint32_t *out_handle) {
    uint64_t mgr = *(volatile uint64_t *)VA_PLAYER_MGR_PTR;
    if (!is_heap(mgr)) return 0;
    uint8_t etype = *(volatile uint8_t *)(mgr + 0x30ULL);
    if (etype != 3) return 0;
    uint32_t h = *(volatile uint32_t *)(mgr + 0x9CULL);
    if ((h & 0x3E0000U) != 0x60000U || (h & 0x1FFFFU) == 0x1FFFFU) return 0;
    if (out_handle) *out_handle = h;
    return mgr;
}

static uint64_t ecs_player_comp(uint32_t handle, uint32_t type_id, uint64_t min_stride) {
    uint32_t tstride = *(volatile uint32_t *)VA_ECS_TABLE_STRIDE;
    uint64_t table   = *(volatile uint64_t *)VA_ECS_TABLE_PTR;
    uint64_t pools   = *(volatile uint64_t *)VA_ECS_POOLS_PTR;
    if (!tstride || tstride > 1024 || !is_heap(table) || !is_heap(pools)) return 0;
    uint64_t slot = (uint64_t)(handle & 0x1FFFFU) * tstride + type_id;
    uint16_t idx = *(volatile uint16_t *)(table + slot * 2ULL);
    if (idx == 0xFFFFU) return 0;
    uint64_t base   = *(volatile uint64_t *)(pools + (uint64_t)type_id * 16ULL);
    uint64_t stride = *(volatile uint64_t *)(pools + (uint64_t)type_id * 16ULL + 8ULL);
    if (!is_heap(base) || stride < min_stride || stride > 0x100000ULL) return 0;
    uint64_t comp = base + (uint64_t)idx * stride;
    return is_heap(comp) ? comp : 0;
}

static uint64_t ecs_damage_comp(uint64_t mgr) {
    uint32_t h = *(volatile uint32_t *)(mgr + 0x9CULL);
    if ((h & 0x1FFFFU) == 0x1FFFFU) return 0;
    uint64_t grp = VA_ECS_GROUP_BASE + (uint64_t)((h >> 17) & 0x1FU) * 0x238ULL;
    uint32_t tstride = *(volatile uint32_t *)(grp);
    uint64_t table   = *(volatile uint64_t *)(grp + 0x0CULL);
    uint64_t pools   = *(volatile uint64_t *)(grp + 0x1CULL);
    uint8_t  type_id = *(volatile uint8_t  *)(grp + 0x3BULL);
    if (!tstride || tstride > 1024 || type_id == 0xFF || !is_heap(table) || !is_heap(pools)) return 0;
    uint64_t slot = (uint64_t)(h & 0x1FFFFU) * tstride + type_id;
    uint16_t idx = *(volatile uint16_t *)(table + slot * 2ULL);
    if (idx == 0xFFFFU) return 0;
    uint64_t base   = *(volatile uint64_t *)(pools + (uint64_t)type_id * 16ULL);
    uint64_t stride = *(volatile uint64_t *)(pools + (uint64_t)type_id * 16ULL + 8ULL);
    if (!is_heap(base) || stride < 0x11ULL || stride > 0x100000ULL) return 0;
    uint64_t comp = base + (uint64_t)idx * stride;
    return is_heap(comp) ? comp : 0;
}

/* ---- Feature catalog (7 tabs: PLAYER, WEAPONS, WEP EDIT, VEHICLE, WORLD, STORY, OUTFITS) ---- */
#define NUM_PAGES     7
#define PAGE_WEP_EDIT 2
#define PAGE_OUTFITS  6

enum {
    FEAT_CLEAR_WANTED = 0,
    FEAT_NEVER_WANTED,
    FEAT_SET_WANTED_STARS,
    FEAT_POLICE_IGNORE,
    FEAT_FORGET_OUTFIT,
    FEAT_GOD_MODE,
    FEAT_FULL_HEAL,
    FEAT_UNLIMITED_FOCUS,
    FEAT_UNLIMITED_STAMINA,
    FEAT_INF_BREATH,
    FEAT_SUPER_JUMP,
    FEAT_SLOW_MOTION,
    FEAT_INVISIBLE,
    FEAT_EVERYONE_IGNORES,
    FEAT_SEATBELT,
    FEAT_UNLIMITED_AMMO,
    FEAT_NO_RELOAD,
    FEAT_CARRY_EVERY_GUN,
    FEAT_PICK_A_GUN,
    FEAT_NEXT_CARRIED_GUN,
    FEAT_INVIS_WEAPON,
    FEAT_VEH_PROTECT,
    FEAT_FIX_CAR,
    FEAT_FLIP_CAR,
    FEAT_MAX_UPGRADES,
    FEAT_BP_TYRES,
    FEAT_REMOVE_TRACKER,
    FEAT_REVEAL_MAP,
    FEAT_TP_WAYPOINT,
    FEAT_FORCE_HUD,
    FEAT_TIME_OF_DAY,
    FEAT_FREEZE_TIME,
    FEAT_WEATHER,
    FEAT_HOLD_WEATHER,
    FEAT_BLACKOUT,
    FEAT_GHOST_TOWN,
    FEAT_NIGHT_VISION,
    FEAT_MAX_STATS,
    FEAT_NO_CRASHOUT,
    FEAT_PIN_RELATIONSHIP,
    FEAT_PIN_REPUTATION,
    FEAT_COUNT
};

typedef struct {
    uint8_t page;       // 0..6
    uint8_t is_toggle;  // 1=toggle, 0=action
    uint8_t ready;      // 1=implemented, 0=coming soon
    char label[28];
    char desc[48];
} FeatDef;

static const char g_pages[NUM_PAGES][16] = {
    "PLAYER", "WEAPONS", "WEAPON EDITOR", "VEHICLE", "WORLD", "STORY & STATS", "OUTFITS"
};

static const FeatDef g_feats[FEAT_COUNT] = {
    {0, 0, 1, "Clear Wanted Level",   "Instantly wipe stars, incidents & red zones"},
    {0, 1, 1, "Never Wanted",         "Lock wanted level at 0 & auto-clear incidents"},
    {0, 0, 1, "Set Wanted Stars",     "Press X to cycle target wanted level (0-5)"},
    {0, 1, 1, "Police Ignore Me",     "Cops completely ignore your character"},
    {0, 0, 1, "Forget Outfit & Face", "Clear police witness & outfit recognition"},
    {0, 1, 1, "God Mode",             "Invincibility & full health protection"},
    {0, 0, 1, "Full Heal",            "Instantly restore player health to maximum"},
    {0, 1, 1, "Unlimited Focus",      "Infinite Focus / Special Ability meter"},
    {0, 1, 1, "Unlimited Stamina",    "Never run out of sprint or swim stamina"},
    {0, 1, 1, "Infinite Breath",      "Never drown or lose oxygen underwater"},
    {0, 1, 1, "Super Jump",           "Launch high into the air when jumping"},
    {0, 1, 1, "Slow Motion",          "Press X to cycle time scale (1.0/0.6/0.35/0.15)"},
    {0, 1, 1, "Invisible",            "Make player ped invisible to camera"},
    {0, 1, 1, "Everyone Ignores You", "NPCs & cops ignore you completely"},
    {0, 1, 1, "Seatbelt",             "Prevent falling off bikes or windshields"},
    {1, 1, 1, "Unlimited Ammo",       "No ammo consumption or clip drain"},
    {1, 1, 1, "No Reload",            "Fire continuously without ever reloading"},
    {1, 1, 1, "Carry Every Gun",      "Raise inventory gun cap to 64 (LeonidaMenu)"},
    {1, 0, 1, "Pick a Gun",           "Browse all 111 GTA VI weapons & spawn any gun"},
    {1, 0, 1, "Next Carried Gun",     "Equip next carried gun (or L1+R1 in-game!)"},
    {1, 1, 1, "Invisible Weapon",     "Hide currently held weapon model"},
    {3, 1, 1, "Vehicle Protection",   "Invincible car with zero cosmetic damage"},
    {3, 0, 1, "Fix Current Car",      "Fully repair engine, body, lights & tyres"},
    {3, 0, 1, "Flip Car",             "Set upside-down or stuck vehicle on wheels"},
    {3, 0, 1, "Max Car Upgrades",     "Max engine, turbo, armor & bulletproof tyres"},
    {3, 1, 1, "Bulletproof Tyres",    "Keep current vehicle tyres bulletproof"},
    {3, 0, 1, "Remove Car Tracker",   "Strip GPS tracker from current/nearest car"},
    {4, 0, 1, "Reveal Map",           "Clear all fog of war across Leonida"},
    {4, 0, 1, "Teleport to Waypoint", "Warp player or car to active map waypoint"},
    {4, 1, 1, "Force HUD Active",     "Keep minimap & vitals permanently visible"},
    {4, 0, 1, "Time of Day",          "Press X to cycle clock hour (06:00-03:00)"},
    {4, 1, 1, "Freeze Time",          "Lock the current time of day permanently"},
    {4, 0, 1, "Weather",              "Press X to cycle weather (Sunny to Hurricane)"},
    {4, 1, 1, "Hold Weather",         "Lock picked weather so it never changes"},
    {4, 1, 1, "Blackout",             "Cut all city power & street lights"},
    {4, 1, 1, "Ghost Town",           "Zero traffic & ambient pedestrians"},
    {4, 1, 1, "Night Vision",         "Toggle night vision display mode"},
    {5, 0, 1, "Max Stats (M/C/F)",    "Set real 4/4 Muscle, Cardio & Focus tiers"},
    {5, 1, 1, "Skip Crash-Out Scene", "Block free-roam hard crash cinematic completely"},
    {5, 1, 1, "Pin Relationship",     "Press X to cycle & lock relationship (0-100%)"},
    {5, 1, 1, "Pin Criminal Profile", "Press X to cycle & lock Criminal Profile tier"},
};

/* ---- Saved toggle states for 100% clean restoration ---- */
typedef struct {
    bool initialized;
    bool open;
    int  page;
    int  row;
    int  row_scroll;
    bool dirty;
    uint32_t prev_buttons;
    uint32_t hold_frames;
    uint32_t tick_frame;

    // LeonidaMenu ported state
    int  wanted_target_stars;
    int  slowmo_mode;
    int  time_idx;
    int  weather_idx;
    int  wep_tint_idx;
    int  carry_cycle_idx;
    bool super_jump_air;
    bool prev_invis;
    bool prev_invis_wep;
    bool prev_inf_breath;
    bool prev_police_ignore;
    bool prev_no_reload;
    bool prev_blackout;
    bool prev_nightvis;

    bool enabled[FEAT_COUNT];

    // God mode snapshot
    uint64_t god_addr;
    uint8_t  god_orig_bit;

    // Ammo snapshot
    uint64_t ammo_inv_addr;
    uint8_t  ammo_inv_orig;
    uint64_t ammo_ped_addr;
    uint32_t ammo_ped_orig;

    // Stamina snapshot
    uint64_t stam_addr;
    uint32_t stam_orig_bits;

    // Focus snapshot (slot 0 & slot 1)
    uint64_t focus_addr[2];
    uint8_t  focus_orig[2];

    // Seatbelt snapshot
    uint64_t belt_addr;
    uint16_t belt_orig_state;

    // Vehicle protection & skip crash-out tracked vehicles
    EntityRef prot_veh;
    EntityRef crash_veh;
    int       crash_tail_frames;

    // Stepped Reveal Map state (runs 128 cells/frame for ~1.2s with zero hitch)
    bool fow_active;
    int  fow_x;
    int  fow_y;

    // Clear wanted pulse & post-close button debounce
    int  wanted_clear_frames;
    int  close_block_frames;

    // Pin Relationship & Pin Reputation (Temperament) state
    // rel_mode: 0=OFF, 1=CURR, 2=100%, 3=75%, 4=50%, 5=25%, 6=0%
    int     rel_mode;
    int32_t rel_target;
    int32_t rel_orig_min;
    int32_t rel_orig_max;
    bool    rel_clamps_saved;

    // rep_mode: 0=OFF, 1=CURR, 2=-100 (COOL), 3=-50 (CALM), 4=0 (NEUT), 5=+50 (BOLD), 6=+100 (RECK)
    int     rep_mode;
    float   rep_target_jason;
    float   rep_target_lucia;
    bool    rep_dirty;

    // Expanded Weapon Wheel state (ItemDatabase + CWeaponInfo conceal/no-drop/sling patches)
    bool     wheel_db_patched;
    uint32_t wheel_slot_n;
    uint64_t wheel_slot_addrs[256];
    int32_t  wheel_slot_orig[256];
    uint32_t wheel_max_n;
    uint64_t wheel_max_addrs[512];
    int64_t  wheel_max_orig[512];
    uint32_t wheel_wep_n;
    uint64_t wheel_wep_flag_addrs[256];
    uint8_t  wheel_wep_flag_orig[256];
    uint32_t wheel_nodrop_n;
    uint64_t wheel_nodrop_addrs[256];
    uint8_t  wheel_nodrop_orig[256];
    uint32_t wheel_cat_n;
    uint64_t wheel_cat_addrs[256];
    uint32_t wheel_cat_orig[256];
    uint32_t wheel_sling_n;
    uint64_t wheel_sling_addrs[256];
    uint64_t wheel_sling_orig[256];

    // camCinematicDirector vtable hook state (Skip Crash-Out Scene)
    bool     cam_cin_hooked;
    uint64_t cam_cin_obj;
    uint64_t cam_cin_orig_vt;

    // Give All Weapons stepped queue (ItemDatabase weapon hashes via FUN_03d14bf0)
    bool     give_weps_active;
    int      give_weps_idx;
    int      give_weps_total;
    int      give_weps_cd;
    uint32_t give_weps_hashes[256];

    // Teleport to Waypoint stepped ground-Z resolver
    bool  tp_active;
    float tp_x;
    float tp_y;
    int   tp_frames;
    float tp_probe_z;

    // Force HUD Active timer & UI flag handle state
    int      hud_pulse_cd;
    bool     hud_minimap_forced;
    uint32_t hud_ui_handle;
    bool     hud_ui_registered;

    // Dedicated Outfits Tab browser state + async stream-and-apply queue
    uint32_t outfit_char_hash;
    uint32_t outfit_arch_hash;
    uint32_t outfit_total;
    uint32_t outfit_hashes[256];
    int      outfit_sel;
    int      outfit_scroll;
    int      outfit_equipped_idx;
    bool     outfit_pending;
    uint32_t outfit_desc[3];
    int      outfit_wait_frames;

    // Dedicated Gun-Store Weapon Editor state (Level 0: slots, Level 1: parts)
    bool     wed_valid;
    uint32_t wed_wep_hash;
    uint32_t wed_inv_id;
    uint32_t wed_child_hash;
    uint8_t  wed_held_guid[16];
    uint8_t  wed_child_guid[16];
    char     wed_wep_name[28];
    int      wed_level;       /* 0 = slot list, 1 = part list for active slot */
    int      wed_slot_count;
    int      wed_slot_sel;
    int      wed_slot_scroll;
    uint32_t wed_slot_hashes[40];
    uint8_t  wed_slot_cosm[40];
    uint16_t wed_slot_ncands[40];
    char     wed_slot_names[40][24];
    int      wed_open_slot;   /* index into wed_slot_* when wed_level == 1 */
    int      wed_part_count;
    int      wed_part_sel;
    int      wed_part_scroll;
    uint32_t wed_part_hashes[64];
    uint32_t wed_part_cur_hash;
    uint8_t  wed_part_cur_guid[16];
    bool     wed_part_has_cur;
    char     wed_part_names[64][32];

    // Weapon Editor async equip stepper (waits for purchased item to appear in slot, then equips!)
    bool     wed_equip_pending;
    int      wed_equip_frames;
    uint32_t wed_equip_inv_id;
    uint32_t wed_equip_slot_hash;
    uint32_t wed_equip_target_hash;
    uint32_t wed_equip_wep_hash;
    uint8_t  wed_equip_child_guid[16];
    uint8_t  wed_equip_held_guid[16];

    // Pick-a-Gun 111-weapon browser inside WEAPONS tab
    bool     gun_pick_open;
    int      gun_pick_sel;
    int      gun_pick_scroll;
    bool     gun_equip_pending;
    int      gun_equip_frames;
    uint32_t gun_equip_hash;

    // Weapon Editor delayed holster->rebuild->re-equip visual refresh
    bool     wep_refresh_pending;
    int      wep_refresh_frames;
    uint32_t wep_refresh_hash;
    uint8_t  wep_refresh_guid[16];

    // GPU overlay state
    uint64_t obj[2];
    uint64_t pixels[2];
    int      cur_buf;
    int      gpu_retry_cd;

    char toast[64];
    int  toast_frames;
} MenuState;

static MenuState g_st;

static void set_toast(SnipersInGameEnv *env, const char *msg) {
    scpy(g_st.toast, msg, sizeof(g_st.toast));
    g_st.toast_frames = 120;
    g_st.dirty = true;
    scpy(env->status_line, msg, sizeof(env->status_line));
}

/* ---- Feature implementations ---- */
static void apply_god(bool on) {
    if (!on) {
        if (g_st.god_addr && is_heap(g_st.god_addr & ~7ULL)) {
            uint8_t cur = *(volatile uint8_t *)g_st.god_addr;
            if (g_st.god_orig_bit) cur |= 0x10U; else cur &= ~0x10U;
            *(volatile uint8_t *)g_st.god_addr = cur;
        }
        g_st.god_addr = 0;
        return;
    }
    uint32_t h = 0;
    uint64_t mgr = get_player_mgr(&h);
    if (!mgr) return;
    uint64_t comp = ecs_damage_comp(mgr);
    if (!comp) return;
    uint64_t addr = comp + 0x10ULL;
    if (g_st.god_addr != addr) {
        if (g_st.god_addr) apply_god(false);
        g_st.god_addr = addr;
        g_st.god_orig_bit = (*(volatile uint8_t *)addr & 0x10U) ? 1 : 0;
    }
    *(volatile uint8_t *)addr |= 0x10U;
}

static void apply_ammo(bool on) {
    if (!on) {
        if (g_st.ammo_inv_addr) {
            uint8_t v = *(volatile uint8_t *)g_st.ammo_inv_addr;
            if (g_st.ammo_inv_orig) v |= 1U; else v &= ~1U;
            *(volatile uint8_t *)g_st.ammo_inv_addr = v;
        }
        if (g_st.ammo_ped_addr) {
            uint32_t v = *(volatile uint32_t *)g_st.ammo_ped_addr;
            if (g_st.ammo_ped_orig) v |= 0x800U; else v &= ~0x800U;
            *(volatile uint32_t *)g_st.ammo_ped_addr = v;
        }
        g_st.ammo_inv_addr = 0;
        g_st.ammo_ped_addr = 0;
        return;
    }
    uint32_t h = 0;
    if (!get_player_mgr(&h)) return;
    uint64_t inv_comp = ecs_player_comp(h, 0x26U, 0x20ULL);
    uint64_t ped_comp = ecs_player_comp(h, 0x0FU, 0x15D8ULL);
    if (!inv_comp || !ped_comp) return;
    uint64_t inv = *(volatile uint64_t *)(inv_comp + 0x18ULL);
    if (!is_heap(inv)) return;
    uint64_t inv_addr = inv + 0x44EULL;
    uint64_t ped_addr = ped_comp + 0x15D4ULL;
    if (g_st.ammo_inv_addr != inv_addr || g_st.ammo_ped_addr != ped_addr) {
        if (g_st.ammo_inv_addr) apply_ammo(false);
        g_st.ammo_inv_addr = inv_addr;
        g_st.ammo_inv_orig = (*(volatile uint8_t *)inv_addr & 1U) ? 1 : 0;
        g_st.ammo_ped_addr = ped_addr;
        g_st.ammo_ped_orig = (*(volatile uint32_t *)ped_addr & 0x800U) ? 1 : 0;
    }
    *(volatile uint8_t *)inv_addr |= 1U;
    *(volatile uint32_t *)ped_addr |= 0x800U;
}

static void apply_stamina(bool on) {
    if (!on) {
        if (g_st.stam_addr) {
            *(volatile uint32_t *)g_st.stam_addr = g_st.stam_orig_bits;
        }
        g_st.stam_addr = 0;
        return;
    }
    uint32_t h = 0;
    if (!get_player_mgr(&h)) return;
    uint64_t comp = ecs_player_comp(h, 0x25U, 0x40ULL);
    if (!comp) return;
    uint64_t addr = comp + 0x38ULL;
    if (g_st.stam_addr != addr) {
        if (g_st.stam_addr) apply_stamina(false);
        g_st.stam_addr = addr;
        g_st.stam_orig_bits = *(volatile uint32_t *)addr;
    }
    *(volatile uint32_t *)addr = 0U; /* 0.0f drain multiplier */
}

static void apply_focus(bool on) {
    if (!on) {
        for (int i = 0; i < 2; i++) {
            if (g_st.focus_addr[i]) {
                uint8_t v = *(volatile uint8_t *)g_st.focus_addr[i];
                if (g_st.focus_orig[i]) v |= 0x20U; else v &= ~0x20U;
                *(volatile uint8_t *)g_st.focus_addr[i] = v;
                g_st.focus_addr[i] = 0;
            }
        }
        return;
    }
    uint32_t h = 0;
    if (!get_player_mgr(&h)) return;
    uint64_t comp = ecs_player_comp(h, 0x41U, 0x80ULL);
    if (!comp) return;
    for (int i = 0; i < 2; i++) {
        uint64_t slot = *(volatile uint64_t *)(comp + 0x70ULL + (uint64_t)i * 8ULL);
        if (!is_heap(slot)) continue;
        uint64_t addr = slot + 0xBCULL;
        if (g_st.focus_addr[i] != addr) {
            if (g_st.focus_addr[i]) {
                uint8_t v = *(volatile uint8_t *)g_st.focus_addr[i];
                if (g_st.focus_orig[i]) v |= 0x20U; else v &= ~0x20U;
                *(volatile uint8_t *)g_st.focus_addr[i] = v;
            }
            g_st.focus_addr[i] = addr;
            g_st.focus_orig[i] = (*(volatile uint8_t *)addr & 0x20U) ? 1 : 0;
        }
        *(volatile uint8_t *)addr |= 0x20U;
    }
}

static void apply_seatbelt(bool on) {
    if (!on) {
        if (g_st.belt_addr) {
            uint16_t cur = *(volatile uint16_t *)g_st.belt_addr;
            if ((cur & 7U) == 4U) {
                *(volatile uint16_t *)g_st.belt_addr = (uint16_t)((cur & ~7U) | (g_st.belt_orig_state & 7U));
            }
        }
        g_st.belt_addr = 0;
        return;
    }
    uint32_t h = 0;
    if (!get_player_mgr(&h)) return;
    uint64_t comp = ecs_player_comp(h, 0x47U, 0xB1AULL);
    if (!comp) return;
    uint64_t addr = comp + 0xB18ULL;
    if (g_st.belt_addr != addr) {
        if (g_st.belt_addr) apply_seatbelt(false);
        g_st.belt_addr = addr;
        g_st.belt_orig_state = *(volatile uint16_t *)addr & 7U;
    }
    uint16_t cur = *(volatile uint16_t *)addr;
    *(volatile uint16_t *)addr = (uint16_t)((cur & ~7U) | 4U);
}

static void drain_wanted_areas(void) {
    uint32_t h = 0;
    if (!get_player_mgr(&h)) return;
    uint64_t wcomp = ecs_player_comp(h, 0x4AU, 0x5F80ULL);
    if (!wcomp) return;
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    for (int guard = 0; guard < 16; guard++) {
        uint32_t cnt = *(volatile uint32_t *)(wcomp + 0x5F10ULL);
        if (cnt == 0U || cnt > 16U) break;
        uint32_t area_hash = *(volatile uint32_t *)(wcomp + 0x5F14ULL);
        ((fn_wanted_area_rm_t)VA_WANTED_AREA_REMOVE)(wcomp, area_hash);
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
}

static void delete_player_law_incidents(void) {
    uint32_t ph = 0;
    if (!get_player_mgr(&ph)) return;
    uint64_t pool = *(volatile uint64_t *)VA_LAW_INCIDENT_POOL_PTR;
    if (!is_heap(pool)) return;
    uint64_t base      = *(volatile uint64_t *)(pool + 0x00ULL);
    uint32_t elem_size = *(volatile uint32_t *)(pool + 0x08ULL);
    uint32_t cap       = *(volatile uint32_t *)(pool + 0x0CULL);
    uint64_t gen_arr   = *(volatile uint64_t *)(pool + 0x20ULL);
    uint32_t active_m  = *(volatile uint32_t *)(pool + 0x28ULL);
    if (!is_heap(base) || !is_heap(gen_arr) || elem_size < 0xB240U || cap == 0U || cap > 256U) return;

    int32_t ids[32];
    int n = 0;
    for (uint32_t i = 0; i < cap && n < 32; i++) {
        uint32_t g = *(volatile uint32_t *)(gen_arr + (uint64_t)i * 4ULL);
        if ((~g & active_m) != 0U) continue;
        uint64_t inc = base + (uint64_t)i * (uint64_t)elem_size;
        uint32_t suspect = *(volatile uint32_t *)(inc + 0x2A78ULL);
        if (suspect == ph) {
            ids[n++] = *(volatile int32_t *)(inc + 0x2C2CULL);
        }
    }
    for (int i = 0; i < n; i++) {
        uint64_t dargs[1] = { (uint64_t)(uint32_t)ids[i] };
        call_native(VA_NATIVE_DELETE_INCIDENT, dargs, 1, NULL);
    }
}

static void clear_all_law_zones_and_blips(void) {
    /* Exact full law-clear sequence from FUN_086ed300 + FUN_04e30730:
     * - FUN_0657d2a0(_DAT_0dc3c188, 1): clears all police/dispatch combat/pursuit AI tasks
     * - FUN_058cfc90(1): clears all active dispatch waves (_DAT_0dc3c190) & crime reports (_DAT_0c6fd040)
     * - FUN_058cf5a0():  deletes all active Law Incidents in _DAT_0d174880
     * - FUN_05d85300(_DAT_0e0d5a88, 0, 1): clears all active police response squads
     * - FUN_06240b80():  wipes all witness & ped crime awareness (_DAT_0d0360e8 + _DAT_0b5424b0)
     * - FUN_054e0160(1): clears all police/law zone blips in _DAT_0db9ff08
     * - FUN_054dffc0():  clears all active pursuit/wanted markers in _DAT_0c567120
     * - FUN_04115c00():  clears law scanner/audio dispatch queue
     * - FUN_05848720():  destroys every active wanted region / search zone in &DAT_0c96bb70 */
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);

    uint64_t cop_mgr = *(volatile uint64_t *)VA_LAW_COP_MGR_PTR;
    if (is_heap(cop_mgr)) {
        ((fn_law_clear_cop_tasks_t)VA_LAW_CLEAR_COP_TASKS)(cop_mgr, 1U);
    }
    ((fn_law_clear_dispatch_t)VA_LAW_CLEAR_DISPATCH_REPORTS)(1);
    ((fn_law_clear_incidents_t)VA_LAW_CLEAR_ALL_INCIDENTS)();

    uint64_t squad_mgr = *(volatile uint64_t *)VA_LAW_SQUAD_MGR_PTR;
    if (is_heap(squad_mgr)) {
        ((fn_law_clear_squads_t)VA_LAW_CLEAR_RESPONSE_SQUADS)(squad_mgr, 0U, 1U);
    }
    ((fn_law_clear_witness_t)VA_LAW_CLEAR_WITNESS_MEMORY)();
    ((fn_law_clear_blips_t)VA_LAW_CLEAR_BLIPS_ZONES)(1U);
    ((fn_law_clear_pursuit_t)VA_LAW_CLEAR_PURSUIT_MARKERS)();

    uint64_t audio_mgr = *(volatile uint64_t *)VA_LAW_AUDIO_MGR_PTR;
    if (is_heap(audio_mgr)) {
        uint64_t aq = *(volatile uint64_t *)(audio_mgr + 0x18ULL);
        if (is_heap(aq)) {
            ((fn_law_clear_audio_t)VA_LAW_CLEAR_AUDIO_QUEUE)(aq);
        }
    }

    uint32_t rcnt = *(volatile uint32_t *)VA_LAW_REGIONS_COUNT;
    if (rcnt > 0U && rcnt <= 48U) {
        uint32_t rids[48];
        uint32_t n = 0;
        for (uint32_t i = 0; i < rcnt; i++) {
            uint64_t reg = *(volatile uint64_t *)(VA_LAW_REGIONS_ARRAY + (uint64_t)i * 8ULL);
            if (is_heap(reg)) {
                rids[n++] = *(volatile uint32_t *)(reg + 0x184ULL);
            }
        }
        for (uint32_t i = 0; i < n; i++) {
            ((fn_law_clear_region_t)VA_LAW_CLEAR_REGION_ZONE)(rids[i], 0U, 0U, 1U);
        }
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
}

static void expire_wanted_area_regions(void) {
    /* Verified live on PID 134 (1 star in Key Lento while wcomp+0x5EFC == 0):
     * wcomp holds 3 regional Wanted Area / BOLO structs of stride 0x2290 at:
     *   wcomp + 0x5F80 (Region 0), + 0x8210 (Region 1), + 0xA4A0 (Region 2).
     * Inside each slot:
     *   +0x01: dirty/pending flag
     *   +0x48 (+0x5FC8): region wanted stars (e.g. 1)
     *   +0x74 (+0x5FF4): active/visible flags (0x00010001)
     *   +0xD0 (+0x6050): expire timestamp in ms (game_time + ~240,000ms)
     *   +0xD8 (+0x6058): wanted search circle radius in meters (e.g. 314.3f)
     * Expiring +0xD0 = 1 and zeroing stars/flags/radius (while preserving vtable/heap ptrs
     * at +0x10/+0x38/+0x150) forces the engine's own region update to tear down the red/blue
     * wanted area and drop the HUD star cleanly on the very next frame! */
    uint32_t h = 0;
    if (!get_player_mgr(&h)) return;
    uint64_t wcomp = ecs_player_comp(h, 0x4AU, 0x5F80ULL);
    if (!wcomp) return;
    static const uint64_t kRegionOffs[3] = { 0x5F80ULL, 0x8210ULL, 0xA4A0ULL };
    for (int r = 0; r < 3; r++) {
        uint64_t base = wcomp + kRegionOffs[r];
        uint32_t rstars = *(volatile uint32_t *)(base + 0x48ULL);
        uint32_t rflags = *(volatile uint32_t *)(base + 0x74ULL);
        uint32_t rexp   = *(volatile uint32_t *)(base + 0xD0ULL);
        if (rstars != 0U || rflags != 0U || rexp != 0U) {
            *(volatile uint8_t  *)(base + 0x01ULL) = 0U;
            *(volatile uint32_t *)(base + 0x48ULL) = 0U; /* stars = 0 */
            *(volatile uint32_t *)(base + 0x74ULL) = 0U; /* active/visible = 0 */
            *(volatile uint32_t *)(base + 0xD0ULL) = 1U; /* expire immediately */
            *(volatile float    *)(base + 0xD8ULL) = 0.0f; /* radius = 0 */
        }
    }
}

static void clear_wanted_core_all_regions(void) {
    uint32_t h = 0;
    if (!get_player_mgr(&h)) return;
    uint64_t wcomp = ecs_player_comp(h, 0x4AU, 0x5F80ULL);
    if (!wcomp) return;
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    /* param_3 = 1 clears ALL 3 region slots (0x56C0, 0x58A0, 0x5A80) via FUN_030BD570,
     * zeroes score/stars, clears 0x1180 crime table, and fires FUN_03356590 HUD clear! */
    ((fn_wanted_clear_t)VA_WANTED_CLEAR_CORE)(wcomp, 5U, 1U);
    ((fn_wanted_clear_t)VA_WANTED_CLEAR_CORE)(wcomp, 5U, 0U);
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
    expire_wanted_area_regions();
}

static void run_rockstar_script_wanted_clear(EntityRef ped) {
    /* Exact sequence called by Rockstar's own story scripts (shared.zscript 0x4f7a89 / 0x39d192 / gamemodes 0x0e0dfa):
     * 1. 0x06F940C0(ped, 0x11CA4541, 0, 1) — clears active crime/wanted event on ped
     * 2. 0x06FC1E60(ped)                   — clears law/investigation/wanted-area state on ped
     * 3. 0x06FC1F80(ped, 0, 0)             — clears law cooldown/wanted score flags
     * 4. 0x06FBB980(ped)                   — clears active wanted/pursuit state (shared.zscript 0x234b5a)
     * 5. 0x06FC3E80(0,0,0,99999.0f,0x35d4dbb) — clears all law in 99,999m radius (gamemodes 0x0e0dfa)
     * 6. 0x06FBAD60(ped)                   — CLEAR_PLAYER_WANTED_LEVEL
     * 7. id = 0x06FBDF40(ped, 0, 0); if (0x06FC5700(id, 0)) 0x06FC4C80(id) */
    uint64_t ev_args[5] = { ped.lo, ped.hi, 0x11CA4541ULL, 0ULL, 1ULL };
    call_native(VA_NATIVE_CLEAR_CRIME_EVENT, ev_args, 5, NULL);

    uint64_t ped_args[2] = { ped.lo, ped.hi };
    call_native(VA_NATIVE_CLEAR_LAW_PED_STATE, ped_args, 2, NULL);

    uint64_t fl_args[4] = { ped.lo, ped.hi, 0ULL, 0ULL };
    call_native(VA_NATIVE_CLEAR_LAW_PED_FLAGS, fl_args, 4, NULL);

    call_native(VA_NATIVE_CLEAR_LAW_ALT, ped_args, 2, NULL);
    call_native(VA_NATIVE_CLEAR_LAW_REGION_PED, ped_args, 2, NULL);

    uint64_t area_clr[4] = { 0ULL, 0ULL, 0x47C34F80ULL, 0x035D4DBBULL };
    call_native(VA_NATIVE_CLEAR_LAW_AREA, area_clr, 4, NULL);

    call_native(VA_NATIVE_CLEAR_WANTED, ped_args, 2, NULL);

    uint64_t inc_args[4] = { ped.lo, ped.hi, 0ULL, 1ULL };
    uint64_t inc_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_GET_PED_INCIDENT, inc_args, 4, inc_ret);
    int32_t inc_id = (int32_t)inc_ret[0];
    if (inc_id != -1 && inc_id != 0) {
        uint64_t end_args[1] = { (uint64_t)(uint32_t)inc_id };
        call_native(VA_NATIVE_END_INCIDENT, end_args, 1, NULL);
        uint64_t ex_args[2] = { (uint64_t)(uint32_t)inc_id, 0ULL };
        uint64_t ex_ret[2] = { 0, 0 };
        call_native(VA_NATIVE_DOES_INCIDENT_EXIST, ex_args, 2, ex_ret);
        if (ex_ret[0] & 1ULL) {
            uint64_t del_args[1] = { (uint64_t)(uint32_t)inc_id };
            call_native(VA_NATIVE_DELETE_INCIDENT, del_args, 1, NULL);
        }
    }
    uint64_t fgt_args[3] = { ped.lo, ped.hi, 0ULL };
    call_native(VA_NATIVE_FORGET_OUTFIT_FACE, fgt_args, 3, NULL);
    uint64_t set0_args[3] = { ped.lo, ped.hi, 0ULL };
    call_native(VA_NATIVE_SET_WANTED_LEVEL, set0_args, 3, NULL);
}

static bool action_clear_wanted(void) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    clear_wanted_core_all_regions();
    run_rockstar_script_wanted_clear(ped);
    /* Also clear partner ped's wanted/incident state (from LeonidaMenu) */
    uint64_t pret[2] = { 0, 0 };
    call_native(VA_NATIVE_GET_PARTNER_PED_ID, NULL, 0, pret);
    if (pret[0] | pret[1]) {
        EntityRef partner = { pret[0], pret[1] };
        run_rockstar_script_wanted_clear(partner);
    }
    delete_player_law_incidents();
    clear_all_law_zones_and_blips();
    uint64_t ign_on[3] = { ped.lo, ped.hi, 1ULL };
    call_native(VA_NATIVE_SET_POLICE_IGNORE, ign_on, 3, NULL);
    drain_wanted_areas();
    clear_wanted_core_all_regions();
    call_native(VA_NATIVE_CANCEL_POLICE_REPORTS, NULL, 0, NULL);
    uint64_t zero_arg[1] = { 0ULL };
    call_native(VA_NATIVE_SET_MAX_WANTED, zero_arg, 1, NULL);
    g_st.wanted_clear_frames = 120;
    return true;
}

static void action_set_wanted_stars(int stars) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return;
    if (stars <= 0) {
        action_clear_wanted();
        return;
    }
    if (stars > 5) stars = 5;
    uint64_t max_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_GET_MAX_WANTED_LEVEL, NULL, 0, max_ret);
    if ((int32_t)max_ret[0] < stars) {
        uint64_t thr_in[1] = { (uint64_t)(stars + 1) };
        uint64_t thr_out[2] = { 0, 0 };
        call_native(VA_NATIVE_GET_WANTED_THRESHOLD, thr_in, 1, thr_out);
        uint64_t cap_arg[1] = { (thr_out[0] > 0ULL) ? (thr_out[0] - 1ULL) : 0ULL };
        call_native(VA_NATIVE_SET_WANTED_POINTS_CAP, cap_arg, 1, NULL);
    }
    uint64_t six_arg[1] = { 6ULL };
    call_native(VA_NATIVE_SET_MAX_WANTED, six_arg, 1, NULL);
    uint64_t set_args[3] = { ped.lo, ped.hi, (uint64_t)(uint32_t)stars };
    call_native(VA_NATIVE_SET_WANTED_LEVEL, set_args, 3, NULL);
}

static bool action_forget_outfit(void) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    uint64_t args[3] = { ped.lo, ped.hi, 0ULL };
    call_native(VA_NATIVE_FORGET_OUTFIT_FACE, args, 3, NULL);
    return true;
}

static bool action_full_heal(void) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    uint64_t pargs[2] = { ped.lo, ped.hi };
    uint64_t maxh[2] = { 0, 0 };
    call_native(VA_NATIVE_GET_ENTITY_MAX_HEALTH, pargs, 2, maxh);
    uint64_t hval = (maxh[0] >= 100ULL && maxh[0] <= 10000ULL) ? maxh[0] : 200ULL;
    uint64_t sargs[3] = { ped.lo, ped.hi, hval };
    call_native(VA_NATIVE_SET_ENTITY_HEALTH, sargs, 3, NULL);
    return true;
}

static bool action_next_carried_gun(SnipersInGameEnv *env) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    uint64_t guid_lo = 0, guid_hi = 0;
    int total_guns = 0;
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    uint64_t ped_ptr = ((fn_entity_resolve_t)VA_ENTITY_RESOLVE)(&ped);
    if (is_heap(ped_ptr)) {
        uint32_t ph = *(volatile uint32_t *)(ped_ptr + 0x9CULL);
        uint64_t icomp = ((fn_ped_comp_get_t)VA_PED_INV_COMP_GET)(ph);
        if (is_heap(icomp)) {
            uint64_t inv = *(volatile uint64_t *)(icomp + 0x18ULL);
            if (is_heap(inv)) {
                uint32_t cnt = *(volatile uint32_t *)(inv + 0x3B4ULL);
                uint64_t arr = *(volatile uint64_t *)(inv + 0x3B8ULL);
                if (is_heap(arr) && cnt > 0U && cnt <= 1024U) {
                    /* Collect all weapon items (vtable + valid GUID + slot 0x1D2757A5/0x2AE8F328/0x7A78C04D) */
                    uint64_t lo_list[128], hi_list[128];
                    for (uint32_t i = 0; i < cnt && total_guns < 128; i++) {
                        uint64_t it = *(volatile uint64_t *)(arr + (uint64_t)i * 8ULL);
                        if (!is_heap(it)) continue;
                        uint32_t sl = *(volatile uint32_t *)(it + 0x40ULL);
                        if (sl != 0x1D2757A5U && sl != 0x2AE8F328U && sl != 0x7A78C04DU) continue;
                        uint64_t gl = *(volatile uint64_t *)(it + 0x20ULL);
                        uint64_t gh = *(volatile uint64_t *)(it + 0x28ULL);
                        if (!gl || !gh) continue;
                        lo_list[total_guns] = gl;
                        hi_list[total_guns] = gh;
                        total_guns++;
                    }
                    if (total_guns > 0) {
                        g_st.carry_cycle_idx = (g_st.carry_cycle_idx + 1) % total_guns;
                        guid_lo = lo_list[g_st.carry_cycle_idx];
                        guid_hi = hi_list[g_st.carry_cycle_idx];
                    }
                }
            }
        }
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
    if (!guid_lo || !guid_hi) return false;
    /* Equip weapon by GUID via 0x07189450(ped, &guid_swapped, 0, 0, 0, 0, 4) */
    uint32_t gbuf[4];
    gbuf[0] = (uint32_t)(guid_lo >> 32);
    gbuf[1] = (uint32_t)(guid_lo & 0xFFFFFFFFULL);
    gbuf[2] = (uint32_t)(guid_hi >> 32);
    gbuf[3] = (uint32_t)(guid_hi & 0xFFFFFFFFULL);
    uint64_t eargs[8] = { ped.lo, ped.hi, (uint64_t)(uintptr_t)gbuf, 0ULL, 0ULL, 0ULL, 0ULL, 4ULL };
    call_native(VA_NATIVE_EQUIP_WEAPON_BY_GUID, eargs, 8, NULL);
    if (env) {
        char msg[48];
        const char *pfx = "Equipped gun #";
        int p = 0; while (pfx[p]) { msg[p] = pfx[p]; p++; }
        int num = g_st.carry_cycle_idx + 1;
        char tmp[12]; int tn = 0;
        do { tmp[tn++] = (char)('0' + (num % 10)); num /= 10; } while (num > 0);
        while (tn > 0) msg[p++] = tmp[--tn];
        msg[p++] = ' '; msg[p++] = '/'; msg[p++] = ' ';
        int tot = total_guns; tn = 0;
        do { tmp[tn++] = (char)('0' + (tot % 10)); tot /= 10; } while (tot > 0);
        while (tn > 0) msg[p++] = tmp[--tn];
        msg[p] = '\0';
        set_toast(env, msg);
    }
    return true;
}

static const char *lookup_outfit_name(uint32_t hash) {
    uint32_t lo = 0U, hi = NUM_OUTFIT_NAMES;
    while (lo < hi) {
        uint32_t mid = lo + ((hi - lo) >> 1);
        uint32_t mh = g_outfit_names[mid].hash;
        if (mh == hash) return &g_outfit_strpool[g_outfit_names[mid].off];
        if (mh < hash) lo = mid + 1U; else hi = mid;
    }
    return NULL;
}

static void apply_time_of_day(int idx) {
    static const int kHours[8] = { 6, 9, 12, 15, 18, 21, 0, 3 };
    int h = kHours[idx & 7];
    uint64_t args[4] = { (uint64_t)h, 0ULL, 0ULL, 0ULL };
    call_native(VA_NATIVE_SET_CLOCK_TIME, args, 4, NULL);
}

static void apply_weather(int idx, bool hold) {
    (void)hold;
    static const uint32_t kWeatherHashes[9] = {
        0x614A1F91U, /* Sunny */
        0x36A83D84U, /* Clear */
        0x30FDAF5CU, /* Clouds */
        0xBB898D2DU, /* Overcast */
        0x54A69840U, /* Rain */
        0xB677829FU, /* Thunder */
        0x7C1C4A13U, /* Thunderstorm */
        0x320D0951U, /* Hurricane */
        0xB17F6111U  /* Sandstorm */
    };
    int w = (idx >= 0 && idx < 9) ? idx : 0;
    uint32_t wh = kWeatherHashes[w];
    /* Exact LeonidaMenu 0x9aae6 + 0x9ab33 sequence: force immediate + persistent weather + transition */
    uint64_t args[7] = { (uint64_t)wh, 1ULL, 1ULL, 0ULL, 0ULL, 0ULL, 1ULL };
    call_native(VA_NATIVE_SET_WEATHER, args, 7, NULL);
    uint64_t targs[4] = { (uint64_t)wh, (uint64_t)wh, 0ULL, 1ULL };
    call_native(VA_NATIVE_SET_WEATHER_TRANS, targs, 4, NULL);
}

static void tick_leonida_features(void) {
    g_st.tick_frame++;
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return;

    /* 1. Never Wanted */
    if (g_st.enabled[FEAT_NEVER_WANTED]) {
        uint64_t max_ret[2] = { 0, 0 };
        call_native(VA_NATIVE_GET_MAX_WANTED_LEVEL, NULL, 0, max_ret);
        if (max_ret[0] != 0ULL) {
            uint64_t z[1] = { 0ULL };
            call_native(VA_NATIVE_SET_MAX_WANTED, z, 1, NULL);
        }
        if ((g_st.tick_frame % 15U) == 0U) {
            uint64_t pargs[2] = { ped.lo, ped.hi };
            uint64_t wret[2] = { 0, 0 };
            call_native(VA_NATIVE_GET_WANTED_LEVEL, pargs, 2, wret);
            if (wret[0] != 0ULL) {
                run_rockstar_script_wanted_clear(ped);
                delete_player_law_incidents();
                expire_wanted_area_regions();
            }
        }
    }

    /* 2. Police Ignore Me */
    bool pi = g_st.enabled[FEAT_POLICE_IGNORE];
    if (pi != g_st.prev_police_ignore || (pi && (g_st.tick_frame % 30U) == 0U)) {
        uint64_t args[3] = { ped.lo, ped.hi, pi ? 1ULL : 0ULL };
        call_native(VA_NATIVE_SET_POLICE_IGNORE, args, 3, NULL);
        g_st.prev_police_ignore = pi;
    }

    /* 3. Infinite Breath */
    bool ib = g_st.enabled[FEAT_INF_BREATH];
    if (ib != g_st.prev_inf_breath || (ib && (g_st.tick_frame % 30U) == 0U)) {
        uint64_t args[3] = { ped.lo, ped.hi, ib ? 0x47C35000ULL : 0xBF800000ULL }; /* 100000.0f / -1.0f */
        call_native(VA_NATIVE_SET_PED_MAX_TIME_UW, args, 3, NULL);
        g_st.prev_inf_breath = ib;
    }

    /* 4. Super Jump */
    if (g_st.enabled[FEAT_SUPER_JUMP]) {
        uint64_t pargs[2] = { ped.lo, ped.hi };
        uint64_t jret[2] = { 0, 0 };
        call_native(VA_NATIVE_IS_PED_JUMPING, pargs, 2, jret);
        bool jumping = (jret[0] & 1ULL) != 0ULL;
        if (jumping && !g_st.super_jump_air) {
            g_st.super_jump_air = true;
            uint64_t vargs[3] = { ped.lo, ped.hi, 0ULL };
            uint64_t vret[4] = { 0, 0, 0, 0 };
            call_native(VA_NATIVE_GET_ENTITY_VELOCITY, vargs, 3, vret);
            float vx = 0.0f, vy = 0.0f, vz = 0.0f;
            uint32_t xb = (uint32_t)(vret[0] & 0xFFFFFFFFULL);
            uint32_t yb = (uint32_t)(vret[0] >> 32);
            uint32_t zb = (uint32_t)(vret[1] & 0xFFFFFFFFULL);
            mcpy(&vx, &xb, 4); mcpy(&vy, &yb, 4); mcpy(&vz, &zb, 4);
            vz += 11.5f;
            mcpy(&zb, &vz, 4);
            uint64_t sargs[4] = { ped.lo, ped.hi, ((uint64_t)yb << 32) | (uint64_t)xb, (uint64_t)zb };
            call_native(VA_NATIVE_SET_ENTITY_VELOCITY, sargs, 4, NULL);
        } else if (!jumping) {
            g_st.super_jump_air = false;
        }
    }

    /* 5. Slow Motion */
    if (g_st.slowmo_mode > 0 && (g_st.tick_frame % 30U) == 0U) {
        static const uint32_t kScales[4] = { 0x3F800000U, 0x3F19999AU, 0x3EB33333U, 0x3E19999AU }; /* 1.0, 0.6, 0.35, 0.15 */
        uint64_t targs[1] = { (uint64_t)kScales[g_st.slowmo_mode & 3] };
        call_native(VA_NATIVE_SET_TIME_SCALE, targs, 1, NULL);
    }

    /* 6. Invisible */
    bool inv_on = g_st.enabled[FEAT_INVISIBLE];
    if (inv_on != g_st.prev_invis || (inv_on && (g_st.tick_frame % 30U) == 0U)) {
        uint64_t args[4] = { ped.lo, ped.hi, inv_on ? 0ULL : 1ULL, 0ULL };
        call_native(VA_NATIVE_SET_ENTITY_VISIBLE, args, 4, NULL);
        g_st.prev_invis = inv_on;
    }

    /* 7. Everyone Ignores You */
    if (g_st.enabled[FEAT_EVERYONE_IGNORES]) {
        uint64_t z[1] = { 0ULL };
        uint64_t one[1] = { 1ULL };
        call_native(VA_NATIVE_SET_EVERYONE_IGNORE_1, z, 1, NULL);
        call_native(VA_NATIVE_SET_EVERYONE_IGNORE_2, NULL, 0, NULL);
        call_native(VA_NATIVE_SET_EVERYONE_IGNORE_3, NULL, 0, NULL);
        call_native(VA_NATIVE_SET_EVERYONE_IGNORE_4, one, 1, NULL);
    }

    /* 8. No Reload & Unlimited Ammo native */
    bool nr = g_st.enabled[FEAT_NO_RELOAD];
    if (nr != g_st.prev_no_reload || (nr && (g_st.tick_frame % 30U) == 0U)) {
        uint64_t args[3] = { ped.lo, ped.hi, nr ? 1ULL : 0ULL };
        call_native(VA_NATIVE_SET_NO_RELOAD, args, 3, NULL);
        g_st.prev_no_reload = nr;
    }

    /* 9. Invisible Weapon */
    bool iw = g_st.enabled[FEAT_INVIS_WEAPON];
    if (iw != g_st.prev_invis_wep || (iw && (g_st.tick_frame % 30U) == 0U)) {
        uint64_t args[5] = { ped.lo, ped.hi, iw ? 0ULL : 1ULL, 0ULL, 0ULL };
        call_native(VA_NATIVE_SET_WEP_VISIBLE, args, 5, NULL);
        g_st.prev_invis_wep = iw;
    }

    /* 10. Bulletproof Tyres */
    if (g_st.enabled[FEAT_BP_TYRES] && (g_st.tick_frame % 15U) == 0U) {
        EntityRef veh = native_get_veh_using(ped);
        if (veh.lo | veh.hi) {
            uint64_t args[3] = { veh.lo, veh.hi, 0ULL }; /* can_burst = false */
            call_native(VA_NATIVE_SET_VEH_TYRES_CAN_BURST, args, 3, NULL);
        }
    }

    /* 11. Blackout */
    bool bo = g_st.enabled[FEAT_BLACKOUT];
    if (bo != g_st.prev_blackout) {
        uint64_t args[1] = { bo ? 1ULL : 0ULL };
        call_native(VA_NATIVE_SET_BLACKOUT, args, 1, NULL);
        g_st.prev_blackout = bo;
    }

    /* 12. Ghost Town (must run every frame) */
    if (g_st.enabled[FEAT_GHOST_TOWN]) {
        uint64_t z[1] = { 0ULL };
        call_native(VA_NATIVE_SET_PED_DENSITY, z, 1, NULL);
        call_native(VA_NATIVE_SET_SCENARIO_PED_DENS, z, 1, NULL);
        call_native(VA_NATIVE_SET_AMBIENT_PED_DENS, z, 1, NULL);
        call_native(VA_NATIVE_SET_VEH_DENSITY, z, 1, NULL);
    }

    /* 13. Night Vision */
    bool nv = g_st.enabled[FEAT_NIGHT_VISION];
    if (nv != g_st.prev_nightvis) {
        uint64_t args[1] = { nv ? 1ULL : 0ULL };
        call_native(VA_NATIVE_SET_NIGHTVISION, args, 1, NULL);
        g_st.prev_nightvis = nv;
    }

    /* 14. Freeze Time */
    if (g_st.enabled[FEAT_FREEZE_TIME]) {
        apply_time_of_day(g_st.time_idx);
    }

    /* 15. Hold Weather */
    if (g_st.enabled[FEAT_HOLD_WEATHER] && (g_st.tick_frame % 60U) == 0U) {
        apply_weather(g_st.weather_idx, true);
    }

    /* 16. Weapon Editor async equip stepper: waits for purchased part to appear in slot,
     *     then calls VA_NATIVE_INV_SET_EQUIPPED(inv_id, &new_guid, 1, 0x05A6C39D) & rebuilds! */
    if (g_st.wed_equip_pending) {
        if (g_st.wed_equip_frames > 0) {
            g_st.wed_equip_frames--;
            uint64_t cnt_args[3] = {
                (uint64_t)g_st.wed_equip_inv_id,
                (uint64_t)g_st.wed_equip_child_guid,
                (uint64_t)g_st.wed_equip_slot_hash
            };
            uint64_t cnt_ret[2] = { 0, 0 };
            call_native(VA_NATIVE_INV_GET_SLOT_COUNT, cnt_args, 3, cnt_ret);
            int sc = (int)(uint32_t)cnt_ret[0];
            if (sc > 32) sc = 32;
            uint8_t buf[64];
            for (int k = 0; k < sc; k++) {
                mset(buf, 0, sizeof(buf));
                uint64_t it_args[5] = {
                    (uint64_t)g_st.wed_equip_inv_id,
                    (uint64_t)g_st.wed_equip_child_guid,
                    (uint64_t)g_st.wed_equip_slot_hash,
                    (uint64_t)(uint32_t)k,
                    (uint64_t)buf
                };
                uint64_t it_ret[2] = { 0, 0 };
                call_native(VA_NATIVE_INV_GET_SLOT_ITEM, it_args, 5, it_ret);
                if (it_ret[0] & 1ULL) {
                    uint32_t ih = 0;
                    mcpy(&ih, buf + 0x10, 4);
                    if (ih == g_st.wed_equip_target_hash) {
                        if (!(buf[0x28] & 1U)) {
                            uint64_t eq_args[4] = {
                                (uint64_t)g_st.wed_equip_inv_id,
                                (uint64_t)buf,
                                1ULL, /* 1 = EQUIP! */
                                0x05A6C39DULL
                            };
                            call_native(VA_NATIVE_INV_SET_EQUIPPED, eq_args, 4, NULL);
                        }
                        g_st.wed_equip_pending = false;
                        /* Trigger holster -> 10 frames -> REBUILD_PED_WEAPONS -> re-equip! */
                        g_st.wep_refresh_hash = g_st.wed_equip_wep_hash;
                        mcpy(g_st.wep_refresh_guid, g_st.wed_equip_held_guid, 16);
                        g_st.wep_refresh_frames  = 10;
                        g_st.wep_refresh_pending = true;
                        uint64_t hol_args[8] = {
                            ped.lo, ped.hi, 0xA2719263ULL,
                            1ULL, 0ULL, 1ULL, 1ULL, 0ULL
                        };
                        call_native(VA_NATIVE_SET_CURRENT_PED_WEAPON, hol_args, 8, NULL);
                        g_st.dirty = true;
                        break;
                    }
                }
            }
        } else {
            g_st.wed_equip_pending = false;
        }
    }

    /* 17. Weapon Editor visual refresh (exact LeonidaMenu 0x6eed0..0x6ef00):
     *     REBUILD_PED_WEAPONS(ped, 1) -> SET_CURRENT_PED_WEAPON(ped, wep_hash, 1, 0, 1, 1, 0) */
    if (g_st.wep_refresh_pending) {
        if (g_st.wep_refresh_frames > 0) {
            g_st.wep_refresh_frames--;
        } else {
            g_st.wep_refresh_pending = false;
            if (ped.lo | ped.hi) {
                uint64_t rb_args[3] = { ped.lo, ped.hi, 1ULL };
                call_native(VA_NATIVE_REBUILD_PED_WEAPONS, rb_args, 3, NULL);
                uint64_t eq_args[8] = {
                    ped.lo, ped.hi,
                    (uint64_t)g_st.wep_refresh_hash,
                    1ULL, 0ULL, 1ULL, 1ULL, 0ULL
                };
                call_native(VA_NATIVE_SET_CURRENT_PED_WEAPON, eq_args, 8, NULL);
            }
        }
    }

    /* 18. Pick-a-Gun delayed equip (6 frames after VA_INV_ADD_ITEM) */
    if (g_st.gun_equip_pending) {
        if (g_st.gun_equip_frames > 0) {
            g_st.gun_equip_frames--;
        } else {
            g_st.gun_equip_pending = false;
            if ((ped.lo | ped.hi) && g_st.gun_equip_hash != 0U) {
                uint64_t eq_args[8] = {
                    ped.lo, ped.hi,
                    (uint64_t)g_st.gun_equip_hash,
                    1ULL, 0ULL, 1ULL, 1ULL, 0ULL
                };
                call_native(VA_NATIVE_SET_CURRENT_PED_WEAPON, eq_args, 8, NULL);
            }
        }
    }
}

/* ---- Gun-Store Weapon Editor (Held Gun) — Full Port of LeonidaMenu v0.6 ---- */
typedef const char *(*fn_gxt2_lookup_t)(uint64_t *ctx, uint32_t hash);

static uint32_t joaat_step(uint32_t h, const char *s) {
    while (*s) {
        uint8_t c = (uint8_t)(*s++);
        if (c >= 'A' && c <= 'Z') c = (uint8_t)(c + 32U);
        h += c;
        h += (h << 10);
        h ^= (h >> 6);
    }
    return h;
}

static uint32_t joaat_finish(uint32_t h) {
    h += (h << 3);
    h ^= (h >> 11);
    h += (h << 15);
    return h;
}

static uint64_t wep_itemdb_lookup(uint32_t item_hash) {
    uint64_t db = *(volatile uint64_t *)VA_ITEM_DATABASE_PTR;
    if (!is_rw_ptr(db)) return 0;
    uint64_t items = *(volatile uint64_t *)(db + 0x58ULL);
    if (!is_rw_ptr(items)) return 0;
    int32_t hi = (int32_t)(*(volatile uint16_t *)(db + 0x60ULL)) - 1;
    int32_t lo = 0;
    while (lo <= hi) {
        int32_t mid = (lo + hi) >> 1;
        uint64_t ent = items + (uint64_t)mid * 0x68ULL;
        uint32_t h = *(volatile uint32_t *)ent;
        if (h == item_hash) {
            uint64_t info = *(volatile uint64_t *)(ent + 8ULL);
            return is_rw_ptr(info) ? info : 0;
        }
        if (h < item_hash) lo = mid + 1; else hi = mid - 1;
    }
    return 0;
}

static bool is_str_ptr(uint64_t p) {
    /* GXT2 strings are 1-byte aligned (char *) and can live in heap or eboot data! */
    return (p >= 0x1000000000ULL && p < 0x2000000000ULL) ||
           (p >= 0x080000000000ULL && p < 0x090000000000ULL) ||
           (p >= 0x00400000ULL && p < 0x10000000ULL);
}

static uint32_t wep_alias_hash(uint32_t item_hash) {
    for (int i = 0; i < 120; i++) {
        if (g_wep_name_aliases[i].src == item_hash) return g_wep_name_aliases[i].dst;
    }
    return item_hash;
}

static const char *wep_gxt2_name(uint32_t item_hash) {
    uint32_t lookup_h = wep_alias_hash(item_hash);
    uint64_t db = *(volatile uint64_t *)VA_ITEM_DATABASE_PTR;
    if (!is_rw_ptr(db)) return NULL;
    uint64_t arr = *(volatile uint64_t *)(db + 0x110ULL);
    if (!is_rw_ptr(arr)) return NULL;
    int32_t hi = (int32_t)(*(volatile uint16_t *)(db + 0x118ULL)) - 1;
    int32_t lo = 0;
    uint32_t gxt_hash = 0U, alt_hash = 0U;
    while (lo <= hi) {
        int32_t mid = (lo + hi) >> 1;
        uint64_t ent = arr + (uint64_t)mid * 0x30ULL;
        uint32_t h = *(volatile uint32_t *)ent;
        if (h == lookup_h) {
            uint64_t props = *(volatile uint64_t *)(ent + 0x10ULL);
            uint16_t pcnt  = *(volatile uint16_t *)(ent + 0x18ULL);
            if (is_rw_ptr(props)) {
                if (pcnt > 16U) pcnt = 16U;
                for (uint16_t i = 0; i < pcnt; i++) {
                    uint64_t p = props + (uint64_t)i * 0x18ULL;
                    if (*(volatile uint16_t *)(p + 0x10ULL) == 0U) continue;
                    uint32_t pk = *(volatile uint32_t *)p;
                    if (pk == 0x73186832U || pk == 0x00DCA6E6U) {
                        uint64_t vp = *(volatile uint64_t *)(p + 8ULL);
                        if (is_rw_ptr(vp)) {
                            uint32_t hv = *(volatile uint32_t *)vp;
                            if (pk == 0x73186832U) gxt_hash = hv;
                            else alt_hash = hv;
                        }
                    }
                }
            }
            break;
        }
        if (h < lookup_h) lo = mid + 1; else hi = mid - 1;
    }
    if (gxt_hash != 0U) {
        uint64_t ctx = 0xFFFFFFFF00000000ULL;
        const char *txt = ((fn_gxt2_lookup_t)VA_GXT2_LOOKUP)(&ctx, gxt_hash);
        if (txt && is_str_ptr((uint64_t)txt) && txt[0] != '\0') return txt;
    }
    if (alt_hash != 0U) {
        uint64_t ctx = 0xFFFFFFFF00000000ULL;
        const char *txt = ((fn_gxt2_lookup_t)VA_GXT2_LOOKUP)(&ctx, alt_hash);
        if (txt && is_str_ptr((uint64_t)txt) && txt[0] != '\0') return txt;
    }
    return NULL;
}

static uint32_t wep_item_price(uint32_t item_hash) {
    uint64_t cat = *(volatile uint64_t *)VA_UI_ITEM_CATALOG_PTR;
    if (!is_rw_ptr(cat)) return 0U;
    uint64_t arr = *(volatile uint64_t *)(cat + 0x30ULL);
    if (!is_rw_ptr(arr)) return 0U;
    int32_t hi = (int32_t)(*(volatile uint16_t *)(cat + 0x38ULL)) - 1;
    int32_t lo = 0;
    while (lo <= hi) {
        int32_t mid = (lo + hi) >> 1;
        uint64_t ent = arr + (uint64_t)mid * 0x28ULL;
        uint32_t h = *(volatile uint32_t *)ent;
        if (h == item_hash) {
            uint64_t p1 = *(volatile uint64_t *)(ent + 0x18ULL);
            uint16_t n1 = *(volatile uint16_t *)(ent + 0x20ULL);
            if (!is_rw_ptr(p1) || n1 == 0U) return 0U;
            uint64_t p2 = *(volatile uint64_t *)(p1 + 0x10ULL);
            if (!is_rw_ptr(p2)) return 0U;
            if (*(volatile uint32_t *)p2 == 0x7C407083U) {
                return *(volatile uint32_t *)(p2 + 4ULL);
            }
            return 0U;
        }
        if (h < item_hash) lo = mid + 1; else hi = mid - 1;
    }
    return 0U;
}

static void wep_format_slot_name(uint32_t wep_hash, uint32_t slot_hash, int slot_idx,
                                 char out[24], uint8_t *out_cosm) {
    /* 1. Check 18 known cosmetic/tint/camo slots first */
    for (int i = 0; i < 18; i++) {
        if (g_wep_cosm_slots[i].hash == slot_hash) {
            scpy(out, g_wep_cosm_slots[i].label, 24);
            *out_cosm = 1U;
            return;
        }
    }
    *out_cosm = 0U;
    /* 2. Match functional slot via slotid_weaponmod_<family>_<suffix>[_default] */
    int fam = -1;
    for (int i = 0; i < 111; i++) {
        if (g_wep_fams[i].hash == wep_hash) {
            fam = (int)g_wep_fams[i].fam;
            break;
        }
    }
    if (fam >= 0 && fam < 45) {
        uint32_t base = joaat_step(0U, WEP_SLOT_PFX);
        base = joaat_step(base, g_wep_fam_names[fam]);
        base = joaat_step(base, WEP_SLOT_SEP);
        for (int s = 0; s < 33; s++) {
            uint32_t h1 = joaat_step(base, g_wep_slot_sufs[s].suf);
            if (joaat_finish(h1) == slot_hash ||
                joaat_finish(joaat_step(h1, WEP_SLOT_ALT)) == slot_hash) {
                scpy(out, g_wep_slot_sufs[s].label, 24);
                return;
            }
        }
    }
    /* 3. Fallback: "Attachment #N" */
    const char *pfx = "Attachment #";
    int p = 0;
    while (pfx[p]) { out[p] = pfx[p]; p++; }
    int n = slot_idx + 1;
    if (n >= 10) out[p++] = (char)('0' + ((n / 10) % 10));
    out[p++] = (char)('0' + (n % 10));
    out[p] = '\0';
}

static bool wep_tx_add(uint32_t inv_id, const uint8_t child_guid[16], uint32_t item_hash, uint32_t slot_hash) {
    static const uint32_t kTxAddType[8] = { 0U, 0U, 0U, 0U, 0xDF027728U, 0xD21B3990U, 0U, 0U };
    uint8_t act[0x50];
    uint8_t chk[0x30];
    mset(act, 0, sizeof(act));
    mset(chk, 0, sizeof(chk));

    uint64_t type_ptr = (uint64_t)&kTxAddType[0];
    uint32_t reason   = 0x05A6C39DU;
    uint32_t qty      = 1U;
    mcpy(act + 0x00, &type_ptr, 8);
    mcpy(act + 0x08, &reason, 4);
    mcpy(act + 0x24, &item_hash, 4);
    mcpy(act + 0x28, &qty, 4);
    mcpy(act + 0x2C, child_guid, 16);
    mcpy(act + 0x3C, &slot_hash, 4);

    uint64_t one_one = 0x0000000100000001ULL;
    uint32_t eight   = 8U;
    uint64_t act_ptr = (uint64_t)&act[0];
    mcpy(chk + 0x08, &one_one, 8);
    mcpy(chk + 0x10, &eight, 4);
    mcpy(chk + 0x28, &act_ptr, 8);

    uint64_t chk_args[3] = { (uint64_t)inv_id, (uint64_t)chk, 0ULL };
    uint64_t ret[2] = { 0, 0 };
    call_native(VA_NATIVE_INV_TX_CHECK, chk_args, 3, ret);
    if ((uint32_t)ret[0] != 0U) return false;

    uint64_t crt_args[3] = { (uint64_t)inv_id, 0x05A6C39DULL, 0xFFFFFFFFFFFFFFFFULL };
    ret[0] = 0; ret[1] = 0;
    call_native(VA_NATIVE_INV_TX_CREATE, crt_args, 3, ret);
    uint64_t tx_id = ret[0];
    if (tx_id > 14ULL) return false;

    uint64_t add_args[3] = { tx_id, (uint64_t)act, 0ULL };
    ret[0] = 0; ret[1] = 0;
    call_native(VA_NATIVE_INV_TX_ADD_ACTION, add_args, 3, ret);
    if ((int64_t)ret[0] >= 0) {
        uint64_t com_args[3] = { tx_id, 0ULL, 0ULL };
        call_native(VA_NATIVE_INV_TX_COMMIT, com_args, 3, NULL);
        return true;
    } else {
        uint64_t can_args[3] = { tx_id, 0ULL, 0ULL };
        call_native(VA_NATIVE_INV_TX_CANCEL, can_args, 3, NULL);
        return false;
    }
}

static bool wep_get_held_child(EntityRef ped, uint32_t *out_wep_hash, uint32_t *out_inv_id,
                               uint8_t out_held_guid[16],
                               uint8_t out_child_guid[16],
                               uint32_t *out_child_hash) {
    uint32_t wep_hash = 0;
    uint64_t cw_args[5] = { ped.lo, ped.hi, (uint64_t)&wep_hash, 0ULL, 0ULL };
    call_native(VA_NATIVE_GET_CUR_PED_WEAPON, cw_args, 5, NULL);
    if (wep_hash == 0U || wep_hash == 0xA2719263U || wep_hash == 0x5595784FU) return false;

    /* Exact LeonidaMenu 0x6f0c7..0x6f133: args[3] = 0, args[4] = 0! */
    uint8_t guid_buf[64];
    mset(guid_buf, 0, sizeof(guid_buf));
    uint64_t hg_args[5] = { ped.lo, ped.hi, (uint64_t)guid_buf, 0ULL, 0ULL };
    uint64_t hg_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_GET_HELD_WEAPON_GUID, hg_args, 5, hg_ret);
    if ((hg_ret[0] & 1ULL) == 0ULL) return false;

    uint32_t inv_id = 0;
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    uint64_t ped_ptr = ((fn_entity_resolve_t)VA_ENTITY_RESOLVE)(&ped);
    if (is_heap(ped_ptr)) {
        uint32_t ph = *(volatile uint32_t *)(ped_ptr + 0x9CULL);
        uint64_t icomp = ((fn_ped_comp_get_t)VA_PED_INV_COMP_GET)(ph);
        if (is_heap(icomp)) {
            uint64_t inv = *(volatile uint64_t *)(icomp + 0x18ULL);
            if (is_heap(inv)) inv_id = *(volatile uint32_t *)(inv + 8ULL);
        }
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
    if (inv_id == 0U) return false;

    uint64_t w_info = wep_itemdb_lookup(wep_hash);
    if (!w_info) return false;
    uint64_t hs_ptr = *(volatile uint64_t *)(w_info + 0x18ULL);
    uint16_t hs_cnt = *(volatile uint16_t *)(w_info + 0x20ULL);
    if (!is_rw_ptr(hs_ptr) || hs_cnt == 0U) return false;
    if (hs_cnt > 8U) hs_cnt = 8U;

    uint32_t parent_slot = 0;
    for (uint16_t i = 0; i < hs_cnt; i++) {
        uint64_t e = hs_ptr + (uint64_t)i * 0x0CULL;
        if (*(volatile uint16_t *)(e + 4ULL) == 0xFFFFU) {
            parent_slot = *(volatile uint32_t *)e;
            break;
        }
    }
    if (parent_slot == 0U) return false;

    uint64_t cnt_args[3] = { (uint64_t)inv_id, (uint64_t)guid_buf, (uint64_t)parent_slot };
    uint64_t cnt_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_INV_GET_SLOT_COUNT, cnt_args, 3, cnt_ret);
    int cnt = (int)(uint32_t)cnt_ret[0];
    if (cnt <= 0) return false;
    if (cnt > 32) cnt = 32;

    uint8_t child_buf[64];
    for (int i = 0; i < cnt; i++) {
        mset(child_buf, 0, sizeof(child_buf));
        uint64_t it_args[5] = {
            (uint64_t)inv_id, (uint64_t)guid_buf, (uint64_t)parent_slot,
            (uint64_t)(uint32_t)i, (uint64_t)child_buf
        };
        uint64_t it_ret[2] = { 0, 0 };
        call_native(VA_NATIVE_INV_GET_SLOT_ITEM, it_args, 5, it_ret);
        if ((it_ret[0] & 1ULL) && (child_buf[0x28] & 1U)) {
            uint32_t ch = 0;
            mcpy(&ch, child_buf + 0x10, 4);
            if (ch != 0U) {
                *out_wep_hash = wep_hash;
                *out_inv_id = inv_id;
                mcpy(out_held_guid, guid_buf, 16);
                mcpy(out_child_guid, child_buf, 16);
                *out_child_hash = ch;
                return true;
            }
        }
    }
    return false;
}

static void wep_trigger_visual_refresh(EntityRef ped, uint32_t wep_hash, const uint8_t held_guid[16]) {
    g_st.wep_refresh_hash = wep_hash;
    mcpy(g_st.wep_refresh_guid, held_guid, 16);
    g_st.wep_refresh_frames  = 10;
    g_st.wep_refresh_pending = true;
    uint64_t hol_args[8] = {
        ped.lo, ped.hi,
        0xA2719263ULL, /* WEAPON_UNARMED */
        1ULL, 0ULL, 1ULL, 1ULL, 0ULL
    };
    call_native(VA_NATIVE_SET_CURRENT_PED_WEAPON, hol_args, 8, NULL);
}

static bool wep_ed_scan_held(void) {
    EntityRef ped = native_player_ped_id();
    g_st.wed_valid = false;
    g_st.wed_slot_count = 0;
    g_st.wed_level = 0;
    g_st.wed_slot_sel = 0;
    g_st.wed_slot_scroll = 0;
    if (!(ped.lo | ped.hi)) return false;

    uint32_t wep_hash = 0, inv_id = 0, child_hash = 0;
    uint8_t held_guid[16], child_guid[16];
    if (!wep_get_held_child(ped, &wep_hash, &inv_id, held_guid, child_guid, &child_hash)) {
        return false;
    }

    uint64_t c_info = wep_itemdb_lookup(child_hash);
    if (!c_info) return false;
    uint64_t sl_ptr = *(volatile uint64_t *)(c_info + 0x18ULL);
    uint16_t sl_cnt = *(volatile uint16_t *)(c_info + 0x20ULL);
    if (!is_rw_ptr(sl_ptr) || sl_cnt == 0U) return false;
    if (sl_cnt > 40U) sl_cnt = 40U;

    uint64_t db = *(volatile uint64_t *)VA_ITEM_DATABASE_PTR;
    if (!is_rw_ptr(db)) return false;
    uint64_t items = *(volatile uint64_t *)(db + 0x58ULL);
    uint16_t icnt  = *(volatile uint16_t *)(db + 0x60ULL);
    if (!is_rw_ptr(items) || icnt == 0U) return false;

    g_st.wed_wep_hash   = wep_hash;
    g_st.wed_inv_id     = inv_id;
    g_st.wed_child_hash = child_hash;
    mcpy(g_st.wed_held_guid, held_guid, 16);
    mcpy(g_st.wed_child_guid, child_guid, 16);
    const char *wnm = wep_gxt2_name(wep_hash);
    scpy(g_st.wed_wep_name, wnm ? wnm : "HELD FIREARM", sizeof(g_st.wed_wep_name));

    int n = 0;
    for (uint16_t i = 0; i < sl_cnt && n < 40; i++) {
        uint64_t e = sl_ptr + (uint64_t)i * 0x0CULL;
        if (*(volatile uint16_t *)(e + 4ULL) != 0xFFFFU) continue;
        uint32_t sh = *(volatile uint32_t *)e;
        if (sh == 0U) continue;
        uint16_t nc = 0;
        for (uint16_t j = 0; j < icnt; j++) {
            uint64_t ent  = items + (uint64_t)j * 0x68ULL;
            uint64_t info = *(volatile uint64_t *)(ent + 8ULL);
            if (!is_rw_ptr(info)) continue;
            uint16_t fcnt = *(volatile uint16_t *)(info + 0x30ULL);
            if (fcnt == 0U || fcnt > 16U) continue;
            uint64_t fptr = *(volatile uint64_t *)(info + 0x28ULL);
            if (!is_rw_ptr(fptr)) continue;
            for (uint16_t f = 0; f < fcnt; f++) {
                if (*(volatile uint32_t *)(fptr + (uint64_t)f * 4ULL) == sh) {
                    nc++;
                    break;
                }
            }
        }
        if (nc == 0U) continue;
        g_st.wed_slot_hashes[n] = sh;
        g_st.wed_slot_ncands[n] = nc;
        wep_format_slot_name(wep_hash, sh, n, g_st.wed_slot_names[n], &g_st.wed_slot_cosm[n]);
        n++;
    }
    g_st.wed_slot_count = n;
    g_st.wed_valid = (n > 0);
    return g_st.wed_valid;
}

static void wep_ed_refresh_slot_active(int slot_idx) {
    g_st.wed_part_has_cur = false;
    g_st.wed_part_cur_hash = 0U;
    if (!g_st.wed_valid || slot_idx < 0 || slot_idx >= g_st.wed_slot_count) return;
    uint32_t sh = g_st.wed_slot_hashes[slot_idx];
    uint64_t cnt_args[3] = { (uint64_t)g_st.wed_inv_id, (uint64_t)g_st.wed_child_guid, (uint64_t)sh };
    uint64_t cnt_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_INV_GET_SLOT_COUNT, cnt_args, 3, cnt_ret);
    int sc = (int)(uint32_t)cnt_ret[0];
    if (sc > 32) sc = 32;
    uint8_t cur_buf[64];
    for (int k = 0; k < sc; k++) {
        mset(cur_buf, 0, sizeof(cur_buf));
        uint64_t it_args[5] = {
            (uint64_t)g_st.wed_inv_id, (uint64_t)g_st.wed_child_guid, (uint64_t)sh,
            (uint64_t)(uint32_t)k, (uint64_t)cur_buf
        };
        uint64_t it_ret[2] = { 0, 0 };
        call_native(VA_NATIVE_INV_GET_SLOT_ITEM, it_args, 5, it_ret);
        if ((it_ret[0] & 1ULL) && (cur_buf[0x28] & 1U)) {
            mcpy(g_st.wed_part_cur_guid, cur_buf, 16);
            mcpy(&g_st.wed_part_cur_hash, cur_buf + 0x10, 4);
            g_st.wed_part_has_cur = true;
            break;
        }
    }
}

static void wep_ed_open_slot(int slot_idx) {
    if (!g_st.wed_valid || slot_idx < 0 || slot_idx >= g_st.wed_slot_count) return;
    uint32_t sh = g_st.wed_slot_hashes[slot_idx];
    uint64_t db = *(volatile uint64_t *)VA_ITEM_DATABASE_PTR;
    if (!is_rw_ptr(db)) return;
    uint64_t items = *(volatile uint64_t *)(db + 0x58ULL);
    uint16_t icnt  = *(volatile uint16_t *)(db + 0x60ULL);
    if (!is_rw_ptr(items) || icnt == 0U) return;

    int np = 0;
    for (uint16_t i = 0; i < icnt && np < 64; i++) {
        uint64_t ent  = items + (uint64_t)i * 0x68ULL;
        uint64_t info = *(volatile uint64_t *)(ent + 8ULL);
        if (!is_rw_ptr(info)) continue;
        uint16_t fcnt = *(volatile uint16_t *)(info + 0x30ULL);
        if (fcnt == 0U || fcnt > 16U) continue;
        uint64_t fptr = *(volatile uint64_t *)(info + 0x28ULL);
        if (!is_rw_ptr(fptr)) continue;
        for (uint16_t f = 0; f < fcnt; f++) {
            if (*(volatile uint32_t *)(fptr + (uint64_t)f * 4ULL) == sh) {
                uint32_t ih = *(volatile uint32_t *)ent;
                g_st.wed_part_hashes[np] = ih;
                const char *nm = wep_gxt2_name(ih);
                if (nm) {
                    scpy(g_st.wed_part_names[np], nm, 32);
                } else {
                    const char *pfx = g_st.wed_slot_cosm[slot_idx] ? "Finish #" : "Option #";
                    int p = 0;
                    while (pfx[p]) { g_st.wed_part_names[np][p] = pfx[p]; p++; }
                    int d = np + 1;
                    if (d >= 10) g_st.wed_part_names[np][p++] = (char)('0' + ((d / 10) % 10));
                    g_st.wed_part_names[np][p++] = (char)('0' + (d % 10));
                    g_st.wed_part_names[np][p] = '\0';
                }
                np++;
                break;
            }
        }
    }
    g_st.wed_open_slot  = slot_idx;
    g_st.wed_part_count = np;
    g_st.wed_part_sel   = 0;
    g_st.wed_part_scroll = 0;
    g_st.wed_level      = 1;
    wep_ed_refresh_slot_active(slot_idx);
}

static bool wep_find_owned_in_slot(uint32_t inv_id, const uint8_t child_guid[16],
                                   uint32_t slot_hash, uint32_t target_hash,
                                   uint8_t out_guid[16], bool *out_equipped) {
    uint64_t cnt_args[3] = { (uint64_t)inv_id, (uint64_t)child_guid, (uint64_t)slot_hash };
    uint64_t cnt_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_INV_GET_SLOT_COUNT, cnt_args, 3, cnt_ret);
    int sc = (int)(uint32_t)cnt_ret[0];
    if (sc > 32) sc = 32;
    uint8_t buf[64];
    for (int k = 0; k < sc; k++) {
        mset(buf, 0, sizeof(buf));
        uint64_t it_args[5] = {
            (uint64_t)inv_id, (uint64_t)child_guid, (uint64_t)slot_hash,
            (uint64_t)(uint32_t)k, (uint64_t)buf
        };
        uint64_t it_ret[2] = { 0, 0 };
        call_native(VA_NATIVE_INV_GET_SLOT_ITEM, it_args, 5, it_ret);
        if (it_ret[0] & 1ULL) {
            uint32_t ih = 0;
            mcpy(&ih, buf + 0x10, 4);
            if (ih == target_hash) {
                mcpy(out_guid, buf, 16);
                if (out_equipped) *out_equipped = (buf[0x28] & 1U) != 0U;
                return true;
            }
        }
    }
    return false;
}

static bool wep_ed_apply_part(SnipersInGameEnv *env, int row_idx) {
    if (!g_st.wed_valid || g_st.wed_level != 1) return false;
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    int sidx = g_st.wed_open_slot;
    uint32_t sh = g_st.wed_slot_hashes[sidx];
    bool allow_remove = (g_st.wed_slot_cosm[sidx] == 0U);
    wep_ed_refresh_slot_active(sidx);

    if (allow_remove && row_idx == 0) {
        if (!g_st.wed_part_has_cur) {
            set_toast(env, "Slot is already empty");
            return true;
        }
        /* 3rd arg = 0ULL -> UNEQUIP! (exact LeonidaMenu 0x6ef46) */
        uint64_t uneq_args[4] = { (uint64_t)g_st.wed_inv_id, (uint64_t)g_st.wed_part_cur_guid, 0ULL, 0x05A6C39DULL };
        call_native(VA_NATIVE_INV_SET_EQUIPPED, uneq_args, 4, NULL);
        wep_ed_refresh_slot_active(sidx);
        wep_trigger_visual_refresh(ped, g_st.wed_wep_hash, g_st.wed_held_guid);
        set_toast(env, "Attachment removed!");
        return true;
    }

    int pidx = allow_remove ? (row_idx - 1) : row_idx;
    if (pidx < 0 || pidx >= g_st.wed_part_count) return false;
    uint32_t target_hash = g_st.wed_part_hashes[pidx];
    if (g_st.wed_part_has_cur && g_st.wed_part_cur_hash == target_hash) {
        set_toast(env, "Already equipped!");
        return true;
    }

    /* 1. Unequip current part in this slot (3rd arg = 0ULL!) */
    if (g_st.wed_part_has_cur) {
        uint64_t uneq_args[4] = { (uint64_t)g_st.wed_inv_id, (uint64_t)g_st.wed_part_cur_guid, 0ULL, 0x05A6C39DULL };
        call_native(VA_NATIVE_INV_SET_EQUIPPED, uneq_args, 4, NULL);
    }

    /* 2. If already owned in slot, equip immediately; otherwise purchase via tx + queue async equip! */
    uint8_t owned_guid[16];
    bool is_eq = false;
    if (wep_find_owned_in_slot(g_st.wed_inv_id, g_st.wed_child_guid, sh, target_hash, owned_guid, &is_eq)) {
        if (!is_eq) {
            uint64_t eq_args[4] = { (uint64_t)g_st.wed_inv_id, (uint64_t)owned_guid, 1ULL, 0x05A6C39DULL };
            call_native(VA_NATIVE_INV_SET_EQUIPPED, eq_args, 4, NULL);
        }
        wep_ed_refresh_slot_active(sidx);
        wep_trigger_visual_refresh(ped, g_st.wed_wep_hash, g_st.wed_held_guid);
        set_toast(env, "Equipped on held weapon!");
        return true;
    }

    bool ok = wep_tx_add(g_st.wed_inv_id, g_st.wed_child_guid, target_hash, sh);
    if (ok) {
        /* Try immediate equip; if async tx hasn't landed yet, stepper will equip it on the next frame! */
        if (wep_find_owned_in_slot(g_st.wed_inv_id, g_st.wed_child_guid, sh, target_hash, owned_guid, &is_eq)) {
            if (!is_eq) {
                uint64_t eq_args[4] = { (uint64_t)g_st.wed_inv_id, (uint64_t)owned_guid, 1ULL, 0x05A6C39DULL };
                call_native(VA_NATIVE_INV_SET_EQUIPPED, eq_args, 4, NULL);
            }
            wep_ed_refresh_slot_active(sidx);
            wep_trigger_visual_refresh(ped, g_st.wed_wep_hash, g_st.wed_held_guid);
        } else {
            g_st.wed_equip_inv_id      = g_st.wed_inv_id;
            g_st.wed_equip_slot_hash   = sh;
            g_st.wed_equip_target_hash = target_hash;
            g_st.wed_equip_wep_hash    = g_st.wed_wep_hash;
            mcpy(g_st.wed_equip_child_guid, g_st.wed_child_guid, 16);
            mcpy(g_st.wed_equip_held_guid, g_st.wed_held_guid, 16);
            g_st.wed_equip_frames  = 45;
            g_st.wed_equip_pending = true;
        }
        set_toast(env, "Equipping part on held weapon...");
    } else {
        set_toast(env, "Could not install part on this slot");
    }
    return ok;
}

static void wep_ed_max_all(SnipersInGameEnv *env) {
    if (!g_st.wed_valid && !wep_ed_scan_held()) {
        set_toast(env, "Equip a firearm first!");
        return;
    }
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return;
    uint64_t db = *(volatile uint64_t *)VA_ITEM_DATABASE_PTR;
    if (!is_rw_ptr(db)) return;
    uint64_t items = *(volatile uint64_t *)(db + 0x58ULL);
    uint16_t icnt  = *(volatile uint16_t *)(db + 0x60ULL);
    if (!is_rw_ptr(items) || icnt == 0U) return;

    int applied = 0;
    for (int s = 0; s < g_st.wed_slot_count; s++) {
        if (g_st.wed_slot_cosm[s] != 0U) continue;
        uint32_t sh = g_st.wed_slot_hashes[s];
        uint32_t best_hash = 0U, best_price = 0U, fallback_hash = 0U;
        for (uint16_t i = 0; i < icnt; i++) {
            uint64_t ent  = items + (uint64_t)i * 0x68ULL;
            uint64_t info = *(volatile uint64_t *)(ent + 8ULL);
            if (!is_rw_ptr(info)) continue;
            uint16_t fcnt = *(volatile uint16_t *)(info + 0x30ULL);
            if (fcnt == 0U || fcnt > 16U) continue;
            uint64_t fptr = *(volatile uint64_t *)(info + 0x28ULL);
            if (!is_rw_ptr(fptr)) continue;
            for (uint16_t f = 0; f < fcnt; f++) {
                if (*(volatile uint32_t *)(fptr + (uint64_t)f * 4ULL) == sh) {
                    uint32_t ih = *(volatile uint32_t *)ent;
                    uint32_t pr = wep_item_price(ih);
                    fallback_hash = ih;
                    if (pr > best_price) { best_price = pr; best_hash = ih; }
                    break;
                }
            }
        }
        uint32_t target = best_hash ? best_hash : fallback_hash;
        if (target == 0U) continue;
        wep_ed_refresh_slot_active(s);
        if (g_st.wed_part_has_cur && g_st.wed_part_cur_hash == target) continue;
        if (g_st.wed_part_has_cur) {
            uint64_t uneq_args[4] = { (uint64_t)g_st.wed_inv_id, (uint64_t)g_st.wed_part_cur_guid, 0ULL, 0x05A6C39DULL };
            call_native(VA_NATIVE_INV_SET_EQUIPPED, uneq_args, 4, NULL);
        }
        uint8_t owned_guid[16];
        bool is_eq = false;
        if (!wep_find_owned_in_slot(g_st.wed_inv_id, g_st.wed_child_guid, sh, target, owned_guid, &is_eq)) {
            wep_tx_add(g_st.wed_inv_id, g_st.wed_child_guid, target, sh);
            wep_find_owned_in_slot(g_st.wed_inv_id, g_st.wed_child_guid, sh, target, owned_guid, &is_eq);
        }
        if (wep_find_owned_in_slot(g_st.wed_inv_id, g_st.wed_child_guid, sh, target, owned_guid, &is_eq) && !is_eq) {
            uint64_t eq_args[4] = { (uint64_t)g_st.wed_inv_id, (uint64_t)owned_guid, 1ULL, 0x05A6C39DULL };
            call_native(VA_NATIVE_INV_SET_EQUIPPED, eq_args, 4, NULL);
        }
        applied++;
    }
    if (applied > 0) wep_trigger_visual_refresh(ped, g_st.wed_wep_hash, g_st.wed_held_guid);
    set_toast(env, applied > 0 ? "Max attachments equipped!" : "Weapon already maxed");
}

static void wep_ed_reset_stock(SnipersInGameEnv *env) {
    if (!g_st.wed_valid && !wep_ed_scan_held()) {
        set_toast(env, "Equip a firearm first!");
        return;
    }
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return;
    int removed = 0;
    for (int s = 0; s < g_st.wed_slot_count; s++) {
        if (g_st.wed_slot_cosm[s] != 0U) continue;
        wep_ed_refresh_slot_active(s);
        if (g_st.wed_part_has_cur) {
            uint64_t uneq_args[4] = { (uint64_t)g_st.wed_inv_id, (uint64_t)g_st.wed_part_cur_guid, 0ULL, 0x05A6C39DULL };
            call_native(VA_NATIVE_INV_SET_EQUIPPED, uneq_args, 4, NULL);
            removed++;
        }
    }
    if (removed > 0) wep_trigger_visual_refresh(ped, g_st.wed_wep_hash, g_st.wed_held_guid);
    set_toast(env, removed > 0 ? "Reset attachments to stock!" : "Already stock");
}

static bool action_spawn_single_gun(SnipersInGameEnv *env, uint32_t wep_hash) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi) || wep_hash == 0U) return false;
    bool ok = false;
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    uint64_t ped_ptr = ((fn_entity_resolve_t)VA_ENTITY_RESOLVE)(&ped);
    if (is_heap(ped_ptr)) {
        uint32_t ph = *(volatile uint32_t *)(ped_ptr + 0x9CULL);
        uint64_t icomp = ((fn_ped_comp_get_t)VA_PED_INV_COMP_GET)(ph);
        if (is_heap(icomp)) {
            uint64_t inv = *(volatile uint64_t *)(icomp + 0x18ULL);
            if (is_heap(inv)) {
                if (*(volatile int32_t *)(inv + 0x3C4ULL) < 64) *(volatile int32_t *)(inv + 0x3C4ULL) = 64;
                if (*(volatile int32_t *)(inv + 0x3C8ULL) < 64) *(volatile int32_t *)(inv + 0x3C8ULL) = 64;
                uint8_t cb[128];
                mset(cb, 0, sizeof(cb));
                int32_t invalid_tx = *(volatile int32_t *)VA_INV_INVALID_TX;
                uint8_t req[0xA0];
                mset(req, 0, sizeof(req));
                uint32_t add_reason = 0xBC9403C8U; /* LeonidaMenu safe unowned copy */
                int32_t  ammo_cnt   = 250;
                uint32_t auto_slot  = 0xA1212100U; /* SLOTID_AUTO */
                mcpy(req + 0x64, &wep_hash, 4);
                mcpy(req + 0x70, &add_reason, 4);
                mcpy(req + 0x74, &ammo_cnt, 4);
                mcpy(req + 0x78, &auto_slot, 4);
                int32_t out_tx = invalid_tx;
                ((fn_inv_add_item_t)VA_INV_ADD_ITEM)(&out_tx, inv + 0x190ULL, req, cb);
                if (out_tx == invalid_tx) {
                    int32_t zero_ammo = 0;
                    mcpy(req + 0x74, &zero_ammo, 4);
                    ((fn_inv_add_item_t)VA_INV_ADD_ITEM)(&out_tx, inv + 0x190ULL, req, cb);
                }
                ok = true;
            }
        }
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
    if (ok) {
        g_st.gun_equip_hash    = wep_hash;
        g_st.gun_equip_frames  = 6;
        g_st.gun_equip_pending = true;
        const char *nm = wep_gxt2_name(wep_hash);
        char msg[48];
        scpy(msg, "Spawned: ", sizeof(msg));
        int p = 9;
        const char *wn = nm ? nm : "Weapon";
        for (int i = 0; wn[i] && p < 46; i++) msg[p++] = wn[i];
        msg[p] = '\0';
        set_toast(env, msg);
    } else {
        set_toast(env, "Could not spawn weapon");
    }
    return ok;
}

static void tick_wanted_clear(void) {
    if (g_st.wanted_clear_frames <= 0) return;
    g_st.wanted_clear_frames--;
    EntityRef ped = native_player_ped_id();
    if (g_st.wanted_clear_frames == 0) {
        uint64_t six_arg[1] = { 6ULL };
        call_native(VA_NATIVE_SET_MAX_WANTED, six_arg, 1, NULL);
        if (ped.lo | ped.hi) {
            uint64_t ign_off[3] = { ped.lo, ped.hi, 0ULL };
            call_native(VA_NATIVE_SET_POLICE_IGNORE, ign_off, 3, NULL);
        }
        return;
    }
    /* Every frame during the 3-second clear window, guarantee stars/score & regional wanted areas stay 0 */
    expire_wanted_area_regions();
    uint32_t h = 0;
    if (get_player_mgr(&h)) {
        uint64_t wcomp = ecs_player_comp(h, 0x4AU, 0x5F80ULL);
        if (wcomp) {
            int32_t stars = *(volatile int32_t *)(wcomp + 0x5EFCULL);
            int32_t score = *(volatile int32_t *)(wcomp + 0x5EF8ULL);
            if (stars > 0 || score > 0) {
                clear_wanted_core_all_regions();
                clear_all_law_zones_and_blips();
                drain_wanted_areas();
            }
        }
    }
    if ((g_st.wanted_clear_frames == 150 || g_st.wanted_clear_frames == 90) && (ped.lo | ped.hi)) {
        run_rockstar_script_wanted_clear(ped);
        delete_player_law_incidents();
        clear_all_law_zones_and_blips();
        drain_wanted_areas();
    }
}

static bool is_zscript_gc_ptr(uint64_t p) {
    return (p >= 0xF000000000ULL && p < 0xF100000000ULL && (p & 7ULL) == 0ULL);
}

static int max_gamemodes_save_skills(void) {
    /* Verified live from Lucia's 0xF000336AB0 & Jason's 0xF000336B30 + gamemodes.zscript 0x000bc390:
     * - +0x00: ZScript type descriptor ptr (0x08xxxxxxxxxx)
     * - +0x08: char_hash (0x072B3FF4 Lucia, 0xD058819F Jason)
     * - +0x1C: Muscle Level (0-indexed: 0=1/4, 1=2/4, 2=3/4, 3=4/4), +0x20 XP, +0x24 Stage
     * - +0x28: Cardio Level (0-indexed: 0=1/4..3=4/4),              +0x2C XP, +0x30 Stage
     * - +0x34: Focus  Level (0-indexed: 0=1/4..3=4/4),              +0x38 XP, +0x3C Stage
     * - +0x48..+0x70: 6 consecutive 0x18-spaced ZScript GC list pointers! */
    uint32_t cap = *(volatile uint32_t *)VA_SCRIPT_THREAD_HASH_CAP;
    uint64_t tbl = *(volatile uint64_t *)VA_SCRIPT_THREAD_HASH_TBL;
    if (!is_heap(tbl) || cap == 0U || cap > 4096U) return 0;

    uint64_t story_thread = 0;
    for (uint32_t i = 0; i < cap; i++) {
        uint32_t id = *(volatile uint32_t *)(tbl + (uint64_t)i * 0x10ULL);
        if (id == 0U) continue;
        uint64_t thr = *(volatile uint64_t *)(tbl + (uint64_t)i * 0x10ULL + 8ULL);
        if (!is_heap(thr)) continue;
        if (*(volatile uint32_t *)(thr + 0x2B8ULL) == 0x5B5EEFFEU) {
            story_thread = thr;
            break;
        }
    }
    if (!story_thread) return 0;

    uint64_t globals = *(volatile uint64_t *)(story_thread + 0x2C0ULL);
    if (!is_heap(globals)) return 0;

    /* Collect all unique mapped 1 MiB ZScript GC arenas referenced by story000 globals (50,168 bytes) */
    uint64_t arenas[16];
    int n_arenas = 0;
    for (uint64_t goff = 0; goff + 8ULL <= 50168ULL && n_arenas < 16; goff += 8ULL) {
        uint64_t v = *(volatile uint64_t *)(globals + goff);
        if (!is_zscript_gc_ptr(v)) continue;
        uint64_t a = v & ~0xFFFFFULL;
        bool seen = false;
        for (int k = 0; k < n_arenas; k++) {
            if (arenas[k] == a) { seen = true; break; }
        }
        if (!seen) arenas[n_arenas++] = a;
    }

    uint32_t found_mask = 0;
    int updated = 0;
    for (int ai = 0; ai < n_arenas && found_mask != 3U; ai++) {
        uint64_t arena = arenas[ai];
        for (uint64_t off = 0; off + 0x78ULL <= 0x100000ULL && found_mask != 3U; off += 8ULL) {
            uint64_t p = arena + off;
            uint32_t ch = *(volatile uint32_t *)(p + 0x08ULL);
            uint32_t bit = 0;
            if (ch == 0x072B3FF4U) bit = 1U;      /* Lucia */
            else if (ch == 0xD058819FU) bit = 2U; /* Jason */
            else continue;
            if (found_mask & bit) continue;

            uint64_t type_p = *(volatile uint64_t *)p;
            if ((type_p >> 40) != 0x08ULL) continue;

            uint32_t mlv = *(volatile uint32_t *)(p + 0x1CULL);
            uint32_t clv = *(volatile uint32_t *)(p + 0x28ULL);
            uint32_t flv = *(volatile uint32_t *)(p + 0x34ULL);
            if (mlv > 4U || clv > 4U || flv > 4U) continue;

            /* Verify the 6 consecutive 0x18-spaced ZScript list pointers at +0x48..+0x70 */
            uint64_t l0 = *(volatile uint64_t *)(p + 0x48ULL);
            if (!is_zscript_gc_ptr(l0)) continue;
            bool lists_ok = true;
            for (uint64_t k = 1; k < 6; k++) {
                uint64_t lk = *(volatile uint64_t *)(p + 0x48ULL + k * 8ULL);
                if (lk != l0 + k * 0x18ULL) { lists_ok = false; break; }
            }
            if (!lists_ok) continue;

            /* Write genuine 4/4 (0-indexed level 3) into gamemodes.zscript's persistent save struct S */
            *(volatile uint32_t *)(p + 0x1CULL) = 3U; /* Muscle 4/4 */
            *(volatile uint32_t *)(p + 0x20ULL) = 0U;
            *(volatile uint32_t *)(p + 0x24ULL) = 0U;
            *(volatile uint32_t *)(p + 0x28ULL) = 3U; /* Cardio 4/4 */
            *(volatile uint32_t *)(p + 0x2CULL) = 0U;
            *(volatile uint32_t *)(p + 0x30ULL) = 0U;
            *(volatile uint32_t *)(p + 0x34ULL) = 3U; /* Focus  4/4 */
            *(volatile uint32_t *)(p + 0x38ULL) = 0U;
            *(volatile uint32_t *)(p + 0x3CULL) = 0U;

            found_mask |= bit;
            updated++;
        }
    }
    return updated;
}

static void unlock_instant_skill_levelups(void) {
    /* Verified live in _DAT_0c71f3b0 (used by gamemodes.zscript via 0x070AE5C0 & 0x070AE960):
     * - base + 0x00..0x20: in-game hour cooldowns between Muscle/Cardio/Focus level-ups (72/24/12h) -> 0
     * - base + 0x28: SwissTable group count (2), base + 0x30: table ptr (group stride 0x710, entry stride 0x70)
     * - Each protagonist entry (0xD058819F / 0x072B3FF4) has 4-level arrays (24 bytes/level) at:
     *     +0x08 (Cardio), +0x18 (Muscle), +0x38 (Focus)
     *   Setting level[i].xp_required (+0x08) = 1 lets gamemodes.zscript itself run the real
     *   1/4 -> 2/4 -> 3/4 -> 4/4 level-ups, unlock all real perks (func_0bb17e), and persist to save! */
    uint64_t cfg = *(volatile uint64_t *)VA_SKILL_PROGRESSION_CFG_PTR;
    if (!is_heap(cfg)) return;

    for (uint64_t off = 0x00ULL; off <= 0x20ULL; off += 4ULL) {
        *(volatile uint32_t *)(cfg + off) = 0U;
    }

    uint32_t groups = *(volatile uint32_t *)(cfg + 0x28ULL);
    uint64_t table  = *(volatile uint64_t *)(cfg + 0x30ULL);
    if (!is_heap(table) || groups == 0U || groups > 16U) return;

    static const uint64_t kArrayOffs[3] = { 0x08ULL, 0x18ULL, 0x38ULL }; /* Cardio, Muscle, Focus */
    for (uint32_t g = 0; g < groups; g++) {
        uint64_t grp = table + (uint64_t)g * 0x710ULL;
        for (uint32_t s = 0; s < 16U; s++) {
            uint8_t ctrl = *(volatile uint8_t *)(grp + (uint64_t)s);
            if (ctrl & 0x80U) continue; /* empty/deleted SwissTable slot */
            uint64_t ent = grp + 0x10ULL + (uint64_t)s * 0x70ULL;
            uint32_t char_h = *(volatile uint32_t *)ent;
            if (char_h == 0U) continue;
            for (int a = 0; a < 3; a++) {
                uint32_t cnt = *(volatile uint32_t *)(ent + kArrayOffs[a]);
                uint64_t arr = *(volatile uint64_t *)(ent + kArrayOffs[a] + 8ULL);
                if (!is_heap(arr) || cnt == 0U || cnt > 16U) continue;
                for (uint32_t lv = 0; lv < cnt; lv++) {
                    uint64_t lv_ptr = arr + (uint64_t)lv * 0x18ULL;
                    int32_t req = *(volatile int32_t *)(lv_ptr + 0x08ULL);
                    if (req > 1) {
                        *(volatile int32_t *)(lv_ptr + 0x08ULL) = 1;
                    }
                }
            }
        }
    }
}

static int action_max_stats(void) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return -1;
    /* 1. Max all Muscle, Cardio (0xf90bdd22 family), and Focus (0xdcafffee family) attribute slots */
    static const uint32_t kSlots[] = {
        29U, 19U, 20U,               /* Muscle: bodymuscle, strength, melee */
        1U, 2U, 25U, 26U, 31U, 32U,  /* Cardio: stamina, lung/cardio, regen, max */
        3U, 27U, 28U, 33U, 35U       /* Focus: specialability, regen, bullettimelevel, max, shooting */
    };
    for (size_t i = 0; i < sizeof(kSlots) / sizeof(kSlots[0]); i++) {
        uint64_t args[4] = { ped.lo, ped.hi, (uint64_t)kSlots[i], 100ULL };
        call_native(VA_NATIVE_SET_ATTR_BASE_RANK, args, 4, NULL);
    }
    /* 2. Write real 4/4 (0-indexed level 3) Muscle, Cardio & Focus directly into gamemodes.zscript's
     *    persistent savegame skill structs for both Lucia (0x072B3FF4) and Jason (0xD058819F) */
    int updated = max_gamemodes_save_skills();
    /* 3. Sync C++ progression stats (0x070C1F60) identically to gamemodes.zscript 0x00255c1c */
    static const uint32_t kChars[2]  = { 0x072B3FF4U, 0xD058819FU };
    static const uint32_t kSkills[3] = { 0xBA36579AU, 0x151FA137U, 0xE391E9E5U };
    for (int c = 0; c < 2; c++) {
        for (int s = 0; s < 3; s++) {
            uint64_t pargs[3] = { (uint64_t)kChars[c], (uint64_t)kSkills[s], 3ULL };
            call_native(VA_NATIVE_PROGRESS_SKILL_SET, pargs, 3, NULL);
        }
    }
    /* 4. Drop _DAT_0c71f3b0 cooldowns to 0 & XP thresholds to 1 */
    unlock_instant_skill_levelups();
    return updated;
}

static bool action_remove_car_tracker(void) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    EntityRef veh = native_get_veh_using(ped);
    if (!(veh.lo | veh.hi)) {
        // On foot: find closest vehicle within 25m
        uint64_t cargs[3] = { ped.lo, ped.hi, 1ULL };
        uint64_t coords[2] = { 0, 0 };
        call_native(VA_NATIVE_GET_ENTITY_COORDS, cargs, 3, coords);
        float radius = 25.0f;
        uint32_t rbits = 0;
        mcpy(&rbits, &radius, 4);
        uint64_t vargs[5] = { coords[0], coords[1], (uint64_t)rbits, 0ULL, 70ULL };
        uint64_t vret[2] = { 0, 0 };
        call_native(VA_NATIVE_GET_CLOSEST_VEHICLE, vargs, 5, vret);
        veh.lo = vret[0];
        veh.hi = vret[1];
    }
    if (!(veh.lo | veh.hi)) return false;

    bool removed = false;
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    uint64_t veh_mgr = ((fn_entity_resolve_t)VA_ENTITY_RESOLVE)(&veh);
    if (is_heap(veh_mgr)) {
        uint32_t vh = *(volatile uint32_t *)(veh_mgr + 0x9CULL);
        uint64_t cmgr = ((fn_veh_comp_mgr_t)VA_VEH_COMP_MGR_GET)(vh);
        if (is_heap(cmgr)) {
            uint32_t cnt = *(volatile uint32_t *)(cmgr + 0x304ULL);
            uint64_t arr = *(volatile uint64_t *)(cmgr + 0x308ULL);
            if (is_heap(arr) && cnt > 0 && cnt < 256) {
                // Walk backwards so removal shifts don't skip entries
                for (int i = (int)cnt - 1; i >= 0; i--) {
                    uint64_t comp = *(volatile uint64_t *)(arr + (uint64_t)i * 8ULL);
                    if (!is_heap(comp)) continue;
                    uint64_t def = *(volatile uint64_t *)(comp + 0x10ULL);
                    if (!is_heap(def)) continue;
                    uint32_t key = *(volatile uint32_t *)(def + 0x0CULL);
                    if (key == 0x8C570222U || key == 0x3A402C7EU || key == 0xBCD8A25FU) {
                        ((fn_veh_comp_remove_t)VA_VEH_COMP_REMOVE)(veh_mgr, comp, 0ULL);
                        removed = true;
                    }
                }
            }
        }
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
    return removed;
}

static bool action_fix_car(void) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    EntityRef veh = native_get_veh_using(ped);
    if (!(veh.lo | veh.hi)) return false;
    uint64_t args[2] = { veh.lo, veh.hi };
    call_native(VA_NATIVE_SET_VEHICLE_FIXED, args, 2, NULL);
    for (uint64_t w = 0; w < 8; w++) {
        uint64_t targs[3] = { veh.lo, veh.hi, w };
        call_native(VA_NATIVE_SET_VEHICLE_TYRE_FIXED, targs, 3, NULL);
    }
    return true;
}

static void apply_veh_protect_entity(EntityRef veh, bool on) {
    if (!(veh.lo | veh.hi)) return;
    uint64_t a_inv[3] = { veh.lo, veh.hi, on ? 1ULL : 0ULL };
    uint64_t a_str[3] = { veh.lo, veh.hi, on ? 1ULL : 0ULL };
    uint64_t a_vis[3] = { veh.lo, veh.hi, on ? 0ULL : 1ULL };
    call_native(VA_NATIVE_SET_ENTITY_INVINCIBLE, a_inv, 3, NULL);
    call_native(VA_NATIVE_SET_VEHICLE_STRONG, a_str, 3, NULL);
    call_native(VA_NATIVE_SET_VEH_VISIBLY_DAMAGED, a_vis, 3, NULL);
}

static void tick_vehicle_protection(void) {
    EntityRef ped = native_player_ped_id();
    EntityRef veh = (ped.lo | ped.hi) ? native_get_veh_using(ped) : (EntityRef){0, 0};
    if (!g_st.enabled[FEAT_VEH_PROTECT]) {
        if (g_st.prot_veh.lo | g_st.prot_veh.hi) {
            apply_veh_protect_entity(g_st.prot_veh, false);
            g_st.prot_veh = (EntityRef){0, 0};
        }
        return;
    }
    if ((g_st.prot_veh.lo != veh.lo || g_st.prot_veh.hi != veh.hi)) {
        if (g_st.prot_veh.lo | g_st.prot_veh.hi) {
            apply_veh_protect_entity(g_st.prot_veh, false);
        }
        g_st.prot_veh = veh;
    }
    if (veh.lo | veh.hi) {
        apply_veh_protect_entity(veh, true);
    }
}

static bool action_flip_car(void) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    EntityRef veh = native_get_veh_using(ped);
    if (!(veh.lo | veh.hi)) {
        uint64_t cargs[3] = { ped.lo, ped.hi, 1ULL };
        uint64_t cret[2] = { 0, 0 };
        call_native(VA_NATIVE_GET_ENTITY_COORDS, cargs, 3, cret);
        uint64_t fargs[5] = { cret[0], cret[1], 0x41C80000ULL /* 25.0f */, 0ULL, 0ULL };
        uint64_t fret[2] = { 0, 0 };
        call_native(VA_NATIVE_GET_CLOSEST_VEHICLE, fargs, 5, fret);
        veh.lo = fret[0];
        veh.hi = fret[1];
    }
    if (!(veh.lo | veh.hi)) return false;
    uint64_t args[5] = { veh.lo, veh.hi, 1ULL /* p2=true */, 0ULL /* p3=0 */, 0ULL /* p4=false */ };
    uint64_t ret[2] = { 0, 0 };
    call_native(VA_NATIVE_SET_VEH_ON_GROUND, args, 5, ret);
    return true;
}

static bool action_max_car_upgrades(void) {
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    EntityRef veh = native_get_veh_using(ped);
    if (!(veh.lo | veh.hi)) {
        uint64_t cargs[3] = { ped.lo, ped.hi, 1ULL };
        uint64_t coords[2] = { 0, 0 };
        call_native(VA_NATIVE_GET_ENTITY_COORDS, cargs, 3, coords);
        float radius = 25.0f;
        uint32_t rbits = 0;
        mcpy(&rbits, &radius, 4);
        uint64_t vargs[5] = { coords[0], coords[1], (uint64_t)rbits, 0ULL, 70ULL };
        uint64_t vret[2] = { 0, 0 };
        call_native(VA_NATIVE_GET_CLOSEST_VEHICLE, vargs, 5, vret);
        veh.lo = vret[0];
        veh.hi = vret[1];
    }
    if (!(veh.lo | veh.hi)) return false;

    /* 1. Full repair & restore all 8 tyres */
    uint64_t fix_args[2] = { veh.lo, veh.hi };
    call_native(VA_NATIVE_SET_VEHICLE_FIXED, fix_args, 2, NULL);
    for (uint64_t w = 0; w < 8; w++) {
        uint64_t targs[3] = { veh.lo, veh.hi, w };
        call_native(VA_NATIVE_SET_VEHICLE_TYRE_FIXED, targs, 3, NULL);
    }
    /* 2. Max mod kit selector (3) */
    uint64_t kit_args[3] = { veh.lo, veh.hi, 3ULL };
    call_native(VA_NATIVE_SET_VEHICLE_MOD_KIT, kit_args, 3, NULL);
    /* 3. Bulletproof tyres */
    uint64_t bp_args[3] = { veh.lo, veh.hi, 0ULL };
    call_native(VA_NATIVE_SET_VEH_TYRES_CAN_BURST, bp_args, 3, NULL);
    /* 4. Max engine/torque boost (1.8x) & top speed / turbo boost (+35.0) */
    float pwr = 1.8f, spd = 35.0f;
    uint32_t pbits = 0, sbits = 0;
    mcpy(&pbits, &pwr, 4);
    mcpy(&sbits, &spd, 4);
    uint64_t pwr_args[3] = { veh.lo, veh.hi, (uint64_t)pbits };
    call_native(VA_NATIVE_SET_VEH_CHEAT_POWER, pwr_args, 3, NULL);
    uint64_t spd_args[3] = { veh.lo, veh.hi, (uint64_t)sbits };
    call_native(VA_NATIVE_MOD_VEH_TOP_SPEED, spd_args, 3, NULL);
    /* 5. Reinforced suspension/axles & max armor (strong body, no engine fire, no tank dmg, no explosion) */
    uint64_t on_args[3]  = { veh.lo, veh.hi, 1ULL };
    uint64_t off_args[3] = { veh.lo, veh.hi, 0ULL };
    call_native(VA_NATIVE_SET_VEH_STRONG_AXLES, on_args, 3, NULL);
    call_native(VA_NATIVE_SET_VEHICLE_STRONG, on_args, 3, NULL);
    call_native(VA_NATIVE_SET_VEH_NO_ENG_FIRES, on_args, 3, NULL);
    call_native(VA_NATIVE_SET_VEH_NO_TANK_DMG, on_args, 3, NULL);
    call_native(VA_NATIVE_SET_VEH_NO_EXPLODE, off_args, 3, NULL);
    return true;
}

static void apply_crash_flags(EntityRef veh, bool suppress) {
    if (!(veh.lo | veh.hi)) return;
    /* Exact Rockstar sequence from 01def83e0f656a0f.zscript: set vehicle crash-reaction slots 0..11 */
    for (uint64_t slot = 0; slot < 12; slot++) {
        uint64_t args[4] = { veh.lo, veh.hi, slot, suppress ? 1ULL : 0ULL };
        call_native(VA_NATIVE_SET_VEH_CRASH_FLAG, args, 4, NULL);
    }
}

static uint64_t g_cam_cin_shadow_vt[24];

static uint32_t hook_cam_cin_update(uint64_t cam_cin) {
    if (!g_st.enabled[FEAT_NO_CRASHOUT]) {
        return ((fn_cam_cin_update_t)VA_CAM_CIN_UPDATE)(cam_cin);
    }
    /* When Skip Crash-Out Scene is ON:
     * If no cinematic camera is currently active (cam_cin + 0x230 == 0), return 0 immediately
     * (identical to FUN_04a96030 line 59 early-out) so NO crash-out cinematic, letterbox,
     * slow-motion, or post-FX can EVER start!
     * If one was already running when toggled on, clear active bits & set disable bits for
     * one frame so orig Update cleanly releases the camera & post-FX. */
    if (*(volatile uint64_t *)(cam_cin + 0x230ULL) == 0ULL) {
        return 0U;
    }
    uint32_t fl = *(volatile uint32_t *)(cam_cin + 0x3E6ULL);
    *(volatile uint32_t *)(cam_cin + 0x3E6ULL) = (fl & ~0x105U) | 0x460U;
    return ((fn_cam_cin_update_t)VA_CAM_CIN_UPDATE)(cam_cin);
}

static void apply_cam_cin_hook(bool enable) {
    uint64_t cam_cin = *(volatile uint64_t *)VA_CAM_CIN_DIRECTOR_PTR;
    if (enable) {
        if (!is_rw_ptr(cam_cin)) return;
        if (g_st.cam_cin_hooked && g_st.cam_cin_obj == cam_cin &&
            *(volatile uint64_t *)cam_cin == (uint64_t)g_cam_cin_shadow_vt) {
            return;
        }
        uint64_t vt = *(volatile uint64_t *)cam_cin;
        if (vt != VA_CAM_CIN_VTABLE) return;
        for (int i = 0; i < 24; i++) {
            g_cam_cin_shadow_vt[i] = *(volatile uint64_t *)(vt + (uint64_t)i * 8ULL);
        }
        if (g_cam_cin_shadow_vt[12] != VA_CAM_CIN_UPDATE) return;
        g_cam_cin_shadow_vt[12] = (uint64_t)hook_cam_cin_update;
        g_st.cam_cin_obj = cam_cin;
        g_st.cam_cin_orig_vt = vt;
        *(volatile uint64_t *)cam_cin = (uint64_t)g_cam_cin_shadow_vt;
        g_st.cam_cin_hooked = true;
    } else {
        if (g_st.cam_cin_hooked && is_rw_ptr(g_st.cam_cin_obj) &&
            *(volatile uint64_t *)g_st.cam_cin_obj == (uint64_t)g_cam_cin_shadow_vt) {
            *(volatile uint64_t *)g_st.cam_cin_obj = g_st.cam_cin_orig_vt;
        }
        g_st.cam_cin_hooked = false;
        g_st.cam_cin_obj = 0;
        g_st.cam_cin_orig_vt = 0;
    }
}

static void tick_skip_crashout(void) {
    EntityRef ped = native_player_ped_id();
    EntityRef veh = (ped.lo | ped.hi) ? native_get_veh_using(ped) : (EntityRef){0, 0};
    if (!g_st.enabled[FEAT_NO_CRASHOUT]) {
        apply_cam_cin_hook(false);
        if (g_st.crash_veh.lo | g_st.crash_veh.hi) {
            apply_crash_flags(g_st.crash_veh, false);
            g_st.crash_veh = (EntityRef){0, 0};
        }
        g_st.crash_tail_frames = 0;
        return;
    }
    /* Zero-ptrace vtable hook on camCinematicDirector::Update (+0x60) stops crash-out
     * cinematic before frame 1 (bypasses FUN_04a95a50 which clears +0x3E6 every frame). */
    apply_cam_cin_hook(true);
    if ((veh.lo | veh.hi) && (g_st.crash_veh.lo != veh.lo || g_st.crash_veh.hi != veh.hi)) {
        if (g_st.crash_veh.lo | g_st.crash_veh.hi) {
            apply_crash_flags(g_st.crash_veh, false);
        }
        g_st.crash_veh = veh;
    }
    if (veh.lo | veh.hi) {
        apply_crash_flags(veh, true);
        g_st.crash_tail_frames = 180;
    } else if (g_st.crash_tail_frames > 0) {
        g_st.crash_tail_frames--;
    }
    /* Safety net: abort any active crash-out cinematic camera / shot / shake */
    uint64_t cin_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_IS_CINEMATIC_CAM, NULL, 0, cin_ret);
    if (cin_ret[0] != 0ULL) {
        EntityRef tv = (veh.lo | veh.hi) ? veh : g_st.crash_veh;
        if (tv.lo | tv.hi) {
            uint64_t clr_args[2] = { tv.lo, tv.hi };
            call_native(VA_NATIVE_CLEAR_VEH_CRASH_TASK, clr_args, 2, NULL);
        }
        static const uint32_t kShotHashes[5] = {
            0x45835226U, 0xD96AE2E7U, 0xDD233EDCU, 0xC2282B71U, 0x0A198DDFU
        };
        for (int s = 0; s < 5; s++) {
            uint64_t shot_args[1] = { (uint64_t)kShotHashes[s] };
            call_native(VA_NATIVE_STOP_CINEMATIC_SHOT, shot_args, 1, NULL);
        }
        uint64_t shk_args[1] = { 1ULL };
        call_native(VA_NATIVE_STOP_GAMEPLAY_CAM_SHAKE, shk_args, 1, NULL);
    }
}

static void tick_reveal_map(SnipersInGameEnv *env) {
    if (!g_st.fow_active) return;
    for (int step = 0; step < 128; step++) {
        float fx = (float)g_st.fow_x;
        float fy = (float)g_st.fow_y;
        uint32_t xb = 0, yb = 0;
        mcpy(&xb, &fx, 4);
        mcpy(&yb, &fy, 4);
        uint64_t args[3] = { ((uint64_t)yb << 32) | (uint64_t)xb, 0ULL, 0x36548962ULL };
        call_native(VA_NATIVE_FOW_REVEAL_COORD, args, 3, NULL);
        g_st.fow_x += 256;
        if (g_st.fow_x > 4096) {
            g_st.fow_x = -12288;
            g_st.fow_y += 256;
            if (g_st.fow_y > 10240) {
                g_st.fow_active = false;
                set_toast(env, "Map fully revealed!");
                return;
            }
        }
    }
}

static void tick_carry_every_gun(void) {
    /* Pure LeonidaMenu carry-cap raise: zero .text patches, zero ItemDatabase mutations */
    *(volatile uint32_t *)SNIPERS_WHEEL_PATCH_FLAG = 0U;
    if (!g_st.enabled[FEAT_CARRY_EVERY_GUN]) return;
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return;
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    uint64_t ped_ptr = ((fn_entity_resolve_t)VA_ENTITY_RESOLVE)(&ped);
    if (is_heap(ped_ptr)) {
        uint32_t ph = *(volatile uint32_t *)(ped_ptr + 0x9CULL);
        uint64_t icomp = ((fn_ped_comp_get_t)VA_PED_INV_COMP_GET)(ph);
        if (is_heap(icomp)) {
            uint64_t inv = *(volatile uint64_t *)(icomp + 0x18ULL);
            if (is_heap(inv)) {
                if (*(volatile int32_t *)(inv + 0x3C4ULL) < 64) *(volatile int32_t *)(inv + 0x3C4ULL) = 64;
                if (*(volatile int32_t *)(inv + 0x3C8ULL) < 64) *(volatile int32_t *)(inv + 0x3C8ULL) = 64;
            }
        }
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
}

static void tick_pin_relationship(void) {
    uint64_t mgr = *(volatile uint64_t *)VA_REL_TEMP_MGR_PTR;
    if (!is_heap(mgr)) return;
    if (g_st.rel_mode == 0) {
        if (g_st.rel_clamps_saved) {
            *(volatile int32_t *)(mgr + 0x18CULL) = g_st.rel_orig_min;
            *(volatile int32_t *)(mgr + 0x188ULL) = g_st.rel_orig_max;
            g_st.rel_clamps_saved = false;
        }
        return;
    }
    if (!g_st.rel_clamps_saved) {
        g_st.rel_orig_min = *(volatile int32_t *)(mgr + 0x18CULL);
        g_st.rel_orig_max = *(volatile int32_t *)(mgr + 0x188ULL);
        g_st.rel_clamps_saved = true;
    }
    int32_t target = g_st.rel_target;
    if (target < 0) target = 0;
    if (target > 100) target = 100;
    /* Ensure chapter min/max clamps allow the user's chosen pin target */
    if (*(volatile int32_t *)(mgr + 0x18CULL) > target) *(volatile int32_t *)(mgr + 0x18CULL) = target;
    if (*(volatile int32_t *)(mgr + 0x188ULL) < target) *(volatile int32_t *)(mgr + 0x188ULL) = target;
    if (*(volatile int32_t *)(mgr + 0x17CULL) != target) {
        uint8_t prev_b = *(volatile uint8_t *)(mgr + 0x190ULL);
        uint8_t prev_p = *(volatile uint8_t *)(mgr + 0x191ULL);
        *(volatile uint8_t *)(mgr + 0x190ULL) = 0;
        *(volatile uint8_t *)(mgr + 0x191ULL) = 0;
        uint64_t args[2] = { (uint64_t)(uint32_t)target, 0ULL };
        call_native(VA_NATIVE_SET_RELATIONSHIP, args, 2, NULL);
        *(volatile int32_t *)(mgr + 0x17CULL) = target;
        *(volatile uint8_t *)(mgr + 0x190ULL) = prev_b;
        *(volatile uint8_t *)(mgr + 0x191ULL) = prev_p;
    }
}

static void emit_temperament_event(uint32_t char_id, float delta_f) {
    uint64_t ev_mgr = *(volatile uint64_t *)VA_EVENT_MGR_PTR;
    if (is_heap(ev_mgr)) {
        uint8_t ev[256];
        mset(ev, 0, sizeof(ev));
        ((fn_event_init_t)VA_EVENT_INIT)(ev);
        uint64_t vt = VA_TEMP_EVENT_VTABLE;
        uint32_t ev_id = 0x22EU;
        mcpy(ev + 0x00, &vt, 8);
        mcpy(ev + 0x10, &ev_id, 4);
        mcpy(ev + 0x8C, &char_id, 4);
        mcpy(ev + 0x90, &delta_f, 4);
        ((fn_event_dispatch_t)VA_EVENT_DISPATCH)(ev_mgr, ev, 0U);
        ((fn_event_cleanup_t)VA_EVENT_CLEANUP)(ev);
    }
    int32_t di = (int32_t)delta_f;
    if (di == 0) di = (delta_f < 0.0f) ? -1 : 1;
    ((fn_temp_notify_t)VA_TEMP_NOTIFY)(char_id, di, 0);
}

static void tick_pin_reputation(void) {
    if (g_st.rep_mode == 0) return;
    uint64_t mgr = *(volatile uint64_t *)VA_REL_TEMP_MGR_PTR;
    if (!is_heap(mgr)) return;
    /* Expand Criminal Profile / Temperament config min/max clamps so all tiers are reachable */
    uint64_t cfg = *(volatile uint64_t *)(mgr + 0x140ULL);
    if (is_heap(cfg)) {
        if (*(volatile float *)(cfg + 0x20ULL) > -100.0f) *(volatile float *)(cfg + 0x20ULL) = -100.0f;
        if (*(volatile float *)(cfg + 0x24ULL) < 100.0f)  *(volatile float *)(cfg + 0x24ULL) = 100.0f;
    }
    uint64_t jason = ((fn_temp_lookup_t)VA_TEMPERAMENT_LOOKUP)(0x2FE5AF54U);
    uint64_t lucia = ((fn_temp_lookup_t)VA_TEMPERAMENT_LOOKUP)(0x257E5BACU);
    bool force_ev = g_st.rep_dirty;
    g_st.rep_dirty = false;
    if (is_heap(jason)) {
        float prev = *(volatile float *)(jason + 0x144ULL);
        *(volatile float *)(jason + 0x144ULL) = g_st.rep_target_jason;
        *(volatile int32_t *)(jason + 0x148ULL) = 0;
        if (force_ev || prev != g_st.rep_target_jason) {
            float df = g_st.rep_target_jason - prev;
            if (df == 0.0f) df = (g_st.rep_target_jason < 0.0f) ? -1.0f : 1.0f;
            emit_temperament_event(*(volatile uint32_t *)(jason + 4ULL), df);
        }
    }
    if (is_heap(lucia)) {
        float prev = *(volatile float *)(lucia + 0x144ULL);
        *(volatile float *)(lucia + 0x144ULL) = g_st.rep_target_lucia;
        *(volatile int32_t *)(lucia + 0x148ULL) = 0;
        if (force_ev || prev != g_st.rep_target_lucia) {
            float df = g_st.rep_target_lucia - prev;
            if (df == 0.0f) df = (g_st.rep_target_lucia < 0.0f) ? -1.0f : 1.0f;
            emit_temperament_event(*(volatile uint32_t *)(lucia + 4ULL), df);
        }
    }
}

static void warp_entity_to(EntityRef ent, float x, float y, float z) {
    uint32_t xb = 0, yb = 0, zb = 0;
    mcpy(&xb, &x, 4);
    mcpy(&yb, &y, 4);
    mcpy(&zb, &z, 4);
    uint64_t args[9] = {
        ent.lo, ent.hi,
        ((uint64_t)yb << 32) | (uint64_t)xb,
        (uint64_t)zb,
        0ULL, 0ULL, 0ULL, 0ULL,
        0xBF800000ULL /* -1.0f */
    };
    call_native(VA_NATIVE_SET_ENTITY_COORDS, args, 9, NULL);
}

static bool action_tp_waypoint(void) {
    uint64_t act_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_IS_WAYPOINT_ACTIVE, NULL, 0, act_ret);
    if (act_ret[0] == 0ULL) return false;

    uint64_t wp_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_GET_WAYPOINT_COORDS, NULL, 0, wp_ret);
    float wx = 0.0f, wy = 0.0f, wz = 0.0f;
    uint32_t xb = (uint32_t)(wp_ret[0] & 0xFFFFFFFFULL);
    uint32_t yb = (uint32_t)(wp_ret[0] >> 32);
    uint32_t zb = (uint32_t)(wp_ret[1] & 0xFFFFFFFFULL);
    mcpy(&wx, &xb, 4);
    mcpy(&wy, &yb, 4);
    mcpy(&wz, &zb, 4);
    if (wx == 0.0f && wy == 0.0f) return false;

    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) return false;
    EntityRef veh = native_get_veh_using(ped);
    EntityRef target = (veh.lo | veh.hi) ? veh : ped;

    float start_z = (wz > 2.0f && wz < 1000.0f) ? (wz + 1.5f) : 250.0f;
    uint32_t szb = 0;
    mcpy(&szb, &start_z, 4);
    uint64_t col_args[2] = { ((uint64_t)yb << 32) | (uint64_t)xb, (uint64_t)szb };
    call_native(VA_NATIVE_REQUEST_COLLISION, col_args, 2, NULL);
    warp_entity_to(target, wx, wy, start_z);

    g_st.tp_active  = true;
    g_st.tp_x       = wx;
    g_st.tp_y       = wy;
    g_st.tp_frames  = 45;
    g_st.tp_probe_z = 600.0f;
    return true;
}

static void tick_tp_waypoint(SnipersInGameEnv *env) {
    if (!g_st.tp_active) return;
    g_st.tp_frames--;
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) { g_st.tp_active = false; return; }
    EntityRef veh = native_get_veh_using(ped);
    EntityRef target = (veh.lo | veh.hi) ? veh : ped;

    uint32_t xb = 0, yb = 0, pzb = 0;
    mcpy(&xb, &g_st.tp_x, 4);
    mcpy(&yb, &g_st.tp_y, 4);
    mcpy(&pzb, &g_st.tp_probe_z, 4);
    uint64_t pack_xy = ((uint64_t)yb << 32) | (uint64_t)xb;
    uint64_t col_args[2] = { pack_xy, (uint64_t)pzb };
    call_native(VA_NATIVE_REQUEST_COLLISION, col_args, 2, NULL);

    float gz = 0.0f;
    float norm[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    uint64_t gz_args[4] = { pack_xy, (uint64_t)pzb, (uint64_t)&gz, (uint64_t)norm };
    uint64_t gz_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_GET_GROUND_Z, gz_args, 4, gz_ret);
    if (gz_ret[0] != 0ULL && gz > -200.0f && gz < 1500.0f) {
        warp_entity_to(target, g_st.tp_x, g_st.tp_y, gz + 1.5f);
        g_st.tp_active = false;
        set_toast(env, "Teleported to waypoint!");
        return;
    }
    g_st.tp_probe_z -= 25.0f;
    if (g_st.tp_probe_z < 50.0f) g_st.tp_probe_z = 600.0f;
    if (g_st.tp_frames <= 0) {
        g_st.tp_active = false;
        set_toast(env, "Teleported to waypoint!");
    }
}

static void tick_force_hud(void) {
    uint64_t hud_rev = *(volatile uint64_t *)VA_HUD_REVEAL_CTRL_PTR;
    if (!g_st.enabled[FEAT_FORCE_HUD]) {
        if (g_st.hud_minimap_forced) {
            uint64_t mm_off[2] = { 0xDECFFC24ULL, 0ULL };
            call_native(VA_NATIVE_SET_MINIMAP_MODE, mm_off, 2, NULL);
            if (is_data_or_heap(hud_rev)) {
                /* Restore normal 11000ms (0x2AF8) HUD reveal duration */
                *(volatile uint32_t *)(hud_rev + 0x0CULL) = 0x2AF8U;
            }
            g_st.hud_minimap_forced = false;
        }
        g_st.hud_pulse_cd = 0;
        return;
    }
    /* Live-proven on PID 141 (using is_data_or_heap because hud_rev = 0x0B390568 is in .data!):
     * 1. Crank hud_rev + 0x0C (reveal duration ms, default 0x2AF8 = 11s) to 0x7FFFFFFF (24.8 days!)
     * 2. If HUD is hidden (hud_rev + 0x08 == 0) AND menu is closed (so D-Pad Down isn't blocked),
     *    send ONE native INPUT_REVEAL_HUD (0xCF8A4ECA) pulse -> stays up permanently with ZERO flashing! */
    if (!g_st.hud_minimap_forced) {
        uint64_t mm_on[2] = { 0xDECFFC24ULL, 1ULL };
        call_native(VA_NATIVE_SET_MINIMAP_MODE, mm_on, 2, NULL);
        g_st.hud_minimap_forced = true;
    }
    if (is_data_or_heap(hud_rev)) {
        *(volatile uint32_t *)(hud_rev + 0x0CULL) = 0x7FFFFFFFU;
        if (*(volatile uint32_t *)(hud_rev + 0x08ULL) == 0U && !g_st.open) {
            if (g_st.hud_pulse_cd <= 0) {
                uint64_t ctl_args[3] = { 0ULL, 0xCF8A4ECAULL, 0x3F800000ULL };
                call_native(VA_NATIVE_SET_CTRL_VAL_NEXT, ctl_args, 3, NULL);
                g_st.hud_pulse_cd = 60;
            } else {
                g_st.hud_pulse_cd--;
            }
        } else if (*(volatile uint32_t *)(hud_rev + 0x08ULL) != 0U) {
            g_st.hud_pulse_cd = 0;
        }
    }
}

static uint64_t lookup_perschar_entry(uint32_t perschar_hash) {
    uint32_t cap = *(volatile uint32_t *)VA_PERSCHAR_CAP;
    uint64_t tbl = *(volatile uint64_t *)VA_PERSCHAR_TBL;
    if (!cap || cap > 4096U || !is_heap(tbl)) return 0;
    uint32_t mask = cap - 1U;
    uint32_t grp = (perschar_hash >> 7) & mask;
    uint8_t  h2  = (uint8_t)(perschar_hash & 0x7FU);
    for (uint32_t step = 0; step < cap; step++) {
        uint64_t gbase = tbl + (uint64_t)grp * 0x110ULL;
        bool has_empty = false;
        for (uint32_t s = 0; s < 16U; s++) {
            uint8_t ctrl = *(volatile uint8_t *)(gbase + s);
            if (ctrl == h2) {
                uint32_t key = *(volatile uint32_t *)(gbase + 0x10ULL + (uint64_t)s * 0x10ULL);
                if (key == perschar_hash) {
                    return *(volatile uint64_t *)(gbase + 0x18ULL + (uint64_t)s * 0x10ULL);
                }
            } else if ((ctrl & 0x80U) != 0 && ctrl == 0x80U) {
                has_empty = true;
            }
        }
        if (has_empty) break;
        grp = (grp + 1U) & mask;
    }
    return 0;
}

static bool get_char_outfits(uint32_t perschar_hash, uint64_t *out_arr, uint32_t *out_cnt, uint32_t *out_arch) {
    uint64_t pc = lookup_perschar_entry(perschar_hash);
    if (!is_heap(pc)) return false;
    uint64_t model_key = *(volatile uint64_t *)(pc + 8ULL);
    if (!model_key) {
        /* Exact FUN_07071b10 fallback: look up *(u32*)(pc + 0x10) in _DAT_0cf1fa38 -> FUN_02454580 */
        uint32_t meta_hash = *(volatile uint32_t *)(pc + 0x10ULL);
        uint64_t mdb = *(volatile uint64_t *)VA_PERSCHAR_META_DB;
        if (meta_hash && is_heap(mdb)) {
            uint16_t mcnt = *(volatile uint16_t *)(mdb + 0x40ULL);
            uint64_t marr = *(volatile uint64_t *)(mdb + 0x38ULL);
            uint64_t mobs = *(volatile uint64_t *)(mdb + 0x20ULL);
            if (mcnt > 0U && is_heap(marr) && is_heap(mobs)) {
                int32_t lo = 0, hi = (int32_t)mcnt - 1;
                while (lo <= hi) {
                    int32_t mid = (lo + hi) >> 1;
                    uint32_t k = *(volatile uint32_t *)(marr + (uint64_t)mid * 8ULL);
                    if (k == meta_hash) {
                        int32_t oidx = *(volatile int32_t *)(marr + (uint64_t)mid * 8ULL + 4ULL);
                        if (oidx >= 0) {
                            uint64_t obj = *(volatile uint64_t *)(mobs + (uint64_t)oidx * 8ULL);
                            if (is_heap(obj)) {
                                uint64_t sub = *(volatile uint64_t *)(obj + 0x10ULL);
                                if (is_heap(sub)) {
                                    model_key = ((fn_perschar_model_key_t)VA_PERSCHAR_MODEL_KEY)(sub);
                                }
                            }
                        }
                        break;
                    }
                    if (k < meta_hash) lo = mid + 1; else hi = mid - 1;
                }
            }
        }
    }
    if (!model_key) return false;

    uint32_t mod = *(volatile uint32_t *)VA_MODEL_MAP_MOD;
    if (!mod) return false;
    uint64_t bucket = (model_key % (uint64_t)mod) * 0x58ULL;
    uint32_t bcnt = *(volatile uint32_t *)(VA_MODEL_MAP_BASE + bucket);
    uint64_t keys = *(volatile uint64_t *)(VA_MODEL_MAP_BASE + 4ULL + bucket);
    uint64_t vals = *(volatile uint64_t *)(VA_MODEL_MAP_BASE + 0x14ULL + bucket);
    if (!bcnt || bcnt > 256U || !is_heap(keys) || !is_heap(vals)) return false;

    uint32_t model_idx = 0xFFFFFFFFU;
    for (uint32_t i = 0; i < bcnt; i++) {
        if (*(volatile uint64_t *)(keys + (uint64_t)i * 8ULL) == model_key) {
            model_idx = *(volatile uint32_t *)(vals + (uint64_t)i * 4ULL) & 0x3FFFFFU;
            break;
        }
    }
    if (model_idx == 0x3FFFFFU || model_idx == 0xFFFFFFFFU) return false;

    uint64_t pool   = *(volatile uint64_t *)VA_MODEL_POOL_BASE;
    uint32_t stride = *(volatile uint32_t *)VA_MODEL_POOL_STRIDE;
    if (!is_heap(pool) || !stride || stride > 0x1000U) return false;
    uint64_t minfo = *(volatile uint64_t *)(pool + (uint64_t)model_idx * (uint64_t)stride);
    if (!is_heap(minfo)) return false;
    uint32_t arch_hash = *(volatile uint32_t *)(minfo + 0x21CULL);
    if (!arch_hash) return false;

    uint64_t odb = *(volatile uint64_t *)VA_OUTFIT_DB_PTR;
    if (!is_heap(odb)) return false;
    uint32_t ocap = *(volatile uint32_t *)(odb + 0x00ULL);
    uint64_t oarr = *(volatile uint64_t *)(odb + 0x08ULL);
    if (!ocap || ocap > 65536U || !is_heap(oarr)) return false;

    uint32_t mask = ocap - 1U;
    uint32_t slot = arch_hash & mask;
    for (uint32_t step = 0; step < ocap; step++) {
        uint64_t e = oarr + (uint64_t)slot * 0x18ULL;
        uint32_t k = *(volatile uint32_t *)(e + 0x00ULL);
        if (k == 0U) return false;
        if (k == arch_hash) {
            uint32_t cnt = *(volatile uint32_t *)(e + 0x0CULL);
            uint64_t ptr = *(volatile uint64_t *)(e + 0x10ULL);
            if (cnt > 0U && cnt <= 512U && is_heap(ptr)) {
                *out_arr = ptr;
                *out_cnt = cnt;
                if (out_arch) *out_arch = arch_hash;
                return true;
            }
            return false;
        }
        slot = (slot + 1U) & mask;
    }
    return false;
}

static bool refresh_outfit_list(void) {
    uint64_t arg0[1] = { 0ULL };
    uint64_t ch_ret[2] = { 0, 0 };
    call_native(VA_NATIVE_GET_PLAYER_CHAR_HASH, arg0, 1, ch_ret);
    uint32_t ch = (uint32_t)(ch_ret[0] & 0xFFFFFFFFULL);
    if (ch == 0U) ch = 0x072B3FF4U;

    uint64_t arr = 0;
    uint32_t cnt = 0;
    uint32_t arch_hash = 0;
    if (!get_char_outfits(ch, &arr, &cnt, &arch_hash)) {
        uint32_t alt = (ch == 0x072B3FF4U) ? 0xD058819FU : 0x072B3FF4U;
        if (!get_char_outfits(alt, &arr, &cnt, &arch_hash)) return false;
        ch = alt;
    }
    if (cnt > 256U) cnt = 256U;
    bool changed = (g_st.outfit_char_hash != ch || g_st.outfit_total != cnt);
    g_st.outfit_char_hash = ch;
    g_st.outfit_arch_hash = arch_hash;
    g_st.outfit_total     = cnt;
    for (uint32_t i = 0; i < cnt; i++) {
        g_st.outfit_hashes[i] = *(volatile uint32_t *)(arr + (uint64_t)i * 0x20ULL);
    }
    if (changed) {
        g_st.outfit_sel          = 0;
        g_st.outfit_scroll       = 0;
        g_st.outfit_equipped_idx = -1;
    }
    if (g_st.outfit_sel >= (int)cnt) g_st.outfit_sel = (cnt > 0U) ? (int)cnt - 1 : 0;
    return cnt > 0U;
}

static bool apply_outfit_at(SnipersInGameEnv *env, int idx) {
    if (g_st.outfit_total == 0U && !refresh_outfit_list()) return false;
    if (idx < 0 || idx >= (int)g_st.outfit_total) return false;
    uint32_t ch          = g_st.outfit_char_hash;
    uint32_t arch_hash   = g_st.outfit_arch_hash;
    uint32_t outfit_hash = g_st.outfit_hashes[idx];

    /* 1. Persist on CPersChar */
    uint64_t set_args[2] = { (uint64_t)ch, (uint64_t)outfit_hash };
    call_native(VA_NATIVE_SET_PERSCHAR_OUTFIT, set_args, 2, NULL);

    /* 2. Build exact 12-byte preset descriptor (FUN_02775a00 + FUN_06239120),
     * request async streaming via FUN_01d07e80, and queue safe apply via FUN_01f5c5e0! */
    EntityRef ped = native_player_ped_id();
    if (ped.lo | ped.hi) {
        ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
        uint64_t ped_ptr = ((fn_entity_resolve_t)VA_ENTITY_RESOLVE)(&ped);
        if (is_heap(ped_ptr)) {
            uint64_t minfo = *(volatile uint64_t *)(ped_ptr + 0x20ULL);
            uint32_t m264 = is_rw_ptr(minfo) ? *(volatile uint32_t *)(minfo + 0x264ULL) : 0U;
            uint32_t gender_bits = (m264 != 0xF6A70676U && m264 != 0U) ? 0x10U : 0x00U;
            uint32_t desc[3];
            desc[0] = outfit_hash;
            desc[1] = arch_hash;
            desc[2] = (gender_bits | 4U) | (0x04U << 8) | (0xFF03U << 16);
            uint8_t zero16[16];
            mset(zero16, 0, sizeof(zero16));
            OutfitCb64 cb;
            mset(&cb, 0, sizeof(cb));
            ((fn_outfit_stream_req_t)VA_OUTFIT_STREAM_REQ)(desc, 0ULL, zero16, cb);
            g_st.outfit_desc[0] = desc[0];
            g_st.outfit_desc[1] = desc[1];
            g_st.outfit_desc[2] = desc[2];
            g_st.outfit_pending = true;
            g_st.outfit_wait_frames = 180;
        }
        ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
    }
    g_st.outfit_equipped_idx = idx;

    /* Format compact toast: "Outfit #X / Y applied" */
    char msg[48];
    const char *pfx = "Outfit #";
    int p = 0;
    while (pfx[p]) { msg[p] = pfx[p]; p++; }
    uint32_t num = (uint32_t)(idx + 1);
    char tmp[12]; int tn = 0;
    do { tmp[tn++] = (char)('0' + (num % 10U)); num /= 10U; } while (num > 0U);
    while (tn > 0) msg[p++] = tmp[--tn];
    msg[p++] = ' '; msg[p++] = '/'; msg[p++] = ' ';
    uint32_t tot = g_st.outfit_total;
    tn = 0;
    do { tmp[tn++] = (char)('0' + (tot % 10U)); tot /= 10U; } while (tot > 0U);
    while (tn > 0) msg[p++] = tmp[--tn];
    const char *sfx = " applied";
    for (int s = 0; sfx[s] && p < 46; s++) msg[p++] = sfx[s];
    msg[p] = '\0';
    set_toast(env, msg);
    return true;
}

static void tick_outfit_apply(void) {
    if (!g_st.outfit_pending) return;
    if (g_st.outfit_wait_frames <= 0) {
        g_st.outfit_pending = false;
        return;
    }
    g_st.outfit_wait_frames--;
    EntityRef ped = native_player_ped_id();
    if (!(ped.lo | ped.hi)) { g_st.outfit_pending = false; return; }
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    uint64_t ped_ptr = ((fn_entity_resolve_t)VA_ENTITY_RESOLVE)(&ped);
    if (is_heap(ped_ptr)) {
        uint64_t desc_lo = ((uint64_t)g_st.outfit_desc[1] << 32) | (uint64_t)g_st.outfit_desc[0];
        uint32_t desc_hi = g_st.outfit_desc[2];
        /* FUN_01f5c5e0 checks streaming readiness (*(u8*)(lVar10+0x39)) and returns 0 cleanly
         * while drawables are still streaming, then applies immediately once resident! */
        uint8_t ok = ((fn_outfit_apply_ped_t)VA_OUTFIT_APPLY_PED)(
            ped_ptr, desc_lo, desc_hi, 1U, 0, 0ULL, 0ULL,
            0ULL, 0ULL, 0ULL, 0ULL, 0ULL, 0ULL, 0ULL, 0ULL);
        if (ok != 0U) {
            g_st.outfit_pending = false;
        }
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
}

static void tick_active_features(SnipersInGameEnv *env) {
    if (g_st.enabled[FEAT_GOD_MODE])          apply_god(true);
    if (g_st.enabled[FEAT_UNLIMITED_AMMO])    apply_ammo(true);
    if (g_st.enabled[FEAT_UNLIMITED_STAMINA]) apply_stamina(true);
    if (g_st.enabled[FEAT_UNLIMITED_FOCUS])   apply_focus(true);
    if (g_st.enabled[FEAT_SEATBELT])          apply_seatbelt(true);
    tick_carry_every_gun();
    tick_outfit_apply();
    tick_vehicle_protection();
    tick_skip_crashout();
    tick_pin_relationship();
    tick_pin_reputation();
    tick_tp_waypoint(env);
    tick_force_hud();
    tick_reveal_map(env);
    tick_wanted_clear();
    tick_leonida_features();
}

/* ---- GPU Overlay (T# + 80-byte sprite push right before _DAT_0eab6fe8 flip) ---- */
static void put_u16(uint8_t *p, size_t off, uint16_t v) { mcpy(p + off, &v, 2); }
static void put_u32(uint8_t *p, size_t off, uint32_t v) { mcpy(p + off, &v, 4); }
static void put_u64(uint8_t *p, size_t off, uint64_t v) { mcpy(p + off, &v, 8); }
static void put_f32(uint8_t *p, size_t off, float v)    { mcpy(p + off, &v, 4); }

static void build_tsharp(const uint32_t tmpl[8], uint64_t va, uint32_t w, uint32_t h, uint32_t out[8]) {
    uint32_t wm1 = w - 1U, hm1 = h - 1U;
    out[0] = (uint32_t)(va >> 8);
    out[1] = (uint32_t)((va >> 40) & 0xFFU) | (56U << 20) | ((wm1 & 3U) << 30);
    out[2] = ((wm1 >> 2) & 0xFFFU) | ((hm1 & 0x3FFFU) << 14) | (tmpl[2] & 0x80000000U);
    out[3] = 0xFACU | (9U << 28);
    out[4] = 0;
    out[5] = tmpl[5] & 0xFFFFFF00U;
    out[6] = 0;
    out[7] = 0;
}

static void patch_texture(uint8_t obj[0x80], uint64_t self, uint64_t pixels, uint64_t tsharp, uint32_t w, uint32_t h) {
    uint32_t bytes = w * h * 4U;
    put_u32(obj, 0x08, bytes / 4U);
    put_u16(obj, 0x0C, 4U);
    put_u64(obj, 0x18, pixels);
    put_u64(obj, 0x28, self + 0x60ULL);
    put_u16(obj, 0x38, (uint16_t)w);
    put_u16(obj, 0x3A, (uint16_t)h);
    put_u16(obj, 0x3C, 1U);
    obj[0x3E] = 1;
    obj[0x3F] = 28; /* DXGI R8G8B8A8_UNORM */
    obj[0x43] &= 0x7FU;
    put_u32(obj, 0x54, bytes);
    put_u64(obj, 0x68, self);
    put_u64(obj, 0x78, tsharp);
}

static bool gpu_init(SnipersInGameEnv *env) {
    if (env->gpu_ready) return true;
    if (!env->gpu_mem) {
        static const uint64_t sizes[2] = { GPU_BLOCK_BYTES_2, GPU_BLOCK_BYTES_1 };
        static const int32_t mtypes[3] = { 0, 3, 10 };
        for (int si = 0; si < 2 && !env->gpu_mem; si++) {
            uint64_t sz = sizes[si];
            if (env->fn_alloc_direct_mem && env->fn_map_direct_mem) {
                for (int ti = 0; ti < 3 && !env->gpu_mem; ti++) {
                    int64_t phys = 0;
                    int32_t rc = ((fn_alloc_dm_t)env->fn_alloc_direct_mem)(sz, 0x10000ULL, mtypes[ti], &phys);
                    env->gpu_init_rc = rc;
                    if (rc == 0) {
                        void *va = NULL;
                        rc = ((fn_map_dm_t)env->fn_map_direct_mem)(&va, sz, 0x13, 0, phys, 0x10000ULL);
                        env->gpu_init_rc = rc;
                        if (rc == 0 && va) {
                            env->gpu_mem = (uint64_t)va;
                            env->gpu_mem_size = sz;
                        }
                    }
                }
            }
            if (!env->gpu_mem && env->fn_map_flexible_mem) {
                void *va = NULL;
                int32_t rc = ((fn_map_flex_t)env->fn_map_flexible_mem)(&va, sz, 0x13, 0);
                env->gpu_init_rc = rc;
                if (rc == 0 && va) {
                    env->gpu_mem = (uint64_t)va;
                    env->gpu_mem_size = sz;
                }
            }
        }
        if (!env->gpu_mem) return false;
    }

    uint8_t tmpl_bytes[0x80];
    uint32_t tw[8];
    uint64_t tmpl = 0, tmpl_t = 0;
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    tmpl = ((fn_txd_lookup_t)VA_TXD_LOOKUP)(TEMPLATE_TXD_HASH, TEMPLATE_NAME_HASH);
    if (tmpl) {
        mcpy(tmpl_bytes, (const void *)tmpl, sizeof(tmpl_bytes));
        mcpy(&tmpl_t, tmpl_bytes + 0x78, 8);
        if (tmpl_t) mcpy(tw, (const void *)tmpl_t, sizeof(tw));
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);

    if (!tmpl || !tmpl_t) return false;

    bool has_two = (env->gpu_mem_size >= GPU_BLOCK_BYTES_2);
    for (int i = 0; i < 2; i++) {
        uint64_t tsharp = env->gpu_mem + 0x100ULL * (uint64_t)i;
        uint64_t obj    = env->gpu_mem + 0x400ULL + 0x80ULL * (uint64_t)i;
        uint64_t px     = env->gpu_mem + GPU_HEADER_BYTES + (has_two ? TEX_BYTES * (uint64_t)i : 0ULL);
        uint32_t t[8];
        build_tsharp(tw, px, TEX_W, TEX_H, t);
        mcpy((void *)tsharp, t, sizeof(t));
        mcpy((void *)obj, tmpl_bytes, 0x80);
        patch_texture((uint8_t *)obj, obj, px, tsharp, TEX_W, TEX_H);
        g_st.obj[i] = obj;
        g_st.pixels[i] = px;
    }
    __asm__ volatile("mfence" ::: "memory");
    env->gpu_ready = 1;
    g_st.cur_buf = 0;
    g_st.dirty = true;
    return true;
}

/* ---- Software 2D rasterizer into RGBA8 linear texture (512x500 panel inside 512x512) ---- */
#define PANEL_W 512
#define PANEL_H 500

static void blend_px(uint8_t *buf, int x, int y, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    if (x < 0 || y < 0 || x >= PANEL_W || y >= PANEL_H || a == 0) return;
    uint8_t *p = buf + ((size_t)y * TEX_W + (size_t)x) * 4U;
    if (a == 255) {
        p[0] = r; p[1] = g; p[2] = b; p[3] = 255;
        return;
    }
    uint32_t inv = 255U - a;
    p[0] = (uint8_t)((r * a + p[0] * inv) / 255U);
    p[1] = (uint8_t)((g * a + p[1] * inv) / 255U);
    p[2] = (uint8_t)((b * a + p[2] * inv) / 255U);
    uint32_t oa = a + (p[3] * inv) / 255U;
    p[3] = (uint8_t)(oa > 255U ? 255U : oa);
}

static void fill_rect(uint8_t *buf, int x, int y, int w, int h, uint32_t rgba) {
    uint8_t r = (uint8_t)(rgba >> 24), g = (uint8_t)(rgba >> 16), b = (uint8_t)(rgba >> 8), a = (uint8_t)rgba;
    int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y;
    int x1 = (x + w) > PANEL_W ? PANEL_W : (x + w);
    int y1 = (y + h) > PANEL_H ? PANEL_H : (y + h);
    for (int py = y0; py < y1; py++)
        for (int px = x0; px < x1; px++)
            blend_px(buf, px, py, r, g, b, a);
}

static int scale_round(int v, int pct) {
    int num = v * pct;
    return (num >= 0) ? ((num + 50) / 100) : ((num - 50) / 100);
}

static void draw_text(uint8_t *buf, int x, int y, const char *s, bool bold, int scale_pct, uint32_t rgba) {
    const BakedGlyph *glyphs = bold ? kBoldGlyphs : kRegularGlyphs;
    const char *pixels = bold ? kBoldPixels : kRegularPixels;
    uint8_t r = (uint8_t)(rgba >> 24), g = (uint8_t)(rgba >> 16), b = (uint8_t)(rgba >> 8), a = (uint8_t)rgba;
    int pen_x16 = x * 16;
    for (int i = 0; s[i]; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c < 32 || c > 126) c = '?';
        const BakedGlyph *gl = &glyphs[c - 32];
        int gx0 = ((pen_x16 + 8) / 16) + scale_round(gl->xoff, scale_pct);
        int gy0 = y + scale_round(gl->yoff, scale_pct);
        int gy1 = y + scale_round(gl->yoff + (int)gl->h, scale_pct);
        int dw = scale_round((int)gl->w, scale_pct);
        int dh = gy1 - gy0;
        if (dw > 0 && dh > 0) {
            for (int dy = 0; dy < dh; dy++) {
                int sy = (dy * gl->h) / dh;
                for (int dx = 0; dx < dw; dx++) {
                    int sx = (dx * gl->w) / dw;
                    char hc = pixels[gl->offset + (uint32_t)sy * gl->w + (uint32_t)sx];
                    int cov = (hc <= '9') ? (hc - '0') : (hc - 'a' + 10);
                    if (cov > 0) {
                        uint8_t aa = (uint8_t)((cov * a) / 15);
                        blend_px(buf, gx0 + dx, gy0 + dy, r, g, b, aa);
                    }
                }
            }
        }
        pen_x16 += (gl->advance * scale_pct + 50) / 100;
    }
}

static int measure_text(const char *s, bool bold, int scale_pct) {
    const BakedGlyph *glyphs = bold ? kBoldGlyphs : kRegularGlyphs;
    int pen_x16 = 0;
    for (int i = 0; s[i]; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c < 32 || c > 126) c = '?';
        pen_x16 += (glyphs[c - 32].advance * scale_pct + 50) / 100;
    }
    return (pen_x16 + 8) / 16;
}

static void draw_text_centered(uint8_t *buf, int y, const char *s, bool bold, int scale_pct, uint32_t rgba) {
    int w = measure_text(s, bold, scale_pct);
    int x = (PANEL_W - w) / 2;
    if (x < 4) x = 4;
    draw_text(buf, x, y, s, bold, scale_pct, rgba);
}

static int page_item_indices(int page, int out[16]) {
    int n = 0;
    for (int i = 0; i < FEAT_COUNT; i++)
        if (g_feats[i].page == page) out[n++] = i;
    return n;
}

static void fill_grad_h(uint8_t *buf, int x, int y, int w, int h,
                        uint8_t r0, uint8_t g0, uint8_t b0,
                        uint8_t r1, uint8_t g1, uint8_t b1, uint8_t a) {
    if (w <= 0 || h <= 0) return;
    for (int py = y; py < y + h && py < PANEL_H; py++) {
        if (py < 0) continue;
        for (int px = x; px < x + w && px < PANEL_W; px++) {
            if (px < 0) continue;
            int t = ((px - x) * 255) / (w > 1 ? w - 1 : 1);
            int vt = ((py - y) * 60) / (h > 1 ? h - 1 : 1);
            int r = r0 + ((r1 - r0) * t) / 255 - vt / 2;
            int g = g0 + ((g1 - g0) * t) / 255 - vt / 3;
            int b = b0 + ((b1 - b0) * t) / 255 + vt / 3;
            if (r < 0) r = 0; if (r > 255) r = 255;
            if (g < 0) g = 0; if (g > 255) g = 255;
            if (b < 0) b = 0; if (b > 255) b = 255;
            blend_px(buf, px, py, (uint8_t)r, (uint8_t)g, (uint8_t)b, a);
        }
    }
}

static void draw_gta_checkbox(uint8_t *buf, int x, int y, bool on, bool sel) {
    uint32_t border = sel ? 0x11151EFFU : 0xE2E8F0FFU;
    uint32_t fill   = on ? (sel ? 0xE11D74FFU : 0xFF2E93FFU) : (sel ? 0xD8DEE9FFU : 0x141822CCU);
    fill_rect(buf, x, y, 22, 22, border);
    fill_rect(buf, x + 2, y + 2, 18, 18, fill);
    if (on) {
        /* Crisp checkmark inside box */
        for (int i = 0; i < 4; i++) {
            fill_rect(buf, x + 5 + i, y + 11 + i, 2, 2, 0xFFFFFFFFU);
        }
        for (int i = 0; i < 7; i++) {
            fill_rect(buf, x + 8 + i, y + 14 - i, 2, 2, 0xFFFFFFFFU);
        }
    }
}

static void raster_menu(SnipersInGameEnv *env) {
    int next = g_st.cur_buf ^ 1;
    uint8_t *px = (uint8_t *)g_st.pixels[next];
    for (int y = 0; y < PANEL_H; y++) mset(px + (size_t)y * TEX_W * 4U, 0, PANEL_W * 4U);

    int idxs[32];
    int count = page_item_indices(g_st.page, idxs);
    if (g_st.row >= count) g_st.row = count > 0 ? count - 1 : 0;

    /* 1. CAMINOS Sleek Centered Header Banner (y = 0..72) */
    fill_grad_h(px, 0, 0, PANEL_W, 72, 0x12, 0x16, 0x2B, 0x7A, 0x1C, 0x68, 0xF6);
    fill_rect(px, 0, 0, PANEL_W, 3, 0xFF2E93FFU);
    fill_rect(px, 0, 70, PANEL_W, 2, 0xFF70B8FFU);
    /* Centered bold title with crisp drop shadow */
    int title_w = measure_text("CAMINOS", true, 104);
    int title_x = (PANEL_W - title_w) / 2;
    draw_text(px, title_x + 2, 10, "CAMINOS", true, 104, 0x05070BCCU);
    draw_text(px, title_x,     8,  "CAMINOS", true, 104, 0xFFFFFFFFU);
    /* Subtle centered accent underline + author credit */
    fill_rect(px, (PANEL_W - 140) / 2, 41, 140, 2, 0xFF2E93CC);
    draw_text_centered(px, 47, "By: GronnedWaffel", false, 52, 0xF8D7EAFFU);

    /* 2. Category Tabs Bar (y = 72..106) — 7 tabs cleanly spaced across PANEL_W */
    fill_rect(px, 0, 72, PANEL_W, 34, 0x05070BF2U);
    fill_rect(px, 0, 104, PANEL_W, 2, 0xFF2E93FFU);
    static const char kTabNames[NUM_PAGES][10] = { "PLAYER", "WEAPONS", "WEP EDIT", "VEHICLE", "WORLD", "STORY", "OUTFITS" };
    static const int  kTabWidths[NUM_PAGES]    = { 68, 76, 76, 70, 62, 60, 72 };
    int tx = 6;
    for (int p = 0; p < NUM_PAGES; p++) {
        int tw = kTabWidths[p];
        if (p == g_st.page) {
            fill_rect(px, tx, 76, tw, 24, 0xFF2E93FFU);
            draw_text(px, tx + 5, 81, kTabNames[p], true, 44, 0xFFFFFFFFU);
        } else {
            draw_text(px, tx + 5, 81, kTabNames[p], false, 44, 0x94A3B8FFU);
        }
        tx += tw + 3;
    }

    /* 3. GTA Interaction Subheader Strip (y = 106..132): active category + "cur / total" */
    fill_rect(px, 0, 106, PANEL_W, 26, 0x080B12EBU);
    int ry = 132;
    int row_h = 40;
    if (g_st.page == 1 && g_st.gun_pick_open) {
        /* Pick-a-Gun 111-Weapon Browser (official Rockstar GXT2 names) */
        draw_text(px, 16, 111, "WEAPONS - PICK A GUN", true, 50, 0xFF70B8FFU);
        int tot = 111;
        int vis = 7;
        row_h = 36;
        if (g_st.gun_pick_sel < 0) g_st.gun_pick_sel = 0;
        if (g_st.gun_pick_sel >= tot) g_st.gun_pick_sel = tot - 1;
        if (g_st.gun_pick_sel < g_st.gun_pick_scroll) g_st.gun_pick_scroll = g_st.gun_pick_sel;
        if (g_st.gun_pick_sel >= g_st.gun_pick_scroll + vis) g_st.gun_pick_scroll = g_st.gun_pick_sel - vis + 1;
        if (g_st.gun_pick_scroll < 0) g_st.gun_pick_scroll = 0;
        if (g_st.gun_pick_scroll > tot - vis) g_st.gun_pick_scroll = tot - vis;

        char ctr[20]; int cp = 0;
        int cur_n = g_st.gun_pick_sel + 1;
        if (cur_n >= 100) ctr[cp++] = (char)('0' + ((cur_n / 100) % 10));
        if (cur_n >= 10)  ctr[cp++] = (char)('0' + ((cur_n / 10) % 10));
        ctr[cp++] = (char)('0' + (cur_n % 10));
        ctr[cp++] = ' '; ctr[cp++] = '/'; ctr[cp++] = ' ';
        ctr[cp++] = '1'; ctr[cp++] = '1'; ctr[cp++] = '1'; ctr[cp] = '\0';
        draw_text(px, PANEL_W - measure_text(ctr, true, 50) - 14, 111, ctr, true, 50, 0xFFFFFFFFU);

        for (int i = 0; i < vis && (g_st.gun_pick_scroll + i) < tot; i++) {
            int idx = g_st.gun_pick_scroll + i;
            bool sel = (idx == g_st.gun_pick_sel);
            if (sel) {
                fill_rect(px, 0, ry, PANEL_W, row_h, 0xF4F6FAFFU);
                fill_rect(px, 0, ry, 5, row_h, 0xFF2E93FFU);
            } else {
                fill_rect(px, 0, ry, PANEL_W, row_h, (i & 1) ? 0x090C12D6U : 0x06080DD6U);
            }
            uint32_t wh = g_wep_fams[idx].hash;
            const char *nm = wep_gxt2_name(wh);
            char line[36];
            if (nm) {
                scpy(line, nm, sizeof(line));
            } else {
                scpy(line, "Weapon #", sizeof(line));
                int lp = 8;
                int d = idx + 1;
                if (d >= 100) line[lp++] = (char)('0' + ((d / 100) % 10));
                if (d >= 10)  line[lp++] = (char)('0' + ((d / 10) % 10));
                line[lp++] = (char)('0' + (d % 10));
                line[lp] = '\0';
            }
            draw_text(px, 18, ry + 8, line, sel, 58, sel ? 0x0A0D14FFU : 0xF1F5F9FFU);
            draw_text(px, PANEL_W - 36, ry + 8, ">>", true, 56, sel ? 0xE11D74FFU : 0xFF5CA8FFU);
            ry += row_h;
        }
    } else if (g_st.page == PAGE_WEP_EDIT) {
        int vis = 7;
        row_h = 36;
        if (!g_st.wed_valid) {
            draw_text(px, 16, 111, "GUN STORE - NO FIREARM HELD", true, 50, 0xFF70B8FFU);
            fill_rect(px, 0, ry, PANEL_W, row_h, 0x06080DD6U);
            draw_text(px, 18, ry + 9, "Draw any firearm & press X to scan", false, 56, 0xE2E8F0FFU);
            ry += row_h;
        } else if (g_st.wed_level == 0) {
            /* Level 0: Slot list (+ Max All Attachments & Reset To Stock at top) */
            char sub[44];
            scpy(sub, "GUN STORE - ", sizeof(sub));
            int sl = 0; while (sub[sl]) sl++;
            for (int k = 0; g_st.wed_wep_name[k] && sl < 40; k++) sub[sl++] = g_st.wed_wep_name[k];
            sub[sl] = '\0';
            draw_text(px, 16, 111, sub, true, 48, 0xFF70B8FFU);

            int tot = g_st.wed_slot_count + 2;
            if (g_st.wed_slot_sel >= tot) g_st.wed_slot_sel = tot - 1;
            if (g_st.wed_slot_sel < 0) g_st.wed_slot_sel = 0;
            if (g_st.wed_slot_sel < g_st.wed_slot_scroll) g_st.wed_slot_scroll = g_st.wed_slot_sel;
            if (g_st.wed_slot_sel >= g_st.wed_slot_scroll + vis) g_st.wed_slot_scroll = g_st.wed_slot_sel - vis + 1;
            if (g_st.wed_slot_scroll < 0) g_st.wed_slot_scroll = 0;
            int max_sc = tot - vis;
            if (max_sc < 0) max_sc = 0;
            if (g_st.wed_slot_scroll > max_sc) g_st.wed_slot_scroll = max_sc;

            char ctr[20]; int cp = 0;
            int cur_n = g_st.wed_slot_sel + 1;
            if (cur_n >= 10) ctr[cp++] = (char)('0' + ((cur_n / 10) % 10));
            ctr[cp++] = (char)('0' + (cur_n % 10));
            ctr[cp++] = ' '; ctr[cp++] = '/'; ctr[cp++] = ' ';
            if (tot >= 10) ctr[cp++] = (char)('0' + ((tot / 10) % 10));
            ctr[cp++] = (char)('0' + (tot % 10));
            ctr[cp] = '\0';
            draw_text(px, PANEL_W - measure_text(ctr, true, 50) - 14, 111, ctr, true, 50, 0xFFFFFFFFU);

            for (int i = 0; i < vis && (g_st.wed_slot_scroll + i) < tot; i++) {
                int idx = g_st.wed_slot_scroll + i;
                bool sel = (idx == g_st.wed_slot_sel);
                if (sel) {
                    fill_rect(px, 0, ry, PANEL_W, row_h, 0xF4F6FAFFU);
                    fill_rect(px, 0, ry, 5, row_h, 0xFF2E93FFU);
                } else {
                    fill_rect(px, 0, ry, PANEL_W, row_h, (i & 1) ? 0x090C12D6U : 0x06080DD6U);
                }
                uint32_t fg = sel ? 0x0A0D14FFU : 0xF1F5F9FFU;
                if (idx == 0) {
                    draw_text(px, 18, ry + 8, "Max All Attachments", sel, 60, sel ? 0x0A0D14FFU : 0x7DD3FCFFU);
                    draw_text(px, PANEL_W - 36, ry + 8, ">>", true, 56, sel ? 0xE11D74FFU : 0xFF5CA8FFU);
                } else if (idx == 1) {
                    draw_text(px, 18, ry + 8, "Reset To Stock", sel, 60, sel ? 0x0A0D14FFU : 0xFDA4AFFFU);
                    draw_text(px, PANEL_W - 36, ry + 8, ">>", true, 56, sel ? 0xE11D74FFU : 0xFF5CA8FFU);
                } else {
                    int sidx = idx - 2;
                    draw_text(px, 18, ry + 8, g_st.wed_slot_names[sidx], sel, 60, fg);
                    char badge[16]; int bp = 0;
                    uint16_t nc = g_st.wed_slot_ncands[sidx];
                    badge[bp++] = '(';
                    if (nc >= 10) badge[bp++] = (char)('0' + ((nc / 10) % 10));
                    badge[bp++] = (char)('0' + (nc % 10));
                    badge[bp++] = ')'; badge[bp++] = ' '; badge[bp++] = '>'; badge[bp++] = '>';
                    badge[bp] = '\0';
                    draw_text(px, PANEL_W - measure_text(badge, true, 50) - 14, ry + 9,
                              badge, true, 50, sel ? 0xE11D74FFU : 0xFF5CA8FFU);
                }
                ry += row_h;
            }
        } else {
            /* Level 1: Individual Attachment / Finish Picker for selected slot */
            int sidx = g_st.wed_open_slot;
            char sub[44];
            scpy(sub, g_st.wed_slot_names[sidx], sizeof(sub));
            int sl = 0; while (sub[sl]) sl++;
            const char *sfx = " - PICK PART";
            for (int k = 0; sfx[k] && sl < 40; k++) sub[sl++] = sfx[k];
            sub[sl] = '\0';
            draw_text(px, 16, 111, sub, true, 48, 0xFF70B8FFU);

            bool allow_remove = (g_st.wed_slot_cosm[sidx] == 0U);
            int tot = g_st.wed_part_count + (allow_remove ? 1 : 0);
            if (g_st.wed_part_sel >= tot) g_st.wed_part_sel = tot > 0 ? tot - 1 : 0;
            if (g_st.wed_part_sel < 0) g_st.wed_part_sel = 0;
            if (g_st.wed_part_sel < g_st.wed_part_scroll) g_st.wed_part_scroll = g_st.wed_part_sel;
            if (g_st.wed_part_sel >= g_st.wed_part_scroll + vis) g_st.wed_part_scroll = g_st.wed_part_sel - vis + 1;
            if (g_st.wed_part_scroll < 0) g_st.wed_part_scroll = 0;
            int max_sc = tot - vis;
            if (max_sc < 0) max_sc = 0;
            if (g_st.wed_part_scroll > max_sc) g_st.wed_part_scroll = max_sc;

            char ctr[20]; int cp = 0;
            int cur_n = tot > 0 ? (g_st.wed_part_sel + 1) : 0;
            if (cur_n >= 10) ctr[cp++] = (char)('0' + ((cur_n / 10) % 10));
            ctr[cp++] = (char)('0' + (cur_n % 10));
            ctr[cp++] = ' '; ctr[cp++] = '/'; ctr[cp++] = ' ';
            if (tot >= 10) ctr[cp++] = (char)('0' + ((tot / 10) % 10));
            ctr[cp++] = (char)('0' + (tot % 10));
            ctr[cp] = '\0';
            draw_text(px, PANEL_W - measure_text(ctr, true, 50) - 14, 111, ctr, true, 50, 0xFFFFFFFFU);

            for (int i = 0; i < vis && (g_st.wed_part_scroll + i) < tot; i++) {
                int idx = g_st.wed_part_scroll + i;
                bool sel = (idx == g_st.wed_part_sel);
                if (sel) {
                    fill_rect(px, 0, ry, PANEL_W, row_h, 0xF4F6FAFFU);
                    fill_rect(px, 0, ry, 5, row_h, 0xFF2E93FFU);
                } else {
                    fill_rect(px, 0, ry, PANEL_W, row_h, (i & 1) ? 0x090C12D6U : 0x06080DD6U);
                }
                uint32_t fg = sel ? 0x0A0D14FFU : 0xF1F5F9FFU;
                if (allow_remove && idx == 0) {
                    draw_text(px, 18, ry + 8, "None / Remove", sel, 60, sel ? 0x0A0D14FFU : 0xFDA4AFFFU);
                    if (!g_st.wed_part_has_cur) {
                        draw_text(px, PANEL_W - 84, ry + 9, "ACTIVE", true, 50, sel ? 0xE11D74FFU : 0x38BDF8FFU);
                    }
                } else {
                    int pidx = allow_remove ? (idx - 1) : idx;
                    bool eq = g_st.wed_part_has_cur && (g_st.wed_part_hashes[pidx] == g_st.wed_part_cur_hash);
                    draw_text(px, 18, ry + 8, g_st.wed_part_names[pidx], sel, 58, fg);
                    if (eq) {
                        draw_text(px, PANEL_W - 84, ry + 9, "ACTIVE", true, 50, sel ? 0xE11D74FFU : 0x38BDF8FFU);
                    } else {
                        draw_text(px, PANEL_W - 36, ry + 8, ">>", true, 56, sel ? 0xE11D74FFU : 0xFF5CA8FFU);
                    }
                }
                ry += row_h;
            }
        }
    } else if (g_st.page == PAGE_OUTFITS) {
        const char *sub = (g_st.outfit_char_hash == 0xD058819FU) ? "OUTFITS - LUCIA" : "OUTFITS - JASON";
        draw_text(px, 16, 111, sub, true, 50, 0xFF70B8FFU);
        char ctr[20];
        int cp = 0;
        uint32_t cur_n = (g_st.outfit_total > 0U) ? (uint32_t)(g_st.outfit_sel + 1) : 0U;
        char tmp[12]; int tn = 0;
        do { tmp[tn++] = (char)('0' + (cur_n % 10U)); cur_n /= 10U; } while (cur_n > 0U);
        while (tn > 0) ctr[cp++] = tmp[--tn];
        ctr[cp++] = ' '; ctr[cp++] = '/'; ctr[cp++] = ' ';
        uint32_t tot_n = g_st.outfit_total;
        tn = 0;
        do { tmp[tn++] = (char)('0' + (tot_n % 10U)); tot_n /= 10U; } while (tot_n > 0U);
        while (tn > 0) ctr[cp++] = tmp[--tn];
        ctr[cp] = '\0';
        int cw = measure_text(ctr, true, 50);
        draw_text(px, PANEL_W - cw - 14, 111, ctr, true, 50, 0xFFFFFFFFU);

        /* Scrollable 7-row outfit browser */
        int vis = 7;
        row_h = 36;
        if (g_st.outfit_total == 0U) {
            fill_rect(px, 0, ry, PANEL_W, row_h, 0x06080DD6U);
            draw_text(px, 18, ry + 9, "No outfits found for active ped", false, 58, 0x94A3B8FFU);
            ry += row_h;
        } else {
            if (g_st.outfit_sel < g_st.outfit_scroll) g_st.outfit_scroll = g_st.outfit_sel;
            if (g_st.outfit_sel >= g_st.outfit_scroll + vis) g_st.outfit_scroll = g_st.outfit_sel - vis + 1;
            if (g_st.outfit_scroll < 0) g_st.outfit_scroll = 0;
            int max_sc = (int)g_st.outfit_total - vis;
            if (max_sc < 0) max_sc = 0;
            if (g_st.outfit_scroll > max_sc) g_st.outfit_scroll = max_sc;

            static const char kHex[16] = "0123456789ABCDEF";
            for (int i = 0; i < vis && (g_st.outfit_scroll + i) < (int)g_st.outfit_total; i++) {
                int idx = g_st.outfit_scroll + i;
                bool sel = (idx == g_st.outfit_sel);
                bool eq  = (idx == g_st.outfit_equipped_idx);
                if (sel) {
                    fill_rect(px, 0, ry, PANEL_W, row_h, 0xF4F6FAFFU);
                    fill_rect(px, 0, ry, 5, row_h, 0xFF2E93FFU);
                } else {
                    uint32_t bg = (i & 1) ? 0x090C12D6U : 0x06080DD6U;
                    fill_rect(px, 0, ry, PANEL_W, row_h, bg);
                }
                char line[40];
                uint32_t oh = g_st.outfit_hashes[idx];
                const char *real_nm = lookup_outfit_name(oh);
                if (real_nm) {
                    scpy(line, real_nm, sizeof(line));
                } else {
                    int lp = 0;
                    const char *opfx = "Outfit #";
                    while (opfx[lp]) { line[lp] = opfx[lp]; lp++; }
                    int d = idx + 1;
                    line[lp++] = (char)('0' + ((d / 100) % 10));
                    line[lp++] = (char)('0' + ((d / 10) % 10));
                    line[lp++] = (char)('0' + (d % 10));
                    line[lp++] = ' '; line[lp++] = ' '; line[lp++] = '[';
                    line[lp++] = '0'; line[lp++] = 'x';
                    for (int sh = 28; sh >= 0; sh -= 4) {
                        line[lp++] = kHex[(oh >> sh) & 0xFU];
                    }
                    line[lp++] = ']';
                    line[lp] = '\0';
                }
                uint32_t fg = sel ? 0x0A0D14FFU : 0xF1F5F9FFU;
                draw_text(px, 18, ry + 8, line, sel, 60, fg);
                if (eq) {
                    draw_text(px, PANEL_W - 84, ry + 9, "ACTIVE", true, 50, sel ? 0xE11D74FFU : 0x38BDF8FFU);
                } else {
                    draw_text(px, PANEL_W - 36, ry + 8, ">>", true, 56, sel ? 0xE11D74FFU : 0xFF5CA8FFU);
                }
                ry += row_h;
            }
        }
    } else {
        draw_text(px, 16, 111, g_pages[g_st.page], true, 50, 0xFF70B8FFU);
        char ctr[20];
        int cp = 0;
        int cur_n = count > 0 ? (g_st.row + 1) : 0;
        if (cur_n >= 10) ctr[cp++] = (char)('0' + ((cur_n / 10) % 10));
        ctr[cp++] = (char)('0' + (cur_n % 10));
        ctr[cp++] = ' '; ctr[cp++] = '/'; ctr[cp++] = ' ';
        if (count >= 10) ctr[cp++] = (char)('0' + ((count / 10) % 10));
        ctr[cp++] = (char)('0' + (count % 10));
        ctr[cp] = '\0';
        int cw = measure_text(ctr, true, 50);
        draw_text(px, PANEL_W - cw - 14, 111, ctr, true, 50, 0xFFFFFFFFU);

        /* 4. GTA-Style Seamless Scrollable Menu Rows (7 visible rows, solid white highlight bar!) */
        int vis = 7;
        row_h = 36;
        if (g_st.row < g_st.row_scroll) g_st.row_scroll = g_st.row;
        if (g_st.row >= g_st.row_scroll + vis) g_st.row_scroll = g_st.row - vis + 1;
        if (g_st.row_scroll < 0) g_st.row_scroll = 0;
        int max_sc = count - vis;
        if (max_sc < 0) max_sc = 0;
        if (g_st.row_scroll > max_sc) g_st.row_scroll = max_sc;

        for (int i = 0; i < vis && (g_st.row_scroll + i) < count; i++) {
            int r = g_st.row_scroll + i;
            int fid = idxs[r];
            bool sel = (r == g_st.row);
            if (sel) {
                fill_rect(px, 0, ry, PANEL_W, row_h, 0xF4F6FAFFU);
                fill_rect(px, 0, ry, 5, row_h, 0xFF2E93FFU);
            } else {
                uint32_t bg = (i & 1) ? 0x090C12D6U : 0x06080DD6U;
                fill_rect(px, 0, ry, PANEL_W, row_h, bg);
            }

            uint32_t fg;
            if (!g_feats[fid].ready) {
                fg = sel ? 0x64748BFFU : 0x5A657AFFU;
            } else {
                fg = sel ? 0x0A0D14FFU : 0xF1F5F9FFU;
            }
            draw_text(px, 18, ry + 8, g_feats[fid].label, sel, 62, fg);

            /* Right-side GTA widget */
            if (!g_feats[fid].ready) {
                draw_text(px, PANEL_W - 72, ry + 10, "SOON", false, 50, sel ? 0x64748BFFU : 0x5A657AFFU);
            } else if (fid == FEAT_SET_WANTED_STARS) {
                static const char kStarLabels[6][8] = { "0*", "1*", "2*", "3*", "4*", "5*" };
                int s = (g_st.wanted_target_stars >= 0 && g_st.wanted_target_stars < 6) ? g_st.wanted_target_stars : 0;
                uint32_t c = (s > 0) ? (sel ? 0xE11D74FFU : 0xFF70B8FFU) : (sel ? 0x475569FFU : 0x94A3B8FFU);
                draw_text(px, PANEL_W - 46, ry + 9, kStarLabels[s], s > 0, 54, c);
            } else if (fid == FEAT_SLOW_MOTION) {
                static const char kSlowLabels[4][8] = { "OFF", "0.6x", "0.35x", "0.15x" };
                int m = g_st.slowmo_mode & 3;
                uint32_t c = (m > 0) ? (sel ? 0xE11D74FFU : 0xFF70B8FFU) : (sel ? 0x475569FFU : 0x94A3B8FFU);
                draw_text(px, PANEL_W - 74, ry + 9, kSlowLabels[m], m > 0, 54, c);
            } else if (fid == FEAT_TIME_OF_DAY) {
                static const char kTimeLabels[8][8] = { "06:00", "09:00", "12:00", "15:00", "18:00", "21:00", "00:00", "03:00" };
                int t = g_st.time_idx & 7;
                draw_text(px, PANEL_W - 76, ry + 9, kTimeLabels[t], true, 54, sel ? 0xE11D74FFU : 0xFF70B8FFU);
            } else if (fid == FEAT_WEATHER) {
                static const char kWeathLabels[9][10] = { "SUNNY", "CLEAR", "CLOUDS", "OVERCAST", "RAIN", "THUNDER", "STORM", "HURRICN", "SANDSTM" };
                int w = (g_st.weather_idx >= 0 && g_st.weather_idx < 9) ? g_st.weather_idx : 0;
                draw_text(px, PANEL_W - 96, ry + 9, kWeathLabels[w], true, 50, sel ? 0xE11D74FFU : 0xFF70B8FFU);
            } else if (fid == FEAT_PIN_RELATIONSHIP) {
                static const char kRelLabels[7][10] = { "OFF", "CURR", "100%", "75%", "50%", "25%", "0%" };
                int m = (g_st.rel_mode >= 0 && g_st.rel_mode < 7) ? g_st.rel_mode : 0;
                uint32_t c = (m > 0) ? (sel ? 0xE11D74FFU : 0xFF70B8FFU) : (sel ? 0x475569FFU : 0x94A3B8FFU);
                draw_text(px, PANEL_W - 74, ry + 9, kRelLabels[m], m > 0, 54, c);
            } else if (fid == FEAT_PIN_REPUTATION) {
                static const char kRepLabels[7][10] = { "OFF", "CURR", "PRO", "COOL", "NEUT", "BOLD", "RECK" };
                int m = (g_st.rep_mode >= 0 && g_st.rep_mode < 7) ? g_st.rep_mode : 0;
                uint32_t c = (m > 0) ? (sel ? 0xE11D74FFU : 0xFF70B8FFU) : (sel ? 0x475569FFU : 0x94A3B8FFU);
                draw_text(px, PANEL_W - 74, ry + 9, kRepLabels[m], m > 0, 54, c);
            } else if (g_feats[fid].is_toggle) {
                draw_gta_checkbox(px, PANEL_W - 40, ry + 7, g_st.enabled[fid], sel);
            } else {
                draw_text(px, PANEL_W - 36, ry + 7, ">>", true, 60, sel ? 0xE11D74FFU : 0xFF5CA8FFU);
            }
            ry += row_h;
        }
    }

    /* 5. GTA Description / Live Feedback Box */
    int desc_y = (ry + 6 < PANEL_H - 96) ? (ry + 6) : (PANEL_H - 96);
    fill_rect(px, 0, desc_y, PANEL_W, 64, 0x06080DE8U);
    fill_rect(px, 0, desc_y, PANEL_W, 2, (g_st.toast_frames > 0 && g_st.toast[0]) ? 0x38BDF8FFU : 0xFF2E93FFU);
    if (g_st.page == 1 && g_st.gun_pick_open) {
        if (g_st.toast_frames > 0 && g_st.toast[0]) {
            draw_text(px, 16, desc_y + 11, g_st.toast, true, 54, 0x7DD3FCFFU);
        } else {
            draw_text(px, 16, desc_y + 13, "Press X to spawn & equip selected weapon", false, 52, 0xE2E8F0FFU);
        }
        draw_text(px, 16, desc_y + 40, "UP/DN: Browse   L2/R2: Jump 10   X: Spawn   O: Back", false, 44, 0x8A96B0FFU);
    } else if (g_st.page == PAGE_WEP_EDIT) {
        if (g_st.toast_frames > 0 && g_st.toast[0]) {
            draw_text(px, 16, desc_y + 11, g_st.toast, true, 54, 0x7DD3FCFFU);
        } else if (!g_st.wed_valid) {
            draw_text(px, 16, desc_y + 13, "Hold any firearm in-hand & press X to scan", false, 52, 0xE2E8F0FFU);
        } else if (g_st.wed_level == 0) {
            draw_text(px, 16, desc_y + 13, "Pick any slot to customize attachments & finishes", false, 50, 0xE2E8F0FFU);
        } else {
            draw_text(px, 16, desc_y + 13, "Press X to install part on your held firearm", false, 50, 0xE2E8F0FFU);
        }
        draw_text(px, 16, desc_y + 40,
                  (g_st.wed_level == 1) ? "UP/DN: Browse   X: Equip   O: Back to Slots"
                                        : "LEFT/RIGHT: Tabs   UP/DN: Slots   X: Open   O: Close",
                  false, 44, 0x8A96B0FFU);
    } else if (g_st.page == PAGE_OUTFITS) {
        if (g_st.toast_frames > 0 && g_st.toast[0]) {
            draw_text(px, 16, desc_y + 11, g_st.toast, true, 54, 0x7DD3FCFFU);
        } else {
            draw_text(px, 16, desc_y + 13, "Press X to stream & equip selected outfit", false, 52, 0xE2E8F0FFU);
        }
        draw_text(px, 16, desc_y + 40, "UP/DN: Browse   L2/R2: Jump 10   X: Equip   O: Close", false, 44, 0x8A96B0FFU);
    } else if (g_st.toast_frames > 0 && g_st.toast[0]) {
        draw_text(px, 16, desc_y + 11, g_st.toast, true, 54, 0x7DD3FCFFU);
        if (count > 0) {
            draw_text(px, 16, desc_y + 38, g_feats[idxs[g_st.row]].desc, false, 48, 0x94A3B8FFU);
        }
    } else if (count > 0) {
        draw_text(px, 16, desc_y + 13, g_feats[idxs[g_st.row]].desc, false, 52, 0xE2E8F0FFU);
        draw_text(px, 16, desc_y + 40, "LEFT/RIGHT: Tabs   UP/DOWN: Nav   X: Select   O: Close", false, 46, 0x8A96B0FFU);
    }

    /* 6. Compact Footer Bar */
    int foot_y = desc_y + 66;
    if (foot_y + 24 <= PANEL_H) {
        fill_rect(px, 0, foot_y, PANEL_W, 24, 0x04060AE8U);
        draw_text(px, 16, foot_y + 4, "L1+R3 Toggle Menu", false, 46, 0x64748BFFU);
    }

    __asm__ volatile("mfence" ::: "memory");
    g_st.cur_buf = next;
    g_st.dirty = false;
    env->rasters++;
}

static void gpu_push_sprite(SnipersInGameEnv *env) {
    if (!env->gpu_ready) return;
    ((fn_lock_t)VA_NATIVE_LOCK_ACQUIRE)((void *)VA_NATIVE_LOCK);
    int32_t idx = *(volatile int32_t *)VA_GFX_LIST_INDEX;
    if (idx == 0 || idx == 1) {
        uint8_t *buf = (uint8_t *)(VA_GFX_LIST + (uint64_t)idx * GFX_BUFFER_STRIDE);
        uint32_t count = *(volatile uint32_t *)(buf + GFX_COUNT_OFFSET);
        if (count < GFX_MAX_ITEMS) {
            uint8_t *item = buf + (size_t)count * GFX_ITEM_BYTES;
            mset(item, 0, GFX_ITEM_BYTES);
            put_u64(item, 0,  g_st.obj[g_st.cur_buf]);
            put_u32(item, 8,  0xFFFFFFFFU);
            put_f32(item, 12, 0.03f);  /* x1 */
            put_f32(item, 16, 0.06f);  /* y1 */
            put_f32(item, 20, 0.30f);  /* x2 */
            put_f32(item, 24, 0.56f);  /* y2 */
            put_f32(item, 28, 0.0f);   /* rot */
            put_u32(item, 32, 0U);     /* render id 0 = screen */
            put_u32(item, 40, 2U);
            put_u32(item, 44, 0xFFFFFFFFU); /* white tint, full alpha */
            put_u32(item, 48, 0xFFFFFFFFU);
            put_u32(item, 52, GFX_ORDER_AFTER_HUD);
            put_u16(item, 56, 0x0104U);
            put_f32(item, 64, 0.0f);
            put_f32(item, 68, 0.0f);
            put_f32(item, 72, (float)PANEL_W / (float)TEX_W);
            put_f32(item, 76, (float)PANEL_H / (float)TEX_H);
            *(volatile uint32_t *)(buf + GFX_COUNT_OFFSET) = count + 1U;
            env->pushes++;
        }
    }
    ((fn_lock_t)VA_NATIVE_LOCK_RELEASE)((void *)VA_NATIVE_LOCK);
}

/* ---- Input & menu controller ---- */
static void activate_selected(SnipersInGameEnv *env) {
    int idxs[32];
    int count = page_item_indices(g_st.page, idxs);
    if (g_st.row < 0 || g_st.row >= count) return;
    int fid = idxs[g_st.row];
    if (!g_feats[fid].ready) {
        set_toast(env, "Feature coming in next update");
        return;
    }
    if (fid == FEAT_SET_WANTED_STARS) {
        g_st.wanted_target_stars = (g_st.wanted_target_stars + 1) % 6;
        action_set_wanted_stars(g_st.wanted_target_stars);
        static const char kStarToasts[6][32] = {
            "Wanted level cleared (0 stars)", "Wanted level set: 1 Star",
            "Wanted level set: 2 Stars",      "Wanted level set: 3 Stars",
            "Wanted level set: 4 Stars",      "Wanted level set: 5 Stars"
        };
        set_toast(env, kStarToasts[g_st.wanted_target_stars]);
        env->last_action_ok = 1;
        return;
    }
    if (fid == FEAT_SLOW_MOTION) {
        g_st.slowmo_mode = (g_st.slowmo_mode + 1) % 4;
        g_st.enabled[fid] = (g_st.slowmo_mode != 0);
        static const uint32_t kScales[4] = { 0x3F800000U, 0x3F19999AU, 0x3EB33333U, 0x3E19999AU };
        uint64_t targs[1] = { (uint64_t)kScales[g_st.slowmo_mode] };
        call_native(VA_NATIVE_SET_TIME_SCALE, targs, 1, NULL);
        static const char kSlowToasts[4][32] = {
            "Slow Motion: OFF (1.0x)", "Slow Motion: 0.6x",
            "Slow Motion: 0.35x",      "Slow Motion: 0.15x"
        };
        set_toast(env, kSlowToasts[g_st.slowmo_mode]);
        env->last_action_ok = 1;
        return;
    }
    if (fid == FEAT_TIME_OF_DAY) {
        g_st.time_idx = (g_st.time_idx + 1) & 7;
        apply_time_of_day(g_st.time_idx);
        static const char kTimeToasts[8][28] = {
            "Time set: 06:00 (Dawn)",     "Time set: 09:00 (Morning)",
            "Time set: 12:00 (Noon)",     "Time set: 15:00 (Afternoon)",
            "Time set: 18:00 (Evening)",  "Time set: 21:00 (Night)",
            "Time set: 00:00 (Midnight)", "Time set: 03:00 (Late Night)"
        };
        set_toast(env, kTimeToasts[g_st.time_idx]);
        env->last_action_ok = 1;
        return;
    }
    if (fid == FEAT_WEATHER) {
        g_st.weather_idx = (g_st.weather_idx + 1) % 9;
        apply_weather(g_st.weather_idx, g_st.enabled[FEAT_HOLD_WEATHER]);
        static const char kWeathToasts[9][28] = {
            "Weather: Sunny",        "Weather: Clear",
            "Weather: Clouds",       "Weather: Overcast",
            "Weather: Rain",         "Weather: Thunder",
            "Weather: Thunderstorm", "Weather: Hurricane",
            "Weather: Sandstorm"
        };
        set_toast(env, kWeathToasts[g_st.weather_idx]);
        env->last_action_ok = 1;
        return;
    }
    if (fid == FEAT_PIN_RELATIONSHIP) {
        g_st.rel_mode = (g_st.rel_mode + 1) % 7;
        g_st.enabled[fid] = (g_st.rel_mode != 0);
        if (g_st.rel_mode == 1) {
            uint64_t mgr = *(volatile uint64_t *)VA_REL_TEMP_MGR_PTR;
            g_st.rel_target = is_heap(mgr) ? *(volatile int32_t *)(mgr + 0x17CULL) : 50;
            set_toast(env, "Relationship pinned at current level");
        } else if (g_st.rel_mode == 2) { g_st.rel_target = 100; set_toast(env, "Relationship pinned at 100% (Max)"); }
        else if (g_st.rel_mode == 3)   { g_st.rel_target = 75;  set_toast(env, "Relationship pinned at 75%"); }
        else if (g_st.rel_mode == 4)   { g_st.rel_target = 50;  set_toast(env, "Relationship pinned at 50%"); }
        else if (g_st.rel_mode == 5)   { g_st.rel_target = 25;  set_toast(env, "Relationship pinned at 25%"); }
        else if (g_st.rel_mode == 6)   { g_st.rel_target = 0;   set_toast(env, "Relationship pinned at 0% (Min)"); }
        else { set_toast(env, "Relationship pin disabled"); }
        tick_pin_relationship();
        env->last_action_ok = 1;
        return;
    }
    if (fid == FEAT_PIN_REPUTATION) {
        g_st.rep_mode = (g_st.rep_mode + 1) % 7;
        g_st.enabled[fid] = (g_st.rep_mode != 0);
        if (g_st.rep_mode == 1) {
            uint64_t mgr = *(volatile uint64_t *)VA_REL_TEMP_MGR_PTR;
            float jv = 0.0f, lv = 0.0f;
            if (is_heap(mgr)) {
                uint64_t je = ((fn_temp_lookup_t)VA_TEMPERAMENT_LOOKUP)(0x2FE5AF54U);
                uint64_t le = ((fn_temp_lookup_t)VA_TEMPERAMENT_LOOKUP)(0x257E5BACU);
                if (is_heap(je)) jv = *(volatile float *)(je + 0x144ULL);
                if (is_heap(le)) lv = *(volatile float *)(le + 0x144ULL);
            }
            g_st.rep_target_jason = jv;
            g_st.rep_target_lucia = lv;
            set_toast(env, "Criminal Profile pinned at current tier");
        } else if (g_st.rep_mode == 2) { g_st.rep_target_jason = g_st.rep_target_lucia = 10.0f;  set_toast(env, "Criminal Profile pinned: PROFESSIONAL"); }
        else if (g_st.rep_mode == 3)   { g_st.rep_target_jason = g_st.rep_target_lucia = -5.0f;  set_toast(env, "Criminal Profile pinned: COOL"); }
        else if (g_st.rep_mode == 4)   { g_st.rep_target_jason = g_st.rep_target_lucia = -25.0f; set_toast(env, "Criminal Profile pinned: NEUTRAL"); }
        else if (g_st.rep_mode == 5)   { g_st.rep_target_jason = g_st.rep_target_lucia = -55.0f; set_toast(env, "Criminal Profile pinned: BOLD"); }
        else if (g_st.rep_mode == 6)   { g_st.rep_target_jason = g_st.rep_target_lucia = -95.0f; set_toast(env, "Criminal Profile pinned: RECKLESS"); }
        else { set_toast(env, "Criminal Profile pin disabled"); }
        g_st.rep_dirty = (g_st.rep_mode != 0);
        tick_pin_reputation();
        env->last_action_ok = 1;
        return;
    }
    if (g_feats[fid].is_toggle) {
        bool next = !g_st.enabled[fid];
        g_st.enabled[fid] = next;
        switch (fid) {
            case FEAT_GOD_MODE:          apply_god(next); break;
            case FEAT_UNLIMITED_AMMO:    apply_ammo(next); break;
            case FEAT_UNLIMITED_STAMINA: apply_stamina(next); break;
            case FEAT_UNLIMITED_FOCUS:   apply_focus(next); break;
            case FEAT_SEATBELT:          apply_seatbelt(next); break;
            case FEAT_CARRY_EVERY_GUN:   tick_carry_every_gun(); break;
            case FEAT_VEH_PROTECT:       tick_vehicle_protection(); break;
            case FEAT_FORCE_HUD:         tick_force_hud(); break;
            case FEAT_NO_CRASHOUT:       tick_skip_crashout(); break;
            case FEAT_NEVER_WANTED:
                if (next) action_clear_wanted();
                else {
                    uint64_t six_arg[1] = { 6ULL };
                    call_native(VA_NATIVE_SET_MAX_WANTED, six_arg, 1, NULL);
                }
                break;
            case FEAT_HOLD_WEATHER:
                apply_weather(g_st.weather_idx, next);
                break;
            default: break;
        }
        tick_leonida_features();
        env->last_action_ok = 1;
        set_toast(env, next ? "Enabled" : "Disabled & restored");
    } else {
        bool ok = false;
        if (fid == FEAT_CLEAR_WANTED) {
            ok = action_clear_wanted();
            env->last_action_ok = ok ? 1U : 0U;
            set_toast(env, ok ? "Wanted Level & Incidents Cleared!" : "Player ped unavailable");
            return;
        }
        else if (fid == FEAT_FORGET_OUTFIT) {
            ok = action_forget_outfit();
            env->last_action_ok = ok ? 1U : 0U;
            set_toast(env, ok ? "Police forgot your outfit & face!" : "Player ped unavailable");
            return;
        }
        else if (fid == FEAT_FULL_HEAL) {
            ok = action_full_heal();
            env->last_action_ok = ok ? 1U : 0U;
            set_toast(env, ok ? "Health fully restored!" : "Player ped unavailable");
            return;
        }
        else if (fid == FEAT_NEXT_CARRIED_GUN) {
            ok = action_next_carried_gun(env);
            env->last_action_ok = ok ? 1U : 0U;
            if (!ok) set_toast(env, "No carried guns found (use Give All first)");
            return;
        }
        else if (fid == FEAT_PICK_A_GUN) {
            g_st.gun_pick_open = true;
            env->last_action_ok = 1;
            set_toast(env, "Pick any gun & press X to spawn");
            return;
        }
        else if (fid == FEAT_TP_WAYPOINT) {
            ok = action_tp_waypoint();
            env->last_action_ok = ok ? 1U : 0U;
            set_toast(env, ok ? "Warping to waypoint..." : "No active waypoint on map!");
            return;
        }
        else if (fid == FEAT_FIX_CAR) ok = action_fix_car();
        else if (fid == FEAT_FLIP_CAR) {
            ok = action_flip_car();
            env->last_action_ok = ok ? 1U : 0U;
            set_toast(env, ok ? "Car flipped onto wheels!" : "No vehicle nearby");
            return;
        }
        else if (fid == FEAT_MAX_UPGRADES) {
            ok = action_max_car_upgrades();
            env->last_action_ok = ok ? 1U : 0U;
            set_toast(env, ok ? "Car maxed (power, speed, armor & BP tyres)!" : "No vehicle nearby");
            return;
        }
        else if (fid == FEAT_MAX_STATS) {
            int upd = action_max_stats();
            ok = (upd >= 0);
            env->last_action_ok = ok ? 1U : 0U;
            if (upd >= 2) set_toast(env, "Max Stats 4/4 applied (Lucia & Jason)!");
            else if (upd == 1) set_toast(env, "Max Stats 4/4 applied (1/2 chars)");
            else set_toast(env, "Stats maxed (save struct not found)");
            return;
        }
        else if (fid == FEAT_REMOVE_TRACKER) {
            ok = action_remove_car_tracker();
            env->last_action_ok = ok ? 1U : 0U;
            set_toast(env, ok ? "Car tracker removed!" : "No tracker found on nearby car");
            return;
        }
        else if (fid == FEAT_REVEAL_MAP) {
            g_st.fow_active = true;
            g_st.fow_x = -12288;
            g_st.fow_y = -8192;
            ok = true;
            set_toast(env, "Revealing map...");
            env->last_action_ok = 1;
            return;
        }
        env->last_action_ok = ok ? 1U : 0U;
        set_toast(env, ok ? "Action applied" : "Target unavailable (in car?)");
    }
}

static void poll_pad(SnipersInGameEnv *env) {
    if (!env->fn_pad_read_state) return;
    if (env->pad_handle <= 0) {
        int32_t uid = 0;
        if (env->fn_user_get_initial && ((fn_user_initial_t)env->fn_user_get_initial)(&uid) == 0 &&
            env->fn_pad_get_handle) {
            int32_t h = ((fn_pad_get_handle_t)env->fn_pad_get_handle)(uid, 0, 0);
            if (h > 0) env->pad_handle = h;
        }
        if (env->pad_handle <= 0) return;
    }
    uint8_t pad_buf[512];
    mset(pad_buf, 0, sizeof(pad_buf));
    if (((fn_pad_read_t)env->fn_pad_read_state)(env->pad_handle, pad_buf) < 0) return;
    uint32_t now = 0;
    mcpy(&now, pad_buf, 4);
    env->last_buttons = now;

    uint32_t pressed = now & ~g_st.prev_buttons;
    g_st.prev_buttons = now;

    // Toggle menu with L1 + R3
    if (((pressed & PAD_R3) && (now & PAD_L1)) || ((pressed & PAD_L1) && (now & PAD_R3))) {
        g_st.open = !g_st.open;
        env->menu_open = g_st.open ? 1U : 0U;
        if (!g_st.open) g_st.close_block_frames = 15;
        g_st.dirty = true;
        return;
    }
    if (!g_st.open) {
        if (g_st.close_block_frames > 0) {
            g_st.close_block_frames--;
            if (env->enable_mask & 0x10U) disable_menu_controls_only();
        }
        /* Quick hotkey when menu is closed: L1 + R1 cycles Next Carried Gun! */
        if (((pressed & PAD_R1) && (now & PAD_L1)) || ((pressed & PAD_L1) && (now & PAD_R1))) {
            action_next_carried_gun(env);
        }
        return;
    }

    // Suppress ONLY menu buttons (D-pad, Cross, Circle) while menu is open
    if (env->enable_mask & 0x10U) {
        disable_menu_controls_only();
    }

    if (g_st.page == 1 && g_st.gun_pick_open) {
        int tot = 111;
        if (pressed & PAD_UP) {
            g_st.gun_pick_sel = (g_st.gun_pick_sel + tot - 1) % tot;
            g_st.dirty = true;
        } else if (pressed & PAD_DOWN) {
            g_st.gun_pick_sel = (g_st.gun_pick_sel + 1) % tot;
            g_st.dirty = true;
        } else if (pressed & PAD_L2) {
            g_st.gun_pick_sel -= 10;
            if (g_st.gun_pick_sel < 0) g_st.gun_pick_sel = 0;
            g_st.dirty = true;
        } else if (pressed & PAD_R2) {
            g_st.gun_pick_sel += 10;
            if (g_st.gun_pick_sel >= tot) g_st.gun_pick_sel = tot - 1;
            g_st.dirty = true;
        } else if (pressed & PAD_CROSS) {
            bool ok = action_spawn_single_gun(env, g_wep_fams[g_st.gun_pick_sel].hash);
            env->last_action_ok = ok ? 1U : 0U;
            g_st.dirty = true;
        } else if (pressed & (PAD_CIRCLE | PAD_LEFT)) {
            g_st.gun_pick_open = false;
            g_st.dirty = true;
        }
        return;
    }

    if (g_st.page == PAGE_WEP_EDIT) {
        if (g_st.wed_level == 1 && g_st.wed_valid) {
            bool allow_remove = (g_st.wed_slot_cosm[g_st.wed_open_slot] == 0U);
            int tot = g_st.wed_part_count + (allow_remove ? 1 : 0);
            if (pressed & PAD_UP) {
                if (tot > 0) g_st.wed_part_sel = (g_st.wed_part_sel + tot - 1) % tot;
                g_st.dirty = true;
            } else if (pressed & PAD_DOWN) {
                if (tot > 0) g_st.wed_part_sel = (g_st.wed_part_sel + 1) % tot;
                g_st.dirty = true;
            } else if (pressed & PAD_CROSS) {
                wep_ed_apply_part(env, g_st.wed_part_sel);
                g_st.dirty = true;
            } else if (pressed & (PAD_CIRCLE | PAD_LEFT)) {
                g_st.wed_level = 0;
                g_st.dirty = true;
            }
            return;
        }
        int tot = g_st.wed_valid ? (g_st.wed_slot_count + 2) : 0;
        if (pressed & PAD_UP) {
            if (tot > 0) g_st.wed_slot_sel = (g_st.wed_slot_sel + tot - 1) % tot;
            g_st.dirty = true;
        } else if (pressed & PAD_DOWN) {
            if (tot > 0) g_st.wed_slot_sel = (g_st.wed_slot_sel + 1) % tot;
            g_st.dirty = true;
        } else if (pressed & PAD_LEFT) {
            g_st.page = (g_st.page + NUM_PAGES - 1) % NUM_PAGES;
            g_st.row = 0;
            g_st.row_scroll = 0;
            if (g_st.page == PAGE_OUTFITS) refresh_outfit_list();
            g_st.dirty = true;
        } else if (pressed & PAD_RIGHT) {
            g_st.page = (g_st.page + 1) % NUM_PAGES;
            g_st.row = 0;
            g_st.row_scroll = 0;
            if (g_st.page == PAGE_OUTFITS) refresh_outfit_list();
            g_st.dirty = true;
        } else if (pressed & PAD_CROSS) {
            if (!g_st.wed_valid) {
                if (!wep_ed_scan_held()) set_toast(env, "Draw a firearm first!");
                else set_toast(env, "Weapon loaded in Gun Store!");
            } else if (g_st.wed_slot_sel == 0) {
                wep_ed_max_all(env);
            } else if (g_st.wed_slot_sel == 1) {
                wep_ed_reset_stock(env);
            } else {
                wep_ed_open_slot(g_st.wed_slot_sel - 2);
            }
            g_st.dirty = true;
        } else if (pressed & PAD_CIRCLE) {
            g_st.open = false;
            g_st.close_block_frames = 15;
            env->menu_open = 0;
            g_st.dirty = true;
        }
        return;
    }

    if (g_st.page == PAGE_OUTFITS) {
        int tot = (int)g_st.outfit_total;
        if (pressed & PAD_UP) {
            if (tot > 0) g_st.outfit_sel = (g_st.outfit_sel + tot - 1) % tot;
            g_st.dirty = true;
        } else if (pressed & PAD_DOWN) {
            if (tot > 0) g_st.outfit_sel = (g_st.outfit_sel + 1) % tot;
            g_st.dirty = true;
        } else if (pressed & PAD_L2) {
            if (tot > 0) {
                g_st.outfit_sel -= 10;
                if (g_st.outfit_sel < 0) g_st.outfit_sel = 0;
            }
            g_st.dirty = true;
        } else if (pressed & PAD_R2) {
            if (tot > 0) {
                g_st.outfit_sel += 10;
                if (g_st.outfit_sel >= tot) g_st.outfit_sel = tot - 1;
            }
            g_st.dirty = true;
        } else if (pressed & PAD_LEFT) {
            g_st.page = (g_st.page + NUM_PAGES - 1) % NUM_PAGES;
            g_st.row = 0;
            g_st.row_scroll = 0;
            g_st.dirty = true;
        } else if (pressed & PAD_RIGHT) {
            g_st.page = (g_st.page + 1) % NUM_PAGES;
            g_st.row = 0;
            g_st.row_scroll = 0;
            g_st.dirty = true;
        } else if (pressed & PAD_CROSS) {
            bool ok = apply_outfit_at(env, g_st.outfit_sel);
            env->last_action_ok = ok ? 1U : 0U;
            if (!ok) set_toast(env, "Outfit list unavailable");
            g_st.dirty = true;
        } else if (pressed & PAD_CIRCLE) {
            g_st.open = false;
            g_st.close_block_frames = 15;
            env->menu_open = 0;
            g_st.dirty = true;
        }
        return;
    }

    int idxs[32];
    int count = page_item_indices(g_st.page, idxs);

    if (pressed & PAD_UP) {
        if (count > 0) g_st.row = (g_st.row + count - 1) % count;
        g_st.dirty = true;
    } else if (pressed & PAD_DOWN) {
        if (count > 0) g_st.row = (g_st.row + 1) % count;
        g_st.dirty = true;
    } else if (pressed & PAD_LEFT) {
        g_st.page = (g_st.page + NUM_PAGES - 1) % NUM_PAGES;
        g_st.row = 0;
        g_st.row_scroll = 0;
        if (g_st.page == PAGE_OUTFITS) refresh_outfit_list();
        else if (g_st.page == PAGE_WEP_EDIT) wep_ed_scan_held();
        g_st.dirty = true;
    } else if (pressed & PAD_RIGHT) {
        g_st.page = (g_st.page + 1) % NUM_PAGES;
        g_st.row = 0;
        g_st.row_scroll = 0;
        if (g_st.page == PAGE_OUTFITS) refresh_outfit_list();
        else if (g_st.page == PAGE_WEP_EDIT) wep_ed_scan_held();
        g_st.dirty = true;
    } else if (pressed & PAD_CROSS) {
        activate_selected(env);
        g_st.dirty = true;
    } else if (pressed & PAD_CIRCLE) {
        g_st.open = false;
        g_st.close_block_frames = 15;
        env->menu_open = 0;
        g_st.dirty = true;
    }
}

/* ---- Entry point at exact offset 0x0 of 0x400000000 ---- */
__attribute__((section(".text.entry"), used))
void snipers_ingame_tick(void *plvar5) {
    (void)plvar5;
    SnipersInGameEnv *env = (SnipersInGameEnv *)(SNIPERS_MAP_HINT + SNIPERS_ENV_OFFSET);
    if (env->magic != SNIPERS_INGAME_MAGIC) return;

    uint32_t mask = env->enable_mask;
    env->last_stage = 1;
    env->frames++;
    if (!g_st.initialized) {
        mset(&g_st, 0, sizeof(g_st));
        g_st.initialized = true;
        g_st.open = true; /* Open on initial load so user sees it immediately! */
        env->menu_open = 1;
        g_st.dirty = true;
        scpy(env->status_line, "CAMINOS Ready", sizeof(env->status_line));
    }

    if ((mask & 0x02U) && !env->gpu_ready) {
        env->last_stage = 2;
        if (g_st.gpu_retry_cd <= 0) {
            if (!gpu_init(env)) g_st.gpu_retry_cd = 60;
        } else {
            g_st.gpu_retry_cd--;
        }
    }

    if (mask & 0x04U) {
        env->last_stage = 3;
        poll_pad(env);
    }

    if (mask & 0x10U) {
        env->last_stage = 4;
        tick_active_features(env);
    }

    if (g_st.toast_frames > 0) {
        g_st.toast_frames--;
        if (g_st.toast_frames == 0) g_st.dirty = true;
    }

    if ((mask & 0x08U) && g_st.open && env->gpu_ready) {
        env->last_stage = 5;
        if (g_st.dirty) raster_menu(env);
        env->last_stage = 6;
        gpu_push_sprite(env);
    }
    env->last_stage = 7;
}

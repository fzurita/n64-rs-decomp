/* pc_asset_endian.c — RS64 runtime retail asset little-endian byte-swap hooks.
 *
 * Converts Factor 5's big-endian ROM structures at exact load boundaries:
 *   1. PI DMA boundary (pc_rs_on_pi_dma_complete):
 *      - Root volume table @ ROM 0x00131EA0 (64 B = 2x GsysRootDirEntry)
 *      - Volume headers    @ ROM 0x00131EE0 (data) & 0x00FD53A8 (dbg_data)
 *      - Volume TOCs       @ ROM 0x00FCE788 (data) & 0x00FD5AD0 (dbg_data)
 *      - dbg_font          @ ROM 0x00FD53B0
 *   2. Resource load wrappers (--wrap=Data_LoadResourceEx, --wrap=asset_load_file,
 *      --wrap=drive_ring_post_read):
 *      - gamesave / cutsave (SaveCfg)
 *      - sound/sdir_SND (24B SdirEntryRS), sound/pool_SND, sound/proj_SND, sound/*_SNG
 *      - front_TXT / game_TXT / voice_TXT (StringTableHdr + u16 offset table)
 *      - backdrop/* (non-JPEG ImgHdr 12B) & fonts/* (HalImage 12B)
 *      - *_HMT (HmtFile: 36B HalMaterial + TexTable/52B HalTexInfo)
 *      - *_HOB (HobFile: 116B ModelDef + Node/Mesh/SubMesh/Poly/Verts/Skeleton/Locators/Shapes)
 *      - weapon_info, medal_info, *_TM / *_TEX / *_IMGS / ov/* / blueprints/* / weapon_spr/*
 */
#include "pc_guestmem.h"
#include "pc_config.h"

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline uint16_t bswap16(uint16_t v) { return __builtin_bswap16(v); }
static inline uint32_t bswap32(uint32_t v) { return __builtin_bswap32(v); }

static inline uint16_t rd16be(const uint8_t *p)
{
    return (uint16_t)(((uint16_t)p[0] << 8) | p[1]);
}

static inline uint32_t rd32be(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  | (uint32_t)p[3];
}

static inline void swap16_at(uint8_t *base, size_t sz, size_t off)
{
    if (off + 2 > sz) return;
    uint16_t v;
    memcpy(&v, base + off, 2);
    v = bswap16(v);
    memcpy(base + off, &v, 2);
}

static inline void swap32_at(uint8_t *base, size_t sz, size_t off)
{
    if (off + 4 > sz) return;
    uint32_t v;
    memcpy(&v, base + off, 4);
    v = bswap32(v);
    memcpy(base + off, &v, 4);
}

static inline void swap16_span(uint8_t *base, size_t sz, size_t off, size_t count)
{
    for (size_t i = 0; i < count && off + (i + 1) * 2 <= sz; i++)
        swap16_at(base, sz, off + i * 2);
}

static inline void swap32_span(uint8_t *base, size_t sz, size_t off, size_t count)
{
    for (size_t i = 0; i < count && off + (i + 1) * 4 <= sz; i++)
        swap32_at(base, sz, off + i * 4);
}

static int ends_with(const char *s, const char *suf)
{
    size_t ns = strlen(s), nf = strlen(suf);
    return ns >= nf && strcmp(s + ns - nf, suf) == 0;
}

static int starts_with(const char *s, const char *pre)
{
    return strncmp(s, pre, strlen(pre)) == 0;
}

/* ---------------- RS64 drive handle -> path resolver --------------------- */

typedef struct {
    uint32_t offset;
    uint32_t size;
    int32_t  packedSize;
    uint8_t  flags;
    uint8_t  pad_d;
    uint16_t dirSize;
    uint8_t  name[16];
} rs_res_entry_t; /* sizeof == 0x20 */

typedef struct {
    uint8_t  groupName[0x20];
    uint8_t  dirPrefix[0x20];
    uint32_t imageBuf;
    uint32_t baseOffset;
    int32_t  nodeCount;
    uint16_t readInhibit;
    uint8_t  active;
    uint8_t  pad4f;
} rs_res_group_t; /* sizeof == 0x50 */

typedef struct {
    uint8_t  active;
    uint8_t  pad1[3];
    uint32_t file;
    uint32_t reserved08;
    uint16_t flags;
    uint16_t pad_e;
    int32_t  groupIdx;
    int32_t  cacheData;
} rs_res_slot_t; /* sizeof == 0x18 */

extern rs_res_group_t drive_slot_entries[4];
extern rs_res_slot_t  drive_handle_table[16];
extern int32_t        g_data_drive;
extern uint32_t       drive_entry_stored_size(int32_t drive, const char *path);

/* String table globals for front_TXT / game_TXT / voice_TXT reads */
typedef struct {
    uint16_t numLangs;
    uint16_t numStrings;
    uint32_t langOffset[6];
} rs_strtab_hdr_t;
extern rs_strtab_hdr_t g_string_table_hdr;
extern uint16_t        g_string_table_count;

static int fd_resolve_path(int32_t fd, char *out, size_t out_sz)
{
    if (fd < 0 || fd >= 16) return 0;
    const rs_res_slot_t *h = &drive_handle_table[fd];
    if (!h->active || h->groupIdx < 0 || h->groupIdx >= 4) return 0;
    const rs_res_group_t *ds = &drive_slot_entries[h->groupIdx];
    if (!ds->active || !ds->imageBuf || !h->file || h->file < ds->imageBuf) return 0;

    uint32_t idx = (h->file - ds->imageBuf) / sizeof(rs_res_entry_t);
    if ((int32_t)idx >= ds->nodeCount) return 0;

    const rs_res_entry_t *nodes = (const rs_res_entry_t *)pc_guest_ptr(ds->imageBuf);
    const char *parts[8];
    uint32_t end_stack[8];
    int depth = 0;

    for (uint32_t i = 0; i <= idx; i++) {
        while (depth > 0 && i >= end_stack[depth - 1])
            depth--;
        if (i == idx) {
            size_t pos = 0;
            for (int d = 0; d < depth; d++) {
                size_t n = strnlen(parts[d], 16);
                if (pos + n + 2 >= out_sz) break;
                memcpy(out + pos, parts[d], n);
                pos += n;
                out[pos++] = '/';
            }
            size_t n = strnlen((const char *)nodes[i].name, 16);
            if (pos + n + 1 < out_sz) {
                memcpy(out + pos, nodes[i].name, n);
                pos += n;
            }
            out[pos] = '\0';
            return 1;
        }
        if (nodes[i].flags & 0x80) {
            if (depth < 8) {
                parts[depth] = (const char *)nodes[i].name;
                end_stack[depth] = i + ((uint32_t)nodes[i].dirSize >> 5);
                depth++;
            }
        }
    }
    return 0;
}

/* ---------------- 1. PI DMA boundary (root table & TOCs) ----------------- */

static void swap_root_dir_table(uint8_t *buf, uint32_t len)
{
    for (uint32_t off = 0; off + 32 <= len; off += 32) {
        swap32_at(buf, len, off + 0x18);
        swap32_at(buf, len, off + 0x1C);
    }
}

static void swap_res_toc(uint8_t *buf, uint32_t len)
{
    for (uint32_t off = 0; off + 32 <= len; off += 32) {
        swap32_at(buf, len, off + 0x00);
        swap32_at(buf, len, off + 0x04);
        swap32_at(buf, len, off + 0x08);
        swap16_at(buf, len, off + 0x0E);
    }
}

void pc_rs_on_pi_dma_complete(uint32_t dev_addr, uint32_t dram_va, uint32_t len)
{
    uint32_t rom_off = dev_addr & 0x0FFFFFFFu;
    uint8_t *buf = (uint8_t *)pc_guest_ptr(dram_va);

    /* 1. Root volume table @ ROM 0x00131EA0 (64 B) */
    if (rom_off == 0x00131EA0u && len == 64u) {
        swap_root_dir_table(buf, len);
        return;
    }
    /* 2. Volume headers (data @ 0x00131EE0, dbg_data @ 0x00FD53A8, 8 B each) */
    if ((rom_off == 0x00131EE0u || rom_off == 0x00FD53A8u) && len == 8u) {
        swap32_at(buf, len, 0);
        swap32_at(buf, len, 4);
        return;
    }
    /* 3. Volume TOCs (data @ 0x00FCE788 len 0x6C20, dbg_data @ 0x00FD5AD0 len 0x20) */
    if ((rom_off >= 0x00FCE788u && rom_off + len <= 0x00FCE788u + 0x6C20u) ||
        (rom_off == 0x00FD5AD0u && len == 0x20u)) {
        swap_res_toc(buf, len);
        return;
    }
    /* 4. dbg_font header @ ROM 0x00FD53B0 (0x720 B): u8 fmt, pad[3], u16 w, u16 h */
    if (rom_off == 0x00FD53B0u && len >= 8u) {
        swap16_at(buf, len, 4);
        swap16_at(buf, len, 6);
        return;
    }
}

/* ---------------- 2. Format-specific RS64 converters --------------------- */

static void swap_gamesave(uint8_t *buf, size_t sz)
{
    if (sz < 0x10) return;
    swap32_at(buf, sz, 0x00);
    swap32_at(buf, sz, 0x04);
    swap32_at(buf, sz, 0x08);
    swap16_at(buf, sz, 0x0C);
    swap16_at(buf, sz, 0x0E);
}

/* RS64 MusyX sdir_SND: 24-byte SdirEntryRS terminated by sampleId == 0xFFFF */
static void swap_sound_sdir(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 2 <= sz) {
        uint16_t id = rd16be(buf + off);
        if (id == 0xFFFFu)
            break;
        if (off + 24 > sz)
            break;
        swap16_at(buf, sz, off + 0x00); /* sampleId */
        swap16_at(buf, sz, off + 0x02); /* pad02 */
        swap32_at(buf, sz, off + 0x04); /* offset */
        swap32_at(buf, sz, off + 0x08); /* rateKey */
        swap32_at(buf, sz, off + 0x0C); /* lenFormat */
        swap32_at(buf, sz, off + 0x10); /* loopStart */
        swap32_at(buf, sz, off + 0x14); /* loopLength */
        off += 24;
    }
}

/* RS64 MusyX pool_SND: 4 chain offsets + macro/curve/keymap/layer chains */
static void swap_sound_pool(uint8_t *buf, size_t sz)
{
    if (sz < 16) return;
    uint32_t macro_off  = rd32be(buf + 0x00);
    uint32_t curve_off  = rd32be(buf + 0x04);
    uint32_t keymap_off = rd32be(buf + 0x08);
    uint32_t layer_off  = rd32be(buf + 0x0C);
    swap32_span(buf, sz, 0, 4);

    /* 1. macro chain */
    size_t cur = macro_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 8 || cur + nxt > sz) break;
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        swap32_span(buf, sz, cur + 8, (nxt - 8) / 4);
        cur += nxt;
    }

    /* 2. curve chain: ADSR tables (nxt==16) have 4 u16s; curves (nxt==136) are raw u8[128] */
    cur = curve_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 8 || cur + nxt > sz) break;
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        if (nxt == 16u) {
            swap16_span(buf, sz, cur + 8, 4);
        }
        cur += nxt;
    }

    /* 3. keymap chain: 128 x KEYMAP (8 B each) */
    cur = keymap_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 8 || cur + nxt > sz) break;
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        for (size_t p = cur + 8; p + 8 <= cur + nxt; p += 8) {
            swap16_at(buf, sz, p + 0); /* id */
            swap16_at(buf, sz, p + 4); /* prioOffset */
        }
        cur += nxt;
    }

    /* 4. layer chain: PoolObjRS (8 B) + u32 num (s_data.c reads *(u16*)(o+0xA)!) + num x LAYER (12 B) */
    cur = layer_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 12 || cur + nxt > sz) break;
        uint32_t num = rd32be(buf + cur + 8);
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        /* s_data.c reads *(u16 *)((u8 *)o + 0xA) (low 16 bits of BE u32 num):
         * swap each u16 half in place so *(u16 *)(o + 0xA) yields host-LE num! */
        swap16_at(buf, sz, cur + 8);
        swap16_at(buf, sz, cur + 10);
        for (uint32_t i = 0; i < num; i++) {
            size_t p = cur + 12 + (size_t)i * 12;
            if (p + 12 > cur + nxt) break;
            swap16_at(buf, sz, p + 0); /* id */
            swap16_at(buf, sz, p + 6); /* prioOffset */
        }
        cur += nxt;
    }
}

static void swap_u16_list_until_ffff(uint8_t *buf, uint8_t *vis, size_t sz, size_t off)
{
    size_t p = off;
    while (p + 2 <= sz) {
        if (vis[p]) break;
        uint16_t v = rd16be(buf + p);
        vis[p] = 1;
        if (v == 0xFFFFu) break;
        swap16_at(buf, sz, p);
        p += 2;
    }
}

/* RS64 MusyX proj_SND: GroupRS chain (size is RELATIVE; sub-offsets relative to g+8!) */
static void swap_sound_proj(uint8_t *buf, size_t sz)
{
    uint8_t *vis = calloc(sz ? sz : 1, 1);
    if (!vis) return;

    size_t off = 0;
    while (off + 4 <= sz) {
        uint32_t gsz = rd32be(buf + off);
        if (gsz == 0xFFFFFFFFu) break;
        if (gsz < 32 || off + gsz > sz) break;

        size_t base = off + 8;
        size_t gend = off + gsz;
        uint16_t gtype = rd16be(buf + off + 0x06);
        uint32_t mac_o = rd32be(buf + off + 0x08);
        uint32_t smp_o = rd32be(buf + off + 0x0C);
        uint32_t crv_o = rd32be(buf + off + 0x10);
        uint32_t kmp_o = rd32be(buf + off + 0x14);
        uint32_t lyr_o = rd32be(buf + off + 0x18);

        swap32_at(buf, sz, off + 0x00); /* size */
        swap16_at(buf, sz, off + 0x04); /* groupId */
        swap16_at(buf, sz, off + 0x06); /* type */
        swap32_span(buf, sz, off + 0x08, 5);

        swap_u16_list_until_ffff(buf, vis, gend, base + mac_o);
        swap_u16_list_until_ffff(buf, vis, gend, base + smp_o);
        swap_u16_list_until_ffff(buf, vis, gend, base + crv_o);
        swap_u16_list_until_ffff(buf, vis, gend, base + kmp_o);
        swap_u16_list_until_ffff(buf, vis, gend, base + lyr_o);

        if (gtype == 1) {
            /* FX group: fxTable relative to g+8 -> u16 num, u16 res, FX_TAB[num] (12 B? Check!) */
            uint32_t tbl_o = rd32be(buf + off + 0x1C);
            swap32_at(buf, sz, off + 0x1C);
            size_t tp = base + tbl_o;
            if (tp + 4 <= gend && !vis[tp]) {
                uint16_t num = rd16be(buf + tp);
                vis[tp] = 1;
                swap16_at(buf, sz, tp + 0);
                swap16_at(buf, sz, tp + 2);
                /* FX_TAB in RS64 musyx_types.h: u16 id, u16 macro, 8 bytes -> 12 B (aligned) or 10 B?
                 * Check num*10 vs num*12 against (gend - tp - 4): */
                size_t stride = (tp + 4 + (size_t)num * 12 <= gend) ? 12 : 10;
                for (uint32_t i = 0; i < num; i++) {
                    size_t fp = tp + 4 + (size_t)i * stride;
                    if (fp + 4 > gend) break;
                    swap16_at(buf, sz, fp + 0); /* id */
                    swap16_at(buf, sz, fp + 2); /* macro */
                }
            }
        } else if (gtype == 0 && off + 40 <= gend) {
            /* Song group: normpageOff, drumpageOff, midiSetupOff relative to g+8 */
            uint32_t norm_o = rd32be(buf + off + 0x1C);
            uint32_t drum_o = rd32be(buf + off + 0x20);
            uint32_t midi_o = rd32be(buf + off + 0x24);
            swap32_span(buf, sz, off + 0x1C, 3);

            /* RS_PAGE_N64: 8 B (u16 macro, u8 prio, u8 maxV, u8 defCh, u8 index, u16 pad) */
            uint32_t pages[2] = { norm_o, drum_o };
            for (int k = 0; k < 2; k++) {
                size_t p = base + pages[k];
                if (pages[k] == 0 || p >= gend || vis[p]) continue;
                vis[p] = 1;
                while (p + 8 <= gend) {
                    uint8_t idx = buf[p + 5]; /* RS_PAGE_N64.index at +5! */
                    swap16_at(buf, sz, p + 0); /* macro */
                    p += 8;
                    if (idx == 0xFFu) break;
                }
            }
            /* RS_MIDISETUP_N64: 132 B (u16 songId, u16 res, 16 * 8 B) */
            size_t mp = base + midi_o;
            if (midi_o != 0 && mp < gend && !vis[mp]) {
                vis[mp] = 1;
                while (mp + 132 <= gend) {
                    uint16_t sid = rd16be(buf + mp);
                    if (sid == 0xFFFFu) break;
                    swap16_at(buf, sz, mp + 0);
                    swap16_at(buf, sz, mp + 2);
                    mp += 132;
                }
            }
        }
        off = gend;
    }
    free(vis);
}

/* RS64 MusyX *_SNG (ARR_N64) */
static void swap_sound_song(uint8_t *buf, size_t sz)
{
    if (sz < 24) return;
    uint32_t tTab   = rd32be(buf + 0x00);
    uint32_t pTab   = rd32be(buf + 0x04);
    uint32_t mTrack = rd32be(buf + 0x0C);
    swap32_span(buf, sz, 0, 6);

    uint8_t *vis = calloc(sz ? sz : 1, 1);
    if (!vis) return;
    int32_t max_pat = -1;

    if (tTab && tTab + 64 * 4 <= sz) {
        for (int i = 0; i < 64; i++) {
            uint32_t toff = rd32be(buf + tTab + i * 4);
            swap32_at(buf, sz, tTab + i * 4);
            if (toff && toff < sz && !vis[toff]) {
                vis[toff] = 1;
                size_t p = toff;
                while (p + 12 <= sz) {
                    uint16_t pat = rd16be(buf + p + 8);
                    swap32_at(buf, sz, p + 0);
                    swap16_at(buf, sz, p + 6);
                    swap16_at(buf, sz, p + 8);
                    if (pat == 0xFFFFu) break;
                    if (pat == 0xFFFEu) {
                        swap16_at(buf, sz, p + 10);
                        break;
                    }
                    if ((int32_t)pat > max_pat) max_pat = (int32_t)pat;
                    p += 12;
                }
            }
        }
    }
    if (mTrack && mTrack < sz) {
        size_t p = mTrack;
        while (p + 4 <= sz) {
            uint32_t t = rd32be(buf + p);
            if (t == 0xFFFFFFFFu) break;
            if (p + 8 > sz) break;
            swap32_at(buf, sz, p + 0);
            swap32_at(buf, sz, p + 4);
            p += 8;
        }
    }
    if (pTab && pTab < sz && max_pat >= 0) {
        size_t n_slots = (size_t)(max_pat + 1);
        for (size_t idx = 0; idx < n_slots && (size_t)pTab + (idx + 1) * 4 <= sz; idx++) {
            uint32_t poff = rd32be(buf + pTab + idx * 4);
            swap32_at(buf, sz, pTab + idx * 4);
            if (poff >= 24 && (size_t)poff + 12 <= sz && !vis[poff]) {
                vis[poff] = 1;
                swap32_span(buf, sz, poff, 3);
                size_t np = poff + 12;
                while (np + 4 <= sz) {
                    uint8_t k = buf[np + 2];
                    uint8_t v = buf[np + 3];
                    swap16_at(buf, sz, np + 0);
                    if (k == 0xFFu && v == 0xFFu) break;
                    if ((k & 0x80u) || (k == 0 && v == 0)) {
                        np += 4;
                    } else {
                        swap16_at(buf, sz, np + 4);
                        np += 6;
                    }
                }
            }
        }
    }
    free(vis);
}

/* RS64 backdrop/* & fonts/* (12-byte ImgHdr / HalImage if not JPEG FF D8) */
static void swap_img12(uint8_t *buf, size_t sz)
{
    if (sz >= 2 && buf[0] == 0xFF && buf[1] == 0xD8) return; /* JPEG */
    if (sz < 8) return;
    swap16_at(buf, sz, 0x00); /* fmt */
    swap16_at(buf, sz, 0x02); /* pad02 */
    swap16_at(buf, sz, 0x04); /* w */
    swap16_at(buf, sz, 0x06); /* h */
    /* +0x08..+0x0B: colourKey[3], pad (raw bytes) */
}

static void swap_weapon_info(uint8_t *buf, size_t sz)
{
    swap16_span(buf, sz, 0, sz / 2);
}

static void swap_medal_info(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 12 <= sz; off += 12) {
        swap32_at(buf, sz, off + 0); /* f32 time */
        swap16_at(buf, sz, off + 4); /* u16 score */
    }
}

/* RS64 HalTexInfo (0x34 = 52 B) */
static void swap_hal_tex_info(uint8_t *buf, size_t sz, size_t off)
{
    if (off + 0x34 > sz) return;
    swap32_span(buf, sz, off + 0x00, 10); /* mip[8], palette, name */
    swap16_at(buf, sz, off + 0x28);       /* width */
    swap16_at(buf, sz, off + 0x2A);       /* height */
    /* +0x2C mipCount (u8), +0x2D pad (u8) raw */
    swap16_at(buf, sz, off + 0x2E);       /* flags */
    /* +0x30..+0x33 colorKey[4] raw */
}

/* RS64 *_HMT (HmtFile): u16 numMat, u16 pad, u32 texTblOff, HalMaterial[numMat] (36 B), TexTable */
static void swap_hmt(uint8_t *buf, size_t sz)
{
    if (sz < 8) return;
    uint16_t num_mat = rd16be(buf + 0);
    uint32_t tex_off = rd32be(buf + 4);
    swap16_at(buf, sz, 0);
    swap16_at(buf, sz, 2);
    swap32_at(buf, sz, 4);

    for (uint32_t i = 0; i < num_mat; i++) {
        size_t off = 8 + (size_t)i * 0x24;
        if (off + 0x24 > sz) break;
        swap16_at(buf, sz, off + 0x00); /* flags */
        swap16_at(buf, sz, off + 0x02); /* texture */
        swap32_at(buf, sz, off + 0x04); /* scaleU */
        swap32_at(buf, sz, off + 0x08); /* scaleV */
        swap32_at(buf, sz, off + 0x0C); /* blendParam */
        /* +0x10 alphaMode (s8), pad[3], +0x14 name[16] raw */
    }
    if (tex_off && (size_t)tex_off + 4 <= sz) {
        uint16_t num_tex = rd16be(buf + tex_off);
        swap16_at(buf, sz, tex_off + 0);
        swap16_at(buf, sz, tex_off + 2);
        for (uint32_t i = 0; i < num_tex; i++) {
            swap_hal_tex_info(buf, sz, (size_t)tex_off + 4 + (size_t)i * 0x34);
        }
    }
}

/* RS64 *_HOB (HobFile): u16 numModels, u16 pad, s32 headerSize, ModelDef[numModels] (0x74 B) */
typedef struct {
    uint8_t *buf;
    const uint8_t *raw;
    size_t sz;
    uint8_t *vis;
} rs_hob_ctx_t;

static int hob_ok(const rs_hob_ctx_t *c, uint32_t off, size_t n)
{
    return off <= c->sz && n <= c->sz - off;
}

static void rs_hob_subpolys(rs_hob_ctx_t *c, uint32_t off, uint32_t count)
{
    uint32_t p = off;
    for (uint32_t i = 0; i < count; i++) {
        if (!hob_ok(c, p, 0x0c)) break;
        uint32_t flags  = rd32be(c->raw + p + 0x00);
        uint32_t layout = rd32be(c->raw + p + 0x04);
        uint32_t step   = (layout & 0x3F000000u) >> 22;
        if (step < 0x0c || !hob_ok(c, p, step)) break;

        swap32_at(c->buf, c->sz, p + 0x00); /* flags */
        swap32_at(c->buf, c->sz, p + 0x04); /* layout */
        /* hob_mesh_list_relocate reads *(u16 *)(p + 8) as mat index BEFORE writing *(u32*)(p+8)! */
        swap16_at(c->buf, c->sz, p + 0x08);
        swap16_at(c->buf, c->sz, p + 0x0A);

        uint32_t nv = (flags & 0x800u) ? ((uint32_t)c->raw[p + 10] + 2u)
                                       : ((flags & 8u) ? 4u : 3u);
        uint32_t vtx_off = (layout >> 16) & 0xFCu;
        uint32_t nrm_off = (layout & 0xFC0u) >> 4;
        uint32_t aux_off = (layout & 0x3Fu) << 2;
        if (vtx_off >= 0x0c && vtx_off + nv * 2 <= step)
            swap16_span(c->buf, c->sz, p + vtx_off, nv);
        if ((flags & 0x40u) && nrm_off >= 0x0c && nrm_off != vtx_off) {
            uint32_t nn = (flags & 0x20u) ? nv : 1u;
            if (nrm_off + nn * 2 <= step)
                swap16_span(c->buf, c->sz, p + nrm_off, nn);
        }
        if ((flags & 4u) && aux_off >= 0x0c) {
            uint16_t flags2 = rd16be(c->raw + p + 0x0A);
            if (flags2 & 1u) {
                if (aux_off + nv * 8 <= step)
                    swap32_span(c->buf, c->sz, p + aux_off, nv * 2);
            } else if (aux_off + nv * 4 <= step) {
                /* Swap each s16 u, s16 v individually so ROM HOB UVs match CPU-built
                 * { s16 u; s16 v; } poly structs (lo16=u, hi16=v on little-endian). */
                swap16_span(c->buf, c->sz, p + aux_off, nv * 2);
            }
        }
        p += step;
    }
}

static void rs_hob_submesh(rs_hob_ctx_t *c, uint32_t off)
{
    while (off && hob_ok(c, off, 0x10) && !c->vis[off]) {
        c->vis[off] = 1;
        uint32_t next  = rd32be(c->raw + off + 0x00);
        uint32_t polys = rd32be(c->raw + off + 0x08);
        uint32_t count = rd32be(c->raw + off + 0x0C);
        swap32_span(c->buf, c->sz, off, 4);
        if (polys && count) rs_hob_subpolys(c, polys, count);
        off = next;
    }
}

static void rs_hob_mesh_list(rs_hob_ctx_t *c, uint32_t off)
{
    while (off && hob_ok(c, off, 0x2c) && !c->vis[off]) {
        c->vis[off] = 1;
        uint32_t next   = rd32be(c->raw + off + 0x00);
        uint32_t flagsC = rd32be(c->raw + off + 0x0C);
        uint32_t vcnt   = rd32be(c->raw + off + 0x14);
        uint32_t ncnt   = rd32be(c->raw + off + 0x18);
        uint32_t sub    = rd32be(c->raw + off + 0x20);
        uint32_t verts  = rd32be(c->raw + off + 0x24);
        uint32_t norms  = rd32be(c->raw + off + 0x28);

        if (off >= 4 && !c->vis[off - 4]) {
            c->vis[off - 4] = 1;
            swap32_at(c->buf, c->sz, off - 4); /* size/backlink before Mesh */
        }
        /* Swap Mesh header words +0x00..+0x28 (11 x u32) */
        swap32_span(c->buf, c->sz, off, 11);
        if (verts && vcnt && !c->vis[verts]) {
            if (flagsC & 1u) {
                if (hob_ok(c, verts, (size_t)vcnt * 12)) {
                    c->vis[verts] = 1;
                    swap32_span(c->buf, c->sz, verts, (size_t)vcnt * 3);
                }
            } else if (hob_ok(c, verts, (size_t)vcnt * 8)) {
                c->vis[verts] = 1;
                swap16_span(c->buf, c->sz, verts, (size_t)vcnt * 4);
            }
        }
        if (norms && ncnt && !(flagsC & 0x80u) && !c->vis[norms]) {
            if (flagsC & 2u) {
                if (hob_ok(c, norms, (size_t)ncnt * 12)) {
                    c->vis[norms] = 1;
                    swap32_span(c->buf, c->sz, norms, (size_t)ncnt * 3);
                }
            } else if (hob_ok(c, norms, (size_t)ncnt * 8)) {
                c->vis[norms] = 1;
                swap16_span(c->buf, c->sz, norms, (size_t)ncnt * 4);
            }
        }
        if (sub) rs_hob_submesh(c, sub);
        off = next;
    }
}

static void rs_hob_node_tree(rs_hob_ctx_t *c, uint32_t off)
{
    while (off && hob_ok(c, off, 0x7c) && !c->vis[off]) {
        c->vis[off] = 1;
        uint32_t next  = rd32be(c->raw + off + 0x00);
        uint32_t child = rd32be(c->raw + off + 0x0C);
        uint32_t objs  = rd32be(c->raw + off + 0x10);
        /* Node: 5 ptrs (+0..+10), pad (+14..+1B), mtx[12] (+1C..+4B), flags (+4C),
         * px/py/pz/rx/ry/rz/quat[4]/tx/ty/tz (+50..+83? wait check Node layout in hob_model.c:
         * next(0), prev(4), parent(8), child(C), objects(10), pad14[8](14..1B),
         * mtx[0x30](1C..4B), flags(4C), px..tz: 13*f32 = 0x34 (50..83) -> 0x84 B total!) */
        swap32_span(c->buf, c->sz, off, 5);
        for (uint32_t p = 0x1C; p < 0x84 && hob_ok(c, off, p + 4); p += 4)
            swap32_at(c->buf, c->sz, off + p);
        if (objs)  rs_hob_mesh_list(c, objs);
        if (child) rs_hob_node_tree(c, child);
        off = next;
    }
}

static void rs_hob_skeleton(rs_hob_ctx_t *c, uint32_t off)
{
    if (!hob_ok(c, off, 4) || c->vis[off]) return;
    c->vis[off] = 1;
    uint16_t num = rd16be(c->raw + off);
    swap16_at(c->buf, c->sz, off + 0);
    swap16_at(c->buf, c->sz, off + 2);
    for (uint32_t i = 0; i < num && hob_ok(c, off + 4 + i * 8, 8); i++) {
        swap32_at(c->buf, c->sz, off + 4 + i * 8 + 0); /* links */
        swap32_at(c->buf, c->sz, off + 4 + i * 8 + 4); /* node */
    }
}

static void rs_hob_lod(rs_hob_ctx_t *c, uint32_t off, uint32_t lod_idx)
{
    if (!hob_ok(c, off, 4) || c->vis[off]) return;
    c->vis[off] = 1;
    uint16_t num_nodes = rd16be(c->raw + off);
    swap16_at(c->buf, c->sz, off + 0);
    swap16_at(c->buf, c->sz, off + 2);
    size_t p = (size_t)off + 4;
    for (uint32_t j = 0; j < num_nodes && hob_ok(c, (uint32_t)p, 4); j++) {
        while (hob_ok(c, (uint32_t)p, 4)) {
            uint32_t rel = rd32be(c->raw + p);
            if (!rel) break;
            swap32_at(c->buf, c->sz, p);
            if (lod_idx > 0) rs_hob_mesh_list(c, rel);
            p += 4;
        }
        p += 4; /* NULL separator */
    }
}

static void rs_hob_names2c(rs_hob_ctx_t *c, uint32_t off)
{
    while (off && hob_ok(c, off, 0x0c) && !c->vis[off]) {
        uint32_t fn = rd32be(c->raw + off);
        if (!fn) break;
        c->vis[off] = 1;
        swap32_at(c->buf, c->sz, off + 0);
        /* +4..+B: name[8] raw */
        off += 0x0c;
    }
}

static void rs_hob_locators(rs_hob_ctx_t *c, uint32_t off)
{
    while (off && hob_ok(c, off, 8) && !c->vis[off]) {
        if (c->raw[off] == 0) break;
        c->vis[off] = 1;
        uint8_t cnt = c->raw[off + 7];
        size_t data_off = (size_t)off + 8;
        size_t bytes = (size_t)cnt * 36u;
        if (data_off + bytes > c->sz) break;
        for (size_t p = 0; p < bytes; p += 4)
            swap32_at(c->buf, c->sz, data_off + p);
        off = (uint32_t)(data_off + bytes);
    }
}

static void rs_hob_shapes(rs_hob_ctx_t *c, uint32_t off)
{
    while (off && hob_ok(c, off, 4) && !c->vis[off]) {
        uint8_t type = c->raw[off + 0];
        uint8_t node_idx = c->raw[off + 1];
        c->vis[off] = 1;
        if (node_idx == 0xFFu || (type != 0u && type != 1u)) break;
        if (!hob_ok(c, off, 0x1Cu)) break;
        swap16_at(c->buf, c->sz, off + 2);
        for (uint32_t p = 4; p < 0x1Cu; p += 4)
            swap32_at(c->buf, c->sz, off + p);
        off += 0x1Cu;
    }
}

static void swap_hob(uint8_t *buf, size_t sz)
{
    if (sz < 8) return;
    uint16_t count = rd16be(buf + 0);
    uint8_t *raw = malloc(sz);
    uint8_t *vis = calloc(sz, 1);
    if (!raw || !vis) { free(raw); free(vis); return; }
    memcpy(raw, buf, sz);

    swap16_at(buf, sz, 0);
    swap16_at(buf, sz, 2);
    swap32_at(buf, sz, 4); /* headerSize */

    rs_hob_ctx_t c = { buf, raw, sz, vis };
    for (uint32_t i = 0; i < count; i++) {
        size_t base = 8 + (size_t)i * 0x74;
        if (base + 0x74 > sz) break;
        uint32_t root     = rd32be(raw + base + 0x10);
        uint32_t skel     = rd32be(raw + base + 0x14);
        uint32_t lods[4];
        for (int k = 0; k < 4; k++)
            lods[k] = rd32be(raw + base + 0x18 + k * 4);
        uint32_t names2c  = rd32be(raw + base + 0x2C);
        uint32_t locators = rd32be(raw + base + 0x30);
        uint32_t shapes   = rd32be(raw + base + 0x58);

        /* +0x10..+0x37: 10 u32s (root, skel, lod[4], nodeNames, names2C, locators, pad34) */
        swap32_span(buf, sz, base + 0x10, 10);
        swap16_at(buf, sz, base + 0x38); /* flags */
        swap16_at(buf, sz, base + 0x3A); /* refCount */
        /* +0x3C..+0x73: blinkFrame + bounds/radius/shapes (14 u32/f32) */
        swap32_span(buf, sz, base + 0x3C, 14);

        if (root)     rs_hob_node_tree(&c, root);
        if (skel)     rs_hob_skeleton(&c, skel);
        for (uint32_t k = 0; k < 4; k++)
            if (lods[k]) rs_hob_lod(&c, lods[k], k);
        if (names2c)  rs_hob_names2c(&c, names2c);
        if (locators) rs_hob_locators(&c, locators);
        if (shapes)   rs_hob_shapes(&c, shapes);
    }
    free(raw);
    free(vis);
}

/* RS64 level/lv_X/hmp (HmpHeader + tileGrid + WorldLightTable + HmpTileInfo[]) */
static void swap_hmp(uint8_t *buf, size_t sz)
{
    if (sz < 0x28) return;
    uint16_t num_tiles  = rd16be(buf + 0x18);
    uint32_t tiles_off  = rd32be(buf + 0x1C);
    uint32_t light_off  = rd32be(buf + 0x20);
    uint16_t width      = rd16be(buf + 0x24);
    uint16_t height     = rd16be(buf + 0x26);

    swap32_span(buf, sz, 0x00, 6); /* origin, padC, heightScale, pad14 */
    swap16_at(buf, sz, 0x18);      /* numTiles */
    swap16_at(buf, sz, 0x1A);      /* numTex */
    swap32_at(buf, sz, 0x1C);      /* tiles */
    swap32_at(buf, sz, 0x20);      /* lightTable */
    swap16_at(buf, sz, 0x24);      /* width */
    swap16_at(buf, sz, 0x26);      /* height */
    swap16_span(buf, sz, 0x28, (size_t)width * (size_t)height);

    if (light_off && (size_t)light_off + 12 <= sz) {
        int32_t cnt = (int32_t)rd32be(buf + light_off);
        swap32_at(buf, sz, light_off);
        /* +4 amb[4], +8 fog[4] raw bytes */
        for (int32_t i = 0; i < cnt; i++) {
            size_t lp = (size_t)light_off + 12 + (size_t)i * 0x20;
            if (lp + 0x20 > sz) break;
            swap32_span(buf, sz, lp + 0x00, 3); /* color */
            /* +0x0C..+0x0F: type, neg, padE, flag1B raw bytes */
            swap32_span(buf, sz, lp + 0x10, 4); /* dir[3], radius */
        }
    }
    if (tiles_off) {
        for (uint32_t i = 0; i < num_tiles; i++) {
            size_t tp = (size_t)tiles_off + (size_t)i * 0x1E;
            if (tp + 2 > sz) break;
            swap16_at(buf, sz, tp); /* tex/code u16; rest is u8 flags, s8 min/max, s8 h[25] */
        }
    }
}

/* RS64 BitmapRes chain (_TM, _IMGS, ov/, blueprints/, weapon_spr/, part_spr) */
static void swap_tex_pack(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 0x38 <= sz) {
        uint32_t rec_sz = rd32be(buf + off);
        size_t step = ((size_t)rec_sz + 7u) & ~(size_t)3u;
        if (rec_sz == 0 || step < 0x38u || off + rec_sz > sz + 4u) break;
        swap32_at(buf, sz, off);
        swap_hal_tex_info(buf, sz, off + 4);
        off += step;
    }
}

/* RS64 cuts/id* (CsScript: F5KK magic + events + cameras + objects + keyframes) */
static void swap_cutscene(uint8_t *buf, size_t sz)
{
    if (sz < 0x58) return;
    /* +0x00..+0x43: "F5KK" + path string raw */
    swap32_at(buf, sz, 0x44); /* numFrames */
    swap16_at(buf, sz, 0x48);
    swap16_at(buf, sz, 0x4A); /* numObjects */
    swap16_at(buf, sz, 0x4C);
    swap16_at(buf, sz, 0x4E); /* numEvents */
    swap32_at(buf, sz, 0x50); /* seconds */
    swap32_at(buf, sz, 0x54); /* fps */
    /* +0x58..+0x1317: CsExtraEvent[200] (6 * u32 each) */
    size_t ev_end = sz < 0x1318 ? sz : 0x1318;
    swap32_span(buf, sz, 0x58, (ev_end - 0x58) / 4);
    /* +0x1318..+0x13D7: CsCamera[6] (8 * s32 each) */
    if (sz > 0x1318) {
        size_t cam_end = sz < 0x13D8 ? sz : 0x13D8;
        swap32_span(buf, sz, 0x1318, (cam_end - 0x1318) / 4);
    }
    /* +0x13D8..+0x25A7: CsObjectTrack[60] (0x4C B: 32B name/flags raw + 11 * u32/f32) */
    for (size_t i = 0; i < 60; i++) {
        size_t op = 0x13D8 + i * 0x4C;
        if (op + 0x4C > sz) break;
        swap32_span(buf, sz, op + 0x20, 11);
    }
    /* +0x25A8..EOF: keyframes (all 32-bit floats/ints) */
    if (sz > 0x25A8) {
        swap32_span(buf, sz, 0x25A8, (sz - 0x25A8) / 4);
    }
}

/* RS64 level/lv_X/dat (LevelFile: actors, points, paths, areas, zones, names) */
static void swap_actor_rec_hdr(uint8_t *buf, size_t sz, size_t off)
{
    if (off + 0x1C > sz) return;
    swap16_at(buf, sz, off + 0x00); /* baseType */
    swap16_at(buf, sz, off + 0x04); /* id */
    swap16_at(buf, sz, off + 0x06); /* objId */
    swap32_at(buf, sz, off + 0x08); /* pad08 */
    swap32_at(buf, sz, off + 0x0C); /* name */
    swap32_span(buf, sz, off + 0x10, 3); /* pos */
}

static void swap_actor_links(const uint8_t *raw, uint8_t *buf, uint8_t *vis,
                             size_t sz, size_t links_pos)
{
    if (links_pos + 8 > sz) return;
    int32_t cnt = (int32_t)rd32be(raw + links_pos + 0);
    int32_t off = (int32_t)rd32be(raw + links_pos + 4);
    if (cnt <= 0 || off <= 0) return;
    size_t arr = links_pos + (size_t)off;
    if (arr + (size_t)cnt * 4 <= sz && !vis[arr]) {
        vis[arr] = 1;
        swap16_span(buf, sz, arr, (size_t)cnt * 2); /* ActorLink { u16 Cat; u16 actor; } */
    }
}

static void swap_level_dat(uint8_t *buf, size_t sz)
{
    if (sz < 0x48) return;
    uint8_t *raw = malloc(sz);
    uint8_t *vis = calloc(sz, 1);
    if (!raw || !vis) { free(raw); free(vis); return; }
    memcpy(raw, buf, sz);

    uint32_t num_actors = rd32be(raw + 0x00);
    uint32_t actors_off = rd32be(raw + 0x04);
    uint32_t num_points = rd32be(raw + 0x10);
    uint32_t points_off = rd32be(raw + 0x14);
    uint32_t num_paths  = rd32be(raw + 0x18);
    uint32_t paths_off  = rd32be(raw + 0x1C);
    uint32_t num_areas  = rd32be(raw + 0x30);
    uint32_t areas_off  = rd32be(raw + 0x34);
    uint32_t num_zones  = rd32be(raw + 0x38);
    uint32_t zones_off  = rd32be(raw + 0x3C);
    uint32_t names_off  = rd32be(raw + 0x44);

    swap32_span(buf, sz, 0x00, 18); /* 0x48 B LevelFile header */

    /* 1. Actors */
    if (num_actors && actors_off && actors_off + num_actors * 4 <= sz) {
        swap32_span(buf, sz, actors_off, num_actors);
        for (uint32_t i = 0; i < num_actors; i++) {
            uint32_t rel = rd32be(raw + actors_off + i * 4);
            size_t a = (size_t)actors_off + rel;
            if (a + 0x60 > sz || vis[a]) continue;
            vis[a] = 1;
            uint16_t bt       = rd16be(raw + a + 0x00);
            uint32_t rec_sz   = rd32be(raw + a + 0x08);
            uint32_t name_rel = rd32be(raw + a + 0x0C);
            uint32_t flags    = rd32be(raw + a + 0x4C);
            uint32_t mod_rel  = (flags & 2) ? 0 : rd32be(raw + a + 0x5C);
            swap_actor_rec_hdr(buf, sz, a);
            swap32_span(buf, sz, a + 0x1C, 6);  /* euler[3], scale[3] */
            swap16_span(buf, sz, a + 0x34, 12); /* zones[12] */
            swap32_span(buf, sz, a + 0x4C, 5);  /* flags, pad50, stateFlags, pad58, model */
            size_t lim = sz - a;
            if (rec_sz >= 0x60 && rec_sz < lim) lim = rec_sz;
            if (name_rel >= 0x60 && name_rel < lim) lim = name_rel;
            if (mod_rel >= 0x60 && mod_rel < lim) lim = mod_rel;
            if (i + 1 < num_actors) {
                uint32_t nxt = rd32be(raw + actors_off + (i + 1) * 4);
                if (nxt > rel && (nxt - rel) < lim) lim = nxt - rel;
            }
            /* ActorLinks: clamp fixed-field 32-bit swap to lpos+8 so inline ActorLink
             * {u16 cat, u16 idx} arrays are NEVER word-swapped or double-swapped! */
            size_t lpos = 0;
            switch (bt) {
            case 0x0C: lpos = 0xE4;  break; /* TIE Fighter path link */
            case 0x0E: lpos = 0xC8;  break; /* Probe Droid links */
            case 0x0F: lpos = 0xE0;  break; /* AT-AT path link */
            case 0x12: lpos = 0xE4;  break; /* TIE Interceptor path link */
            case 0x13: lpos = 0xF4;  break; /* TIE Bomber path link */
            case 0x2F: lpos = 0x134; break; /* Imperial Train Engine */
            case 0x30: lpos = 0x11C; break; /* Imperial Train Defense */
            case 0x31: lpos = 0xC8;  break; /* Imperial Train Container */
            case 0x34: lpos = 0xD4;  break; /* Rebel Train Engine */
            case 0x35: lpos = 0xC8;  break; /* Rebel Train Cargo */
            default:   lpos = 0;     break;
            }
            if (lpos && lpos + 8 < lim) {
                lim = lpos + 8;
            }
            if (lim > 0x60) {
                swap32_span(buf, sz, a + 0x60, (lim - 0x60) / 4);
            }
            if (lpos && a + lpos + 8 <= sz) {
                swap_actor_links(raw, buf, vis, sz, a + lpos);
            }
        }
    }
    /* 2. Points (bt=0x09 cam points have +0x1C..+0x23; bt=0x51 lava geysers have +0x1C) */
    if (num_points && points_off && points_off + num_points * 4 <= sz) {
        swap32_span(buf, sz, points_off, num_points);
        for (uint32_t i = 0; i < num_points; i++) {
            uint32_t rel = rd32be(raw + points_off + i * 4);
            size_t a = (size_t)points_off + rel;
            if (a + 0x1C > sz || vis[a]) continue;
            vis[a] = 1;
            uint32_t rec_sz   = rd32be(raw + a + 0x08);
            uint32_t name_rel = rd32be(raw + a + 0x0C);
            swap_actor_rec_hdr(buf, sz, a);
            size_t lim = sz - a;
            if (rec_sz >= 0x1C && rec_sz < lim) lim = rec_sz;
            if (name_rel >= 0x1C && name_rel < lim) lim = name_rel;
            if (lim > 0x1C) {
                swap32_span(buf, sz, a + 0x1C, (lim - 0x1C) / 4);
            }
        }
    }
    /* 3. Paths (bt=0x03 PathActor: 0xDC B + ActorLinks + points/times + 8B PathEvents;
     *           bt=0x08 simple frontend/cam path: 0x48 B + points/times) */
    if (num_paths && paths_off && paths_off + num_paths * 4 <= sz) {
        swap32_span(buf, sz, paths_off, num_paths);
        for (uint32_t i = 0; i < num_paths; i++) {
            uint32_t rel = rd32be(raw + paths_off + i * 4);
            size_t a = (size_t)paths_off + rel;
            if (a + 0x30 > sz || vis[a]) continue;
            vis[a] = 1;
            uint16_t bt       = rd16be(raw + a + 0x00);
            uint32_t rec_sz   = rd32be(raw + a + 0x08);
            uint32_t name_rel = rd32be(raw + a + 0x0C);
            uint32_t num_keys = rd32be(raw + a + 0x1C);
            uint32_t d20_rel  = rd32be(raw + a + 0x20);
            uint32_t cnt28    = rd32be(raw + a + 0x28);
            uint32_t d2c_rel  = rd32be(raw + a + 0x2C);
            swap_actor_rec_hdr(buf, sz, a);
            size_t hdr_lim = (bt == 0x03) ? 0xDC : 0x48;
            if (rec_sz >= 0x30 && rec_sz < hdr_lim) hdr_lim = rec_sz;
            if (d20_rel >= 0x30 && d20_rel < hdr_lim) hdr_lim = d20_rel;
            if (name_rel >= 0x30 && name_rel < hdr_lim) hdr_lim = name_rel;
            if (d2c_rel >= 0x30 && d2c_rel < hdr_lim) hdr_lim = d2c_rel;
            if (hdr_lim > sz - a) hdr_lim = sz - a;
            if (hdr_lim > 0x1C) {
                swap32_span(buf, sz, a + 0x1C, (hdr_lim - 0x1C) / 4);
            }
            if (bt == 0x03 && hdr_lim >= 0xDC) {
                swap_actor_links(raw, buf, vis, sz, a + 0xD4);
            }
            /* Path keys (num_keys * 3 f32) + spline segment times ((num_keys - 2) f32) */
            if (d20_rel && num_keys) {
                size_t nfloats = (size_t)num_keys * 3u + (num_keys >= 2 ? (size_t)(num_keys - 2) : 0u);
                if (name_rel > d20_rel && d20_rel + nfloats * 4 > name_rel) {
                    nfloats = (name_rel - d20_rel) / 4;
                }
                if (a + d20_rel + nfloats * 4 <= sz && !vis[a + d20_rel]) {
                    vis[a + d20_rel] = 1;
                    swap32_span(buf, sz, a + d20_rel, nfloats);
                }
            }
            /* PathEvent { f32 param; u16 unk_04; u16 link; } (8 B each) */
            if (d2c_rel && cnt28 && a + d2c_rel + (size_t)cnt28 * 8 <= sz && !vis[a + d2c_rel]) {
                vis[a + d2c_rel] = 1;
                for (uint32_t k = 0; k < cnt28; k++) {
                    size_t ep = a + d2c_rel + (size_t)k * 8;
                    swap32_at(buf, sz, ep + 0);
                    swap16_at(buf, sz, ep + 4);
                    swap16_at(buf, sz, ep + 6);
                }
            }
        }
    }
    /* 4. Areas (AreaRec 0x3C B; SoundBoxActor 0x10 is 0xAC B with s32 interruptLoops at +0x74 + ActorLinks at +0xA4) */
    if (num_areas && areas_off && areas_off + num_areas * 4 <= sz) {
        swap32_span(buf, sz, areas_off, num_areas);
        for (uint32_t i = 0; i < num_areas; i++) {
            uint32_t rel = rd32be(raw + areas_off + i * 4);
            size_t a = (size_t)areas_off + rel;
            if (a + 0x38 > sz || vis[a]) continue;
            vis[a] = 1;
            uint16_t bt       = rd16be(raw + a + 0x00);
            uint32_t rec_sz   = rd32be(raw + a + 0x08);
            uint32_t name_rel = rd32be(raw + a + 0x0C);
            swap_actor_rec_hdr(buf, sz, a);
            size_t base_words = (a + 0x3C <= sz && (rec_sz == 0 || rec_sz >= 0x3C) &&
                                 (name_rel == 0 || name_rel >= 0x3C)) ? 8 : 7;
            swap32_span(buf, sz, a + 0x1C, base_words); /* unk_1c[3], size[3], flags, pad38 */
            if (bt == 0x10 && rec_sz >= 0xAC && a + 0xAC <= sz) {
                swap32_span(buf, sz, a + 0x3C, 28); /* enterMusic (+0x3C) .. links (+0xA4..+0xAB), incl. s32 interruptLoops (+0x74) */
                swap_actor_links(raw, buf, vis, sz, a + 0xA4);
            }
        }
    }
    /* 5. Zones (exact per-baseType struct lengths clamped to rec_sz so adjacent records are never clobbered) */
    if (num_zones && zones_off && zones_off + num_zones * 4 <= sz) {
        swap32_span(buf, sz, zones_off, num_zones);
        for (uint32_t i = 0; i < num_zones; i++) {
            uint32_t rel = rd32be(raw + zones_off + i * 4);
            size_t a = (size_t)zones_off + rel;
            if (a + 0x24 > sz || vis[a]) continue;
            vis[a] = 1;
            uint16_t bt       = rd16be(raw + a + 0x00);
            uint32_t rec_sz   = rd32be(raw + a + 0x08);
            uint32_t name_rel = rd32be(raw + a + 0x0C);
            swap_actor_rec_hdr(buf, sz, a);
            size_t lim = sz - a;
            if (rec_sz >= 0x24 && rec_sz < lim) lim = rec_sz;
            if (name_rel >= 0x24 && name_rel < lim) lim = name_rel;
            size_t fixed_sz;
            switch (bt) {
            case 0x18: fixed_sz = 0x5C; break; /* TriggerActor */
            case 0x19: fixed_sz = 0x84; break; /* ObjGenActor */
            case 0x3A: fixed_sz = 0x48; break; /* MarkerActor */
            case 0x1A: fixed_sz = 0x5C; break; /* PathEventActor: note (u8 b8[4] at +0x4C) */
            case 0x1B:
            case 0x1C: fixed_sz = 0x50; break; /* PathEventActor: speed/variance */
            case 0x1D:
            case 0x4E: fixed_sz = 0x48; break; /* PathEventActor: leave/record */
            case 0x20:
            case 0x22: fixed_sz = 0x58; break; /* PathEventActor: target/wait */
            case 0x23: fixed_sz = 0x4C; break; /* PathEventActor: pitch */
            default:   fixed_sz = 0x28; break; /* Plain sphere zone (0x11, 0x17, ...) */
            }
            if (fixed_sz < lim) lim = fixed_sz;
            /* Note: bt==0x1A PathNoteEv a2 (+0x4C) is f32 across all levels (not u8[4]). */
            if (lim > 0x1C) {
                swap32_span(buf, sz, a + 0x1C, (lim - 0x1C) / 4);
            }
        }
    }
    /* 6. Names hash buckets (256 u32s -> -1-terminated {s32 kind, u32 index}) */
    if (names_off && names_off + 256 * 4 <= sz) {
        swap32_span(buf, sz, names_off, 256);
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t rel = rd32be(raw + names_off + i * 4);
            if (!rel) continue;
            size_t e = (size_t)names_off + rel;
            while (e + 8 <= sz && !vis[e]) {
                int32_t kind = (int32_t)rd32be(raw + e);
                vis[e] = 1;
                swap32_at(buf, sz, e + 0);
                swap32_at(buf, sz, e + 4);
                if (kind == -1) break;
                e += 8;
            }
        }
    }
    free(raw);
    free(vis);
}

/* RS64 demo/*_DEM: array of 8-byte DemoFrame { f32 dt; u16 buttons; s8 sx, sy; } */
static void swap_demo(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 8 <= sz; off += 8) {
        swap32_at(buf, sz, off + 0); /* f32 dt */
        swap16_at(buf, sz, off + 4); /* u16 buttons */
    }
}

/* Helper: swap count s16/u16s at off, marking every byte in vis[] so shared/adjacent
 * static or animated keyframe ranges in AsysData are never double-swapped. */
static void swap16_span_vis(uint8_t *buf, uint8_t *vis, size_t sz, size_t off, size_t count)
{
    for (size_t i = 0; i < count; i++) {
        size_t p = off + i * 2;
        if (p + 2 > sz) break;
        if (vis[p]) continue;
        vis[p] = 1;
        vis[p + 1] = 1;
        swap16_at(buf, sz, p);
    }
}

/* RS64 AsysData walker skeletal animations (*_walk, *_start, *_stop, imp_stuff/atat_die)
 * Each AsysNodeAnim has keyFlags (+4): bit0=pos, bit1=scl, bit2=rot, bit3=off animated.
 * Non-animated channels (and nodes with numKeys==0) still hold 1 static key (3/3/4/3 s16s)! */
static void swap_asys(uint8_t *buf, size_t sz)
{
    if (sz < 8) return;
    uint32_t num_tracks = rd32be(buf + 0);
    uint32_t tracks_off = rd32be(buf + 4);
    swap32_at(buf, sz, 0);
    swap32_at(buf, sz, 4);
    if (!tracks_off || tracks_off + num_tracks * 16 > sz) return;

    uint8_t *vis = calloc(sz, 1);
    if (!vis) return;
    for (uint32_t t = 0; t < num_tracks; t++) {
        size_t tp = tracks_off + (size_t)t * 16;
        uint32_t nodes_off = rd32be(buf + tp + 0);
        uint16_t num_nodes = rd16be(buf + tp + 14);
        swap32_at(buf, sz, tp + 0);
        swap32_at(buf, sz, tp + 4);
        swap16_span(buf, sz, tp + 8, 4); /* delta[3], numNodes */
        if (!nodes_off || nodes_off + (size_t)num_nodes * 28 > sz) continue;
        for (uint32_t j = 0; j < num_nodes; j++) {
            size_t np = nodes_off + (size_t)j * 28;
            uint32_t nk  = rd32be(buf + np + 0);
            uint32_t flg = rd32be(buf + np + 4);
            uint32_t kt  = rd32be(buf + np + 8);
            uint32_t pos = rd32be(buf + np + 12);
            uint32_t scl = rd32be(buf + np + 16);
            uint32_t rot = rd32be(buf + np + 20);
            uint32_t off = rd32be(buf + np + 24);
            swap32_span(buf, sz, np, 7);
            if (kt && nk > 0)
                swap16_span_vis(buf, vis, sz, kt, nk);
            if (pos)
                swap16_span_vis(buf, vis, sz, pos, ((flg & 1u) && nk > 0) ? (size_t)nk * 3u : 3u);
            if (scl)
                swap16_span_vis(buf, vis, sz, scl, ((flg & 2u) && nk > 0) ? (size_t)nk * 3u : 3u);
            if (rot)
                swap16_span_vis(buf, vis, sz, rot, ((flg & 4u) && nk > 0) ? (size_t)nk * 4u : 4u);
            if (off)
                swap16_span_vis(buf, vis, sz, off, ((flg & 8u) && nk > 0) ? (size_t)nk * 3u : 3u);
        }
    }
    free(vis);
}

/* Phase 4 runtime audit counters (read by boot_main.c when RS_AUDIT_INVARIANTS=1) */
volatile uint32_t g_pc_audit_unhandled_assets = 0;
volatile uint32_t g_pc_audit_oob_mat = 0;

void pc_audit_note_oob_material(const char *site, uint32_t idx, uint32_t cap)
{
    uint32_t n = ++g_pc_audit_oob_mat;
    if (n <= 10) {
        fprintf(stderr, "[rs_audit] OOB material/tex lookup in %s: idx=0x%04x cap=%u (#%u)\n",
                site ? site : "?", idx, cap, n);
    }
}

static void pc_rs_swap_asset_full(const char *path, uint8_t *buf, size_t sz)
{
    if (!path || !buf || sz == 0) return;

    if (strcmp(path, "gamesave") == 0 || strcmp(path, "cuts/cutsave") == 0) {
        swap_gamesave(buf, sz);
    } else if (strcmp(path, "sound/sdir_SND") == 0) {
        swap_sound_sdir(buf, sz);
    } else if (strcmp(path, "sound/pool_SND") == 0) {
        swap_sound_pool(buf, sz);
    } else if (strcmp(path, "sound/proj_SND") == 0) {
        swap_sound_proj(buf, sz);
    } else if (ends_with(path, "_SNG")) {
        swap_sound_song(buf, sz);
    } else if (starts_with(path, "backdrop/") || starts_with(path, "fonts/")) {
        swap_img12(buf, sz);
    } else if (ends_with(path, "_HMT")) {
        swap_hmt(buf, sz);
    } else if (ends_with(path, "_HOB")) {
        swap_hob(buf, sz);
    } else if (strcmp(path, "weapon_info") == 0) {
        swap_weapon_info(buf, sz);
    } else if (strcmp(path, "medal_info") == 0) {
        swap_medal_info(buf, sz);
    } else if (ends_with(path, "/hmp")) {
        swap_hmp(buf, sz);
    } else if (ends_with(path, "/dat")) {
        swap_level_dat(buf, sz);
    } else if (ends_with(path, "_TEX")) {
        swap16_span(buf, sz, 0, sz / 2);
    } else if (ends_with(path, "_TM") || ends_with(path, "_IMGS") ||
               ends_with(path, "_ANM") || strstr(path, "_anm") != NULL ||
               starts_with(path, "ov/") || starts_with(path, "blueprints/") ||
               starts_with(path, "weapon_spr/") || strcmp(path, "part_spr") == 0 ||
               strcmp(path, "pl_crafts/xwng_glw") == 0 ||
               strcmp(path, "gnrc_stuff/tl_clouds") == 0 ||
               strcmp(path, "imp_stuff/trainhatch") == 0 ||
               strcmp(path, "imp_stuff/wrld_vsanim") == 0) {
        swap_tex_pack(buf, sz);
    } else if (starts_with(path, "cuts/id")) {
        swap_cutscene(buf, sz);
    } else if (ends_with(path, "_walk") || ends_with(path, "_start") ||
               ends_with(path, "_stop") || strcmp(path, "imp_stuff/atat_die") == 0) {
        swap_asys(buf, sz);
    } else if (ends_with(path, "_DEM")) {
        swap_demo(buf, sz);
    } else if (ends_with(path, "_PAL") || strcmp(path, "part_pal") == 0 ||
               strcmp(path, "start_CFG") == 0 || strcmp(path, "level/tex") == 0 ||
               strcmp(path, "sound/samp_SND") == 0 || ends_with(path, "/gvm")) {
        /* Raw byte palettes / config / raw CI4+TLUT terrain tiles / raw ADPCM / unused .gvm */
    } else if (strcmp(path, "dbg_font") == 0 || strcmp(path, "speech") == 0 ||
               ends_with(path, "_TXT")) {
        /* Handled at PI DMA boundary or partial drive_ring_post_read */
    } else {
        g_pc_audit_unhandled_assets++;
        fprintf(stderr, "[rs_asset] UNHANDLED full asset '%s' (%zu B)\n", path, sz);
        return;
    }

    if (pc_verbose()) {
        fprintf(stderr, "[rs_asset] swapped '%s' (%zu B)\n", path, sz);
    }
}

/* ---------------- 4. Linker --wrap hooks --------------------------------- */

/* Per-guest-fiber res_load nesting depth table keyed by pc_hle_running_thread().
 * Cooperative N64 fibers share a single host OS thread, so a __thread counter would
 * leak across fiber switches and silently skip endian conversion on concurrent streams! */
extern uint32_t pc_hle_running_thread(void);

#define RS_RESLOAD_SLOTS 32
static struct {
    uint32_t thr;
    int      depth;
} s_resload_depth[RS_RESLOAD_SLOTS];

static int resload_get_depth(void)
{
    uint32_t t = pc_hle_running_thread();
    for (int i = 0; i < RS_RESLOAD_SLOTS; i++) {
        if (s_resload_depth[i].thr == t && s_resload_depth[i].depth > 0)
            return s_resload_depth[i].depth;
    }
    return 0;
}

static void resload_add_depth(int delta)
{
    uint32_t t = pc_hle_running_thread();
    int free_idx = -1;
    for (int i = 0; i < RS_RESLOAD_SLOTS; i++) {
        if (s_resload_depth[i].thr == t && s_resload_depth[i].depth > 0) {
            s_resload_depth[i].depth += delta;
            if (s_resload_depth[i].depth <= 0) {
                s_resload_depth[i].depth = 0;
                s_resload_depth[i].thr = 0;
            }
            return;
        }
        if (free_idx < 0 && s_resload_depth[i].depth == 0)
            free_idx = i;
    }
    if (delta > 0 && free_idx >= 0) {
        s_resload_depth[free_idx].thr = t;
        s_resload_depth[free_idx].depth = delta;
    }
}

extern void *__real_Data_LoadResourceEx(const char *path, uint16_t flags);
void *__wrap_Data_LoadResourceEx(const char *path, uint16_t flags)
{
    resload_add_depth(+1);
    void *ptr = __real_Data_LoadResourceEx(path, flags);
    resload_add_depth(-1);
    if (ptr && path) {
        uint32_t sz = drive_entry_stored_size(g_data_drive, path);
        pc_rs_swap_asset_full(path, (uint8_t *)ptr, sz);
    }
    return ptr;
}

extern void *__real_asset_load_file(const char *path);
void *__wrap_asset_load_file(const char *path)
{
    resload_add_depth(+1);
    void *ptr = __real_asset_load_file(path);
    resload_add_depth(-1);
    if (ptr && path) {
        uint32_t sz = drive_entry_stored_size(g_data_drive, path);
        pc_rs_swap_asset_full(path, (uint8_t *)ptr, sz);
    }
    return ptr;
}

extern int32_t __real_drive_ring_post_read(int32_t thread, void *reply, int32_t handle,
                                           int32_t offset, int32_t size, void *buf);
int32_t __wrap_drive_ring_post_read(int32_t thread, void *reply, int32_t handle,
                                    int32_t offset, int32_t size, void *buf)
{
    int32_t ret = __real_drive_ring_post_read(thread, reply, handle, offset, size, buf);
    if (resload_get_depth() > 0 || !buf || size <= 0)
        return ret;

    char path[96];
    if (!fd_resolve_path(handle, path, sizeof(path)))
        return ret;

    uint8_t *b = (uint8_t *)buf;
    size_t sz = (size_t)size;

    if (ends_with(path, "_TXT")) {
        if (offset == 0 && sz == 0x1C) {
            swap16_at(b, sz, 0);
            swap16_at(b, sz, 2);
            swap32_span(b, sz, 4, 6);
        } else if (g_string_table_count > 0 && sz >= (size_t)g_string_table_count * 2) {
            /* Check if offset matches one of the language tables */
            int is_lang_start = 0;
            for (int i = 0; i < 6; i++) {
                if ((uint32_t)offset == g_string_table_hdr.langOffset[i]) {
                    is_lang_start = 1;
                    break;
                }
            }
            if (is_lang_start) {
                swap16_span(b, sz, 0, g_string_table_count);
            }
        }
        return ret;
    }
    if (strcmp(path, "speech") == 0) {
        if (offset == 0 && sz == 4) {
            swap32_at(b, sz, 0);
        } else if (offset == 4) {
            swap32_span(b, sz, 0, sz / 4);
        }
        return ret;
    }
    if (offset == 0) {
        pc_rs_swap_asset_full(path, b, sz);
    } else if (strcmp(path, "sound/samp_SND") == 0 || strcmp(path, "level/tex") == 0) {
        /* Raw ADPCM audio streams / raw CI4+TLUT terrain tiles */
    } else if (starts_with(path, "backdrop/")) {
        /* Streamed JPEG chunks are raw BE bytes */
    } else {
        g_pc_audit_unhandled_assets++;
        fprintf(stderr, "[rs_asset] UNHANDLED partial read '%s' off=0x%x sz=%d\n", path, offset, size);
    }
    return ret;
}

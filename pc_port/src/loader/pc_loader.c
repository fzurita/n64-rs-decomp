/* pc_loader.c — RS64 main + 3-overlay data-layer & fnptr loader.
 *
 * Loads main segments (.main.rodata1, .main.data1, .main.data2, .main.text*,
 * .main.rsp_*_ucode, .main.bss) at boot from the user-supplied retail .z64 ROM,
 * and hot-swaps ovl0/ovl1/ovl2 (.ovlN.rodata, .ovlN.data, .ovlN.bss) into guest
 * VA 0x800960E0.. whenever overlay_load_by_id(ovl) runs.
 *
 * Function pointers:
 *   - Guest VAs < 0x800960E0 resolve through the main fnptr table.
 *   - Guest VAs >= 0x800960E0 resolve through g_ovl_fnrows[g_active_ovl].
 *   - Every data/rodata section load applies compiler-verified typed endian
 *     spans (1B/2B/4B/8B) from pc_data_layout_table.c, then fixes up 4-byte
 *     aligned guest function pointers into host addresses (< 4 GiB non-PIE).
 */
#define _GNU_SOURCE
#include "pc_loader.h"
#include "pc_guestmem.h"
#include "pc_config.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

uint32_t pc_loader_convert_instance(const char *desc_name, uint32_t guest_va,
                                    uint32_t count)
{
    (void)desc_name;
    (void)guest_va;
    (void)count;
    return 0;
}

/* ---------------- typed static data layout ------------------------------- */
typedef struct {
    uint32_t va;
    uint32_t size;
    uint8_t  width;   /* 1=raw, 2=bswap16, 4=bswap32, 8=bswap64 */
    int8_t   ovl_id;  /* -1=main, 0=ovl0, 1=ovl1, 2=ovl2 */
} pc_data_span_t;

extern const pc_data_span_t g_pc_data_layout[];
extern const size_t g_pc_data_layout_count;

static void convert_data_section_typed(int8_t ovl_id, uint32_t sec_va, size_t sec_sz,
                                       const uint8_t *src, uint8_t *dst,
                                       size_t *b1, size_t *b2, size_t *b4, size_t *b8)
{
    size_t covered = 0;
    *b1 = *b2 = *b4 = *b8 = 0;
    memcpy(dst, src, sec_sz);
    for (size_t s = 0; s < g_pc_data_layout_count; s++) {
        if (g_pc_data_layout[s].ovl_id != ovl_id)
            continue;
        uint32_t sva = g_pc_data_layout[s].va;
        uint32_t ssz = g_pc_data_layout[s].size;
        uint8_t  w   = g_pc_data_layout[s].width;
        if (sva < sec_va || (uint64_t)sva + ssz > (uint64_t)sec_va + sec_sz)
            continue;
        size_t off = (size_t)(sva - sec_va);
        covered += ssz;
        if (w == 1) {
            memcpy(dst + off, src + off, ssz);
            *b1 += ssz;
        } else if (w == 2) {
            for (size_t k = 0; k + 2 <= ssz; k += 2) {
                uint16_t v;
                memcpy(&v, src + off + k, 2);
                v = __builtin_bswap16(v);
                memcpy(dst + off + k, &v, 2);
            }
            *b2 += ssz;
        } else if (w == 4) {
            for (size_t k = 0; k + 4 <= ssz; k += 4) {
                uint32_t v;
                memcpy(&v, src + off + k, 4);
                v = __builtin_bswap32(v);
                memcpy(dst + off + k, &v, 4);
            }
            *b4 += ssz;
        } else if (w == 8) {
            for (size_t k = 0; k + 8 <= ssz; k += 8) {
                uint64_t v;
                memcpy(&v, src + off + k, 8);
                v = __builtin_bswap64(v);
                memcpy(dst + off + k, &v, 8);
            }
            *b8 += ssz;
        }
    }
    if (covered != sec_sz) {
        fprintf(stderr, "[pc_loader] WARN: typed layout covered %zu / %zu B of ovl=%d @0x%08x\n",
                covered, sec_sz, (int)ovl_id, sec_va);
    }
}

/* ---------------- overlay-aware fnptr tables ----------------------------- */
typedef struct {
    uint32_t va;
    uintptr_t host;
} fnrow_t;

/* index 0 = main (-1), index 1..3 = ovl0..ovl2 */
static fnrow_t *g_fnrows[4];
static uint32_t g_fncount[4];
static uint32_t g_fntotal;
static int g_active_ovl = -1;

/* Retain ROM pointer for runtime overlay swaps (owned by caller / boot_main). */
static const uint8_t *g_rom_ptr;
static size_t g_rom_size;

static int cmp_fnrow(const void *a, const void *b)
{
    uint32_t x = ((const fnrow_t *)a)->va, y = ((const fnrow_t *)b)->va;
    return (x > y) - (x < y);
}

typedef struct {
    const char *name;
    uintptr_t addr;
} hostsym_t;

static int cmp_hostsym(const void *a, const void *b)
{
    return strcmp(((const hostsym_t *)a)->name, ((const hostsym_t *)b)->name);
}

static uintptr_t hostsym_lookup(hostsym_t *t, uint32_t n, const char *name)
{
    uint32_t lo = 0, hi = n;
    while (lo < hi) {
        uint32_t m = (lo + hi) / 2;
        int c = strcmp(name, t[m].name);
        if (c == 0) return t[m].addr;
        if (c < 0) hi = m;
        else lo = m + 1;
    }
    return 0;
}

#ifdef _WIN32
static uint64_t g_host_img_lo, g_host_img_hi;
#endif

static hostsym_t *read_host_syms(uint32_t *out_n)
{
    *out_n = 0;
#ifdef _WIN32
    char exepath[1024];
    DWORD plen = GetModuleFileNameA(NULL, exepath, sizeof(exepath));
    if (!plen || plen >= sizeof(exepath)) return NULL;
    FILE *f = fopen(exepath, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *img = malloc((size_t)sz);
    if (!img || fread(img, 1, (size_t)sz, f) != (size_t)sz) {
        fclose(f);
        free(img);
        return NULL;
    }
    fclose(f);
    if (sz < 64 || memcmp(img, "MZ", 2) != 0) { free(img); return NULL; }
    uint32_t peoff;
    memcpy(&peoff, img + 0x3C, 4);
    if ((long)peoff + 24 > sz || memcmp(img + peoff, "PE\0\0", 4) != 0) { free(img); return NULL; }
    const uint8_t *coff = img + peoff + 4;
    uint16_t nsects, optsize;
    uint32_t symoff, nsyms;
    memcpy(&nsects, coff + 2, 2);
    memcpy(&symoff, coff + 8, 4);
    memcpy(&nsyms, coff + 12, 4);
    memcpy(&optsize, coff + 16, 2);
    const uint8_t *opt = coff + 20;
    const uint8_t *sec_hdrs = opt + optsize;
    uint16_t magic;
    memcpy(&magic, opt, 2);
    uint64_t imgbase = 0;
    uint32_t imgsize = 0;
    if (magic == 0x20B) {
        memcpy(&imgbase, opt + 24, 8);
        memcpy(&imgsize, opt + 56, 4);
    } else if (magic == 0x10B) {
        uint32_t b32;
        memcpy(&b32, opt + 28, 4);
        imgbase = b32;
        memcpy(&imgsize, opt + 56, 4);
    } else { free(img); return NULL; }
    uint64_t rtbase = (uint64_t)(uintptr_t)GetModuleHandleA(NULL);
    if (rtbase) imgbase = rtbase;
    g_host_img_lo = imgbase;
    g_host_img_hi = imgbase + imgsize;
    if (!symoff || !nsyms || (long)(symoff + (size_t)nsyms * 18) > sz) { free(img); return NULL; }
    const char *strtab = (const char *)img + symoff + (size_t)nsyms * 18;
    hostsym_t *tab = NULL;
    uint32_t n = 0, cap = 0;
    for (uint32_t k = 0; k < nsyms; ) {
        const uint8_t *s = img + symoff + (size_t)k * 18;
        uint32_t nameoff32, value;
        int16_t sected;
        uint8_t sclass = s[16], naux = s[17];
        memcpy(&value, s + 8, 4);
        memcpy(&sected, s + 12, 2);
        const char *name = NULL;
        memcpy(&nameoff32, s, 4);
        if (nameoff32 == 0) {
            uint32_t stoff;
            memcpy(&stoff, s + 4, 4);
            name = strtab + stoff;
        } else {
            char *short_nm = (char *)malloc(9);
            if (short_nm) { memcpy(short_nm, s, 8); short_nm[8] = '\0'; }
            name = short_nm;
        }
        if (sclass == 2 && sected >= 1 && sected <= (int16_t)nsects && name && name[0]) {
            uint32_t sec_rva = 0;
            memcpy(&sec_rva, sec_hdrs + (size_t)(sected - 1) * 40u + 12u, 4);
            if (n == cap) { cap = cap ? cap * 2 : 4096; tab = realloc(tab, cap * sizeof(*tab)); }
            tab[n].name = name;
            tab[n].addr = (uintptr_t)(imgbase + (uint64_t)sec_rva + (uint64_t)value);
            n++;
        }
        k += 1u + naux;
    }
    if (tab) qsort(tab, n, sizeof(*tab), cmp_hostsym);
    *out_n = n;
    (void)img;
    return tab;
#else
    FILE *f = fopen("/proc/self/exe", "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *img = malloc((size_t)sz);
    if (!img || fread(img, 1, (size_t)sz, f) != (size_t)sz) {
        fclose(f);
        free(img);
        return NULL;
    }
    fclose(f);
    if (sz < 64 || memcmp(img, "\177ELF\002\001", 6) != 0) { free(img); return NULL; }
    uint64_t shoff;
    memcpy(&shoff, img + 40, 8);
    uint16_t shentsize, shnum;
    memcpy(&shentsize, img + 58, 2);
    memcpy(&shnum, img + 60, 2);
    hostsym_t *tab = NULL;
    uint32_t n = 0, cap = 0;
    for (int i = 0; i < shnum; i++) {
        const uint8_t *p = img + shoff + (size_t)i * shentsize;
        uint32_t type, link;
        uint64_t off, size, entsize;
        memcpy(&type, p + 4, 4);
        memcpy(&off, p + 24, 8);
        memcpy(&size, p + 32, 8);
        memcpy(&link, p + 40, 4);
        memcpy(&entsize, p + 56, 8);
        if (type != 2 || entsize == 0) continue;
        const uint8_t *sp = img + shoff + (size_t)link * shentsize;
        uint64_t stroff;
        memcpy(&stroff, sp + 24, 8);
        const char *str = (const char *)img + stroff;
        uint64_t cnt = size / entsize;
        for (uint64_t k = 0; k < cnt; k++) {
            const uint8_t *s = img + off + k * entsize;
            uint32_t nameoff;
            uint8_t info;
            uint16_t shndx;
            uint64_t value;
            memcpy(&nameoff, s, 4);
            info = s[4];
            memcpy(&shndx, s + 6, 2);
            memcpy(&value, s + 8, 8);
            if (nameoff == 0 || value == 0) continue;
            if (shndx == 0 || shndx == 0xFFF1u) continue;
            int bind = info >> 4;
            if (bind != 1 && bind != 2) continue;
            if (n == cap) { cap = cap ? cap * 2 : 4096; tab = realloc(tab, cap * sizeof(*tab)); }
            tab[n].name = str + nameoff;
            tab[n].addr = (uintptr_t)value;
            n++;
        }
        break;
    }
    if (tab) qsort(tab, n, sizeof(*tab), cmp_hostsym);
    *out_n = n;
    (void)img;
    return tab;
#endif
}

static void *fnrow_bsearch(const fnrow_t *rows, uint32_t cnt, uint32_t guest_va)
{
    uint32_t lo = 0, hi = cnt;
    while (lo < hi) {
        uint32_t m = (lo + hi) / 2;
        if (rows[m].va == guest_va) return (void *)rows[m].host;
        if (rows[m].va < guest_va) lo = m + 1;
        else hi = m;
    }
    return NULL;
}

void *pc_fnptr_lookup_ovl(uint32_t guest_va, int ovl_id)
{
    if (guest_va < PC_RS_OVL_RAM_BASE) {
        return fnrow_bsearch(g_fnrows[0], g_fncount[0], guest_va);
    }
    if (ovl_id >= 0 && ovl_id < PC_RS_OVL_COUNT) {
        return fnrow_bsearch(g_fnrows[ovl_id + 1], g_fncount[ovl_id + 1], guest_va);
    }
    return NULL;
}

void *pc_fnptr_lookup(uint32_t guest_va)
{
    return pc_fnptr_lookup_ovl(guest_va, g_active_ovl);
}

uint32_t pc_fnptr_table_count(void)
{
    return g_fncount[0] + g_fncount[1] + g_fncount[2] + g_fncount[3];
}
uint32_t pc_fnptr_table_resolved(void) { return pc_fnptr_table_count(); }
uint32_t pc_fnptr_table_total(void) { return g_fntotal; }
int pc_loader_active_overlay(void) { return g_active_ovl; }

static void load_data_section(int8_t ovl_id, const char *name, uint32_t sec_va,
                              const uint8_t *src, size_t sz,
                              pc_loader_stats_t *stats)
{
    uint8_t *stage = malloc(sz ? sz : 1);
    size_t b1 = 0, b2 = 0, b4 = 0, b8 = 0;
    convert_data_section_typed(ovl_id, sec_va, sz, src, stage, &b1, &b2, &b4, &b8);

    uint32_t fix = 0;
    for (size_t s = 0; s < g_pc_data_layout_count; s++) {
        if (g_pc_data_layout[s].ovl_id != ovl_id || g_pc_data_layout[s].width != 4)
            continue;
        uint32_t sva = g_pc_data_layout[s].va;
        uint32_t ssz = g_pc_data_layout[s].size;
        if (sva < sec_va || (uint64_t)sva + ssz > (uint64_t)sec_va + sz)
            continue;
        size_t base_off = (size_t)(sva - sec_va);
        for (size_t k = 0; k + 4 <= ssz; k += 4) {
            uint32_t v;
            memcpy(&v, stage + base_off + k, 4);
            void *h = pc_fnptr_lookup_ovl(v, ovl_id);
            if (h) {
                if ((uintptr_t)h >= 0x100000000ULL) {
                    fprintf(stderr, "[pc_loader] FATAL: fnptr @0x%08x -> %p >= 4 GiB\n",
                            sva + (uint32_t)k, h);
                    abort();
                }
                uint32_t hv = (uint32_t)(uintptr_t)h;
                memcpy(stage + base_off + k, &hv, 4);
                fix++;
            }
        }
    }
    if (stats) {
        stats->fnptr_fixups += fix;
        stats->data_bytes_loaded += (uint32_t)sz;
    }
    memcpy(pc_guest_ptr(sec_va), stage, sz);
    free(stage);
    if (pc_verbose()) {
        fprintf(stderr, "[pc_loader] DATA %-16s (ovl=%d) @0x%08x size 0x%x "
                        "(1B=%zu 2B=%zu 4B=%zu 8B=%zu), %u fnptr words fixed\n",
                name, (int)ovl_id, sec_va, (unsigned)sz, b1, b2, b4, b8, fix);
    }
}

static void load_text_mirror(const char *name, uint32_t sec_va,
                             const uint8_t *src, size_t sz)
{
    uint8_t *stage = malloc(sz ? sz : 1);
    memcpy(stage, src, sz);
    for (size_t k = 0; k + 4 <= sz; k += 4) {
        uint32_t v;
        memcpy(&v, stage + k, 4);
        v = __builtin_bswap32(v);
        memcpy(stage + k, &v, 4);
    }
    memcpy(pc_guest_ptr(sec_va), stage, sz);
    free(stage);
    if (pc_verbose()) {
        fprintf(stderr, "[pc_loader] TEXT %-16s @0x%08x size 0x%x BE32-mirrored\n",
                name, sec_va, (unsigned)sz);
    }
}

int pc_loader_has_embedded(void)
{
#ifdef PC_EMBEDDED_ELF
    return pc_embedded_sections_count > 0;
#else
    return 0;
#endif
}

#ifdef PC_EMBEDDED_ELF
static void fnptr_build_embedded(void)
{
    uint32_t hcount = 0;
    hostsym_t *host = read_host_syms(&hcount);
    uint32_t caps[4] = {2048, 1024, 512, 256};
    for (int i = 0; i < 4; i++) {
        free(g_fnrows[i]);
        g_fnrows[i] = malloc(caps[i] * sizeof(fnrow_t));
        g_fncount[i] = 0;
    }
    g_fntotal = pc_embedded_fns_count;
    for (uint32_t k = 0; k < pc_embedded_fns_count; k++) {
        int slot = (int)pc_embedded_fns[k].ovl_id + 1;
        if (slot < 0 || slot > 3) continue;
        uintptr_t h = host ? hostsym_lookup(host, hcount, pc_embedded_fns[k].name) : 0;
        if (!h) continue;
#ifndef _WIN32
        if (h >= 0x40000000ULL) {
            fprintf(stderr, "[pc_loader] FATAL: host fnptr %s (guest 0x%08x) >= 0x40000000: 0x%llx\n",
                    pc_embedded_fns[k].name, pc_embedded_fns[k].guest_va, (unsigned long long)h);
            abort();
        }
#endif
        if (g_fncount[slot] == caps[slot]) {
            caps[slot] *= 2;
            g_fnrows[slot] = realloc(g_fnrows[slot], caps[slot] * sizeof(fnrow_t));
        }
        g_fnrows[slot][g_fncount[slot]].va = pc_embedded_fns[k].guest_va;
        g_fnrows[slot][g_fncount[slot]].host = h;
        g_fncount[slot]++;
    }
    for (int i = 0; i < 4; i++) {
        if (g_fncount[i] > 1)
            qsort(g_fnrows[i], g_fncount[i], sizeof(fnrow_t), cmp_fnrow);
    }
    fprintf(stderr, "[pc_loader] fnptr tables: main=%u ovl0=%u ovl1=%u ovl2=%u (total=%u/%u hostsyms=%u)\n",
            g_fncount[0], g_fncount[1], g_fncount[2], g_fncount[3],
            pc_fnptr_table_resolved(), g_fntotal, hcount);
}

int pc_loader_load_overlay(int ovl_id)
{
    if (ovl_id < 0 || ovl_id >= PC_RS_OVL_COUNT) {
        fprintf(stderr, "[pc_loader] invalid overlay id %d\n", ovl_id);
        return -1;
    }
    if (!g_rom_ptr) {
        fprintf(stderr, "[pc_loader] pc_loader_load_overlay(%d): ROM not loaded\n", ovl_id);
        return -1;
    }
    g_active_ovl = ovl_id;
    pc_loader_stats_t dummy;
    memset(&dummy, 0, sizeof(dummy));
    for (uint32_t i = 0; i < pc_embedded_sections_count; i++) {
        const pc_embedded_section_t *es = &pc_embedded_sections[i];
        if (es->ovl_id != (int8_t)ovl_id)
            continue;
        if (es->kind == 2) {
            memset(pc_guest_ptr(es->guest_va), 0, es->size);
            dummy.bss_bytes_zeroed += es->size;
        } else if (es->kind == 1) {
            if ((uint64_t)es->rom_off + es->size > g_rom_size) return -1;
            load_data_section(es->ovl_id, es->name, es->guest_va,
                              g_rom_ptr + es->rom_off, es->size, &dummy);
        } else if (es->kind == 0) {
            if ((uint64_t)es->rom_off + es->size > g_rom_size) return -1;
            load_text_mirror(es->name, es->guest_va, g_rom_ptr + es->rom_off, es->size);
        }
    }
    fprintf(stderr, "[pc_loader] overlay %d loaded: data=%u B bss=%u B fnptrs_fixed=%u\n",
            ovl_id, dummy.data_bytes_loaded, dummy.bss_bytes_zeroed, dummy.fnptr_fixups);
    return 0;
}

int pc_loader_load_embedded(const uint8_t *rom, size_t rom_size,
                            pc_elf_section_t *secs, int max_secs,
                            pc_loader_stats_t *stats)
{
    memset(stats, 0, sizeof(*stats));
    if (!rom || rom_size < 0x1000u)
        return -1;
    g_rom_ptr = rom;
    g_rom_size = rom_size;
    fnptr_build_embedded();
    stats->entry_va = 0x80000400u;

    int nsec = 0;
    for (uint32_t i = 0; i < pc_embedded_sections_count; i++) {
        const pc_embedded_section_t *es = &pc_embedded_sections[i];
        if (secs && nsec < max_secs) {
            pc_elf_section_t *s = &secs[nsec];
            s->guest_va = es->guest_va;
            s->size = es->size;
            s->is_data = (es->kind == 1);
            s->is_bss = (es->kind == 2);
            s->ovl_id = es->ovl_id;
            snprintf(s->name, sizeof(s->name), "%s", es->name);
        }
        nsec++;
        /* Only load main (-1) sections at boot; overlays load via pc_loader_load_overlay(). */
        if (es->ovl_id != PC_RS_OVL_MAIN)
            continue;
        stats->sections++;
        if (es->kind == 2) {
            memset(pc_guest_ptr(es->guest_va), 0, es->size);
            stats->bss_bytes_zeroed += es->size;
        } else if (es->kind == 1) {
            if ((uint64_t)es->rom_off + es->size > rom_size) return -1;
            load_data_section(es->ovl_id, es->name, es->guest_va,
                              rom + es->rom_off, es->size, stats);
        } else {
            if ((uint64_t)es->rom_off + es->size > rom_size) return -1;
            load_text_mirror(es->name, es->guest_va, rom + es->rom_off, es->size);
        }
    }
    stats->fnptr_unresolved = pc_fnptr_table_total() - pc_fnptr_table_resolved();
    /* Fix up g_default_display_cfg.entry @ 0x8002E4D4 (located in the last 16B of .main.text_lib) */
    {
        uint32_t entry_va = 0;
        memcpy(&entry_va, pc_guest_cptr(0x8002E4D4u), 4);
        void *h = pc_fnptr_lookup_ovl(entry_va, PC_RS_OVL_MAIN);
        if (h) {
            uint32_t hv = (uint32_t)(uintptr_t)h;
            memcpy(pc_guest_ptr(0x8002E4D4u), &hv, 4);
            stats->fnptr_fixups++;
            fprintf(stderr, "[pc_loader] fixed g_default_display_cfg.entry 0x%08x -> %p\n", entry_va, h);
        }
    }
    fprintf(stderr, "[pc_loader] main loaded: sections=%u data=%u B bss=%u B fnptr_fixups=%u\n",
            stats->sections, stats->data_bytes_loaded, stats->bss_bytes_zeroed, stats->fnptr_fixups);
    return nsec;
}
#else
int pc_loader_load_overlay(int ovl_id) { (void)ovl_id; return -1; }
int pc_loader_load_embedded(const uint8_t *rom, size_t rom_size,
                            pc_elf_section_t *secs, int max_secs,
                            pc_loader_stats_t *stats)
{
    (void)rom; (void)rom_size; (void)secs; (void)max_secs; (void)stats;
    return -1;
}
#endif

int pc_loader_load_elf(const char *elf_path, pc_elf_section_t *secs,
                       int max_secs, pc_loader_stats_t *stats)
{
    (void)elf_path; (void)secs; (void)max_secs; (void)stats;
    fprintf(stderr, "[pc_loader] use embedded metadata + --rom= for RS64\n");
    return -1;
}

/* pc_loader.h — RS64 ELF & 3-overlay data-layer loader for the native PC port.
 *
 * Rogue Squadron 64 memory layout:
 *   Main image: 0x80000400..0x800960E0 (.main.boot, .main.rodata1, .main.text1,
 *               .main.rsp_gfx_ucode, .main.text_lib, .main.data1, .main.text2,
 *               .main.rsp_asp_ucode, .main.text3, .main.data2) + main BSS
 *               at 0x800FEDF0..0x80145D90.
 *   3 mutually exclusive overlays all linked at 0x800960E0:
 *     ovl0 (gameplay) : rodata 0x800960E0, text 0x8009AE20, data 0x800FB230, bss 0x800FD2C0 (0x1B30)
 *     ovl1 (frontend) : rodata 0x800960E0, text 0x8009A300, data 0x800BD720, bss 0x800BE880 (0x2F20)
 *     ovl2 (cutscene) : rodata 0x800960E0, text 0x80096D50, data 0x800A0690, bss 0x800A1920 (0x15B0)
 *
 * All 293 C TUs (main + all 3 overlays) have globally unique symbol names and
 * link simultaneously into a single native binary. At runtime, pc_loader loads
 * the main image at boot and hot-swaps ovl0/ovl1/ovl2 .rodata/.data/.bss into
 * guest VA 0x800960E0.. whenever overlay_load_by_id(ovl) is called, updating
 * the active overlay ID so pc_fnptr_lookup() resolves overlapping guest VAs
 * >= 0x800960E0 to the active overlay's host C functions.
 */
#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PC_RS_OVL_MAIN     (-1)
#define PC_RS_OVL_GAME      0
#define PC_RS_OVL_FRONTEND  1
#define PC_RS_OVL_CUTSCENE  2
#define PC_RS_OVL_COUNT     3
#define PC_RS_OVL_RAM_BASE  0x800960E0u

typedef struct {
    uint32_t guest_va;
    uint32_t size;
    int is_data;      /* 1: PROGBITS data/rodata (load+typed swap), 0: text/ucode */
    int is_bss;
    int8_t ovl_id;    /* -1=main, 0=ovl0, 1=ovl1, 2=ovl2 */
    char name[32];
} pc_elf_section_t;

typedef struct {
    uint32_t sections;
    uint32_t data_bytes_loaded;
    uint32_t strings_repaired;
    uint32_t bss_bytes_zeroed;
    uint32_t fnptr_fixups;
    uint32_t fnptr_unresolved;
    uint32_t descriptors_applied;
    uint32_t shadow_bytes_used;
    uint32_t entry_va;
} pc_loader_stats_t;

typedef struct {
    uint32_t guest_va, size, rom_off;
    uint8_t kind;     /* 0=text/ucode 1=data/rodata 2=bss */
    int8_t  ovl_id;   /* -1=main, 0=ovl0, 1=ovl1, 2=ovl2 */
    char name[32];
} pc_embedded_section_t;

typedef struct {
    uint32_t guest_va;
    int8_t   ovl_id;  /* -1=main, 0=ovl0, 1=ovl1, 2=ovl2 */
    const char *name;
} pc_embedded_fn_t;

extern const unsigned int pc_embedded_blob_len;
extern const char pc_embedded_elf_sha256[];
extern const pc_embedded_section_t pc_embedded_sections[];
extern const unsigned int pc_embedded_sections_count;
extern const pc_embedded_fn_t pc_embedded_fns[];
extern const unsigned int pc_embedded_fns_count;

/* Load main sections from user-supplied retail .z64 ROM using build-time metadata. */
int pc_loader_load_embedded(const uint8_t *rom, size_t rom_size,
                            pc_elf_section_t *secs, int max_secs,
                            pc_loader_stats_t *stats);
int pc_loader_has_embedded(void);

/* Load main sections directly from decomp/build/rs_game.elf (dev fallback). */
int pc_loader_load_elf(const char *elf_path, pc_elf_section_t *secs,
                       int max_secs, pc_loader_stats_t *stats);

/* Hot-swap active overlay (0=gameplay, 1=frontend, 2=cutscene):
 * loads .ovlN.rodata + .ovlN.data from ROM with typed byte-swaps & fnptr
 * fixups, zeroes .ovlN BSS, and switches active overlay fnptr table. */
int pc_loader_load_overlay(int ovl_id);
int pc_loader_active_overlay(void);

/* Guest-VA -> host fnptr lookup (overlay-aware for VA >= 0x800960E0). */
void *pc_fnptr_lookup(uint32_t guest_va);
void *pc_fnptr_lookup_ovl(uint32_t guest_va, int ovl_id);
uint32_t pc_fnptr_table_count(void);
uint32_t pc_fnptr_table_resolved(void);
uint32_t pc_fnptr_table_total(void);

/* Legacy stub retained for API compatibility. */
uint32_t pc_loader_convert_instance(const char *desc_name, uint32_t guest_va,
                                    uint32_t count);

#ifdef __cplusplus
}
#endif

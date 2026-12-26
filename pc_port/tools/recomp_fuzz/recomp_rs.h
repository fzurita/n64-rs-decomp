#ifndef __RECOMP_RS_H__
#define __RECOMP_RS_H__

/* Standalone MIPS-to-C runtime header for RS64 N64Recomp differential fuzzing.
 * Zero N64ModernRuntime / RT64 dependencies; implements word-swapped big-endian
 * N64 RDRAM accessors (8 MiB KSEG0/KSEG1) and MIPS3 GPR/FPR/COP1 semantics. */

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#include <assert.h>

#define RECOMP_FUNC __attribute__((noinline))
#define SET_FENV_ACCESS()

static inline void DMULT(int64_t a, int64_t b, int64_t* lo64, int64_t* hi64) {
    __int128 full128 = ((__int128)a) * ((__int128)b);
    *hi64 = (int64_t)(full128 >> 64);
    *lo64 = (int64_t)(full128 >> 0);
}

static inline void DMULTU(uint64_t a, uint64_t b, uint64_t* lo64, uint64_t* hi64) {
    unsigned __int128 full128 = ((unsigned __int128)a) * ((unsigned __int128)b);
    *hi64 = (uint64_t)(full128 >> 64);
    *lo64 = (uint64_t)(full128 >> 0);
}

static inline void DDIV(int64_t a, int64_t b, int64_t* quot, int64_t* rem) {
    int overflow = ((uint64_t)a == 0x8000000000000000ull) && (b == -1ll);
    *quot = overflow ? a : (a / b);
    *rem = overflow ? 0 : (a % b);
}

static inline void DDIVU(uint64_t a, uint64_t b, uint64_t* quot, uint64_t* rem) {
    *quot = a / b;
    *rem = a % b;
}

typedef uint64_t gpr;

#define SIGNED(val) ((int64_t)(val))
#define ADD32(a, b) ((gpr)(int32_t)((a) + (b)))
#define SUB32(a, b) ((gpr)(int32_t)((a) - (b)))

/* RS64 uses direct 8 MiB KSEG0/KSEG1 RDRAM (no TLB).
 * Reserve a 4 KiB unmapped scratch page right past 8 MiB to trap OOB reads/writes. */
#define RS_RECOMP_RDRAM_BYTES  (8u * 1024u * 1024u)
#define RS_RECOMP_ALLOC_BYTES  (RS_RECOMP_RDRAM_BYTES + 4096u)
#define RS_RECOMP_UNMAPPED_OFF RS_RECOMP_RDRAM_BYTES

extern uint32_t g_rs_recomp_unmapped_hits;
extern uint32_t g_rs_recomp_last_unmapped_va;

static inline uint32_t rs_recomp_xlate(gpr addr) {
    uint32_t va = (uint32_t)addr;
    uint32_t phys = va & 0x1FFFFFFFu;
    if (__builtin_expect(phys >= RS_RECOMP_RDRAM_BYTES, 0)) {
        g_rs_recomp_unmapped_hits++;
        g_rs_recomp_last_unmapped_va = va;
        return RS_RECOMP_UNMAPPED_OFF + (va & 0xFFFu);
    }
    return phys;
}

/* Word-swapped big-endian RDRAM accessors matching N64Recomp semantics */
#define MEM_W(offset, reg) \
    (*(int32_t*)(rdram + rs_recomp_xlate((reg) + (offset))))

#define MEM_H(offset, reg) \
    (*(int16_t*)(rdram + (rs_recomp_xlate((reg) + (offset)) ^ 2u)))

#define MEM_B(offset, reg) \
    (*(int8_t*)(rdram + (rs_recomp_xlate((reg) + (offset)) ^ 3u)))

#define MEM_HU(offset, reg) \
    (*(uint16_t*)(rdram + (rs_recomp_xlate((reg) + (offset)) ^ 2u)))

#define MEM_BU(offset, reg) \
    (*(uint8_t*)(rdram + (rs_recomp_xlate((reg) + (offset)) ^ 3u)))

#define SD(val, offset, reg) do { \
    *(uint32_t*)(rdram + rs_recomp_xlate((reg) + (offset) + 4)) = (uint32_t)((gpr)(val) >> 0); \
    *(uint32_t*)(rdram + rs_recomp_xlate((reg) + (offset) + 0)) = (uint32_t)((gpr)(val) >> 32); \
} while (0)

static inline uint64_t load_doubleword(uint8_t* rdram, gpr offset, gpr reg) {
    uint64_t lo = (uint64_t)(uint32_t)MEM_W(offset + 4, reg);
    uint64_t hi = (uint64_t)(uint32_t)MEM_W(offset + 0, reg);
    return lo | (hi << 32);
}

#define LD(offset, reg) load_doubleword(rdram, offset, reg)

static inline gpr do_lwl(uint8_t* rdram, gpr initial_value, gpr offset, gpr reg) {
    gpr address = (offset + reg);
    gpr word_address = address & ~(gpr)0x3;
    uint32_t loaded_value = (uint32_t)MEM_W(0, word_address);
    gpr misalignment = address & 0x3;
    gpr masked_value = initial_value & (gpr)(uint32_t)~(0xFFFFFFFFu << (misalignment * 8));
    loaded_value <<= (misalignment * 8);
    return (gpr)(int32_t)(masked_value | loaded_value);
}

static inline gpr do_lwr(uint8_t* rdram, gpr initial_value, gpr offset, gpr reg) {
    gpr address = (offset + reg);
    gpr word_address = address & ~(gpr)0x3;
    uint32_t loaded_value = (uint32_t)MEM_W(0, word_address);
    gpr misalignment = address & 0x3;
    gpr masked_value = initial_value & (gpr)(uint32_t)~(0xFFFFFFFFu >> (24 - misalignment * 8));
    loaded_value >>= (24 - misalignment * 8);
    return (gpr)(int32_t)(masked_value | loaded_value);
}

static inline void do_swl(uint8_t* rdram, gpr offset, gpr reg, gpr val) {
    gpr address = (offset + reg);
    gpr word_address = address & ~(gpr)0x3;
    uint32_t initial_value = (uint32_t)MEM_W(0, word_address);
    gpr misalignment = address & 0x3;
    uint32_t masked_initial_value = initial_value & ~(0xFFFFFFFFu >> (misalignment * 8));
    uint32_t shifted_input_value = ((uint32_t)val) >> (misalignment * 8);
    MEM_W(0, word_address) = (int32_t)(masked_initial_value | shifted_input_value);
}

static inline void do_swr(uint8_t* rdram, gpr offset, gpr reg, gpr val) {
    gpr address = (offset + reg);
    gpr word_address = address & ~(gpr)0x3;
    uint32_t initial_value = (uint32_t)MEM_W(0, word_address);
    gpr misalignment = address & 0x3;
    uint32_t masked_initial_value = initial_value & ~(0xFFFFFFFFu << (24 - misalignment * 8));
    uint32_t shifted_input_value = ((uint32_t)val) << (24 - misalignment * 8);
    MEM_W(0, word_address) = (int32_t)(masked_initial_value | shifted_input_value);
}

static inline gpr do_ldl(uint8_t* rdram, gpr initial_value, gpr offset, gpr reg) {
    gpr address = (offset + reg);
    gpr dword_address = address & ~(gpr)0x7;
    uint64_t loaded_value = load_doubleword(rdram, 0, dword_address);
    gpr misalignment = address & 0x7;
    gpr masked_value = initial_value & ~(0xFFFFFFFFFFFFFFFFull << (misalignment * 8));
    loaded_value <<= (misalignment * 8);
    return masked_value | loaded_value;
}

static inline gpr do_ldr(uint8_t* rdram, gpr initial_value, gpr offset, gpr reg) {
    gpr address = (offset + reg);
    gpr dword_address = address & ~(gpr)0x7;
    uint64_t loaded_value = load_doubleword(rdram, 0, dword_address);
    gpr misalignment = address & 0x7;
    gpr masked_value = initial_value & ~(0xFFFFFFFFFFFFFFFFull >> (56 - misalignment * 8));
    loaded_value >>= (56 - misalignment * 8);
    return masked_value | loaded_value;
}

static inline void do_sdl(uint8_t* rdram, gpr offset, gpr reg, gpr val) {
    gpr address = (offset + reg);
    gpr dword_address = address & ~(gpr)0x7;
    uint64_t initial_value = load_doubleword(rdram, 0, dword_address);
    gpr misalignment = address & 0x7;
    uint64_t masked_initial_value = initial_value & ~(0xFFFFFFFFFFFFFFFFull >> (misalignment * 8));
    uint64_t shifted_input_value = val >> (misalignment * 8);
    uint64_t ret = masked_initial_value | shifted_input_value;
    MEM_W(0, dword_address + 4) = (int32_t)(uint32_t)ret;
    MEM_W(0, dword_address + 0) = (int32_t)(uint32_t)(ret >> 32);
}

static inline void do_sdr(uint8_t* rdram, gpr offset, gpr reg, gpr val) {
    gpr address = (offset + reg);
    gpr dword_address = address & ~(gpr)0x7;
    uint64_t initial_value = load_doubleword(rdram, 0, dword_address);
    gpr misalignment = address & 0x7;
    uint64_t masked_initial_value = initial_value & ~(0xFFFFFFFFFFFFFFFFull << (56 - misalignment * 8));
    uint64_t shifted_input_value = val << (56 - misalignment * 8);
    uint64_t ret = masked_initial_value | shifted_input_value;
    MEM_W(0, dword_address + 4) = (int32_t)(uint32_t)ret;
    MEM_W(0, dword_address + 0) = (int32_t)(uint32_t)(ret >> 32);
}

static inline uint32_t get_cop1_cs(void) {
    switch (fegetround()) {
        case FE_TOWARDZERO: return 1;
        case FE_UPWARD:     return 2;
        case FE_DOWNWARD:   return 3;
        default:            return 0;
    }
}

static inline void set_cop1_cs(uint32_t val) {
    switch (val & 3u) {
        case 1: fesetround(FE_TOWARDZERO); break;
        case 2: fesetround(FE_UPWARD); break;
        case 3: fesetround(FE_DOWNWARD); break;
        default: fesetround(FE_TONEAREST); break;
    }
}

#define S32(val) ((int32_t)(val))
#define U32(val) ((uint32_t)(val))
#define S64(val) ((int64_t)(val))
#define U64(val) ((uint64_t)(val))
#define MUL_S(val1, val2) ((val1) * (val2))
#define MUL_D(val1, val2) ((val1) * (val2))
#define DIV_S(val1, val2) ((val1) / (val2))
#define DIV_D(val1, val2) ((val1) / (val2))
#define CVT_S_W(val) ((float)((int32_t)(val)))
#define CVT_D_W(val) ((double)((int32_t)(val)))
#define CVT_D_L(val) ((double)((int64_t)(val)))
#define CVT_S_L(val) ((float)((int64_t)(val)))
#define CVT_D_S(val) ((double)(val))
#define CVT_S_D(val) ((float)(val))
#define TRUNC_W_S(val) ((int32_t)(val))
#define TRUNC_W_D(val) ((int32_t)(val))
#define TRUNC_L_S(val) ((int64_t)(val))
#define TRUNC_L_D(val) ((int64_t)(val))
#define DEFAULT_ROUNDING_MODE 0

static inline int32_t do_cvt_w_s(float val) { return (int32_t)lrintf(val); }
static inline int64_t do_cvt_l_s(float val) { return (int64_t)llrintf(val); }
static inline int32_t do_cvt_w_d(double val) { return (int32_t)lrint(val); }
static inline int64_t do_cvt_l_d(double val) { return (int64_t)llrint(val); }

#define CVT_W_S(val) do_cvt_w_s(val)
#define CVT_L_S(val) do_cvt_l_s(val)
#define CVT_W_D(val) do_cvt_w_d(val)
#define CVT_L_D(val) do_cvt_l_d(val)
#define NAN_CHECK(val) ((void)(val))

typedef union {
    double d;
    struct { float fl; float fh; };
    struct { uint32_t u32l; uint32_t u32h; };
    uint64_t u64;
} fpr;

typedef struct {
    gpr r0,  r1,  r2,  r3,  r4,  r5,  r6,  r7,
        r8,  r9,  r10, r11, r12, r13, r14, r15,
        r16, r17, r18, r19, r20, r21, r22, r23,
        r24, r25, r26, r27, r28, r29, r30, r31;
    fpr f0,  f1,  f2,  f3,  f4,  f5,  f6,  f7,
        f8,  f9,  f10, f11, f12, f13, f14, f15,
        f16, f17, f18, f19, f20, f21, f22, f23,
        f24, f25, f26, f27, f28, f29, f30, f31;
    uint64_t hi, lo;
    uint32_t* f_odd;
    uint32_t status_reg;
    uint8_t mips3_float_mode;
} recomp_context;

#define CHECK_FR(ctx, idx) ((void)0)

#ifdef __cplusplus
extern "C" {
#endif

void cop0_status_write(recomp_context* ctx, gpr value);
gpr cop0_status_read(recomp_context* ctx);
void switch_error(const char* func, uint32_t vram, uint32_t jtbl);
void do_break(uint32_t vram);

typedef void (recomp_func_t)(uint8_t* rdram, recomp_context* ctx);
typedef void (recomp_func_ext_t)(uint8_t* rdram, recomp_context* ctx, uintptr_t arg);

recomp_func_t* get_function(int32_t vram);
#define LOOKUP_FUNC(val) get_function((int32_t)(val))

extern int32_t* section_addresses;
#define LO16(x) ((x) & 0xFFFF)
#define HI16(x) (((x) >> 16) + (((x) >> 15) & 1))
#define RELOC_HI16(section_index, offset) HI16(section_addresses[section_index] + (offset))
#define RELOC_LO16(section_index, offset) LO16(section_addresses[section_index] + (offset))

void recomp_syscall_handler(uint8_t* rdram, recomp_context* ctx, int32_t instruction_vram);
void pause_self(uint8_t *rdram);

#include "recomp_stubs.h"

#ifdef __cplusplus
}
#endif

#endif

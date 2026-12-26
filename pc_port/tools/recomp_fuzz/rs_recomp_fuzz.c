/* rs_recomp_fuzz.c — N64Recomp vs Native C Targeted Function-Level Differential Fuzzer for RS64.
 *
 * Executes BOTH:
 *   1. MIPS-faithful N64Recomp C functions (from librecomp_rs.a on word-swapped BE RDRAM), AND
 *   2. Native x86-64 C functions (from libmatched_game.a on LE guest RDRAM at 0x80000000)
 * side-by-side across 250,000+ randomized edge-case & live RDRAM snapshot invocations,
 * asserting identical scalar/vector/matrix/struct/global outputs across:
 *   - main/math/math_lib.c (15 functions: trig/asin/atan2/fmod/quat/mtx/normalize/RSP FixedMtx)
 *   - main/engine/math/pose_math.c (4 functions: Euler/orthonormalize/AABB)
 *   - ovl0/math/ai_targeting.c (4 functions: quicksort_f32_s32_pairs, cones, lead targeting)
 *   - ovl0/fx/level_objects.c (9 stateful Script VM flag/counter/timer/objective/bonus ops)
 *   - main/engine/sys/collision.c (4 live-terrain queries when Ares+PC RDRAM snapshots are given)
 */

#include "recomp_rs.h"
#include "funcs/funcs.h"
#include "pc_guestmem.h"
#include "pc_loader.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------------- Native libmatched_game.a declarations ------------------ */
extern float   math_scalar_util(float x);
extern float   math_scalar_util_1(float x, float y);
extern float   math_acos_via_asin_complement(float x);
extern float   float_fmod_wrap(float a, float b);
extern void    hal_MtxInverse(float *dst, float *src);
extern void    quat_rotate_vector(float *q, float *v, float *out);
extern void    matrix_to_quat(void *mat, float *q);
extern void    quat_slerp_step(float *q0, float *q1, float t, float *out);
extern void    quat_to_matrix_convert(float *q, float *m);
extern void    hal_QuatMul(float *a, float *b, float *out);
extern float   hal_VecNormalize(float *v);
extern float   three_component_dot_product(void *a, void *b);
extern float   hal_VecCross2D(void *a, void *b);
extern void    mtx34_to_fixed_rsp(void *dst, void *src);
extern void    sincos_rotate_buffer_scaled(float *dst, float deg);
extern void    hal_MtxRotateVector(const float *m, const float *v, float *out);
extern void    hal_SplineEval(const void *spline, float t, float *out);

extern void    pose_set_euler(void *dst, float rx, float ry, float rz);
extern void    Frame_GetEuler(void *frame, void *out);
extern void    basis_orthonormalize(void *frame);
extern void    pose_orthonormalize_clamp(void *obj);
extern int32_t Box_ContainsPoint(void *pt, void *box, int32_t mode);

extern void    quicksort_f32_s32_pairs(float *keys, uint16_t *ids, int32_t lo, int32_t hi);
extern int32_t pose_point_in_xz_cone(void *frame, float dist, float cosAng, void *pt);
extern int32_t ray_point_in_cone(void *frame, float dist, float cosAng, void *pt, float *outDist);
extern float   pose_angle_and_axis_to_point(void *frame, void *pt, void *axisOut);
extern float   pose_angle_axis_dist_to_point(void *frame, void *pt, void *axisOut, float *distOut);
extern void    ai_predict_target_pos(void *shooter, void *target, float speed, void *out);
extern int32_t L3d_CheckZone(void *body, float dt, uint16_t *zones);

extern int32_t Script_SetFlag(int32_t idx, uint8_t val);
extern int32_t Script_GetFlag(int32_t idx);
extern int32_t Script_SetCounter(int32_t idx, int32_t val);
extern int32_t Script_AddCounter(int32_t idx, int32_t delta);
extern int32_t Script_GetCounter(int32_t idx);
extern float   Script_SetTimer(int32_t idx, float val);
extern float   Script_GetTimer(int32_t idx);
extern void    Script_SetObjectiveBit(int32_t idx, int32_t val);
extern void    Script_SetBonusBit(int32_t idx);

extern float   World_GetHeight(float x, float z, void *cache, void *out);
extern float   World_GetHeightEx(float x, float z, void *cache, void *out);
extern int32_t World_GetSurfaceType(float x, float z, void *cache);
extern int32_t World_LineOfSight(void *from, void *delta, void *cache, void *out);

/* ---------------- Scratch & RDRAM helpers -------------------------------- */
#define SCRATCH_VA  0x80700000u
#define STACK_VA    0x807F8000u

static uint8_t *g_be_rdram = NULL; /* word-swapped BE RDRAM for N64Recomp */
static uint8_t *g_le_rdram = NULL; /* pc_guestmem 0x80000000 base */

static uint64_t g_rng = 0x9E3779B97F4A7C15ull;
static uint32_t rng_u32(void) {
    uint64_t x = g_rng;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    g_rng = x;
    return (uint32_t)((x * 0x2545F4914F6CDD1Dull) >> 32);
}
static float rng_f32(float lo, float hi) {
    float u = (float)(rng_u32() >> 8) * (1.0f / 16777216.0f);
    return lo + u * (hi - lo);
}
static uint32_t f2u(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float    u2f(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

static inline void be_wr32(uint32_t va, uint32_t val) {
    uint8_t *rdram = g_be_rdram;
    MEM_W(0, (gpr)va) = (int32_t)val;
}
static inline uint32_t be_rd32(uint32_t va) {
    uint8_t *rdram = g_be_rdram;
    return (uint32_t)MEM_W(0, (gpr)va);
}
static inline void be_wr16(uint32_t va, uint16_t val) {
    uint8_t *rdram = g_be_rdram;
    MEM_HU(0, (gpr)va) = val;
}
static inline uint16_t be_rd16(uint32_t va) {
    uint8_t *rdram = g_be_rdram;
    return MEM_HU(0, (gpr)va);
}
static inline void be_wr8(uint32_t va, uint8_t val) {
    uint8_t *rdram = g_be_rdram;
    MEM_BU(0, (gpr)va) = val;
}
static inline uint8_t be_rd8(uint32_t va) {
    uint8_t *rdram = g_be_rdram;
    return MEM_BU(0, (gpr)va);
}
static inline void be_wr_f32(uint32_t va, float f) { be_wr32(va, f2u(f)); }
static inline float be_rd_f32(uint32_t va) { return u2f(be_rd32(va)); }

static inline void le_wr_f32(uint32_t va, float f) {
    memcpy(g_le_rdram + (va & 0x1FFFFFFFu), &f, 4);
}
static inline float le_rd_f32(uint32_t va) {
    float f;
    memcpy(&f, g_le_rdram + (va & 0x1FFFFFFFu), 4);
    return f;
}
static inline void le_wr32(uint32_t va, uint32_t v) {
    memcpy(g_le_rdram + (va & 0x1FFFFFFFu), &v, 4);
}
static inline uint32_t le_rd32(uint32_t va) {
    uint32_t v;
    memcpy(&v, g_le_rdram + (va & 0x1FFFFFFFu), 4);
    return v;
}
static inline void le_wr16(uint32_t va, uint16_t v) {
    memcpy(g_le_rdram + (va & 0x1FFFFFFFu), &v, 2);
}
static inline uint16_t le_rd16(uint32_t va) {
    uint16_t v;
    memcpy(&v, g_le_rdram + (va & 0x1FFFFFFFu), 2);
    return v;
}
static inline void both_wr_f32(uint32_t va, float f) { be_wr_f32(va, f); le_wr_f32(va, f); }
static inline void both_wr_f32_arr(uint32_t va, const float *a, int n) {
    for (int i = 0; i < n; i++) both_wr_f32(va + (uint32_t)i * 4u, a[i]);
}
static inline void both_zero(uint32_t va, uint32_t bytes) {
    memset(g_le_rdram + (va & 0x1FFFFFFFu), 0, bytes);
    for (uint32_t i = 0; i < bytes; i++) be_wr8(va + i, 0);
}

static int f32_close(float a, float b, float abs_tol, float rel_tol) {
    if (isnan(a) && isnan(b)) return 1;
    if (isnan(a) || isnan(b)) return 0;
    if (isinf(a) && isinf(b)) return (a > 0) == (b > 0);
    float d = fabsf(a - b);
    float m = fmaxf(fabsf(a), fabsf(b));
    return d <= abs_tol + rel_tol * m;
}

static void ctx_init(recomp_context *ctx) {
    memset(ctx, 0, sizeof(*ctx));
    /* In N64Recomp, f_odd[(reg-1)*2] aliases ctx->f{reg}.u32l (odd FPRs in FR=1 mode). */
    ctx->f_odd = &ctx->f1.u32l;
    ctx->r29 = (gpr)(int32_t)STACK_VA;
}

static void rand_unit_quat(float q[4]) {
    float x = rng_f32(-1.0f, 1.0f), y = rng_f32(-1.0f, 1.0f);
    float z = rng_f32(-1.0f, 1.0f), w = rng_f32(-1.0f, 1.0f);
    float len = sqrtf(x*x + y*y + z*z + w*w);
    if (len < 1e-5f) { q[0]=0; q[1]=0; q[2]=0; q[3]=1; return; }
    q[0]=x/len; q[1]=y/len; q[2]=z/len; q[3]=w/len;
}

/* Load raw big-endian file into g_be_rdram with 32-bit word byte-swap (N64Recomp layout) */
static int load_be_file_into_recomp(const char *path, uint32_t dst_phys, size_t max_bytes) {
    FILE *f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "open %s failed\n", path); return -1; }
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz <= 0) { fclose(f); return -1; }
    if ((size_t)sz > max_bytes) sz = (long)max_bytes;
    uint8_t *tmp = (uint8_t *)malloc((size_t)sz);
    if (!tmp || fread(tmp, 1, (size_t)sz, f) != (size_t)sz) { free(tmp); fclose(f); return -1; }
    fclose(f);
    size_t words = (size_t)sz / 4u;
    for (size_t i = 0; i < words; i++) {
        uint32_t w = ((uint32_t)tmp[i*4+0] << 24) | ((uint32_t)tmp[i*4+1] << 16) |
                     ((uint32_t)tmp[i*4+2] << 8)  | ((uint32_t)tmp[i*4+3]);
        memcpy(g_be_rdram + dst_phys + i*4, &w, 4);
    }
    free(tmp);
    return (int)sz;
}

/* Load raw LE RDRAM snapshot into g_le_rdram (0x80000000) */
static int load_le_file_into_guest(const char *path, uint32_t dst_phys, size_t max_bytes) {
    FILE *f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "open %s failed\n", path); return -1; }
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz <= 0) { fclose(f); return -1; }
    if ((size_t)sz > max_bytes) sz = (long)max_bytes;
    size_t rd = fread(g_le_rdram + dst_phys, 1, (size_t)sz, f);
    fclose(f);
    return (rd == (size_t)sz) ? (int)sz : -1;
}

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

typedef struct {
    const char *name;
    int iters;
    int fails;
    double max_err;
    double sec;
} FuzzStat;

static FuzzStat g_stats[64];
static int g_nstats = 0;
static int g_total_fails = 0;

static void record_stat(const char *name, int iters, int fails, double max_err, double t0) {
    double dt = now_sec() - t0;
    FuzzStat *s = &g_stats[g_nstats++];
    s->name = name;
    s->iters = iters;
    s->fails = fails;
    s->max_err = max_err;
    s->sec = dt;
    g_total_fails += fails;
    printf("  [%s] %-32s %6d iters  fails=%-4d  max_err=%.2e  (%.0f calls/s)\n",
           fails == 0 ? "PASS" : "FAIL", name, iters, fails, max_err,
           dt > 0.0 ? (double)iters / dt : 0.0);
}

/* ========================================================================= */
/*                           FUZZ SUITES                                     */
/* ========================================================================= */

static void fuzz_math_lib(void) {
    recomp_context ctx;
    int N = 10000;

    /* 1. math_scalar_util (asin approx) */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        const float edges[] = { 0.0f, -0.0f, 1.0f, -1.0f, 0.5f, -0.5f, 0.99999f, -0.99999f, 1e-6f, -1e-6f, 0.70710678f };
        for (int i = 0; i < N; i++) {
            float x = (i < (int)(sizeof(edges)/sizeof(edges[0]))) ? edges[i] : rng_f32(-1.0f, 1.0f);
            ctx_init(&ctx); ctx.f12.fl = x;
            recomp_math_scalar_util(g_be_rdram, &ctx);
            float r = ctx.f0.fl;
            float n = math_scalar_util(x);
            double e = fabs((double)r - (double)n);
            if (e > merr) merr = e;
            if (!f32_close(r, n, 1e-5f, 1e-5f)) {
                if (fails < 3) printf("    DIFF math_scalar_util(%.7g): recomp=%.7g native=%.7g\n", x, r, n);
                fails++;
            }
        }
        record_stat("math_scalar_util", N, fails, merr, t0);
    }

    /* 2. math_scalar_util_1 (atan2 approx) */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        for (int i = 0; i < N; i++) {
            float y = (i == 0) ? 0.0f : (i == 1 ? 1.0f : (i == 2 ? -1.0f : rng_f32(-100.0f, 100.0f)));
            float x = (i == 0) ? 1.0f : (i == 1 ? 0.0f : (i == 2 ? 0.0f : rng_f32(-100.0f, 100.0f)));
            ctx_init(&ctx); ctx.f12.fl = y; ctx.f14.fl = x;
            recomp_math_scalar_util_1(g_be_rdram, &ctx);
            float r = ctx.f0.fl;
            float n = math_scalar_util_1(y, x);
            double e = fabs((double)r - (double)n);
            if (e > merr) merr = e;
            if (!f32_close(r, n, 1e-5f, 1e-5f)) {
                if (fails < 3) printf("    DIFF math_scalar_util_1(%.6g,%.6g): recomp=%.7g native=%.7g\n", y, x, r, n);
                fails++;
            }
        }
        record_stat("math_scalar_util_1", N, fails, merr, t0);
    }

    /* 3. math_acos_via_asin_complement */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        for (int i = 0; i < N; i++) {
            float x = rng_f32(-1.0f, 1.0f);
            ctx_init(&ctx); ctx.f12.fl = x;
            recomp_math_acos_via_asin_complement(g_be_rdram, &ctx);
            float r = ctx.f0.fl;
            float n = math_acos_via_asin_complement(x);
            double e = fabs((double)r - (double)n);
            if (e > merr) merr = e;
            if (!f32_close(r, n, 1e-5f, 1e-5f)) fails++;
        }
        record_stat("math_acos_via_asin_complement", N, fails, merr, t0);
    }

    /* 4. float_fmod_wrap */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        for (int i = 0; i < N; i++) {
            float a = rng_f32(-1000.0f, 1000.0f);
            float b = rng_f32(0.5f, 360.0f);
            ctx_init(&ctx); ctx.f12.fl = a; ctx.f14.fl = b;
            recomp_float_fmod_wrap(g_be_rdram, &ctx);
            float r = ctx.f0.fl;
            float n = float_fmod_wrap(a, b);
            double e = fabs((double)r - (double)n);
            if (e > merr) merr = e;
            if (!f32_close(r, n, 1e-4f, 1e-5f)) {
                if (fails < 3) printf("    DIFF float_fmod_wrap(%.6g,%.6g): recomp=%.7g native=%.7g\n", a, b, r, n);
                fails++;
            }
        }
        record_stat("float_fmod_wrap", N, fails, merr, t0);
    }

    /* 5. hal_MtxInverse */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t src_va = SCRATCH_VA, dst_va = SCRATCH_VA + 0x100;
        for (int i = 0; i < N; i++) {
            float q[4], m[12];
            rand_unit_quat(q);
            quat_to_matrix_convert(q, m);
            m[9] = rng_f32(-500.0f, 500.0f);
            m[10] = rng_f32(-500.0f, 500.0f);
            m[11] = rng_f32(-500.0f, 500.0f);
            both_wr_f32_arr(src_va, m, 12);
            both_zero(dst_va, 48);
            ctx_init(&ctx); ctx.r4 = (gpr)(int32_t)dst_va; ctx.r5 = (gpr)(int32_t)src_va;
            recomp_hal_MtxInverse(g_be_rdram, &ctx);
            hal_MtxInverse((float *)(g_le_rdram + (dst_va & 0x1FFFFFFFu)),
                           (float *)(g_le_rdram + (src_va & 0x1FFFFFFFu)));
            int bad = 0;
            for (int k = 0; k < 12; k++) {
                float r = be_rd_f32(dst_va + k*4), n = le_rd_f32(dst_va + k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-4f, 1e-4f)) bad = 1;
            }
            if (bad) fails++;
        }
        record_stat("hal_MtxInverse", N, fails, merr, t0);
    }

    /* 6. quat_rotate_vector */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t q_va = SCRATCH_VA, v_va = SCRATCH_VA + 0x40, o_va = SCRATCH_VA + 0x80;
        for (int i = 0; i < N; i++) {
            float q[4], v[3];
            rand_unit_quat(q);
            v[0]=rng_f32(-100,100); v[1]=rng_f32(-100,100); v[2]=rng_f32(-100,100);
            both_wr_f32_arr(q_va, q, 4);
            both_wr_f32_arr(v_va, v, 3);
            both_zero(o_va, 12);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)q_va; ctx.r5=(gpr)(int32_t)v_va; ctx.r6=(gpr)(int32_t)o_va;
            recomp_quat_rotate_vector(g_be_rdram, &ctx);
            quat_rotate_vector((float *)(g_le_rdram+(q_va&0x1FFFFFFFu)),
                               (float *)(g_le_rdram+(v_va&0x1FFFFFFFu)),
                               (float *)(g_le_rdram+(o_va&0x1FFFFFFFu)));
            for (int k = 0; k < 3; k++) {
                float r = be_rd_f32(o_va+k*4), n = le_rd_f32(o_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-4f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("quat_rotate_vector", N, fails, merr, t0);
    }

    /* 7. matrix_to_quat */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t m_va = SCRATCH_VA, q_va = SCRATCH_VA + 0x80;
        for (int i = 0; i < N; i++) {
            float q_in[4], m[12];
            rand_unit_quat(q_in);
            quat_to_matrix_convert(q_in, m);
            both_wr_f32_arr(m_va, m, 12);
            both_zero(q_va, 16);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)m_va; ctx.r5=(gpr)(int32_t)q_va;
            recomp_matrix_to_quat(g_be_rdram, &ctx);
            matrix_to_quat(g_le_rdram+(m_va&0x1FFFFFFFu), (float *)(g_le_rdram+(q_va&0x1FFFFFFFu)));
            for (int k = 0; k < 4; k++) {
                float r = be_rd_f32(q_va+k*4), n = le_rd_f32(q_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-4f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("matrix_to_quat", N, fails, merr, t0);
    }

    /* 8. quat_slerp_step */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t q0_va = SCRATCH_VA, q1_va = SCRATCH_VA+0x40, o_va = SCRATCH_VA+0x80;
        for (int i = 0; i < N; i++) {
            float q0[4], q1[4];
            rand_unit_quat(q0);
            if (i % 10 == 0) { memcpy(q1, q0, 16); } /* near-identical branch */
            else rand_unit_quat(q1);
            float t = rng_f32(0.0f, 1.0f);
            both_wr_f32_arr(q0_va, q0, 4);
            both_wr_f32_arr(q1_va, q1, 4);
            both_zero(o_va, 16);
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)q0_va;
            ctx.r5 = (gpr)(int32_t)q1_va;
            ctx.r6 = (gpr)(int32_t)f2u(t);
            ctx.r7 = (gpr)(int32_t)o_va;
            recomp_quat_slerp_step(g_be_rdram, &ctx);
            quat_slerp_step((float *)(g_le_rdram+(q0_va&0x1FFFFFFFu)),
                            (float *)(g_le_rdram+(q1_va&0x1FFFFFFFu)),
                            t, (float *)(g_le_rdram+(o_va&0x1FFFFFFFu)));
            for (int k = 0; k < 4; k++) {
                float r = be_rd_f32(o_va+k*4), n = le_rd_f32(o_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-4f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("quat_slerp_step", N, fails, merr, t0);
    }

    /* 9. quat_to_matrix_convert */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t q_va = SCRATCH_VA, m_va = SCRATCH_VA+0x40;
        for (int i = 0; i < N; i++) {
            float q[4]; rand_unit_quat(q);
            both_wr_f32_arr(q_va, q, 4); both_zero(m_va, 48);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)q_va; ctx.r5=(gpr)(int32_t)m_va;
            recomp_quat_to_matrix_convert(g_be_rdram, &ctx);
            quat_to_matrix_convert((float *)(g_le_rdram+(q_va&0x1FFFFFFFu)), (float *)(g_le_rdram+(m_va&0x1FFFFFFFu)));
            for (int k = 0; k < 12; k++) {
                float r = be_rd_f32(m_va+k*4), n = le_rd_f32(m_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-5f, 1e-5f)) { fails++; break; }
            }
        }
        record_stat("quat_to_matrix_convert", N, fails, merr, t0);
    }

    /* 10. hal_QuatMul */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t a_va = SCRATCH_VA, b_va = SCRATCH_VA+0x40, o_va = SCRATCH_VA+0x80;
        for (int i = 0; i < N; i++) {
            float a[4], b[4]; rand_unit_quat(a); rand_unit_quat(b);
            both_wr_f32_arr(a_va, a, 4); both_wr_f32_arr(b_va, b, 4); both_zero(o_va, 16);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)a_va; ctx.r5=(gpr)(int32_t)b_va; ctx.r6=(gpr)(int32_t)o_va;
            recomp_hal_QuatMul(g_be_rdram, &ctx);
            hal_QuatMul((float *)(g_le_rdram+(a_va&0x1FFFFFFFu)),
                        (float *)(g_le_rdram+(b_va&0x1FFFFFFFu)),
                        (float *)(g_le_rdram+(o_va&0x1FFFFFFFu)));
            for (int k = 0; k < 4; k++) {
                float r = be_rd_f32(o_va+k*4), n = le_rd_f32(o_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-5f, 1e-5f)) { fails++; break; }
            }
        }
        record_stat("hal_QuatMul", N, fails, merr, t0);
    }

    /* 11. hal_VecNormalize */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t v_va = SCRATCH_VA;
        for (int i = 0; i < N; i++) {
            float v[3];
            if (i == 0) { v[0]=0; v[1]=0; v[2]=0; }
            else { v[0]=rng_f32(-100,100); v[1]=rng_f32(-100,100); v[2]=rng_f32(-100,100); }
            both_wr_f32_arr(v_va, v, 3);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)v_va;
            recomp_hal_VecNormalize(g_be_rdram, &ctx);
            float rl = ctx.f0.fl;
            float nl = hal_VecNormalize((float *)(g_le_rdram+(v_va&0x1FFFFFFFu)));
            int bad = !f32_close(rl, nl, 1e-5f, 1e-5f);
            for (int k = 0; k < 3; k++) {
                float r = be_rd_f32(v_va+k*4), n = le_rd_f32(v_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-5f, 1e-5f)) bad = 1;
            }
            if (bad) fails++;
        }
        record_stat("hal_VecNormalize", N, fails, merr, t0);
    }

    /* 12. three_component_dot_product & 13. hal_VecCross2D */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t a_va = SCRATCH_VA, b_va = SCRATCH_VA+0x40;
        for (int i = 0; i < N; i++) {
            float a[3] = {rng_f32(-100,100), rng_f32(-100,100), rng_f32(-100,100)};
            float b[3] = {rng_f32(-100,100), rng_f32(-100,100), rng_f32(-100,100)};
            both_wr_f32_arr(a_va, a, 3); both_wr_f32_arr(b_va, b, 3);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)a_va; ctx.r5=(gpr)(int32_t)b_va;
            recomp_three_component_dot_product(g_be_rdram, &ctx);
            float r = ctx.f0.fl;
            float n = three_component_dot_product(g_le_rdram+(a_va&0x1FFFFFFFu), g_le_rdram+(b_va&0x1FFFFFFFu));
            double e = fabs((double)r - (double)n);
            if (e > merr) merr = e;
            if (!f32_close(r, n, 1e-3f, 1e-5f)) fails++;
        }
        record_stat("three_component_dot_product", N, fails, merr, t0);
    }
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t a_va = SCRATCH_VA, b_va = SCRATCH_VA+0x40;
        for (int i = 0; i < N; i++) {
            float a[2] = {rng_f32(-100,100), rng_f32(-100,100)};
            float b[2] = {rng_f32(-100,100), rng_f32(-100,100)};
            both_wr_f32_arr(a_va, a, 2); both_wr_f32_arr(b_va, b, 2);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)a_va; ctx.r5=(gpr)(int32_t)b_va;
            recomp_hal_VecCross2D(g_be_rdram, &ctx);
            float r = ctx.f0.fl;
            float n = hal_VecCross2D(g_le_rdram+(a_va&0x1FFFFFFFu), g_le_rdram+(b_va&0x1FFFFFFFu));
            double e = fabs((double)r - (double)n);
            if (e > merr) merr = e;
            if (!f32_close(r, n, 1e-3f, 1e-5f)) fails++;
        }
        record_stat("hal_VecCross2D", N, fails, merr, t0);
    }

    /* 14. mtx34_to_fixed_rsp (32x s16 RSP fixed-point matrix — high-value endianness check!) */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t src_va = SCRATCH_VA, dst_va = SCRATCH_VA + 0x80;
        for (int i = 0; i < N; i++) {
            float m[12];
            for (int k = 0; k < 9; k++) m[k] = rng_f32(-10.0f, 10.0f);
            for (int k = 9; k < 12; k++) m[k] = rng_f32(-100.0f, 100.0f);
            both_wr_f32_arr(src_va, m, 12);
            both_zero(dst_va, 64);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)dst_va; ctx.r5=(gpr)(int32_t)src_va;
            recomp_mtx34_to_fixed_rsp(g_be_rdram, &ctx);
            mtx34_to_fixed_rsp(g_le_rdram+(dst_va&0x1FFFFFFFu), g_le_rdram+(src_va&0x1FFFFFFFu));
            int bad = 0;
            for (int k = 0; k < 32; k++) {
                uint16_t r = be_rd16(dst_va + (uint32_t)k*2u);
                uint16_t n = le_rd16(dst_va + (uint32_t)k*2u);
                if (r != n) {
                    int diff = abs((int)(int16_t)r - (int)(int16_t)n);
                    if (diff > 1) {
                        if (fails < 3) printf("    DIFF mtx34_to_fixed_rsp[%d]: recomp=0x%04x native=0x%04x\n", k, r, n);
                        bad = 1;
                    }
                    if (diff > merr) merr = diff;
                }
            }
            if (bad) fails++;
        }
        record_stat("mtx34_to_fixed_rsp", N, fails, merr, t0);
    }

    /* 15. sincos_rotate_buffer_scaled */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t m_va = SCRATCH_VA;
        for (int i = 0; i < N; i++) {
            float q[4], m[12]; rand_unit_quat(q); quat_to_matrix_convert(q, m);
            float deg = rng_f32(-720.0f, 720.0f);
            both_wr_f32_arr(m_va, m, 12);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)m_va; ctx.r5=(gpr)(int32_t)f2u(deg);
            recomp_sincos_rotate_buffer_scaled(g_be_rdram, &ctx);
            sincos_rotate_buffer_scaled((float *)(g_le_rdram+(m_va&0x1FFFFFFFu)), deg);
            for (int k = 0; k < 12; k++) {
                float r = be_rd_f32(m_va+k*4), n = le_rd_f32(m_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-4f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("sincos_rotate_buffer_scaled", N, fails, merr, t0);
    }

    /* 15b. hal_MtxRotateVector (retail MIPS ASM vs pc_hle_rs_asm.c) */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t m_va = SCRATCH_VA, v_va = SCRATCH_VA + 0x40, o_va = SCRATCH_VA + 0x80;
        for (int i = 0; i < N; i++) {
            float m[12], v[3];
            for (int k = 0; k < 12; k++) m[k] = rng_f32(-5.0f, 5.0f);
            for (int k = 0; k < 3; k++) v[k] = rng_f32(-100.0f, 100.0f);
            both_wr_f32_arr(m_va, m, 12); both_wr_f32_arr(v_va, v, 3); both_zero(o_va, 12);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)m_va; ctx.r5=(gpr)(int32_t)v_va; ctx.r6=(gpr)(int32_t)o_va;
            recomp_hal_MtxRotateVector(g_be_rdram, &ctx);
            hal_MtxRotateVector((const float *)(g_le_rdram+(m_va&0x1FFFFFFFu)),
                                (const float *)(g_le_rdram+(v_va&0x1FFFFFFFu)),
                                (float *)(g_le_rdram+(o_va&0x1FFFFFFFu)));
            for (int k = 0; k < 3; k++) {
                float r = be_rd_f32(o_va+k*4), n = le_rd_f32(o_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-4f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("hal_MtxRotateVector(ASM)", N, fails, merr, t0);
    }

    /* 15c. hal_SplineEval (Catmull-Rom flight path spline: retail MIPS ASM vs pc_hle_rs_asm.c) */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t sp_va = SCRATCH_VA, pts_va = SCRATCH_VA + 0x40, knots_va = SCRATCH_VA + 0x400, out_va = SCRATCH_VA + 0x600;
        for (int i = 0; i < N; i++) {
            int count = 4 + (int)(rng_u32() % 12u); /* 4..15 control points */
            be_wr32(sp_va + 0, (uint32_t)count); le_wr32(sp_va + 0, (uint32_t)count);
            be_wr32(sp_va + 4, pts_va);          le_wr32(sp_va + 4, pts_va);
            be_wr32(sp_va + 8, knots_va);        le_wr32(sp_va + 8, knots_va);
            for (int k = 0; k < count * 3; k++) both_wr_f32(pts_va + (uint32_t)k*4u, rng_f32(-500, 500));
            float kt = 0.0f, last_kt = 0.0f;
            for (int k = 0; k < count - 2; k++) {
                both_wr_f32(knots_va + (uint32_t)k*4u, kt);
                last_kt = kt;
                kt += rng_f32(0.5f, 5.0f);
            }
            /* Retail MIPS ASM hal_SplineEval compares non-negative IEEE-754 knots via signed int slt */
            float t = rng_f32(0.0f, last_kt);
            both_zero(out_va, 12);
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)sp_va;
            ctx.r5 = (gpr)(int32_t)f2u(t);
            ctx.r6 = (gpr)(int32_t)out_va;
            recomp_hal_SplineEval(g_be_rdram, &ctx);
            hal_SplineEval(g_le_rdram+(sp_va&0x1FFFFFFFu), t, (float *)(g_le_rdram+(out_va&0x1FFFFFFFu)));
            for (int k = 0; k < 3; k++) {
                float r = be_rd_f32(out_va+k*4), n = le_rd_f32(out_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-2f, 1e-4f)) {
                    if (fails < 3) printf("    DIFF hal_SplineEval(cnt=%d t=%.3f)[%d]: recomp=%.5f native=%.5f\n", count, t, k, r, n);
                    fails++; break;
                }
            }
        }
        record_stat("hal_SplineEval(ASM)", N, fails, merr, t0);
    }
}

static void fuzz_pose_math(void) {
    recomp_context ctx;
    int N = 10000;

    /* 16. pose_set_euler */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t dst_va = SCRATCH_VA;
        for (int i = 0; i < N; i++) {
            float rx = rng_f32(-180,180), ry = rng_f32(-180,180), rz = rng_f32(-180,180);
            both_zero(dst_va, 0x30);
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)dst_va;
            ctx.r5 = (gpr)(int32_t)f2u(rx);
            ctx.r6 = (gpr)(int32_t)f2u(ry);
            ctx.r7 = (gpr)(int32_t)f2u(rz);
            recomp_pose_set_euler(g_be_rdram, &ctx);
            pose_set_euler(g_le_rdram+(dst_va&0x1FFFFFFFu), rx, ry, rz);
            for (int k = 3; k < 9; k++) {
                float r = be_rd_f32(dst_va+k*4), n = le_rd_f32(dst_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-4f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("pose_set_euler", N, fails, merr, t0);
    }

    /* 17. Frame_GetEuler */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t fr_va = SCRATCH_VA, out_va = SCRATCH_VA + 0x80;
        for (int i = 0; i < N; i++) {
            float q[4], m[12], fr[12];
            rand_unit_quat(q);
            quat_to_matrix_convert(q, m);
            for (int k = 0; k < 9; k++) fr[k] = m[k];
            fr[9]=0; fr[10]=0; fr[11]=0;
            both_wr_f32_arr(fr_va, fr, 12);
            both_zero(out_va, 12);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)fr_va; ctx.r5=(gpr)(int32_t)out_va;
            recomp_Frame_GetEuler(g_be_rdram, &ctx);
            Frame_GetEuler(g_le_rdram+(fr_va&0x1FFFFFFFu), g_le_rdram+(out_va&0x1FFFFFFFu));
            for (int k = 0; k < 3; k++) {
                float r = be_rd_f32(out_va+k*4), n = le_rd_f32(out_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 5e-3f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("Frame_GetEuler", N, fails, merr, t0);
    }

    /* 18. basis_orthonormalize */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t fr_va = SCRATCH_VA;
        for (int i = 0; i < N; i++) {
            float fr[9];
            for (int k = 0; k < 9; k++) fr[k] = rng_f32(-5.0f, 5.0f);
            both_wr_f32_arr(fr_va, fr, 9);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)fr_va;
            recomp_basis_orthonormalize(g_be_rdram, &ctx);
            basis_orthonormalize(g_le_rdram+(fr_va&0x1FFFFFFFu));
            for (int k = 0; k < 9; k++) {
                float r = be_rd_f32(fr_va+k*4), n = le_rd_f32(fr_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-4f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("basis_orthonormalize", N, fails, merr, t0);
    }

    /* 18b. pose_orthonormalize_clamp */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        uint32_t obj_va = SCRATCH_VA;
        for (int i = 0; i < N; i++) {
            float buf[9];
            for (int k = 0; k < 9; k++) buf[k] = (i % 8 == 0 && k == 3) ? 1e-8f : rng_f32(-3.0f, 3.0f);
            both_wr_f32_arr(obj_va, buf, 9);
            ctx_init(&ctx); ctx.r4=(gpr)(int32_t)obj_va;
            recomp_pose_orthonormalize_clamp(g_be_rdram, &ctx);
            pose_orthonormalize_clamp(g_le_rdram+(obj_va&0x1FFFFFFFu));
            for (int k = 3; k < 9; k++) {
                float r = be_rd_f32(obj_va+k*4), n = le_rd_f32(obj_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-4f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("pose_orthonormalize_clamp", N, fails, merr, t0);
    }

    /* 19. Box_ContainsPoint */
    {
        double t0 = now_sec();
        int fails = 0;
        uint32_t pt_va = SCRATCH_VA, box_va = SCRATCH_VA + 0x40;
        for (int i = 0; i < N; i++) {
            float pt[3] = {rng_f32(-50,50), rng_f32(-50,50), rng_f32(-50,50)};
            both_wr_f32_arr(pt_va, pt, 3);
            both_zero(box_va, 0x40);
            both_wr_f32(box_va + 0x10, rng_f32(-40, 20));
            both_wr_f32(box_va + 0x14, rng_f32(-40, 20));
            both_wr_f32(box_va + 0x18, rng_f32(-40, 20));
            both_wr_f32(box_va + 0x28, rng_f32(1, 50));
            both_wr_f32(box_va + 0x2C, rng_f32(1, 50));
            both_wr_f32(box_va + 0x30, rng_f32(1, 50));
            int32_t mode = i & 1;
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)pt_va;
            ctx.r5 = (gpr)(int32_t)box_va;
            ctx.r6 = (gpr)mode;
            recomp_Box_ContainsPoint(g_be_rdram, &ctx);
            int32_t r = (int32_t)ctx.r2;
            int32_t n = Box_ContainsPoint(g_le_rdram+(pt_va&0x1FFFFFFFu), g_le_rdram+(box_va&0x1FFFFFFFu), mode);
            if (r != n) fails++;
        }
        record_stat("Box_ContainsPoint", N, fails, 0.0, t0);
    }
}

static void fuzz_ai_targeting(void) {
    recomp_context ctx;

    /* 20. quicksort_f32_s32_pairs (tests u16 BE/LE swaps + recursion!) */
    {
        double t0 = now_sec();
        int N = 5000, fails = 0;
        uint32_t keys_va = SCRATCH_VA, ids_va = SCRATCH_VA + 0x200;
        for (int i = 0; i < N; i++) {
            int len = 1 + (int)(rng_u32() % 48u);
            for (int k = 0; k < len; k++) {
                float key = (i % 7 == 0) ? (float)(k % 5) : rng_f32(-1000.0f, 1000.0f);
                uint16_t id = (uint16_t)(0x100 + k);
                both_wr_f32(keys_va + (uint32_t)k * 4u, key);
                be_wr16(ids_va + (uint32_t)k * 2u, id);
                le_wr16(ids_va + (uint32_t)k * 2u, id);
            }
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)keys_va;
            ctx.r5 = (gpr)(int32_t)ids_va;
            ctx.r6 = 0;
            ctx.r7 = (gpr)(int32_t)(len - 1);
            recomp_quicksort_f32_s32_pairs(g_be_rdram, &ctx);
            quicksort_f32_s32_pairs((float *)(g_le_rdram+(keys_va&0x1FFFFFFFu)),
                                    (uint16_t *)(g_le_rdram+(ids_va&0x1FFFFFFFu)),
                                    0, len - 1);
            int bad = 0;
            for (int k = 0; k < len; k++) {
                if (be_rd32(keys_va + k*4) != le_rd32(keys_va + k*4) ||
                    be_rd16(ids_va + k*2) != le_rd16(ids_va + k*2)) {
                    bad = 1; break;
                }
            }
            if (bad) fails++;
        }
        record_stat("quicksort_f32_s32_pairs", N, fails, 0.0, t0);
    }

    /* 21. pose_point_in_xz_cone */
    {
        double t0 = now_sec();
        int N = 10000, fails = 0;
        uint32_t fr_va = SCRATCH_VA, pt_va = SCRATCH_VA + 0x40;
        for (int i = 0; i < N; i++) {
            float fr[6] = { rng_f32(-50,50), rng_f32(-50,50), rng_f32(-50,50),
                            rng_f32(-1,1),   rng_f32(-0.5,0.5), rng_f32(-1,1) };
            if (fabsf(fr[3]) + fabsf(fr[4]) + fabsf(fr[5]) < 0.05f) fr[5] = 1.0f;
            float pt[3] = { fr[0]+rng_f32(-80,80), fr[1]+rng_f32(-20,20), fr[2]+rng_f32(-80,80) };
            float dist = rng_f32(5.0f, 120.0f);
            float cosA = rng_f32(-0.5f, 0.99f);
            both_wr_f32_arr(fr_va, fr, 6);
            both_wr_f32_arr(pt_va, pt, 3);
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)fr_va;
            ctx.r5 = (gpr)(int32_t)f2u(dist);
            ctx.r6 = (gpr)(int32_t)f2u(cosA);
            ctx.r7 = (gpr)(int32_t)pt_va;
            recomp_pose_point_in_xz_cone(g_be_rdram, &ctx);
            int32_t r = (int32_t)ctx.r2;
            int32_t n = pose_point_in_xz_cone(g_le_rdram+(fr_va&0x1FFFFFFFu), dist, cosA, g_le_rdram+(pt_va&0x1FFFFFFFu));
            if (r != n) fails++;
        }
        record_stat("pose_point_in_xz_cone", N, fails, 0.0, t0);
    }

    /* 22. ray_point_in_cone (5 args: 5th arg on MIPS O32 stack at sp+0x10!) */
    {
        double t0 = now_sec(), merr = 0.0;
        int N = 10000, fails = 0;
        uint32_t fr_va = SCRATCH_VA, pt_va = SCRATCH_VA + 0x40, out_va = SCRATCH_VA + 0x80;
        for (int i = 0; i < N; i++) {
            float fr[6] = { rng_f32(-50,50), rng_f32(-50,50), rng_f32(-50,50),
                            rng_f32(-1,1),   rng_f32(-0.5,0.5), rng_f32(-1,1) };
            if (fabsf(fr[3]) + fabsf(fr[4]) + fabsf(fr[5]) < 0.05f) fr[5] = 1.0f;
            float pt[3] = { fr[0]+rng_f32(-80,80), fr[1]+rng_f32(-20,20), fr[2]+rng_f32(-80,80) };
            float dist = rng_f32(5.0f, 120.0f);
            float cosA = rng_f32(-0.5f, 0.99f);
            both_wr_f32_arr(fr_va, fr, 6);
            both_wr_f32_arr(pt_va, pt, 3);
            both_wr_f32(out_va, -1.0f);
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)fr_va;
            ctx.r5 = (gpr)(int32_t)f2u(dist);
            ctx.r6 = (gpr)(int32_t)f2u(cosA);
            ctx.r7 = (gpr)(int32_t)pt_va;
            be_wr32(STACK_VA + 0x10, out_va);
            recomp_ray_point_in_cone(g_be_rdram, &ctx);
            int32_t r = (int32_t)ctx.r2;
            int32_t n = ray_point_in_cone(g_le_rdram+(fr_va&0x1FFFFFFFu), dist, cosA,
                                          g_le_rdram+(pt_va&0x1FFFFFFFu),
                                          (float *)(g_le_rdram+(out_va&0x1FFFFFFFu)));
            float ro = be_rd_f32(out_va), no = le_rd_f32(out_va);
            double e = fabs((double)ro - (double)no);
            if (e > merr) merr = e;
            if (r != n || !f32_close(ro, no, 1e-4f, 1e-4f)) fails++;
        }
        record_stat("ray_point_in_cone", N, fails, merr, t0);
    }

    /* 23. ai_predict_target_pos */
    {
        double t0 = now_sec(), merr = 0.0;
        int N = 10000, fails = 0;
        uint32_t a_va = SCRATCH_VA, b_va = SCRATCH_VA + 0x40, o_va = SCRATCH_VA + 0x80;
        for (int i = 0; i < N; i++) {
            float a[12], b[12];
            for (int k = 0; k < 12; k++) { a[k] = rng_f32(-200,200); b[k] = rng_f32(-200,200); }
            float spd = (i % 20 == 0) ? 0.0f : rng_f32(10.0f, 300.0f);
            both_wr_f32_arr(a_va, a, 12);
            both_wr_f32_arr(b_va, b, 12);
            both_zero(o_va, 12);
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)a_va;
            ctx.r5 = (gpr)(int32_t)b_va;
            ctx.r6 = (gpr)(int32_t)f2u(spd);
            ctx.r7 = (gpr)(int32_t)o_va;
            recomp_ai_predict_target_pos(g_be_rdram, &ctx);
            ai_predict_target_pos(g_le_rdram+(a_va&0x1FFFFFFFu), g_le_rdram+(b_va&0x1FFFFFFFu),
                                  spd, g_le_rdram+(o_va&0x1FFFFFFFu));
            for (int k = 0; k < 3; k++) {
                float r = be_rd_f32(o_va+k*4), n = le_rd_f32(o_va+k*4);
                double e = fabs((double)r - (double)n);
                if (e > merr) merr = e;
                if (!f32_close(r, n, 1e-3f, 1e-4f)) { fails++; break; }
            }
        }
        record_stat("ai_predict_target_pos", N, fails, merr, t0);
    }

    /* 23b. pose_angle_axis_dist_to_point */
    {
        double t0 = now_sec(), merr = 0.0;
        int N = 10000, fails = 0;
        uint32_t fr_va = SCRATCH_VA, pt_va = SCRATCH_VA+0x40, ax_va = SCRATCH_VA+0x80, d_va = SCRATCH_VA+0xC0;
        for (int i = 0; i < N; i++) {
            float fr[6] = { rng_f32(-100,100), rng_f32(-100,100), rng_f32(-100,100),
                            rng_f32(-1,1), rng_f32(-1,1), rng_f32(-1,1) };
            float l = sqrtf(fr[3]*fr[3]+fr[4]*fr[4]+fr[5]*fr[5]);
            if (l < 0.05f) { fr[3]=0; fr[4]=0; fr[5]=1; } else { fr[3]/=l; fr[4]/=l; fr[5]/=l; }
            float pt[3] = { fr[0]+rng_f32(-100,100), fr[1]+rng_f32(-100,100), fr[2]+rng_f32(-100,100) };
            both_wr_f32_arr(fr_va, fr, 6); both_wr_f32_arr(pt_va, pt, 3);
            both_zero(ax_va, 12); both_zero(d_va, 4);
            ctx_init(&ctx);
            ctx.r4=(gpr)(int32_t)fr_va; ctx.r5=(gpr)(int32_t)pt_va;
            ctx.r6=(gpr)(int32_t)ax_va; ctx.r7=(gpr)(int32_t)d_va;
            recomp_pose_angle_axis_dist_to_point(g_be_rdram, &ctx);
            float ra = ctx.f0.fl;
            float na = pose_angle_axis_dist_to_point(g_le_rdram+(fr_va&0x1FFFFFFFu),
                                                     g_le_rdram+(pt_va&0x1FFFFFFFu),
                                                     g_le_rdram+(ax_va&0x1FFFFFFFu),
                                                     (float *)(g_le_rdram+(d_va&0x1FFFFFFFu)));
            double e = fabs((double)ra - (double)na);
            if (e > merr) merr = e;
            int bad = !f32_close(ra, na, 1e-4f, 1e-4f) || !f32_close(be_rd_f32(d_va), le_rd_f32(d_va), 1e-3f, 1e-4f);
            for (int k = 0; k < 3 && !bad; k++) {
                if (!f32_close(be_rd_f32(ax_va+k*4), le_rd_f32(ax_va+k*4), 1e-4f, 1e-4f)) bad = 1;
            }
            if (bad) fails++;
        }
        record_stat("pose_angle_axis_dist_to_point", N, fails, merr, t0);
    }

    /* 23c. L3d_CheckZone (2D cylindrical & 3D spherical trigger zones + u16 hysteresis flags) */
    {
        double t0 = now_sec();
        int N = 10000, fails = 0;
        uint32_t grid_va = SCRATCH_VA, zarr_va = SCRATCH_VA + 0x100, zrec_va = SCRATCH_VA + 0x200;
        uint32_t body_va = SCRATCH_VA + 0x600, list_va = SCRATCH_VA + 0x700;
        /* Point g_TrigGrid (0x801281A8) -> grid_va; grid_va+0x3C -> zarr_va */
        both_zero(grid_va, 0x48);
        be_wr32(0x801281A8u, grid_va); le_wr32(0x801281A8u, grid_va);
        be_wr32(grid_va + 0x3C, zarr_va); le_wr32(grid_va + 0x3C, zarr_va);
        for (int z = 0; z < 8; z++) {
            uint32_t rva = zrec_va + (uint32_t)z * 0x20u;
            be_wr32(zarr_va + (uint32_t)z * 4u, rva);
            le_wr32(zarr_va + (uint32_t)z * 4u, rva);
            both_zero(rva, 0x20);
            /* baseType = 0x10 (outside 0x18..0x19 so pure state transition without Actor_ApplyEventResult) */
            be_wr16(rva + 0, 0x0010u); le_wr16(rva + 0, 0x0010u);
            both_wr_f32(rva + 0x10, (float)(z - 4) * 30.0f);
            both_wr_f32(rva + 0x14, (float)(z % 3) * 15.0f);
            both_wr_f32(rva + 0x18, (float)(4 - z) * 25.0f);
            both_wr_f32(rva + 0x1C, 20.0f + (float)z * 8.0f);
        }
        for (int i = 0; i < N; i++) {
            float body[12];
            for (int k = 0; k < 12; k++) body[k] = rng_f32(-120.0f, 120.0f);
            float dt = rng_f32(0.0f, 0.1f);
            both_wr_f32_arr(body_va, body, 12);
            int cnt = 1 + (int)(rng_u32() % 6u);
            for (int k = 0; k < cnt; k++) {
                uint16_t entry = (uint16_t)((rng_u32() & 7u) | ((rng_u32() & 1u) ? 0x4000u : 0u) | ((rng_u32() & 1u) ? 0x8000u : 0u));
                be_wr16(list_va + (uint32_t)k*2u, entry);
                le_wr16(list_va + (uint32_t)k*2u, entry);
            }
            be_wr16(list_va + (uint32_t)cnt*2u, 0xFFFFu);
            le_wr16(list_va + (uint32_t)cnt*2u, 0xFFFFu);
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)body_va;
            ctx.r5 = (gpr)(int32_t)f2u(dt);
            ctx.r6 = (gpr)(int32_t)list_va;
            recomp_L3d_CheckZone(g_be_rdram, &ctx);
            L3d_CheckZone(g_le_rdram+(body_va&0x1FFFFFFFu), dt, (uint16_t *)(g_le_rdram+(list_va&0x1FFFFFFFu)));
            for (int k = 0; k <= cnt; k++) {
                if (be_rd16(list_va + (uint32_t)k*2u) != le_rd16(list_va + (uint32_t)k*2u)) {
                    fails++; break;
                }
            }
        }
        record_stat("L3d_CheckZone(TriggerZones)", N, fails, 0.0, t0);
    }
}

static void fuzz_script_vm(void) {
    recomp_context ctx;
    int N = 10000, fails = 0;
    double t0 = now_sec(), merr = 0.0;

    /* Zero g_ScriptFlags (0x80129470, 128B), g_GameCounters (0x80128C30, 512B),
     * g_ScriptTimers / g_MissionStats (0x80121748, 0x38B) in BOTH worlds */
    both_zero(0x80129470u, 128);
    both_zero(0x80128C30u, 512);
    both_zero(0x80121748u, 0x38);
    both_zero(0x801296F0u, 256); /* timers region */

    for (int i = 0; i < N; i++) {
        uint32_t op = rng_u32() % 7u;
        if (op == 0) {
            int32_t idx = (int32_t)(rng_u32() % 132u) - 2; /* includes OOB edge cases! */
            uint8_t val = (uint8_t)(rng_u32() & 0xFFu);
            ctx_init(&ctx); ctx.r4=(gpr)idx; ctx.r5=(gpr)val;
            recomp_Script_SetFlag(g_be_rdram, &ctx);
            int32_t r = (int32_t)ctx.r2;
            int32_t n = Script_SetFlag(idx, val);
            if (r != n) fails++;
        } else if (op == 1) {
            int32_t idx = (int32_t)(rng_u32() % 132u) - 2;
            ctx_init(&ctx); ctx.r4=(gpr)idx;
            recomp_Script_GetFlag(g_be_rdram, &ctx);
            int32_t r = (int32_t)ctx.r2;
            int32_t n = Script_GetFlag(idx);
            if (r != n) fails++;
        } else if (op == 2) {
            int32_t idx = (int32_t)(rng_u32() % 132u) - 2;
            int32_t val = (int32_t)rng_u32();
            ctx_init(&ctx); ctx.r4=(gpr)idx; ctx.r5=(gpr)val;
            recomp_Script_SetCounter(g_be_rdram, &ctx);
            int32_t r = (int32_t)ctx.r2;
            int32_t n = Script_SetCounter(idx, val);
            if (r != n) fails++;
        } else if (op == 3) {
            int32_t idx = (int32_t)(rng_u32() % 132u) - 2;
            int32_t d = (int32_t)(rng_u32() % 200u) - 100;
            ctx_init(&ctx); ctx.r4=(gpr)idx; ctx.r5=(gpr)d;
            recomp_Script_AddCounter(g_be_rdram, &ctx);
            int32_t r = (int32_t)ctx.r2;
            int32_t n = Script_AddCounter(idx, d);
            if (r != n) fails++;
        } else if (op == 4) {
            int32_t idx = (int32_t)(rng_u32() % 132u) - 2;
            ctx_init(&ctx); ctx.r4=(gpr)idx;
            recomp_Script_GetCounter(g_be_rdram, &ctx);
            int32_t r = (int32_t)ctx.r2;
            int32_t n = Script_GetCounter(idx);
            if (r != n) fails++;
        } else if (op == 5) {
            int32_t idx = (int32_t)(rng_u32() % 16u);
            float v = rng_f32(0.0f, 600.0f);
            ctx_init(&ctx); ctx.r4=(gpr)idx; ctx.r5=(gpr)(int32_t)f2u(v);
            recomp_Script_SetTimer(g_be_rdram, &ctx);
            float r = ctx.f0.fl;
            float n = Script_SetTimer(idx, v);
            double e = fabs((double)r - (double)n);
            if (e > merr) merr = e;
            if (!f32_close(r, n, 1e-5f, 1e-5f)) fails++;
        } else {
            int32_t idx = (int32_t)(rng_u32() % 16u);
            ctx_init(&ctx); ctx.r4=(gpr)idx;
            recomp_Script_GetTimer(g_be_rdram, &ctx);
            float r = ctx.f0.fl;
            float n = Script_GetTimer(idx);
            double e = fabs((double)r - (double)n);
            if (e > merr) merr = e;
            if (!f32_close(r, n, 1e-5f, 1e-5f)) fails++;
        }
    }
    /* Assert byte-exact ScriptFlags & GameCounters parity */
    for (uint32_t i = 0; i < 128; i++) {
        if (be_rd8(0x80129470u + i) != g_le_rdram[(0x80129470u + i) & 0x1FFFFFFFu]) fails++;
        if (be_rd32(0x80128C30u + i*4) != le_rd32(0x80128C30u + i*4)) fails++;
    }
    record_stat("ScriptVM(Flag/Counter/Timer x7)", N, fails, merr, t0);
}

static void fuzz_live_collision(const char *ares_rdram, const char *pc_rdram) {
    printf("\n=== Live Terrain Snapshot Collision Fuzzing ===\n");
    printf("  Ares BE RDRAM: %s\n  PC   LE RDRAM: %s\n", ares_rdram, pc_rdram);
    if (load_be_file_into_recomp(ares_rdram, 0, RS_RECOMP_RDRAM_BYTES) < 0 ||
        load_le_file_into_guest(pc_rdram, 0, RS_RECOMP_RDRAM_BYTES) < 0) {
        fprintf(stderr, "ERROR: failed to load live RDRAM snapshots\n");
        g_total_fails++;
        return;
    }

    /* Inspect world_hmap @ 0x8011C8E0? Read from both via World_GetHeight directly! */
    /* Query across [-1200, 1200] x [-1200, 1200] (full Mos Eisley map bounds + OOB edges) */
    recomp_context ctx;
    int N = 10000;
    uint32_t hit_va = SCRATCH_VA;
    uint32_t from_va = SCRATCH_VA + 0x80, delta_va = SCRATCH_VA + 0xA0, los_va = SCRATCH_VA + 0xC0;

    /* World_GetHeight */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        for (int i = 0; i < N; i++) {
            float x = rng_f32(-900.0f, 900.0f);
            float z = rng_f32(-900.0f, 900.0f);
            both_zero(hit_va, 24);
            ctx_init(&ctx);
            ctx.f12.fl = x;
            ctx.f14.fl = z;
            ctx.r6 = 0; /* NULL cache */
            ctx.r7 = (gpr)(int32_t)hit_va;
            recomp_World_GetHeight(g_be_rdram, &ctx);
            float rh = ctx.f0.fl;
            float nh = World_GetHeight(x, z, NULL, g_le_rdram+(hit_va&0x1FFFFFFFu));
            double e = fabs((double)rh - (double)nh);
            if (e > merr) merr = e;
            int bad = !f32_close(rh, nh, 1e-3f, 1e-4f);
            for (int k = 0; k < 6 && !bad; k++) {
                float r = be_rd_f32(hit_va+k*4), n = le_rd_f32(hit_va+k*4);
                if (!f32_close(r, n, 1e-3f, 1e-4f)) bad = 1;
            }
            if (bad) {
                if (fails < 5) printf("    DIFF World_GetHeight(%.2f,%.2f): recomp=%.5f native=%.5f\n", x, z, rh, nh);
                fails++;
            }
        }
        record_stat("World_GetHeight(live)", N, fails, merr, t0);
    }

    /* World_GetHeightEx */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0;
        for (int i = 0; i < N; i++) {
            float x = rng_f32(-900.0f, 900.0f);
            float z = rng_f32(-900.0f, 900.0f);
            both_zero(hit_va, 24);
            ctx_init(&ctx);
            ctx.f12.fl = x;
            ctx.f14.fl = z;
            ctx.r6 = 0;
            ctx.r7 = (gpr)(int32_t)hit_va;
            recomp_World_GetHeightEx(g_be_rdram, &ctx);
            float rh = ctx.f0.fl;
            float nh = World_GetHeightEx(x, z, NULL, g_le_rdram+(hit_va&0x1FFFFFFFu));
            double e = fabs((double)rh - (double)nh);
            if (e > merr) merr = e;
            if (!f32_close(rh, nh, 1e-3f, 1e-4f)) {
                if (fails < 5) printf("    DIFF World_GetHeightEx(%.2f,%.2f): recomp=%.5f native=%.5f\n", x, z, rh, nh);
                fails++;
            }
        }
        record_stat("World_GetHeightEx(live)", N, fails, merr, t0);
    }

    /* World_GetSurfaceType */
    {
        double t0 = now_sec();
        int fails = 0;
        for (int i = 0; i < N; i++) {
            float x = rng_f32(-900.0f, 900.0f);
            float z = rng_f32(-900.0f, 900.0f);
            ctx_init(&ctx);
            ctx.f12.fl = x;
            ctx.f14.fl = z;
            ctx.r6 = 0;
            recomp_World_GetSurfaceType(g_be_rdram, &ctx);
            int32_t rs = (int32_t)ctx.r2;
            int32_t ns = World_GetSurfaceType(x, z, NULL);
            if (rs != ns) {
                if (fails < 5) printf("    DIFF World_GetSurfaceType(%.2f,%.2f): recomp=%d native=%d\n", x, z, rs, ns);
                fails++;
            }
        }
        record_stat("World_GetSurfaceType(live)", N, fails, 0.0, t0);
    }

    /* World_LineOfSight */
    {
        double t0 = now_sec(), merr = 0.0;
        int fails = 0, Nlos = 5000;
        for (int i = 0; i < Nlos; i++) {
            float from[3]  = { rng_f32(-600,600), rng_f32(5, 120), rng_f32(-600,600) };
            float delta[3] = { rng_f32(-150,150), rng_f32(-120, 40), rng_f32(-150,150) };
            both_wr_f32_arr(from_va, from, 3);
            both_wr_f32_arr(delta_va, delta, 3);
            both_zero(los_va, 32);
            ctx_init(&ctx);
            ctx.r4 = (gpr)(int32_t)from_va;
            ctx.r5 = (gpr)(int32_t)delta_va;
            ctx.r6 = 0;
            ctx.r7 = (gpr)(int32_t)los_va;
            recomp_World_LineOfSight(g_be_rdram, &ctx);
            int32_t rr = (int32_t)ctx.r2;
            int32_t nr = World_LineOfSight(g_le_rdram+(from_va&0x1FFFFFFFu),
                                           g_le_rdram+(delta_va&0x1FFFFFFFu),
                                           NULL, g_le_rdram+(los_va&0x1FFFFFFFu));
            if (rr != nr) {
                if (fails < 5) printf("    DIFF World_LineOfSight ret: recomp=%d native=%d\n", rr, nr);
                fails++;
            } else if (rr) {
                float rt = be_rd_f32(los_va + 0x18), nt = le_rd_f32(los_va + 0x18);
                double e = fabs((double)rt - (double)nt);
                if (e > merr) merr = e;
                if (!f32_close(rt, nt, 2e-3f, 1e-3f)) {
                    if (fails < 5) printf("    DIFF World_LineOfSight t: recomp=%.5f native=%.5f\n", rt, nt);
                    fails++;
                }
            }
        }
        record_stat("World_LineOfSight(live)", Nlos, fails, merr, t0);
    }
}

int main(int argc, char **argv) {
    const char *flat_bin = NULL;
    const char *rom_path = NULL;
    const char *ares_rdram = NULL;
    const char *pc_rdram = NULL;
    for (int i = 1; i < argc; i++) {
        if (!strncmp(argv[i], "--flat=", 7)) flat_bin = argv[i] + 7;
        else if (!strncmp(argv[i], "--rom=", 6)) rom_path = argv[i] + 6;
        else if (!strncmp(argv[i], "--ares-rdram=", 13)) ares_rdram = argv[i] + 13;
        else if (!strncmp(argv[i], "--pc-rdram=", 11)) pc_rdram = argv[i] + 11;
    }
    if (!flat_bin || !rom_path) {
        fprintf(stderr, "Usage: %s --flat=<rs_flat.bin> --rom=<rs.z64> [--ares-rdram=<be.bin> --pc-rdram=<le.bin>]\n", argv[0]);
        return 2;
    }

    if (pc_guestmem_init() != 0) {
        fprintf(stderr, "ERROR: pc_guestmem_init failed\n");
        return 1;
    }
    {
        FILE *rf = fopen(rom_path, "rb");
        if (!rf) { fprintf(stderr, "ERROR: open %s failed\n", rom_path); return 1; }
        fseek(rf, 0, SEEK_END);
        long rsz = ftell(rf);
        fseek(rf, 0, SEEK_SET);
        uint8_t *rbuf = (uint8_t *)malloc((size_t)rsz);
        if (!rbuf || fread(rbuf, 1, (size_t)rsz, rf) != (size_t)rsz) {
            fclose(rf); free(rbuf); return 1;
        }
        fclose(rf);
        pc_loader_stats_t stats;
        if (pc_loader_load_embedded(rbuf, (size_t)rsz, NULL, 0, &stats) < 0) {
            fprintf(stderr, "ERROR: pc_loader_load_embedded failed\n");
            free(rbuf);
            return 1;
        }
        if (pc_loader_load_overlay(PC_RS_OVL_GAME) < 0) {
            fprintf(stderr, "ERROR: pc_loader_load_overlay(0) failed\n");
            free(rbuf);
            return 1;
        }
        /* Keep rbuf alive if pc_loader references ROM pointer */
    }
    g_le_rdram = (uint8_t *)pc_guest_ptr(0x80000000u);
    g_be_rdram = (uint8_t *)calloc(1, RS_RECOMP_ALLOC_BYTES);
    if (!g_be_rdram) return 1;

    /* Load RODATA/DATA constants from rs_flat.bin into BE RDRAM (native C already has its own RODATA) */
    int loaded = load_be_file_into_recomp(flat_bin, 0, RS_RECOMP_RDRAM_BYTES);
    if (loaded < 0) return 1;

    printf("=== RS64 N64Recomp vs Native C Function-Level Differential Fuzzer ===\n");
    printf("Loaded flat image: %s (%d bytes)\n\n", flat_bin, loaded);

    double wall0 = now_sec();
    printf("--- Math Library (main/math/math_lib.c) ---\n");
    fuzz_math_lib();
    printf("\n--- Pose / Transform / AABB (main/engine/math/pose_math.c) ---\n");
    fuzz_pose_math();
    printf("\n--- AI Targeting & Sorting (ovl0/math/ai_targeting.c) ---\n");
    fuzz_ai_targeting();
    printf("\n--- Script VM State (ovl0/fx/level_objects.c) ---\n");
    fuzz_script_vm();

    if (ares_rdram && pc_rdram) {
        fuzz_live_collision(ares_rdram, pc_rdram);
    }

    double wall = now_sec() - wall0;
    long total_calls = 0;
    for (int i = 0; i < g_nstats; i++) total_calls += g_stats[i].iters;
    printf("\n=== SUMMARY: %d suites, %ld differential calls in %.2fs (%.0f calls/sec) ===\n",
           g_nstats, total_calls, wall, wall > 0.0 ? (double)total_calls / wall : 0.0);
    printf("Total failures: %d (unmapped BE hits: %u, last=0x%08x)\n",
           g_total_fails, g_rs_recomp_unmapped_hits, g_rs_recomp_last_unmapped_va);
    free(g_be_rdram);
    return g_total_fails == 0 ? 0 : 1;
}

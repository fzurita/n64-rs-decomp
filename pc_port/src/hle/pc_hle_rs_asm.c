/* pc_hle_rs_asm.c — Exact host C implementations of RS64's 16 hand-written
 * MIPS assembly routines (which have no matched C translation unit).
 *
 * Verified instruction-by-instruction against decomp/build/rs_game.elf:
 *   0x8000040c  mem_zero_dcache
 *   0x80003b60  Rand_Next
 *   0x80003b90  Rand_Seed
 *   0x80007c20  ftoi_trunc
 *   0x80013268  hal_ShadePolyVertsAsm
 *   0x800137d0  rsp_matrix_pack
 *   0x80013944  c_memcpy
 *   0x800139e8  hal_SplineEval
 *   0x80013c14  hal_MtxMul
 *   0x80013e38  hal_MtxTransformPoint
 *   0x80013ef4  hal_MtxRotateVector
 *   0x80013f98  hal_VecCross
 *   0x8001ea50  coldtbl_SwizzleTexAsm
 *   0x8005f898  coll_SphereRayAsm
 *   0x8005fa34  cutscene_XorDecrypt
 *   0x800918a0  gsm_lpc_weighting_filter
 *   0x80091994  gsm_synthesis_filter_add
 *   0x80091c14  gsm_subframe_synthesis_decode
 *   (plus fmt_vsnprintf & cache/dcache helper aliases)
 */
#include "pc_guestmem.h"
#include "pc_hle.h"

#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static inline void *rs_ptr(const void *p)
{
#if UINTPTR_MAX > UINT32_MAX
    uintptr_t v = (uintptr_t)p;
    if ((v & 0xFFFFFFFF00000000ULL) == 0xFFFFFFFF00000000ULL)
        return (void *)(uintptr_t)(uint32_t)v;
#endif
    return (void *)p;
}

static inline uint32_t rs_u32(const void *p, size_t off)
{
    uint32_t v;
    memcpy(&v, (const uint8_t *)p + off, 4);
    return v;
}

static inline int16_t rs_s16(const void *p, size_t off)
{
    int16_t v;
    memcpy(&v, (const uint8_t *)p + off, 2);
    return v;
}

static inline uint16_t rs_u16(const void *p, size_t off)
{
    uint16_t v;
    memcpy(&v, (const uint8_t *)p + off, 2);
    return v;
}

static inline float rs_f32(const void *p, size_t off)
{
    float v;
    memcpy(&v, (const uint8_t *)p + off, 4);
    return v;
}

static inline void rs_put_f32(void *p, size_t off, float v)
{
    memcpy((uint8_t *)p + off, &v, 4);
}

static inline void rs_put_s16(void *p, size_t off, int16_t v)
{
    memcpy((uint8_t *)p + off, &v, 2);
}

/* 0x8000040c: mem_zero_dcache(dst, len) — rounds up to 16B lines */
void mem_zero_dcache(void *dst, int32_t len)
{
    if (len > 0) {
        size_t n = ((size_t)len + 15u) & ~15u;
        memset(rs_ptr(dst), 0, n);
    }
}

/* 0x80013944: c_memcpy(dst, src, len) */
void c_memcpy(void *dst, const void *src, int32_t len)
{
    if (len > 0)
        memcpy(rs_ptr(dst), rs_ptr(src), (size_t)len);
}

/* 0x80003b60 / 0x80003b90: Rand_Next / Rand_Seed (LCG multiplier 0xA8351D63) */
static uint32_t s_rand_seed = 0;

int16_t Rand_Next(void)
{
    s_rand_seed = s_rand_seed * 0xA8351D63u;
    return (int16_t)((s_rand_seed >> 6) & 0x7FFFu);
}

void Rand_Seed(uint32_t seed)
{
    s_rand_seed = seed;
}

/* 0x80007c20: ftoi_trunc(f) */
int32_t ftoi_trunc(float f)
{
    return (int32_t)f;
}

/* 0x800137d0: rsp_matrix_pack(dst, src3x4)
 * RS64 takes a 3x4 affine matrix (12 floats):
 *   3x3 columns (src[0,3,6], src[1,4,7], src[2,5,8]) * 65536.0f -> N64 Mtx rows 0..2 (w=0)
 *   translation (src[9,10,11]) * 16777216.0f -> N64 Mtx row 3 (w=1.0: int=1, frac=0)
 * Packed as 8 integer u32 words followed by 8 fractional u32 words (host u32 order). */
void rsp_matrix_pack(void *dst, const float *src)
{
    uint32_t w[16];
    for (int r = 0; r < 3; r++) {
        uint32_t c0 = (uint32_t)(int32_t)lrintf(src[r + 0] * 65536.0f);
        uint32_t c1 = (uint32_t)(int32_t)lrintf(src[r + 3] * 65536.0f);
        uint32_t c2 = (uint32_t)(int32_t)lrintf(src[r + 6] * 65536.0f);
        w[2 * r + 0]     = (c0 & 0xFFFF0000u) | ((c1 >> 16) & 0xFFFFu);
        w[2 * r + 1]     = (c2 & 0xFFFF0000u);
        w[8 + 2 * r + 0] = ((c0 & 0xFFFFu) << 16) | (c1 & 0xFFFFu);
        w[8 + 2 * r + 1] = ((c2 & 0xFFFFu) << 16);
    }
    {
        uint32_t tx = (uint32_t)(int32_t)lrintf(src[9]  * 16777216.0f);
        uint32_t ty = (uint32_t)(int32_t)lrintf(src[10] * 16777216.0f);
        uint32_t tz = (uint32_t)(int32_t)lrintf(src[11] * 16777216.0f);
        w[6]  = (tx & 0xFFFF0000u) | ((ty >> 16) & 0xFFFFu);
        w[7]  = (tz & 0xFFFF0000u) | 0x0001u;
        w[14] = ((tx & 0xFFFFu) << 16) | (ty & 0xFFFFu);
        w[15] = ((tz & 0xFFFFu) << 16);
    }
    memcpy(rs_ptr(dst), w, sizeof(w));
}

/* 0x80013c14: hal_MtxMul(a, b, out) — 3x4 affine matrix multiply */
void hal_MtxMul(const float *a, const float *b, float *out)
{
    float tmp[12];
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            tmp[r * 3 + c] = a[r * 3 + 0] * b[c] +
                             a[r * 3 + 1] * b[3 + c] +
                             a[r * 3 + 2] * b[6 + c];
        }
        tmp[9 + r] = a[r * 3 + 0] * b[9] +
                     a[r * 3 + 1] * b[10] +
                     a[r * 3 + 2] * b[11] + a[9 + r];
    }
    memcpy(rs_ptr(out), tmp, sizeof(tmp));
}

/* 0x80013e38: hal_MtxTransformPoint(m, v, out) */
void hal_MtxTransformPoint(const float *m, const float *v, float *out)
{
    float tmp[3];
    for (int r = 0; r < 3; r++) {
        tmp[r] = m[r * 3 + 0] * v[0] +
                 m[r * 3 + 1] * v[1] +
                 m[r * 3 + 2] * v[2] + m[9 + r];
    }
    memcpy(rs_ptr(out), tmp, sizeof(tmp));
}

/* 0x80013ef4: hal_MtxRotateVector(m, v, out) */
void hal_MtxRotateVector(const float *m, const float *v, float *out)
{
    float tmp[3];
    for (int r = 0; r < 3; r++) {
        tmp[r] = m[r * 3 + 0] * v[0] +
                 m[r * 3 + 1] * v[1] +
                 m[r * 3 + 2] * v[2];
    }
    memcpy(rs_ptr(out), tmp, sizeof(tmp));
}

/* 0x80013f98: hal_VecCross(out, a, b) */
void hal_VecCross(float *out, const float *a, const float *b)
{
    float x = a[1] * b[2] - a[2] * b[1];
    float y = a[2] * b[0] - a[0] * b[2];
    float z = a[0] * b[1] - a[1] * b[0];
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* 0x800139e8: hal_SplineEval(spline, t, out)
 * Spline layout: +0 s32 count, +4 F5Ptr32 pts (Vec3f[]), +8 F5Ptr32 knots (f32[]).
 * Binary searches knots[0..count-4] for segment containing t, then evaluates
 * Catmull-Rom cubic basis over pts[idx-1..idx+2]. */
void hal_SplineEval(const void *spline_in, float t, float *out)
{
    const uint8_t *sp = (const uint8_t *)rs_ptr(spline_in);
    int32_t count = (int32_t)rs_u32(sp, 0);
    const float *pts = (const float *)pc_guest_cptr(rs_u32(sp, 4));
    const float *knots = (const float *)pc_guest_cptr(rs_u32(sp, 8));

    int32_t lo = 1;
    int32_t hi = count - 3;
    int32_t idx = lo;
    if (hi < lo) hi = lo;

    while (lo < hi) {
        int32_t mid = (lo + hi) >> 1;
        float km = knots[mid - 1];
        if (km == t) {
            idx = mid;
            goto found;
        } else if (km < t) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    if (t >= knots[lo - 1])
        idx = lo;
    else
        idx = lo - 1;

found:
    if (idx < 1) idx = 1;
    if (idx > count - 3) idx = count - 3;
    {
        float k0 = knots[idx - 1];
        float k1 = knots[idx];
        float denom = k1 - k0;
        float u = (denom != 0.0f) ? ((t - k0) / denom) : 0.0f;
        float u2 = u * u;
        float u3 = u2 * u;
        float b0 = (u2 - 0.5f * u) - 0.5f * u3;
        float b1 = (1.5f * u3 + 1.0f) - 2.5f * u2;
        float b2 = (2.0f * u2 + 0.5f * u) - 1.5f * u3;
        float b3 = 0.5f * u3 - 0.5f * u2;
        const float *p0 = pts + (idx - 1) * 3;
        const float *p1 = pts + (idx + 0) * 3;
        const float *p2 = pts + (idx + 1) * 3;
        const float *p3 = pts + (idx + 2) * 3;
        out[0] = p0[0] * b0 + p1[0] * b1 + p2[0] * b2 + p3[0] * b3;
        out[1] = p0[1] * b0 + p1[1] * b1 + p2[1] * b2 + p3[1] * b3;
        out[2] = p0[2] * b0 + p1[2] * b1 + p2[2] * b2 + p3[2] * b3;
    }
}

/* 0x80013268: hal_ShadePolyVertsAsm
 * CPU vertex lighting with 1024-entry normal/shininess cache at
 * 0x80105EF0 (32x u32 bitmask) and 0x8010F860 (1024x 44B cache entries). */
static void rs_load_vec_or_s16(const uint8_t *base, uint32_t idx, int is_float,
                               float *x, float *y, float *z)
{
    if (is_float) {
        const uint8_t *p = base + idx * 12u;
        *x = rs_f32(p, 0);
        *y = rs_f32(p, 4);
        *z = rs_f32(p, 8);
    } else {
        const uint8_t *p = base + idx * 8u;
        *x = (float)rs_s16(p, 0) * (1.0f / 256.0f);
        *y = (float)rs_s16(p, 2) * (1.0f / 256.0f);
        *z = (float)rs_s16(p, 4) * (1.0f / 256.0f);
    }
}

void hal_ShadePolyVertsAsm(uint8_t *out_rgba, const uint16_t *vidx_arr,
                           const uint8_t *in_rgba, const uint16_t *nidx_arr,
                           uint32_t poly_flags, const uint8_t *mat_light,
                           const uint8_t *scene_lights, const uint8_t *mesh_ctx)
{
    uint32_t mesh_flags = rs_u32(mesh_ctx, 12);
    const uint8_t *norm_base = (const uint8_t *)pc_guest_cptr(rs_u32(mesh_ctx, 40));
    const uint8_t *pos_base  = (const uint8_t *)pc_guest_cptr(rs_u32(mesh_ctx, 36));
    uint32_t *cache_bits = (uint32_t *)pc_guest_ptr(0x80105EF0u);
    uint8_t *cache_tab   = (uint8_t *)pc_guest_ptr(0x8010F860u);

    int32_t vi = 0;
    if (poly_flags & 0x30u) {
        out_rgba += 8;
        if (poly_flags & 0x08u) {
            out_rgba += 4;
            vi = 3;
        } else {
            vi = 2;
        }
    }
    float shininess = (float)mat_light[12];
    float k_amb  = rs_f32(mat_light, 0);
    float k_diff = rs_f32(mat_light, 4);
    float k_spec = rs_f32(mat_light, 8);

    while (vi >= 0) {
        const uint8_t *col_in = (poly_flags & 0x10u) ? (in_rgba + vi * 4) : in_rgba;
        uint16_t nidx = (poly_flags & 0x20u) ? nidx_arr[vi] : nidx_arr[0];
        uint32_t slot = nidx & 0x3FFu;
        uint32_t word_idx = slot >> 5;
        uint32_t bit = 1u << (slot & 31u);
        uint8_t *cent = cache_tab + slot * 44u;

        float dr, dg, db, ar, ag, ab, sr, sg, sb;
        if ((cache_bits[word_idx] & bit) &&
            rs_u16(cent, 40) == nidx &&
            rs_f32(cent, 36) == shininess) {
            dr = rs_f32(cent, 0);  dg = rs_f32(cent, 4);  db = rs_f32(cent, 8);
            ar = rs_f32(cent, 12); ag = rs_f32(cent, 16); ab = rs_f32(cent, 20);
            sr = rs_f32(cent, 24); sg = rs_f32(cent, 28); sb = rs_f32(cent, 32);
        } else {
            cache_bits[word_idx] |= bit;
            rs_put_s16(cent, 40, (int16_t)nidx);
            rs_put_f32(cent, 36, shininess);
            dr = dg = db = 0.0f;
            ar = ag = ab = 0.0f;
            sr = sg = sb = 0.0f;
            uint32_t list_ptrs[2] = { rs_u32(scene_lights, 4), rs_u32(mesh_ctx, 16) };
            for (int li = 0; li < 2; li++) {
                uint32_t lva = list_ptrs[li];
                while (lva != 0) {
                    const uint8_t *lt = (const uint8_t *)pc_guest_cptr(lva);
                    uint8_t ltype = lt[8];
                    if (ltype == 0) {
                        ar += rs_f32(lt, 36);
                        ag += rs_f32(lt, 40);
                        ab += rs_f32(lt, 44);
                    } else if (ltype == 1) {
                        float nx, ny, nz;
                        rs_load_vec_or_s16(norm_base, nidx, (mesh_flags & 2u) != 0, &nx, &ny, &nz);
                        float dot = nx * rs_f32(lt, 68) + ny * rs_f32(lt, 72) + nz * rs_f32(lt, 76);
                        if (dot > 0.0f) {
                            float lr = rs_f32(lt, 36), lg = rs_f32(lt, 40), lb = rs_f32(lt, 44);
                            dr += lr * dot;
                            dg += lg * dot;
                            db += lb * dot;
                            float sp = dot / ((shininess - shininess * dot) + dot);
                            sr += lr * sp;
                            sg += lg * sp;
                            sb += lb * sp;
                        }
                    } else if (ltype == 2) {
                        float nx, ny, nz, px, py, pz;
                        rs_load_vec_or_s16(norm_base, nidx, (mesh_flags & 2u) != 0, &nx, &ny, &nz);
                        uint16_t pidx = vidx_arr[vi];
                        rs_load_vec_or_s16(pos_base, pidx, (mesh_flags & 1u) != 0, &px, &py, &pz);
                        px -= rs_f32(lt, 56);
                        py -= rs_f32(lt, 60);
                        pz -= rs_f32(lt, 64);
                        float dist = sqrtf(px * px + py * py + pz * pz);
                        if (dist > 0.0f) {
                            px /= dist; py /= dist; pz /= dist;
                        }
                        float atten_flag = rs_f32(lt, 48);
                        float radius = rs_f32(lt, 80);
                        if (atten_flag == 0.0f || dist <= radius) {
                            float dot = nx * px + ny * py + nz * pz;
                            if (dot > 0.0f) {
                                float falloff = (atten_flag == 0.0f) ? 1.0f : ((radius - dist) / radius);
                                float dval = dot * falloff;
                                float lr = rs_f32(lt, 36), lg = rs_f32(lt, 40), lb = rs_f32(lt, 44);
                                dr += lr * dval;
                                dg += lg * dval;
                                db += lb * dval;
                                float sp = (dot / ((shininess - shininess * dot) + dot)) * falloff;
                                sr += lr * sp;
                                sg += lg * sp;
                                sb += lb * sp;
                            }
                        }
                    }
                    lva = rs_u32(lt, 0);
                }
            }
            rs_put_f32(cent, 0, dr);  rs_put_f32(cent, 4, dg);  rs_put_f32(cent, 8, db);
            rs_put_f32(cent, 12, ar); rs_put_f32(cent, 16, ag); rs_put_f32(cent, 20, ab);
            rs_put_f32(cent, 24, sr); rs_put_f32(cent, 28, sg); rs_put_f32(cent, 32, sb);
        }

        float cr = dr * k_diff + ar * k_amb;
        float cg = dg * k_diff + ag * k_amb;
        float cb = db * k_diff + ab * k_amb;
        float r = (float)col_in[0];
        float g = (float)col_in[1];
        float b = (float)col_in[2];
        if (cr <= 1.0f) r *= cr;
        if (cg <= 1.0f) g *= cg;
        if (cb <= 1.0f) b *= cb;
        if (k_spec != 0.0f) {
            r += sr * k_spec * 256.0f;
            if (r > 255.0f) r = 255.0f;
            g += sg * k_spec * 256.0f;
            if (g > 255.0f) g = 255.0f;
            b += sb * k_spec * 256.0f;
            if (b > 255.0f) b = 255.0f;
        }
        out_rgba[0] = (uint8_t)(int32_t)lrintf(r);
        out_rgba[1] = (uint8_t)(int32_t)lrintf(g);
        out_rgba[2] = (uint8_t)(int32_t)lrintf(b);
        out_rgba[3] = col_in[3];
        out_rgba -= 4;
        vi--;
    }
}

/* 0x8001ea50: coldtbl_SwizzleTexAsm(dst, src, w, stride, h)
 * N64 TMEM odd-line 32-bit word swap swizzler (matches 0x8001ea50..0x8001ebd8).
 * Note: byte-transparent on both big-endian and little-endian hosts: even rows
 * copy [0..3, 4..7], odd rows copy [4..7, 0..3] per 8-byte TMEM word. */
uint8_t *coldtbl_SwizzleTexAsm(uint8_t *dst, const uint8_t *src,
                               uint32_t w, uint32_t stride, uint32_t h)
{
    uint32_t rewind = (stride >> 1) - ((w + 1u) >> 1);
    uint32_t qwords = stride >> 4;
    uint8_t *d = (uint8_t *)rs_ptr(dst);
    const uint8_t *s = (const uint8_t *)rs_ptr(src);

    while (h > 0) {
        /* Even row */
        for (uint32_t i = 0; i < qwords; i++) {
            memcpy(d, s, 8);
            s += 8;
            d += 8;
        }
        h--;
        if (h == 0)
            break;
        s -= rewind;
        /* Odd row: swap low/high 4-byte halves of each 8-byte TMEM word */
        for (uint32_t i = 0; i < qwords; i++) {
            memcpy(d + 0, s + 4, 4);
            memcpy(d + 4, s + 0, 4);
            s += 8;
            d += 8;
        }
        h--;
        if (h != 0)
            s -= rewind;
    }
    return d;
}

/* 0x8005f898: coll_SphereRayAsm(inst, local_sphere, origin, dir)
 * Calls helper 0x8005f6f0 (world sphere cache at 0x8012A820, free stack at
 * 0x8012B030/0x8012B038, fallback slot at 0x8005F888) and tests ray vs sphere. */
static float s_coll_sphere_fallback[4];

static float *rs_inst_get_world_sphere(uint8_t *inst, const float *local_sp)
{
    uint8_t idx = inst[11];
    float *out;
    if (idx != 0) {
        return (float *)pc_guest_ptr(0x8012A820u + (uint32_t)idx * 16u);
    }
    int16_t *cur_p = (int16_t *)pc_guest_ptr(0x8012B030u);
    int16_t cur = *cur_p;
    if (cur >= 0) {
        uint8_t *freelist = (uint8_t *)pc_guest_ptr(0x8012B038u);
        uint8_t slot = freelist[cur];
        *cur_p = (int16_t)(cur - 1);
        inst[11] = slot;
        out = (float *)pc_guest_ptr(0x8012A820u + (uint32_t)slot * 16u);
    } else {
        out = s_coll_sphere_fallback;
    }

    float sx = local_sp[1], sy = local_sp[2], sz = local_sp[3];
    out[0] = rs_f32(inst, 40) * sx + rs_f32(inst, 44) * sy + rs_f32(inst, 48) * sz + rs_f32(inst, 76);
    out[1] = rs_f32(inst, 52) * sx + rs_f32(inst, 56) * sy + rs_f32(inst, 60) * sz + rs_f32(inst, 80);
    out[2] = rs_f32(inst, 64) * sx + rs_f32(inst, 68) * sy + rs_f32(inst, 72) * sz + rs_f32(inst, 84);

    uint16_t flags = rs_u16(inst, 8);
    float r2 = local_sp[0];
    size_t col_off = 40;
    if (flags & 0x400u) col_off = 44;
    else if (flags & 0x800u) col_off = 48;
    if (flags & 0x40u) r2 *= 4.0f;
    float c0 = rs_f32(inst, col_off + 0);
    float c1 = rs_f32(inst, col_off + 12);
    float c2 = rs_f32(inst, col_off + 24);
    out[3] = r2 * (c0 * c0 + c1 * c1 + c2 * c2);
    return out;
}

void *coll_SphereRayAsm(void *inst_in, const float *local_sp,
                        const float *origin, const float *dir)
{
    float *sp = rs_inst_get_world_sphere((uint8_t *)rs_ptr(inst_in), local_sp);
    float dx = dir[0], dy = dir[1], dz = dir[2];
    float d2 = dx * dx + dy * dy + dz * dz;
    if (d2 <= 0.0f) return NULL;
    float rx = sp[0] - origin[0];
    float ry = sp[1] - origin[1];
    float rz = sp[2] - origin[2];
    float proj = dx * rx + dy * ry + dz * rz;
    float dist2 = rx * rx + ry * ry + rz * rz;
    float radius = sp[3];
    if (proj < 0.0f && dist2 > radius) return NULL;
    float disc = (radius - dist2) + (proj * proj) / d2;
    if (disc <= 0.0f) return NULL;
    float len = sqrtf(d2);
    float root = sqrtf(disc);
    if ((proj / len - root) > len) return NULL;
    return sp;
}

/* 0x8005fa34: cutscene_XorDecrypt(buf, len, key) */
void cutscene_XorDecrypt(uint8_t *buf, uint32_t len, uint32_t key)
{
    uint8_t *p = (uint8_t *)rs_ptr(buf);
    while (len > 0) {
        uint8_t orig = *p;
        *p = (uint8_t)(orig ^ (key & 0xFFu));
        key = ((key >> 8) | (key << 24)) + orig;
        p++;
        len--;
    }
}

/* 0x800918a0..0x80091ea0: Factor 5 GSM 06.10 decoder tails (identical to BFN) */
static int32_t rs_gsm_mulhi15(int32_t a, int32_t b)
{
    uint32_t p = (uint32_t)a * (uint32_t)b;
    return (int32_t)(p + 0x4000u) >> 15;
}

void gsm_lpc_weighting_filter(int16_t xmaxc, int16_t Mc, int16_t *xMcr, void *erpv)
{
    static const int8_t wt[8] = {
        (int8_t)0xc7, (int8_t)0xd7, (int8_t)0xe3, (int8_t)0xe7,
        (int8_t)0xf1, (int8_t)0xf3, (int8_t)0xf5, (int8_t)0xf7
    };
    int32_t shift, w9, coef, i;
    int16_t *erp = (int16_t *)rs_ptr(erpv);
    xMcr = (int16_t *)rs_ptr(xMcr);
    if ((int32_t)xmaxc - 7 > 0) {
        shift = ((int32_t)xmaxc - 8) >> 3;
        w9 = (int32_t)xmaxc & 7;
    } else {
        int32_t t = (xmaxc >= 0 && xmaxc <= 7) ? wt[xmaxc] : wt[0];
        shift = t >> 4;
        w9 = t & 7;
    }
    coef = (w9 << 11) + 0x47FF;
    {
        int32_t sh10 = 6 - shift;
        uint32_t round1 = 1u << ((uint32_t)(sh10 - 1) & 31u);
        for (i = 0; i < 13; i++) {
            int32_t v = (int32_t)xMcr[i];
            v = (int32_t)(((uint32_t)v << 13) - 0x7000u);
            v = rs_gsm_mulhi15(v, coef);
            v = (int32_t)((uint32_t)v + round1);
            v >>= (sh10 & 31);
            xMcr[i] = (int16_t)v;
        }
    }
    for (i = 0; i < 40; i++) erp[i] = 0;
    for (i = 0; i < 13; i++) erp[Mc + 3 * i] = xMcr[i];
}

void gsm_synthesis_filter_add(void *Sv, int16_t Ncr, int16_t bcr, void *erpv)
{
    static const uint16_t gain_tab[4] = {0x0ccd, 0x2ccd, 0x5333, 0x7fff};
    uint8_t *S = (uint8_t *)rs_ptr(Sv);
    int16_t *erp = (int16_t *)rs_ptr(erpv);
    int32_t k = rs_s16(S, 0x166);
    int32_t gain, i;
    if (Ncr >= 0x28 && Ncr <= 0x78)
        k = Ncr;
    rs_put_s16(S, 0x166, (int16_t)k);
    gain = (bcr >= 0 && bcr < 4) ? gain_tab[bcr] : gain_tab[0];
    for (i = 0; i < 120; i++) {
        uint16_t v;
        memcpy(&v, S + 0x50 + (size_t)i * 2u, 2);
        memcpy(S + (size_t)i * 2u, &v, 2);
    }
    for (i = 0; i < 40; i++) {
        int32_t idx = 120 - k + i;
        int32_t v = rs_gsm_mulhi15(rs_s16(S, (unsigned)idx * 2u), gain);
        v += erp[i];
        rs_put_s16(S, 0xF0u + (unsigned)i * 2u, (int16_t)v);
    }
}

static uint16_t rs_gsm_clip(int32_t x)
{
    int32_t neg = 0, t, y;
    if (x < 0) { neg = 1; x = -x; }
    if (x < 0x2B33) t = x << 1;
    else if (x < 0x4E66) t = x + 0x2B33;
    else t = (x >> 2) + 0x6600;
    y = (t - 0x7FFF <= 0) ? t : 0x7FFF;
    if (neg) y = -y;
    return (uint16_t)y;
}

static uint16_t rs_gsm_variant(int sf, int32_t a, int32_t b)
{
    switch (sf) {
    case 0: a >>= 2; b >>= 1; a += b; b >>= 1; a += b; break;
    case 1: a >>= 1; b >>= 1; a += b; break;
    case 2: a >>= 1; b >>= 2; b += a; a >>= 1; a += b; break;
    default: break;
    }
    return rs_gsm_clip(a);
}

void gsm_subframe_synthesis_decode(void *Sv, int32_t srcWord, int32_t dstWord)
{
    static const unsigned off_bytes[4] = {0x00, 0x1A, 0x36, 0x50};
    static const int32_t cnt_m11[4] = {0xC, 0xD, 0xC, 0x77};
    uint8_t *S = (uint8_t *)rs_ptr(Sv);
    int16_t *src = (int16_t *)(uintptr_t)(uint32_t)srcWord;
    int16_t *dst = (int16_t *)(uintptr_t)(uint32_t)dstWord;
    int32_t st[8];
    int32_t nrp7 = rs_s16(S, 0x164);
    for (int sf = 0; sf < 8; sf++)
        memcpy(&st[sf], S + 0x140 + (size_t)sf * 4u, 4);
    for (int sf = 0; sf < 4; sf++) {
        const uint8_t *arrA = S + 0x168, *arrB = S + 0x178;
        int32_t c[8];
        if (rs_s16(S, 0x188) != 0) {
            const uint8_t *tmp = arrA; arrA = arrB; arrB = tmp;
        }
        for (int i = 0; i < 8; i++)
            c[i] = (int16_t)rs_gsm_variant(sf, rs_s16(arrA, (unsigned)i * 2u), rs_s16(arrB, (unsigned)i * 2u));
        int32_t nrep = cnt_m11[sf] + 1;
        int16_t *sp = src + off_bytes[sf] / 2u;
        int16_t *dp = dst + off_bytes[sf] / 2u;
        for (int32_t si = 0; si < nrep; si++) {
            int32_t x = *sp++;
            for (int ti = 7; ti >= 0; ti--) {
                int32_t t = c[ti];
                x -= rs_gsm_mulhi15(st[ti], t);
                if (ti < 7)
                    st[ti + 1] = rs_gsm_mulhi15(t, x) + st[ti];
            }
            st[0] = x;
            nrp7 = x + rs_gsm_mulhi15(0x6E14, nrp7);
            int32_t scaled = (int32_t)((uint32_t)nrp7 << 1);
            int32_t tt = ((scaled >> 15) + 1) >> 1;
            int32_t outv = (tt == 0) ? (scaled & 0xFFF8)
                         : (tt < 0)  ? ((-32768) & 0xFFF8)
                                     : (0x7FFF & 0xFFF8);
            *dp++ = (int16_t)outv;
        }
    }
    for (int sf = 0; sf < 8; sf++)
        memcpy(S + 0x140 + (size_t)sf * 4u, &st[sf], 4);
    rs_put_s16(S, 0x164, (int16_t)nrp7);
}

/* Additional RS64 libultra cache/cop0 no-op aliases */
void osWritebackDCacheAll(void) {}

int fmt_vsnprintf(void *(*pfn)(void *, const char *, size_t), void *arg,
                  const char *fmt, va_list ap)
{
    char buf[8192];
    int n = vsnprintf(buf, sizeof(buf), fmt, ap);
    if (n < 0) return 0;
    size_t len = (size_t)n < sizeof(buf) ? (size_t)n : sizeof(buf) - 1;
    if (pfn != NULL) (void)pfn(arg, buf, len);
    return (int)len;
}

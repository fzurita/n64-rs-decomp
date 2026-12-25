/* Clean-room single-precision cosine (Cody-Waite range reduction + degree-9 odd minimax polynomial). */
#include "guint.h"

#pragma weak fcos = __cosf
#define fcos __cosf

static const du s_cos_poly[] = {
    { { 0x3ff00000, 0x00000000 } },
    { { 0xbfc55554, 0xbc83656d } },
    { { 0x3f8110ed, 0x3804c2a0 } },
    { { 0xbf29f6ff, 0xeea56814 } },
    { { 0x3ec5dbdf, 0x0e314bfe } },
};

static const du s_inv_pi = { { 0x3fd45f30, 0x6dc9c883 } };
static const du s_pi_hi  = { { 0x400921fb, 0x50000000 } };
static const du s_pi_lo  = { { 0x3e6110b4, 0x611a6263 } };
static const fu s_zero   = { 0x00000000 };

float fcos(float x) {
    float ax;
    double dx, x2, p, dn, res;
    int n, bits, exp_hi;

    bits = *(int *)&x;
    exp_hi = (bits >> 22) & 0x1ff;

    if (exp_hi < 0x136) {
        ax = ABS(x);
        dx = ax;
        dn = dx * s_inv_pi.d + 0.5;
        n = ROUND(dn);
        dn = n;
        dn -= 0.5;
        dx = dx - dn * s_pi_hi.d;
        dx = dx - dn * s_pi_lo.d;
        x2 = dx * dx;
        p = ((s_cos_poly[4].d * x2 + s_cos_poly[3].d) * x2 + s_cos_poly[2].d) * x2 + s_cos_poly[1].d;
        res = dx + (dx * x2) * p;
        if ((n & 1) == 0) {
            return (float)res;
        }
        return -(float)res;
    }

    if (x != x) {
        return __libm_qnan_f;
    }
    return s_zero.f;
}

float cosf(float x) {
    return __cosf(x);
}

/* @rodata_f32 0x3f800000=D_80033034 */
/* @rodata_f64 0x3ff0000000000000=D_80033038 */
/* @rodata_f32 0x3faaaaab=D_80033040 */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 m[4][3];
} Mat43;

typedef struct {
    u8 pad_0x00[0x24];
    f32 nearPlane;
    u8 pad_0x28[4];
    Mat43 viewMtx;
} FrustumView;

extern Vec3 D_80092e50[8];
extern u8 D_80092eb0[12][2];

extern void func_80013c14(Mat43 *, Mat43 *, Mat43 *);
extern void func_80013e38(Mat43 *, Vec3 *, Vec3 *);
extern double fabs(double);

u32 func_8005a8d4(FrustumView *view, Mat43 *mtx, Vec3 *minPt, Vec3 *maxPt, u8 skipDepth) {
    Vec3 corners[8];
    Vec3 proj;
    Mat43 mv;
    u8 i;

    func_80013c14(&view->viewMtx, mtx, &mv);

    for (i = 0; i < 8; i++) {
        corners[i].x = (D_80092e50[i].x < 0.0f) ? minPt->x : maxPt->x;
        corners[i].y = (D_80092e50[i].y < 0.0f) ? minPt->y : maxPt->y;
        corners[i].z = (D_80092e50[i].z < 0.0f) ? minPt->z : maxPt->z;
        func_80013e38(&mv, &corners[i], &corners[i]);
        if (!skipDepth) {
            if (corners[i].z == 0.0f) {
                return 1;
            }
            proj.x = corners[i].x * (1.0f / corners[i].z);
            proj.y = corners[i].y * (1.0f / corners[i].z);
            proj.z = corners[i].z * (1.0f / corners[i].z);
            if (proj.z > view->nearPlane && fabs((f64)proj.x) < 1.0 && fabs((f64)proj.y) < 1.0) {
                return 1;
            }
        }
        corners[i].x *= (4.0f / 3.0f);
        corners[i].y *= (4.0f / 3.0f);
    }

    for (i = 0; i < 12; i++) {
        u8 c1 = 0;
        u8 c0 = 0;
        Vec3 *p0 = &corners[D_80092eb0[i][0]];
        Vec3 *p1;

        if (p0->z <= view->nearPlane && corners[D_80092eb0[i][1]].z <= view->nearPlane) {
            continue;
        }
        if (p0->x < -p0->z) c0 |= 1;
        if (p0->x > p0->z) c0 |= 2;
        if (p0->y < -p0->z) c0 |= 4;
        if (p0->y > p0->z) c0 |= 8;

        p1 = &corners[D_80092eb0[i][1]];
        if (p1->x < -p1->z) c1 |= 1;
        if (p1->x > p1->z) c1 |= 2;
        if (p1->y < -p1->z) c1 |= 4;
        if (p1->y > p1->z) c1 |= 8;

        if ((c0 & c1) == 0) {
            return 1;
        }
    }

    return 0;
}

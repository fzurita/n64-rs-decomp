#include "types.h"
#include "f5_fpu_intrinsics.h"
typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 center; f32 r2; } Sphere;
typedef struct { Vec3 hit; Vec3 norm; f32 t; f32 dist; f32 vol; s32 f_0x24; } HitResult;
typedef struct { u8 pad_0x00[0x48]; u8 f_0x48[0x10]; void *f_0x58; } ColDef;
typedef struct { ColDef *def; } ColObj;
extern Sphere *func_8005f898(ColObj *, void *, Vec3 *, Vec3 *);
extern void func_800188d0(Vec3 *);
extern s32 func_8005e530(ColObj *, Vec3 *, Vec3 *, HitResult *);

s32 func_8005f388(ColObj *arg0, Vec3 *arg1, Vec3 *arg2, HitResult *arg3) {
    Sphere *s;
    f32 dx, dy, dz;
    f32 dot, dd, aa;
    f32 len;

    s = func_8005f898(arg0, arg0->def->f_0x48, arg1, arg2);
    if (s != NULL) {
        if (arg0->def->f_0x58 == NULL) {
            if (arg3 != NULL) {
                dx = s->center.x - arg1->x;
                dy = s->center.y - arg1->y;
                dz = s->center.z - arg1->z;
                dot = dx * arg2->x + dy * arg2->y + dz * arg2->z;
                dd = dx * dx + dy * dy + dz * dz;
                aa = arg2->x * arg2->x + arg2->y * arg2->y + arg2->z * arg2->z;
                len = sqrtf(aa);
                dd = s->r2 - dd + (dot * dot) / aa;
                dot = dot / len - sqrtf(dd);
                len = dot / len;
                arg3->t = len;
                arg3->hit.x = arg1->x + arg2->x * arg3->t;
                arg3->hit.y = arg1->y + arg2->y * arg3->t;
                arg3->hit.z = arg1->z + arg2->z * arg3->t;

                arg3->norm.x = s->center.x - arg3->hit.x;
                arg3->norm.y = s->center.y - arg3->hit.y;
                arg3->norm.z = s->center.z - arg3->hit.z;
                func_800188d0(&arg3->norm);

                arg3->dist = sqrtf((arg2->x * arg2->x + arg2->y * arg2->y + arg2->z * arg2->z) * arg3->t * arg3->t);
                arg3->vol = s->r2 * 4.1887903f * sqrtf(s->r2);
                arg3->f_0x24 = 0;
            }
            return 1;
        } else {
            if (func_8005e530(arg0, arg1, arg2, arg3) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

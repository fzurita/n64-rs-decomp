typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u16 flags;
    u16 type;
    u16 mode;
    u16 pad6;
    s32 slot;
    s32 vp;
    Vec3f pos;
    Vec3f euler;
    u8 view[0x30];
    Vec3f offset;
    Vec3f offsetAlt;
    void *follow;
    void *targetMtx;
    Vec3f targetOffset;
    Vec3f lerpFrom;
    void *eulerSrc;
    f32 restDist;
    f32 speed;
    f32 maxSpeed;
    f32 baseSpeed;
    f32 fA4;
    f32 fA8;
    u8 padAC[0x4C];
} ShipObj;

typedef struct {
    u8 pad0[0x14];
    u16 btn14;
    u16 btn16;
    u8 pad18[8];
    u16 btn20;
    u16 pad22;
} CtrlMap;

typedef struct {
    u8 pad0[0xB8];
    u16 craftType;
    u8 padBA[0xCA];
    u16 flags184;
    u8 pad186[0x11A];
} CraftVars;

typedef struct {
    u8 pad0[4];
    ShipObj *cam;
    u8 pad8[0x13C];
} Viewport;

typedef struct {
    u16 buttons;
    u16 pad2;
    u16 pad4;
} PadState;

extern void func_8009b6bc(Vec3f *, Vec3f *, f32, Vec3f *);

typedef struct {
    u32 pad0[3];
    u32 flags[4];
} CtrlState;

extern CtrlMap D_800fda08[];
extern CtrlState D_80121710;
extern PadState D_80121758[];
extern u8 D_801288c4;
extern CraftVars D_80128988[];
extern ShipObj D_80128e38[][6];
extern u8 D_801294f5;
extern u8 D_801294f6;
extern Viewport D_801298e8[];

static inline void Vec_Lerp(Vec3f *out, Vec3f *to, Vec3f *from, f32 t) {
    Vec3f diff;
    diff.x = to->x - from->x;
    diff.y = to->y - from->y;
    diff.z = to->z - from->z;
    func_8009b6bc(out, from, t, &diff);
}

void func_80047084(s32 arg0, f32 arg1, f32 arg2, void *arg3, f32 arg4, f32 arg5) {
    s32 i;

    if (D_801294f5 != 0 || D_801294f6 != 0 || D_801288c4 != 0) {
        return;
    }

    for (i = 0; i < 6; i++) {
        ShipObj *cam = &D_80128e38[arg0][i];
        if ((cam->flags & 1) && cam->type == 3 && cam->targetMtx == arg3) {
            Vec3f a;
            Vec3f b;

            switch (cam->mode) {
                case 2:
                    cam->restDist = arg2 / 5.0f;
                    break;
                case 3:
                    cam->restDist = arg2;
                    break;
                default:
                    cam->restDist = arg1;
                    cam->maxSpeed = arg4 * cam->baseSpeed;
                    break;
            }

            if ((D_80121710.flags[arg0] & 0x01000000) &&
                (D_80121758[arg0].buttons & D_800fda08[arg0].btn20) &&
                !(D_80128988[arg0].flags184 & 2) &&
                !(D_801298e8[arg0].cam->flags & 0x10)) {
                cam->fA8 += arg5;
                if (cam->fA8 > 1.0f) {
                    cam->fA8 = 1.0f;
                }
            } else {
                cam->fA8 -= arg5;
                if (cam->fA8 < 0.0f) {
                    cam->fA8 = 0.0f;
                }
            }

            if (D_80128988[cam->vp].craftType == 8 &&
                cam->slot < 2 &&
                (D_80121758[cam->vp].buttons & D_800fda08[cam->vp].btn20)) {
                cam->restDist = arg2 * 0.5f;
                if ((D_80121758[cam->vp].buttons & D_800fda08[cam->vp].btn14) ||
                    (D_80121758[cam->vp].buttons & D_800fda08[cam->vp].btn16)) {
                    cam->restDist = arg2;
                }
            }

            a.x = 0.0f;
            a.y = 0.0f;
            a.z = cam->offsetAlt.z;
            if (((u32)cam << 1) & 1U) {
                cam->restDist = arg1;
            }
            b.x = 0.0f;
            b.y = 0.0f;
            b.z = cam->lerpFrom.z;

            Vec_Lerp(&cam->offset, &a, &cam->offsetAlt, cam->fA8);
            Vec_Lerp(&cam->targetOffset, &b, &cam->lerpFrom, cam->fA8);
        }
    }
}

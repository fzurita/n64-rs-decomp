typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u16 flags;
    s16 type;
    s16 mode;
    u8 pad6[0xBE];
    f32 blendTime;
    f32 blendDur;
    f32 blendDelay;
    u8 padD0[0x24];
    u16 targetRef;
    u16 padF6;
} ShipObj;

typedef struct {
    u8 active;
    u8 pad1[3];
    ShipObj *cam;
    u8 pad8[0x13C];
} Slot144;

extern void func_80036498(u16);
extern u16 func_800375e8(u16);
extern void func_800446b4(ShipObj *, f32);
extern void func_80045038(ShipObj *, f32);
extern void func_800455c8(Slot144 *, ShipObj *, f32);
extern void func_80046670(ShipObj *, f32);

extern s32 D_800fe610;
extern ShipObj D_80128e38[1][6];
extern ShipObj D_80129500[1][4];
extern Slot144 D_801298e8[];

static inline void CheckTarget(ShipObj *cam) {
    if (cam->targetRef != 0xFFFF && func_800375e8(cam->targetRef) == 0xFFFF) {
        cam->type = 0;
        cam->mode = 0;
        if (cam->targetRef != 0xFFFF) {
            func_80036498(cam->targetRef);
            cam->targetRef = 0xFFFF;
        }
    }
}

void func_80046d90(f32 arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < 1; i++) {
        Slot144 *vp = &D_801298e8[i];
        if (vp->active != 0) {
            if (D_800fe610 == 5) {
                CheckTarget(vp->cam);
                func_800446b4(vp->cam, arg0);
                func_800455c8(vp, vp->cam, arg0);
            } else {
                for (j = 0; j < 6; j++) {
                    ShipObj *cam = &D_80128e38[i][j];
                    if (cam->flags & 1) {
                        if (cam->blendDelay > 0.0f) {
                            cam->blendDelay -= arg0;
                            if (cam->blendDelay < 0.0f) {
                                cam->blendTime = -cam->blendDelay;
                                cam->blendDelay = 0.0f;
                            }
                        } else {
                            cam->blendTime += arg0;
                        }
                        CheckTarget(cam);
                        func_800446b4(cam, arg0);
                        func_800455c8(vp, cam, arg0);
                    }
                }
                for (j = 0; j < 4; j++) {
                    ShipObj *cam = &D_80129500[i][j];
                    if (cam->flags & 1) {
                        if (cam->blendDelay > 0.0f) {
                            cam->blendDelay -= arg0;
                            if (cam->blendDelay < 0.0f) {
                                cam->blendTime = -cam->blendDelay;
                                cam->blendDelay = 0.0f;
                            }
                        } else {
                            cam->blendTime += arg0;
                        }
                        CheckTarget(cam);
                        func_800446b4(cam, arg0);
                        func_800455c8(vp, cam, arg0);
                    }
                }
            }
        }
        func_80046670(D_801298e8[i].cam, arg0);
        if (D_801298e8[i].cam->flags & 0x40) {
            func_80045038(D_801298e8[i].cam, arg0);
        }
    }
}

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
    f32 m[3][3];
    Vec3f t;
} Matrix;

typedef struct Camera Camera;
struct Camera {
    u16 flags;
    u16 mode;
    u16 aimMode;
    u16 pad6;
    s32 camId;
    s32 player;
    Vec3f pos;
    Vec3f euler;
    Matrix mtx;
    u8 pad58[0x1C];
    Matrix *lookMtx;
    u8 pad78[0x20];
    f32 followDist;
    f32 speed;
    f32 maxSpeed;
    u8 padA4[0x18];
    Camera *blendA;
    Camera *blendB;
    f32 blendT;
    f32 blendDur;
    f32 blendDelay;
    u8 padD0[0x28];
};

typedef struct {
    u8 active;
    u8 pad1[0x183];
    u16 flags;
    u8 pad186[0x46];
    s32 savedCamId;
    u8 pad1D0[0x84];
    Matrix mtx;
    u8 pad284[0x1C];
} PlayerData;

typedef struct {
    u8 pad0[0x1C8];
    s32 savedCamId;
    u8 pad1CC[0x84];
    Matrix mtx;
    u8 pad280[0x1C];
} CraftVars;

typedef struct {
    u8 active;
    u8 pad1[3];
    CraftVars craft;
} PlayerEntry;

typedef struct {
    u32 pad0;
    Camera *cam;
    u8 pad8[0x13C];
} Viewport;

typedef struct {
    u16 pad0;
    u16 btnCycle;
    u16 btnRear;
    u16 pad6;
    u16 btnCam0;
    u16 btnCam1;
    u16 btnCam2;
    u8 padE[0x16];
} CamButtons;

typedef struct {
    u32 pad0;
    Camera *cam;
} ActiveCamPtr;

typedef struct {
    Camera cam;
    u8 padF8[0x2E8];
} BlendCamSlot;

extern void func_80046230(s32, s32, s32);
extern void func_8005b4a0(void);
extern s32 func_800b099c(u16);

extern CamButtons D_800fda08[];
extern s32 D_800fda98[2][16];
extern u32 D_800fe60c;
extern s32 D_80121740;
extern u16 D_80121758[];
extern u8 D_801288c4;
extern PlayerEntry D_80128988[];
extern s32 D_80128e30;
extern Camera D_80128e38[2][6];
extern u8 D_80129408;
extern ActiveCamPtr *D_80129464;
extern BlendCamSlot D_80129500[];
extern Viewport D_801298e8[];

#define CRAFT_ORIENT(idx) ((Matrix *)((u8 *)&D_80128988[idx].craft + 0x250))

static __inline__ void Camera_HandOff(s32 idx, Camera *from, Camera *to, Matrix *lookmtx, f32 dur, f32 delay) {
    if (from != to) {
        Camera *blend = &D_80129500[idx].cam;
        blend->mode = 4;
        blend->blendA = from;
        blend->blendB = to;
        blend->blendT = 0.0f;
        blend->blendDur = dur;
        blend->blendDelay = delay;
        blend->lookMtx = lookmtx;
        blend->flags |= 1;
        if (D_80128e30 == 1) {
            D_80129464->cam = blend;
            D_801298e8[idx].cam = blend;
        } else {
            D_801298e8[idx].cam = blend;
        }
        blend->mtx = from->mtx;
        blend->pos = from->pos;
        blend->euler = from->euler;
        from->flags |= 1;
        to->flags |= 1;
        to->mtx = from->mtx;
        to->pos.x = to->mtx.t.x;
        to->pos.y = to->mtx.t.y;
        to->pos.z = to->mtx.t.z;
        to->followDist = to->maxSpeed;
        to->speed = to->maxSpeed;
        D_801298e8[idx].cam = blend;
        func_8005b4a0();
    }
}

void func_800475c0(void) {
    s32 i;
    for (i = 0; i < 1; i++) {
        CraftVars *cv = &D_80128988[i].craft;
        Camera *cur = D_801298e8[i].cam;
        if (!(cur->flags & 0x10) || (cur->camId == 3 && !(cur->flags & 0x20))) {
            PlayerData *p = (PlayerData *)&D_80128988[i];
            if (p->active != 0) {
                u16 pflags = p->flags;
                if (!(pflags & 2) && D_801288c4 == 0 && D_80129408 == 0 && (pflags & 1)) {
                    u16 btns = D_80121758[i * 3];
                    Camera *target;
                    if (btns & D_800fda08[i].btnRear) {
                        target = &D_80128e38[i][5];
                        target->flags &= ~0x400;
                        target->pos.x = p->mtx.t.x;
                        target->pos.y = p->mtx.t.y;
                        target->pos.z = p->mtx.t.z;
                        target->mtx = *CRAFT_ORIENT(i);
                        if (cur != target) {
                            func_80046230(i, target->camId, 0);
                            D_800fe60c |= 0x100;
                        }
                        func_8005b4a0();
                        D_800fda98[i][func_800b099c(D_800fda08[i].btnRear)] = 0;
                    } else if (btns & D_800fda08[i].btnCycle) {
                        if (cur->aimMode == 0) {
                            D_800fe60c &= ~0x100;
                        }
                        if (cur->flags & 0x10) {
                            if (cur->camId == 3) {
                                target = &D_80128e38[i][cv->savedCamId];
                                func_80046230(i, target->camId, 1);
                            }
                        } else if (D_80121740 == 0x14 && cur->camId >= 4) {
                            target = &D_80128e38[i][2];
                            Camera_HandOff(i, cur, target, CRAFT_ORIENT(i), 0.75f, 0.0f);
                            cv->savedCamId = target->camId;
                            return;
                        } else {
                            if (cur->camId >= 4) {
                                target = &D_80128e38[i][0];
                                target->pos.x = p->mtx.t.x;
                                target->pos.y = p->mtx.t.y;
                                target->pos.z = p->mtx.t.z;
                                target->mtx = *CRAFT_ORIENT(i);
                                func_80046230(i, target->camId, 0);
                            } else {
                                target = &D_80128e38[i][(cur->camId + 1) % 5];
                                Camera_HandOff(i, cur, target, CRAFT_ORIENT(i), 0.75f, 0.0f);
                            }
                            cv->savedCamId = target->camId;
                        }
                    } else if (btns & D_800fda08[i].btnCam0) {
                        target = &D_80128e38[i][0];
                        target->pos.x = p->mtx.t.x;
                        target->pos.y = p->mtx.t.y;
                        target->pos.z = p->mtx.t.z;
                        target->mtx = *CRAFT_ORIENT(i);
                        func_80046230(i, 0, 0);
                        cv->savedCamId = 0;
                        D_800fe60c &= ~0x100;
                    } else if (btns & D_800fda08[i].btnCam1) {
                        target = &D_80128e38[i][1];
                        Camera_HandOff(i, cur, target, CRAFT_ORIENT(i), 0.75f, 0.0f);
                        cv->savedCamId = 1;
                        D_800fe60c &= ~0x100;
                    } else if (btns & D_800fda08[i].btnCam2) {
                        target = &D_80128e38[i][2];
                        Camera_HandOff(i, cur, target, CRAFT_ORIENT(i), 0.75f, 0.0f);
                        cv->savedCamId = 2;
                        D_800fe60c &= ~0x100;
                    }
                }
            }
        }
    }
}

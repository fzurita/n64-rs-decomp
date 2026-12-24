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
    u8 pad0[0xC];
    s32 vp;
    Vec3f pos;
    u8 pad1C[0x30];
    Vec3f viewPos;
    u8 pad58[0x1C];
    void *targetMtx;
    Vec3f targetOffset;
    u8 pad84[0x30];
    f32 timer;
} CamObj;

typedef struct {
    u8 pad0[2];
    u16 objHandle;
    u8 pad4[0x29C];
} Craft2A0;

typedef struct {
    u8 pad0[0xC];
    void *inst;
} ObjNode;

typedef struct {
    Vec3f pos;
    u8 padC[0x1C];
} HitInfo;

typedef struct {
    s32 f0;
    s32 f4;
} Iter;

extern void func_80013e38(void *, Vec3f *, Vec3f *);
extern u16 func_800362c4(Iter *);
extern u16 func_80036ff8(u16, Iter *);
extern ObjNode *func_8003750c(u16);
extern Vec3f *func_8003752c(u16);
extern void func_800440d0(CamObj *);
extern void func_8005b4a0(void);
extern s32 func_8005d7a0(Vec3f *, Vec3f *, void *, HitInfo *);
extern s32 func_8005f388(void *, Vec3f *, Vec3f *, HitInfo *);

extern s32 D_800fe610;
extern s32 D_80121740;
extern Craft2A0 D_80128988[];
extern s32 D_80128c28;
extern u16 D_8012a14c;

static inline u16 RaycastObjs(Vec3f *origin, Vec3f *dir, HitInfo *hit, s32 vp, u16 listId) {
    Iter iter;
    u16 skipHandle;
    u16 h;

    if (D_800fe610 == 5) {
        return 0xFFFF;
    }
    skipHandle = D_80128988[vp].objHandle;
    for (h = func_80036ff8(listId, &iter); h != 0xFFFF; h = func_800362c4(&iter)) {
        void *inst = func_8003750c(h)->inst;
        if (inst != NULL && h != skipHandle && func_8005f388(inst, origin, dir, hit) != 0) {
            return h;
        }
    }
    return 0xFFFF;
}

void func_80045038(CamObj *arg0, f32 arg1) {
    Vec3f target;
    Vec3f dir;
    Vec3f delta;
    HitInfo hit;

    if (D_80121740 == 10 || D_800fe610 == 5 || arg0->targetMtx == NULL) {
        return;
    }

    dir = arg0->targetOffset;
    func_80013e38(arg0->targetMtx, &dir, &target);
    dir.x = arg0->pos.x - target.x;
    dir.y = arg0->pos.y - target.y;
    dir.z = arg0->pos.z - target.z;

    if (func_8005d7a0(&target, &dir, &D_80128c28, &hit) != 0) {
        arg0->timer += arg1;
        if (arg0->timer > 0.5f) {
            arg0->pos = hit.pos;
            arg0->viewPos.x = arg0->pos.x;
            arg0->viewPos.y = arg0->pos.y;
            arg0->viewPos.z = arg0->pos.z;
            func_800440d0(arg0);
            func_8005b4a0();
            arg0->timer = 0.0f;
        }
    } else {
        u16 hitHandle = RaycastObjs(&target, &dir, &hit, arg0->vp, D_8012a14c);
        if (hitHandle != 0xFFFF) {
            arg0->timer += arg1;
            if (arg0->timer > 0.5f) {
                Vec3f *objPos = func_8003752c(hitHandle);
                delta.x = target.x - objPos->x;
                delta.y = target.y - objPos->y;
                delta.z = target.z - objPos->z;
                arg0->pos.y -= arg1;
                arg0->viewPos.y = arg0->pos.y;
                func_800440d0(arg0);
                func_8005b4a0();
            }
        } else {
            arg0->timer = 0.0f;
        }
    }
}

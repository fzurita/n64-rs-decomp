/* @rodata_f32 0x4f000000=D_80033708,D_80033710 0x3f800000=D_8003370c 0x3f000000=D_80033714 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ShadowFrame;

typedef struct {
    u8 pad00[0x10];
    f32 x;
    f32 y;
    f32 z;
} SunLight;

typedef struct {
    u8 pad00[0x4C];
    Vec3f pos;
} CamView;

typedef struct {
    u8 pad00[0x27];
    u8 alpha;
} ShadowPrim;

typedef struct {
    u8 pad00[0x08];
    ShadowPrim *arr;
    u32 count;
} ShadowPrims;

typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
};

typedef struct {
    f32 offsSide;
    f32 offsFwd;
    u8 pad08[0x08];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
    s16 losTimer;
    s16 alpha;
    HalNode node;
    u8 pad28[0x14];
    u8 localMtx[0x24];
    Vec3f localT;
    u8 pad6C[0x5C];
    ShadowPrims prims;
} Shadow;

extern s32 func_80003b60(void);
extern u8 func_8001780c(void *, void *, Vec3f *, f32, void *);
extern void func_800180b0(void *, f32, f32, f32);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern s32 func_8005d7a0(Vec3f *, Vec3f *, void *, void *);
extern void func_800602c4(Vec3f *, Shadow *, ShadowFrame *, f32, f32);

extern SunLight *D_801279d8;
extern s32 D_80128c28;
extern s32 D_8012946c;
extern CamView *D_801298ec;
extern u16 D_8012b0c0;
extern s32 D_8012b0c4;

static inline void set_prims_alpha(ShadowPrims *prims, u8 a) {
    u32 i;
    ShadowPrim *p = prims->arr;
    for (i = 0; i < prims->count; ) {
        p->alpha = a;
        p++;
        i++;
    }
}

void func_80060948(HalNode **renderList, void *view, ShadowFrame *frame, Shadow *sh) {
    Vec3f pos;
    Vec3f delta;
    f32 t;
    f32 scale;
    f32 af;
    s32 a;

    if (frame != NULL) {
        pos.x = frame->pos.x + frame->fwd.x * sh->offsFwd + (frame->up.y * frame->fwd.z - frame->up.z * frame->fwd.y) * sh->offsSide;
        pos.z = frame->pos.z + frame->fwd.z * sh->offsFwd + (frame->up.x * frame->fwd.y - frame->up.y * frame->fwd.x) * sh->offsSide;
        pos.y = func_8005c7e0(pos.x, pos.z, &D_80128c28, NULL);
        t = (pos.y - frame->pos.y) * sh->heightShift;
        pos.x += D_801279d8->x * t;
        pos.z += D_801279d8->z * t;
        pos.y = func_8005c7e0(pos.x, pos.z, &D_80128c28, NULL);
    } else {
        pos.x = sh->localT.x;
        pos.y = sh->localT.y;
        pos.z = sh->localT.z;
    }
    if (renderList != NULL && !func_8001780c(view, NULL, &pos, 1.0f, NULL)) {
        return;
    }
    if (--sh->losTimer <= 0) {
        if (D_8012b0c4 != D_8012946c) {
            D_8012b0c4 = D_8012946c;
            D_8012b0c0 = 0;
        }
        if (D_8012b0c0 < 3U) {
            D_8012b0c0++;
            delta.x = D_801298ec->pos.x - pos.x;
            delta.y = D_801298ec->pos.y - pos.y;
            delta.z = D_801298ec->pos.z - pos.z;
            if (func_8005d7a0(&pos, &delta, &D_80128c28, NULL) != 0) {
                s16 a = sh->alpha;
                sh->alpha = -(a < 0 ? -a : a);
            } else if (sh->alpha <= 0) {
                sh->alpha = (sh->alpha == 0) ? 1 : -sh->alpha;
            }
            sh->losTimer = (func_80003b60() & 7) + 4;
        } else {
            sh->losTimer = func_80003b60() & 7;
        }
    }
    if (sh->alpha == 0) {
        return;
    }
    if (sh->alpha < 0) {
        sh->alpha += 0x20;
        if (sh->alpha >= 0) {
            sh->alpha = 0;
        }
    } else {
        sh->alpha += 0x20;
        if (sh->alpha > 0xFF) {
            sh->alpha = 0xFF;
        }
    }
    if (frame == NULL) {
        scale = sh->maxAlpha;
        a = sh->alpha;
        if (a < 0) a = -a;
        af = (f32)a;
        set_prims_alpha(&sh->prims, (u8)(u32)(scale * af));
    } else {
        t = 1.0f - (pos.y - frame->pos.y) / sh->fadeHeight;
        if (t < 0.0f) {
            return;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }
        {
            f32 scale2, af2, prod;
            do { scale2 = t * sh->maxAlpha; } while (0);
            a = sh->alpha;
            if (a < 0) a = -a;
            af2 = (f32)a;
            prod = scale2 * af2;
            if ((((u32)sh) << 1) & 1U) { sh->offsSide = af2; }
            set_prims_alpha(&sh->prims, (u8)(u32)prod);
        }
        func_800602c4(&pos, sh, frame, 0.5f, 0.5f);
        func_800180b0(sh->localMtx, pos.x, pos.y, pos.z);
    }
    if (renderList != NULL) {
        sh->node.next = *renderList;
        if (sh->node.next != NULL) {
            sh->node.next->prev = &sh->node;
        }
        *renderList = &sh->node;
        sh->node.prev = NULL;
    }
}

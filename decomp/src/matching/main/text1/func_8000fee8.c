/* @rodata_f32 0x43800000=D_800006bc */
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
    f32 m[3][3];
    f32 tx, ty, tz;
} HalMatrix;

typedef struct HalObject {
    u32 f00;
    u32 f04;
    struct HalObject *source;
    u32 flags;
    u8 pad10[0x1C];
    u32 flags2;
    u32 viewStamp;
    s32 solidDL;
    s32 transDL;
} HalObject;

typedef struct {
    s32 dl;
    void *mat;
    HalObject *obj;
} SolidEntry;

typedef struct TransEntry {
    struct TransEntry *next;
    s32 dl;
    void *mat;
    HalObject *obj;
    u8 noSolid;
} TransEntry;

extern u8 func_8000c48c(HalMatrix *, s32, HalObject *, void *);
extern u8 func_8000dc54(HalMatrix *, s32, HalObject *);
extern u8 func_8000fc04(HalMatrix *, s32, HalObject *, void *);

extern u16 D_800ffbc4;
extern HalObject *D_800ffc80[];
extern s32 D_80105f90;
extern SolidEntry D_80107ff0[];
extern s32 D_801097f0;
extern TransEntry D_801097f8[];
typedef struct { u32 stamp; } StampBox;
extern StampBox D_8010c48c;
typedef struct { TransEntry *b[0x60]; } BucketLayer;
extern BucketLayer D_8010f090[];
extern void *D_8010f854;
extern s32 D_8011a864;

u8 func_8000fee8(HalMatrix *modelView, s32 viewToModel, HalObject *obj, void *view) {
    HalObject *src;
    u8 ok = 1;

    if (obj->flags & 4) {
        src = obj->source;
        if (D_8010c48c.stamp == src->viewStamp) {
queue:
            if (src->solidDL != 0) {
                D_80107ff0[D_8011a864].dl = src->solidDL;
                D_80107ff0[D_8011a864].mat = D_8010f854;
                D_80107ff0[D_8011a864].obj = obj;
                D_8011a864++;
            }
            if (src->transDL != 0) {
                s32 z = (s32)(modelView->tz * 256.0f) / 512;
                s32 bucket = (z < 0) ? 0 : ((z >= 0x40) ? 0x3F : z);
                TransEntry *arr = D_801097f8;
                TransEntry *te = &arr[D_80105f90];
                te->next = D_8010f090[D_801097f0].b[bucket];
                D_8010f090[D_801097f0].b[bucket] = te;
                te->dl = src->transDL;
                te->mat = D_8010f854;
                te->obj = obj;
                D_80105f90++;
                te->noSolid = (src->solidDL == 0);
            }
            return ok;
        } else {
            D_800ffc80[D_800ffbc4++] = src;
            if (src->flags & 0x10) {
                if (src->flags & 0x260) {
                    src->flags2 &= ~0x40000000;
                    if (src->flags & 0xC0000000) {
                        if ((s32)obj->flags < 0) {
                            if (!func_8000dc54(modelView, viewToModel, obj)) {
                                return 0;
                            }
                        }
                    } else {
                        if (!func_8000c48c(modelView, viewToModel, src, view)) {
                            return 0;
                        }
                    }
                    src->flags2 |= 0x20000000;
                }
                goto queue;
            } else {
                ok = func_8000fc04(modelView, viewToModel, src, view);
                if (ok != 0) {
                    src->flags2 |= 0x20000000;
                }
                return ok;
            }
        }
    } else if (obj->flags & 8) {
        if (obj->flags & 0x10) {
            if (obj->flags & 0x260) {
                if (obj->flags2 & 0x20000000) {
                    obj->flags2 &= ~0x20000000;
                    return 1;
                }
                obj->flags2 &= ~0x40000000;
                if (obj->flags & 0xC0000000) {
                    if ((s32)obj->flags < 0) {
                        if (!func_8000dc54(modelView, viewToModel, obj)) {
                            return 0;
                        }
                    }
                } else {
                    if (!func_8000c48c(modelView, viewToModel, obj, view)) {
                        return 0;
                    }
                }
            }
            src = obj;
            goto queue;
        }
    }

    if (obj->flags2 & 0x20000000) {
        obj->flags2 &= ~0x20000000;
        if (D_8010c48c.stamp == obj->viewStamp) {
            src = obj->source;
            goto queue;
        }
    }
    return func_8000fc04(modelView, viewToModel, obj, view);
}

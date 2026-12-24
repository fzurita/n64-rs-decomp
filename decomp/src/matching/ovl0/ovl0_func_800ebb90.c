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
    void (*cb)(void);
    union {
        f32 timer;
        struct {
            u8 flagIdx;
            u8 flagVal;
            u8 cntIdx;
            u8 cntOp;
        } cond;
    } u;
    s32 cntVal;
    u8 mode;
    u8 suppressed;
    u8 active;
    u8 padF;
} Slot_800ebb90;

extern Slot_800ebb90 ovl0_D_800fe2d0[];
extern s32 D_80128c30[];
extern u8 D_80129470[];

s32 ovl0_func_800ebb90(f32 arg0) {
    s32 i;
    Slot_800ebb90 *p;
    for (i = 0, p = ovl0_D_800fe2d0; i < 48; i++, p++) {
        if (p->active == 1) {
            switch (p->mode) {
            case 0:
                if (p->u.cond.flagIdx != 0 && D_80129470[p->u.cond.flagIdx - 1] != p->u.cond.flagVal) {
                    continue;
                }
                if (p->u.cond.cntIdx != 0) {
                    if (p->u.cond.cntOp == 0 && D_80128c30[p->u.cond.cntIdx - 1] < p->cntVal) {
                        continue;
                    }
                    if (p->u.cond.cntOp == 1 && D_80128c30[p->u.cond.cntIdx - 1] >= p->cntVal) {
                        continue;
                    }
                }
                break;
            case 1:
                p->u.timer -= arg0;
                if (p->u.timer > 0.0f) {
                    continue;
                }
                break;
            default:
                continue;
            }
            p->active = 0;
            if (p->suppressed == 0) {
                p->cb();
            }
        }
    }
    return 1;
}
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
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
} UncacheSlot;

typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x2C];
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
    s32 f58;
} HalObj;

extern UncacheSlot D_80104720[0x40];
extern u16 D_80104e20;

static __inline__ UncacheSlot *alloc_slot(void) {
    if (D_80104e20 < 0x40) {
        return &D_80104720[D_80104e20++];
    }
    return NULL;
}

s32 func_80012854(HalObj *arg0) {
    UncacheSlot *slot;
    if (arg0->flags & 0x10) {
        slot = alloc_slot();
        if (slot != NULL) {
            slot->f0 = arg0->f3c;
            slot->f4 = arg0->f44;
            slot->f8 = arg0->f48;
            slot->fc = arg0->f4c;
            slot->f10 = arg0->f50;
            slot->f14 = arg0->f54;
            slot->f18 = arg0->f58;
            arg0->flags &= ~0x18;
            return 1;
        }
    }
    return 0;
}

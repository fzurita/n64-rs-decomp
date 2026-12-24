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
    u8 pad0[0x4E];
    u8 active;
    u8 pad4F;
} Slot80;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkC;
} ResEntry;

extern ResEntry *func_8000413c(u32, u32, u32);
extern Slot80 D_80102670[4];

static __inline__ ResEntry *find_res(u32 *slot, u32 id) {
    if (*slot == -1U) {
        u32 i;
        for (i = 0; i < 4; i++) {
            if (D_80102670[i].active) {
                ResEntry *e = func_8000413c(i, id, 0);
                if (e != NULL) {
                    *slot = i;
                    return e;
                }
            }
        }
        return NULL;
    }
    return func_8000413c(*slot, id, 0);
}

s32 func_80005864(u32 arg0, u32 arg1) {
    ResEntry *e = find_res(&arg0, arg1);
    if (e != NULL) {
        if (e->unkC & 4) {
            return e->unk8;
        }
        return e->unk4;
    }
    return 0;
}

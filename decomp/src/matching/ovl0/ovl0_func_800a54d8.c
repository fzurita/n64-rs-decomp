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
    s32 a;
    s32 b;
    s32 c;
} PadRecEntry;

extern s32 pad_press_record_author(s32, PadRecEntry *);
extern void func_800032d8(s32);
extern s32 get_pad_record_active_flag(s32);
extern PadRecEntry ovl0_D_800fd7c0[];
extern s32 ovl0_D_800fe610;
extern s32 D_80121720;

typedef struct {
    u8 pad0[0xBB];
    u8 pad_idx;
    u8 padBC[0x1C0 - 0xBC];
    s32 rec_handle;
    s32 rec_prio;
} CraftRec;

void ovl0_func_800a54d8(CraftRec *arg0, s32 arg1) {
    s32 res;

    if ((D_80121720 & 0x60) != 0) {
        return;
    }
    if (ovl0_D_800fe610 != 0) {
        return;
    }
    if (arg1 < arg0->rec_prio && (get_pad_record_active_flag(arg0->pad_idx) & 0xFF) != 0) {
        return;
    }
    if (arg0->rec_handle != -1) {
        func_800032d8(arg0->rec_handle);
    }
    res = pad_press_record_author(arg0->pad_idx, &ovl0_D_800fd7c0[arg1]);
    arg0->rec_handle = res;
    if (res != -1) {
        arg0->rec_prio = arg1;
    }
}

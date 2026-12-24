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

typedef struct SlotState {
    u8 pad[0x1C];
    s32 f1c;
    s32 f20;
    s32 f24;
} SlotState;
extern SlotState D_8011aa98;
void func_800168dc(s32 *arg0, s32 *arg1, s32 *arg2) {
    SlotState *s = &D_8011aa98;
    if (s->f1c == -1) {
        *arg0 = 0;
        *arg1 = 0;
        *arg2 = 0;
    } else {
        *arg1 = s->f1c;
        *arg2 = s->f20;
        *arg0 = s->f24;
    }
}

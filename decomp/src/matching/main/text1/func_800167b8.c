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
    u8 pad[0x12];
    u8 slots[3];
    u8 count;
} SlotState;
extern SlotState D_8011aa98;
void func_800167b8(void) {
    s32 i;
    for (i = 0; i < D_8011aa98.count; i++) {
        if (D_8011aa98.slots[i] == 1) {
            D_8011aa98.slots[i] = 2;
            return;
        }
    }
}

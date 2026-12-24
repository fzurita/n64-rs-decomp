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
    u8 pad_0[0x10];
    u8 f_0x10;
    u8 pad_11[3];
} SaveSlot;

typedef struct {
    u8 f_0x0;
    u8 pad_1[7];
} SaveScore;

typedef struct {
    u8 pad_0[0x14];
    SaveSlot slots[3];
    u8 pad_50[8];
    SaveScore scores[10];
} SaveData;

extern SaveData D_8012b160;

u8 func_800636a8(void) {
    u8 id;
    u8 i;
    u8 used;
    for (id = 1; id < 255; id++) {
        used = 0;
        for (i = 0; i < 3; i++) {
            if (D_8012b160.slots[i].f_0x10 == id) {
                used = 1;
                break;
            }
        }
        for (i = 0; i < 10; i++) {
            if (D_8012b160.scores[i].f_0x0 == id) {
                used = 1;
                break;
            }
        }
        if (!used) {
            break;
        }
    }
    return id;
}

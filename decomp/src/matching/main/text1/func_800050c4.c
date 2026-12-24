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

typedef struct DriveSlot {
    u8 pad0[0x40];
    void *buf;
    u8 pad44[0xA];
    u8 active;
    u8 pad4f;
} DriveSlot;
typedef struct FileHandle {
    u8 active;
    u8 pad1[0xF];
    u32 drive;
    s32 f14;
} FileHandle;
extern void func_8000227c(void *);
extern DriveSlot D_80102670[4];
extern FileHandle D_801027b0[16];
s32 func_800050c4(s32 arg0) {
    u32 j;
    if (arg0 == -1) {
        u32 i;
        for (i = 0; i < 4; i++) {
            if (D_80102670[i].active == 1) {
                for (j = 0; j < 16; j++) {
                    if (D_801027b0[j].active == 1 && D_801027b0[j].drive == i) {
                        D_801027b0[j].active = 0;
                    }
                }
                func_8000227c(D_80102670[i].buf);
                D_80102670[i].active = 0;
            }
        }
    } else {
        DriveSlot *m = &D_80102670[arg0];
        for (j = 0; j < 16; j++) {
            if (D_801027b0[j].active == 1 && D_801027b0[j].drive == (u32)arg0) {
                D_801027b0[j].active = 0;
            }
        }
        func_8000227c(m->buf);
        m->active = 0;
    }
    return 1;
}

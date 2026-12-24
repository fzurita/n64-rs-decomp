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

typedef struct Glow_800675f8 {
    u8 type;
    u8 pad1[3];
    u8 count;
    u8 pad5;
    u8 frameSlot;
    u8 pad7;
    struct Glow_800675f8 *more;
    u8 padC[0x2C];
} Glow_800675f8;
extern void func_8000227c(void *);
extern u8 D_8012b438;
extern u8 *D_8012b43c;
void func_800675f8(Glow_800675f8 *glow) {
    if (glow->type == 0xFF) return;
    if (glow->type & 0x80) {
        s32 i;
        for (i = 0; i < glow->count; i++) {
            if (glow->more[i].frameSlot != 0) {
                D_8012b43c[D_8012b438++] = glow->more[i].frameSlot;
            }
        }
        func_8000227c(glow->more);
        glow->type = 0xFF;
    } else if (glow->frameSlot != 0) {
        D_8012b43c[D_8012b438++] = glow->frameSlot;
    }
}

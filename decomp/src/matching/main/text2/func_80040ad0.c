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
    u16 unk0;
    u16 next;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 items[5];
    u16 flags;
    u16 state;
    u8 pad18[0xB8 - 0x18];
} ThingB8;

extern u16 *D_8012861c;
extern u16 D_80128628;
extern ThingB8 *D_8012862c;

s32 func_80040ad0(void) {
    ThingB8 *cur = &D_8012862c[D_8012862c[3].next];

    while (D_80128628 < 10) {
        if (cur->state == 4) {
            return 0;
        }
        if ((cur->unk6 == 0xFFFF || cur->unk8 != 0xFFFF) && !(cur->flags & 0x40) && cur->items[0] != 0) {
            s32 i;
            for (i = 0; cur->items[i] != 0; i++) {
                if (i >= 5) {
                    break;
                }
                D_8012861c[D_80128628++] = cur->items[i];
                cur->items[i] = 0;
            }
            cur->flags |= 3;
        }
        cur = &D_8012862c[cur->next];
    }
    return 1;
}

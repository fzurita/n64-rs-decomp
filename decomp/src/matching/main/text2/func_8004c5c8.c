/* @rodata_f32 0x4f000000=D_80031e74 */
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
    u8 unk2;
    u8 unk3;
    u16 flags;
    u16 rate;
    u16 accum;
} AnimSlot;

extern void func_8001d62c(u16, u8, u8, s32);
extern AnimSlot D_80128860[8];

void func_8004c5c8(f32 arg0) {
    s32 i;
    AnimSlot *slot;

    for (i = 0, slot = D_80128860; i < 8; i++, slot++) {
        if (slot->flags != 0) {
            u16 acc = (u32)((f32)slot->accum + arg0 * (f32)slot->rate);
            slot->accum = acc;
            if (acc & 0xFF00) {
                do {
                    slot->accum -= 0x100;
                    func_8001d62c(slot->unk0, slot->unk2, slot->unk3, (slot->flags & 1) ? 1 : -1);
                } while (slot->accum & 0xFF00);
            }
        }
    }
}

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
    u8 pad0[0x20];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s16 unk2C;
    s32 unk30;
    s32 unk34[20];
    u8 unk84[20];
    u8 pad98[0x54];
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    s8 unkF8;
    s32 unkFC;
} Font_800798cc;
extern Font_800798cc *D_80094ff0[];
extern u8 D_8012b530;
extern u16 D_8012b532;
extern s16 D_8012b534;
void func_800798cc(void) {
    u32 i, j;
    for (i = 0; i < 12; i++) {
        Font_800798cc *f = D_80094ff0[i];
        f->unk20 = 0;
        f->unk24 = 0;
        f->unk28 = 0;
        f->unk2C = 0;
        f->unk30 = 0;
        for (j = 0; j < 20; j++) {
            f->unk34[j] = 0;
            f->unk84[j] = 0;
        }
        f->unkF8 = i + 'A';
        f->unkEC = 0;
        f->unkF0 = 0;
        f->unkF4 = 0;
        f->unkFC = 0;
    }
    D_8012b530 = 1;
    D_8012b532 = 0x140;
    D_8012b534 = 0x140;
}

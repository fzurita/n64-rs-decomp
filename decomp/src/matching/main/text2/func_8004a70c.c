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
    u32 unk0;
    void *unk4;
    u8 pad[0x13C];
} Elem_8004a70c;
extern void func_8001700c(s32, void *);
extern s32 D_80128e30;
extern s32 D_80129464;
extern Elem_8004a70c D_801298e8[];
void func_8004a70c(s32 arg0, void *arg1) {
    if (D_80128e30 == 1) {
        (*(void **)((s8 *)(D_80129464) + 4)) = arg1;
    } else {
        D_801298e8[*(s32 *)((s8 *)(arg1) + 0xC)].unk4 = arg1;
    }
    func_8001700c(arg0 + 0x2C, (unsigned char *)(arg1) + 0x28);
}

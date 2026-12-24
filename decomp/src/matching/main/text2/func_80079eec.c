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

typedef struct { u8 pad[6]; u16 unk6; u8 pad2[0x2C]; void *layers[20]; } Font_80079eec;
extern Font_80079eec *D_80094ff0[];
s16 func_80079eec(u32 arg0, u16 arg1) {
    Font_80079eec *temp_a2 = D_80094ff0[arg0 & 0xFFFF];
    void *temp_a1 = temp_a2->layers[arg1];
    void *temp_a0 = *(void **)((s8 *)temp_a1 + 0x10);
    return (s16)(s32)((f32)(s16)(temp_a2->unk6 + (*(u16 *)((s8 *)temp_a0 + (*(u16 *)((s8 *)temp_a1 + 8)) * 4 - 2) - *(u16 *)((s8 *)temp_a0 + 2))) * (*(f32 *)((s8 *)temp_a1 + 0x28)));
}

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

typedef struct { u16 f0; u16 f2; u16 f4; u8 pad[0x18]; u16 f1E; u8 pad2[4]; } BindA4;
extern BindA4 ovl0_D_800fda08[];
extern u16 ovl0_D_800fdb98[];
void ovl0_func_800a4d84(void *arg0) {
    ovl0_D_800fdb98[*(s32 *)((s8 *)arg0 + 0xB8)] |= ovl0_D_800fda08[*(s32 *)((s8 *)arg0 + 0xB8)].f0;
    ovl0_D_800fdb98[*(s32 *)((s8 *)arg0 + 0xB8)] |= ovl0_D_800fda08[*(s32 *)((s8 *)arg0 + 0xB8)].f4;
    ovl0_D_800fdb98[*(s32 *)((s8 *)arg0 + 0xB8)] |= ovl0_D_800fda08[*(s32 *)((s8 *)arg0 + 0xB8)].f2;
    ovl0_D_800fdb98[*(s32 *)((s8 *)arg0 + 0xB8)] |= ovl0_D_800fda08[*(s32 *)((s8 *)arg0 + 0xB8)].f1E;
}

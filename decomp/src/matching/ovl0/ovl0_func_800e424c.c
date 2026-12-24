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

typedef struct { u8 active; u8 pad[7]; s32 view; u8 pad2[0x138]; } Viewport144;
extern u8 func_8001780c(void *, s32, void *, f32, void *);
extern Viewport144 D_801298e8[];
s32 ovl0_func_800e424c(void *arg0, f32 arg1) {
    s32 i;
    for (i = 0; i < 1; i++) {
        Viewport144 *vp = &D_801298e8[i];
        f32 depth;
        if (vp->active != 0 && func_8001780c(&vp->view, 0, arg0, arg1, &depth) != 0) {
            return 1;
        }
    }
    return 0;
}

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

typedef struct { u8 pad0[0x34]; f32 unk34[3]; u8 pad1[0x260]; } Viewer_8006139c;
extern Viewer_8006139c D_8012898c[];
static inline void *get_f34(Viewer_8006139c *p) { return &p->unk34; }
void *func_8006139c(s32 arg0) {
    return get_f34(&D_8012898c[arg0]);
}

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

typedef struct { u32 unk0; f32 unk4[3]; u8 pad[0x290]; } Viewer_80061348;
extern Viewer_80061348 D_8012898c[];
static inline void *get_f4(Viewer_80061348 *p) { return &p->unk4; }
void *func_80061348(s32 arg0) {
    return get_f4(&D_8012898c[arg0]);
}

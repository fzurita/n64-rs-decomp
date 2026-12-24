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

typedef struct { u8 b[4]; } U4_8006004c;
typedef struct { u8 pad[0x24]; U4_8006004c unk24; u8 pad2[8]; } Entry_8006004c;
extern Entry_8006004c D_800937d0[];
extern u8 D_80121710;
void func_8006004c(U4_8006004c *arg0) {
    *arg0 = D_800937d0[D_80121710].unk24;
}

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
    void (*f0)(void);
    void (*f4)(void);
    void (*f8)(void);
    void (*fc)(void);
} LevelFuncs;
extern LevelFuncs ovl0_D_800fc040[];
extern s32 D_80121740;
void ovl0_func_800b8c28(void) {
    ovl0_D_800fc040[D_80121740].fc();
}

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
    u16 f0;
    u8 pad2[0x22];
} Elem24;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
} StructC430;

extern void *func_800020c0(s32, s32);
extern s32 D_8010c3c8;
extern s32 D_8010c3d0;
extern StructC430 D_8010c430;
extern u16 D_8011aaf0;
extern void **D_8011aafc;
extern void **D_8011ab00;
extern u16 D_8011ab04;
extern Elem24 *D_8011ab08;

void func_80018a80(u16 arg0, u16 arg1) {
    s32 i;

    D_8011aaf0 = arg0;
    D_8011ab04 = arg1;
    D_8011ab08 = func_800020c0(D_8011aaf0 * sizeof(Elem24), 0);
    D_8011aafc = func_800020c0(D_8011ab04 * 4, 0);
    D_8011ab00 = func_800020c0(D_8011aaf0 * 4, 0);
    for (i = 0; i < D_8011aaf0; i++) {
        D_8011ab08[i].f0 = 0;
    }
    for (i = 0; i < D_8011ab04; i++) {
        D_8011aafc[i] = NULL;
    }
    D_8010c3d0 = D_8010c430.f18;
    D_8010c3c8 = D_8010c430.f1C;
}

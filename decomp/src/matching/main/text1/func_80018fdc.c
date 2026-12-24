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
    u8 pad2[0xA];
    u16 size;
    u16 pal;
    u8 *ptr;
    u8 pad14[0x10];
} Elem24;

extern void func_8001d82c(u16);
extern void func_80018ef8(u16, u16);
extern u8 *D_8010c3d0;
extern u16 D_8011aaf0;
extern Elem24 *D_8011ab08;

void func_80018fdc(u16 arg0) {
    u8 *dst;
    u8 *src;
    s32 rem;
    s32 i;
    u16 pal;

    func_8001d82c(arg0);
    src = D_8011ab08[arg0].ptr + D_8011ab08[arg0].size;
    dst = D_8011ab08[arg0].ptr;
    D_8011ab08[arg0].f0 = 0;
    rem = D_8010c3d0 - src;
    if (rem != 0) {
        u8 *d = dst;
        i = rem;
        while (i > 0) {
            *(u32 *)d = *(u32 *)src;
            src += 4;
            d += 4;
            i -= 4;
        }
    }
    D_8010c3d0 = D_8011ab08[arg0].ptr + rem;
    for (i = 0; i < D_8011aaf0; i++) {
        if (D_8011ab08[i].f0 != 0 && D_8011ab08[i].ptr > D_8011ab08[arg0].ptr) {
            D_8011ab08[i].ptr -= D_8011ab08[arg0].size;
        }
    }
    pal = D_8011ab08[arg0].pal;
    if (pal != 0xFFFF) {
        for (i = 0; i < D_8011aaf0; i++) {
            if (D_8011ab08[i].f0 != 0 && D_8011ab08[i].pal == pal) {
                return;
            }
        }
        func_80018ef8(pal, D_8011ab08[i].f0);
    }
}

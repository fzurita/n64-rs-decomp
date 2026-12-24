/* @rodata_f32 0x3f000000=ovl0_D_8009a328 */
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

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x20]; f32 f20, f24, f28, f2C, f30; } Bounds_7990;
typedef struct { u8 active; u8 pad[0x291]; s16 f292; s32 f294; u8 pad2[8]; } Player2A0;
typedef struct { u8 pad[0x18]; s32 f18; } S_121710;
typedef struct { s32 w[4]; s8 b; } Str17;
extern s32 sprintf(char *, const char *, ...);
extern s16 func_800373bc(void *, void *, s32, s32);
extern void func_8004dcec(const char *, s32, s32, s32);
extern u8 func_8004e608(const char *);
extern void ovl0_func_800b8150(void);
extern void ovl0_func_800c3b78(void);
extern const char ovl0_D_8009a2d0[];
extern const char ovl0_D_8009a2e4[];
extern const char ovl0_D_8009a2f4[];
extern const char ovl0_D_8009a2fc[];
extern const char ovl0_D_8009a308[];
extern const Str17 ovl0_D_8009a314;
extern const char *ovl0_D_800fbcec[];
extern const char *ovl0_D_800fcf90[];
extern void *ovl0_D_800fcfb4[];
extern S_121710 D_80121710;
extern s32 D_80121740;
extern Bounds_7990 D_80127990;
extern Vec3 D_801288b8;
extern Player2A0 D_80128988[];
void ovl0_func_800ed280(s32 *arg0) {
    char buf[0x50];
    f32 id[8];
    s32 i;
    D_801288b8.y = 0.0f;
    D_801288b8.x = D_80127990.f20 + (D_80127990.f24 - D_80127990.f20) * 0.5f;
    D_801288b8.z = D_80127990.f2C + (D_80127990.f30 - D_80127990.f2C) * 0.5f;
    if (D_80121740 == 0x14) {
        D_80128988[0].f294 = 0;
        sprintf(buf, ovl0_D_8009a2d0);
        func_8004dcec(buf, 0, 0, 0);
        id[0] = 0.0f;
        func_800373bc((void *)&ovl0_func_800c3b78, id, 2, 0x64);
        sprintf(buf, ovl0_D_8009a2e4, ovl0_D_800fbcec[0]);
        func_8004dcec(buf, 0, 0, 0);
        D_80128988[0].f292 = func_800373bc((void *)&ovl0_func_800b8150, id, 4, 0x64);
        return;
    }
    for (i = 0; i < 1; i++) {
        Player2A0 *p = &D_80128988[i];
        if (p->active != 0) {
            p->f294 = arg0[i];
            if (!func_8004e608(ovl0_D_800fcf90[p->f294])) {
                sprintf(buf, ovl0_D_8009a2f4, (p->f294 != 6) ? ovl0_D_8009a2fc : ovl0_D_8009a308, ovl0_D_800fcf90[p->f294]);
                if (p->f294 == 3 && (D_80121710.f18 & 2)) {
                    __builtin_memcpy(buf, &ovl0_D_8009a314, 17);
                }
                func_8004dcec(buf, 0, 1, 0x10000);
            }
            id[0] = (f32)i;
            func_800373bc(ovl0_D_800fcfb4[p->f294], id, 4, 0x64);
            if (!func_8004e608(ovl0_D_800fbcec[p->f294])) {
                sprintf(buf, ovl0_D_8009a2e4, ovl0_D_800fbcec[p->f294]);
                func_8004dcec(buf, 0, 1, 0x10000);
            }
            p->f292 = func_800373bc((void *)&ovl0_func_800b8150, id, 4, 0x64);
        }
    }
}

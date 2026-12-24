/* @rodata_f32 0x4f000000=D_80031e58 */
/* @rodata_f64 0x41f0000000000000=D_80031e50 */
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

typedef struct { u16 f0; u8 pad2[0xA]; s32 fC; s32 f10; } Tex_8004be50;
typedef struct { Tex_8004be50 *tex; s16 numFrames; u16 flags; u32 framePos; u32 speed; } Anim_8004be50;
extern void func_8001d520(Tex_8004be50 *, void *);
extern s32 func_8001d728(u16);
extern s32 D_80128850;
extern Anim_8004be50 *D_80128854;
void func_8004be50(f32 dt) {
    s32 n;
    Anim_8004be50 *a = D_80128854;
    for (n = D_80128850; n > 0; n--, a++) {
        if (a->flags & 0x4000) {
            u16 frame = a->framePos >> 8;
            a->framePos = (u32)((f32)a->framePos + (f32)a->speed * dt);
            if (frame != (a->framePos >> 8)) {
                Tex_8004be50 *tex;
                frame = (a->framePos >> 8) % a->numFrames;
                a->tex->f10 = func_8001d728(a->tex->f0);
                tex = a->tex;
                func_8001d520(tex, (u8 *)tex + ((tex->fC * frame) + 0x14));
            }
        }
    }
}

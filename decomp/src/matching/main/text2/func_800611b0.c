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
    u32 f_0x0;
    u8 pad_4[0x20];
    u32 f_0x24;
    u8 pad_28[0xc];
} UnkEntry;

extern char D_80033730[];
extern s32 D_801288cc;
extern s32 D_801294f0;
extern u32 func_8000548c(s32, char *);
extern u8 *func_800020c0(u32, s32);
extern s32 func_800051dc(s32, s32, s32, char *, s32);
extern u8 func_800055a0(s32, s32, s32, s32, u32, void *);
extern u8 func_800053a0(s32, s32);
extern void func_8005fa34(void *, u32, s32);
extern void func_8000227c(void *);

s32 func_800611b0(s32 arg0) {
    u32 sz;
    u8 *buf;
    s32 fh;
    u32 off;
    u16 cnt;
    u16 i;
    s32 res = 0;

    sz = func_8000548c(D_801288cc, D_80033730);
    buf = func_800020c0(sz, 0);
    fh = func_800051dc(D_801294f0, 0, D_801288cc, D_80033730, 0);
    func_800055a0(D_801294f0, 0, fh, 0, sz, buf);
    func_800053a0(D_801294f0, fh);
    func_8005fa34(buf, sz, arg0);

    off = *(u32 *)(buf + 4);
    if (off <= sz && (off & 3) == 0) {
        cnt = *(u16 *)(buf + off);
        if (cnt < 0x29) {
            for (i = 0; i < cnt; i++) {
                UnkEntry *e;
                if (off >= sz) break;
                e = (UnkEntry *)((u8 *)(off + (u32)buf) + 4);
                if (e->f_0x0 == 0 || (e->f_0x0 & 3) != 0 || e->f_0x0 > sz) break;
                if (e->f_0x24 == 0 || (e->f_0x24 & 3) != 0 || e->f_0x24 > sz) break;
                off += 0x34;
            }
            if (i == cnt) {
                res = arg0;
            }
        }
    }
    func_8000227c(buf);
    return res;
}

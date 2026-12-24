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
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
    u16 pad8;
    s8 unkA;
} TexInfo;

typedef struct {
    u8 pad0[0x14];
    TexInfo *info;
    s32 offset;
    u8 slot;
} ReqItem;

extern u8 func_800055a0(s32, s32, s32, s32, s32, void *);
extern ReqItem *func_80007654(s32);
extern void *func_8001d728(u16);
extern void func_8001d764(u16, void *);
extern s32 *func_8001d76c(u16);
extern void func_8001d78c(u16, s32 *);
extern u8 D_801285f0[];
extern s32 D_80128618;

void func_800409cc(s32 *arg0) {
    while (1) {
        ReqItem *req = func_80007654(*arg0);
        s32 *buf1 = (s32 *)func_8001d728(req->info->unk4);
        s32 *buf2 = func_8001d76c(req->info->unk6);
        s32 i;
        s32 sz = 0x820;

        func_800055a0(*arg0, 0, D_80128618, req->offset * 0x820, sz, buf1);
        for (i = 0; i < 8; i++) {
            buf2[i] = buf1[0x200 + i];
        }
        func_8001d764(req->info->unk4, buf1);
        func_8001d78c(req->info->unk6, buf2);
        req->info->unkA = 1;
        D_801285f0[req->slot] = 0;
    }
}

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

typedef struct DmaReq {
    s32 len;
    s32 src;
    s32 dst;
    s32 mq;
    u8 type;
    u8 pad[3];
} DmaReq;
extern s32 func_80007654(s32);
extern void func_800079dc(s32);
extern s32 osPiStartDma();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern s32 D_80102e60;
extern s32 D_80102e80;
extern DmaReq D_80102ea0[];
extern s32 D_801042a0;
extern s32 D_801042a4;
extern volatile s32 D_801042a8;
extern s32 D_801042ac;
void func_80005ca0(void) {
    while (1) {
        func_80007654(D_801042ac);
        D_801042a8 = 1;
        while (D_801042a0 != D_801042a4) {
            DmaReq *req = &D_80102ea0[D_801042a0];
            D_801042a0 = (D_801042a0 + 1) % 256;
            if (req->type == 0) {
                osPiStartDma(&D_80102e60, 1, 0, req->src, req->dst, req->len, &D_80102e80);
                osRecvMesg(&D_80102e80, 0, 1);
                func_800079dc(D_801042ac);
            } else {
                if (D_801042a0 == D_801042a4) {
                    D_801042a8 = 0;
                }
                osSendMesg(req->mq, 1, 0);
            }
        }
        D_801042a8 = 0;
    }
}

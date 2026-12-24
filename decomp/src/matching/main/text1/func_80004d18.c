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

typedef struct OSMesgQueue { u8 pad[0x18]; } OSMesgQueue;
typedef struct DriveSlot { u8 pad[0x4E]; u8 active; u8 pad4f; } DriveSlot;
typedef struct FileHandle { u8 active; u8 pad[0x17]; } FileHandle;
typedef struct SysCfg { u8 pad[0x31]; u8 flag31; } SysCfg;
extern void *func_800020c0(u32, s32);
extern s32 func_80003bb0(void *, void *, u32);
extern void func_80003d68(s32);
extern s32 func_80004a90();
extern s32 func_80005ab0(void *, s32);
extern void func_80005f80(void);
extern s32 func_80007358(s32, s32, s32, void *);
extern u8 func_800074cc(s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern void func_80029e50(s32, void *, void *, s32);
extern void osSendMesg(void *, s32, s32);
extern SysCfg *D_801018a0;
extern s32 D_80102390;
extern s32 D_801023b0;
extern s32 D_80102490[8];
extern OSMesgQueue D_801024b0[8];
extern s32 D_80102570;
extern s32 D_80102580;
extern s32 D_80102598;
extern s32 D_8010259c;
extern u8 D_80102660;
extern void *D_80102664;
extern DriveSlot D_80102670[4];
extern FileHandle D_801027b0[16];
extern u32 D_80102930;
extern s32 D_80102934;
extern s32 D_80102938;
extern s32 D_8010293c;
extern void *D_80102940;
extern s32 D_80102944;
extern s32 D_80102e44;
extern u8 D_b0131ea0[];
extern u8 D_b0131ee0[];
extern u8 D_00000040[];
u8 func_80004d18(s32 arg0) {
    u32 i;
    D_80102e44 = 0x4000;
    for (i = 0; (s32)i < 8; i++) {
        osCreateMesgQueue(&D_801024b0[i], &D_80102490[i], 1);
    }
    osCreateMesgQueue(&D_80102580, &D_80102570, 1);
    osSendMesg(&D_80102580, 1, 0);
    func_80029e50(0x96, &D_801023b0, &D_80102390, 8);
    for (i = 3; (s32)i >= 0; i--) {
        D_80102670[i].active = 0;
    }
    for (i = 15; (s32)i >= 0; i--) {
        D_801027b0[i].active = 0;
    }
    if (D_801018a0->flag31 != 0) {
        D_8010293c = arg0;
        D_80102938 = arg0;
        if (arg0 != 0) {
            D_80102940 = func_800020c0(arg0, 0x81);
        }
    } else {
        D_8010293c = 0;
        D_80102938 = 0;
        D_80102940 = NULL;
    }
    func_80005ab0(D_80102940, D_80102938);
    i = (u32)D_00000040;
    D_80102598 = 0;
    D_8010259c = 8;
    D_80102660 = 0;
    D_80102930 = i >> 5;
    D_80102664 = func_800020c0(i, 0x81);
    func_80003d68(func_80003bb0(D_b0131ea0, D_80102664, i));
    D_80102934 = (s32)D_b0131ee0;
    func_80005f80();
    D_80102944 = func_80007358(8, 0x2000, 0x20, &func_80004a90);
    return func_800074cc(D_80102944);
}

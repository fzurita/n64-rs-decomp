/* @rodata_f64 0x41f0000000000000=ovl2_D_80096470 */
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
    u8 pad0[2];
    u8 craft;
    u8 pad1[0x4D];
    void *instance;
    u8 pad2[0xE8];
} CsSlot;

typedef struct {
    u32 kind;
    u32 frame;
    u16 unk8;
    u16 craft;
    u32 angle;
    u32 arg2;
    u32 arg3;
} CsEvent;

typedef struct {
    u8 pad[0x4E];
    u16 numEvents;
    u8 pad2[0x8];
    CsEvent events[1];
} CsScript;

extern void *func_80050c98(void *, void *, void **);
extern void ovl2_func_8009fc28(void *, void *, void *, void *, f32);
extern s32 ovl2_D_80096458;
extern s32 ovl2_D_80096464;
extern CsSlot *ovl2_D_800a28e0;
extern CsScript *ovl2_D_800a28e4;

void ovl2_func_8009b4bc(void) {
    u16 i;

    for (i = 0; i < ovl2_D_800a28e4->numEvents; i++) {
        if (ovl2_D_800a28e4->events[i].kind == 0xB &&
            ovl2_D_800a28e4->events[i].frame == 0 &&
            ovl2_D_800a28e4->events[i].arg2 == 0) {
            u16 craft = ovl2_D_800a28e4->events[i].craft;
            switch (ovl2_D_800a28e0[craft].craft) {
            case 2:
            case 15:
            case 16: {
                f32 angle = (f32)ovl2_D_800a28e4->events[i].angle;
                void *infoA;
                void *infoB;
                void *nodeA = func_80050c98(ovl2_D_800a28e0[craft].instance, &ovl2_D_80096458, &infoA);
                void *nodeB = func_80050c98(ovl2_D_800a28e0[craft].instance, &ovl2_D_80096464, &infoB);
                ovl2_func_8009fc28(nodeA, nodeB, infoA, infoB, angle);
                break;
            }
            }
        }
    }
}

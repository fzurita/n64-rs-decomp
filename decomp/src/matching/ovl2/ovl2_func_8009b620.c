/* @rodata_f32 0x3f800000=ovl2_D_80096478 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 from;
    f32 to;
    f32 start;
    f32 end;
    u16 slot;
    u8 active;
    u8 pad13;
} CsWingRot;

typedef struct {
    u8 pad0[2];
    u8 craft;
    u8 pad3[0x4D];
    void *instance;
    u8 pad54[0xE8];
} CsSlot;

extern f32 func_8005ad34(f32);
extern void *func_80050c98(void *, const char *, void **);
extern void ovl2_func_8009fc28(void *, void *, void *, void *, f32);

extern CsWingRot ovl2_D_800a1ba0[16];
extern CsSlot *ovl2_D_800a28e0;
extern const char ovl2_D_80096458[];
extern const char ovl2_D_80096464[];

void ovl2_func_8009b620(f32 dt) {
    u16 i;
    for (i = 0; i < 0x10; i++) {
        if (ovl2_D_800a1ba0[i].active != 0) {
            CsWingRot *s = &ovl2_D_800a1ba0[i];
            u16 type = ovl2_D_800a28e0[s->slot].craft;
            f32 k = (dt - s->start) / (s->end - s->start);
            if (k > 1.0f) {
                k = 1.0f;
                s->active = 0;
                s->from = s->to;
            } else if (k < 0.0f) {
                k = 0.0f;
            }
            k = func_8005ad34(k);
            switch (type) {
            case 2:
            case 15:
            case 16: {
                f32 angle = (s->to - s->from) * k + s->from;
                void *infoA;
                void *infoB;
                void *nodeA = func_80050c98(ovl2_D_800a28e0[s->slot].instance, ovl2_D_80096458, &infoA);
                void *nodeB = func_80050c98(ovl2_D_800a28e0[s->slot].instance, ovl2_D_80096464, &infoB);
                ovl2_func_8009fc28(nodeA, nodeB, infoA, infoB, angle);
                break;
            }
            default:
                s->active = 0;
                break;
            }
        }
    }
}

/* @rodata_f32 0x3f800000=ovl1_D_80099488,ovl1_D_800994a8 0x4f000000=ovl1_D_800994a4 0x437f0000=ovl1_D_800994ac */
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

typedef struct Layer {
    u8 pad00[0x14];
    u32 flags;
    u8 pad18[0x17];
    u8 alpha;
} Layer;

typedef struct BgSlot {
    void *bd;
    u8 pad04[0x11];
    u8 isSpecial;
    u8 ready;
    u8 pad17;
    f32 fade;
    f32 scale;
    u8 reqId;
    char name[0x20];
    u8 state;
    u8 pad42[6];
} BgSlot;

extern void func_80007d2c(char *, char *);
extern s32 func_80007e08(char *, char *);
extern void func_800590cc(void *, Layer *, s32);
extern Layer *ovl1_func_800a4e38(void *);
extern u8 ovl1_func_800a5078(void *, char *);
extern u8 ovl1_func_800a512c(u8 *);

extern char ovl1_D_8009924c[];
extern void *ovl1_D_800c0868;
extern s8 ovl1_D_800c0952;
extern BgSlot ovl1_D_800c0970[3];

void ovl1_func_800af450(u8 slot, char *newName, f32 dt) {
    u8 doneId;
    u8 finished;
    u8 i;
    u8 j;

    if (newName != NULL) {
        func_80007d2c(ovl1_D_800c0970[slot].name, newName);
        ovl1_D_800c0970[slot].state = 4;
        return;
    }

    finished = 0;
    for (i = 0; i < 3; i++) {
        if (ovl1_D_800c0970[i].state == 0) {
            finished = ovl1_func_800a512c(&doneId);
            break;
        }
    }

    for (j = 0; j < 3; j++) {
        i = (ovl1_D_800c0952 + j) % 3;
        switch (ovl1_D_800c0970[i].state) {
        case 4:
            if (ovl1_D_800c0970[i].fade > 0.0f) {
                ovl1_D_800c0970[i].fade -= dt;
            }
            if (ovl1_D_800c0970[i].fade <= 0.0f) {
                ovl1_D_800c0970[i].fade = 0.0f;
                ovl1_D_800c0970[i].reqId = ovl1_func_800a5078(ovl1_D_800c0970[i].bd, ovl1_D_800c0970[i].name);
                ovl1_D_800c0970[i].ready = 0;
                ovl1_D_800c0970[i].state = 0;
            }
            break;
        case 0:
            if (finished == 1) {
                u8 k;
                for (k = 0; k < 3; k++) {
                    if (ovl1_D_800c0970[k].reqId == doneId) {
                        ovl1_D_800c0970[k].ready = 1;
                        ovl1_D_800c0970[k].state = 2;
                        ovl1_D_800c0970[k].isSpecial = (func_80007e08(ovl1_D_800c0970[k].name, ovl1_D_8009924c) == 0);
                        break;
                    }
                }
            }
            break;
        case 1:
            ovl1_D_800c0970[i].fade -= dt;
            if (ovl1_D_800c0970[i].fade < 0.0f) {
                ovl1_D_800c0970[i].fade = 0.0f;
                ovl1_D_800c0970[i].state = 3;
            }
            break;
        case 2:
            ovl1_D_800c0970[i].fade += dt;
            if (ovl1_D_800c0970[i].fade > 1.0f) {
                ovl1_D_800c0970[i].fade = 1.0f;
                ovl1_D_800c0970[i].state = 3;
            }
            break;
        case 3:
            break;
        }
    }

    for (i = 0; i < 3; i++) {
        Layer *l = ovl1_func_800a4e38(ovl1_D_800c0970[i].bd);
        f32 a;
        u8 alpha;

        l->flags &= ~3;
        a = ovl1_D_800c0970[i].fade * ovl1_D_800c0970[i].scale;
        if (a > 0.0f && a < 1.0f) {
            l->flags |= 3;
        }
        alpha = (u8)(a * 255.0f);
        l->alpha = alpha;
        func_800590cc(ovl1_D_800c0868, l, alpha != 0);
    }
}

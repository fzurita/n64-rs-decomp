typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 m[3][4];
} Mtx3x4;

typedef struct {
    u8 active;
    u8 pad1[7];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[0x14];
    f32 f2C;
    f32 f30;
    Mtx3x4 mtx;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
    u8 pad78[0xCC];
} Slot144;

extern void func_80011394(void *);
extern void func_800127ac(void);
extern void func_800129b4(s32);
extern void func_800129c4(s32);
extern void func_800129d4(s32);
extern void func_800129e4(void *);
extern void func_80017e0c(Mtx3x4 *);
extern void func_800b89e8(f32 *, f32 *);

extern s32 D_80121740;
extern Slot144 D_801298e8[];

void func_8004a484(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        Slot144 *slot = &D_801298e8[i];

        if (slot->active != 0) {
            s32 saved8;
            s32 saved10;
            s32 saved14;
            Mtx3x4 savedMtx;

            if (D_80121740 == 10) {
                func_800129b4(0);
            } else if (slot->f74 == 0) {
                if (D_80121740 == 7) {
                    func_800129e4(NULL);
                    func_800129b4(1);
                } else {
                    func_800129b4(0);
                }
            } else {
                func_800129e4(&slot->f74);
                func_800129b4(1);
            }

            saved8 = slot->f8;
            slot->f8 = slot->f64;
            saved10 = slot->f10;
            saved14 = slot->f14;
            slot->f14 = 0;
            slot->f10 = 0;
            func_80011394(&slot->f8);
            func_800127ac();
            func_800129b4(0);

            slot->f8 = slot->f68;
            slot->f14 = 0;
            slot->f10 = 0;
            func_80011394(&slot->f8);
            func_800127ac();
            func_800129b4(0);

            slot->f8 = saved8;
            func_80011394(&slot->f8);

            slot->f8 = slot->f6C;
            if (slot->f8 != 0) {
                f32 saved2C;
                f32 saved30;

                func_800127ac();
                saved2C = slot->f2C;
                saved30 = slot->f30;
                func_800b89e8(&slot->f2C, &slot->f30);
                func_800129b4(1);
                func_800129d4(0);
                func_800129c4(1);
                func_800129e4(NULL);
                func_80011394(&slot->f8);
                func_800129d4(1);
                func_800129b4(0);
                slot->f2C = saved2C;
                slot->f30 = saved30;
            }

            func_800127ac();
            slot->f10 = saved10;
            slot->f14 = saved14;
            slot->f8 = slot->f70;
            savedMtx = slot->mtx;
            func_80017e0c(&slot->mtx);
            func_80011394(&slot->f8);
            slot->mtx = savedMtx;
        }
    }
}

/* @rodata_f32 0x3f800000=ovl1_D_8009947c 0x40400000=ovl1_D_80099480 */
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
    u8 f04;
    u8 f05;
} SaveData;

typedef struct {
    char s[4];
} Name4;

typedef struct {
    s32 f00;
    u8 pad04[8];
    SaveData *data;
    char name[4];
    u8 active;
    u8 pad15[3];
    f32 f18;
    f32 f1C;
    u8 pad20[0x28];
} SaveSlot;

extern char *func_80007d2c(char *, void *);
extern s32 sprintf(char *, void *, ...);
extern s32 func_8002bca0(char *);
extern u8 func_80063338(void);
extern s8 func_80063348(void);
extern void func_800635d4(SaveData *, void *);
extern SaveData *func_80063928(u8);
extern s32 ovl1_func_800a54e0(s32, s32, u16);
extern f32 ovl1_func_800afb64(f32);
extern void ovl1_func_800afdac(void *);
extern void ovl1_func_800bc448(u8, char *);
extern Name4 ovl1_D_80099228;
extern s32 ovl1_D_8009924c;
extern s32 ovl1_D_80099474;
extern s32 ovl1_D_800c08fc;
extern s8 ovl1_D_800c0951;
extern s8 ovl1_D_800c0952;
extern SaveSlot ovl1_D_800c0970[3];

void ovl1_func_800af1c8(void) {
    char buf[0x20];
    u8 info[0x18];
    u8 mask;
    u32 i;

    mask = func_80063338();
    ovl1_D_800c0952 = func_80063348();
    ovl1_D_800c0951 = (3 - ovl1_D_800c0952) % 3;
    for (i = 0; i < 3; i++) {
        void *arg;
        if ((mask >> i) & 1) {
            u8 val;
            ovl1_D_800c0970[i].data = func_80063928(i);
            val = ovl1_D_800c0970[i].data->f05;
            if (val > 15) {
                val = 15;
            }
            sprintf(buf, &ovl1_D_80099474, val);
            func_80007d2c(ovl1_D_800c0970[i].name, ovl1_D_800c0970[i].data);
            if (func_8002bca0(ovl1_D_800c0970[i].name) != 3) {
                *(Name4 *)ovl1_D_800c0970[i].name = ovl1_D_80099228;
            }
            ovl1_D_800c0970[i].active = ovl1_D_800c0970[i].data->f04;
            func_800635d4(ovl1_D_800c0970[i].data, info);
            arg = info;
        } else {
            ovl1_D_800c0970[i].data = NULL;
            ovl1_D_800c0970[i].active = 0;
            *(Name4 *)ovl1_D_800c0970[i].name = ovl1_D_80099228;
            sprintf(buf, &ovl1_D_8009924c);
            arg = NULL;
        }
        ovl1_func_800afdac(arg);
        ovl1_func_800a54e0(ovl1_D_800c0970[i].f00, ovl1_D_800c08fc, i * 20);
        ovl1_func_800bc448(i, buf);
        ovl1_D_800c0970[i].f18 = 0.0f;
        ovl1_D_800c0970[i].f1C = 1.0f;
    }
    ovl1_func_800afb64((f32)ovl1_D_800c0951 / 3.0f);
}

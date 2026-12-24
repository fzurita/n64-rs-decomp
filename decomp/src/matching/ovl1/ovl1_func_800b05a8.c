/* @rodata_f32 0x3d4ccccd=ovl1_D_8009961c 0x3f400000=ovl1_D_80099620 0x3f000000=ovl1_D_80099624 0x3f800000=ovl1_D_80099628,ovl1_D_80099630 0x3fb33333=ovl1_D_8009962c 0x41e80000=ovl1_D_80099634 0x40600000=ovl1_D_80099638 0x42b40000=ovl1_D_8009963c 0x42140000=ovl1_D_80099640 0x43b40000=ovl1_D_80099644 */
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

typedef struct Mtx {
    f32 m[12];
} Mtx;

typedef struct ObjNode {
    struct ObjNode *next;
    struct ObjNode *prev;
    u8 pad08[0x14];
    Mtx mtx;
} ObjNode;

extern void func_80017e4c(Mtx *, f32, f32, f32);
extern void func_80017e80(Mtx *, f32, f32, f32);
extern void func_80017edc(Mtx *, f32);
extern void func_80017f78(Mtx *, f32);
extern void func_80018014(Mtx *, f32);
extern void func_800180f0(Mtx *, f32, f32, f32);
extern f32 func_8002b2e0(f32);
extern s32 sprintf(char *, char *, ...);
extern ObjNode *func_80050c98(void *, char *, s32);
extern f32 func_8005ad34(f32);
extern char ovl1_D_800995f4[];
extern void *ovl1_D_800c08dc;

void ovl1_func_800b05a8(ObjNode **head, f32 arg1, f32 arg2, f32 arg3) {
    char buf[0x10];
    Mtx mtx;
    u8 i;

    if (arg1 > 0.05f) {
        f32 sc = arg1 * 0.75f;
        f32 s;
        func_800180f0(&mtx, sc, sc, sc);
        s = func_8005ad34(arg3);
        if (s > 0.5f) {
            s = 1.0f - s;
        }
        s = 1.0f - (s / 1.4f);
        func_80017e80(&mtx, s, s, s);
        func_80017edc(&mtx, (func_8002b2e0(arg2 / 29.0f) * 3.5f) + 90.0f);
        func_80017f78(&mtx, func_8002b2e0(arg2 / 37.0f) * 3.5f);
        func_80018014(&mtx, func_8005ad34(arg1) * 360.0f);
        func_80018014(&mtx, func_8005ad34(arg3) * 360.0f);
        func_80017e4c(&mtx, 0.0f, 0.5f, 15.0f);
        for (i = 0; i < 5; i++) {
            ObjNode *obj;
            sprintf(buf, ovl1_D_800995f4, 4 - i);
            obj = func_80050c98(ovl1_D_800c08dc, buf, 0);
            obj->mtx = mtx;
            obj->next = *head;
            if (obj->next != NULL) {
                obj->next->prev = obj;
            }
            do { obj->prev = NULL; } while (0);
            *head = obj;
        }
    }
}

/* @rodata_f32 0x3d4ccccd=ovl1_D_80099690 0x43340000=ovl1_D_80099694 0x3ecccccd=ovl1_D_80099698 0x3ba3d70a=ovl1_D_8009969c 0x43000000=ovl1_D_800996a0 0x3d102de0=ovl1_D_800996a4 0x43200000=ovl1_D_800996a8 0x3ce8d10f=ovl1_D_800996ac 0x40133333=ovl1_D_800996b0 0x3f000000=ovl1_D_800996b4 0x40000000=ovl1_D_800996b8 0x42b40000=ovl1_D_800996bc 0x40600000=ovl1_D_800996c8 */
/* @rodata_f64 0x4056800000000000=ovl1_D_800996c0 */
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

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    u8 pad0[0xC];
    Node node;
    u8 pad14[0x14];
    s32 mtx[16];
} ModelInst;

typedef struct {
    u8 pad0[4];
    s16 x;
    s16 y;
    f32 f08;
    u8 pad0C[9];
    u8 active;
    u8 pad16[2];
    f32 f18;
    f32 f1C;
    u8 pad20[0x24];
    f32 rot;
} SaveSlot;

extern f32 func_80017dc0(f32, f32);
extern s32 func_80017e4c(void *, f32, f32, f32);
extern s32 func_80017edc(void *, f32);
extern s32 func_80017f78(void *, f32);
extern s32 func_80018014(void *, f32);
extern s32 func_800180f0(void *, f32, f32, f32);
extern f32 func_8005ad34(f32);
extern double fabs(double);
extern ModelInst *ovl1_D_800c08e0[];
extern Node *ovl1_D_800c0964;
extern SaveSlot ovl1_D_800c0970[];

void ovl1_func_800b0aac(s32 arg0, f32 arg1) {
    u8 i;

    if (arg1 > 0.05f) {
        for (i = 0; i < 3; i++) {
            SaveSlot *s = &ovl1_D_800c0970[i];
            if (s->active != 0) {
                f32 sc = arg1 * 0.4f * s->f08 * s->f18 * s->f1C;
                if (sc > 0.005f) {
                    f32 tx = ((f32)s->x + 128.0f) * 0.0352f;
                    f32 ty = (((f32)s->y + 160.0f) * 0.02842f) - 2.3f;
                    ModelInst *inst = ovl1_D_800c08e0[i];
                    void *mtx = inst->mtx;
                    Node *n;
                    f32 ang;

                    func_800180f0(mtx, sc, sc, sc);
                    func_80017edc(mtx, 180.0f);
                    s->rot += (s->f08 * 0.5f) + 2.0f;
                    ang = func_80017dc0(s->rot, 180.0f) - 90.0f;
                    s->rot += func_8005ad34((f32)(fabs((f64)ang) / 90.0)) * 3.5f;
                    func_80017f78(mtx, ang);
                    func_80018014(mtx, 180.0f);
                    func_80017e4c(mtx, tx, ty, 15.0f);
                    n = &inst->node;
                    n->next = ovl1_D_800c0964;
                    if (ovl1_D_800c0964 != NULL) {
                        ovl1_D_800c0964->prev = n;
                    }
                    n->prev = NULL;
                    ovl1_D_800c0964 = n;
                }
            }
        }
    }
}

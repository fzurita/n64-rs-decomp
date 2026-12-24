/* @rodata_f32 0x3b800000=ovl1_D_800971b0 0xbd4ccccd=ovl1_D_800971b4 */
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

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ModelDefRoot {
    u8 pad00[0x10];
    void *objs;
} ModelDefRoot;

typedef struct ModelDef {
    u8 pad00[0x10];
    ModelDefRoot *root;
} ModelDef;

typedef struct ModelInst {
    ModelDef *def;
    void *f04;
    u8 pad08[0x20];
    u8 mtx[0x30];
} ModelInst;

typedef struct Actor {
    u8 pad00[0x10];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
} Actor;

typedef struct ScrollerObj {
    char *name;
    ModelInst *inst;
    Actor *actor;
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
} ScrollerObj;

typedef struct FlyObj {
    ModelInst *inst;
    f32 t;
    u8 pad08[0x48];
    Vec3 pos;
    Vec3 ang;
    Vec3 prevPos;
    Vec3 spline;
    Vec3 offset;
    void *glow;
} FlyObj;

extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017edc(void *, f32);
extern void func_80017f78(void *, f32);
extern void func_80018014(void *, f32);
extern void func_800180f0(void *, f32, f32, f32);
extern Actor *func_8003ef00(void *, char *);
extern Actor *func_8003efc8(void *, Vec3 *, char *);
extern void *func_8004bd04(ModelInst *);
extern void func_8004dcec(char *, void *, s32, s32);
extern ModelInst *func_8004e714(char *);
extern void func_800503a4(void *, f32 *);
extern void func_80050dc0(ModelInst *, void *, s32, s32);
extern void func_8005acf4(Vec3 *, Vec3 *, Vec3 *, Vec3 *, f32);
extern char *ovl1_func_8009f838(char *);
extern s32 sprintf(char *, char *, ...);

extern char ovl1_D_80097188[];
extern char ovl1_D_80097194[];
extern char ovl1_D_800971a4[];
extern u8 ovl1_D_800bdbb4[];
extern char *ovl1_D_800bdbb8[][4];
extern char *ovl1_D_800bdbf8[][4];
extern u8 ovl1_D_800bdc38[3];
extern u8 ovl1_D_800bdc3c[];
extern ScrollerObj ovl1_D_800bfb60[2];
extern FlyObj ovl1_D_800bfbd0[];
extern void *ovl1_D_800bfe7c;

void ovl1_func_800aa570(u8 idx) {
    char name[0x40];
    f32 tint[3];
    u16 i = 0;

    ovl1_D_800bfb60[i].name = ovl1_D_80097188;
    i++;
    ovl1_D_800bfb60[i].name = ovl1_D_80097194;
    i++;

    for (i = 0; i < 2; i++) {
        ScrollerObj *o = &ovl1_D_800bfb60[i];
        Actor *g;
        void *mtx;

        o->inst = func_8004e714(ovl1_func_8009f838(o->name));
        if (i == 1) {
            tint[0] = (f32)ovl1_D_800bdc38[0] / 256.0f;
            tint[1] = (f32)ovl1_D_800bdc38[1] / 256.0f;
            tint[2] = (f32)ovl1_D_800bdc38[2] / 256.0f;
            { ScrollerObj *o1 = &ovl1_D_800bfb60[1]; func_800503a4(o1->inst->def->root->objs, tint); }
        }
        g = func_8003ef00(ovl1_D_800bfe7c, o->name + 1);
        o->actor = g;
        o->pos = g->pos;
        o->rot = g->rot;
        o->scale = g->scale;
        mtx = o->inst->mtx;
        func_800180f0(mtx, o->scale.x, o->scale.y, o->scale.z);
        func_80017edc(mtx, o->rot.x);
        func_80017f78(mtx, o->rot.y);
        func_80018014(mtx, o->rot.z);
        func_80017e4c(mtx, o->pos.x, o->pos.y, o->pos.z);
    }

    func_80050dc0(ovl1_D_800bfb60[0].inst, NULL, 0x60000, 0);
    func_80050dc0(ovl1_D_800bfb60[1].inst, NULL, 0x60000, 0);

    for (i = 0; i < 4; i++) {
        char *pkg = ovl1_D_800bdbf8[idx][i];
        if (pkg == NULL) {
            break;
        }
        func_8004dcec(pkg, NULL, 1, 0x10000);
    }

    for (i = 0; i < ovl1_D_800bdbb4[idx]; i++) {
        Actor *a;
        ovl1_D_800bfbd0[i].inst = func_8004e714(ovl1_D_800bdbb8[idx][i]);
        ovl1_D_800bfbd0[i].inst->f04 = ovl1_D_800bdc3c;
        ovl1_D_800bfbd0[i].t = (f32)i * -0.05f;
        ovl1_D_800bfbd0[i].glow = func_8004bd04(ovl1_D_800bfbd0[i].inst);
        sprintf(name, ovl1_D_800971a4, (u16)(i % 3));
        a = func_8003efc8(ovl1_D_800bfe7c, &ovl1_D_800bfbd0[i].spline, name);
        ovl1_D_800bfbd0[i].offset = a->pos;
        func_8005acf4(&ovl1_D_800bfbd0[i].spline, &ovl1_D_800bfbd0[i].offset, &ovl1_D_800bfbd0[i].pos, &ovl1_D_800bfbd0[i].ang, 0.0f);
        ovl1_D_800bfbd0[i].prevPos.x = 0.0f;
        ovl1_D_800bfbd0[i].prevPos.y = 0.0f;
        ovl1_D_800bfbd0[i].prevPos.z = 0.0f;
    }
}

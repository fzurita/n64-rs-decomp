/* @rodata_f32 0x3f800000=ovl1_D_80096894,ovl1_D_800968b0 0x40000000=ovl1_D_80096898 0x42340000=ovl1_D_8009689c 0x3df00000=ovl1_D_800968a0 0x42c35000=ovl1_D_800968a4 0x3e99999a=ovl1_D_800968a8 0x3dcccccd=ovl1_D_800968ac 0x3fe66666=ovl1_D_800968b4 0xc1000000=ovl1_D_800968b8 0x425c0000=ovl1_D_800968bc 0x3f4ccccd=ovl1_D_800968c0 0x437a0000=ovl1_D_800968c4 0x3faccccd=ovl1_D_800968c8 */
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
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 m[12];
} HalMatrix;

typedef struct HalLight {
    struct HalLight *next;
    struct HalLight *prev;
    u8 type;
    u8 pad09[3];
    Vec3 pos;
    Vec3 dir;
    Vec3 color;
    f32 range;
    f32 f34;
    u8 pad38[0x20];
} HalLight;

typedef struct {
    void *root;
    HalLight *lights;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    f32 fov;
    f32 nearClip;
    f32 farClip;
    HalMatrix mtx;
} HalView;

typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
    Vec3 rot;
    f32 scale;
} SceneObj;

typedef struct {
    u8 pad0[0x28];
    HalMatrix mtx;
} ModelInst;

typedef struct {
    char *name;
    ModelInst *inst;
    SceneObj *obj;
    Vec3 pos;
    Vec3 *rotPtr;
    f32 scale;
} BridgeModel;

typedef struct {
    u8 pad0[0x14];
    u32 flags;
    u8 pad18[0x18];
} Sprite;

extern void func_800129b4(s32);
extern s32 func_800129c4(s32);
extern s32 func_800129d4(s32);
extern void func_80017e0c(HalMatrix *);
extern s32 sprintf(char *, void *, ...);
extern s32 func_8003db14(void *);
extern SceneObj *func_8003ef00(s32, char *);
extern char *func_8004d09c(u16);
extern s32 func_8004dbe0(void);
extern void func_8004dcec(void *, s32, s32, s32);
extern ModelInst *func_8004e714(void *);
extern void func_80050dc0(ModelInst *, s32, s32, s32);
extern void func_80058cc0(s32, Sprite *, s32);
extern s32 func_80058fec(s32);
extern void func_800590cc(s32, Sprite *, s32);
extern s32 func_8005afcc(s32, s32);
extern u8 func_8005b368(s32);
extern void *func_8005b468(s32);
extern u8 func_8005b4e0(s32, u8);
extern void func_80077130(s32, s32, s32, s32);
extern void func_800777f8(s32);
extern s32 func_80078334(s32, char *, s32, s32, s16, s16);
extern s32 func_800789ec(s32, s32, s32, s16, s16, s32, f32);
extern void func_800799e0(s32, s32);
extern void *func_80079a70(s32, char *, s32, s16, s16);
extern void func_80079ba0(s32, s32, s32);
extern void func_80079bc8(s32, s32, void *);
extern void func_8008d91c(s32, s32, s32);
extern s32 func_8008db88(s32, s32, s32);
extern void *ovl1_func_8009f838(char *);
extern void ovl1_func_800a2520(void);
extern void ovl1_func_800a274c(s32);
extern void ovl1_func_800a28fc(s32, u8);
extern void ovl1_func_800a2ae0(s32, s32);
extern void ovl1_func_800a2e74(u8);
extern s32 ovl1_func_800a4c2c(char *, s32, s32, s32, s32, s32);
extern Sprite *ovl1_func_800a4e38(s32);
extern s32 ovl1_func_800a4fe8(s32);
extern s32 func_800847e8(s32, s32, void *, s32);
extern s32 ovl1_D_80096840;
extern char ovl1_D_80096850[];
extern char ovl1_D_80096858[];
extern char ovl1_D_80096864[];
extern char ovl1_D_8009686c[];
extern s32 ovl1_D_80096874;
extern s32 ovl1_D_8009688c;
extern s32 ovl1_D_800bda30;
extern s32 ovl1_D_800bda34;
extern s32 ovl1_D_800bda38;
extern u8 ovl1_D_800bee1b;
extern u8 ovl1_D_800bee1c;
extern u8 ovl1_D_800bee1e;
extern u8 ovl1_D_800bee1f;
extern s8 ovl1_D_800bee20;
extern u8 ovl1_D_800bee21;
extern u8 ovl1_D_800bee22;
extern u8 ovl1_D_800bee23;
extern u8 ovl1_D_800bee24;
extern u8 ovl1_D_800bee25;
extern u8 ovl1_D_800bee27;
extern u8 ovl1_D_800bee28;
extern s32 ovl1_D_800bee2c;
extern s32 ovl1_D_800bee30;
extern f32 ovl1_D_800bee64;
extern f32 ovl1_D_800bee6c;
extern f32 ovl1_D_800bee74;
extern f32 ovl1_D_800bee78;
extern HalLight ovl1_D_800bee80[4];
extern HalView ovl1_D_800befe0;
extern s32 ovl1_D_800bf03c;
extern s32 ovl1_D_800bf040;
extern s32 ovl1_D_800bf044;
extern s32 ovl1_D_800bf048;
extern BridgeModel ovl1_D_800bf050[4];
extern s32 ovl1_D_800bf0d0;
extern Sprite *ovl1_D_800bf0d4;
extern Sprite *ovl1_D_800bf0d8;
extern Sprite ovl1_D_800bf0e0;
extern s32 ovl1_D_800bf304;
extern s32 ovl1_D_800bf308;
extern s32 ovl1_D_800bf30c;
extern s32 ovl1_D_800bf310;
extern f32 ovl1_D_800bfa04;
extern f32 ovl1_D_800bfa08;
extern u8 D_80121732;
extern s32 D_8012946c;
extern s32 D_801294f0;

void ovl1_func_8009fce0(u8 arg0, u32 arg1, u32 arg2) {
    char buf[40];
    u32 i;

    ovl1_D_800bee30 = arg2;
    if (!(arg1 & arg2)) {
        arg1 = 1;
    }
    ovl1_D_800bee21 = 0xFF;
    for (i = 0; i < 19; i++) {
        if (arg1 & (1 << i)) {
            ovl1_D_800bee23 = ovl1_D_800bee22 = ovl1_D_800bee21 = i;
            break;
        }
    }
    ovl1_D_800bee27 = 0;
    ovl1_D_800bee2c = 0xFFFFFF;
    ovl1_D_800bee1b = 0;
    ovl1_D_800bee1c = 0;
    ovl1_D_800bee20 = 0;
    ovl1_D_800bee1e = 0;
    ovl1_D_800bfa04 = 0.0f;
    ovl1_D_800bfa08 = 0.0f;
    ovl1_D_800bee64 = 1.0f;
    ovl1_D_800bee6c = 2.0f;
    func_8005b4e0(0, D_80121732);
    ovl1_D_800bf310 = 0;
    ovl1_D_800bee1f = 0;
    func_8005b368(3);
    func_8005afcc(D_801294f0, 5);
    func_8008d91c(0x74, 0, 0xFD);
    func_8008d91c(0x7F, 0, 0xFE);
    ovl1_D_800bf040 = func_800847e8(3, 5, func_8005b468(5), 0);
    ovl1_D_800bf044 = func_8008db88(0x2A, 0x3C, 0x40);
    ovl1_D_800bee28 = arg0;
    D_8012946c = 0;
    ovl1_D_800bee74 = ovl1_D_800bee78 = 0.0f;
    ovl1_D_800befe0.lights = ovl1_D_800bee80;
    ovl1_D_800befe0.f08 = 0;
    ovl1_D_800befe0.f0C = 0;
    ovl1_D_800befe0.f10 = 0x200;
    ovl1_D_800befe0.f14 = 0x154;
    ovl1_D_800befe0.f18 = 0x100;
    ovl1_D_800befe0.f1C = 0xAA;
    ovl1_D_800befe0.fov = 45.0f;
    ovl1_D_800befe0.nearClip = 0.1171875f;
    ovl1_D_800befe0.farClip = 97.65625f;
    func_80017e0c(&ovl1_D_800befe0.mtx);
    func_800129b4(1);
    func_800129c4(1);
    func_800129d4(0);
    ovl1_D_800bf03c = func_80058fec(0x40);
    for (i = 0; i < 4; i++) {
        ovl1_D_800bee80[i].prev = (i == 0) ? NULL : &ovl1_D_800bee80[i - 1];
        ovl1_D_800bee80[i].next = (i < 3) ? &ovl1_D_800bee80[i + 1] : NULL;
        ovl1_D_800bee80[i].type = 1;
        ovl1_D_800bee80[i].pos.x = 0.0f;
        ovl1_D_800bee80[i].pos.y = 0.0f;
        ovl1_D_800bee80[i].pos.z = 0.0f;
        ovl1_D_800bee80[i].dir.x = 0.0f;
        ovl1_D_800bee80[i].dir.y = 1.0f;
        ovl1_D_800bee80[i].dir.z = 0.0f;
        ovl1_D_800bee80[i].color.x = 0.3f;
        ovl1_D_800bee80[i].color.y = 0.3f;
        ovl1_D_800bee80[i].color.z = 0.3f;
        ovl1_D_800bee80[i].range = 0.0f;
        ovl1_D_800bee80[i].f34 = 1.0f;
    }
    ovl1_D_800bee80[1].type = 0;
    ovl1_D_800bee80[1].color.x = 0.1f;
    ovl1_D_800bee80[1].color.y = 0.1f;
    ovl1_D_800bee80[1].color.z = 0.1f;
    ovl1_D_800bee80[2].type = 2;
    ovl1_D_800bee80[2].pos.x = 0.0f;
    ovl1_D_800bee80[2].pos.z = 0.0f;
    ovl1_D_800bee80[2].color.x = 1.0f;
    ovl1_D_800bee80[2].color.y = 1.0f;
    ovl1_D_800bee80[2].color.z = 1.8f;
    ovl1_D_800bee80[2].pos.y = -8.0f;
    ovl1_D_800bee80[2].range = 55.0f;
    ovl1_D_800bee80[3].type = 2;
    ovl1_D_800bee80[3].pos.x = 0.0f;
    ovl1_D_800bee80[3].pos.y = 0.0f;
    ovl1_D_800bee80[3].pos.z = 0.0f;
    ovl1_D_800bee80[3].color.x = 0.8f;
    ovl1_D_800bee80[3].color.y = 0.8f;
    ovl1_D_800bee80[3].color.z = 0.8f;
    ovl1_D_800bee80[3].range = 250.0f;
    ovl1_D_800bf048 = func_8003db14(&ovl1_D_80096840);
    ovl1_D_800bf050[0].name = ovl1_D_80096850;
    ovl1_D_800bf050[1].name = ovl1_D_80096858;
    ovl1_D_800bf050[2].name = ovl1_D_80096864;
    ovl1_D_800bf050[3].name = ovl1_D_8009686c;
    func_8004dbe0();
    func_8004dcec(&ovl1_D_80096874, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        SceneObj *obj;
        ovl1_D_800bf050[i].inst = func_8004e714(ovl1_func_8009f838(ovl1_D_800bf050[i].name));
        func_80017e0c(&ovl1_D_800bf050[i].inst->mtx);
        func_80050dc0(ovl1_D_800bf050[i].inst, 0, 0x14800000, 0);
        obj = func_8003ef00(ovl1_D_800bf048, ovl1_D_800bf050[i].name + 1);
        ovl1_D_800bf050[i].obj = obj;
        ovl1_D_800bf050[i].pos = obj->pos;
        ovl1_D_800bf050[i].rotPtr = &obj->rot;
        ovl1_D_800bf050[i].scale = obj->scale;
    }
    func_80050dc0(ovl1_D_800bf050[0].inst, 0, 0x40000, 0);
    func_800777f8(0);
    func_80077130(ovl1_D_800bf03c, 0, 0xA, 0x80);
    func_80077130(ovl1_D_800bf03c, 2, 2, 0x80);
    func_80077130(ovl1_D_800bf03c, 6, 1, 0x200);
    func_80079ba0(2, 0x200, 0);
    func_800799e0(0, 0xA);
    func_800799e0(2, 0xA);
    func_800799e0(6, 0x14);
    func_80079bc8(0, 0, &ovl1_D_800bda34);
    func_80079bc8(0, 1, &ovl1_D_800bda34);
    func_80079bc8(0, 2, &ovl1_D_800bda30);
    func_80079bc8(0, 3, &ovl1_D_800bda30);
    ovl1_func_800a2ae0(0, 0);
    ovl1_D_800bf304 = func_80078334(0, func_8004d09c(ovl1_D_800bee21), 0x10, 0, -0x100, 0x75);
    ovl1_D_800bf308 = func_80078334(0, func_8004d09c(0x39), 0x10, 2, -0x100, -0xA3);
    func_80079bc8(2, 0, &ovl1_D_800bda34);
    func_80079a70(2, func_8004d09c(0x36), 0, -0x100, 0x97);
    func_80079bc8(6, 0, &ovl1_D_800bda38);
    ovl1_D_800bf30c = func_800789ec(6, 0x3C, 0, -0x94, -0x5F, 0x96, 1.35f);
    sprintf(buf, &ovl1_D_8009688c, ovl1_D_800bee21);
    ovl1_D_800bf0d0 = ovl1_func_800a4c2c(buf, 2, 0x40, 0x14, 4, D_801294f0);
    ovl1_D_800bf0d4 = ovl1_func_800a4e38(ovl1_D_800bf0d0);
    ovl1_D_800bf0d8 = &ovl1_D_800bf0e0;
    ovl1_D_800bf0d4->flags |= 0x09000003;
    *ovl1_D_800bf0d8 = *ovl1_D_800bf0d4;
    ovl1_func_800a2520();
    ovl1_func_800a274c(ovl1_D_800bf03c);
    ovl1_func_800a2e74(ovl1_D_800bee21);
    func_80058cc0(ovl1_D_800bf03c, ovl1_D_800bf0d4, 0xA);
    func_80058cc0(ovl1_D_800bf03c, ovl1_D_800bf0d8, 0xA);
    func_800590cc(ovl1_D_800bf03c, ovl1_D_800bf0d4, 1);
    func_800590cc(ovl1_D_800bf03c, ovl1_D_800bf0d8, 1);
    ovl1_func_800a28fc(ovl1_D_800bf03c, ovl1_D_800bee21);
    ovl1_func_800a4fe8(5);
    ovl1_D_800bee25 = 0;
    ovl1_D_800bee24 = 0;
}

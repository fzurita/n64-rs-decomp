/* @rodata_base_mod8 4 */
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

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct HalMatrix {
    f32 m[12];
} HalMatrix;

typedef struct HalView {
    u32 unk00;
    u32 lights;
    u32 bitmaps;
    u32 backBitmaps;
    s32 width;
    s32 height;
    s32 centerX;
    s32 centerY;
    f32 fovDeg;
    f32 zNear;
    f32 zFar;
    HalMatrix matrix;
} HalView;

typedef struct HalLight {
    struct HalLight *next;
    struct HalLight *prev;
    u8 type;
    u8 pad09[3];
    f32 unk0C[6];
    f32 color[3];
    u32 unk30[2];
    u8 pad38[0x20];
} HalLight;

typedef struct ModelInst {
    u32 unk00;
    void *lodDist;
    u8 pad08[0x20];
    HalMatrix local;
} ModelInst;

typedef struct StaticActor {
    u8 pad00[0x10];
    Vec3f pos;
    Vec3f euler;
    f32 scale;
    u8 pad2C[0x14];
    f32 pathTime;
    f32 pathLean;
} StaticActor;

typedef struct HangarEntry {
    const char *name;
    ModelInst *inst;
    StaticActor *actor;
    Vec3f pos;
    Vec3f rot;
    Vec3f vel;
    u8 pad30[0xC];
    f32 scale;
    u16 flags;
    u8 pad42[6];
    u8 shadow[0x1C4];
    void *glow;
    u8 route[0xC];
    f32 routePos;
    f32 routeTime;
    f32 routeLean;
    u32 sound[2];
    u32 soundFlags;
    u8 pad234[0x38];
    u16 pitch;
    u16 slideBack;
    u8 isCopy;
    u8 pad271[2];
    u8 volume;
    u8 firstCopy;
    u8 pad275[3];
} HangarEntry;

typedef struct HangarRoute {
    u8 spline[0xC];
    Vec3f *origin;
    Vec3f start;
    f32 time;
    f32 lean;
} HangarRoute;

extern void *memset(void *, s32, u32);
extern void *func_800020c0(s32, s32);
extern void func_800129b4(s32);
extern void func_80012a50(s32);
extern void func_80012a78(s32);
extern void func_80017e0c(HalMatrix *);
extern void func_80017e4c(HalMatrix *, f32, f32, f32);
extern void func_80017edc(HalMatrix *, f32);
extern void func_80017f78(HalMatrix *, f32);
extern void func_80018014(HalMatrix *, f32);
extern void func_800180f0(HalMatrix *, f32, f32, f32);
extern s32 func_8002bca0(const char *);
extern void *func_8003db14(const char *);
extern StaticActor *func_8003ef00(void *, const char *);
extern StaticActor *func_8003efc8(void *, void *, const char *);
extern void func_8004bbf8(const char *);
extern void *func_8004bd04(ModelInst *);
extern u16 func_8004bfc0(const char *, const char *);
extern void func_8004c218(s32);
extern void func_8004c30c(u16, f32, s32);
extern char *func_8004d09c(s32);
extern void func_8004dbe0(void);
extern void func_8004dcec(const char *, void *, s32, s32);
extern ModelInst *func_8004e714(const char *);
extern void func_80050dc0(ModelInst *, void *, s32, s32);
extern void *func_80058fec(s32);
extern void func_8005ac90(void *, Vec3f *, Vec3f *);
extern void func_8005acf4(void *, Vec3f *, Vec3f *, Vec3f *, f32);
extern void func_8005afcc(s32, s32);
extern void func_8005b368(s32);
extern void *func_8005b468(s32);
extern void func_8005b4e0(s32, u8);
extern void func_80077130(void *, s32, s32, s32);
extern void func_800777f8(s32);
extern void *func_80078334(s32, const char *, s32, s32, s32, s32);
extern void func_800799e0(s32, s32);
extern void func_80079a70(s32, const char *, s32, s16, s16);
extern void func_80079ba0(s32, s32, s32);
extern void func_80079bc8(s32, s32, u8 *);
extern void *func_800847e8(s32, s32, void *, void *);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_8008d91c(s32, s32, s32);
extern s32 func_8008db88(s32, s32, s32);
extern void ovl1_func_8009c6ac(u8);
extern void ovl1_func_8009f110(void *, u16, u8 *);
extern void ovl1_func_8009fa68(void);
extern void ovl1_func_8009fbd0(u8, u8);
extern u32 ovl1_func_800bcfb8(u8);
extern s32 sprintf(char *, const char *, ...);

typedef struct GameInfo {
    u32 flags;
    u8 pad04[6];
    u8 vol;
    u8 pad0B[5];
    u32 nabooKey;
} GameInfo;
extern GameInfo D_80121728;
extern u32 D_8012946c;
extern s32 D_801294f0;
extern u16 D_8012b0c8[];

extern u8 ovl1_D_800bd720;
extern u8 ovl1_D_800bd724;
extern u8 ovl1_D_800bd738[];
extern u8 ovl1_D_800bd744[];
extern u8 ovl1_D_800bd860[];
extern f32 ovl1_D_800bd86c[];
extern void *ovl1_D_800bd8cc;
extern u8 ovl1_D_800bd8d0[];
extern u8 ovl1_D_800bd8d4[];
extern u8 ovl1_D_800bd8d8[];
extern const char *ovl1_D_800bd8dc[];
extern u8 ovl1_D_800bd928[];
extern f32 ovl1_D_800bd93c[];
extern char ovl1_D_800be880[];
extern u8 ovl1_D_800be960;
extern f32 ovl1_D_800be968;
extern HalLight ovl1_D_800be970[];
extern void *ovl1_D_800be9c8;
extern void *ovl1_D_800be9cc;
extern HalView ovl1_D_800be9d0;
extern u8 ovl1_D_800bea2d;
extern u8 ovl1_D_800bea2e;
extern u8 ovl1_D_800bea2f;
extern u8 ovl1_D_800bea30;
extern u32 ovl1_D_800bea38;
extern f32 ovl1_D_800bea40;
extern u8 ovl1_D_800bea44;
extern u8 ovl1_D_800bea47;
extern u8 ovl1_D_800bea48;
extern Vec3f ovl1_D_800bea80[];
extern Vec3f ovl1_D_800beae0[];
extern HangarRoute ovl1_D_800bebf0[];
extern u8 ovl1_D_800becc8;
extern void *ovl1_D_800beccc;
extern s32 ovl1_D_800becd4;
extern u8 ovl1_D_800bed68[];
extern u8 ovl1_D_800bed70;
extern void *ovl1_D_800bed78;
extern u32 ovl1_D_800bed80[];
extern u16 ovl1_D_800beda0;
extern u16 ovl1_D_800beda2;
extern u16 ovl1_D_800beda4;
extern u16 ovl1_D_800beda6;
extern u16 ovl1_D_800beda8;
extern u16 ovl1_D_800bedaa;
extern u16 ovl1_D_800bedac;
extern u16 ovl1_D_800bedae;
extern u16 ovl1_D_800bedb0;
extern u16 ovl1_D_800bedb2;
extern u16 ovl1_D_800bedb4;
extern u16 ovl1_D_800bedb6;
extern u16 ovl1_D_800bedb8;
extern HangarEntry *ovl1_D_800bedbc;

static __inline__ void Hangar_AddEntry(u16 *dst, const char *name, u16 flags) {
    *dst = ovl1_D_800beda0;
    ovl1_D_800bedbc[ovl1_D_800beda0].name = name;
    ovl1_D_800bedbc[ovl1_D_800beda0].flags = flags;
    ovl1_D_800beda0++;
}

static __inline__ const char *Hangar_ParseLabel(const char *s) {
    s32 n = 0;
    s32 j;
    const u8 *p = (const u8 *)s;
    for (j = 1; p[j] != 0 && p[j] != '#' && p[j] != '*'; j++) {
        ovl1_D_800be880[n++] = p[j];
    }
    ovl1_D_800be880[n] = 0;
    return ovl1_D_800be880;
}

void ovl1_func_8009a3f4(u8 player, s8 level, u32 craftMask, u8 index) {
    char buf[0x80];
    u32 i;
    u32 lastOne;
    StaticActor *g;
    StaticActor *spl;

    if (D_80121728.flags & 2) {
        ovl1_D_800bd860[5] = 0xB;
        ovl1_D_800bd86c[3] = ovl1_D_800bd86c[3] / 2.0f;
    }
    ovl1_D_800bed70 = 0;
    for (i = 0; i < 8; i++) {
        ovl1_D_800bed68[i] = 0;
    }
    func_8005b4e0(0, D_80121728.vol);
    ovl1_D_800bed78 = NULL;
    ovl1_D_800bea30 = player;
    ovl1_D_800bea38 = craftMask;
    ovl1_D_800bea44 = 0;
    ovl1_D_800be960 = 0;
    if ((u8)level == 6) {
        ovl1_D_800bea44 = 0;
    }
    for (i = 0; i < 8; i++) {
        if (ovl1_D_800bd738[i + 1] == (u8)level) {
            ovl1_D_800bea44 = i + 1;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (ovl1_D_800bd744[i] == ovl1_D_800bea44) {
            ovl1_D_800bea47 = i;
            ovl1_D_800bea48 = i;
            break;
        }
    }
    ovl1_D_800bea2d = (ovl1_func_800bcfb8(index) & 0x20) != 0;
    ovl1_D_800bea2e = (ovl1_func_800bcfb8(index) & 0x40) != 0;

    D_8012946c = 0;
    ovl1_D_800be968 = 0.0f;
    ovl1_D_800be9d0.width = 0x200;
    ovl1_D_800be9d0.height = 0x154;
    ovl1_D_800be9d0.centerX = 0x100;
    ovl1_D_800be9d0.centerY = 0xAA;
    ovl1_D_800be9d0.lights = 0;
    ovl1_D_800be9d0.bitmaps = 0;
    ovl1_D_800be9d0.backBitmaps = 0;
    ovl1_D_800bea2f = D_80121728.nabooKey != 0;
    ovl1_D_800bea40 = 1.0f;
    ovl1_D_800be9d0.fovDeg = 45.0f;
    ovl1_D_800be9d0.zNear = 0.1171875f;
    ovl1_D_800be9d0.zFar = 93.75f;
    func_80017e0c(&ovl1_D_800be9d0.matrix);
    func_800129b4(0);
    func_80012a50(1);
    func_80012a78(1);
    ovl1_D_800be9c8 = func_80058fec(8);
    for (i = 0; i < 1; i++) {
        ovl1_D_800be970[i].prev = (i > 0) ? &ovl1_D_800be970[i - 1] : NULL;
        ovl1_D_800be970[i].next = (i < 0) ? &ovl1_D_800be970[i + 1] : NULL;
        ovl1_D_800be970[i].type = 0;
        ovl1_D_800be970[i].unk0C[0] = 0.0f;
        ovl1_D_800be970[i].unk0C[1] = 0.0f;
        ovl1_D_800be970[i].unk0C[2] = 0.0f;
        ovl1_D_800be970[i].unk0C[3] = 0.0f;
        ovl1_D_800be970[i].unk0C[4] = 0.0f;
        ovl1_D_800be970[i].unk0C[5] = 0.0f;
        ovl1_D_800be970[i].color[0] = 0.0f;
        ovl1_D_800be970[i].color[1] = 0.0f;
        ovl1_D_800be970[i].color[2] = 0.0f;
        ovl1_D_800be970[i].unk30[0] = 0;
        ovl1_D_800be970[i].unk30[1] = 0;
    }
    ovl1_D_800be970[0].type = 0;
    ovl1_D_800be970[0].color[0] = 3.9f;
    ovl1_D_800be970[0].color[1] = 3.5f;
    ovl1_D_800be970[0].color[2] = 3.1f;

    ovl1_D_800bd8cc = func_8003db14("frontend/hangar");
    ovl1_D_800beda0 = 0;
    ovl1_D_800bedbc = func_800020c0(56 * sizeof(HangarEntry), 0);
    ovl1_D_800beda2 = 48;

    Hangar_AddEntry(&ovl1_D_800bedb0, "+hangar", 0x000E);
    Hangar_AddEntry(&ovl1_D_800beda6, "+snowspeeder", 0x0621);
    Hangar_AddEntry(&ovl1_D_800bedb8, "+xwing", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "+awing", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "+ywing", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "+vwing", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "+falcon", 0x0221);
    Hangar_AddEntry(&ovl1_D_800bedb2, "+tie_inter", 0x0421);
    Hangar_AddEntry(&ovl1_D_800bedb6, "+koelsch", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "-r2d2*1", 0x0180);
    Hangar_AddEntry(&ovl1_D_800beda6, "-r2d2*2", 0x0180);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*1", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*2", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*3", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*4", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*5", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*6", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*7", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#1", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#2", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#3", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#4", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#6", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#1", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#2", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#3", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#4", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#5", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#6", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-container#1", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-container#2", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-container#3", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-container#4", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda8, "-roof", 0);
    Hangar_AddEntry(&ovl1_D_800beda6, "-floor_fl", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-floor_fr", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-floor_bl", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-floor_br", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-ceiling", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_ceiling", 0x0012);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_front", 0x0012);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_west", 0x0012);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_east", 0x0012);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_south", 0x0012);
    Hangar_AddEntry(&ovl1_D_800bedaa, "-transport*1", 0x0820);
    Hangar_AddEntry(&ovl1_D_800bedac, "-transport*2", 0x0820);
    Hangar_AddEntry(&ovl1_D_800bedae, "-stars", 0x0026);
    Hangar_AddEntry(&ovl1_D_800bedb4, ovl1_D_800bd8dc[index], 0x0822);

    func_8004c218(0x10);
    func_8004bbf8("frontend/ref_TM");
    ovl1_func_8009fa68();
    func_8004dbe0();
    func_8004dcec("frontend/hangar/hangar", NULL, 0, 0);
    func_8004dcec("pl_crafts/snowspeeder", NULL, 0, 0);
    func_8004dcec("pl_crafts/falcon", NULL, 0, 0);
    func_8004dcec((D_80121728.flags & 2) ? "pl_crafts/rmobil" : "pl_crafts/vwing", NULL, 0, 0);
    func_8004dcec("pl_crafts/xwing", NULL, 0, 0);
    func_8004dcec("pl_crafts/ywing", NULL, 0, 0);
    func_8004dcec("imp_stuff/tieinter", NULL, 0, 0);
    if (ovl1_D_800bea2f != 0) {
        func_8004dcec("pl_crafts/koelsch", NULL, 0, 0);
    }
    func_8004dcec("pl_crafts/awing", NULL, 0, 0);
    if (func_8002bca0(ovl1_D_800bd8dc[index]) != 0) {
        sprintf(buf, "frontend/%s/%s", ovl1_D_800bd8dc[index] + 1, ovl1_D_800bd8dc[index] + 1);
        func_8004dcec(buf, NULL, 0, 0);
    } else {
        ovl1_D_800beda2--;
    }
    func_8004dcec("reb_stuff/r_pilot", NULL, 0, 0);
    ovl1_D_800beda4 = func_8004bfc0("rp_run", "reb_stuff/r_pilot_anm");
    func_8004c30c(ovl1_D_800beda4, 12.0f, 0);

    lastOne = 0;
    for (i = 0; i < ovl1_D_800beda2; i++) {
        HangarEntry *e = (HangarEntry *)((u32)(i * sizeof(HangarEntry)) + (u32)ovl1_D_800bedbc);
        u8 last = e->name[func_8002bca0(e->name) - 1];
        const char *model;
        if (last >= '2' && last <= '9') {
            ovl1_D_800bedbc[i].isCopy = 1;
            ovl1_D_800bedbc[i].firstCopy = lastOne;
        } else if (last == '1') {
            lastOne = i;
        }
        if (i != ovl1_D_800bedb6 || ovl1_D_800bea2f != 0) {
            model = Hangar_ParseLabel(ovl1_D_800bedbc[i].name);
        } else {
            model = "xwing";
        }
        ovl1_D_800bedbc[i].inst = func_8004e714(model);
        ovl1_D_800bedbc[i].inst->lodDist = &ovl1_D_800bd720;
        g = ovl1_D_800bedbc[i].actor = func_8003ef00(ovl1_D_800bd8cc, (i == ovl1_D_800bedb4) ? "planet" : ovl1_D_800bedbc[i].name + 1);
        ovl1_D_800bedbc[i].pos = g->pos;
        ovl1_D_800bedbc[i].rot = g->euler;
        ovl1_D_800bedbc[i].scale = g->scale;
        ovl1_D_800bedbc[i].vel.x = 0.0f;
        ovl1_D_800bedbc[i].vel.y = 0.0f;
        ovl1_D_800bedbc[i].vel.z = 0.0f;
        if (i == ovl1_D_800bedb4) {
            ovl1_D_800bedbc[i].pos.x = ovl1_D_800bd928[index] == 0 ? -18.0f : 18.0f;
            ovl1_D_800bedbc[i].pos.y = 22.0f;
            ovl1_D_800bedbc[i].pos.z = 55.0f;
            ovl1_D_800bedbc[i].scale = ovl1_D_800bd93c[index];
        }
        ovl1_D_800bedbc[i].slideBack = 0;
        sprintf(buf, "%s_route", ovl1_D_800bedbc[i].name + 1);
        spl = func_8003efc8(ovl1_D_800bd8cc, ovl1_D_800bedbc[i].route, buf);
        if (spl != NULL) {
            if ((D_80121728.flags & 2) && i == 5) {
                spl->pos.y += 0.9f;
            }
            g->pos = spl->pos;
            func_8005acf4(ovl1_D_800bedbc[i].route, &g->pos, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].rot, 0.0f);
        }
        ovl1_D_800bedbc[i].routeTime = spl != NULL ? spl->pathTime : 0.0f;
        ovl1_D_800bedbc[i].routeLean = spl != NULL ? spl->pathLean : 1.0f;
        ovl1_D_800bedbc[i].routePos = 0.0f;
        if (ovl1_D_800bedbc[i].flags & 4) {
            func_80050dc0(ovl1_D_800bedbc[i].inst, NULL, 0x40000, 0);
        }
        if (ovl1_D_800bedbc[i].flags & 2) {
            func_800180f0(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].scale, ovl1_D_800bedbc[i].scale, ovl1_D_800bedbc[i].scale);
            func_80017edc(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].rot.x);
            func_80017f78(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].rot.y);
            func_80018014(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].rot.z);
            func_80017e4c(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].pos.x, ovl1_D_800bedbc[i].pos.y, ovl1_D_800bedbc[i].pos.z);
        }
        if (ovl1_D_800bedbc[i].flags & 0xC0) {
            ovl1_func_8009f110(ovl1_D_800bedbc[i].shadow, D_8012b0c8[(ovl1_D_800bedbc[i].flags & 0x80) ? 10 : 11], ovl1_D_800bd8d8);
        }
    }

    func_80050dc0(ovl1_D_800bedbc[ovl1_D_800bedaa].inst, NULL, 0x60000, 0);
    func_80050dc0(ovl1_D_800bedbc[ovl1_D_800bedac].inst, NULL, 0x60000, 0);
    if (ovl1_D_800beda2 == 48) {
        func_80050dc0(ovl1_D_800bedbc[ovl1_D_800bedb4].inst, NULL, 0x60000, 0);
    }

    for (i = 0; i < 6; i++) {
        StaticActor *s;
        sprintf(buf, "camroute_%ld", i);
        s = func_8003efc8(ovl1_D_800bd8cc, ovl1_D_800bebf0[i].spline, buf);
        ovl1_D_800bebf0[i].origin = &s->pos;
        func_8005ac90(ovl1_D_800bebf0[i].spline, ovl1_D_800bebf0[i].origin, &ovl1_D_800bebf0[i].start);
        ovl1_D_800bebf0[i].time = s->pathTime;
        ovl1_D_800bebf0[i].lean = s->pathLean;
    }

    for (i = 0; i < 9; i++) {
        StaticActor *loc;
        if (i < 8) {
            sprintf(buf, "camstart_%ld", i);
            loc = func_8003ef00(ovl1_D_800bd8cc, buf);
            ovl1_D_800bea80[i] = loc->pos;
        }
        if (i < 9) {
            sprintf(buf, "camwatch_%ld", i);
            loc = func_8003ef00(ovl1_D_800bd8cc, buf);
            ovl1_D_800beae0[i] = loc->pos;
        }
    }

    func_8005b368(3);
    func_8005afcc(D_801294f0, 3);
    func_8005afcc(D_801294f0, 4);
    ovl1_D_800beccc = func_800847e8(3, 3, func_8005b468(3), NULL);
    func_8008d91c(0x7A, 0xFA, 0xFE);
    func_8008d91c(0x7A, 0x1964, 0xFD);
    ovl1_D_800becd4 = func_8008db88(0x14, 0x50, 0x40);

    for (i = 1; i <= 8; i++) {
        switch (ovl1_D_800bd738[i]) {
        case 2:
            func_800864bc(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0xE, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 4:
            func_800864bc(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x12, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 3:
            func_800864bc(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x11, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 0:
            func_800864bc(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0xD, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 1:
            func_800864bc(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x10, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 5:
            func_800864bc(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x2D, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 8:
            func_800864bc(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x6E, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 6:
            func_800864bc(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 6, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        default:
            ovl1_D_800bedbc[i].soundFlags = 0;
            break;
        }
        ovl1_D_800bedbc[i].pitch = 0x100;
    }

    ovl1_D_800becc8 = 0;
    ovl1_D_800bd724 = 0;
    ovl1_func_8009c6ac(index);

    for (i = 1; i <= 8; i++) {
        if (ovl1_D_800bedbc[i].flags & 0x200) {
            ovl1_D_800bedbc[i].glow = func_8004bd04(ovl1_D_800bedbc[i].inst);
        }
        ovl1_func_8009f110(ovl1_D_800bedbc[i].shadow, D_8012b0c8[ovl1_D_800bd860[i]], ovl1_D_800bd8d8);
        ovl1_D_800bed80[i - 1] = 0;
    }

    func_800777f8(0);
    func_80077130(ovl1_D_800be9c8, 0, 3, 0x80);
    func_80077130(ovl1_D_800be9c8, 2, 3, 0x80);
    func_800799e0(0, 0xA);
    func_800799e0(2, 0xA);
    func_80079ba0(2, 0x200, 0);
    func_80079bc8(0, 0, ovl1_D_800bd8d0);
    func_80079bc8(0, 1, ovl1_D_800bd8d4);
    func_80079bc8(0, 2, ovl1_D_800bd8d4);
    func_80079a70(0, func_8004d09c(0x38), 0, -0x100, -0xA3);
    ovl1_D_800be9cc = func_80078334(0, func_8004d09c(ovl1_D_800bd738[ovl1_D_800bea44] + 0x18), 0x10, 1, -0x100, 0x75);
    func_80079bc8(2, 0, ovl1_D_800bd8d4);
    func_80079a70(2, func_8004d09c(0x34), 0, -0x100, -0x82);
    ovl1_func_8009fbd0(index, ovl1_D_800bd738[ovl1_D_800bea44]);
}

#define LIST_PREPEND(head, nd) do { \
    if (((nd)->next = (head)) != NULL) { \
        (nd)->next->prev = (nd); \
    } \
    (nd)->prev = NULL; \
    (head) = (nd); \
} while (0)

/* @rodata_f32 0xc0a00000=ovl1_D_80096ff0 0x3f8ccccd=ovl1_D_80096ff4 0x41700000=ovl1_D_80096ff8,ovl1_D_80097024 0x4129999a=ovl1_D_80096ffc 0x41e66666=ovl1_D_80097000 0x3f866666=ovl1_D_80097004 0x41200000=ovl1_D_8009701c 0x430c0000=ovl1_D_80097020 0x3fc00000=ovl1_D_80097028,ovl1_D_80097064 0x42b40000=ovl1_D_8009702c 0x3fd33333=ovl1_D_80097030,ovl1_D_80097038 0x42a50000=ovl1_D_80097034 0x3f000000=ovl1_D_8009703c 0x40200000=ovl1_D_80097040 0x3e800000=ovl1_D_80097044 0x3f800000=ovl1_D_80097048,ovl1_D_80097060,ovl1_D_8009707c 0x40a00000=ovl1_D_8009704c 0x40066666=ovl1_D_80097050 0x43160000=ovl1_D_80097054 0x43000000=ovl1_D_80097058 0x4039999a=ovl1_D_8009705c 0x41a00000=ovl1_D_80097068 0x3e99999a=ovl1_D_8009706c 0x40e00000=ovl1_D_80097070 0x3c4ccccd=ovl1_D_80097074 0x3f7ae148=ovl1_D_80097078 0x40800000=ovl1_D_80097080 0x3f200000=ovl1_D_80097084 0x3fb00000=ovl1_D_80097088 0x3e4ccccd=ovl1_D_8009708c */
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
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 m[12];
} HalMatrix;

typedef struct HalNode {
    struct HalNode *next;
    struct HalNode *prev;
    u8 pad08[0x14];
    HalMatrix local;
} HalNode;

typedef struct {
    u8 pad00[0x44];
    f32 sphereScale;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad04[0x08];
    HalNode node;
} ModelInst;

typedef struct {
    HalNode *root;
    void *unk04;
    void *bitmaps;
} HalView;

typedef struct {
    s32 unk00;
    ModelInst *inst;
    s32 unk08;
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
} ScrollerModel;

typedef struct {
    ModelInst *inst;
    f32 routePos;
    u8 pad08[0x48];
    Vec3 pos;
    Vec3 rot;
    u8 pad68[0x0C];
    Vec3 route;
    Vec3 origin;
    void *craftFX;
} ScrollerCraft;

extern void func_80003724(void);
extern void func_800097c4(void);
extern void func_80009e3c(void);
extern void func_8000a2a4(void);
extern void func_8000a3a8(void);
extern void func_80011394(HalView *);
extern void func_8001277c(void);
extern void func_800127ac(void);
extern void func_80012930(s32, s32, s32, f32, f32);
extern void func_800129b4(s32);
extern void func_80017e4c(HalMatrix *, f32, f32, f32);
extern void func_80017edc(HalMatrix *, f32);
extern void func_80017f78(HalMatrix *, f32);
extern void func_80018014(HalMatrix *, f32);
extern void func_800180b0(HalMatrix *, f32, f32, f32);
extern void func_800180f0(HalMatrix *, f32, f32, f32);
extern s32 sprintf(char *, char *, ...);
extern void func_8004b780(void *, Vec3 *, f32);
extern void func_8004bbf8(char *);
extern void func_8004c218(s32);
extern void func_8004dbe0(void);
extern void func_8004dcec(char *, void *, s32, s32);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(HalView *, ModelInst *, Vec3 *, f32);
extern void func_80058cc0(void *, void *, s32);
extern void *func_80058ea8(void *);
extern void func_800590cc(void *, void *, s32);
extern void func_8005a480(Vec3 *, Vec3 *, Vec3 *, Vec3 *, f32, f32, f32);
extern f32 func_8005ad34(f32);
extern void func_80062dec(u8);
extern u8 func_8006385c(u8);
extern void func_8006e830(void);
extern u32 func_8006eaa0(u8);
extern void sndSeqVolume(s32, s32, s32, s32);
extern void func_8008d91c(s32, s32, s32);
extern void func_8008da98(void);
extern u8 func_8008dae0(void);
extern void func_8008db88(s32, s32, s32);
extern void *ovl1_func_800a4c2c(char *, s32, s32, s32, void *, s32);
extern void ovl1_func_800a4df0(void *);
extern void ovl1_func_800a4e04(void *, s16, s16);
extern void *ovl1_func_800a4e38(void *);
extern void ovl1_func_800a519c(void *, HalView *, f32);
extern u8 ovl1_func_800a52bc(void *, HalView *, f32);
extern u8 ovl1_func_800a53b8(void);
extern void ovl1_func_800a53c8(void *, HalView *);
extern void ovl1_func_800a95c8(void);
extern f32 ovl1_func_800a96a4(u8, HalNode *);
extern void ovl1_func_800a9d48(u8);
extern void ovl1_func_800aa278(f32, f32, u8);
extern void ovl1_func_800aa570(u8);
extern void ovl1_func_800aa928(u8);
extern void ovl1_func_800aaa9c(void);
extern void ovl1_func_800aaae8(HalNode *);
extern void ovl1_func_800aab24(HalNode *);
extern void ovl1_func_800aab90(u8);
extern void ovl1_func_800aac60(f32);
extern void ovl1_func_800aacd8(u8);
extern f32 ovl1_func_800bd404(void);

extern char ovl1_D_80096fb8[];
extern char ovl1_D_80096fc4[];
extern char ovl1_D_80096fe0[];
extern u8 ovl1_D_800bdbb4[];
extern s32 ovl1_D_800bfb58;
extern ScrollerModel ovl1_D_800bfb60[2];
extern ScrollerCraft ovl1_D_800bfbd0[];
extern void *ovl1_D_800bfe10;
extern void *ovl1_D_800bfe14;
extern HalView ovl1_D_800bfe20;
extern s32 D_801294f0;

void ovl1_func_800a8b80(u8 mode, u8 chapter) {
    char name[0x20];
    HalNode node;
    u8 planetOn;
    u8 finished;
    u8 sfxDone;
    u8 state;
    s32 frame;
    f32 camY;
    f32 planetZ;
    f32 fogStart;
    f32 fogEnd;
    f32 speed;
    f32 timer;
    f32 tail;
    void *planet;
    f32 flyT;
    f32 phase3;
    f32 dt;

    ovl1_func_800a95c8();
    sprintf(name, ovl1_D_80096fb8, chapter);
    planet = ovl1_func_800a4c2c(name, 2, 0x40, 0x20, NULL, D_801294f0);
    camY = -5.0f;
    fogEnd = 1.1f;
    fogStart = 15.0f;
    planetZ = 10.6f;
    planetOn = 1;
    frame = 0;
    sfxDone = 0;
    state = 0;
    ovl1_func_800a4e04(planet, -0x140, 0x96);
    func_80058cc0(ovl1_D_800bfe10, ovl1_func_800a4e38(planet), 0xA);
    flyT = 0.0f;
    phase3 = 0.0f;
    timer = 0.0f;
    tail = 0.0f;
    func_8004dbe0();
    func_8004dcec(ovl1_D_80096fc4, NULL, 0, 0);
    ovl1_func_800aa928(chapter);
    ovl1_func_800aa570(chapter);
    ovl1_func_800a9d48(chapter);
    func_8004c218(4);
    func_8004bbf8(ovl1_D_80096fe0);
    speed = (ovl1_func_800a96a4(chapter, &node) / 28.8f) * 1.05f;

    while (1) {
        u8 seen;
        dt = ovl1_func_800bd404();
        func_80003724();
        func_8006e830();
        finished = 0;
        func_8001277c();
        func_800097c4();
        timer += dt;
        ovl1_D_800bfe20.root = NULL;
        ovl1_D_800bfe20.bitmaps = func_80058ea8(ovl1_D_800bfe10);
        ovl1_func_800aac60(flyT);
        ovl1_func_800aa278(dt, flyT, chapter);
        LIST_PREPEND(ovl1_D_800bfe20.root, &ovl1_D_800bfb60[0].inst->node);
        func_800129b4(1);
        func_80011394(&ovl1_D_800bfe20);
        func_800127ac();
        ovl1_D_800bfe20.root = NULL;
        ovl1_D_800bfe20.bitmaps = func_80058ea8(ovl1_D_800bfe14);
        switch (state) {
        case 0:
            func_800180b0(&node.local, 0.6f, camY, 4.2f);
            func_80017edc(&node.local, -72.0f);
            func_80017e4c(&node.local, 0.0f, -0.12f, 0.0f);
            LIST_PREPEND(ovl1_D_800bfe20.root, &node);
            state = 1;
        case 1:
            planetZ += dt * 10.0f;
            if (planetZ > 140.0f) {
                planetOn = 0;
                state = 2;
                fogStart = 15.0f;
                fogEnd = 1.5f;
            }
            if (planetZ > 90.0f) {
                camY -= (dt * speed) / 1.65f;
                goto draw_crawl;
            }
            break;
        case 2:
            camY -= (dt * speed) / 1.65f;
            if (timer > 82.5f) {
                fogEnd += dt * 0.5f;
                if (fogEnd >= 2.5f) {
                    state = 3;
                    break;
                }
            }
        draw_crawl:
            func_800180b0(&node.local, 0.2f, camY, 4.2f);
            func_80017edc(&node.local, -72.0f);
            func_80017e4c(&node.local, 0.0f, -0.12f, 0.0f);
            LIST_PREPEND(ovl1_D_800bfe20.root, &node);
            break;
        case 3: {
            f32 y;
            phase3 += dt * 0.25f;
            if (phase3 > 1.0f) {
                phase3 = 1.0f;
            }
            flyT = func_8005ad34(phase3) * 5.0f;
            y = 150.0f;
            if (flyT > 2.1f) {
                y = 150.0f - (((flyT - 2.1f) * 128.0f) / 2.9f);
            }
            ovl1_func_800a4e04(planet, -0x140, (s16) (s32) y);
            if (phase3 == 1.0f) {
                ovl1_func_800aaae8(&node);
                fogEnd = 1.5f;
                state = 4;
                fogStart = 20.0f;
            }
            break;
        }
        case 4: {
            u8 n;
            tail += dt;
            if ((tail > 0.3f) && !sfxDone) {
                func_8008db88(0x24, 0x73, 0x40);
                sfxDone = 1;
            }
            for (n = 0; n < ovl1_D_800bdbb4[chapter]; n++) {
                HalMatrix *m;
                f32 t;
                Vec3 eye;
                ovl1_D_800bfbd0[n].routePos += dt / 7.0f;
                m = &ovl1_D_800bfbd0[n].inst->node.local;
                if (ovl1_D_800bfbd0[n].routePos > 0.98f) {
                    finished = 1;
                }
                {
                    f32 r;
                    t = ovl1_D_800bfbd0[n].routePos;
                    if (t < 0.0f) {
                        r = 0.0f;
                    } else if (t > 1.0f) {
                        r = 1.0f;
                    } else {
                        if (((u32) m & ~(u32) m)) {
                            r = t;
                        }
                        r = t;
                    }
                    t = r;
                }
                func_800180f0(m, 0.0125f, 0.0125f, 0.0125f);
                func_8005a480(&ovl1_D_800bfbd0[n].route, &ovl1_D_800bfbd0[n].origin, &ovl1_D_800bfbd0[n].pos, &ovl1_D_800bfbd0[n].rot, 4.0f, 0.0125f, t);
                func_80018014(m, ovl1_D_800bfbd0[n].rot.z);
                func_80017edc(m, ovl1_D_800bfbd0[n].rot.x);
                func_80017f78(m, ovl1_D_800bfbd0[n].rot.y);
                ovl1_D_800bfbd0[n].pos.x += 0.625f;
                ovl1_D_800bfbd0[n].pos.y += 1.375f;
                func_80017e4c(m, ovl1_D_800bfbd0[n].pos.x, ovl1_D_800bfbd0[n].pos.y, ovl1_D_800bfbd0[n].pos.z);
                func_8004f4f0(&ovl1_D_800bfe20, ovl1_D_800bfbd0[n].inst, &ovl1_D_800bfbd0[n].pos, ovl1_D_800bfbd0[n].inst->def->sphereScale * 0.0125f);
                eye.x = 0.0f;
                eye.y = flyT;
                eye.z = 0.0f;
                func_8004b780(ovl1_D_800bfbd0[n].craftFX, &eye, 6.0f);
            }
            break;
        }
        }
        if (planetOn == 1) {
            ScrollerModel *obj = &ovl1_D_800bfb60[planetOn];
            HalMatrix *m = &ovl1_D_800bfb60[1].inst->node.local;
            obj->pos.z = planetZ;
            func_800180f0(m, obj->scale.x * 0.2f, obj->scale.y * 0.2f, obj->scale.z * 0.2f);
            func_80017edc(m, obj->rot.x);
            func_80017f78(m, obj->rot.y);
            func_80018014(m, obj->rot.z);
            func_80017e4c(m, obj->pos.x, obj->pos.y, obj->pos.z * 0.2f);
            if (((u32) obj << 1) & 1U) { func_80003724(); }
            if (((u32) obj << 2) & 1U) { func_80003724(); }
            if (((u32) obj << 3) & 1U) { func_80003724(); }
            if (((u32) obj << 4) & 1U) { func_80003724(); }
            if (((u32) obj << 5) & 1U) { func_80003724(); }
            if (((u32) obj << 6) & 1U) { func_80003724(); }
            if (((u32) obj << 7) & 1U) { func_80003724(); }
            LIST_PREPEND(ovl1_D_800bfe20.root, &ovl1_D_800bfb60[1].inst->node);
        } else {
            frame++;
            if (frame == 4) {
                func_8004f000(ovl1_D_800bfb60[1].inst);
                ovl1_D_800bfb60[1].inst = NULL;
            }
            if (frame == 8) {
                func_800590cc(ovl1_D_800bfe10, ovl1_func_800a4e38(planet), 1);
            }
        }
        func_80012930(0, 0, 0, fogStart, fogEnd);
        func_800129b4(0);
        func_80011394(&ovl1_D_800bfe20);
        func_80009e3c();
        func_8000a3a8();
        { u8 u = func_8006385c((u8) (chapter + 1)); u16 s = 0; if (u) s = (func_8006eaa0(mode) & 0x9000) != 0; seen = s; }
        if (ovl1_func_800a52bc(ovl1_D_800bfe14, &ovl1_D_800bfe20, dt)) {
            break;
        }
        if ((seen || finished) && !ovl1_func_800a53b8()) {
            sndSeqVolume(0, 0x12C, ovl1_D_800bfb58, 1);
            func_8008d91c(0, 0x12C, 0xFE);
            ovl1_func_800a519c(ovl1_D_800bfe14, &ovl1_D_800bfe20, 16.0f);
        }
    }
    func_8008da98();
    while (!func_8008dae0()) {
    }
    func_8000a2a4();
    ovl1_func_800a53c8(ovl1_D_800bfe14, &ovl1_D_800bfe20);
    ovl1_func_800a4df0(planet);
    ovl1_func_800aacd8(chapter);
    ovl1_func_800aab90(chapter);
    ovl1_func_800aab24(&node);
    ovl1_func_800aaa9c();
    func_80062dec((u8) (chapter + 1));
}

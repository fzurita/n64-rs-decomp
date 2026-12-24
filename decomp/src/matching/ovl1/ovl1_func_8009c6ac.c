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

typedef struct ModelObj {
    u8 pad00[0x8];
    void *source;
} ModelObj;

typedef struct ModelNode {
    u8 pad00[0x10];
    ModelObj *objects;
} ModelNode;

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

typedef struct Spline3 {
    u32 d[3];
} Spline3;

typedef struct HangarEntry {
    const char *name;
    ModelInst *inst;
    StaticActor *actor;
    Vec3f pos;
    Vec3f rot;
    Vec3f vel;
    Vec3f prevPos;
    f32 scale;
    u16 flags;
    u8 pad42[6];
    u8 shadow[0x1C4];
    void *glow;
    Spline3 route;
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
    Spline3 spline;
    Vec3f *origin;
    Vec3f start;
    f32 time;
    f32 lean;
} HangarRoute;

typedef struct SndCrossFade {
    u32 seqId1;
    u8 pad04[0xC];
    void *songData2;
    u8 pad14[0x14];
} SndCrossFade;

typedef struct GameInfo {
    u8 pad00[8];
    u8 volume[3];
} GameInfo;

extern double fabs(double);

extern void func_80007ff0(void *, s32, s32);
extern void func_800139e8(Spline3 *, f32, Vec3f *);
extern void func_80013e38(HalMatrix *, Vec3f *, Vec3f *);
extern void func_800166c8(s32);
extern void func_800166d8(u16);
extern f32 func_80016ce0(f32);
extern void func_8001700c(HalMatrix *, HalMatrix *);
extern void func_80017e0c(HalMatrix *);
extern void func_80017e4c(HalMatrix *, f32, f32, f32);
extern void func_80017edc(HalMatrix *, f32);
extern void func_80017f78(HalMatrix *, f32);
extern void func_80018014(HalMatrix *, f32);
extern void func_800181b4(HalMatrix *, f32);
extern f32 func_800188d0(Vec3f *);
extern f32 func_8002b2e0(f32);
extern char *func_8004d09c(s32);
extern ModelNode *func_80050c98(ModelInst *, const char *, void *);
extern void func_80050dc0(ModelInst *, void *, s32, s32);
extern void func_80050e78(ModelInst *);
extern void func_8005a480(Spline3 *, Vec3f *, Vec3f *, Vec3f *, f32, f32, f32);
extern void func_8005acf4(Spline3 *, Vec3f *, Vec3f *, Vec3f *, f32);
extern f32 func_8005ad34(f32);
extern void func_8005ada4(Vec3f *, Vec3f *, Vec3f *, f32);
extern void *func_8005b468(s32);
extern u32 func_8006eaa0(u8);
extern void func_800785c4(void *, char *);
extern void sndSeqVolume(s32, s32, u32, s32);
extern void func_8007e0f8(SndCrossFade *, u32 *);
extern void sndAddListener(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, f32, f32, s32, s32);
extern void sndUpdateListener(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, s32);
extern void func_800868bc(void *);
extern void func_8008d91c(s32, s32, s32);
extern s32 sndFXStart(s32, s32, s32);
extern void func_8008dc34(u32);
extern void ovl1_func_8009f2ec(void);
extern u8 ovl1_func_8009f474(Vec3f *, Vec3f *, f32);
extern void ovl1_func_8009fb78(Vec3f *, Vec3f *);
extern void ovl1_func_800a519c(void *, HalView *, f32);
extern u8 ovl1_func_800a53b8(void);
extern void ovl1_func_800aaf9c(void *);

extern GameInfo D_80121728;

extern u8 ovl1_D_800bd724;
extern f32 ovl1_D_800bd728;
extern Vec3f ovl1_D_800bd72c;
extern u8 ovl1_D_800bd738[];
extern u8 ovl1_D_800bd744[];
extern u8 ovl1_D_800bd74c[];
extern f32 ovl1_D_800bd754[];
extern f32 ovl1_D_800bd770[];
extern f32 ovl1_D_800bd78c[];
extern SndCrossFade ovl1_D_800bd7ac;
extern Vec3f ovl1_D_800bd7d4;
extern Vec3f ovl1_D_800bd7e0;
extern Vec3f ovl1_D_800bd7ec;
extern u8 ovl1_D_800bd928[];

extern u8 ovl1_D_800be960;
extern f32 ovl1_D_800be964;
extern f32 ovl1_D_800be968;
extern void *ovl1_D_800be9c8;
extern void *ovl1_D_800be9cc;
extern HalView ovl1_D_800be9d0;
extern u8 ovl1_D_800bea2c;
extern u8 ovl1_D_800bea2d;
extern u8 ovl1_D_800bea2e;
extern u8 ovl1_D_800bea2f;
extern u8 ovl1_D_800bea30;
extern s32 ovl1_D_800bea34;
extern u32 ovl1_D_800bea38;
extern f32 ovl1_D_800bea3c;
extern f32 ovl1_D_800bea40;
extern u8 ovl1_D_800bea44;
extern u8 ovl1_D_800bea45;
extern u8 ovl1_D_800bea46;
extern u8 ovl1_D_800bea47;
extern u8 ovl1_D_800bea48;
extern u8 ovl1_D_800bea49;
extern f32 ovl1_D_800bea4c;
extern f32 ovl1_D_800bea50;
extern f32 ovl1_D_800bea54;
extern f32 ovl1_D_800bea58;
extern f32 ovl1_D_800bea5c;
extern f32 ovl1_D_800bea60;
extern f32 ovl1_D_800bea6c;
extern f32 ovl1_D_800bea70;
extern f32 ovl1_D_800bea74;
extern Vec3f ovl1_D_800bea80[];
extern Vec3f ovl1_D_800beae0[];
extern Vec3f ovl1_D_800beb50;
extern Vec3f ovl1_D_800beb60;
extern Vec3f ovl1_D_800beb70;
extern Vec3f ovl1_D_800beb80;
extern Vec3f ovl1_D_800beb90;
extern Vec3f ovl1_D_800beba0;
extern Vec3f ovl1_D_800bebb0;
extern Vec3f ovl1_D_800bebc0;
extern Vec3f ovl1_D_800bebd0;
extern Vec3f ovl1_D_800bebe0;
extern HangarRoute ovl1_D_800bebf0[];
extern u8 ovl1_D_800becc8;
extern u32 ovl1_D_800beccc;
extern u32 ovl1_D_800becd0;
extern u32 ovl1_D_800becd4;
extern u8 ovl1_D_800bece0[];
extern u8 ovl1_D_800bed71;
extern f32 ovl1_D_800bed74;
extern void *ovl1_D_800bed78;
extern u16 ovl1_D_800bedb8;
extern HangarEntry *ovl1_D_800bedbc;

#define ABS_DIFF(a, b) (((a) < (b)) ? ((b) - (a)) : ((a) - (b)))

void ovl1_func_8009c6ac(u8 arg0) {
    Vec3f diff;
    Vec3f dir;
    Vec3f posOut;
    Vec3f anglesOut;
    HalMatrix mCam;
    HalMatrix mRotY;
    f32 yawOld;
    f32 yawDelta;
    u8 first;
    u16 i;
    u16 flagA;
    u16 flagB;

    func_80007ff0(&anglesOut, 0, sizeof(Vec3f));

    if (ovl1_D_800bd724 == 2) {
        if ((ABS_DIFF(ovl1_D_800bea54, ovl1_D_800bd754[ovl1_D_800bea48]) < 0.0002f) &&
            (ABS_DIFF(ovl1_D_800bea58, ovl1_D_800bd770[ovl1_D_800bea48]) < 0.0002f)) {
            ovl1_D_800bd724 = 3;
            ovl1_D_800bea47 = ovl1_D_800bea48;
            ovl1_D_800bea44 = ovl1_D_800bd744[ovl1_D_800bea47];
            ovl1_D_800bea70 = ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y;
        }
        {
            f32 tab = ovl1_D_800bd754[ovl1_D_800bea48];
            f32 cur = ovl1_D_800bea54;
            f32 dirVal = tab - cur;
            f32 dist = (tab < cur) ? (cur - tab) : (tab - cur);
            f32 want;
            f32 step;
            if (dist > 0.5f) {
                dirVal = -dirVal;
                dist = 1.0f - dist;
            }
            want = dist + 0.005f;
            if (want > 0.13f) {
                want = 0.13f;
            }
            if (dirVal < 0.0f) {
                want = -want;
            }
            step = ABS_DIFF(ovl1_D_800bea4c, want);
            if (step > 0.004f) {
                goto cap1;
            }
            step = ABS_DIFF(ovl1_D_800bea4c, want) / 2.0f;
            if ((arg0 ^ arg0) != 0) {
                goto cap1;
            }
            goto done1;
        cap1:
            step = 0.004f;
        done1:
            if (ovl1_D_800bea4c < want) {
                ovl1_D_800bea4c += step;
            }
            if (ovl1_D_800bea4c > want) {
                ovl1_D_800bea4c -= step;
            }
            if (ABS_DIFF(ovl1_D_800bea54, ovl1_D_800bd754[ovl1_D_800bea48]) < 0.0002f) {
                ovl1_D_800bea4c = 0.0f;
            }
        }
        {
            f32 tab = ovl1_D_800bd770[ovl1_D_800bea48];
            f32 cur = ovl1_D_800bea58;
            f32 dirVal = tab - cur;
            f32 dist = (tab < cur) ? (cur - tab) : (tab - cur);
            f32 want;
            f32 step;
            if (dist > 0.5f) {
                dirVal = -dirVal;
                dist = 1.0f - dist;
            }
            want = dist + 0.005f;
            if (want > 0.17f) {
                want = 0.17f;
            }
            if (dirVal < 0.0f) {
                want = -want;
            }
            step = ABS_DIFF(ovl1_D_800bea50, want);
            if (step > 0.007f) {
                goto cap2;
            }
            step = ABS_DIFF(ovl1_D_800bea50, want) / 2.0f;
            if ((arg0 ^ arg0) != 0) {
                goto cap2;
            }
            goto done2;
        cap2:
            step = 0.007f;
        done2:
            if (ovl1_D_800bea50 < want) {
                ovl1_D_800bea50 += step;
            }
            if (ovl1_D_800bea50 > want) {
                ovl1_D_800bea50 -= step;
            }
            if (ABS_DIFF(ovl1_D_800bea58, ovl1_D_800bd770[ovl1_D_800bea48]) < 0.0002f) {
                ovl1_D_800bea50 = 0.0f;
            }
        }
    }

    ovl1_func_8009f2ec();
    first = 0;

    switch (ovl1_D_800bd724) {
    case 0:
        ovl1_D_800bea54 = 0.0f;
        ovl1_D_800bd724 = 1;
        first = 1;
        ovl1_D_800bea2c = 0;
        ovl1_D_800bed74 = 0.0f;
        ovl1_D_800bed71 = 0;
        ovl1_D_800bea3c = 0.0f;
        ovl1_D_800bea45 = 0;
        ovl1_D_800bea46 = 1;
        ovl1_D_800bea6c = 3.0f;
        ovl1_D_800bd728 = 0.5f;
        ovl1_D_800bea70 = ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y;
        /* fall through */
    case 1:
        ovl1_D_800bea54 += ovl1_D_800be964 / 3.0f;
        for (i = 0; i < 8; i++) {
            if (ovl1_D_800bd744[i] == ovl1_D_800bea44) {
                break;
            }
        }
        if (ovl1_D_800bea54 >= 1.0f) {
            ovl1_D_800bea48 = i;
            ovl1_D_800bea47 = i;
            ovl1_D_800bea3c = 1.0f;
            ovl1_D_800bea54 = ovl1_D_800bd754[i];
            ovl1_D_800bd724 = 3;
            ovl1_D_800bea58 = ovl1_D_800bd770[i];
            break;
        }
        ovl1_D_800bea3c = func_8005ad34(ovl1_D_800bea54);
        func_800139e8(&ovl1_D_800bebf0[ovl1_D_800bea46].spline, ovl1_D_800bd770[i], &ovl1_D_800beb60);
        ovl1_D_800beb60.x += ovl1_D_800bebf0[ovl1_D_800bea46].origin->x;
        ovl1_D_800beb60.y += ovl1_D_800bebf0[ovl1_D_800bea46].origin->y;
        ovl1_D_800beb60.z += ovl1_D_800bebf0[ovl1_D_800bea46].origin->z;
        func_800139e8(&ovl1_D_800bebf0[ovl1_D_800bea45].spline, ovl1_D_800bd754[i], &ovl1_D_800beb70);
        ovl1_D_800beb70.x += ovl1_D_800bebf0[ovl1_D_800bea45].origin->x;
        ovl1_D_800beb70.y += ovl1_D_800bebf0[ovl1_D_800bea45].origin->y;
        ovl1_D_800beb70.z += ovl1_D_800bebf0[ovl1_D_800bea45].origin->z;
        if (ovl1_D_800bd724 != 3) {
            func_8005ada4(&ovl1_D_800beb70, &ovl1_D_800bea80[ovl1_D_800bea44 - 1], &ovl1_D_800beb70, func_8005ad34(ovl1_D_800bea54));
        }
        break;
    case 2:
        ovl1_D_800bea54 += ovl1_D_800bea4c * ovl1_D_800be964;
        ovl1_D_800bea58 += ovl1_D_800bea50 * ovl1_D_800be964;
        if (ovl1_D_800bea54 < 0.0f) {
            ovl1_D_800bea54 += 1.0f;
        }
        if (ovl1_D_800bea54 >= 1.0f) {
            ovl1_D_800bea54 -= 1.0f;
        }
        if (ovl1_D_800bea58 < 0.0f) {
            ovl1_D_800bea58 += 1.0f;
        }
        if (ovl1_D_800bea58 >= 1.0f) {
            ovl1_D_800bea58 -= 1.0f;
        }
        func_800139e8(&ovl1_D_800bebf0[ovl1_D_800bea46].spline, ovl1_D_800bea58, &ovl1_D_800beb60);
        ovl1_D_800beb60.x += ovl1_D_800bebf0[ovl1_D_800bea46].origin->x;
        ovl1_D_800beb60.y += ovl1_D_800bebf0[ovl1_D_800bea46].origin->y;
        ovl1_D_800beb60.z += ovl1_D_800bebf0[ovl1_D_800bea46].origin->z;
        func_800139e8(&ovl1_D_800bebf0[ovl1_D_800bea45].spline, ovl1_D_800bea54, &ovl1_D_800beb70);
        ovl1_D_800beb70.x += ovl1_D_800bebf0[ovl1_D_800bea45].origin->x;
        ovl1_D_800beb70.y += ovl1_D_800bebf0[ovl1_D_800bea45].origin->y;
        ovl1_D_800beb70.z += ovl1_D_800bebf0[ovl1_D_800bea45].origin->z;
        /* fall through */
    case 3:
        ovl1_D_800bea40 += ovl1_D_800be964 * ((ovl1_D_800bd738[ovl1_D_800bea44] == 8) ? -1.0f : 1.0f);
        if (ovl1_D_800bea40 > 1.0f) {
            ovl1_D_800bea40 = 1.0f;
        }
        if (ovl1_D_800bea40 < 0.0f) {
            ovl1_D_800bea40 = 0.0f;
        }
        if ((ovl1_D_800bd724 == 3) && (ovl1_D_800bea2c != 0)) {
            goto enter5;
        }
        if ((ovl1_D_800bea2c == 0) && (func_8006eaa0(ovl1_D_800bea30) & 0x9000)) {
            if (!(ovl1_D_800bea38 & (1 << ovl1_D_800bd74c[ovl1_D_800bea48]))) {
                sndFXStart(0x18, 0x5F, 0x40);
            } else if (ovl1_D_800bd724 == 3) {
            enter5_sfx:
                sndFXStart(0x17, 0x5F, 0x40);
            enter5:
                ovl1_func_8009fb78(&ovl1_D_800beb70, &ovl1_D_800beb60);
                ovl1_D_800bea74 = 0.0f;
                func_80050dc0(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, NULL, 0x10000000, 0x20000000);
                ovl1_D_800bd724 = 5;
                if (ovl1_D_800bed78 != NULL) {
                    ovl1_func_800aaf9c(ovl1_D_800bed78);
                }
                ovl1_D_800bd7ac.seqId1 = ovl1_D_800beccc;
                ovl1_D_800bd7ac.songData2 = func_8005b468(4);
                func_8007e0f8(&ovl1_D_800bd7ac, &ovl1_D_800becd0);
                if (D_80121728.volume[0] > 0x6E) {
                    func_8008dc34(ovl1_D_800becd4);
                }
                for (i = 1; i <= 8; i++) {
                    if ((ovl1_D_800bedbc[i].soundFlags != 0) && (i != ovl1_D_800bea44)) {
                        func_800868bc(ovl1_D_800bedbc[i].sound);
                    }
                }
            } else {
                sndFXStart(0x17, 0x5F, 0x40);
                ovl1_D_800bea2c = 1;
            }
        }
        if (ovl1_D_800bea2c == 0) {
            if (func_8006eaa0(ovl1_D_800bea30) & 0x00800200) {
                do {
                    ovl1_D_800bea48 = (ovl1_D_800bea48 == 6) ? 0 : (ovl1_D_800bea48 + 1);
                } while (((ovl1_D_800bd74c[ovl1_D_800bea48] == 5) && (ovl1_D_800bea2d == 0)) ||
                         ((ovl1_D_800bd74c[ovl1_D_800bea48] == 8) && (ovl1_D_800bea2f == 0)));
                goto pick;
            }
            if (func_8006eaa0(ovl1_D_800bea30) & 0x00400100) {
                do {
                    ovl1_D_800bea48 = (ovl1_D_800bea48 == 0) ? 6 : (ovl1_D_800bea48 - 1);
                } while (((ovl1_D_800bd74c[ovl1_D_800bea48] == 5) && (ovl1_D_800bea2d == 0)) ||
                         ((ovl1_D_800bd74c[ovl1_D_800bea48] == 8) && (ovl1_D_800bea2f == 0)));
            pick:
                sndFXStart(0x16, 0x64, 0x40);
            newcraft:
                ovl1_D_800bd724 = 2;
                ovl1_D_800bed74 = 0.0f;
                func_800785c4(ovl1_D_800be9cc, func_8004d09c(ovl1_D_800bd74c[ovl1_D_800bea48] + 0x18));
            } else if ((func_8006eaa0(ovl1_D_800bea30) & 0x00200800) &&
                       (ovl1_D_800bd74c[ovl1_D_800bea47] == 5) && (ovl1_D_800bea2e != 0)) {
                ovl1_D_800bebd0 = ovl1_D_800beb70;
                ovl1_D_800bebe0 = ovl1_D_800beb60;
                ovl1_D_800bea49 = ovl1_D_800bea47;
                func_800139e8(&ovl1_D_800bebf0[4].spline, 0.0f, &ovl1_D_800bebb0);
                ovl1_D_800bebb0.x += ovl1_D_800bebf0[4].origin->x;
                ovl1_D_800bebb0.y += ovl1_D_800bebf0[4].origin->y;
                ovl1_D_800bebb0.z += ovl1_D_800bebf0[4].origin->z;
                func_800139e8(&ovl1_D_800bebf0[5].spline, 0.0f, &ovl1_D_800bebc0);
                ovl1_D_800bebc0.x += ovl1_D_800bebf0[5].origin->x;
                ovl1_D_800bebc0.y += ovl1_D_800bebf0[5].origin->y;
                ovl1_D_800bebc0.z += ovl1_D_800bebf0[5].origin->z;
                sndFXStart(0x16, 0x64, 0x40);
                ovl1_D_800bea48 = 7;
                ovl1_D_800bea47 = 7;
                ovl1_D_800bea5c = 0.0f;
                ovl1_D_800bea60 = 1.0f;
                ovl1_func_8009fb78(&ovl1_D_800beb70, &ovl1_D_800beb60);
                if (ovl1_D_800bed78 != NULL) {
                    ovl1_D_800bed71 = ovl1_D_800bd744[6];
                    ovl1_func_800aaf9c(ovl1_D_800bed78);
                }
                ovl1_D_800bed74 = 9.0f;
                ovl1_D_800bd724 = 4;
            }
        }
        break;
    case 4: {
        u8 back = (ovl1_D_800bea60 < 0.0f) && (ovl1_D_800bea5c == 0.0f);
        if (ovl1_func_8009f474(!back ? &ovl1_D_800bebb0 : &ovl1_D_800bebd0,
                               !back ? &ovl1_D_800bebc0 : &ovl1_D_800bebe0,
                               ovl1_D_800be964 * 3.5f)) {
            f32 s = func_8005ad34(ovl1_D_800bea5c);
            func_800139e8(&ovl1_D_800bebf0[4].spline, s, &ovl1_D_800bebb0);
            ovl1_D_800bebb0.x += ovl1_D_800bebf0[4].origin->x;
            ovl1_D_800bebb0.y += ovl1_D_800bebf0[4].origin->y;
            ovl1_D_800bebb0.z += ovl1_D_800bebf0[4].origin->z;
            func_800139e8(&ovl1_D_800bebf0[5].spline, s, &ovl1_D_800bebc0);
            ovl1_D_800bebc0.x += ovl1_D_800bebf0[5].origin->x;
            ovl1_D_800bebc0.y += ovl1_D_800bebf0[5].origin->y;
            ovl1_D_800bebc0.z += ovl1_D_800bebf0[5].origin->z;
            if (ovl1_D_800bea60 > 0.0f) {
                if (ovl1_D_800bea5c < 1.0f) {
                    ovl1_D_800bea5c += ovl1_D_800be964 / 5.0f;
                    if (ovl1_D_800bea5c > 1.0f) {
                        ovl1_D_800bea5c = 1.0f;
                        func_800785c4(ovl1_D_800be9cc, func_8004d09c(0x1E));
                        ovl1_D_800bea44 = 7;
                        ovl1_D_800bea70 = ovl1_D_800bedbc[7].actor->pos.y;
                        ovl1_D_800bed74 = 4.0f;
                    }
                } else if (func_8006eaa0(ovl1_D_800bea30) & 0x9000) {
                    goto enter5_sfx;
                } else if (func_8006eaa0(ovl1_D_800bea30) & 0x00100400) {
                    sndFXStart(0x16, 0x64, 0x40);
                    ovl1_D_800bea60 = -1.0f;
                }
            } else {
                if (ovl1_D_800bea5c == 0.0f) {
                    ovl1_D_800bea48 = ovl1_D_800bea49;
                    ovl1_D_800bea47 = ovl1_D_800bea49;
                    goto newcraft;
                } else {
                    ovl1_D_800bea5c -= ovl1_D_800be964 / 5.0f;
                    if (ovl1_D_800bea5c < 0.0f) {
                        ovl1_D_800bea5c = 0.0f;
                        ovl1_func_8009fb78(&ovl1_D_800beb70, &ovl1_D_800beb60);
                    }
                }
            }
        }
        break;
    }
    case 5:
        if (func_8006eaa0(ovl1_D_800bea30) & 0x9000) {
        leave:
            if (!ovl1_func_800a53b8()) {
                ovl1_D_800bea34 = ovl1_D_800bd738[ovl1_D_800bea44];
                ovl1_func_800a519c(ovl1_D_800be9c8, &ovl1_D_800be9d0, 24.0f);
                sndSeqVolume(0, 0x15E, ovl1_D_800becd0, 1);
                func_8008d91c(0, 0x15E, 0xFE);
                ovl1_D_800bd724 = 8;
                break;
            }
        }
        if (ovl1_D_800bea3c > 0.0f) {
            ovl1_D_800bea3c -= (ovl1_D_800be964 * 200.0f) / 255.0f;
            if (ovl1_D_800bea3c <= 0.0f) {
                ovl1_D_800bea3c = 0.0f;
            }
        }
        if (ovl1_D_800bd738[ovl1_D_800bea44] == 6) {
            func_8005ada4(&ovl1_D_800beb50, &ovl1_D_800beae0[ovl1_D_800bea44 - 1], &ovl1_D_800beae0[8],
                          func_8005ad34(ovl1_D_800bedbc[ovl1_D_800bea44].routePos / ovl1_D_800bedbc[ovl1_D_800bea44].routeTime));
        } else {
            ovl1_D_800beb50 = ovl1_D_800beae0[ovl1_D_800bea44 - 1];
        }
        ovl1_func_8009f474(&ovl1_D_800beb50, &ovl1_D_800bedbc[ovl1_D_800bea44].pos, ovl1_D_800be964);
        ovl1_D_800bea74 += ovl1_D_800be964 / 3.4953814f;
        if (ovl1_D_800bea74 > 1.0f) {
            ovl1_D_800bea74 = 1.0f;
        }
        if (ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y != 26.0f) {
            ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y =
                func_8005ad34(1.0f - ovl1_D_800bea74) * (ovl1_D_800bea70 - 26.0f) + 26.0f;
            ovl1_D_800bedbc[ovl1_D_800bea44].pitch = (u16)(u32)(ovl1_D_800bea74 * 12032.0f + 256.0f);
        }
        if (ovl1_D_800bedbc[ovl1_D_800bea44].routePos < ovl1_D_800bedbc[ovl1_D_800bea44].routeTime) {
            f32 t;
            if (ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y < 26.5f) {
                ovl1_D_800bedbc[ovl1_D_800bea44].routePos += ovl1_D_800be964 * 4.5f;
            }
            t = ovl1_D_800bedbc[ovl1_D_800bea44].routePos / ovl1_D_800bedbc[ovl1_D_800bea44].routeTime;
            t = (t > 1.0f) ? 1.0f : func_8005ad34(t);
            func_8005a480(&ovl1_D_800bedbc[ovl1_D_800bea44].route,
                          &ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos,
                          &ovl1_D_800bedbc[ovl1_D_800bea44].pos,
                          &ovl1_D_800bedbc[ovl1_D_800bea44].rot,
                          ovl1_D_800bedbc[ovl1_D_800bea44].routeLean,
                          ovl1_D_800bedbc[ovl1_D_800bea44].scale,
                          t);
            if (t == 1.0f) {
                u16 r;
                ovl1_D_800bea74 = 0.0f;
                r = ovl1_D_800bd928[arg0] + 2;
                ovl1_D_800bedbc[ovl1_D_800bea44].route = ovl1_D_800bebf0[r].spline;
                ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos = *ovl1_D_800bebf0[r].origin;
                ovl1_D_800beb90 = ovl1_D_800bedbc[ovl1_D_800bea44].pos;
                ovl1_D_800beba0 = ovl1_D_800bedbc[ovl1_D_800bea44].rot;
                if (ovl1_D_800beba0.y < -180.0f) {
                    ovl1_D_800beba0.y += 360.0f;
                }
                if (ovl1_D_800beba0.y > 180.0f) {
                    ovl1_D_800beba0.y -= 360.0f;
                }
                ovl1_D_800bd724 = 6;
            }
        }
        break;
    case 6:
        if (func_8006eaa0(ovl1_D_800bea30) & 0x9000) {
            goto leave;
        }
        ovl1_D_800bea74 += ovl1_D_800be964 * ovl1_D_800bd78c[ovl1_D_800bea44 - 1];
        if (ovl1_D_800bea74 > 1.0f) {
            ovl1_D_800bea74 = 1.0f;
        }
        func_8005acf4(&ovl1_D_800bedbc[ovl1_D_800bea44].route,
                      &ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos,
                      &posOut, &anglesOut, 0.0f);
        func_8005ada4(&ovl1_D_800bedbc[ovl1_D_800bea44].pos, &ovl1_D_800beb90, &posOut, func_8005ad34(ovl1_D_800bea74));
        func_8005ada4(&ovl1_D_800bedbc[ovl1_D_800bea44].rot, &ovl1_D_800beba0, &anglesOut, func_8005ad34(ovl1_D_800bea74));
        if (ovl1_D_800bea74 == 1.0f) {
            ovl1_D_800bea74 = 0.0f;
            ovl1_D_800bd724 = 7;
        }
        ovl1_D_800beb60 = ovl1_D_800bedbc[ovl1_D_800bea44].pos;
        break;
    case 7:
        if (func_8006eaa0(ovl1_D_800bea30) & 0x9000) {
            goto leave;
        }
        ovl1_D_800bea74 += ovl1_D_800be964 / 4.2129f;
        if (ovl1_D_800bea74 > 1.0f) {
            ovl1_D_800bea74 = 1.0f;
        }
        if ((ovl1_D_800bea74 > 0.95f) && !ovl1_func_800a53b8()) {
            ovl1_D_800bea34 = ovl1_D_800bd738[ovl1_D_800bea44];
            ovl1_func_800a519c(ovl1_D_800be9c8, &ovl1_D_800be9d0, 24.0f);
            sndSeqVolume(0, 0x190, ovl1_D_800becd0, 1);
            func_8008d91c(0, 0x190, 0xFE);
        }
        if (ovl1_D_800bd728 < 3.0f) {
            ovl1_D_800bd728 += ovl1_D_800be964 / 3.0f;
        }
        ovl1_D_800bea6c = 8.0f;
        ovl1_D_800beb70.x = ovl1_D_800beb50.x;
        ovl1_D_800beb70.y = ovl1_D_800beb50.y + func_8005ad34(ovl1_D_800bea74);
        ovl1_D_800beb70.z = ovl1_D_800beb50.z + func_8005ad34(ovl1_D_800bea74);
        ovl1_D_800beb60 = ovl1_D_800bedbc[ovl1_D_800bea44].pos;
        func_8005a480(&ovl1_D_800bedbc[ovl1_D_800bea44].route,
                      &ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos,
                      &ovl1_D_800bedbc[ovl1_D_800bea44].pos,
                      &ovl1_D_800bedbc[ovl1_D_800bea44].rot,
                      ovl1_D_800bedbc[ovl1_D_800bea44].routeLean,
                      ovl1_D_800bedbc[ovl1_D_800bea44].scale,
                      func_8005ad34(ovl1_D_800bea74 / 2.0f) * 2.0f);
        break;
    case 8:
        break;
    }

    diff.x = ovl1_D_800beb60.x - ovl1_D_800beb70.x;
    diff.y = ovl1_D_800beb60.y - ovl1_D_800beb70.y;
    diff.z = ovl1_D_800beb60.z - ovl1_D_800beb70.z;
    dir = diff;
    dir.y = 0.0f;
    yawOld = ovl1_D_800beb80.y;
    func_800188d0(&dir);

    if ((dir.x < 0.0f) && (dir.z < 0.0f)) {
        ovl1_D_800beb80.y = fabs(func_80016ce0(-dir.x) * 57.29578f) - 180.0;
    }
    if ((dir.x >= 0.0f) && (dir.z < 0.0f)) {
        ovl1_D_800beb80.y = -fabs(func_80016ce0(dir.x) * 57.29578f) - 180.0;
    }
    if ((dir.x < 0.0f) && (dir.z >= 0.0f)) {
        ovl1_D_800beb80.y = -fabs(func_80016ce0(-dir.x) * 57.29578f);
    }
    if ((dir.x >= 0.0f) && (dir.z >= 0.0f)) {
        ovl1_D_800beb80.y = fabs(func_80016ce0(dir.x) * 57.29578f);
    }
    if (ovl1_D_800beb80.y < 0.0f) {
        ovl1_D_800beb80.y += 360.0f;
    }

    func_800181b4(&mRotY, -ovl1_D_800beb80.y);
    func_80013e38(&mRotY, &diff, &dir);
    dir.x = 0.0f;
    func_800188d0(&dir);

    if ((dir.y < 0.0f) && (dir.z < 0.0f)) {
        ovl1_D_800beb80.x = fabs(func_80016ce0(-dir.z) * 57.29578f) - 270.0;
    }
    if ((dir.y >= 0.0f) && (dir.z < 0.0f)) {
        ovl1_D_800beb80.x = -fabs(func_80016ce0(-dir.z) * 57.29578f) - 90.0;
    }
    if ((dir.y < 0.0f) && (dir.z >= 0.0f)) {
        ovl1_D_800beb80.x = -fabs(func_80016ce0(dir.z) * 57.29578f) - 270.0;
    }
    if ((dir.y >= 0.0f) && (dir.z >= 0.0f)) {
        ovl1_D_800beb80.x = fabs(func_80016ce0(dir.z) * 57.29578f) - 90.0;
    }

    yawDelta = ovl1_D_800beb80.y - yawOld;
    if (yawDelta > 180.0f) {
        yawDelta -= 360.0f;
    }
    if (yawDelta < -180.0f) {
        yawDelta += 360.0f;
    }
    yawDelta = (ovl1_D_800bd724 == 1) ? 0.0f : (ovl1_D_800beb80.z + (yawDelta * 0.5f));
    ovl1_D_800beb80.z = (first != 0) ? 0.0f : ((yawDelta * 337.5f) / 360.0f);

    func_80017e0c(&mCam);
    func_80018014(&mCam, ovl1_D_800beb80.z);
    func_80017edc(&mCam, ovl1_D_800beb80.x);
    func_80017f78(&mCam, ovl1_D_800beb80.y);

    ovl1_D_800bd72c.x = ovl1_D_800beb70.x + (func_8002b2e0(ovl1_D_800be968 / 21.0f) * 0.11f);
    ovl1_D_800bd72c.y = ovl1_D_800beb70.y;
    ovl1_D_800bd72c.z = ovl1_D_800beb70.z + (func_8002b2e0(ovl1_D_800be968 / 27.0f) * 0.09f);
    func_80017e4c(&mCam, ovl1_D_800bd72c.x, ovl1_D_800bd72c.y, ovl1_D_800bd72c.z);

    ovl1_D_800bd7d4.x = ovl1_D_800bd72c.x;
    ovl1_D_800bd7d4.y = ovl1_D_800bd72c.y;
    ovl1_D_800bd7d4.z = ovl1_D_800bd72c.z;

    ovl1_D_800bd7ec.x = mCam.m[2];
    ovl1_D_800bd7ec.y = mCam.m[5];
    ovl1_D_800bd7ec.z = mCam.m[8];

    ovl1_D_800bd7e0.x = -mCam.m[1];
    ovl1_D_800bd7e0.y = -mCam.m[4];
    ovl1_D_800bd7e0.z = -mCam.m[7];

    if (ovl1_D_800becc8 == 0) {
        sndAddListener(ovl1_D_800bece0, &ovl1_D_800bd7d4, &ovl1_D_800bd7ec, &ovl1_D_800bd7ec, &ovl1_D_800bd7e0,
                       2.0f, 2.0f, 200.0f, 0, 0x7F);
        ovl1_D_800becc8 = 1;
    }
    sndUpdateListener(ovl1_D_800bece0, &ovl1_D_800bd7d4, &ovl1_D_800bd7ec, &ovl1_D_800bd7ec, &ovl1_D_800bd7e0, 0x7F);
    func_8001700c(&ovl1_D_800be9d0.matrix, &mCam);

    flagA = 0;
    flagB = 0;
    if ((ovl1_D_800bea4c == 0.0f) && (ovl1_D_800bea50 == 0.0f) && (ovl1_D_800bd724 == 3)) {
        flagB = 1;
        if (ovl1_D_800be960 != ovl1_D_800bea44) {
            if (ovl1_D_800bd738[ovl1_D_800bea44] != 0) {
                func_80050dc0(ovl1_D_800bedbc[ovl1_D_800bea44].inst, NULL, 0x20000000, 0x10000000);
                func_80050e78(ovl1_D_800bedbc[ovl1_D_800bea44].inst);
                ovl1_D_800be960 = ovl1_D_800bea44;
            } else {
                ModelNode *n;
                n = func_80050c98(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, "wngrot_a", NULL);
                func_80050dc0(NULL, n->objects->source, 0x20000000, 0x10000000);
                n = func_80050c98(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, "wngrot_b", NULL);
                func_80050dc0(NULL, n->objects->source, 0x20000000, 0x10000000);
                func_80050e78(ovl1_D_800bedbc[ovl1_D_800bedb8].inst);
            }
        }
    } else {
        flagA |= 1;
        if (ovl1_D_800be960 != 0) {
            if (ovl1_D_800bd738[ovl1_D_800be960] != 0) {
                func_80050dc0(ovl1_D_800bedbc[ovl1_D_800be960].inst, NULL, 0x10000000, 0x20000000);
                func_80050e78(ovl1_D_800bedbc[ovl1_D_800be960].inst);
                ovl1_D_800be960 = 0;
            } else {
                ModelNode *n;
                n = func_80050c98(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, "wngrot_a", NULL);
                func_80050dc0(NULL, n->objects->source, 0x10000000, 0x20000000);
                n = func_80050c98(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, "wngrot_b", NULL);
                func_80050dc0(NULL, n->objects->source, 0x10000000, 0x20000000);
                func_80050e78(ovl1_D_800bedbc[ovl1_D_800bedb8].inst);
                ovl1_D_800be960 = 0;
            }
        }
    }
    func_800166d8(flagA);
    func_800166c8(flagB);
}

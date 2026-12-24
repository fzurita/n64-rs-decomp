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
} Vec3f;

typedef struct {
    Vec3f unk0;
    Vec3f unkC;
    Vec3f unk18;
} InitArg;

typedef struct {
    f32 unk0;
    Vec3f unk4;
    Vec3f unk10;
    f32 unk1C;
    Vec3f unk20;
    Vec3f unk2C;
    f32 unk38;
    s16 unk3C;
    s16 unk3E;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s8 unk6C;
    s8 unk6D;
    s16 pad6E;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 pad76;
    s32 unk78;
    u16 unk7C;
    u16 pad7E;
} CamObj;

typedef struct {
    f32 unk0;
    s32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    f32 unk18;
    f32 unk1C;
    s8 unk20;
} GlobalCamCfg;

typedef struct {
    u8 pad0[0x140];
    u16 unk140;
    u8 pad142[0x1A];
    s32 unk15C;
} CamInst;

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern s32 func_80035cac(s32, s32, CamInst **);
extern u16 func_800373bc(void *, CamObj *, s32, s32);
extern InitArg *func_8003752c(u16);
extern u16 func_80037558(s32, u16);
extern s32 func_800377bc(void);
extern GlobalCamCfg D_801217b0;
extern s32 D_801217d4;
extern s32 D_801217d8;
extern u16 D_80128a42[1];

static __inline__ void init_cam_defaults(CamObj *cam, InitArg *arg1) {
    s32 tmp;
    float fval;
    cam->unk4 = arg1->unk0;
    cam->unk20 = arg1->unkC;
    func_80013f98(&cam->unk2C, &arg1->unkC, &arg1->unk18);
    tmp = D_801217d8;
    cam->unk10.z = 0.0f;
    cam->unk10.y = 0.0f;
    cam->unk10.x = 0.0f;
    cam->unk1C = 0.0f;
    cam->unk38 = 0.0f;
    cam->unk3E = 0;
    cam->unk3C = 0;
    cam->unk44 = 0.0f;
    cam->unk48 = 0.0f;
    fval = 0.0f;
    cam->unk50 = fval;
    cam->unk54 = 0.0f;
    { unsigned int p_tag = ((unsigned int)arg1) ^ 3U; if ((p_tag << 1) & 1U) { arg1 = (InitArg *)(p_tag + 4U); arg1 = (InitArg *)((unsigned int)arg1 ^ p_tag); } }
    cam->unk68 = 0;
    cam->unk6C = 0;
    cam->unk70 = 0xC;
    cam->unk6D = 0;
    cam->unk72 = 0;
    cam->unk74 = 0;
    cam->unk7C = 1;
    cam->unk78 = 0;
    cam->unk40 = 10.0f;
    cam->unk4C = 2.0f;
    cam->unk58 = 1.0f;
    cam->unk5C = 0.7f;
    cam->unk64 = tmp;
    cam->unk0 = 5.0f;
}

void func_80038cec(u16 arg0) {
    CamObj sp;
    CamInst *inst;
    InitArg *src = func_8003752c(arg0);

    if (src != NULL) {
        u16 target;
        s32 id;
        s32 inv;
        unsigned int ival;
        float fval;
        init_cam_defaults(&sp, src);
        sp.unk64 = D_801217d8;
        ival = 0x100;
        sp.unk6C = 6;
        sp.unk68 = D_801217d4;
        sp.unk6D = 0x10;
        sp.unk70 = 0x19;
        sp.unk72 = ival;
        sp.unk58 = 1.0f;
        fval = -1.0f;
        sp.unk10.y = fval;
        sp.unk3C = 0x168;
        sp.unk7C |= 2;
        id = func_800373bc(&func_800377bc, &sp, 4, 0xF);
        D_801217b0.unk20 = 1;
        D_801217b0.unk4 = 0;
        D_801217b0.unkC = 0;
        D_801217b0.unk10 = 0;
        D_801217b0.unk14 = 0;
        D_801217b0.unk1C = 1.0f;
        inst = NULL;
        D_801217b0.unk0 = 113.0f;
        D_801217b0.unk8 = 115.0f;
        D_801217b0.unk18 = 128.0f;
        inv = 0xFFFF;
        target = D_80128a42[0];
        if (id != inv && target != inv) {
            func_80035cac(id, 0x1000, &inst);
            if (inst != NULL) {
                if (inst->unk140 == 0xFFFF) {
                    inst->unk140 = func_80037558(id, target);
                }
                inst->unk15C = 0;
            }
        }
    }
}

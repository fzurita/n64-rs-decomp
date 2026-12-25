/* Merged Pure-C TU: ovl0/objects/genericvehicle_2 (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x6C];
    u8 unk6C[0x34];
    s32 unkA0;
    u8 padA4[0x10];
    s32 unkB4;
    s32 unkB8;
    f32 unkBC;
    s32 unkC0;
    f32 unkC4;
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    f32 unkD4;
} Sub_800db580;
typedef struct {
    u8 pad0[0x34];
    Sub_800db580 *unk34;
    s32 unk38;
    u8 pad3C[0x1C];
    f32 unk58;
    f32 unk5C;
    s32 unk60;
    u8 pad64[8];
    s16 unk6C;
    s16 unk6E;
} Obj_800db580;
typedef struct {
    u8 pad0[4];
    Obj_800db580 *unk4;
} Wrapper_800db580;
typedef struct {
    u8 pad0[0x24];
    u8 unk24[0x4C];
    f32 unk70;
    f32 unk74;
    s16 unk78;
    u8 pad7A[0xA];
    s16 unk84;
    u8 pad86[0x16];
    f32 unk9C;
    f32 unkA0;
} Obj_800db694;
typedef struct {
    u8 data[0x30];
} Transform_800db814;
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[8];
    f32 unkC;
    f32 unk10;
    u8 pad14[0xC];
} Msg10_800db814;
typedef struct {
    u8 pad0[0xD8];
    f32 unkD8;
} Sub_800db814;
typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800db814 *unk34;
    s32 unk38;
    u8 pad3C[0x20];
    f32 unk5C;
} Obj_800db814;
typedef struct {
    u8 pad0[4];
    Obj_800db814 *unk4;
} Wrapper_800db814;
typedef struct {
    f32 x, y, z;
} Vec3_800db964;
typedef struct {
    f32 x, y, z, w;
} Quat_800db964;
typedef struct {
    f32 m[12];
} Mat_800db964;
typedef struct {
    u8 pad0[0x38];
    s32 f_0x38;
    u8 pad3C[0x18];
    f32 f_0x54;
    f32 f_0x58;
    u8 pad5C[0x08];
    f32 yaw;
    f32 pitch;
} Obj_800db964;
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Model_800dbf10;
typedef struct {
    u8 pad0[0x30];
    Model_800dbf10 *unk30;
    u8 pad34[0x20];
    f32 unk54;
    u8 pad58[0x2C];
    s16 unk84;
    u8 pad86[2];
    s32 unk88[3];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    f32 unkA0;
    f32 unkA4;
    u8 padA8[0xB];
    u8 unkB3;
} Obj_800dbf10;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    f32 m[12];
} Mat34;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} ObjBody;
typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;
typedef struct {
    u8 pad0[0x1C];
    Mat34 local;
} ModelNode;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3 pivot;
    Vec3 scale;
    u8 rot[0x10];
    Vec3 trans;
} ModelNodeInfo;
typedef struct {
    ModelDef *def;
    void *lodDist;
    u8 pad8[0x10];
    void *child;
    u8 pad1C[0xC];
    Mat34 local;
} ModelInst;
typedef struct {
    u8 pad0[0x4];
    f32 offsFwd;
    u8 pad8[0x8];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
} Shadow;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x3C];
    s32 ev70;
    s32 ev74;
    s32 ev78;
    s32 ev7C;
    s32 ev80;
    s32 ev84;
    s32 removeWhenFar;
    s32 pathNameOfs;
    f32 splineSpeed;
    f32 liftDist;
    f32 liftRoll;
    s32 pathStart;
    s32 side;
    u8 padA4[4];
    s32 inRadarList;
    s32 targetMode1;
    s32 targetMode2;
} AtptActor;
typedef struct {
    u8 *name;
    u8 *appearObj;
    Vec3 *appearPos;
    AtptActor *cloneParam;
} SpawnAltParams;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    AtptActor *actor;
    s32 ai;
    ModelNode *gunsNode;
    ModelNode *barrelsNode;
    ModelNodeInfo *gunsInfo;
    ModelNodeInfo *barrelsInfo;
    Shadow *shadow;
    f32 radius;
    f32 scale;
    u8 pad58[4];
    f32 recoilTimer;
    f32 recoil;
    f32 yaw;
    f32 pitch;
    s16 state;
    u8 pad6E[2];
    f32 soundPhase;
    f32 nextSound;
    s16 soundIndex;
    u16 objNode;
    u16 targetNode;
    u8 pad7E[2];
    u16 sideNode;
    u16 radarNode;
    s16 clip;
    u8 pad86[2];
    void *animData[3];
    s32 animObj;
    s32 animTrack;
    f32 phase;
    f32 clipLength;
    f32 stride;
    f32 waitTime;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 request;
    s32 farTicks;
} AtptVars;
typedef struct {
    u8 pad0[4];
    AtptVars *data;
    AtptVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;
typedef struct {
    void *view;
    u8 pad4[4];
    void *drawList;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u8 pad4[2];
    u16 damage;
} HitMsg;
typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB;
    u8 padC[0xC];
    u8 kind;
} NoteMsg;
typedef struct {
    u8 pad0[0x28];
    Mat34 view;
} CameraCtx;

extern s32 D_801288b4;
extern f32 ovl0_D_800fcd74[];
extern u8 ovl0_D_800fcd88[];
extern f32 ovl0_D_800fcd8c[];
extern u8 ovl0_D_800fcd9c[];
extern f32 ovl0_D_800fcda0[];
extern u8 ovl0_D_800fcda8[];
extern s32 ovl0_D_800fcd68;
extern Vec3_800db964 ovl0_D_800fcd5c;
extern u8 D_80121733[];
extern s32 D_80121740;
extern f32 D_80121774;
extern u8 D_80128c28;
extern CameraCtx *D_801298ec;
extern u16 D_8012a130[];
extern s32 ovl0_D_800fcd50;
extern s32 ovl0_D_800fcd58;
extern f32 ovl0_D_800fdcb0;

extern s32 ovl0_func_800e3b5c(s32, void *, void *);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern s32 func_80035cac(u16, s32, void *);
extern s32 func_8004fbc4(s32, void *, s32, void *, s32, s32);
extern s32 ovl0_func_800e3340(s32, void *, s32, void *);
extern s16 ovl0_func_800e44ec(s32);
extern f32 ovl0_func_800e4860(s32, f32, s32);
extern u16 ovl0_func_800e4ab8(s32, s32, void *, void *, s32, f32, f32);
extern void func_80013f98(Vec3_800db964 *, Vec3_800db964 *, Vec3_800db964 *);
extern void func_8001700c(Mat_800db964 *, Mat_800db964 *);
extern void func_8001721c(Quat_800db964 *, Vec3_800db964 *, Vec3_800db964 *);
extern f32 func_80017de4(f32);
extern void func_800181b4(Mat_800db964 *, f32);
extern void func_800184c0(Quat_800db964 *, Vec3_800db964 *, f32);
extern f32 func_800188a4(Vec3_800db964 *);
extern void func_800188d0(Vec3_800db964 *);
extern void func_80018918(Vec3_800db964 *, Vec3_800db964 *);
extern f32 func_80018960(Vec3_800db964 *, Vec3_800db964 *);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e2468(s32);
extern void *ovl0_func_800e4474(s32, void *);
extern void ovl0_func_800e45b0(Obj_800db964 *, void *, f32, Vec3_800db964 *);
extern s32 func_8007a858(s32, s32);
extern void func_8000227c(void *);
extern s32 func_80003b60(void);
extern void func_80017e0c(Mat34 *);
extern void func_80017e4c(Mat34 *, f32, f32, f32);
extern void func_80017e80(Mat34 *, f32, f32, f32);
extern void func_80017edc(Mat34 *, f32);
extern void func_80018014(Mat34 *, f32);
extern void func_800180f0(Mat34 *, f32, f32, f32);
extern void func_80018768(Mat34 *, void *);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80036144(u16);
extern void *func_8003eed8(const u8 *);
extern s32 func_8003f0d0(AtptVars *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, AtptVars *, f32);
extern s32 func_80050c70(void *, ModelInst *, AtptVars *, f32);
extern ModelNode *func_80050c98(ModelInst *, const char *, ModelNodeInfo **);
extern void func_800511d4(ModelInst *);
extern void func_800515d8(AtptVars *, f32, f32, f32);
extern void func_80056438(AtptVars *);
extern void func_80058ba0(Vec3 *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern void func_8005b934(s32, s32, s32, f32);
extern s32 func_8005d7a0(Vec3 *, Vec3 *, void *, s32);
extern void func_8005f6bc(ModelInst *, Vec3 *);
extern Shadow *func_80060798(f32, f32, s32);
extern void func_80060948(void *, void *, AtptVars *, Shadow *);
extern void func_80061124(AtptVars *, f32, f32, s32);
extern u16 func_800613c4(s32);
extern void func_80066b2c(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void func_80066e00(Vec3 *, f32, f32);
extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
extern void func_80067184(s32, Vec3 *, s32, u8 *, f32, f32, f32, f32);
extern void func_80068250(AtptVars *, s32, f32, f32, f32, f32);
extern void func_8006ad68(void *);
extern void func_8007aa48(s32, f32);
extern void func_8007aea8(s32);
extern void ovl0_func_8009b9b0(AtptVars *, f32, u8 *);
extern void ovl0_func_800de048(s32 *, s32, GameObj *, void (*)(GameObj *), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e1840(GameObj *, void *);
extern u8 ovl0_func_800e18a0(s32, s32, s32, f32);
extern u8 ovl0_func_800e226c(s32);
extern void ovl0_func_800e3968(s32, s32, AtptActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern s32 ovl0_func_800e4368(s32);
extern void ovl0_func_800e4510(s32);
extern void ovl0_func_800e4590(GameObj *);
extern void ovl0_func_800e4824(s32, f32, s32, f32);
extern void ovl0_func_800e4d4c(GameObj *);
extern void ovl0_func_800eb004(s32, void *, f32, s32, f32, f32, s32);
extern void ovl0_func_800eb59c(s32, f32);
extern void ovl0_func_800eb640(s32, f32, u8, u8, u8, s32);
extern void ovl0_func_800eb67c(s32, s32, s32);
extern void *ovl0_func_800eba00(const char *);
extern f64 fabs(f64);
extern f32 fabsf(f32);
s32 ovl0_func_800db814(Wrapper_800db814 *arg0, s32 arg1);

void ovl0_func_800db580(Wrapper_800db580 *arg0) {
    Obj_800db580 *s1 = arg0->unk4;

    if (ovl0_func_800e3b5c(s1->unk38, s1->unk34->unk6C, s1->unk34) > 0) {
        s32 off;
        Sub_800db580 *sub;
        Sub_800db580 *p;
        void *tmp;

        s1->unk6C = 0;
        s1->unk60 = 0;
        s1->unk6E = 0;
        s1->unk5C = 1.0f;
        off = D_801288b4 * 4;
        s1->unk58 = ((Sub_800db580 *)((u32)off + (u32)s1->unk34))->unkBC * 10.0f;
        tmp = s1->unk34;
        p = (Sub_800db580 *)((u32)off + (u32)tmp);
        sub = (Sub_800db580 *)tmp;
        ovl0_func_800e4374(s1->unk38, p->unkB4, p->unkB8, p->unkC0, p->unkC4);
        tmp = (void *)&ovl0_func_800db814;
        ovl0_func_800e4674(s1->unk38, sub->unkC8, sub->unkCC, sub->unkD0, sub->unkD4, tmp, 0, 10.0f, 15.0f, 0);
        ovl0_func_800e431c(s1->unk38, s1->unk34->unkA0);
    } else {
        s1->unk6C = 3;
    }
}

void ovl0_func_800db694(Obj_800db694 *arg0, f32 arg1, u8 arg2) {
    extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);

    f32 *times;
    u8 *kinds;

    switch (arg0->unk84) {
    case 0:
        times = ovl0_D_800fcd74;
        kinds = ovl0_D_800fcd88;
        break;
    case 1:
        times = ovl0_D_800fcd8c;
        kinds = ovl0_D_800fcd9c;
        break;
    case 2:
        times = ovl0_D_800fcda0;
        kinds = ovl0_D_800fcda8;
        break;
    default:
        return;
    }

    arg0->unk70 += arg1 / arg0->unkA0;
    if (arg0->unk70 > 1.0f) {
        arg0->unk78 = 0;
        arg0->unk70 = arg0->unk9C;
        arg0->unk74 = times[0];
        return;
    }
    if (!arg2 && arg0->unk74 <= arg0->unk70) {
        s16 idx = arg0->unk78;
        arg0->unk78 = idx + 1;
        if (kinds[idx] == 0) {
            func_800864bc(0, arg0, arg0->unk24, 12.0f, 0.3f, 0, 0x61, 120, 40);
        } else {
            func_800864bc(0, arg0, arg0->unk24, 12.0f, 0.3f, 0, 0x62, 120, 40);
        }
        arg0->unk74 = times[arg0->unk78];
    }
}

s32 ovl0_func_800db814(Wrapper_800db814 *arg0, s32 arg1) {
    extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);

    Obj_800db814 *s1 = arg0->unk4;
    Transform_800db814 sp28;
    Msg10_800db814 sp58;
    u8 res;

    func_8004fbc4(s1->unk30, "a_b", arg1, &sp28, 0, 0);
    if (arg1 == 0) {
        ovl0_func_800e4860(s1->unk38, 1.0f / 15.0f, 0);
        s1->unk5C = 0.0f;
    }
    res = ovl0_func_800e3340(s1->unk38, &sp28, 0, NULL);
    if (res == 1) {
        sp58.unk0 = 0;
        sp58.unk2 = ovl0_func_800e44ec(s1->unk38);
        sp58.unkC = 5.0f;
        sp58.unk10 = ((Sub_800db814 *)((u32)(D_801288b4 * 4) + (u32)s1->unk34))->unkD8;
        func_80035cac(ovl0_func_800e4ab8(s1->unk38, 4, &sp28, &ovl0_D_800fcd68, res, 10.0f, -1.0f), 10, &sp58);
        func_800864bc(0, s1, s1->unk24, 20.0f, 0.4f, 0, 12, 120, 40);
    }
    return 0;
}

void ovl0_func_800db964(Obj_800db964 *arg0, f32 arg1) {
    extern void func_80013e38(Mat_800db964 *, Vec3_800db964 *, Vec3_800db964 *);
    extern void func_80017f78(Mat_800db964 *, f32);
    extern void func_80018128(Mat_800db964 *, f32);
    extern void func_800513b0(Mat_800db964 *, Obj_800db964 *, f32);

    if (ovl0_func_800e217c(arg0->f_0x38) == 1 && ovl0_func_800e2468(arg0->f_0x38) == 1) {
        Mat_800db964 mat;
        Mat_800db964 inv;
        Vec3_800db964 target;
        Vec3_800db964 cur;
        Vec3_800db964 aim;
        u8 tmp[0x30];
        f32 ang;

        ovl0_func_800e45b0(arg0, ovl0_func_800e4474(arg0->f_0x38, tmp), 10.0f, &aim);
        func_800513b0(&mat, arg0, 1.0f);
        func_8001700c(&inv, &mat);
        func_80013e38(&inv, &aim, &cur);
        cur.x += arg0->f_0x54 * -0.033912f;
        cur.y += arg0->f_0x54 * 13.6147f;
        cur.z += arg0->f_0x54 * -6.70809f;
        func_80018918(&target, &cur);
        func_80018128(&mat, arg0->pitch);
        func_80017f78(&mat, arg0->yaw);
        func_80013e38(&mat, &ovl0_D_800fcd5c, &cur);
        ang = func_80017de4(func_80018960(&cur, &target)) * 57.29578f;
        if (ang > 0.001f) {
            struct { Vec3_800db964 s; f32 pad; } axis_w;
            Quat_800db964 q;
            Vec3_800db964 cross;
            struct { Vec3_800db964 s; f32 pad; } a_w;
            struct { Vec3_800db964 s; f32 pad; } b_w;
            f32 yaw;
            f32 pitch;

            if (arg0->f_0x58 * arg1 < ang) {
                ang = arg0->f_0x58 * arg1;
            }
            func_80013f98(&axis_w.s, &cur, &target);
            func_800188d0(&axis_w.s);
            func_800184c0(&q, &axis_w.s, ang);
            func_8001721c(&q, &cur, &target);
            axis_w.s.x = target.x;
            axis_w.s.y = 0.0f;
            axis_w.s.z = target.z;
            yaw = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &axis_w.s) / (func_800188a4(&ovl0_D_800fcd5c) * func_800188a4(&axis_w.s))) * 57.29578f;
            a_w.s = ovl0_D_800fcd5c;
            a_w.s.y = 0.0f;
            b_w.s = axis_w.s;
            b_w.s.y = 0.0f;
            func_80013f98(&cross, &a_w.s, &b_w.s);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            func_800181b4(&mat, -yaw);
            func_80013e38(&mat, &target, &axis_w.s);
            axis_w.s.x = 0.0f;
            arg0->yaw = yaw;
            pitch = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &axis_w.s) / (func_800188a4(&ovl0_D_800fcd5c) * func_800188a4(&axis_w.s))) * 57.29578f;
            if (!(axis_w.s.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
            if (arg0->yaw > 25.0f) {
                arg0->yaw = 25.0f;
            } else if (arg0->yaw < -25.0f) {
                arg0->yaw = -25.0f;
            }
            if (arg0->pitch > 25.0f) {
                arg0->pitch = 25.0f;
            } else if (arg0->pitch < -25.0f) {
                arg0->pitch = -25.0f;
            }
        }
    } else {
        Mat_800db964 mat;
        Vec3_800db964 target;
        Vec3_800db964 cur;
        f32 ang;

        func_80018128(&mat, arg0->pitch);
        func_80017f78(&mat, arg0->yaw);
        func_80013e38(&mat, &ovl0_D_800fcd5c, &cur);
        ang = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &cur)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3_800db964 axis;
            Quat_800db964 q;
            Vec3_800db964 cross;
            Vec3_800db964 a;
            Vec3_800db964 b;
            f32 yaw;
            f32 pitch;

            if (arg0->f_0x58 * (arg1 * 30.0f) < ang) {
                ang = arg0->f_0x58 * (arg1 * 30.0f);
            }
            func_80013f98(&axis, &cur, &ovl0_D_800fcd5c);
            func_800188d0(&axis);
            func_800184c0(&q, &axis, ang);
            func_8001721c(&q, &cur, &target);
            axis.x = target.x;
            axis.y = 0.0f;
            axis.z = target.z;
            yaw = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &axis) / (func_800188a4(&ovl0_D_800fcd5c) * func_800188a4(&axis))) * 57.29578f;
            a = ovl0_D_800fcd5c;
            a.y = 0.0f;
            b = axis;
            b.y = 0.0f;
            func_80013f98(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            func_800181b4(&mat, -yaw);
            func_80013e38(&mat, &target, &axis);
            axis.x = 0.0f;
            arg0->yaw = yaw;
            pitch = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &axis) / (func_800188a4(&ovl0_D_800fcd5c) * func_800188a4(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
        }
    }
}

void ovl0_func_800dbf10(Obj_800dbf10 *arg0) {
    extern s32 func_8007a540(s32, s32);
    extern s32 func_8007a73c(s32);
    extern s32 func_8007a8e0(s32);
    extern s32 func_8007ac98(s32, f32);

    func_8007a8e0(arg0->unk98);
    func_8007a73c(arg0->unk94);
    switch (arg0->unkB3) {
    case 1:
        arg0->unk84 = 2;
        arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
        arg0->unkA4 = 0.14400001f / arg0->unk54;
        break;
    case 2:
        arg0->unk9C = 0;
        arg0->unk84 = 1;
        arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
        arg0->unkA4 = 0.074999996f / arg0->unk54;
        break;
    case 3:
        arg0->unk84 = 0;
        arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
        arg0->unkA4 = 0.06f / arg0->unk54;
        break;
    default:
        return;
    }
    arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
    arg0->unk94 = func_8007a540(arg0->unk30->unk18, arg0->unk88[arg0->unk84]);
    arg0->unk98 = func_8007a858(arg0->unk94, 0);
    func_8007ac98(arg0->unk94, arg0->unkA0);
    ovl0_func_800db694(arg0, 10.0f, 1);
    arg0->unkB3 = 0;
}

static inline s32 Atpt_UpdateFollowLeader(AtptVars *atpt) {
    extern void func_80013e38(Mat34 *, Vec3 *, Vec3 *);
    extern void func_80017f78(Mat34 *, f32);
    extern void func_80018128(Mat34 *, f32);

    s32 ret = 0;
    if (ovl0_func_800e217c(atpt->ai) == 1) {
        ObjBody saved;
        Mat34 m;

        saved = atpt->body;
        func_80018128(&m, atpt->pitch);
        func_80017f78(&m, atpt->yaw);
        func_80013e38(&m, &saved.fwd, &atpt->body.fwd);
        func_80013e38(&m, &saved.up, &atpt->body.up);
        if (ovl0_func_800e226c(atpt->ai) == 1) {
            ret = 1;
        }
        atpt->body = saved;
    }
    return ret;
}

s32 ovl0_func_800dc080(GameObj *obj, u16 msg, void *data) {
    extern void func_80017f78(Mat34 *, f32);
    extern void func_800513b0(Mat34 *, AtptVars *, f32);
    extern s32 func_8007a540(void *, void *);
    extern void func_8007a73c(s32);
    extern void func_8007a8e0(s32);
    extern void func_8007ac98(s32, f32);
    extern void func_800864bc(s32, AtptVars *, Vec3 *, f32, f32, s32, s32, s32, s32);

    AtptVars *atpt = obj->data;

    switch (msg) {
        case 1:
        case 8: {
            AtptActor *a = (AtptActor *)data;
            SpawnAltParams *alt = (SpawnAltParams *)data;
            const u8 *pathName;
            f32 inv;

            if ((obj->flags & 0x20) == 0) {
                atpt->actor = a;
                atpt->body.pos.x = a->pos.x;
                atpt->body.pos.y = a->pos.y;
                atpt->body.pos.z = a->pos.z;
                pathName = (u8 *)(a->pathNameOfs + (u32)a);
            } else {
                a = alt->cloneParam;
                atpt->actor = a;
                if (alt->appearObj[2] == 3) {
                    atpt->body.pos = *alt->appearPos;
                    pathName = alt->name;
                } else {
                    atpt->body.pos.x = 0.0f;
                    atpt->body.pos.y = 0.0f;
                    atpt->body.pos.z = 0.0f;
                    pathName = (const u8 *)"-";
                }
            }
            atpt->inst = func_8004e714("atpt_imp");
            atpt->inst->lodDist = (D_80121733[0] != 0) ? &ovl0_D_800fcd50 : &ovl0_D_800fcd58;
            func_800515d8(atpt, a->euler.x, a->euler.y, a->euler.z);
            atpt->body.vel.x = atpt->body.vel.y = atpt->body.vel.z = 0.0f;
            inv = 1.0f / atpt->inst->def->radius;
            atpt->scale = inv * a->scale.x;
            func_800180f0(&atpt->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            func_80017edc(&atpt->inst->local, a->euler.x);
            func_80017f78(&atpt->inst->local, a->euler.y);
            func_80018014(&atpt->inst->local, a->euler.z);
            func_80017e4c(&atpt->inst->local, atpt->body.pos.x, atpt->body.pos.y, atpt->body.pos.z);
            obj->frame = atpt;
            obj->inst = atpt->inst;
            atpt->objNode = func_80035a54(D_8012a130[0xE], obj);
            atpt->targetNode = func_80035a54(D_8012a130[a->side == 1 ? 0x17 : 0x16], obj);
            atpt->gunsNode = func_80050c98(atpt->inst, "rohr_tra", &atpt->gunsInfo);
            atpt->barrelsNode = func_80050c98(atpt->inst, "barrel_t", &atpt->barrelsInfo);
            atpt->sideNode = func_80035a54(D_8012a130[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                atpt->radarNode = func_80035a54(D_8012a130[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                atpt->radarNode = 0xFFFF;
            }
            atpt->radius = atpt->inst->def->sphereScale * atpt->scale;
            atpt->yaw = 0.0f;
            atpt->pitch = 0.0f;
            atpt->farTicks = 0;
            atpt->shadow = func_80060798(atpt->scale * 6.0f, atpt->scale * 10.0f, 0xA);
            atpt->shadow->fadeHeight = 1.0f;
            atpt->shadow->offsFwd = atpt->scale * 0.0f;
            atpt->shadow->heightShift = 0.0f;
            atpt->shadow->maxAlpha = 0.6f;
            ovl0_func_800de048(&atpt->ai, 0, obj, ovl0_func_800db580, msg != 1 ? (void *)alt : NULL);
            if (*pathName != '-') {
                ovl0_func_800eb004(atpt->ai, func_8003eed8(pathName), atpt->actor->splineSpeed, atpt->actor->pathStart, atpt->actor->liftDist, atpt->actor->liftRoll, 0);
                ovl0_func_800eb67c(atpt->ai, 0x17, 0);
            }
            atpt->clip = 0;
            atpt->soundPhase = 0.0f;
            atpt->stride = 0.06f / atpt->scale;
            atpt->nextSound = ovl0_D_800fcd74[0];
            atpt->soundIndex = 0;
            atpt->request = 0;
            atpt->animData[0] = ovl0_func_800eba00("reb_stuff/atpt_walk");
            atpt->animData[1] = ovl0_func_800eba00("reb_stuff/atpt_start");
            atpt->animData[2] = ovl0_func_800eba00("reb_stuff/atpt_stop");
            atpt->animObj = func_8007a540(atpt->inst->child, atpt->animData[atpt->clip]);
            atpt->animTrack = func_8007a858(atpt->animObj, 0);
            atpt->phase = fabsf(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f);
            atpt->clipLength = 1.0f / (atpt->actor->splineSpeed * atpt->stride);
            func_8007ac98(atpt->animObj, atpt->clipLength);
            func_8007aa48(atpt->animObj, 0.0f);
            break;
        }
        case 2: {
            if (atpt->animData[0] != NULL) {
                atpt->animData[0] = NULL;
                func_8007a8e0(atpt->animTrack);
                func_8007a73c(atpt->animObj);
            }
            func_8000227c(atpt->shadow);
            ovl0_func_800e3968(atpt->ai, ovl0_func_800e3bd8(atpt->ai) <= 0, atpt->actor, 0, &atpt->actor->ev70);
            ovl0_func_800de144(&atpt->ai);
            func_8004f000(atpt->inst);
            break;
        }
        case 3: {
            f32 dt = *(f32 *)data;
            f32 step = dt * 4.0f;
            if (atpt->recoilTimer < 1.0f) {
                atpt->recoilTimer += step;
                if (atpt->recoilTimer > 1.0f) {
                    atpt->recoilTimer = 1.0f;
                    atpt->recoil = 0.0f;
                } else if (atpt->recoilTimer < 0.2f) {
                    atpt->recoil = atpt->recoilTimer * 5.0f;
                } else {
                    atpt->recoil = 1.0f - (atpt->recoilTimer - 0.2f) * 1.25f;
                }
            }
            switch (atpt->state) {
                case 0:
                    atpt->state = 1;
                case 1: {
                    switch (atpt->clip) {
                        case 0:
                            ovl0_func_8009b9b0(atpt, dt, atpt->actor->zones);
                            ovl0_func_800eb59c(atpt->ai, dt);
                            atpt->phase += dt / atpt->clipLength;
                            if (atpt->phase >= 1.0f) {
                                atpt->phase -= 1.0f;
                                if (atpt->request != 0) {
                                    ovl0_func_800dbf10(atpt);
                                }
                            }
                            ovl0_func_800db694(atpt, dt, 0);
                            break;
                        case 1:
                            ovl0_func_8009b9b0(atpt, dt, atpt->actor->zones);
                            ovl0_func_800eb59c(atpt->ai, dt);
                            atpt->phase += dt / atpt->clipLength;
                            if (atpt->phase >= 1.0f) {
                                atpt->phase -= 1.0f;
                                atpt->request = 3;
                                ovl0_func_800dbf10(atpt);
                            }
                            ovl0_func_800db694(atpt, dt, 0);
                            break;
                        case 2:
                            if (atpt->phase < 1.0f) {
                                atpt->phase += dt / atpt->clipLength;
                                if (atpt->phase >= 1.0f) {
                                    atpt->phase = 1.0f;
                                    ovl0_func_800eb640(atpt->ai, atpt->waitTime, atpt->waitFlag, atpt->waitFlagValue, atpt->waitCounter, atpt->waitCount);
                                } else {
                                    ovl0_func_8009b9b0(atpt, dt, atpt->actor->zones);
                                    ovl0_func_800eb59c(atpt->ai, dt);
                                    ovl0_func_800db694(atpt, dt, 0);
                                }
                            } else {
                                ovl0_func_800eb59c(atpt->ai, dt);
                                if (atpt->request != 0) {
                                    ovl0_func_800dbf10(atpt);
                                }
                            }
                            break;
                        default:
                            break;
                    }
                    func_8007aa48(atpt->animObj, atpt->phase * atpt->clipLength);
                    if (ovl0_func_800e18a0(atpt->ai, atpt->actor->targetMode1, atpt->actor->targetMode2, dt) != 0) {
                        atpt->state = 1;
                    }
                    ovl0_func_800db964(atpt, dt);
                    if (Atpt_UpdateFollowLeader(atpt) == 1) {
                        ovl0_func_800e4824(atpt->ai, dt, 0, 0.0f);
                    }
                    break;
                }
                case 2: {
                    Vec3 p;
                    Vec3 v;
                    Vec3 center;
                    u8 color[4] = {0x9C, 0x52, 0x10, 0xFF};
                    f32 size = atpt->scale * 13.333f;
                    s16 r;
                    s32 count;
                    s32 i;

                    func_8005f6bc(atpt->inst, &center);
                    func_80058ba0(&center, atpt->radius * 3.0f);
                    func_80056438(atpt);
                    func_800864bc(0, atpt, &atpt->body.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
                    if (D_80121733[0] != 0) {
                    do_flash:
                        func_80067184(0x8002, &center, 0, NULL, size * 0.75f, size * 1.2f, 1.0f, 0.6f);
                        func_80067184(0x8003, &center, 0, color, size * 0.6f, size, 1.0f, 0.6f);
                    } else {
                        switch (D_80121740) {
                            case 3:
                            case 6:
                            case 9:
                            case 0xD:
                                break;
                            default:
                                goto do_flash;
                        }
                    }
                    func_80068250(atpt, 0xFFFF, 1.6f, size * 1.6f, 1.4f, 1.0f);
                    r = func_80003b60();
                    count = (s16)(r % 3) + 4;
                    for (i = 0; i < count; i++) {
                        f32 spin;
                        f32 life;
                        f32 sc;

                        func_80066b2c(&p, &v, atpt->radius * 0.5f, 0x3C, 0, 0);
                        p.x += center.x;
                        p.y += center.y;
                        p.z += center.z;
                        func_80066e00(&v, 3.0f, 4.0f);
                        spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                        life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.0078125f)) + 1.399999976158142);
                        sc = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + 0.20000000298023224);
                        func_80066e84(&p, &v, spin, life, sc);
                    }
                    func_80061124(atpt, atpt->scale * 14.400001f, atpt->scale * 20.0f, 0xC);
                    atpt->state = 3;
                    func_80036144(obj->id);
                    return 1;
                }
                default:
                    break;
            }
            if (atpt->actor->removeWhenFar == 0 || func_8003f0d0(atpt) != 0) {
                atpt->farTicks = 0;
            } else {
                atpt->farTicks++;
                if (atpt->farTicks > 0x14) {
                    func_80036144(obj->id);
                    return 1;
                }
            }
            ovl0_func_800de180(atpt->ai);
            break;
        }
        case 4: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            if (func_80050c70(args->view, atpt->inst, atpt, atpt->radius) != 0) {
                if (atpt->state != 3) {
                    Vec3 pt;
                    Vec3 from;
                    Vec3 delta;
                    ModelNodeInfo *info;
                    Mat34 *m;

                    pt.x = atpt->body.pos.x - (atpt->body.fwd.x * atpt->scale * 0.3f);
                    pt.y = atpt->body.pos.y - (atpt->scale * 20.0f);
                    pt.z = atpt->body.pos.z - (atpt->body.fwd.z * atpt->scale * 0.3f);
                    m = &D_801298ec->view;
                    from.x = m->m[9];
                    from.y = m->m[10];
                    from.z = m->m[11];
                    delta.x = pt.x - from.x;
                    delta.y = pt.y - from.y;
                    delta.z = pt.z - from.z;
                    if (func_8005d7a0(&from, &delta, &D_80128c28, 0) == 0) {
                        func_8007aea8(atpt->animObj);
                    }
                    info = atpt->gunsInfo;
                    m = &atpt->gunsNode->local;
                    func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                    func_80017edc(m, atpt->pitch);
                    func_80017f78(m, atpt->yaw);
                    func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
                    info = atpt->barrelsInfo;
                    m = &atpt->barrelsNode->local;
                    func_80017e0c(m);
                    if (info->flags & 1) {
                        func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                    }
                    if (info->flags & 2) {
                        func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
                    }
                    if (info->flags & 4) {
                        func_80018768(m, info->rot);
                    }
                    func_80017e4c(m, 0.0f, 0.0f, atpt->recoil * -2.0f);
                    if ((info->flags & 9) == 9) {
                        func_80017e4c(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
                    } else if ((info->flags & 9) == 8) {
                        func_80017e4c(m, info->trans.x, info->trans.y, info->trans.z);
                    } else if (info->flags & 1) {
                        func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
                    }
                }
                func_800513b0(&atpt->inst->local, atpt, atpt->scale);
                func_8004f4f0(args->view, atpt->inst, atpt, atpt->radius);
            } else {
                func_800511d4(atpt->inst);
                func_800513b0(&atpt->inst->local, atpt, atpt->scale);
            }
            if (atpt->shadow != NULL) {
                func_80060948(args->drawList, args->view, atpt, atpt->shadow);
            }
            break;
        }
        case 5: {
            HitMsg *hit = (HitMsg *)data;
            if (ovl0_func_800e3bd8(atpt->ai) > 0) {
                func_8006ad68(data);
                func_800864bc(0, atpt, &atpt->body.vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
                if (ovl0_func_800e3c0c(atpt->ai, hit->damage) <= 0) {
                    atpt->state = 2;
                    func_80035ba0(atpt->objNode, obj);
                    func_80035ba0(atpt->targetNode, obj);
                    func_80035ba0(atpt->sideNode, obj);
                    if (atpt->radarNode != 0xFFFF) {
                        func_80035ba0(atpt->radarNode, obj);
                    }
                    func_80035a54(D_8012a130[0xA], obj);
                    func_8005a334(atpt->actor->ev78, atpt->actor->ev7C, atpt->actor->ev70, atpt->actor->ev74, atpt->actor->ev80, atpt->actor->ev84);
                    ovl0_func_800e4d4c(obj);
                    ovl0_func_800e4510(atpt->ai);
                    ovl0_func_800e4590(obj);
                } else if (hit->shooterId != 0xFFFF && ovl0_func_800e4368(atpt->ai) == 0 && hit->shooterId == (func_800613c4(0) & 0xFFFF) && ovl0_D_800fdcb0 < D_80121774) {
                    ovl0_D_800fdcb0 = D_80121774 + 20.0f;
                    if (D_80121740 == 0xB) {
                        func_8005b934((func_80003b60() & 1) ? 0x1F0 : 0x217, 0x73, 0, 0.0f);
                    } else {
                        func_8005b934(0x217, 0x73, 0, 0.0f);
                    }
                }
            }
            if (hit->sourceId != 0xFFFF) {
                func_80036144(hit->sourceId);
            }
            break;
        }
        case 9: {
            NoteMsg *ev = (NoteMsg *)data;
            switch (ev->kind) {
                case 1:
                    atpt->waitFlag = ev->f9;
                    atpt->waitFlagValue = ev->fA;
                    atpt->waitCounter = ev->f8;
                    atpt->waitCount = ev->f4;
                    atpt->waitTime = *(f32 *)&ev->f0;
                    atpt->request = 1;
                    break;
                case 2:
                    atpt->clipLength = 1.0f / (*(f32 *)&ev->f0 * atpt->stride);
                    func_8007ac98(atpt->animObj, atpt->clipLength);
                    break;
                case 3:
                    atpt->request = 2;
                    break;
                case 8:
                    if (ovl0_func_800e3bd8(atpt->ai) > 0) {
                        func_80035ba0(atpt->targetNode, obj);
                        atpt->targetNode = func_80035a54(D_8012a130[ev->f0 == 1 ? 0x17 : 0x16], obj);
                        func_80035ba0(atpt->sideNode, obj);
                        atpt->sideNode = func_80035a54(D_8012a130[ev->f0 == 1 ? 7 : 9], obj);
                        if (atpt->radarNode != 0xFFFF) {
                            func_80035ba0(atpt->radarNode, obj);
                            if (atpt->actor->inRadarList != 0) {
                                atpt->radarNode = func_80035a54(D_8012a130[ev->f0 == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        ovl0_func_800e431c(atpt->ai, ev->f0);
                    }
                    break;
                default:
                    break;
            }
            break;
        }
        case 7:
            ovl0_func_800e1840(obj, data);
            break;
        default:
            break;
    }
    return 1;
}

void ovl0_func_800dd438(void) {
    ovl0_D_800fdcb0 = 0.0f;
}

/* Merged Pure-C TU: ovl0/actors/actor_droid_fighter (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    f32 rest[9];
} ObjFrame;
typedef struct {
    u8 pad0[0xC];
    void *model;
} GameObj;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    s16 f0;
    s16 f2;
    u8 pad4[8];
    f32 fC;
    f32 f10;
    u8 pad14[0xC];
} Msg58;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    s32 pad34;
    void *unk38;
} AiObj;
typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    s32 ai;
    u8 pad3C[0x18];
    f32 scale;
    f32 yaw;
    f32 pitch;
    u8 pad60[0x33];
    u8 snd_active;
    s32 snd_handle;
    u8 pad98[0xF8 - 0x98];
    f32 turn_rate;
} AtAtTurret;
typedef struct {
    u8 pad0[0x24]; u8 f24[0xC]; u8 *f30; s32 f34; s32 f38; u8 pad3C[0x18]; f32 f54;
    u8 pad58[0x15]; s8 f6D; u8 f6E; u8 f6F; s32 f70[2]; s32 f78; s32 f7C;
    f32 f80; f32 f84; f32 f88; u8 pad8C[4]; s8 f90; u8 pad91[0x56]; s8 fE7; u8 padE8[8]; f32 fF0; f32 fF4;
} ArgBE2;
typedef struct {
    Vec3f pos;
    f32 m[9];
} Mat3x4_u5;
typedef struct {
    s32 a;
    s32 b;
} Iter;
typedef struct {
    u8 pad0[0x18];
    s8 f18;
    u8 pad19[0x07];
} Msg68;
typedef struct {
    u8 pad0[0x30];
    s32 model;
    u8 pad34[0x54 - 0x34];
    f32 unk54;
    u8 pad58[0x6E - 0x58];
    u8 unk6E;
} ObjBE43C;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} Mat3x4_u6;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    u8 pad0[0x4C];
    u32 flags;
} ObjCfg;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    ObjCfg *cfg;
    u8 pad38[0x50 - 0x38];
    f32 radius;
    f32 scale;
} BigObj;
typedef struct {
    f32 f0;
    Vec3f pos;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    u8 pad60[4];
    void *f64;
    void *f68;
    u8 f6C;
    u8 f6D;
    u8 pad6E[2];
    u16 f70;
    u16 f72;
    u16 f74;
    u8 pad76[2];
    u32 f78;
    u16 f7C;
    u16 pad7E;
} FxDesc;
typedef struct { u8 pad_0[0x30]; s32 f_0x30; u8 pad_1[0x4]; void *f_0x38; } ArgBE;
typedef struct {
    f32 m[3][4];
} Mat3x4_u9;
typedef struct {
    Vec3f pos;
    f32 unk0C[6];
    Vec3f vel;
} ObjBody;
typedef struct {
    u8 pad00[0x14];
    u16 flags;
    u16 id;
    u8 pad18[0x04];
} ObjBase;
typedef struct {
    u8 pad00[0x04];
    void *data;
    void *frame;
    void *model;
    u8 pad10[0x04];
    u16 flags;
    u16 id;
} Obj;
typedef struct {
    u8 pad00[0x02];
    u8 kind;
} SpawnType;
typedef struct {
    char *pathName;
    SpawnType *type;
    Vec3f *pos;
    void *actor;
} SpawnMsg;
typedef struct {
    u8 pad00[0x10];
    Vec3f pos;       /* 0x10 */
    Vec3f euler;     /* 0x1C */
    Vec3f scale;     /* 0x28 */
    u8 zones[0x18];  /* 0x34 */
    s32 saved;       /* 0x4C */
    u8 pad50[0x1C];
    s32 health[3];   /* 0x6C */
    s32 evArg2;      /* 0x78 */
    s32 evArg3;      /* 0x7C */
    s32 evArg4;      /* 0x80 */
    s32 evArg5;      /* 0x84 */
    s32 removeFar;   /* 0x88 */
    s32 pathOffset;  /* 0x8C */
    f32 splineSpeed; /* 0x90 */
    f32 liftDist;    /* 0x94 */
    f32 liftRoll;    /* 0x98 */
    s32 pathStart;   /* 0x9C */
    s32 side;        /* 0xA0 */
    s32 inRadar;     /* 0xA4 */
    s32 targetMode1; /* 0xA8 */
    s32 targetMode2; /* 0xAC */
    u8 padB0[0x2C];
    f32 downHealth;  /* 0xDC */
} AtatActor;
typedef struct {
    u8 pad00[0x34];
    f32 radius;      /* 0x34 */
    u8 pad38[0x0C];
    f32 sphereScale; /* 0x44 */
} ModelDef;
typedef struct {
    u8 pad00[0x1C];
    Mat3x4_u9 local;    /* 0x1C */
} ModelNode;
typedef struct {
    u8 pad00[0x4C];
    s32 flags;       /* 0x4C */
    Vec3f pivot;     /* 0x50 */
    Vec3f scale;     /* 0x5C */
    f32 rot[4];      /* 0x68 */
    Vec3f trans;     /* 0x78 */
} ModelNodeInfo;
typedef struct {
    ModelDef *def;   /* 0x00 */
    f32 *lodDist;    /* 0x04 */
    u16 flags;       /* 0x08 */
    u8 pad0A[0x0E];
    s32 child;       /* 0x18 */
    u8 pad1C[0x0C];
    Mat3x4_u9 local;    /* 0x28 */
} ModelInst;
typedef struct {
    u8 pad00[0x04];
    f32 offsFwd;     /* 0x04 */
    u8 pad08[0x08];
    f32 heightShift; /* 0x10 */
    f32 fadeHeight;  /* 0x14 */
    f32 maxAlpha;    /* 0x18 */
} Shadow;
typedef struct {
    ObjBody body;            /* 0x00..0x2F */
    ModelInst *inst;         /* 0x30 */
    AtatActor *l3dParam;     /* 0x34 */
    s32 ai;                  /* 0x38 */
    ModelNode *tnodeNeck;    /* 0x3C */
    ModelNode *tnodeHead;    /* 0x40 */
    ModelNodeInfo *neckInfo; /* 0x44 */
    ModelNodeInfo *headInfo; /* 0x48 */
    Shadow *shadow;          /* 0x4C */
    f32 radius;              /* 0x50 */
    f32 scale;               /* 0x54 */
    f32 yaw;                 /* 0x58 */
    f32 pitch;               /* 0x5C */
    u16 objNode;             /* 0x60 */
    u16 targetNode;          /* 0x62 */
    u16 unk64;               /* 0x64 */
    u16 sideNode;            /* 0x66 */
    u16 radarNode;           /* 0x68 */
    u16 walkerNode;          /* 0x6A */
    u8 scriptKill;           /* 0x6C */
    s8 fallStep;             /* 0x6D */
    s8 foot;                 /* 0x6E */
    u8 clip;                 /* 0x6F */
    s32 animData[2];         /* 0x70 */
    s32 animObj;             /* 0x78 */
    s32 animHandle;          /* 0x7C */
    f32 phase;               /* 0x80 */
    f32 clipLength;          /* 0x84 */
    f32 stride;              /* 0x88 */
    u8 pad8C[0x04];
    u8 nextClip;             /* 0x90 */
    u8 killed;               /* 0x91 */
    u8 destroyed;            /* 0x92 */
    u8 turnSoundOn;          /* 0x93 */
    u8 turnSound[0x44];      /* 0x94 */
    s32 unkD8;               /* 0xD8 */
    f32 savedSpeed;          /* 0xDC */
    u16 bodyTarget;          /* 0xE0 */
    u16 headTarget;          /* 0xE2 */
    s16 farTicks;            /* 0xE4 */
    u8 state;                /* 0xE6 */
    s8 soundIndex;           /* 0xE7 */
    u16 killReceiver;        /* 0xE8 */
    u16 unkEA;               /* 0xEA */
    void *killArg;           /* 0xEC */
    f32 soundPhase;          /* 0xF0 */
    f32 nextSound;           /* 0xF4 */
    f32 blowTimer;           /* 0xF8 */
    f32 lodTimer;            /* 0xFC */
} Atat;
typedef struct {
    void *view;
    void *pad04;
    void *shadowList;
} DrawMsgArgs;
typedef struct {
    u8 pad00[0x24];
    const char *part;
} WorldHit;
typedef struct {
    u16 sourceId;
    u8 pad02[0x04];
    u16 damage;
    WorldHit *pos;
} ObjHitMsg;
typedef struct {
    union {
        struct {
            u16 id;
            u16 pad02;
            void *arg;
        } kill;
        s32 side;
    } u;
    u8 pad08[0x10];
    u8 kind;
    u8 pad19[0x07];
} ActorNote;
typedef struct {
    u8 pad00[0x18];
    s32 life;
    u8 pad1C[0x14];
} SfxDetachParams;
typedef struct {
    u8 pad00[0x28];
    Mat3x4_u9 view;
} ActiveCam;

extern char *ovl0_D_800fc24c[];
extern s32 D_801288b4;
extern s32 ovl0_D_800fc214;
extern Vec3f ovl0_D_800fc208;
extern u16 D_8012a152;
extern u8 D_80121733;
extern s32 D_80121740;
extern u8 *D_801217d8;
extern u8 D_8012a490[];
extern u8 D_8012a4f0[];
extern u16 D_8012a130[];
extern ActiveCam *D_801298ec;
extern f32 ovl0_D_800fc200;
extern f32 ovl0_D_800fc204;
extern u8 ovl0_D_800fc244[];
extern s32 ovl0_D_800fe5d0;

extern u16 func_800613c4(s32);
extern Vec3f *Obj_GetFrame(u16);
extern f32 vec3_length(Vec3f *);
extern GameObj *Obj_Get(u16);
extern s32 ovl0_func_800e3b5c(s32, void *, void *);
extern void Ai_SetMode(s32, s32);
extern s32 ai_target_cone_init(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, f32);
extern s32 ai_set_weapon_rate_scale(s32, s32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern s16 ovl0_func_800e44ec(void *);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void sincos_rotate_buffer_apply(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern void hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e2468(s32);
extern Vec3f *ovl0_func_800e4474(s32, Mat3x4 *);
extern void ovl0_func_800e45b0(AtAtTurret *, Vec3f *, f32, Vec3f *);
extern void ovl0_func_800e3ae0();
extern f64 fabs(f64);
extern void func_80056438(BigObj *);
extern void ion_spark_spawn(Vec3f *, f32);
extern void shadow_spawn_static_decal(Mat3x4_u6 *, f32, f32, s32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80067184(s32, Vec3f *, void *, void *, f32, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(Mat3x4_u6 *, u16, f32, f32, f32, f32);
extern void glow_pulse_spawn_simple(Vec3f *, u16, f32, f32, f32);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern void particle_emitter_create(FxDesc *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern void spark_arc_spawn_between(u16, void *, void *, void *, f32);
extern float fabsf(float);
extern void heap_free(void *);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern void c_memcpy(void *, const void *, s32);
extern void func_80013c14(Mat3x4_u9 *, Mat3x4_u9 *, Mat3x4_u9 *);
extern void hal_MtxIdentity(Mat3x4_u9 *);
extern void vec3_add_inplace(Mat3x4_u9 *, f32, f32, f32);
extern void func_80017e80(Mat3x4_u9 *, f32, f32, f32);
extern void func_80017edc(Mat3x4_u9 *, f32);
extern void rot_matrix_angle_fill(Mat3x4_u9 *, f32);
extern void hal_MtxSetScale(Mat3x4_u9 *, f32, f32, f32);
extern void quat_to_matrix_convert_b(Mat3x4_u9 *, f32 *);
extern u16 func_80035a54(u16, Obj *);
extern void func_80035ba0(u16, Obj *);
extern void func_80036144(u16);
extern u16 Attach_CreateAtLocator(u16, const char *, Vec3f *);
extern void *Actor_Find(const char *);
extern s32 func_8003f0d0(Atat *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_Draw(void *, ModelInst *, ObjBody *, f32);
extern s32 func_80050c70(void *, ModelInst *, ObjBody *, f32);
extern ModelNode *func_80050c98(ModelInst *, const char *, ModelNodeInfo **);
extern void func_800511d4(ModelInst *);
extern void func_800515d8(ObjBody *, f32, f32, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern s32 World_LineOfSight(Vec3f *, Vec3f *, u8 *, s32);
extern Shadow *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, ObjBody *, Shadow *);
extern void func_8006ad68(void *);
extern void func_8006e5e4(SfxDetachParams *);
extern void func_8006e718(SfxDetachParams *, Obj *, const char *);
extern void asys_SetTime(s32, f32);
extern void asys_Apply(s32);
extern void sndUpdateEmitter(void *, Atat *, Vec3f *, s32);
extern void ovl0_func_8009b9b0(Atat *, f32, u8 *);
extern void ovl0_func_800de048(s32 *, s32, Obj *, void (*)(void), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e1840(Obj *, void *);
extern void ovl0_func_800e18a0(s32, s32, s32, f32);
extern u8 ovl0_func_800e226c(s32);
extern void Ai_OnDestroyed(s32, u8, AtatActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, s32);
extern void ovl0_func_800e4510(s32);
extern void ovl0_func_800e4590(Obj *);
extern void ovl0_func_800e4824(s32, f32, f32, s32);
extern void ovl0_func_800e4d4c(Obj *);
extern void ai_path_attach_ex(s32, void *, f32, s32, f32, f32, s32);
extern void AiMove_Update(s32, f32);
extern void ovl0_func_800eb67c(s32, s32, s32);
extern void ovl0_func_800eb6bc(s32, f32, f32, f32, s32);
extern f32 ovl0_func_800eb774(s32);
extern s32 AnimSystem_Load(const char *);
s32 ovl0_func_800bda78(AiWrap *arg0, s32 arg1);

u16 ovl0_func_800bd6c0(f32 max_dist, f32 *out_dist, ObjFrame *out_frames, s32 *out_corner) {
    extern u16 func_80036ff8(u16, void *);
    extern void hob_inst_get_hardpoint(void *, char *, s32, ObjFrame *, void *, s32);
    extern u16 List_Next(void *);
    extern u16 D_8012a150;

    u8 iter[8];
    ObjFrame frame;
    Vec3f diff;
    u16 best_id;
    GameObj *best_obj = NULL;
    Vec3f *player_pos;
    u16 id;

    player_pos = Obj_GetFrame(func_800613c4(0));
    best_id = 0xFFFF;
    *out_dist = 1000000.0f;

    id = func_80036ff8(D_8012a150, iter);
    while (id != 0xFFFF) {
        Vec3f *pos = Obj_GetFrame(id);
        diff.x = player_pos->x - pos->x;
        diff.y = player_pos->y - pos->y;
        diff.z = player_pos->z - pos->z;
        if (!(vec3_length(&diff) > max_dist)) {
            GameObj *obj = Obj_Get(id);
            s32 idx = 0;
            while (ovl0_D_800fc24c[idx] != NULL) {
                f32 d;
                hob_inst_get_hardpoint(obj->model, ovl0_D_800fc24c[idx], 0, &frame, NULL, 0);
                diff.x = player_pos->x - frame.pos.x;
                diff.y = player_pos->y - frame.pos.y;
                diff.z = player_pos->z - frame.pos.z;
                d = vec3_length(&diff);
                if (!(d > *out_dist)) {
                    best_id = id;
                    *out_dist = d;
                    *out_frames = frame;
                    *out_corner = idx;
                    best_obj = obj;
                }
                idx++;
            }
        }
        id = List_Next(iter);
    }

    if (best_id != 0xFFFF) {
        s32 idx = *out_corner;
        s32 base = (idx < 4) ? 0 : 4;
        s32 i;
        for (i = 1; i < 4; i++) {
            idx++;
            if ((idx & 3) == 0) {
                idx = base;
            }
            hob_inst_get_hardpoint(best_obj->model, ovl0_D_800fc24c[idx], 0, &out_frames[i], NULL, 0);
        }
    }
    return best_id;
}

void ovl0_func_800bd95c(void *arg0) {
    u8 *temp_s1 = *(u8 **)((u8 *)arg0 + 4);
    u8 *temp_a2 = *(u8 **)(temp_s1 + 0x34);
    s32 temp_s0 = ovl0_func_800e3b5c(*(s32 *)(temp_s1 + 0x38), temp_a2 + 0x6C, temp_a2);
    Ai_SetMode(*(s32 *)(temp_s1 + 0x38), *(s32 *)(*(u8 **)(temp_s1 + 0x34) + 0xA0));
    if (temp_s0 > 0) {
        u8 *p = *(u8 **)(temp_s1 + 0x34);
        if (*(s32 *)(p + 0x4C) >= 0) {
            *(s8 *)(temp_s1 + 0xE6) = 0;
            *(f32 *)(temp_s1 + 0xF8) = *(f32 *)(*(u8 **)(temp_s1 + 0x34) + D_801288b4 * 4 + 0xB8) * 3.0f;
            ai_target_cone_init(*(s32 *)(temp_s1 + 0x38),
                *(s32 *)(p + D_801288b4 * 4 + 0xB0),
                *(s32 *)(p + D_801288b4 * 4 + 0xB4),
                *(s32 *)(p + D_801288b4 * 4 + 0xBC),
                *(f32 *)(p + D_801288b4 * 4 + 0xC0));
            ovl0_func_800e4674(*(s32 *)(temp_s1 + 0x38),
                *(s32 *)(p + 0xC4), *(s32 *)(p + 0xC8), *(s32 *)(p + 0xCC),
                *(f32 *)(p + 0xD0), (void *)&ovl0_func_800bda78, 0, 10.0f, 15.0f, 0.0f);
            ai_set_weapon_rate_scale(*(s32 *)(temp_s1 + 0x38), *(s32 *)(p + 0xD8));
        } else {
            *(s8 *)(temp_s1 + 0xE6) = 3;
        }
    } else {
        *(s8 *)(temp_s1 + 0xE6) = 4;
    }
}

s32 ovl0_func_800bda78(AiWrap *arg0, s32 arg1) {
    extern void actor_send_msg(u16, s32, Msg58 *);
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, s32, s32);
    extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
Mat3x4 mat;
    Msg58 msg;
    AiObj *obj = arg0->obj;

    if (arg1 == 0) {
        hob_inst_get_hardpoint(obj->model, "a", 0, &mat, 0, 0);
        ai_set_weapon_sub_delay(obj->unk38, 1.0f / 15.0f, 0);
    } else {
        hob_inst_get_hardpoint(obj->model, "b", 0, &mat, 0, 0);
    }
    if (ovl0_func_800e3340(obj->unk38, &mat, 0, NULL) == 1) {
        msg.f0 = 0;
        msg.f2 = ovl0_func_800e44ec(obj->unk38);
        msg.fC = 5.0f;
        msg.f10 = 10.0f;
        actor_send_msg(ovl0_func_800e4ab8(obj->unk38, 5, &mat, &ovl0_D_800fc214, 1, 10.0f, -1.0f), 10, &msg);
        sndAddEmitter(NULL, obj, obj->vel, 20.0f, 0.4f, 0, 12, 120, 40);
    }
    return 0;
}

static __inline__ f32 signed_angle(Vec3f *u, Vec3f *v) {
    f32 d = three_component_dot_product(u, v);
    f32 l1 = vec3_length(u);
    f32 l2 = vec3_length(v);
    f32 ang = math_acos_via_asin_complement(d / (l1 * l2)) * 57.29578f;
    Vec3f cross;
    Vec3f a;
    Vec3f b;
    a = *u;
    a.y = 0.0f;
    b = *v;
    b.y = 0.0f;
    func_80013f98(&cross, &a, &b);
    if (!(cross.y >= 0.0f)) {
        ang = -ang;
    }
    return ang;
}

void ovl0_func_800bdbcc(AtAtTurret *arg0, f32 arg1) {
    extern void func_80017f78(Mat3x4 *, f32);
    extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
    extern void pose_to_mtx34_scaled(Mat3x4 *, AtAtTurret *, f32);
    extern void func_800868bc(s32 *);

    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Vec3f lead;
    Mat3x4 dummy_m;

    if (ovl0_func_800e217c(arg0->ai) == 1 && ovl0_func_800e2468(arg0->ai) == 1) {
        Vec3f *target;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;

        target = ovl0_func_800e4474(arg0->ai, &dummy_m);
        ovl0_func_800e45b0(arg0, target, 10.0f, &lead);
        pose_to_mtx34_scaled(&mat, arg0, 1.0f);
        hal_MtxInverse(&inv, &mat);
        func_80013e38(&inv, &lead, &cur);
        cur.x += arg0->scale * -0.851765f;
        cur.y += arg0->scale * 55.2586f;
        cur.z += arg0->scale * -33.5938f;
        hal_VecNormalizeTo(&dir, &cur);
        sincos_rotate_buffer_apply(&mat, arg0->pitch);
        func_80017f78(&mat, arg0->yaw);
        func_80013e38(&mat, &ovl0_D_800fc208, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f tmp;
            Quat q;
            if (ang > 5.0f) {
                if (arg0->snd_active == 0) {
                    arg0->snd_active = 1;
                    sndAddEmitterEx(&arg0->snd_handle, &arg0->pos, &arg0->vel, 9.0f, 0.1f, 7, 0x48, 1, 0x6E, 0x28);
                }
            } else if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                func_800868bc(&arg0->snd_handle);
            }
            max_ang = arg0->turn_rate * arg1;
            if (ang > max_ang) {
                ang = max_ang;
            }
            func_80013f98(&tmp, &cur, &dir);
            hal_VecNormalize(&tmp);
            quat_from_unit_axis_angle(&q, &tmp, ang);
            func_8001721c(&q, &cur, &dir);
            tmp.x = dir.x;
            tmp.y = 0.0f;
            tmp.z = dir.z;
            yaw = signed_angle(&ovl0_D_800fc208, &tmp);
            rot_matrix_angle_fill_b(&mat, -yaw);
            func_80013e38(&mat, &dir, &tmp);
            tmp.x = 0.0f;
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&ovl0_D_800fc208, &tmp) / (vec3_length(&ovl0_D_800fc208) * vec3_length(&tmp))) * 57.29578f;
            if (!(tmp.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
            if (arg0->yaw > 22.0f) {
                arg0->yaw = 22.0f;
            } else if (arg0->yaw < -22.0f) {
                arg0->yaw = -22.0f;
            }
            if (arg0->pitch > 30.0f) {
                arg0->pitch = 30.0f;
            } else if (arg0->pitch < -30.0f) {
                arg0->pitch = -30.0f;
            }
        } else {
            if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                func_800868bc(&arg0->snd_handle);
            }
        }
    } else {
        Mat3x4 m2;
        Vec3f dir2;
        Vec3f cur2;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;

        sincos_rotate_buffer_apply(&m2, arg0->pitch);
        func_80017f78(&m2, arg0->yaw);
        func_80013e38(&m2, &ovl0_D_800fc208, &cur2);
        ang = math_acos_via_asin_complement(three_component_dot_product(&ovl0_D_800fc208, &cur2)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f tmp2;
            Quat q2;
            if (ang > 5.0f) {
                if (arg0->snd_active == 0) {
                    arg0->snd_active = 1;
                    sndAddEmitterEx(&arg0->snd_handle, &arg0->pos, &arg0->vel, 9.0f, 0.1f, 7, 0x48, 1, 0x6E, 0x28);
                }
            } else if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                func_800868bc(&arg0->snd_handle);
            }
            max_ang = arg0->turn_rate * arg1;
            if (ang > max_ang) {
                ang = max_ang;
            }
            func_80013f98(&tmp2, &cur2, &ovl0_D_800fc208);
            hal_VecNormalize(&tmp2);
            quat_from_unit_axis_angle(&q2, &tmp2, ang);
            func_8001721c(&q2, &cur2, &dir2);
            tmp2.x = dir2.x;
            tmp2.y = 0.0f;
            tmp2.z = dir2.z;
            yaw = signed_angle(&ovl0_D_800fc208, &tmp2);
            rot_matrix_angle_fill_b(&m2, -yaw);
            func_80013e38(&m2, &dir2, &tmp2);
            tmp2.x = 0.0f;
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&ovl0_D_800fc208, &tmp2) / (vec3_length(&ovl0_D_800fc208) * vec3_length(&tmp2))) * 57.29578f;
            if (!(tmp2.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
        } else {
            if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                func_800868bc(&arg0->snd_handle);
            }
        }
    }
}

void ovl0_func_800be2d8(ArgBE2 *arg0) {
    extern s32 asys_Create();
    extern s32 asys_Free();
    extern s32 asys_EnableTrack();
    extern s32 asys_DisableTrack();
    extern s32 asys_SetLength(s32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern f32 ovl0_D_800fc220[1];

    f32 temp_f2;
    f32 temp_f2_2;
    f32 rate;
    s32 temp_v0;

    asys_DisableTrack(arg0->f7C);
    asys_Free(arg0->f78);
    arg0->f6F = 1;
    temp_f2 = arg0->f84 * arg0->f88;
    arg0->f88 = 0.101220004f / arg0->f54;
    arg0->f84 = 1.0f / temp_f2;
    sndAddEmitter(0, arg0, arg0->f24, 24.0f, 0.8f, 0, 0x5F, 0x7F, 0x7F);
    arg0->f6D = 0;
    ovl0_func_800e3ae0(arg0->f38, arg0->f34);
    arg0->f84 = 1.0f / (arg0->f84 * arg0->f88);
    temp_v0 = asys_Create(*(s32 *)(arg0->f30 + 0x18), arg0->f70[arg0->f6F]);
    arg0->f78 = temp_v0;
    arg0->f7C = asys_EnableTrack(temp_v0, 0);
    rate = arg0->f84;
    asys_SetLength(arg0->f78, rate);
    if (arg0->f6F == 0) {
        rate = arg0->f84;
        temp_f2_2 = arg0->fF0 + (10.0f / rate);
        arg0->fF0 = temp_f2_2;
        if (temp_f2_2 > 1.0f) {
            arg0->fE7 = 0;
            arg0->fF0 = arg0->f80;
            arg0->fF4 = ovl0_D_800fc220[0];
        }
    }
    arg0->f90 = 0;
}

static const char s_ro_sb[] = "sb";
static const char s_ro_sh[] = "sh";

void ovl0_func_800be43c(ObjBE43C *arg0) {
    extern void actor_send_msg(u16, s32, Msg68 *);
    extern u16 List_Next(Iter *);
    extern u16 func_80036ff8(u16, Iter *);
    extern void hob_inst_get_hardpoint(s32, s8 *, s32, Mat3x4_u5 *, s32, s32);

    Mat3x4_u5 mat;
    Iter iter;
    Vec3f diff;
    s8 name[4];
    Msg68 msg;
    u16 id;
    Vec3f *pos;
    f32 r;

    name[0] = 's';
    name[1] = 'f';
    name[2] = arg0->unk6E + '1';
    name[3] = '\0';
    hob_inst_get_hardpoint(arg0->model, name, 0, &mat, 0, 0);
    for (id = func_80036ff8(D_8012a152, &iter); id != 0xFFFF; id = List_Next(&iter)) {
        pos = Obj_GetFrame(id);
        diff.y = pos->y - mat.pos.y;
        if (diff.y < 0.05f) {
            diff.x = pos->x - mat.pos.x;
            diff.z = pos->z - mat.pos.z;
            r = (arg0->unk54 / 0.042175f) * 0.3239f;
            if (diff.x * diff.x + diff.z * diff.z <= r * r) {
                msg.f18 = 9;
                actor_send_msg(id, 9, &msg);
            }
        }
    }
    arg0->unk6E = (arg0->unk6E + 1) & 3;
}

void ovl0_func_800be5b8(BigObj *arg0, s32 arg1) {
    extern s32 func_80003b60(void);
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4_u6 *, s32, s32);
    extern void sndAddEmitter(void *, BigObj *, Vec3f *, f32, f32, s32, s32, s32, s32);
Vec3f p;
    Vec3f v;
    Vec3f center;
    Color4 color = { 0x9C, 0x52, 0x10, 0xFF };
    Mat3x4_u6 mat;
    f32 sz;
    s32 i;
    s32 count;

    switch (arg1) {
    case 0:
        hob_inst_get_hardpoint(arg0->model, s_ro_sb, 0, &mat, 0, 0);
        center = mat.pos;
        sz = arg0->scale * 23.71073f;
        glow_pulse_spawn_simple(&center, 0xFFFF, sz * 10.0f, sz * 30.0f, 0.5f);
        ion_spark_spawn(&center, arg0->radius * 4.0f);
        func_80056438(arg0);
        sndAddEmitter(NULL, arg0, &arg0->vel, 24.0f, 0.6f, 0, 0x20, 0x7D, 0x50);
        if (D_80121733 != 0) {
            count = 0x50;
        do_fx:
            func_80067184(0x8002, &center, NULL, NULL, sz * 2.2f, sz * 3.5f, 1.0f, 1.0f);
            func_80067184(0x8003, &center, NULL, NULL, sz * 2.0f, sz * 3.3f, 1.0f, 0.9f);
            func_80067184(1, &center, NULL, &color, sz, sz * 4.9f, 1.5f, 2.0f);
        } else {
            switch (D_80121740) {
            case 3:
            case 6:
            case 9:
            case 13:
                count = 15;
                break;
            default:
                count = 0x28;
                goto do_fx;
            }
        }
        for (i = 0; i < count; i++) {
            f32 a;
            f32 b;
            f32 c;
            func_80066b2c(&p, &v, arg0->radius * 0.5f, 0xA0, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            vec3_scale_random_range(&v, 1.5f, 3.0f);
            a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 8.0f)) + 15.0);
            b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 25.6f)) + 2.0);
            c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
            func_80066e84(&p, &v, a, b, c);
        }
        shadow_spawn_static_decal(&mat, arg0->scale * 38.4f, arg0->scale * 64.0f, 0xC);
        hob_inst_get_hardpoint(arg0->model, s_ro_sh, 0, &mat, 0, 0);
        shadow_spawn_static_decal(&mat, arg0->scale * 30.0f, arg0->scale * 35.0f, 0xC);
        break;
    case 1:
        hob_inst_get_hardpoint(arg0->model, s_ro_sh, 0, &mat, 0, 0);
        center = mat.pos;
        sz = arg0->scale * 23.71073f;
        sndAddEmitter(NULL, arg0, &arg0->vel, 24.0f, 0.6f, 0, 0x20, 0x7D, 0x50);
        center.y -= 0.5f;
        ion_spark_spawn(&center, sz * 3.0f);
        func_80067184(2, &center, NULL, NULL, sz * 0.4f, sz * 0.7f, 1.0f, 1.0f);
        dust_cloud_emitter_spawn(&mat, 0xFFFF, 2.0f, sz, 0.8f, 0.6f);
        for (i = 0; i < 12; i++) {
            f32 a;
            f32 b;
            f32 c;
            func_80066b2c(&p, &v, arg0->radius * 0.125f, 0xA0, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            vec3_scale_random_range(&v, 1.5f, 3.0f);
            a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
            b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 42.666668f)) + 1.0);
            c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.3f);
            func_80066e84(&p, &v, a, b, c);
        }
        func_80056438(arg0);
        shadow_spawn_static_decal(&mat, arg0->scale * 30.0f, arg0->scale * 35.0f, 0xC);
        arg0->cfg->flags |= 0x40000000;
        break;
    }
}

void ovl0_func_800becd4(Vec3f *pos) {
    extern u8 D_80128c28[];

    FxDesc fx;
    f32 s = 1.5f;
    f32 s2 = 2.25f;

    fx.f0 = 5.0f;
    fx.pos = *pos;
    fx.f10 = 0.0f;
    fx.f14 = -2.0f;
    fx.f18 = 0.0f;
    fx.f1C = 0.0f;
    fx.f20 = 0.0f;
    fx.f24 = 0.0f;
    fx.f28 = 1.0f;
    fx.f2C = 1.0f;
    fx.f30 = 0.0f;
    fx.f34 = 0.0f;
    fx.f38 = 0.1f;
    fx.f3C = 0;
    fx.f3E = 0;
    fx.f40 = 16.0f;
    fx.f44 = 0.0f;
    fx.f48 = 0.0f;
    fx.f4C = s;
    fx.f50 = 0.0f;
    fx.f54 = 0.8f;
    fx.f58 = 1.0f;
    fx.f5C = 0.0f;
    fx.f64 = D_801217d8 + 0x1C;
    fx.f6C = 1;
    fx.f68 = (World_GetSurfaceType(pos->x, pos->z, D_80128c28) == 0) ? D_8012a4f0 : D_8012a490;
    fx.f6D = 0x10;
    fx.f70 = (u32)(s * 256.0f);
    fx.f72 = (u32)(s2 * 256.0f);
    fx.f74 = 8;
    fx.f78 = 0x09000000U;
    fx.f7C = 1;
    particle_emitter_create(&fx);
}

void ovl0_func_800beea0(ArgBE *arg0) {
    extern s32 hob_inst_get_hardpoint();
extern s32 D_80128c28;

    f32 sp18[3];
    f32 sp28[3];
    f32 sp38[3];
    f32 sp48[3];
    f32 sp58[3];
    f32 unused[8];
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f20;
    s32 var_s0;
    hob_inst_get_hardpoint(arg0->f_0x30, s_ro_sb, 0, sp58, 0, 0);
    spark_arc_spawn_between((*(u16 *)((s8 *)(arg0->f_0x38) + (0x198))), sp18, sp28, sp38, 0.7f);
    var_s0 = 0;
    sp18[0] = (sp58[0] - (sp28[0] * 0.5f)) - (sp38[0] * 0.5f);
    sp18[1] = (sp58[1] - (sp28[1] * 0.5f)) - (sp38[1] * 0.5f);
    sp18[2] = (sp58[2] - (sp28[2] * 0.5f)) - (sp38[2] * 0.5f);
    do {
        temp_f20 = (f32) var_s0;
        temp_f12 = sp18[0] + (sp38[0] * 0.5f * temp_f20);
        temp_f14 = sp18[2] + (sp38[2] * 0.5f * temp_f20);
        sp48[0] = temp_f12;
        sp48[2] = temp_f14;
        sp48[1] = World_GetHeight(temp_f12, temp_f14, &D_80128c28, 0);
        ovl0_func_800becd4(sp48);
        temp_f12_2 = sp18[0] + sp28[0] + (sp38[0] * 0.5f * temp_f20);
        var_s0 += 1;
        temp_f14_2 = sp18[2] + sp28[2] + (sp38[2] * 0.5f * temp_f20);
        sp48[0] = temp_f12_2;
        sp48[2] = temp_f14_2;
        sp48[1] = World_GetHeight(temp_f12_2, temp_f14_2, &D_80128c28, 0);
        ovl0_func_800becd4(sp48);
    } while (var_s0 < 3);
}

s32 Atat_Handler(Obj *obj, u16 msg, void *data) {
    extern u16 D_8012a150[];
    extern u8 D_80128c28[];
    extern f32 ovl0_D_800fc220[];
extern s16 func_80003b60(void);
    extern void func_80017f78(Mat3x4_u9 *, f32);
    extern void rot_matrix_angle_fill_b(Mat3x4_u9 *, f32);
    extern void actor_send_msg(u16, s32, void *);
    extern void hob_inst_get_hardpoint(ModelInst *, const char *, s32, ObjBody *, s32, s32);
    extern void pose_to_mtx34_scaled(Mat3x4_u9 *, ObjBody *, f32);
    extern s32 asys_Create(s32, s32);
    extern void asys_Free(s32);
    extern s32 asys_EnableTrack(s32, s32);
    extern void asys_DisableTrack(s32);
    extern void asys_SetLength(s32, f32);
    extern void sndAddEmitter(s32, Atat *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern void func_800868bc(void *);

    Atat *atat;
    union {
        struct {
            Vec3f off;
            u32 pad0C;
            SfxDetachParams detach;
        } c1;
        struct {
            ActorNote note;
            u8 pad20[0x20];
            ObjBody saved;
        } c3;
        struct {
            Mat3x4_u9 rot;
            Mat3x4_u9 node;
            Vec3f target;
            u32 pad6C;
            Vec3f from;
            u32 pad7C;
            Vec3f delta;
            u32 pad8C;
            ObjBody at;
        } c4;
        struct {
            u8 pad00[0x90];
            SfxDetachParams detach;
        } c5;
    } stk;

    atat = (Atat *)obj->data;
    switch (msg) {
    case 1:
    case 8: {
        AtatActor *a;
        void *savedData;
        const u8 *pathName;
        s32 health;
        f32 inv;

        a = (AtatActor *)data;
        savedData = data;
        obj->flags |= 0x100;
        if (!(obj->flags & 0x20)) {
            atat->l3dParam = a;
            atat->body.pos.x = a->pos.x;
            atat->body.pos.y = a->pos.y;
            atat->body.pos.z = a->pos.z;
            pathName = (const u8 *)((u32)a->pathOffset + (u32)a);
        } else {
            a = (AtatActor *)((SpawnMsg *)data)->actor;
            atat->l3dParam = a;
            if (((SpawnMsg *)data)->type->kind == 3) {
                atat->body.pos = *((SpawnMsg *)data)->pos;
                pathName = (const u8 *)((SpawnMsg *)data)->pathName;
            } else {
                pathName = (const u8 *)"-";
                atat->body.pos.x = 0.0f;
                atat->body.pos.y = 0.0f;
                atat->body.pos.z = 0.0f;
            }
        }
        health = ((AtatActor *)((D_801288b4 * 4) + (u8 *)atat->l3dParam))->health[0];
        atat->inst = hob_inst_create("atat");
        atat->inst->lodDist = &ovl0_D_800fc200;
        func_800515d8(&atat->body, a->euler.x, a->euler.y, a->euler.z);
        atat->body.vel.x = atat->body.vel.y = atat->body.vel.z = 0.0f;
        inv = 1.0f / atat->inst->def->radius;
        atat->scale = inv * a->scale.x;
        hal_MtxSetScale(&atat->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        func_80017edc(&atat->inst->local, a->euler.x);
        func_80017f78(&atat->inst->local, a->euler.y);
        rot_matrix_angle_fill(&atat->inst->local, a->euler.z);
        vec3_add_inplace(&atat->inst->local, atat->body.pos.x, atat->body.pos.y, atat->body.pos.z);
        obj->frame = &atat->body;
        obj->model = atat->inst;
        if (health > 0) {
            atat->objNode = func_80035a54(D_8012a130[14], obj);
            atat->tnodeNeck = func_80050c98(atat->inst, "joint_4", &atat->neckInfo);
            atat->tnodeHead = func_80050c98(atat->inst, "head", &atat->headInfo);
            atat->sideNode = func_80035a54(D_8012a130[a->side == 1 ? 7 : 9], obj);
            if (a->inRadar != 0) {
                atat->radarNode = func_80035a54(D_8012a130[a->side == 1 ? 13 : 12], obj);
            } else {
                atat->radarNode = 0xFFFF;
            }
            if (!(atat->l3dParam->saved & 0x40000000)) {
                stk.c1.off.z = 0.0f;
                stk.c1.off.x = 0.0f;
                stk.c1.off.y = atat->scale * -20.0f;
                atat->bodyTarget = Attach_CreateAtLocator(obj->id, s_ro_sb, &stk.c1.off);
                stk.c1.off.y = atat->scale * -5.0f;
                atat->headTarget = Attach_CreateAtLocator(obj->id, s_ro_sh, &stk.c1.off);
            } else {
                atat->bodyTarget = 0xFFFF;
                atat->headTarget = 0xFFFF;
            }
            if (!(atat->l3dParam->saved & 0xC0000000)) {
                atat->targetNode = func_80035a54(D_8012a130[a->side == 1 ? 23 : 22], obj);
            } else {
                atat->targetNode = 0xFFFF;
            }
        } else {
            atat->objNode = func_80035a54(D_8012a130[14], obj);
            func_80035a54(D_8012a130[10], obj);
            atat->tnodeNeck = func_80050c98(atat->inst, "joint_4", &atat->neckInfo);
            atat->tnodeHead = func_80050c98(atat->inst, "head", &atat->headInfo);
            atat->bodyTarget = 0xFFFF;
            atat->headTarget = 0xFFFF;
        }
        atat->radius = atat->inst->def->sphereScale * atat->scale;
        atat->yaw = 0.0f;
        atat->pitch = 0.0f;
        atat->killed = 0;
        atat->scriptKill = 0;
        atat->destroyed = 0;
        atat->foot = 0;
        atat->farTicks = 0;
        atat->turnSoundOn = 0;
        atat->shadow = shadow_mesh_alloc(atat->scale * 12.0f, atat->scale * 32.0f, 0xB);
        atat->shadow->fadeHeight = 7.0f;
        atat->shadow->offsFwd = atat->scale * 0.0f;
        atat->shadow->heightShift = 0.0f;
        atat->shadow->maxAlpha = 0.6f;
        ovl0_func_800de048(&atat->ai, 0, obj, ovl0_func_800bd95c, msg != 1 ? savedData : NULL);
        atat->lodTimer = 0.0f;
        if (health > 0) {
            atat->unkD8 = 0;
            if (atat->l3dParam->saved >= 0 && pathName[0] != '-') {
                void *spline = Actor_Find((const char *)pathName);
                AtatActor *act = atat->l3dParam;
                ai_path_attach_ex(atat->ai, spline, act->splineSpeed, act->pathStart, act->liftDist, atat->l3dParam->liftRoll, 0);
                ovl0_func_800eb67c(atat->ai, 0x24, 0);
            }
        }
        atat->nextClip = 0;
        atat->animData[0] = AnimSystem_Load("imp_stuff/atat_walk");
        atat->animData[1] = AnimSystem_Load("imp_stuff/atat_die");
        if (health > 0 && atat->l3dParam->saved >= 0) {
            atat->clip = 0;
            atat->soundPhase = 0.0f;
            atat->stride = 0.0379575f / atat->scale;
            atat->nextSound = ovl0_D_800fc220[0];
            atat->soundIndex = 0;
            atat->phase = fabsf(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f);
            atat->walkerNode = func_80035a54(D_8012a150[0], obj);
        } else {
            atat->clip = 1;
            atat->stride = 0.101220004f / atat->scale;
            atat->soundPhase = 2.0f;
            atat->nextSound = ovl0_D_800fc220[0];
            atat->soundIndex = 0;
            atat->phase = 1.0f;
            atat->inst->flags |= 0x40;
            atat->killed = 1;
            atat->walkerNode = 0xFFFF;
            ovl0_func_800e4510(atat->ai);
            ovl0_func_800e4590(obj);
        }
        atat->animObj = asys_Create(atat->inst->child, atat->animData[atat->clip]);
        atat->animHandle = asys_EnableTrack(atat->animObj, 0);
        atat->clipLength = 1.0f / (atat->l3dParam->splineSpeed * atat->stride);
        if (atat->state != 4 && !(atat->l3dParam->saved & 0x40000000)) {
            asys_SetLength(atat->animObj, atat->clipLength);
            asys_SetTime(atat->animObj, atat->phase);
        } else {
            asys_SetLength(atat->animObj, 1.0f);
            asys_SetTime(atat->animObj, 1.0f);
            func_8006e5e4(&stk.c1.detach);
            stk.c1.detach.life = 0;
            func_8006e718(&stk.c1.detach, obj, "joint_4");
        }
        return 1;
    }
    case 2:
        if (atat->animData[0] != 0) {
            atat->animData[0] = 0;
            asys_DisableTrack(atat->animHandle);
            asys_Free(atat->animObj);
        }
        if (atat->turnSoundOn == 1) {
            atat->turnSoundOn = 0;
            func_800868bc(atat->turnSound);
        }
        heap_free(atat->shadow);
        if (atat->bodyTarget != 0xFFFF) {
            func_80036144(atat->bodyTarget);
            atat->bodyTarget = 0xFFFF;
        }
        if (atat->headTarget != 0xFFFF) {
            func_80036144(atat->headTarget);
            atat->headTarget = 0xFFFF;
        }
        Ai_OnDestroyed(atat->ai, atat->destroyed, atat->l3dParam, 0, &atat->l3dParam->health[1]);
        ovl0_func_800de144(&atat->ai);
        hob_inst_destroy(atat->inst);
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;
        switch (atat->state) {
        case 0:
            atat->state = 1;
            /* fallthrough */
        case 1: {
            s32 followOk;
            if (atat->clip == 0) {
                ovl0_func_8009b9b0(atat, dt, atat->l3dParam->zones);
                AiMove_Update(atat->ai, dt);
                atat->phase += dt / atat->clipLength;
                if (atat->scriptKill == 1) {
                    atat->phase = 1.0f;
                }
                if (atat->phase >= 1.0f) {
                    atat->phase -= 1.0f;
                    if (atat->killed == 1) {
                        if (atat->scriptKill != 0) {
                            stk.c3.note.kind = 0xE;
                            stk.c3.note.u.kill.id = obj->id;
                            stk.c3.note.u.kill.arg = atat->killArg;
                            actor_send_msg(atat->killReceiver, 9, &stk.c3.note);
                        }
                        atat->nextClip = 1;
                        atat->state = 2;
                        atat->inst->flags |= 0x40;
                    }
                    if (atat->nextClip != 0) {
                        ovl0_func_800be2d8(atat);
                    }
                }
                if (atat->clip == 0) {
                    const f32 *times = ovl0_D_800fc220;
                    const u8 *kinds = ovl0_D_800fc244;
                    atat->soundPhase += dt / atat->clipLength;
                    if (atat->soundPhase > 1.0f) {
                        atat->soundIndex = 0;
                        atat->soundPhase = atat->phase;
                        atat->nextSound = ovl0_D_800fc220[0];
                    } else if (atat->nextSound <= atat->soundPhase) {
                        if (kinds[atat->soundIndex++] == 0) {
                            sndAddEmitter(0, atat, &atat->body.vel, 24.0f, 0.5f, 0, 7, 0x7F, 0x5A);
                        } else {
                            sndAddEmitter(0, atat, &atat->body.vel, 15.0f, 0.6f, 0, 8, 0x78, 0x28);
                        }
                        atat->nextSound = times[atat->soundIndex];
                    }
                }
            }
            followOk = 0;
            asys_SetTime(atat->animObj, atat->phase * atat->clipLength);
            ovl0_func_800e18a0(atat->ai, atat->l3dParam->targetMode1, atat->l3dParam->targetMode2, dt);
            ovl0_func_800bdbcc(atat, dt);
            if (ovl0_func_800e217c(atat->ai) == 1) {
                stk.c3.saved = atat->body;
                hob_inst_get_hardpoint(atat->inst, "a", 0, &atat->body, 0, 0);
                if (ovl0_func_800e226c(atat->ai) == 1) {
                    followOk = 1;
                }
                atat->body = stk.c3.saved;
            }
            if (followOk == 1) {
                ovl0_func_800e4824(atat->ai, dt, 0.0f, 0);
            }
            ovl0_func_800be43c(atat);
            break;
        }
        case 2:
            atat->phase += dt / atat->clipLength;
            switch (atat->fallStep) {
            case 0:
                if (atat->phase > 0.42f) {
                    atat->fallStep++;
                    sndAddEmitter(0, atat, &atat->body.vel, 24.0f, 0.8f, 0, 0x60, 0x7F, 0x7F);
                }
                break;
            case 1:
                if (atat->phase > 0.68f) {
                    atat->fallStep++;
                    sndAddEmitter(0, atat, &atat->body.vel, 24.0f, 0.8f, 0, 0x60, 0x7F, 0x7F);
                }
                break;
            case 2:
                if (atat->phase > 0.75f) {
                    atat->fallStep++;
                    ovl0_func_800beea0(atat);
                }
                /* fallthrough */
            case 3:
                if (atat->phase > 0.92f) {
                    atat->fallStep++;
                    sndAddEmitter(0, atat, &atat->body.vel, 24.0f, 0.6f, 0, 0x76, 0x7D, 0x7D);
                }
                break;
            }
            if (atat->phase > 1.0f) {
                s32 health;
                f32 fraction;
                if (atat->scriptKill != 0) {
                    ovl0_D_800fe5d0 |= 0x80;
                }
                atat->phase = 1.0f;
                atat->state = 3;
                health = ovl0_func_800e3bd8(atat->ai);
                fraction = atat->l3dParam->downHealth;
                if (fraction > 0.0f && fraction < 1.0f) {
                    ovl0_func_800e3c0c(atat->ai, (s32)((f32)health * fraction));
                } else if (atat->l3dParam->downHealth == 0.0f) {
                    ovl0_func_800e3c0c(atat->ai, health + 10);
                    ovl0_func_800be5b8(atat, 0);
                    atat->state = 5;
                    ovl0_D_800fe5d0 &= ~0x80;
                    atat->blowTimer = 1.0f;
                    atat->destroyed = 1;
                    return 1;
                } else if (health > (s32)atat->l3dParam->downHealth) {
                    ovl0_func_800e3c0c(atat->ai, health - (s32)atat->l3dParam->downHealth);
                }
                func_8005a334(atat->l3dParam->evArg2, atat->l3dParam->evArg3, atat->l3dParam->health[1], atat->l3dParam->health[2], atat->l3dParam->evArg4, atat->l3dParam->evArg5);
                ovl0_func_800e4d4c(obj);
                func_80035ba0(atat->targetNode, obj);
            }
            asys_SetTime(atat->animObj, atat->phase * atat->clipLength);
            ovl0_func_800e18a0(atat->ai, 6, 6, dt);
            ovl0_func_800bdbcc(atat, dt);
            break;
        case 3:
            asys_SetLength(atat->animObj, 1.0f);
            asys_SetTime(atat->animObj, 1.0f);
            if (ovl0_func_800e3bd8(atat->ai) <= 0) {
                ovl0_func_800be5b8(atat, 0);
                func_80036144(obj->id);
                return 1;
            }
            break;
        case 5:
            atat->blowTimer -= dt;
            if (atat->blowTimer <= 0.0f) {
                ovl0_D_800fe5d0 |= 0x80;
                atat->destroyed = 1;
                func_80036144(obj->id);
            }
            return 1;
        case 4:
        default:
            break;
        }
        if (atat->lodTimer != 0.0f) {
            atat->lodTimer -= dt;
            if (atat->lodTimer <= 0.0f) {
                atat->lodTimer = 0.0f;
                atat->inst->lodDist = &ovl0_D_800fc200;
            }
        }
        if (atat->l3dParam->removeFar == 0 || func_8003f0d0(atat) != 0) {
            atat->farTicks = 0;
        } else {
            atat->farTicks++;
            if (atat->farTicks > 20) {
                func_80036144(obj->id);
                return 1;
            }
        }
        ovl0_func_800de180(atat->ai);
        return 1;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        if (atat->state == 5) {
            return 1;
        }
        if (func_80050c70(args->view, atat->inst, &atat->body, atat->radius) != 0) {
            if (atat->state != 4) {
                Mat3x4_u9 *m;
                ModelNodeInfo *info;

                stk.c4.target.x = atat->body.pos.x;
                stk.c4.target.y = atat->body.pos.y - atat->scale * 80.0f;
                stk.c4.target.z = atat->body.pos.z;
                m = &D_801298ec->view;
                stk.c4.from.x = m->m[2][1];
                stk.c4.from.y = m->m[2][2];
                stk.c4.from.z = m->m[2][3];
                stk.c4.delta.x = stk.c4.target.x - stk.c4.from.x;
                stk.c4.delta.y = stk.c4.target.y - stk.c4.from.y;
                stk.c4.delta.z = stk.c4.target.z - stk.c4.from.z;
                if (World_LineOfSight(&stk.c4.from, &stk.c4.delta, D_80128c28, 0) == 0) {
                    asys_Apply(atat->animObj);
                }
                m = &atat->tnodeNeck->local;
                info = atat->neckInfo;
                vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                func_80017edc(m, atat->pitch * 0.5f);
                vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
                rot_matrix_angle_fill_b(&stk.c4.rot, atat->yaw * 0.25f);
                c_memcpy(&stk.c4.node, m, 0x30);
                func_80013c14(&stk.c4.node, &stk.c4.rot, m);

                m = &atat->tnodeHead->local;
                info = atat->headInfo;
                hal_MtxIdentity(m);
                if (info->flags & 1) {
                    vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                }
                if (info->flags & 2) {
                    func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
                }
                if (info->flags & 4) {
                    quat_to_matrix_convert_b(m, info->rot);
                }
                func_80017edc(m, atat->pitch * 0.5f);
                func_80017f78(m, atat->yaw);
                if ((info->flags & 9) == 9) {
                    vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
                } else if ((info->flags & 9) == 8) {
                    vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
                } else if (info->flags & 1) {
                    vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
                }
            }
            pose_to_mtx34_scaled(&atat->inst->local, &atat->body, atat->scale);
            Model_Draw(args->view, atat->inst, &atat->body, atat->radius);
        } else {
            func_800511d4(atat->inst);
            pose_to_mtx34_scaled(&atat->inst->local, &atat->body, atat->scale);
        }
        if (atat->turnSoundOn != 0) {
            sndUpdateEmitter(atat->turnSound, atat, &atat->body.vel, 0x64);
        }
        if (atat->shadow != NULL) {
            hob_inst_get_hardpoint(atat->inst, s_ro_sb, 0, &stk.c4.at, 0, 0);
            shadow_mesh_submit(args->shadowList, args->view, &stk.c4.at, atat->shadow);
            return 1;
        }
        break;
    }
    case 5: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        func_8006ad68(data);
        sndAddEmitter(0, atat, &atat->body.vel, 20.0f, 0.5f, 0, 0x29, 0x78, 0x50);
        if (ovl0_func_800e3bd8(atat->ai) > 0) {
            u8 headHit = 0;
            f32 factor;
            s32 early;

            if (hit->pos != NULL && hit->pos->part != NULL) {
                if (string_compare_strlen_bound(hit->pos->part, "body") == 0) {
                    factor = atat->state < 2 ? 0.1f : 0.2f;
                } else if (string_compare_strlen_bound(hit->pos->part, "head") == 0) {
                    factor = 0.6f;
                    headHit = 1;
                } else if (string_compare_strlen_bound(hit->pos->part, "neck") == 0) {
                    factor = 1.0f;
                    headHit = 1;
                } else {
                    factor = atat->state < 2 ? 0.1f : 0.2f;
                }
            } else {
                factor = atat->state < 2 ? 0.1f : 0.2f;
            }
            early = 0;
            switch (atat->state) {
            case 0:
            case 1:
                early = 1;
                /* fallthrough */
            case 2:
            case 3:
                hit->damage = (u16)((f32)hit->damage * factor);
                break;
            }
            if (ovl0_func_800e3c0c(atat->ai, hit->damage) <= 0) {
                if (early == 1 || !headHit) {
                    if (atat->killed == 0) {
                        func_8005a334(atat->l3dParam->evArg2, atat->l3dParam->evArg3, atat->l3dParam->health[1], atat->l3dParam->health[2], atat->l3dParam->evArg4, atat->l3dParam->evArg5);
                    }
                    ovl0_func_800be5b8(atat, 0);
                    atat->destroyed = 1;
                    func_80036144(obj->id);
                } else {
                    if (atat->turnSoundOn == 1) {
                        atat->turnSoundOn = 0;
                        func_800868bc(atat->turnSound);
                    }
                    ovl0_func_800be5b8(atat, 1);
                    func_8006e5e4(&stk.c5.detach);
                    stk.c5.detach.life = 0;
                    func_8006e718(&stk.c5.detach, obj, "joint_4");
                    atat->state = 4;
                    atat->inst->flags &= ~0x40;
                    if (atat->headTarget != 0xFFFF) {
                        func_80036144(atat->headTarget);
                        atat->headTarget = 0xFFFF;
                    }
                    ovl0_func_800e3c0c(atat->ai, ovl0_func_800e3c0c(atat->ai, 0) - 500);
                }
                ovl0_func_800e4510(atat->ai);
                ovl0_func_800e4590(obj);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        return 1;
    }
    case 9: {
        ActorNote *note = (ActorNote *)data;
        switch (note->kind) {
        case 12:
            atat->savedSpeed = ovl0_func_800eb774(atat->ai);
            ovl0_func_800eb6bc(atat->ai, 0.0f, 0.0f, 0.0f, 0);
            atat->inst->lodDist = &ovl0_D_800fc204;
            atat->lodTimer = 0.0f;
            break;
        case 13:
            ovl0_func_800eb6bc(atat->ai, atat->savedSpeed, 0.0f, 0.0f, 0);
            atat->lodTimer = 3.0f;
            break;
        case 14:
            atat->killed = 1;
            atat->l3dParam->saved |= 0x80000000;
            atat->killArg = note->u.kill.arg;
            atat->killReceiver = note->u.kill.id;
            atat->scriptKill = 1;
            atat->lodTimer = 3.0f;
            if (atat->walkerNode != 0xFFFF) {
                func_80035ba0(atat->walkerNode, obj);
                atat->walkerNode = 0xFFFF;
            }
            ovl0_func_800e4510(atat->ai);
            ovl0_func_800e4590(obj);
            return 1;
        case 8:
            if (ovl0_func_800e3bd8(atat->ai) > 0) {
                func_80035ba0(atat->targetNode, obj);
                atat->targetNode = func_80035a54(D_8012a130[note->u.side == 1 ? 23 : 22], obj);
                func_80035ba0(atat->sideNode, obj);
                atat->sideNode = func_80035a54(D_8012a130[note->u.side == 1 ? 7 : 9], obj);
                if (atat->radarNode != 0xFFFF) {
                    func_80035ba0(atat->radarNode, obj);
                    if (atat->l3dParam->inRadar != 0) {
                        atat->radarNode = func_80035a54(D_8012a130[note->u.side == 1 ? 13 : 12], obj);
                    }
                }
                Ai_SetMode(atat->ai, note->u.side);
            }
            return 1;
        default:
            return 1;
        }
        break;
    }
    case 7:
        ovl0_func_800e1840(obj, data);
        break;
    }
    return 1;
}

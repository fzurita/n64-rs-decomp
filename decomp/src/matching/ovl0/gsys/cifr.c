/* @rodata_base_mod8 4 */
/* Merged Pure-C TU: ovl0/gsys/cifr (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { s32 f0; u8 f4; u8 pad[3]; } ElemB7;
typedef struct { f32 f0; u8 pad[12]; } RowDF4;
typedef struct { u8 d[0x48]; } Item48;
typedef struct {
    u8 pad0[0x18];
    Item48 items[6];
    f32 f1C8[6];
    u8 f1E0;
    s8 f1E1[6];
} ArgB7;
typedef struct {
    u8 *name;
    u8 pattern;
    u8 pad5[3];
} LightDef;
typedef struct {
    u8 data[0x48];
} LightSlot;
typedef struct {
    u8 pad0[0x18];
    LightSlot slots[6];
    f32 timer[6];
    u8 count;
    u8 phase[6];
} LightCtrl;
typedef struct {
    u8 pad0[0x24];
    u16 mat;
} GlobalTex;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct RenderNode {
    struct RenderNode *next;
    struct RenderNode **prev_next;
} RenderNode;
typedef struct {
    u8 pad0[0xC];
    RenderNode node;
    u8 pad14[0x14];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    ModelInst *model;
    s32 player;
    f32 off_x;
    f32 off_y;
    f32 off_z;
    f32 timer;
} CockpitData;
typedef struct {
    u8 pad0[4];
    CockpitData *data;
} ObjHandle;
typedef struct {
    u8 pad0[0xC];
    RenderNode **list_head;
} DrawArg;
typedef struct {
    u8 pad0[0x184];
    u16 flags;
    u8 pad186[0x2A0 - 0x186];
} PlayerCraft;
typedef struct {
    Mat3x4 mat;
    u8 pad30[0x2A0 - 0x30];
} PlayerMat;
typedef struct {
    u8 pad0[0x58];
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
    f32 f6C;
    u8 pad70[0x5D0 - 0x70];
} PlayerCam;
typedef struct {
    u8 pad0[4];
    struct {
        u8 pad0[4];
        u16 mode;
    } *view;
    u8 pad8[0x144 - 8];
} PlayerViewWrap;
typedef struct {
    u8 pad0[6];
    u16 btn1;
    u8 pad8[0x18];
    u16 btn2;
    u8 pad22[2];
} InputCfg;
typedef struct {
    f32 x;
    f32 y;
} StickXY;
typedef struct {
    u8 pad0[0xC];
    s32 flags[4];
} GlobalFlags;
typedef struct { f32 v; } F32Box_800b8150;
typedef struct {
    u16 held;
    u16 pad2;
    u16 pad4;
} PadState;
typedef struct { u8 pad_0[0x20]; f32 f_0x20; u8 pad_1[0x94]; s32 f_0xB8; } Arg88;
typedef struct { u8 pad_0[0x8]; f32 f_0x8; f32 f_0xC; } S0_88;
typedef struct { u8 pad_0[0x292]; u16 f_0x292; u8 pad_end[0xC]; } Elem88;
typedef struct M2cAutoStruct_ovl0_func_800b8a04_arg0 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_ovl0_func_800b8a04_arg0;
typedef struct M2cAutoStruct_ovl0_func_800b8a04_arg1 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_ovl0_func_800b8a04_arg1;
typedef struct M2cAutoStruct_ovl0_func_800b8a04_arg2 { u8 pad_0[0x10]; f32 f_0x10; f32 f_0x14; f32 f_0x18; f32 f_0x1C; f32 f_0x20; f32 f_0x24; } M2cAutoStruct_ovl0_func_800b8a04_arg2;
typedef struct { s32 w[12]; } Mat34;
typedef struct { u8 pad[0x28]; Mat34 f28; } Obj58;
typedef struct { Obj58 *f0; } Holder_fdc80;

extern u8 ovl0_D_800fc004[4];
extern u8 ovl0_D_800fc008[4];
extern u8 ovl0_D_800fc00c[4];
extern GlobalTex *D_801217d8;
extern Vec3f ovl0_D_800fbc80[];
extern s32 ovl0_D_800fbcec[];
extern f32 ovl0_D_800fbd10[];
extern f32 ovl0_D_800fbda0[];
extern f32 ovl0_D_800fbdc4[];
extern f32 ovl0_D_800fbde8;
extern f32 ovl0_D_800fbdec;
extern f32 ovl0_D_800fbdf0;
extern StickXY ovl0_D_800fd9c8[];
extern InputCfg ovl0_D_800fda08[];
extern GlobalFlags D_80121710;
extern PadState D_80121758[];
extern PlayerMat D_80128bdc[];
extern PlayerCam D_80128e38[];
extern PlayerViewWrap D_801298e8[];
extern u16 D_8012a144;

extern s32 Hud_SetupFace(void *, s32, s32);
extern void hud_set_cockpit_face_tex(LightSlot *, u16, u8 *);
extern f64 fabs(f64);
extern void *heap_alloc(s32, s32);
extern void hal_MtxMul(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_MtxIdentity(Mat3x4 *);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern void actor_list_add(u16, ObjHandle *);
extern ModelInst *hob_inst_create(s32);
extern void hob_inst_destroy(ModelInst *);
extern void Model_SetDrawFlags(ModelInst *, s32, s32, s32);
extern s32 Player_GetCraftType(s32);
extern void Vec_Scale(Vec3f *, f32, Vec3f *);
extern u8 Secondary_IsType4Active(s32);
extern u8 Secondary_GetAmmo(void);
extern f32 three_component_dot_product(void *, void *);
extern void *Obj_Get(u16);
extern void hal_VecCross();
extern s32 hob_inst_find_tag_by_name();
s32 Cockpit_FindNamed(s32 arg0);

void Cockpit_InitLights(ArgB7 *arg0, u8 arg1) {
    extern RowDF4 ovl0_D_800fbdf4[];
    extern ElemB7 *ovl0_D_800fc010[];

    u8 i;
    s32 v;

    if (ovl0_D_800fc010[(u8)arg1] != NULL) {
        arg0->f1E0 = 0;
        for (i = 0; ovl0_D_800fc010[(u8)arg1][i].f0 != 0; i++) {
            v = Cockpit_FindNamed(ovl0_D_800fc010[(u8)arg1][i].f0);
            if (v != 0) {
                Hud_SetupFace(&arg0->items[arg0->f1E0], v, 1);
                arg0->f1C8[arg0->f1E0] = ovl0_D_800fbdf4[ovl0_D_800fc010[(u8)arg1][arg0->f1E0].f4].f0;
                arg0->f1E1[arg0->f1E0] = 0;
                arg0->f1E0++;
            }
        }
    }
}

void Cockpit_UpdateLights(LightCtrl *arg0, u8 arg1, f32 arg2) {
    extern LightDef *ovl0_D_800fc010[];
    extern f32 ovl0_D_800fbdf4[][4];

    u8 i;
    u8 alpha;
    u8 *col;

    if (ovl0_D_800fc010[arg1] != NULL) {
        for (i = 0; i < arg0->count; i++) {
            f32 t;
            arg0->timer[i] -= arg2;
            if (arg0->timer[i] <= 0.0f) {
                arg0->phase[i] = (arg0->phase[i] + 1) & 3;
                arg0->timer[i] = ovl0_D_800fbdf4[ovl0_D_800fc010[arg1][i].pattern][arg0->phase[i]];
            }
            t = arg0->timer[i] / ovl0_D_800fbdf4[ovl0_D_800fc010[arg1][i].pattern][arg0->phase[i]];
            switch (arg0->phase[i]) {
                case 0:
                    alpha = 0;
                    break;
                case 1:
                    alpha = (u32)((1.0f - t) * 255.0f);
                    break;
                case 2:
                    alpha = 0xFF;
                    break;
                case 3:
                    alpha = (u32)(t * 255.0f);
                    break;
            }
            switch (ovl0_D_800fc010[arg1][i].name[5]) {
                case 'r':
                    col = ovl0_D_800fc00c;
                    break;
                case 'g':
                    col = ovl0_D_800fc008;
                    break;
                case 'w':
                    col = ovl0_D_800fc004;
                    break;
            }
            col[3] = alpha;
            if (arg0->phase[i] == 0) {
                hud_set_cockpit_face_tex(&arg0->slots[i], 0xFFFF, col);
            } else {
                hud_set_cockpit_face_tex(&arg0->slots[i], D_801217d8->mat, col);
            }
        }
    }
}

s32 Cockpit_Handler(ObjHandle *arg0, u16 arg1, void *arg2) {
    extern CockpitData *ovl0_D_800fdc80;
    extern PlayerCraft D_80128988[];

    CockpitData *data = arg0->data;
    f32 *pdt = (f32 *)arg2;

    switch (arg1) {
    case 1:
        data = heap_alloc(0x1E8, 0);
        arg0->data = data;
        data->player = (s32)(*(f32 *)arg2);
        data->model = hob_inst_create(ovl0_D_800fbcec[Player_GetCraftType(data->player)]);
        hal_MtxIdentity(&data->model->mat);
        actor_list_add(D_8012a144, arg0);
        Model_SetDrawFlags(data->model, 0, 0x10008, 0);
        data->timer = 0.0f;
        ovl0_D_800fdc80 = data;
        data->off_x = 0.0f;
        data->off_y = 0.0f;
        data->off_z = 0.0f;
        ovl0_D_800fbdf0 = data->timer;
        hal_MtxIdentity(&data->model->mat);
        Cockpit_InitLights(data, Player_GetCraftType(data->player));
        break;
    case 2:
        hob_inst_destroy(data->model);
        break;
    case 3: {
        Vec3f v1;
        Vec3f v2;
        Vec3f v3;
        Mat3x4 mat;
        Mat3x4 smat;
        f32 scale;
        s32 craft;
        s32 p;

        ovl0_D_800fbdf0 = data->timer;
        scale = ovl0_D_800fbd10[Player_GetCraftType(data->player)];
        Vec_Scale(&v1, scale, &ovl0_D_800fbc80[Player_GetCraftType(data->player)]);
        mat = D_80128bdc[data->player].mat;
        craft = Player_GetCraftType(data->player);
        if (craft == 1) {
        } else if (craft == 5) {
            v2.x = v1.x;
            v2.y = 0.0f;
            v2.z = 0.0f;
            hal_MtxTransformPoint(&mat, &v2, &v3);
            mat.m[9] = v3.x;
            mat.m[10] = v3.y;
            mat.m[11] = v3.z;
        }
        p = data->player;
        if (D_80128988[p].flags & 1) {
            if (!(D_80121758[p].held & ovl0_D_800fda08[p].btn2) && !(D_80121758[p].held & ovl0_D_800fda08[p].btn1)) {
                if (fabs((f64)ovl0_D_800fd9c8[p].x) > (f64)0.1f) {
                    if (fabs((f64)data->off_x) < (f64)0.024999999f) {
                        data->off_x += ovl0_D_800fd9c8[p].x * -0.005f;
                        if (fabs((f64)data->off_x) > (f64)0.024999999f) {
                            data->off_x = (data->off_x > 0.0f) ? 0.024999999f : -0.024999999f;
                        }
                    }
                    data->off_y += ovl0_D_800fd9c8[data->player].y * 0.005f;
                    if (fabs((f64)data->off_y) > (f64)0.015f) {
                        data->off_y = (data->off_y > 0.0f) ? 0.015f : -0.015f;
                    }
                }
            }
            data->off_z = ovl0_D_800fd9c8[data->player].y * 0.005f;
            if (data->off_x > 0.0f) {
                data->off_x -= 0.00125f;
                if (data->off_x < 0.0f) {
                    data->off_x = 0.0f;
                }
            } else {
                data->off_x += 0.00125f;
                if (data->off_x > 0.0f) {
                    data->off_x = 0.0f;
                }
            }
            if (data->off_y > 0.0f) {
                data->off_y -= 0.00125f;
                if (data->off_y < 0.0f) {
                    data->off_y = 0.0f;
                }
            } else {
                data->off_y += 0.00125f;
                if (data->off_y > 0.0f) {
                    data->off_y = 0.0f;
                }
            }
            data->timer -= *pdt;
            if (data->timer < 0.0f) {
                data->timer = 0.0f;
            }
        } else {
            data->timer = 0.0f;
        }
        ((F32Box_800b8150 *)&ovl0_D_800fbdf0)->v = data->timer;
        {
            u8 *cam = (u8 *)&D_80128e38[data->player];
            *(f32 *)(cam + 0x58) = v1.x;
            *(f32 *)(cam + 0x5C) = *(f32 *)(cam + 0x68) - v1.y;
            *(f32 *)(cam + 0x60) = *(f32 *)(cam + 0x6C) - v1.z;
        }
        v1.x = data->off_x;
        v1.y = data->off_y;
        v1.z = data->off_z;
        hal_MtxTransformPoint(&mat, &v1, &v2);
        hal_MtxSetScale(&smat, scale, scale, scale);
        hal_MtxMul(&mat, &smat, &mat);
        mat.m[9] = v2.x;
        mat.m[10] = v2.y;
        mat.m[11] = v2.z;
        data->model->mat = mat;
        Cockpit_UpdateLights(data, Player_GetCraftType(data->player), *pdt);
        break;
    }
    case 4: {
        s32 p = data->player;
        DrawArg *da = (DrawArg *)arg2;
        if (D_801298e8[p].view->mode == 3 && (D_80121710.flags[p] & 0x10) && !(D_80128988[p].flags & 0x100) && data->timer == 0.0f) {
            if (!Secondary_IsType4Active(p) || !Secondary_GetAmmo() || !(D_80128988[data->player].flags & 1)) {
                ovl0_D_800fbdec = ovl0_D_800fbdc4[Player_GetCraftType(data->player)];
                ovl0_D_800fbde8 = ovl0_D_800fbda0[Player_GetCraftType(data->player)];
                if ((data->model->node.next = *da->list_head) != NULL) {
                    data->model->node.next->prev_next = &data->model->node.next;
                }
                *da->list_head = &data->model->node;
            }
        }
        break;
    }
    }
    return 1;
}

void Cockpit_HitShake(Arg88 *arg0, void *arg1) {
    extern Elem88 D_80128988[];

    f32 temp_f4;
    S0_88 *temp_s0;

    temp_s0 = *(S0_88 **)((s8 *)Obj_Get(D_80128988[arg0->f_0xB8].f_0x292) + 4);
    if (three_component_dot_product(arg1, (u8 *)arg0 + 0x10) > 0.0f) {
        temp_s0->f_0x8 -= 0.005f;
    } else {
        temp_s0->f_0x8 += 0.005f;
    }
    temp_f4 = *(f32 *)((s8 *)arg1 + 4);
    if ((temp_f4 > 0.0f && arg0->f_0x20 > 0.0f) || (temp_f4 < 0.0f && arg0->f_0x20 < 0.0f)) {
        temp_s0->f_0xC += 0.005f;
    } else {
        temp_s0->f_0xC -= 0.005f;
    }
}

void Cockpit_GetClipRange(f32 *arg0, f32 *arg1) {
    *arg0 = ovl0_D_800fbde8;
    *arg1 = ovl0_D_800fbdec;
}

void FF_PlayEffect(M2cAutoStruct_ovl0_func_800b8a04_arg0 *arg0, M2cAutoStruct_ovl0_func_800b8a04_arg1 *arg1, M2cAutoStruct_ovl0_func_800b8a04_arg2 *arg2) {
    f32 sp10[3];
    hal_VecCross(sp10, (unsigned char *)(arg2) + 0x1C, (unsigned char *)(arg2) + 0x10);
    arg0->f_0x0 = (f32) (arg0->f_0x0 + ((sp10[0] * arg1->f_0x0) + (arg2->f_0x1C * arg1->f_0x4) + (arg2->f_0x10 * arg1->f_0x8)));
    arg0->f_0x4 = (f32) (arg0->f_0x4 + ((sp10[1] * arg1->f_0x0) + (arg2->f_0x20 * arg1->f_0x4) + (arg2->f_0x14 * arg1->f_0x8)));
    arg0->f_0x8 = (f32) (arg0->f_0x8 + ((sp10[2] * arg1->f_0x0) + (arg2->f_0x24 * arg1->f_0x4) + (arg2->f_0x18 * arg1->f_0x8)));
}

f32 Cockpit_GetHideTimer(void) {
    return ovl0_D_800fbdf0;
}

s32 Cockpit_FindNamed(s32 arg0) {
    extern s32 ovl0_D_800fdc80;

    return hob_inst_find_tag_by_name((*(s32 *)(ovl0_D_800fdc80)), arg0);
}

void Cockpit_GetMatrix(Mat34 *arg0) {
    extern Holder_fdc80 *ovl0_D_800fdc80;

    *arg0 = ovl0_D_800fdc80->f0->f28;
}

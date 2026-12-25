/* Merged Pure-C TU: main/engine/game/craft_thruster_fx (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

enum GlowCraftKind {
    GLOWCRAFT_AWING       = 0,
    GLOWCRAFT_VWING       = 1,
    GLOWCRAFT_XWING       = 2,
    GLOWCRAFT_YWING       = 3,
    GLOWCRAFT_SNOWSPEEDER = 4,
    GLOWCRAFT_FALCON      = 5,
    GLOWCRAFT_TIE_INTER   = 6,
    GLOWCRAFT_T16         = 7,
    GLOWCRAFT_KOELSCH     = 8
};

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vtx8;
typedef struct {
    u16 u;
    u16 v;
} UV4;
typedef struct {
    u32 flags;
    u32 info;
} Poly;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(Poly) polys;
    s32 count;
} PolyList;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x10];
    F5_PTR_CELL(PolyList) polyList;
    F5_PTR_CELL(Vtx8) verts;
    F5_PTR_CELL(Vtx8) norms;
} MeshObj;
typedef struct {
    F5_PTR_CELL(char) name;
    u8 pad4[0x24];
    f32 m[3][3];
    Vec3f pos;
} ModelInst;
typedef struct {
    s16 objId;
    s16 kind;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(F5Ptr32) wnd;
    F5_PTR_CELL(F5Ptr32) crmA;
    F5_PTR_CELL(F5Ptr32) crmB;
    F5_PTR_CELL(F5Ptr32) engMesh[2];
    F5_PTR_CELL(void) engVerts[2];
    s16 engState[2];
    u8 pad28[4];
    f32 minSpeed;
    f32 maxSpeed;
} CraftFx;
typedef struct {
    s32 hdr;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(F5Ptr32) wnd;
    F5_PTR_CELL(F5Ptr32) crmA;
    F5_PTR_CELL(F5Ptr32) crmB;
    F5_PTR_CELL(F5Ptr32) engA;
    F5_PTR_CELL(F5Ptr32) engB;
    F5_PTR_CELL(Vtx8) engVertsA;
    F5_PTR_CELL(Vtx8) engVertsB;
    u8 pad24[8];
    f32 minSpeed;
    f32 maxSpeed;
} CraftGlowDraw;
typedef struct {
    u16 id;
    u8 pad2[0x1A];
    F5_PTR_CELL(void) ptrs[2];
} CompData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(CompData) data;
    u8 pad8[0xE];
    u16 selfId;
} ObjArg;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(void) lodDist;
    s32 flags;
    F5_PTR_CELL(void) inst;
} EntityObj;
typedef struct {
    u8 pad0[0x24];
    Vec3f vel;
} PhysObj;
typedef struct {
    u8 pad0[0x4C];
    Vec3f pos;
} GlobalShip;
typedef struct {
    s16 flags;
    s16 pad2;
    f32 scaleU;
    f32 scaleV;
    s32 extraFlags;
    s8 active;
    u8 pad11[0x28 - 0x11];
} HalMaterialDesc;

extern u16 g_GlowNormalKey[16];
extern u16 g_GlowDirKey[16];
extern Vec3f g_GlowNormals[16];
extern Vec3f g_GlowDirs[16];
extern u16 g_GlowMaterial;
extern u8 g_FrontendActive;
extern s32 g_RenderFrameCount;
extern s32 k_glow_lod_dists;
extern F5_PTR_CELL(GlobalShip) g_ViewCamera;
extern u16 g_ObjListDrawOnly[1];
extern s32 g_data_drive;
extern s32 g_GameThreadId;

extern void hal_MtxTransformPoint(void *, Vec3f *, Vec3f *);
extern void hal_MtxRotateVector(void *, Vec3f *, Vec3f *);
extern f32 hal_VecNormalize(void *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern void c_memcpy(void *, void *, s32);
extern s32 sprintf(char *, const char *, ...);
extern F5Ptr32 *hob_inst_find_tag_by_name(ModelInst *, const char *);
extern void hob_mesh_replace_material(MeshObj *, u16, u16);
extern s16 Rand_Next(void);
extern u16 actor_list_add(u16, void *);
extern void actor_destroy(u16);
extern EntityObj *Obj_Get(u16);
extern PhysObj *Obj_GetFrame(u16);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, const char *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern u16 hal_MaterialCreateAuto(HalMaterialDesc *, void *, s32);
extern void tex_hdr_relocate(void *, void *);
extern void *heap_alloc(u32, u16);
extern void heap_free(void *);

void Glow_MapCanopy(MeshObj *arg0, void *arg1, Vec3f *arg2) {
    Vec3f tmp;
    s32 i;
    s32 count;
    Poly *poly;

    for (i = 0; i < 16; i++) {
        g_GlowDirKey[i] = 0xFFFF;
        g_GlowNormalKey[i] = 0xFFFF;
    }

    count = F5_PTR_GET(arg0->polyList, PolyList)->count;
    poly = F5_PTR_GET(F5_PTR_GET(arg0->polyList, PolyList)->polys, Poly);
    while (count > 0) {
        u32 info = poly->info;
        s32 n = 2;
        u16 *normIdx = (u16 *)((u8 *)poly + ((info & 0xFC0) >> 4));
        u16 *vtxIdx = (u16 *)((u8 *)poly + ((info >> 16) & 0xFC));
        UV4 *uv = (UV4 *)((u8 *)poly + ((info & 0x3F) << 2));

        if (poly->flags & 8) {
            n = 3;
        }
        while (n >= 0) {
            u32 ni = *normIdx++;
            s32 nslot = ni & 0xF;
            u32 vi;
            s32 vslot;
            Vec3f *nVec = &g_GlowNormals[nslot];
            Vec3f *vVec;

            if (g_GlowNormalKey[nslot] != ni) {
                Vtx8 *nrm;
                g_GlowNormalKey[nslot] = ni;
                nrm = &F5_PTR_GET(arg0->norms, Vtx8)[ni];
                tmp.x = nrm->x;
                tmp.y = nrm->y;
                tmp.z = nrm->z;
                hal_MtxRotateVector(arg1, &tmp, nVec);
                hal_VecNormalize(nVec);
            }

            vi = *vtxIdx++;
            vslot = vi & 0xF;
            vVec = &g_GlowDirs[vslot];
            if (g_GlowDirKey[vslot] != vi) {
                Vtx8 *vtx;
                g_GlowDirKey[vslot] = vi;
                vtx = &F5_PTR_GET(arg0->verts, Vtx8)[vi];
                tmp.x = vtx->x * 0.00390625f;
                tmp.y = vtx->y * 0.00390625f;
                tmp.z = vtx->z * 0.00390625f;
                hal_MtxTransformPoint(arg1, &tmp, vVec);
                vVec->x -= arg2->x;
                vVec->y -= arg2->y;
                vVec->z -= arg2->z;
                hal_VecNormalize(vVec);
            }

            uv->u = (u16)((1.0f - vVec->x) * 4.0f * 4096.0f);
            uv->v = (u16)((1.0f - vVec->z) * 4.0f * 4096.0f);

            n--;
            uv++;
        }
        count--;
        poly = (Poly *)((u8 *)poly + ((poly->info >> 22) & 0xFC));
    }
}

void Glow_MapChrome(MeshObj *arg0, void *arg1, Vec3f *arg2) {
    Vec3f v10;
    Vec3f v20;
    Vec3f norm;
    Vec3f view;
    Vec3f refl;
    s32 i;
    s32 count;
    Poly *poly;

    (void)v20;
    for (i = 0; i < 16; i++) {
        g_GlowDirKey[i] = 0xFFFF;
        g_GlowNormalKey[i] = 0xFFFF;
    }

    count = F5_PTR_GET(arg0->polyList, PolyList)->count;
    poly = F5_PTR_GET(F5_PTR_GET(arg0->polyList, PolyList)->polys, Poly);
    while (count > 0) {
        u32 info = poly->info;
        s32 n = 2;
        u16 *normIdx = (u16 *)((u8 *)poly + ((info & 0xFC0) >> 4));
        u16 *vtxIdx = (u16 *)((u8 *)poly + ((info >> 16) & 0xFC));
        UV4 *uv = (UV4 *)((u8 *)poly + ((info & 0x3F) << 2));

        if (poly->flags & 8) {
            n = 3;
        }
        while (n >= 0) {
            Vtx8 *vtx = &F5_PTR_GET(arg0->verts, Vtx8)[*vtxIdx];
            Vtx8 *nrm = &F5_PTR_GET(arg0->norms, Vtx8)[*normIdx];
            f32 dot2;

            v10.x = vtx->x * 0.00390625f;
            v10.y = vtx->y * 0.00390625f;
            v10.z = vtx->z * 0.00390625f;
            hal_MtxTransformPoint(arg1, &v10, &view);

            view.x -= arg2->x;
            view.y -= arg2->y;
            view.z -= arg2->z;
            hal_VecNormalize(&view);

            v10.x = nrm->x;
            v10.y = nrm->y;
            v10.z = nrm->z;
            hal_VecNormalizeTo(&norm, &v10);

            dot2 = 2.0f * (norm.x * view.x + norm.y * view.y + norm.z * view.z);
            refl.x = view.x - dot2 * norm.x;
            refl.y = view.y - dot2 * norm.y;
            refl.z = view.z - dot2 * norm.z;
            hal_VecNormalize(&refl);

            uv->u = (u16)(refl.x * 4096.0f);
            uv->v = (u16)(refl.z * 4096.0f);

            vtxIdx++;
            normIdx++;
            n--;
            uv++;
        }
        count--;
        poly = (Poly *)((u8 *)poly + ((poly->info >> 22) & 0xFC));
    }
}

void craft_thruster_fx_create(ModelInst *arg0, CraftFx *arg1, u16 arg2) {
    char nameBuf[16];
    char *name = F5_PTR_GET(arg0->name, char);
    s16 type;
    s32 i;

    if (string_compare_strlen_bound(name, "awing") != 0) {
        if (string_compare_strlen_bound(name, "vwing") != 0) {
            if (string_compare_strlen_bound(name, "xwing") != 0) {
                if (string_compare_strlen_bound(name, "ywing") != 0) {
                    if (string_compare_strlen_bound(name, "snowspeeder") != 0) {
                        if (string_compare_strlen_bound(name, "falcon") != 0) {
                            if (string_compare_strlen_bound(name, "tie_inter") != 0) {
                                if (string_compare_strlen_bound(name, "koelsch") != 0) {
                                    if (string_compare_strlen_bound(name, "t16") == 0) {
                                        type = 7;
                                    } else {
                                        type = -1;
                                    }
                                } else {
                                    type = 8;
                                }
                            } else {
                                type = 6;
                            }
                        } else {
                            type = 5;
                        }
                    } else {
                        type = 4;
                    }
                } else {
                    type = 3;
                }
            } else {
                type = 2;
            }
        } else {
            type = 1;
        }
    } else {
        type = 0;
    }

    arg1->kind = type;
    if (type < 0) {
        return;
    }

    F5_PTR_SET(arg1->inst, ModelInst, arg0);
    F5_PTR_SET(arg1->wnd, F5Ptr32, hob_inst_find_tag_by_name(arg0, "wnd_a"));
    if (F5_PTR_GET(arg1->wnd, F5Ptr32) != NULL) {
        F5_PTR_LOAD(F5_PTR_GET(arg1->wnd, F5Ptr32), MeshObj)->flags &= ~8;
        hob_mesh_replace_material(F5_PTR_LOAD(F5_PTR_GET(arg1->wnd, F5Ptr32), MeshObj), 0xFFFF, g_GlowMaterial);
    }

    F5_PTR_SET(arg1->crmA, F5Ptr32, NULL);
    F5_PTR_SET(arg1->crmB, F5Ptr32, NULL);
    for (i = 0; i < 2; i++) {
        F5_PTR_SET(arg1->engVerts[i], void, heap_alloc(0x80, 0));
        sprintf(nameBuf, "eng_%c", i + 'a');
        F5_PTR_SET(arg1->engMesh[i], F5Ptr32, hob_inst_find_tag_by_name(arg0, nameBuf));
        if (F5_PTR_GET(arg1->engMesh[i], F5Ptr32) != NULL) {
            F5_PTR_LOAD(F5_PTR_GET(arg1->engMesh[i], F5Ptr32), MeshObj)->flags &= ~8;
            c_memcpy(F5_PTR_GET(arg1->engVerts[i], void), F5_PTR_GET(F5_PTR_LOAD(F5_PTR_GET(arg1->engMesh[i], F5Ptr32), MeshObj)->verts, Vtx8), 0x80);
        }
        arg1->engState[i] = 0;
    }

    switch (arg1->kind) {
    case GLOWCRAFT_AWING:
        arg1->minSpeed = 3.0f;
        arg1->maxSpeed = 5.625f;
        break;
    case GLOWCRAFT_VWING:
        arg1->minSpeed = 3.0f;
        arg1->maxSpeed = 4.5f;
        break;
    case GLOWCRAFT_XWING:
        arg1->minSpeed = 1.875f;
        arg1->maxSpeed = 3.75f;
        break;
    case GLOWCRAFT_YWING:
        arg1->minSpeed = 2.25f;
        arg1->maxSpeed = 3.375f;
        break;
    case GLOWCRAFT_SNOWSPEEDER:
        arg1->minSpeed = 2.625f;
        arg1->maxSpeed = 3.5625f;
        break;
    case GLOWCRAFT_FALCON:
        arg1->minSpeed = 2.25f;
        arg1->maxSpeed = 5.625f;
        break;
    case GLOWCRAFT_TIE_INTER:
        arg1->minSpeed = 2.625f;
        arg1->maxSpeed = 4.5f;
        break;
    case GLOWCRAFT_KOELSCH:
        F5_PTR_SET(arg1->crmA, F5Ptr32, hob_inst_find_tag_by_name(arg0, "crm_a"));
        if (F5_PTR_GET(arg1->crmA, F5Ptr32) != NULL) {
            F5_PTR_LOAD(F5_PTR_GET(arg1->crmA, F5Ptr32), MeshObj)->flags &= ~8;
        }
        F5_PTR_SET(arg1->crmB, F5Ptr32, hob_inst_find_tag_by_name(arg0, "crm_b"));
        if (F5_PTR_GET(arg1->crmB, F5Ptr32) != NULL) {
            F5_PTR_LOAD(F5_PTR_GET(arg1->crmB, F5Ptr32), MeshObj)->flags &= ~8;
        }
        /* fallthrough */
    case GLOWCRAFT_T16:
        arg1->minSpeed = 2.25f;
        arg1->maxSpeed = 6.0f;
        if (((u32)arg1 << 1) & 1U) {
            arg1->objId = i;
        }
        break;
    }
}

void Glow_Draw(CraftGlowDraw *arg0, Vec3f *arg1, f32 arg2) {
    Vec3f pt;
    f32 t;
    u16 amp;

    t = ((f64)arg2 + 0.5 - (f64)arg0->minSpeed) / (f64)(arg0->maxSpeed - arg0->minSpeed);
    if (t < 0.0f) {
        t = 0.0f;
    }
    amp = (u16)(t * 1024.0f + 1.0f);

    if (F5_PTR_GET(arg0->wnd, F5Ptr32) != NULL) {
        Glow_MapCanopy(F5_PTR_LOAD(F5_PTR_GET(arg0->wnd, F5Ptr32), MeshObj), F5_PTR_GET(arg0->inst, ModelInst)->m, arg1);
    }

    if (F5_PTR_GET(arg0->crmA, F5Ptr32) != NULL) {
        if (g_FrontendActive != 0) {
            pt.x = arg1->x - F5_PTR_GET(arg0->inst, ModelInst)->pos.x;
            pt.y = arg1->y - F5_PTR_GET(arg0->inst, ModelInst)->pos.y;
            pt.z = arg1->z - F5_PTR_GET(arg0->inst, ModelInst)->pos.z;
            pt.x = F5_PTR_GET(arg0->inst, ModelInst)->pos.x + pt.x * 0.7f;
            pt.y = F5_PTR_GET(arg0->inst, ModelInst)->pos.y + pt.y * 0.7f;
            pt.z = F5_PTR_GET(arg0->inst, ModelInst)->pos.z + pt.z * 0.7f;
        } else {
            pt = *arg1;
        }
        Glow_MapChrome(F5_PTR_LOAD(F5_PTR_GET(arg0->crmA, F5Ptr32), MeshObj), F5_PTR_GET(arg0->inst, ModelInst)->m, &pt);
        if (F5_PTR_GET(arg0->crmB, F5Ptr32) != NULL) {
            Glow_MapChrome(F5_PTR_LOAD(F5_PTR_GET(arg0->crmB, F5Ptr32), MeshObj), F5_PTR_GET(arg0->inst, ModelInst)->m, &pt);
        }
    }

    if (g_RenderFrameCount & 1) {
        if (F5_PTR_GET(arg0->engA, F5Ptr32) != NULL) {
            s32 mod = amp;
            Vtx8 *base = F5_PTR_GET(arg0->engVertsA, Vtx8);
            Vtx8 *src = base;
            u16 z = base->z;
            Vtx8 *dst = F5_PTR_GET(F5_PTR_LOAD(F5_PTR_GET(arg0->engA, F5Ptr32), MeshObj)->verts, Vtx8);

            do {
                src++;
                dst->z = z - (Rand_Next() % mod);
                z = src->z;
                dst++;
            } while (src->z - base->z < 16);
        }
    } else {
        if (F5_PTR_GET(arg0->engB, F5Ptr32) != NULL) {
            s32 mod = amp;
            Vtx8 *base = F5_PTR_GET(arg0->engVertsB, Vtx8);
            Vtx8 *src = base;
            u16 z = base->z;
            Vtx8 *dst = F5_PTR_GET(F5_PTR_LOAD(F5_PTR_GET(arg0->engB, F5Ptr32), MeshObj)->verts, Vtx8);

            do {
                src++;
                dst->z = z - (Rand_Next() % mod);
                z = src->z;
                dst++;
            } while (src->z - base->z < 16);
        }
    }
}

s32 Glow_Handler(ObjArg *arg0, u16 arg1, u16 *arg2) {
    CompData *data = F5_PTR_GET(arg0->data, CompData);
    EntityObj *ent;

    switch (arg1) {
        case MSG_CREATE:
            data->id = *arg2;
            ent = (EntityObj *)F5_PTR_GET(Obj_Get(data->id)->inst, void);
            if (ent == NULL) {
                actor_destroy(arg0->selfId);
                return 1;
            }
            craft_thruster_fx_create((ModelInst *)ent, (CraftFx *)data, data->id);
            F5_PTR_SET(ent->lodDist, void, &k_glow_lod_dists);
            actor_list_add(g_ObjListDrawOnly[0], arg0);
            break;
        case MSG_DESTROY: {
            s32 i;
            for (i = 0; i < 2; i++) {
                heap_free(F5_PTR_GET(data->ptrs[i], void));
            }
            break;
        }
        case MSG_DRAW:
            ent = (EntityObj *)F5_PTR_GET(Obj_Get(data->id)->inst, void);
            if (ent != NULL) {
                PhysObj *phys = Obj_GetFrame(data->id);
                Vec3f pos;
                f32 speed = sqrtf(phys->vel.x * phys->vel.x + phys->vel.y * phys->vel.y + phys->vel.z * phys->vel.z);
                pos.x = F5_PTR_GET(g_ViewCamera, GlobalShip)->pos.x;
                pos.y = F5_PTR_GET(g_ViewCamera, GlobalShip)->pos.y;
                pos.z = F5_PTR_GET(g_ViewCamera, GlobalShip)->pos.z;
                Glow_Draw((CraftGlowDraw *)data, &pos, speed);
            }
            break;
    }
    return 1;
}

u16 Glow_LoadTexture(const char *arg0) {
    HalMaterialDesc sp;
    s32 sz;
    s32 handle;
    void *buf;
    void *p;

    sz = drive_entry_stored_size(g_data_drive, arg0);
    buf = heap_alloc(sz, 0);
    handle = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, arg0, 0);
    drive_ring_post_read(g_GameThreadId, 0, handle, 0, sz, buf);
    gsys_UnloadResource(g_GameThreadId, handle);
    p = (u8 *)buf + 4;
    tex_hdr_relocate(p, p);
    sp.flags = 1;
    sp.extraFlags = 0;
    sp.active = 1;
    sp.scaleU = 0.2f;
    sp.scaleV = 1.0f;
    *(u16 *)((u8 *)buf + 0x32) |= 0x300;
    g_GlowMaterial = hal_MaterialCreateAuto(&sp, p, 1);
    heap_free(buf);
    return g_GlowMaterial;
}

CraftFx *Glow_Create(ModelInst *arg0) {
    void *temp_v0;

    temp_v0 = heap_alloc(0x34, 0);
    if (temp_v0 != NULL) {
        craft_thruster_fx_create(arg0, (CraftFx *)temp_v0, 0xFFFF);
    }
    return (CraftFx *)temp_v0;
}

void Glow_Flicker(Vtx8 *arg0, Vtx8 *arg1, u16 arg2) {
    s32 mod = arg2;
    Vtx8 *src = arg1;
    Vtx8 *dst = arg0;
    u16 cur = src->z;

    do {
        src++;
        dst->z = cur - (Rand_Next() % mod);
        cur = src->z;
        dst++;
    } while ((src->z - arg1->z) < 0x10);
}

void Glow_Free(void *arg0) {
    void *temp_a0;
    s32 var_s1;
    u8 *var_s0;

    var_s1 = 0;
    var_s0 = (u8 *)arg0;
    do {
        temp_a0 = F5_PTR_LOAD(var_s0 + 0x1C, void);
        var_s0 += 4;
        var_s1 += 1;
        heap_free(temp_a0);
    } while (var_s1 < 2);
}

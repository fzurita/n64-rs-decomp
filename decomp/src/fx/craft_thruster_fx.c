/* Merged Pure-C TU: main/engine/game/craft_thruster_fx (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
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
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(Poly) polys;
    s32 count;
} PolyList;
typedef struct {
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) source;
    u32 flags;
    u32 fogDist;
    u32 numVerts;
    u32 numNormals;
    F5_PTR_CELL(void) lights;
    F5_PTR_CELL(PolyList) polyList;
    F5_PTR_CELL(Vtx8) verts;
    F5_PTR_CELL(Vtx8) norms;
} MeshObj;
typedef struct {
    u16 objId;
    s16 kind;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(F5Ptr32) wnd;
    F5_PTR_CELL(F5Ptr32) crmA;
    F5_PTR_CELL(F5Ptr32) crmB;
    F5_PTR_CELL(F5Ptr32) engMesh[2];
    F5_PTR_CELL(Vtx8) engVerts[2];
    s16 engState[2];
    u8 pad28[4];
    f32 minSpeed;
    f32 maxSpeed;
} CraftFx;
typedef struct {
    u8 pad0[0x4C];
    Vec3f pos;
} ViewCamera;
typedef struct {
    u32 headerWord;
    u8 texHdr[0x2E];
    u16 texFlags;
} GlowTexFile;
typedef struct {
    s16 flags;
    f32 scaleU;
    f32 scaleV;
    s32 extraFlags;
    s8 active;
    u32 name[5];
} HalMaterialDesc;

extern u16 g_GlowNormalKey[16];
extern u16 g_GlowDirKey[16];
extern Vec3f g_GlowNormals[16];
extern Vec3f g_GlowDirs[16];
extern u16 g_GlowMaterial;
extern u8 g_FrontendActive;
extern s32 g_RenderFrameCount;
extern s32 k_glow_lod_dists;
extern F5_PTR_CELL(ViewCamera) g_ViewCamera;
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
extern GameObj *Obj_Get(u16);
extern ObjFrame *Obj_GetFrame(u16);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, const char *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern u16 hal_MaterialCreateAuto(HalMaterialDesc *, void *, s32);
extern void tex_hdr_relocate(void *, void *);
extern void *heap_alloc(u32, u16);
extern void heap_free(void *);

void Glow_MapCanopy(MeshObj *mesh, void *mtx, Vec3f *camPos) {
    Vec3f localVec;
    s32 i;
    s32 count;
    Poly *poly;

    for (i = 0; i < 16; i++) {
        g_GlowDirKey[i] = 0xFFFF;
        g_GlowNormalKey[i] = 0xFFFF;
    }

    count = F5_PTR_GET(mesh->polyList, PolyList)->count;
    poly = F5_PTR_GET(F5_PTR_GET(mesh->polyList, PolyList)->polys, Poly);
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
                nrm = &F5_PTR_GET(mesh->norms, Vtx8)[ni];
                localVec.x = nrm->x;
                localVec.y = nrm->y;
                localVec.z = nrm->z;
                hal_MtxRotateVector(mtx, &localVec, nVec);
                hal_VecNormalize(nVec);
            }

            vi = *vtxIdx++;
            vslot = vi & 0xF;
            vVec = &g_GlowDirs[vslot];
            if (g_GlowDirKey[vslot] != vi) {
                Vtx8 *vtx;
                g_GlowDirKey[vslot] = vi;
                vtx = &F5_PTR_GET(mesh->verts, Vtx8)[vi];
                localVec.x = vtx->x * 0.00390625f;
                localVec.y = vtx->y * 0.00390625f;
                localVec.z = vtx->z * 0.00390625f;
                hal_MtxTransformPoint(mtx, &localVec, vVec);
                vVec->x -= camPos->x;
                vVec->y -= camPos->y;
                vVec->z -= camPos->z;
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

void Glow_MapChrome(MeshObj *mesh, void *mtx, Vec3f *camPos) {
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

    count = F5_PTR_GET(mesh->polyList, PolyList)->count;
    poly = F5_PTR_GET(F5_PTR_GET(mesh->polyList, PolyList)->polys, Poly);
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
            Vtx8 *vtx = &F5_PTR_GET(mesh->verts, Vtx8)[*vtxIdx];
            Vtx8 *nrm = &F5_PTR_GET(mesh->norms, Vtx8)[*normIdx];
            f32 dot2;

            v10.x = vtx->x * 0.00390625f;
            v10.y = vtx->y * 0.00390625f;
            v10.z = vtx->z * 0.00390625f;
            hal_MtxTransformPoint(mtx, &v10, &view);

            view.x -= camPos->x;
            view.y -= camPos->y;
            view.z -= camPos->z;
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

void craft_thruster_fx_create(ModelInst *inst, CraftFx *fx, u16 objId) {
    char nameBuf[16];
    char *name = (char *)F5_PTR_GET(inst->def, ModelDef)->name;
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

    fx->kind = type;
    if (type < 0) {
        return;
    }

    F5_PTR_SET(fx->inst, ModelInst, inst);
    F5_PTR_SET(fx->wnd, F5Ptr32, hob_inst_find_tag_by_name(inst, "wnd_a"));
    if (F5_PTR_GET(fx->wnd, F5Ptr32) != NULL) {
        F5_PTR_LOAD(F5_PTR_GET(fx->wnd, F5Ptr32), MeshObj)->flags &= ~8;
        hob_mesh_replace_material(F5_PTR_LOAD(F5_PTR_GET(fx->wnd, F5Ptr32), MeshObj), 0xFFFF, g_GlowMaterial);
    }

    F5_PTR_SET(fx->crmA, F5Ptr32, NULL);
    F5_PTR_SET(fx->crmB, F5Ptr32, NULL);
    for (i = 0; i < 2; i++) {
        F5_PTR_SET(fx->engVerts[i], Vtx8, heap_alloc(0x80, 0));
        sprintf(nameBuf, "eng_%c", i + 'a');
        F5_PTR_SET(fx->engMesh[i], F5Ptr32, hob_inst_find_tag_by_name(inst, nameBuf));
        if (F5_PTR_GET(fx->engMesh[i], F5Ptr32) != NULL) {
            F5_PTR_LOAD(F5_PTR_GET(fx->engMesh[i], F5Ptr32), MeshObj)->flags &= ~8;
            c_memcpy(F5_PTR_GET(fx->engVerts[i], Vtx8), F5_PTR_GET(F5_PTR_LOAD(F5_PTR_GET(fx->engMesh[i], F5Ptr32), MeshObj)->verts, Vtx8), 0x80);
        }
        fx->engState[i] = 0;
    }

    switch (fx->kind) {
    case GLOWCRAFT_AWING:
        fx->minSpeed = 3.0f;
        fx->maxSpeed = 5.625f;
        break;
    case GLOWCRAFT_VWING:
        fx->minSpeed = 3.0f;
        fx->maxSpeed = 4.5f;
        break;
    case GLOWCRAFT_XWING:
        fx->minSpeed = 1.875f;
        fx->maxSpeed = 3.75f;
        break;
    case GLOWCRAFT_YWING:
        fx->minSpeed = 2.25f;
        fx->maxSpeed = 3.375f;
        break;
    case GLOWCRAFT_SNOWSPEEDER:
        fx->minSpeed = 2.625f;
        fx->maxSpeed = 3.5625f;
        break;
    case GLOWCRAFT_FALCON:
        fx->minSpeed = 2.25f;
        fx->maxSpeed = 5.625f;
        break;
    case GLOWCRAFT_TIE_INTER:
        fx->minSpeed = 2.625f;
        fx->maxSpeed = 4.5f;
        break;
    case GLOWCRAFT_KOELSCH:
        F5_PTR_SET(fx->crmA, F5Ptr32, hob_inst_find_tag_by_name(inst, "crm_a"));
        if (F5_PTR_GET(fx->crmA, F5Ptr32) != NULL) {
            F5_PTR_LOAD(F5_PTR_GET(fx->crmA, F5Ptr32), MeshObj)->flags &= ~8;
        }
        F5_PTR_SET(fx->crmB, F5Ptr32, hob_inst_find_tag_by_name(inst, "crm_b"));
        if (F5_PTR_GET(fx->crmB, F5Ptr32) != NULL) {
            F5_PTR_LOAD(F5_PTR_GET(fx->crmB, F5Ptr32), MeshObj)->flags &= ~8;
        }
        /* fallthrough */
    case GLOWCRAFT_T16:
        fx->minSpeed = 2.25f;
        fx->maxSpeed = 6.0f;
        if (((u32)fx << 1) & 1U) {
            fx->objId = i;
        }
        break;
    }
}

void Glow_Draw(CraftFx *glow, Vec3f *camPos, f32 speed) {
    Vec3f pt;
    f32 t;
    u16 amp;

    t = ((f64)speed + 0.5 - (f64)glow->minSpeed) / (f64)(glow->maxSpeed - glow->minSpeed);
    if (t < 0.0f) {
        t = 0.0f;
    }
    amp = (u16)(t * 1024.0f + 1.0f);

    if (F5_PTR_GET(glow->wnd, F5Ptr32) != NULL) {
        Glow_MapCanopy(F5_PTR_LOAD(F5_PTR_GET(glow->wnd, F5Ptr32), MeshObj), F5_PTR_GET(glow->inst, ModelInst)->local, camPos);
    }

    if (F5_PTR_GET(glow->crmA, F5Ptr32) != NULL) {
        if (g_FrontendActive != 0) {
            pt.x = camPos->x - F5_PTR_GET(glow->inst, ModelInst)->local[9];
            pt.y = camPos->y - F5_PTR_GET(glow->inst, ModelInst)->local[10];
            pt.z = camPos->z - F5_PTR_GET(glow->inst, ModelInst)->local[11];
            pt.x = F5_PTR_GET(glow->inst, ModelInst)->local[9] + pt.x * 0.7f;
            pt.y = F5_PTR_GET(glow->inst, ModelInst)->local[10] + pt.y * 0.7f;
            pt.z = F5_PTR_GET(glow->inst, ModelInst)->local[11] + pt.z * 0.7f;
        } else {
            pt = *camPos;
        }
        Glow_MapChrome(F5_PTR_LOAD(F5_PTR_GET(glow->crmA, F5Ptr32), MeshObj), F5_PTR_GET(glow->inst, ModelInst)->local, &pt);
        if (F5_PTR_GET(glow->crmB, F5Ptr32) != NULL) {
            Glow_MapChrome(F5_PTR_LOAD(F5_PTR_GET(glow->crmB, F5Ptr32), MeshObj), F5_PTR_GET(glow->inst, ModelInst)->local, &pt);
        }
    }

    if (g_RenderFrameCount & 1) {
        if (F5_PTR_GET(glow->engMesh[0], F5Ptr32) != NULL) {
            s32 mod = amp;
            Vtx8 *base = F5_PTR_GET(glow->engVerts[0], Vtx8);
            Vtx8 *src = base;
            u16 z = base->z;
            Vtx8 *dst = F5_PTR_GET(F5_PTR_LOAD(F5_PTR_GET(glow->engMesh[0], F5Ptr32), MeshObj)->verts, Vtx8);

            do {
                src++;
                dst->z = z - (Rand_Next() % mod);
                z = src->z;
                dst++;
            } while (src->z - base->z < 16);
        }
    } else {
        if (F5_PTR_GET(glow->engMesh[1], F5Ptr32) != NULL) {
            s32 mod = amp;
            Vtx8 *base = F5_PTR_GET(glow->engVerts[1], Vtx8);
            Vtx8 *src = base;
            u16 z = base->z;
            Vtx8 *dst = F5_PTR_GET(F5_PTR_LOAD(F5_PTR_GET(glow->engMesh[1], F5Ptr32), MeshObj)->verts, Vtx8);

            do {
                src++;
                dst->z = z - (Rand_Next() % mod);
                z = src->z;
                dst++;
            } while (src->z - base->z < 16);
        }
    }
}

s32 Glow_Handler(GameObj *obj, u16 msg, u16 *param) {
    CraftFx *data = F5_PTR_GET(obj->data, CraftFx);
    ModelInst *ent;

    switch (msg) {
        case MSG_CREATE:
            data->objId = *param;
            ent = F5_PTR_GET(Obj_Get(data->objId)->inst, ModelInst);
            if (ent == NULL) {
                actor_destroy(obj->id);
                return 1;
            }
            craft_thruster_fx_create(ent, data, data->objId);
            F5_PTR_SET(ent->lodDist, void, &k_glow_lod_dists);
            actor_list_add(g_ObjListDrawOnly[0], obj);
            break;
        case MSG_DESTROY: {
            s32 i;
            for (i = 0; i < 2; i++) {
                heap_free(F5_PTR_GET(data->engVerts[i], Vtx8));
            }
            break;
        }
        case MSG_DRAW:
            ent = F5_PTR_GET(Obj_Get(data->objId)->inst, ModelInst);
            if (ent != NULL) {
                ObjFrame *phys = Obj_GetFrame(data->objId);
                Vec3f pos;
                f32 speed = sqrtf(phys->vel.x * phys->vel.x + phys->vel.y * phys->vel.y + phys->vel.z * phys->vel.z);
                pos.x = F5_PTR_GET(g_ViewCamera, ViewCamera)->pos.x;
                pos.y = F5_PTR_GET(g_ViewCamera, ViewCamera)->pos.y;
                pos.z = F5_PTR_GET(g_ViewCamera, ViewCamera)->pos.z;
                Glow_Draw(data, &pos, speed);
            }
            break;
    }
    return 1;
}

u16 Glow_LoadTexture(const char *path) {
    HalMaterialDesc matDesc;
    s32 sz;
    s32 handle;
    GlowTexFile *buf;
    void *texData;

    sz = drive_entry_stored_size(g_data_drive, path);
    buf = (GlowTexFile *)heap_alloc(sz, 0);
    handle = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, path, 0);
    drive_ring_post_read(g_GameThreadId, 0, handle, 0, sz, buf);
    gsys_UnloadResource(g_GameThreadId, handle);
    texData = buf->texHdr;
    tex_hdr_relocate(texData, texData);
    matDesc.flags = 1;
    matDesc.extraFlags = 0;
    matDesc.active = 1;
    matDesc.scaleU = 0.2f;
    matDesc.scaleV = 1.0f;
    buf->texFlags |= 0x300;
    g_GlowMaterial = hal_MaterialCreateAuto(&matDesc, texData, 1);
    heap_free(buf);
    return g_GlowMaterial;
}

CraftFx *Glow_Create(ModelInst *inst) {
    CraftFx *fx;

    fx = (CraftFx *)heap_alloc(0x34, 0);
    if (fx != NULL) {
        craft_thruster_fx_create(inst, fx, 0xFFFF);
    }
    return fx;
}

void Glow_Flicker(Vtx8 *dstVerts, Vtx8 *srcVerts, u16 amp) {
    s32 mod = amp;
    Vtx8 *src = srcVerts;
    Vtx8 *dst = dstVerts;
    u16 cur = src->z;

    do {
        src++;
        dst->z = cur - (Rand_Next() % mod);
        cur = src->z;
        dst++;
    } while ((src->z - srcVerts->z) < 0x10);
}

void Glow_Free(CraftFx *fx) {
    s32 i;

    for (i = 0; i < 2; i++) {
        heap_free(F5_PTR_GET(fx->engVerts[i], Vtx8));
    }
}

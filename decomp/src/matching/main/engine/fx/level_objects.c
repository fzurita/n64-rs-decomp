/* Merged Pure-C TU: main/engine/fx/level_objects (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    u16 prev;
    u16 next;
    s16 unk4;
    s16 cell;
    s32 obj;
} NodeC;
typedef struct {
    s32 unk0;
    f32 originX;
    f32 originZ;
    u8 padC[8];
    s32 width;
    s32 height;
    u16 *cells;
} GridState;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    u16 baseType;
    u8 unk_02[2];
    u16 id;
    u16 objId;
    u32 unk_08;
    char *name;
    Vec3 pos;
} ActorRec;
typedef struct {
    ActorRec rec;
    Vec3 euler;
    Vec3 scale;
    u16 zones[12];
    u32 flags;
    u32 unk_50;
    u32 stateFlags;
    u32 unk_58;
    char *model;
} ObjectActor;
typedef struct {
    ActorRec rec;
    u32 numKeys;
    void *data20;
    u32 unk_24;
    u32 count28;
    void *data2c;
} PathRec;
typedef struct {
    ActorRec rec;
    u8 unk_1c[0xC];
    Vec3 size;
    u32 flags;
} AreaRec;
typedef struct {
    ActorRec rec;
    f32 radius;
    u32 flags;
} ZoneRec;
typedef union {
    struct {
        s32 kind;
        u32 index;
    } file;
    struct {
        ActorRec *actor;
        char *name;
    } mem;
} NameEntry;
typedef struct {
    u32 numActors;
    ObjectActor **actors;
    u32 unk_08[2];
    u32 numPoints;
    ActorRec **points;
    u32 numPaths;
    PathRec **paths;
    u32 unk_20[4];
    u32 numAreas;
    AreaRec **areas;
    u32 numZones;
    ZoneRec **zones;
    u32 unk_40;
    NameEntry **names;
} LevelFile;
typedef struct {
    u8 unk_00[0x20];
    f32 boxMinX;
    f32 boxMaxX;
    f32 unk_28;
    f32 boxMinZ;
    f32 boxMaxZ;
} WorldHmap;
typedef struct {
    u8 unk_00[0x23];
    u8 unk_23;
} GameCfg;
typedef struct {
    LevelFile *actors;
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;
    s32 w;
    s32 h;
    u16 *grid;
} TrigGrid;
typedef struct {
    u8 unk_00[0x44];
    f32 sphereScale;
} ModelDef;
typedef struct {
    ModelDef *def;
} ModelInst;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f_u2;
typedef struct {
    u16 type;
    u8 pad2[0xE];
    Vec3f_u2 pos;
} TriggerDef;
typedef struct {
    u16 prev;
    u16 next;
    u16 kind;
    u16 pad6;
    TriggerDef *def;
} NodeC_u2;
typedef struct {
    u32 pad0;
    f32 originX;
    f32 originZ;
    u8 padC[8];
    s32 width;
    s32 height;
    u16 *cells;
} GridState_u2;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f_u3;
typedef struct {
    u8 pad0[0x44];
    f32 f44;
} ModelDef_u3;
typedef struct {
    ModelDef_u3 *def;
    u8 pad4[4];
    u16 flags;
    u8 padA[0x1E];
    u8 mtx[0x30];
} ModelInst_u3;
typedef struct {
    u8 pad0[0x10];
    Vec3f_u3 pos;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 sx;
    f32 sy;
    f32 sz;
    u8 pad34[0x28];
    char *modelName;
} ActorInit;
typedef struct {
    ModelInst_u3 *inst;
    ActorInit *init;
    Vec3f_u3 pos;
    u8 pad14[0x24];
    s32 missCount;
    f32 cullRadius;
    u8 anim[0x10];
} NonDestVars;
typedef struct {
    u8 pad0[4];
    NonDestVars *vars;
    void *frame;
    ModelInst_u3 *inst;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct { s32 id; u8 *name; } Entry_8003ef00;
typedef struct { u8 pad[0x44]; Entry_8003ef00 **buckets; } World_8003ef00;
typedef struct {
    void *val;
    u8 *name;
} HashEntry;
typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
} EntryVal;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} OutInfo;

extern u16 D_80127b90;
extern u8 D_80121709;
extern u8 D_8012170a;
extern GameCfg D_80121710;
extern s32 D_80121740;
extern u8 D_80121770;
extern WorldHmap D_80127990;
extern u8 D_80127b80[];
extern s32 D_801281a4;
extern s32 D_801288b4;
extern s32 D_800fe60c;
extern s32 D_801281c8;
extern u16 D_8012a144[1];

extern void *gsys_malloc(u32 size, s32 flags);
extern f32 float_fmod_wrap(f32 x, f32 y);
extern s32 sprintf(char *buf, const char *fmt, ...);
extern void L3d_MarkTiles8000(f32 x0, f32 x1, f32 z0, f32 z1);
extern void L3d_MarkTiles4000(f32 x0, f32 x1, f32 z0, f32 z1);
extern void hob_model_load(const char *path, void *tint, s32 a2, s32 a3);
extern LevelFile *asset_load_file(const char *path);
extern void Actor_LoadModels(void);
extern s32 Actor_GetStageCount(void *actor, s32 diff);
extern void L3d_LinkZones(ZoneRec **zones, u32 count);
extern char *Frontend_GetTurretModelName(u8 type);
extern s32 level_obj_check_spawn_cond(TriggerDef *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void actor_list_add(u16, GameObj *);
extern void actor_destroy(u16);
extern s32 Model_Draw(s32, ModelInst_u3 *, Vec3f_u3 *, f32);
extern void *Player_GetFrame(s32);
extern void Sfx_AttachCraftGlows(void *, ModelInst_u3 *);
extern void model_flares_submit(void *, ModelInst_u3 *, void *);
extern void Sfx_FreeGlows(void *, ModelInst_u3 *);
extern void Sfx_AnimateGlows(void *, ModelInst_u3 *, f32);
extern u8 Cutscene_SpawnTurretActor(char *, char *, Vec3f_u3 *, s32);
extern void *Cutscene_NoOp(void);
extern s32 heap_free();
s32 Actor_FindIn(World_8003ef00 *arg0, u8 *arg1);
s32 L3d_InRange2D(void *arg0, void *arg1);

void Map_AllocNode(s32 arg0, Vec3f *arg1) {
    extern NodeC *D_80127b9c;
    extern GridState D_801281a8;

    s32 gx = (s32)((arg1->x - D_801281a8.originX) * 0.25f);
    s32 gz;
    s32 cell;
    u16 id;

    if (gx < 0) {
        gx = 0;
    } else if (gx >= D_801281a8.width) {
        gx = D_801281a8.width - 1;
    }
    gz = (s32)((arg1->z - D_801281a8.originZ) * 0.25f);
    if (gz < 0) {
        gz = 0;
    } else if (gz >= D_801281a8.height) {
        gz = D_801281a8.height - 1;
    }
    id = D_80127b90;
    cell = gx + gz * D_801281a8.width;
    if (id != 0xFFFF) {
        NodeC *node = &D_80127b9c[id];
        D_80127b90 = node->next;
        if (D_80127b90 != 0xFFFF) {
            D_80127b9c[D_80127b90].prev = 0xFFFF;
        }
        node->next = D_801281a8.cells[cell];
        if (node->next != 0xFFFF) {
            D_80127b9c[node->next].prev = id;
        }
        node->prev = 0xFFFF;
        node->cell = cell;
        node->unk4 = 3;
        node->obj = arg0;
        D_801281a8.cells[cell] = id;
    }
}

#define NULL ((void *)0)
void *level_objects_load(const char *level) {
    extern void **D_801281a0;
    extern TrigGrid D_801281a8;
    extern ModelInst *hob_inst_create(const char *name);
    extern void hob_inst_destroy(ModelInst *inst);
    extern void Actor_Spawn(void *actor);

    char path[40];
    Vec3 minB;
    Vec3 maxB;
    LevelFile *f;
    s32 i;

    sprintf(path, "%s/dat", level);
    f = asset_load_file(path);

    minB.x = D_80127990.boxMinX;
    minB.z = D_80127990.boxMinZ;
    maxB.x = D_80127990.boxMaxX;
    maxB.z = D_80127990.boxMaxZ;
    minB.y = maxB.y = 0.0f;

    if (f->numActors != 0) {
        ObjectActor **table = (ObjectActor **)((u32)f + (u32)f->actors);
        f->actors = table;
        for (i = 0; (u32)i < f->numActors; i++) {
            ObjectActor *a = (ObjectActor *)((u32)table + (u32)table[i]);
            table[i] = a;
            if (a->rec.name != NULL) {
                a->rec.name = (char *)((u32)a + (u32)a->rec.name);
                a->zones[0] = 0xFFFF;
                a->rec.objId = 0xFFFF;
                a->stateFlags = 0x80000000;
            }
            if ((a->flags & 2) == 0 && a->model != NULL) {
                a->model = (char *)((u32)a + (u32)a->model);
            }
            if (D_80121709 != 0) {
                switch (a->rec.baseType) {
                case 0:
                case 13:
                case 20:
                case 33:
                case 40:
                case 42:
                case 43:
                case 46:
                case 51:
                case 65:
                case 66:
                case 68:
                case 74:
                case 75:
                    break;
                case 50:
                    if (D_80121770 != 0) {
                        a->rec.baseType = 0xFFFF;
                    }
                    break;
                default:
                    a->rec.baseType = 0xFFFF;
                    break;
                }
            } else if (D_80121740 == 3) {
                if (D_80121710.unk_23 == 0 && a->rec.baseType == 0xC) {
                    a->rec.baseType = 0x13;
                }
            }
            if (a->rec.pos.x < minB.x) {
                minB.x = a->rec.pos.x;
            } else if (a->rec.pos.x > maxB.x) {
                maxB.x = a->rec.pos.x;
            }
            if (a->rec.pos.y < minB.y) {
                minB.y = a->rec.pos.y;
            } else if (a->rec.pos.y > maxB.y) {
                maxB.y = a->rec.pos.y;
            }
            if (a->rec.pos.z < minB.z) {
                minB.z = a->rec.pos.z;
            } else if (a->rec.pos.z > maxB.z) {
                maxB.z = a->rec.pos.z;
            }
        }
    } else {
        f->actors = NULL;
    }

    if (f->numPoints != 0) {
        ActorRec **table = (ActorRec **)((u32)f + (u32)f->points);
        f->points = table;
        for (i = 0; (u32)i < f->numPoints; i++) {
            ActorRec *a = (ActorRec *)((u32)table + (u32)table[i]);
            table[i] = a;
            if (a->name != NULL) {
                a->name = (char *)((u32)a + (u32)a->name);
            }
            if (a->pos.x < minB.x) {
                minB.x = a->pos.x;
            } else if (a->pos.x > maxB.x) {
                maxB.x = a->pos.x;
            }
            if (a->pos.y < minB.y) {
                minB.y = a->pos.y;
            } else if (a->pos.y > maxB.y) {
                maxB.y = a->pos.y;
            }
            if (a->pos.z < minB.z) {
                minB.z = a->pos.z;
            } else if (a->pos.z > maxB.z) {
                maxB.z = a->pos.z;
            }
        }
    } else {
        f->points = NULL;
    }

    if (f->numPaths != 0) {
        PathRec **table = (PathRec **)((u32)f + (u32)f->paths);
        f->paths = table;
        for (i = 0; (u32)i < f->numPaths; i++) {
            PathRec *a = (PathRec *)((u32)table + (u32)table[i]);
            table[i] = a;
            if (a->rec.name != NULL) {
                a->rec.name = (char *)((u32)a + (u32)a->rec.name);
            }
            if (a->data20 != NULL) {
                a->data20 = (void *)((u32)a + (u32)a->data20);
            }
            if (a->count28 != 0) {
                a->data2c = (void *)((u32)a + (u32)a->data2c);
            }
        }
    } else {
        f->paths = NULL;
    }

    if (f->numAreas != 0) {
        AreaRec **table = (AreaRec **)((u32)f + (u32)f->areas);
        f->areas = table;
        for (i = 0; (u32)i < f->numAreas; i++) {
            AreaRec *a = (AreaRec *)((u32)table + (u32)table[i]);
            table[i] = a;
            if (a->rec.name != NULL) {
                a->rec.name = (char *)((u32)a + (u32)a->rec.name);
                a->rec.objId = 0xFFFF;
            }
            switch (a->rec.baseType) {
            case 4:
                L3d_MarkTiles4000(a->rec.pos.x, a->rec.pos.x + a->size.x, a->rec.pos.z, a->rec.pos.z + a->size.z);
                break;
            case 5:
                L3d_MarkTiles8000(a->rec.pos.x, a->rec.pos.x + a->size.x, a->rec.pos.z, a->rec.pos.z + a->size.z);
                break;
            }
        }
    } else {
        f->areas = NULL;
    }

    if (f->numZones != 0) {
        ZoneRec **table = (ZoneRec **)((u32)f + (u32)f->zones);
        f->zones = table;
        for (i = 0; (u32)i < f->numZones; i++) {
            ZoneRec *a = (ZoneRec *)((u32)table + (u32)table[i]);
            table[i] = a;
            if (a->rec.name != NULL) {
                a->rec.name = (char *)((u32)a + (u32)a->rec.name);
                a->rec.objId = 0xFFFF;
            }
        }
    } else {
        f->zones = NULL;
    }

    if (f->names != NULL) {
        f->names = (NameEntry **)((u32)f->names + (u32)f);
        for (i = 0; i < 256; i++) {
            if (f->names[i] != NULL) {
                NameEntry *e = (NameEntry *)((u32)f->names[i] + (u32)f->names);
                f->names[i] = e;
                while (e->file.kind != -1) {
                    switch (e->file.kind) {
                    case 0:
                        e->mem.actor = (ActorRec *)f->actors[e->file.index];
                        e->mem.name = e->mem.actor->name;
                        break;
                    case 2:
                        e->mem.actor = f->points[e->file.index];
                        e->mem.name = e->mem.actor->name;
                        break;
                    case 3:
                        e->mem.actor = (ActorRec *)f->paths[e->file.index];
                        e->mem.name = e->mem.actor->name;
                        break;
                    case 6:
                        e->mem.actor = (ActorRec *)f->areas[e->file.index];
                        e->mem.name = e->mem.actor->name;
                        break;
                    case 7:
                        e->mem.actor = (ActorRec *)f->zones[e->file.index];
                        e->mem.name = e->mem.actor->name;
                        break;
                    default:
                        e->mem.actor = NULL;
                        e->mem.name = NULL;
                        break;
                    }
                    e++;
                }
            }
        }
    }

    if (D_8012170a == 1) {
        return f;
    }

    D_801281a8.actors = f;

    minB.x = (minB.x < 0.0f) ? (minB.x - 4.0f) - float_fmod_wrap(minB.x, 4.0f) : minB.x - float_fmod_wrap(minB.x, 4.0f);
    minB.z = (minB.z < 0.0f) ? (minB.z - 4.0f) - float_fmod_wrap(minB.z, 4.0f) : minB.z - float_fmod_wrap(minB.z, 4.0f);
    maxB.x = (maxB.x < 0.0f) ? maxB.x - float_fmod_wrap(maxB.x, 4.0f) : (maxB.x + 4.0f) - float_fmod_wrap(maxB.x, 4.0f);
    maxB.z = (maxB.z < 0.0f) ? maxB.z - float_fmod_wrap(maxB.z, 4.0f) : (maxB.z + 4.0f) - float_fmod_wrap(maxB.z, 4.0f);

    D_801281a8.w = (s32)((maxB.x - minB.x) / 4.0f);
    if (D_801281a8.w <= 0) {
        D_801281a8.w = 1;
    }
    D_801281a8.h = (s32)((maxB.z - minB.z) / 4.0f);
    if (D_801281a8.h <= 0) {
        D_801281a8.h = 1;
    }
    D_801281a8.minX = minB.x;
    D_801281a8.minZ = minB.z;
    D_801281a8.maxX = maxB.x;
    D_801281a8.maxZ = maxB.z;

    if (D_80121709 == 0) {
        L3d_LinkZones(f->zones, f->numZones);
    }
    Actor_LoadModels();

    if (D_80121709 != 0) {
        for (i = 0; (u32)i < D_801281a8.actors->numActors; i++) {
            ObjectActor *a = D_801281a8.actors->actors[i];
            u16 type = a->rec.baseType;
            if (type != 0xFFFF && type != 20 && type != 50 && type != 74) {
                if (a->model == NULL) {
                    a->model = Frontend_GetTurretModelName((u8)type);
                }
                a->rec.baseType = 0;
            }
        }
    }

    D_801281a8.grid = (u16 *)gsys_malloc((u32)(D_801281a8.w * D_801281a8.h) * 2, 0);
    for (i = 0; i < D_801281a8.w * D_801281a8.h; i++) {
        D_801281a8.grid[i] = 0xFFFF;
    }

    D_801281a4 = 0;
    for (i = 0; (u32)i < f->numActors; i++) {
        if ((f->actors[i]->flags & 4) == 0) {
            s32 kind = (D_80121709 == 0) ? Actor_GetStageCount(f->actors[i], D_801288b4) : 1;
            if (kind == 1) {
                Map_AllocNode(f->actors[i], &f->actors[i]->rec.pos);
            } else if (kind == 2) {
                D_801281a4++;
            }
        }
    }

    if (D_801281a4 != 0) {
        s32 n;
        D_801281a0 = (void **)gsys_malloc((u32)D_801281a4 * 4, 0);
        n = 0;
        for (i = 0; (u32)i < f->numActors; i++) {
            if ((f->actors[i]->flags & 4) == 0) {
                if (Actor_GetStageCount(f->actors[i], D_801288b4) == 2) {
                    D_801281a0[n++] = f->actors[i];
                }
            }
        }
    } else {
        D_801281a0 = NULL;
    }

    if (D_80121709 == 0) {
        for (i = 0; (u32)i < f->numZones; i++) {
            if ((f->zones[i]->flags & 4) == 0) {
                Map_AllocNode(f->zones[i], &f->zones[i]->rec.pos);
            }
        }
        for (i = 0; (u32)i < f->numAreas; i++) {
            if (f->areas[i]->flags & 0x80) {
                Actor_Spawn(f->areas[i]);
            }
        }
    }

    sprintf(path, "%s/opkg", level);
    hob_model_load(path, D_80127b80, 1, 0);
    if (D_80121710.unk_23 != 0) {
        sprintf(path, "%s/opkg2", level);
        hob_model_load(path, D_80127b80, 1, 0);
    }

    if (D_80121740 == 10) {
        ModelInst *inst = hob_inst_create("b_tsp_hi");
        if (inst != NULL) {
            inst->def->sphereScale *= 1.5f;
            hob_inst_destroy(inst);
        }
    }

    return NULL;
}

void L3d_UpdateTriggersAt(Vec3f_u2 *arg0) {
    extern u16 Actor_Spawn(TriggerDef *);
    extern NodeC_u2 *D_80127b9c;
    extern TriggerDef **D_801281a0;
    extern GridState_u2 D_801281a8;

    f32 gx;
    f32 gz;
    f32 r = 10.0f;
    s32 minX;
    s32 maxX;
    s32 maxZ;
    s32 x;
    s32 z;
    s32 i;

    gx = (arg0->x - D_801281a8.originX) * 0.25f;
    gz = (arg0->z - D_801281a8.originZ) * 0.25f;

    minX = (s32)(gx - r);
    if (minX < 0) {
        minX = 0;
    } else if (minX >= D_801281a8.width) {
        minX = D_801281a8.width - 1;
    }

    z = (s32)(gz - r);
    if (z < 0) {
        z = 0;
    } else if (z >= D_801281a8.height) {
        z = D_801281a8.height - 1;
    }

    maxX = (s32)(gx + r);
    if (maxX < 0) {
        maxX = 0;
    } else if (maxX >= D_801281a8.width) {
        maxX = D_801281a8.width - 1;
    }

    maxZ = (s32)(gz + r);
    if (maxZ < 0) {
        maxZ = 0;
    } else if (maxZ >= D_801281a8.height) {
        maxZ = D_801281a8.height - 1;
    }

    for (; z < maxZ; z++) {
        s32 cell;
        x = minX;
        cell = x + z * D_801281a8.width;
        for (; x < maxX; x++, cell++) {
            u16 idx = D_801281a8.cells[(u16)cell];
            while (idx != 0xFFFF) {
                TriggerDef *def = D_80127b9c[idx].def;
                s32 type = def->type;
                u8 fire;

                if (D_80121709 == 0) {
                    fire = 0;
                    if (D_80127b9c[idx].kind == 3 && L3d_InRange2D(arg0, &def->pos) != 0) {
                        fire = level_obj_check_spawn_cond(D_80127b9c[idx].def) != 0;
                    }
                } else {
                    fire = 0;
                    if (D_80127b9c[idx].kind == 3) {
                        fire = L3d_InRange2D(arg0, &def->pos) != 0;
                    }
                }

                if (fire) {
                    u16 next = D_80127b9c[idx].next;
                    u16 prev = D_80127b9c[idx].prev;

                    if (next != 0xFFFF) {
                        D_80127b9c[next].prev = prev;
                    }
                    if (prev != 0xFFFF) {
                        D_80127b9c[prev].next = next;
                    } else {
                        D_801281a8.cells[(u16)cell] = next;
                    }

                    if (type != 0xFFFF) {
                        Actor_Spawn(D_80127b9c[idx].def);
                    }

                    D_80127b9c[idx].next = D_80127b90;
                    if (D_80127b90 != 0xFFFF) {
                        D_80127b9c[D_80127b90].prev = idx;
                    }
                    D_80127b90 = idx;
                    D_80127b9c[idx].prev = 0xFFFF;
                    idx = next;
                } else {
                    idx = D_80127b9c[idx].next;
                }
            }
        }
    }

    for (i = 0; i < D_801281a4; i++) {
        if (D_801281a0[i] != NULL && level_obj_check_spawn_cond(D_801281a0[i]) != 0) {
            Actor_Spawn(D_801281a0[i]);
            D_801281a0[i] = NULL;
        }
    }
}

s32 NonDestructible_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    extern ModelInst_u3 *hob_inst_create(char *);
    extern void hob_inst_destroy(ModelInst_u3 *);

    char nameBuf[16];
    NonDestVars *vars = arg0->vars;

    switch (arg1) {
    case 1: {
        ActorInit *init = (ActorInit *)arg2;
        char *name = init->modelName;
        f32 maxScale;

        if (D_80121709 == 1 && Cutscene_SpawnTurretActor(name, nameBuf, &init->pos, 0)) {
            name = nameBuf;
        }
        vars->inst = hob_inst_create(name);
        if (vars->inst == NULL) {
            actor_destroy(arg0->id);
            return 0;
        }
        vars->inst->flags |= 0x20;
        vars->pos.x = init->pos.x;
        vars->pos.y = init->pos.y;
        vars->pos.z = init->pos.z;
        sincos_rotate_buffer_apply(vars->inst->mtx, init->rx);
        rot_matrix_angle_neg_call(vars->inst->mtx, init->ry);
        rot_matrix_angle_fill(vars->inst->mtx, init->rz);
        matrix_scale_mul(vars->inst->mtx, init->sx, init->sy, init->sz);
        vec3_add_inplace(vars->inst->mtx, vars->pos.x, vars->pos.y, vars->pos.z);
        arg0->frame = &vars->pos;
        arg0->inst = vars->inst;
        actor_list_add(D_8012a144[0], arg0);
        vars->missCount = 0;
        vars->init = init;

        if (init->sy > init->sx) {
            if (init->sy > init->sz) {
                vars->inst->flags |= 0x400;
                maxScale = vars->init->sy;
            } else {
                vars->inst->flags |= 0x800;
                maxScale = vars->init->sz;
            }
        } else if (init->sx < init->sz) {
            vars->inst->flags |= 0x800;
            maxScale = vars->init->sz;
        } else {
            maxScale = init->sx;
        }
        vars->cullRadius = vars->inst->def->f44 * maxScale;
        Sfx_AttachCraftGlows(vars->anim, vars->inst);
        return 1;
    }
    case 2:
        if (vars->inst != NULL) {
            Map_AllocNode(vars->init, &vars->init->pos);
            Sfx_FreeGlows(vars->anim, vars->inst);
            hob_inst_destroy(vars->inst);
        }
        arg0->id = 0xFFFF;
        return 1;
    case 3: {
        void *ref;
        Vec3f_u3 *pos = &vars->pos;
        if (D_80121709 == 0) {
            if (!(D_800fe60c & 8)) {
                ref = Player_GetFrame(0);
            } else {
                ref = &D_801281c8;
            }
        } else {
            ref = Cutscene_NoOp();
        }
        if (L3d_InRange2D(ref, pos) != 0) {
            vars->missCount = 0;
        } else {
            vars->missCount++;
            if (vars->missCount >= 21) {
                actor_destroy(arg0->id);
                return 1;
            }
        }
        if (vars->anim[0] != 0xFF) {
            Sfx_AnimateGlows(vars->anim, vars->inst, *(f32 *)arg2);
        }
        return 1;
    }
    case 5:
        if (*(u16 *)arg2 != 0xFFFF) {
            *(u16 *)arg2 = 0xFFFF;
        }
        return 1;
    case 4:
        if (Model_Draw(*(s32 *)arg2, vars->inst, &vars->pos, vars->cullRadius) != 0 && vars->anim[0] != 0xFF) {
            model_flares_submit(vars->anim, vars->inst, arg2);
        }
        return 1;
    }
    return 1;
}

void level_objects_unload(void) {
    extern s32 D_801281a0;
    extern s32 D_801281a8;

    heap_free(D_801281a0);
    D_801281a0 = 0;
    heap_free((*(s32 *)(&D_801281a8)));
    heap_free((*(s32 *)((s8 *)(&D_801281a8) + (0x1C))));
}

void Actor_Find(s32 arg0) {
    extern s32 D_801281a8;

    Actor_FindIn(D_801281a8, arg0);
}

s32 Actor_FindIn(World_8003ef00 *arg0, u8 *arg1) {
    u8 *p;
    u16 h = 0xFFFF;
    Entry_8003ef00 *e;

    for (p = arg1; *p != 0; p++) {
        h = h * 33 + *p;
    }
    e = arg0->buckets[h & 0xFF];
    if (e == NULL) {
        return 0;
    }
    while (e->id != -1) {
        u8 *b = e->name;
        p = arg1;
        while (*p == *b) {
            if (*p == 0) {
                break;
            }
            p++;
            b++;
        }
        if (*p == 0 && *b == 0) {
            return e->id;
        }
        e++;
    }
    return 0;
}

void *level_spline_find_by_name(void *arg0, OutInfo *arg1, u8 *arg2) {
    u8 *s;
    u16 hash = 0xFFFF;
    HashEntry *ent;
    EntryVal *res;

    for (s = arg2; *s != 0; s++) {
        hash = hash * 33 + *s;
    }
    ent = (*(HashEntry ***)((u8 *)arg0 + 0x44))[hash & 0xFF];
    if (ent == NULL) {
        res = NULL;
    } else {
        while (ent->val != (void *)-1) {
            u8 *p2 = ent->name;
            s = arg2;
            while (*s == *p2 && *s != 0) {
                s++;
                p2++;
            }
            if (*s == 0 && *p2 == 0) {
                res = (EntryVal *)ent->val;
                goto found;
            }
            ent++;
        }
        res = NULL;
    }
found:
    if (res != NULL && arg1 != NULL) {
        arg1->unk0 = res->unk1C;
        arg1->unk4 = res->unk20;
        arg1->unk8 = res->unk20 + res->unk1C * 0xC;
    }
    return res;
}

s32 level_obj_in_despawn_range(s32 arg0) {
    void *var_a0;
    if (D_80121709 == 0) {
        if (!(D_800fe60c & 8)) {
            var_a0 = Player_GetFrame(0);
        } else {
            var_a0 = &D_801281c8;
        }
    } else {
        var_a0 = Cutscene_NoOp();
    }
    return L3d_InRange2D(var_a0, arg0);
}

s32 L3d_InRange2D(void *arg0, void *arg1) {
    f32 temp_f2 = ((*(f32 *)(arg0)) - (*(f32 *)(arg1))) * 0.25f;
    f32 temp_f0 = ((*(f32 *)((s8 *)(arg0) + 8)) - (*(f32 *)((s8 *)(arg1) + 8))) * 0.25f;
    if (((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) > 144.0f) {
        return 0;
    }
    if (D_80121740 == 0xA) {
        if ((*(f32 *)((s8 *)(arg1) + 4)) > 55.0f) {
            return 0;
        }
    }
    return 1;
}

void L3d_UpdateTriggers(void) {
    void *var_v0;
    if (!(D_800fe60c & 8)) {
        var_v0 = Player_GetFrame(0);
    } else {
        var_v0 = &D_801281c8;
    }
    L3d_UpdateTriggersAt(var_v0);
}

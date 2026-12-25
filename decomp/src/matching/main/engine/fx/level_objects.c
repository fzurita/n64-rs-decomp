/* Merged Pure-C TU: main/engine/fx/level_objects (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    u16 prev;
    u16 next;
    s16 kind;
    s16 cell;
    s32 obj;
} NodeC;
typedef struct {
    s32 actors;
    f32 originX;
    f32 originZ;
    u8 padC[8];
    s32 width;
    s32 height;
    u16 *cells;
} GridState;
typedef struct {
    u16 baseType;
    u8 noHealthPad[2];
    u16 id;
    u16 objId;
    u32 pad08;
    char *name;
    Vec3f pos;
} ActorRec;
typedef struct {
    ActorRec rec;
    Vec3f euler;
    Vec3f scale;
    u16 zones[12];
    u32 flags;
    u32 pad50;
    u32 stateFlags;
    u32 pad58;
    char *model;
} ObjectActor;
typedef struct {
    ActorRec rec;
    u32 numKeys;
    void *data20;
    u32 pad24;
    u32 count28;
    void *data2c;
} PathRec;
typedef struct {
    ActorRec rec;
    u8 pad1C[0xC];
    Vec3f size;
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
    u32 pad08[2];
    u32 numPoints;
    ActorRec **points;
    u32 numPaths;
    PathRec **paths;
    u32 pad20[4];
    u32 numAreas;
    AreaRec **areas;
    u32 numZones;
    ZoneRec **zones;
    u32 pad40;
    NameEntry **names;
} LevelFile;
typedef struct {
    u8 pad00[0x20];
    f32 boxMinX;
    f32 boxMaxX;
    f32 pad28;
    f32 boxMinZ;
    f32 boxMaxZ;
} WorldHmap;
typedef struct {
    u8 pad00[0x23];
    u8 expansionPak;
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
    u8 pad00[0x44];
    f32 sphereScale;
} ModelDef;
typedef struct {
    ModelDef *def;
    u8 pad4[4];
    u16 flags;
    u8 padA[0x1E];
    u8 mtx[0x30];
} ModelInst;
typedef struct {
    u16 type;
    u8 pad2[0xE];
    Vec3f pos;
} TriggerDef;
typedef struct {
    u16 prev;
    u16 next;
    u16 kind;
    u16 pad6;
    TriggerDef *def;
} TriggerMapNode;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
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
    ModelInst *inst;
    ActorInit *init;
    Vec3f pos;
    u8 pad14[0x24];
    s32 missCount;
    f32 cullRadius;
    u8 anim[0x10];
} NonDestVars;
typedef struct {
    u8 pad0[4];
    NonDestVars *vars;
    void *frame;
    ModelInst *inst;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct { s32 id; u8 *name; } ActorNameBucket;
typedef struct { u8 pad[0x44]; ActorNameBucket **buckets; } LevelActorLookup;
typedef struct {
    void *val;
    u8 *name;
} HashEntry;
typedef struct {
    u8 pad0[0x1C];
    s32 numKeys;
    s32 keysOffset;
} PathHeader;
typedef struct {
    s32 numKeys;
    s32 keys;
    s32 times;
} SplineOut;

extern u16 g_MapNodeFree;
extern u8 g_InFrontend;
extern u8 g_FrontendActive;
extern GameCfg g_GameInfo;
extern s32 g_CurrentLevelId;
extern u8 l3d_HideType32;
extern WorldHmap world_hmap;
extern u8 g_WorldLightObj[];
extern s32 g_PendingCount;
extern s32 g_Difficulty;
extern s32 g_LoopFlags;
extern s32 g_FixedCamPos;
extern u16 g_ObjListMisc[1];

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
extern s32 Model_Draw(s32, ModelInst *, Vec3f *, f32);
extern void *Player_GetFrame(s32);
extern void Sfx_AttachCraftGlows(void *, ModelInst *);
extern void model_flares_submit(void *, ModelInst *, void *);
extern void Sfx_FreeGlows(void *, ModelInst *);
extern void Sfx_AnimateGlows(void *, ModelInst *, f32);
extern u8 Cutscene_SpawnTurretActor(char *, char *, Vec3f *, s32);
extern void *Cutscene_NoOp(void);
extern s32 heap_free();
s32 Actor_FindIn(LevelActorLookup *arg0, u8 *arg1);
s32 L3d_InRange2D(void *arg0, void *arg1);

void Map_AllocNode(s32 arg0, Vec3f *arg1) {
    extern NodeC *map_nodes_pool;
    extern GridState g_TrigGrid;

    s32 gx = (s32)((arg1->x - g_TrigGrid.originX) * 0.25f);
    s32 gz;
    s32 cell;
    u16 id;

    if (gx < 0) {
        gx = 0;
    } else if (gx >= g_TrigGrid.width) {
        gx = g_TrigGrid.width - 1;
    }
    gz = (s32)((arg1->z - g_TrigGrid.originZ) * 0.25f);
    if (gz < 0) {
        gz = 0;
    } else if (gz >= g_TrigGrid.height) {
        gz = g_TrigGrid.height - 1;
    }
    id = g_MapNodeFree;
    cell = gx + gz * g_TrigGrid.width;
    if (id != 0xFFFF) {
        NodeC *node = &map_nodes_pool[id];
        g_MapNodeFree = node->next;
        if (g_MapNodeFree != 0xFFFF) {
            map_nodes_pool[g_MapNodeFree].prev = 0xFFFF;
        }
        node->next = g_TrigGrid.cells[cell];
        if (node->next != 0xFFFF) {
            map_nodes_pool[node->next].prev = id;
        }
        node->prev = 0xFFFF;
        node->cell = cell;
        node->kind = 3;
        node->obj = arg0;
        g_TrigGrid.cells[cell] = id;
    }
}

#define NULL ((void *)0)
void *level_objects_load(const char *level) {
    extern void **NonGridObjects;
    extern TrigGrid g_TrigGrid;
    extern ModelInst *hob_inst_create(const char *name);
    extern void hob_inst_destroy(ModelInst *inst);
    extern void Actor_Spawn(void *actor);

    char path[40];
    Vec3f minB;
    Vec3f maxB;
    LevelFile *f;
    s32 i;

    sprintf(path, "%s/dat", level);
    f = asset_load_file(path);

    minB.x = world_hmap.boxMinX;
    minB.z = world_hmap.boxMinZ;
    maxB.x = world_hmap.boxMaxX;
    maxB.z = world_hmap.boxMaxZ;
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
            if (g_InFrontend != 0) {
                switch (a->rec.baseType) {
                case ACTORTYPE_NONE:
                case ACTORTYPE_GUN_TURRET:
                case ACTORTYPE_DESTROYABLE:
                case ACTORTYPE_YACHT:
                case ACTORTYPE_MEGA_TURRET:
                case ACTORTYPE_RADAR_DISH:
                case ACTORTYPE_REBEL_TRANSPORT:
                case ACTORTYPE_REBEL_COMBAT:
                case ACTORTYPE_TRAIN_PILLAR:
                case ACTORTYPE_REBEL_TURRET:
                case ACTORTYPE_TWIN_TURRET:
                case ACTORTYPE_LANDING_PLATFORM:
                case ACTORTYPE_POWER_GENERATOR:
                case ACTORTYPE_NON_DESTRUCTIBLE:
                    break;
                case ACTORTYPE_SHIELD:
                    if (l3d_HideType32 != 0) {
                        a->rec.baseType = 0xFFFF;
                    }
                    break;
                default:
                    a->rec.baseType = 0xFFFF;
                    break;
                }
            } else if (g_CurrentLevelId == 3) {
                if (g_GameInfo.expansionPak == 0 && a->rec.baseType == 0xC) {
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
            case ACTORTYPE_TILE_AREA_4:
                L3d_MarkTiles4000(a->rec.pos.x, a->rec.pos.x + a->size.x, a->rec.pos.z, a->rec.pos.z + a->size.z);
                break;
            case ACTORTYPE_TILE_AREA_8:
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
                    case ACTORCAT_GEOMETRY:
                        e->mem.actor = (ActorRec *)f->actors[e->file.index];
                        e->mem.name = e->mem.actor->name;
                        break;
                    case ACTORCAT_POINT:
                        e->mem.actor = f->points[e->file.index];
                        e->mem.name = e->mem.actor->name;
                        break;
                    case ACTORCAT_PATH:
                        e->mem.actor = (ActorRec *)f->paths[e->file.index];
                        e->mem.name = e->mem.actor->name;
                        break;
                    case ACTORCAT_BOX:
                        e->mem.actor = (ActorRec *)f->areas[e->file.index];
                        e->mem.name = e->mem.actor->name;
                        break;
                    case ACTORCAT_SPHERE:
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

    if (g_FrontendActive == 1) {
        return f;
    }

    g_TrigGrid.actors = f;

    minB.x = (minB.x < 0.0f) ? (minB.x - 4.0f) - float_fmod_wrap(minB.x, 4.0f) : minB.x - float_fmod_wrap(minB.x, 4.0f);
    minB.z = (minB.z < 0.0f) ? (minB.z - 4.0f) - float_fmod_wrap(minB.z, 4.0f) : minB.z - float_fmod_wrap(minB.z, 4.0f);
    maxB.x = (maxB.x < 0.0f) ? maxB.x - float_fmod_wrap(maxB.x, 4.0f) : (maxB.x + 4.0f) - float_fmod_wrap(maxB.x, 4.0f);
    maxB.z = (maxB.z < 0.0f) ? maxB.z - float_fmod_wrap(maxB.z, 4.0f) : (maxB.z + 4.0f) - float_fmod_wrap(maxB.z, 4.0f);

    g_TrigGrid.w = (s32)((maxB.x - minB.x) / 4.0f);
    if (g_TrigGrid.w <= 0) {
        g_TrigGrid.w = 1;
    }
    g_TrigGrid.h = (s32)((maxB.z - minB.z) / 4.0f);
    if (g_TrigGrid.h <= 0) {
        g_TrigGrid.h = 1;
    }
    g_TrigGrid.minX = minB.x;
    g_TrigGrid.minZ = minB.z;
    g_TrigGrid.maxX = maxB.x;
    g_TrigGrid.maxZ = maxB.z;

    if (g_InFrontend == 0) {
        L3d_LinkZones(f->zones, f->numZones);
    }
    Actor_LoadModels();

    if (g_InFrontend != 0) {
        for (i = 0; (u32)i < g_TrigGrid.actors->numActors; i++) {
            ObjectActor *a = g_TrigGrid.actors->actors[i];
            u16 type = a->rec.baseType;
            if (type != 0xFFFF && type != 20 && type != 50 && type != 74) {
                if (a->model == NULL) {
                    a->model = Frontend_GetTurretModelName((u8)type);
                }
                a->rec.baseType = 0;
            }
        }
    }

    g_TrigGrid.grid = (u16 *)gsys_malloc((u32)(g_TrigGrid.w * g_TrigGrid.h) * 2, 0);
    for (i = 0; i < g_TrigGrid.w * g_TrigGrid.h; i++) {
        g_TrigGrid.grid[i] = 0xFFFF;
    }

    g_PendingCount = 0;
    for (i = 0; (u32)i < f->numActors; i++) {
        if ((f->actors[i]->flags & 4) == 0) {
            s32 kind = (g_InFrontend == 0) ? Actor_GetStageCount(f->actors[i], g_Difficulty) : 1;
            if (kind == 1) {
                Map_AllocNode(f->actors[i], &f->actors[i]->rec.pos);
            } else if (kind == 2) {
                g_PendingCount++;
            }
        }
    }

    if (g_PendingCount != 0) {
        s32 n;
        NonGridObjects = (void **)gsys_malloc((u32)g_PendingCount * 4, 0);
        n = 0;
        for (i = 0; (u32)i < f->numActors; i++) {
            if ((f->actors[i]->flags & 4) == 0) {
                if (Actor_GetStageCount(f->actors[i], g_Difficulty) == 2) {
                    NonGridObjects[n++] = f->actors[i];
                }
            }
        }
    } else {
        NonGridObjects = NULL;
    }

    if (g_InFrontend == 0) {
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
    hob_model_load(path, g_WorldLightObj, 1, 0);
    if (g_GameInfo.expansionPak != 0) {
        sprintf(path, "%s/opkg2", level);
        hob_model_load(path, g_WorldLightObj, 1, 0);
    }

    if (g_CurrentLevelId == 10) {
        ModelInst *inst = hob_inst_create("b_tsp_hi");
        if (inst != NULL) {
            inst->def->sphereScale *= 1.5f;
            hob_inst_destroy(inst);
        }
    }

    return NULL;
}

void L3d_UpdateTriggersAt(Vec3f *arg0) {
    extern u16 Actor_Spawn(TriggerDef *);
    extern TriggerMapNode *map_nodes_pool;
    extern TriggerDef **NonGridObjects;
    extern GridState g_TrigGrid;

    f32 gx;
    f32 gz;
    f32 r = 10.0f;
    s32 minX;
    s32 maxX;
    s32 maxZ;
    s32 x;
    s32 z;
    s32 i;

    gx = (arg0->x - g_TrigGrid.originX) * 0.25f;
    gz = (arg0->z - g_TrigGrid.originZ) * 0.25f;

    minX = (s32)(gx - r);
    if (minX < 0) {
        minX = 0;
    } else if (minX >= g_TrigGrid.width) {
        minX = g_TrigGrid.width - 1;
    }

    z = (s32)(gz - r);
    if (z < 0) {
        z = 0;
    } else if (z >= g_TrigGrid.height) {
        z = g_TrigGrid.height - 1;
    }

    maxX = (s32)(gx + r);
    if (maxX < 0) {
        maxX = 0;
    } else if (maxX >= g_TrigGrid.width) {
        maxX = g_TrigGrid.width - 1;
    }

    maxZ = (s32)(gz + r);
    if (maxZ < 0) {
        maxZ = 0;
    } else if (maxZ >= g_TrigGrid.height) {
        maxZ = g_TrigGrid.height - 1;
    }

    for (; z < maxZ; z++) {
        s32 cell;
        x = minX;
        cell = x + z * g_TrigGrid.width;
        for (; x < maxX; x++, cell++) {
            u16 idx = g_TrigGrid.cells[(u16)cell];
            while (idx != 0xFFFF) {
                TriggerDef *def = map_nodes_pool[idx].def;
                s32 type = def->type;
                u8 fire;

                if (g_InFrontend == 0) {
                    fire = 0;
                    if (map_nodes_pool[idx].kind == 3 && L3d_InRange2D(arg0, &def->pos) != 0) {
                        fire = level_obj_check_spawn_cond(map_nodes_pool[idx].def) != 0;
                    }
                } else {
                    fire = 0;
                    if (map_nodes_pool[idx].kind == 3) {
                        fire = L3d_InRange2D(arg0, &def->pos) != 0;
                    }
                }

                if (fire) {
                    u16 next = map_nodes_pool[idx].next;
                    u16 prev = map_nodes_pool[idx].prev;

                    if (next != 0xFFFF) {
                        map_nodes_pool[next].prev = prev;
                    }
                    if (prev != 0xFFFF) {
                        map_nodes_pool[prev].next = next;
                    } else {
                        g_TrigGrid.cells[(u16)cell] = next;
                    }

                    if (type != 0xFFFF) {
                        Actor_Spawn(map_nodes_pool[idx].def);
                    }

                    map_nodes_pool[idx].next = g_MapNodeFree;
                    if (g_MapNodeFree != 0xFFFF) {
                        map_nodes_pool[g_MapNodeFree].prev = idx;
                    }
                    g_MapNodeFree = idx;
                    map_nodes_pool[idx].prev = 0xFFFF;
                    idx = next;
                } else {
                    idx = map_nodes_pool[idx].next;
                }
            }
        }
    }

    for (i = 0; i < g_PendingCount; i++) {
        if (NonGridObjects[i] != NULL && level_obj_check_spawn_cond(NonGridObjects[i]) != 0) {
            Actor_Spawn(NonGridObjects[i]);
            NonGridObjects[i] = NULL;
        }
    }
}

s32 NonDestructible_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    extern ModelInst *hob_inst_create(char *);
    extern void hob_inst_destroy(ModelInst *);

    char nameBuf[16];
    NonDestVars *vars = arg0->vars;

    switch (arg1) {
    case MSG_CREATE: {
        ActorInit *init = (ActorInit *)arg2;
        char *name = init->modelName;
        f32 maxScale;

        if (g_InFrontend == 1 && Cutscene_SpawnTurretActor(name, nameBuf, &init->pos, 0)) {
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
        actor_list_add(g_ObjListMisc[0], arg0);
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
        vars->cullRadius = vars->inst->def->sphereScale * maxScale;
        Sfx_AttachCraftGlows(vars->anim, vars->inst);
        return 1;
    }
    case MSG_DESTROY:
        if (vars->inst != NULL) {
            Map_AllocNode(vars->init, &vars->init->pos);
            Sfx_FreeGlows(vars->anim, vars->inst);
            hob_inst_destroy(vars->inst);
        }
        arg0->id = 0xFFFF;
        return 1;
    case MSG_UPDATE: {
        void *ref;
        Vec3f *pos = &vars->pos;
        if (g_InFrontend == 0) {
            if (!(g_LoopFlags & 8)) {
                ref = Player_GetFrame(0);
            } else {
                ref = &g_FixedCamPos;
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
    case MSG_HIT:
        if (*(u16 *)arg2 != 0xFFFF) {
            *(u16 *)arg2 = 0xFFFF;
        }
        return 1;
    case MSG_DRAW:
        if (Model_Draw(*(s32 *)arg2, vars->inst, &vars->pos, vars->cullRadius) != 0 && vars->anim[0] != 0xFF) {
            model_flares_submit(vars->anim, vars->inst, arg2);
        }
        return 1;
    }
    return 1;
}

void level_objects_unload(void) {
    extern s32 NonGridObjects;
    extern s32 g_TrigGrid;

    heap_free(NonGridObjects);
    NonGridObjects = 0;
    heap_free((*(s32 *)(&g_TrigGrid)));
    heap_free((*(s32 *)((s8 *)(&g_TrigGrid) + (0x1C))));
}

void Actor_Find(s32 arg0) {
    extern s32 g_TrigGrid;

    Actor_FindIn(g_TrigGrid, arg0);
}

s32 Actor_FindIn(LevelActorLookup *arg0, u8 *arg1) {
    u8 *p;
    u16 h = 0xFFFF;
    ActorNameBucket *e;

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

void *level_spline_find_by_name(void *arg0, SplineOut *arg1, u8 *arg2) {
    u8 *s;
    u16 hash = 0xFFFF;
    HashEntry *ent;
    PathHeader *res;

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
                res = (PathHeader *)ent->val;
                goto found;
            }
            ent++;
        }
        res = NULL;
    }
found:
    if (res != NULL && arg1 != NULL) {
        arg1->numKeys = res->numKeys;
        arg1->keys = res->keysOffset;
        arg1->times = res->keysOffset + res->numKeys * 0xC;
    }
    return res;
}

s32 level_obj_in_despawn_range(s32 arg0) {
    void *var_a0;
    if (g_InFrontend == 0) {
        if (!(g_LoopFlags & 8)) {
            var_a0 = Player_GetFrame(0);
        } else {
            var_a0 = &g_FixedCamPos;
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
    if (g_CurrentLevelId == 0xA) {
        if ((*(f32 *)((s8 *)(arg1) + 4)) > 55.0f) {
            return 0;
        }
    }
    return 1;
}

void L3d_UpdateTriggers(void) {
    void *var_v0;
    if (!(g_LoopFlags & 8)) {
        var_v0 = Player_GetFrame(0);
    } else {
        var_v0 = &g_FixedCamPos;
    }
    L3d_UpdateTriggersAt(var_v0);
}

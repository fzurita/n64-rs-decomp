typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define NULL ((void *)0)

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

extern u8 D_80121709;
extern u8 D_8012170a;
extern GameCfg D_80121710;
extern s32 D_80121740;
extern u8 D_80121770;
extern WorldHmap D_80127990;
extern u8 D_80127b80[];
extern void **D_801281a0;
extern s32 D_801281a4;
extern TrigGrid D_801281a8;
extern s32 D_801288b4;

extern void *gsys_malloc(u32 size, s32 flags);
extern f32 func_80017dc0(f32 x, f32 y);
extern s32 func_8002b650(char *buf, const char *fmt, ...);
extern void func_8003aebc(f32 x0, f32 x1, f32 z0, f32 z1);
extern void func_8003b000(f32 x0, f32 x1, f32 z0, f32 z1);
extern void func_8003d9b0(void *actor, Vec3 *pos);
extern void func_8004dcec(const char *path, void *tint, s32 a2, s32 a3);
extern ModelInst *func_8004e714(const char *name);
extern void func_8004f000(ModelInst *inst);
extern LevelFile *func_800592ac(const char *path);
extern void func_80059360(void);
extern void func_80059dd4(void *actor);
extern s32 func_8005a1b0(void *actor, s32 diff);
extern void func_8009bb50(ZoneRec **zones, u32 count);
extern char *func_8009f96c(u8 type);

void *func_8003db14(const char *level) {
    char path[40];
    Vec3 minB;
    Vec3 maxB;
    LevelFile *f;
    s32 i;

    func_8002b650(path, "%s/dat", level);
    f = func_800592ac(path);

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
                func_8003b000(a->rec.pos.x, a->rec.pos.x + a->size.x, a->rec.pos.z, a->rec.pos.z + a->size.z);
                break;
            case 5:
                func_8003aebc(a->rec.pos.x, a->rec.pos.x + a->size.x, a->rec.pos.z, a->rec.pos.z + a->size.z);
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

    minB.x = (minB.x < 0.0f) ? (minB.x - 4.0f) - func_80017dc0(minB.x, 4.0f) : minB.x - func_80017dc0(minB.x, 4.0f);
    minB.z = (minB.z < 0.0f) ? (minB.z - 4.0f) - func_80017dc0(minB.z, 4.0f) : minB.z - func_80017dc0(minB.z, 4.0f);
    maxB.x = (maxB.x < 0.0f) ? maxB.x - func_80017dc0(maxB.x, 4.0f) : (maxB.x + 4.0f) - func_80017dc0(maxB.x, 4.0f);
    maxB.z = (maxB.z < 0.0f) ? maxB.z - func_80017dc0(maxB.z, 4.0f) : (maxB.z + 4.0f) - func_80017dc0(maxB.z, 4.0f);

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
        func_8009bb50(f->zones, f->numZones);
    }
    func_80059360();

    if (D_80121709 != 0) {
        for (i = 0; (u32)i < D_801281a8.actors->numActors; i++) {
            ObjectActor *a = D_801281a8.actors->actors[i];
            u16 type = a->rec.baseType;
            if (type != 0xFFFF && type != 20 && type != 50 && type != 74) {
                if (a->model == NULL) {
                    a->model = func_8009f96c((u8)type);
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
            s32 kind = (D_80121709 == 0) ? func_8005a1b0(f->actors[i], D_801288b4) : 1;
            if (kind == 1) {
                func_8003d9b0(f->actors[i], &f->actors[i]->rec.pos);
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
                if (func_8005a1b0(f->actors[i], D_801288b4) == 2) {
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
                func_8003d9b0(f->zones[i], &f->zones[i]->rec.pos);
            }
        }
        for (i = 0; (u32)i < f->numAreas; i++) {
            if (f->areas[i]->flags & 0x80) {
                func_80059dd4(f->areas[i]);
            }
        }
    }

    func_8002b650(path, "%s/opkg", level);
    func_8004dcec(path, D_80127b80, 1, 0);
    if (D_80121710.unk_23 != 0) {
        func_8002b650(path, "%s/opkg2", level);
        func_8004dcec(path, D_80127b80, 1, 0);
    }

    if (D_80121740 == 10) {
        ModelInst *inst = func_8004e714("b_tsp_hi");
        if (inst != NULL) {
            inst->def->sphereScale *= 1.5f;
            func_8004f000(inst);
        }
    }

    return NULL;
}

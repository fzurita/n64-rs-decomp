/* Merged Pure-C TU: ovl0/world/l3d_zones (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ObjFrame;
typedef struct {
    ObjFrame frame;
    Vec3f vel;
} ObjBody;
typedef struct {
    u16 baseType;
    u8 pad02[0x0E];
    Vec3f position;
    f32 radius;
} TriggerActor;
typedef struct {
    u8 pad[0x3C];
    F5_PTR_CELL(F5Ptr32) zones;
} LevelActors;
typedef struct {
    u8 pad0[0x34];
    u16 refs[12];
    u32 flags;
} Actor;
typedef struct {
    u16 type;
    u16 pad2;
    u16 id;
    u8 pad6[0x34 - 6];
    s32 triggerIs2D;
    u8 pad38[0x44 - 0x38];
    s32 genIs2D;
    u8 pad48[0x58 - 0x48];
    s32 triggerTargetsOff;
    u8 pad5C[0x68 - 0x5C];
    s32 genTargetsOff;
    u8 pad6C[0x80 - 0x6C];
    s32 genActorNameOff;
} Rec;

extern F5_PTR_CELL(LevelActors) g_TrigGrid;
extern s32 g_Difficulty;

extern void Actor_ApplyEventResult(void *, s32);
extern void hud_craft_script_a(void);
extern u16 *Player_GetZoneList(s32);
extern Actor *Actor_Find(u8 *);
extern void hud_craft_script_b(Rec *);
extern s32 Actor_GetStageCount(Rec *, s32);

s32 L3d_CheckZone(ObjBody *body, f32 dt, u16 *zones) {
    u16 *p = zones;
    if (*p != 0xFFFF) {
        f32 px = body->frame.pos.x + body->vel.x * dt;
        f32 py = body->frame.pos.y + body->vel.y * dt;
        f32 pz = body->frame.pos.z + body->vel.z * dt;
        F5Ptr32 *arr = F5_PTR_GET(F5_PTR_GET(g_TrigGrid, LevelActors)->zones, F5Ptr32);
        while (*p != 0xFFFF) {
            u16 v = *p;
            TriggerActor *zone = F5_PTR(TriggerActor, arr[v & 0xFFF]);
            f32 dist2;
            f32 rad, rad2;
            if (v & 0x4000) {
                f32 d2, t;
                dist2 = px - zone->position.x;
                d2 = dist2 * dist2;
                t = pz - zone->position.z;
                dist2 = d2 + t * t;
            } else {
                f32 d2, t;
                dist2 = px - zone->position.x;
                d2 = dist2 * dist2;
                t = py - zone->position.y;
                d2 += t * t;
                t = pz - zone->position.z;
                dist2 = d2 + t * t;
            }
            rad = zone->radius;
            rad2 = rad * rad;
            if (v & 0x8000) {
                if (dist2 > (f32)(rad2 + 0.010000000000000002)) {
                    s32 type;
                    *p = v & 0x7FFF;
                    type = zone->baseType;
                    if (type <= 0x19) {
                        if (type >= 0x18) {
                            Actor_ApplyEventResult(zone, 0);
                        }
                    }
                }
            } else if (dist2 < rad2) {
                s32 type;
                *p = v | 0x8000;
                type = zone->baseType;
                if (type <= 0x19) {
                    if (type >= 0x18) {
                        Actor_ApplyEventResult(zone, 1);
                    }
                }
            }
            p++;
        }
    }
    do { return 0; } while (0);
}

void L3d_LinkZones(F5_PTR_CELL(Rec) *recs, s32 count) {
    u16 *ply_list;
    Rec *rec;
    u8 *p;
    u8 *q;
    s32 flag;
    u16 id;
    Actor *act;
    s32 i;

    hud_craft_script_a();
    ply_list = Player_GetZoneList(0);
    ply_list[0] = 0xFFFF;

    while (count > 0) {
        rec = F5_PTR_GET(*recs, Rec);
        flag = 0;
        switch (rec->type) {
            case ACTORTYPE_TRIGGER:
                p = F5_PTR(u8, rec->triggerTargetsOff + F5_PTR_ADDR(rec));
                flag = rec->triggerIs2D;
                break;
            case ACTORTYPE_OBJ_GENERATOR:
                {
                    Actor *a;
                    flag = rec->genIs2D;
                    p = F5_PTR(u8, rec->genTargetsOff + F5_PTR_ADDR(rec));
                    a = Actor_Find(F5_PTR(u8, rec->genActorNameOff + F5_PTR_ADDR(rec)));
                    if (a != NULL) {
                        a->flags |= 4;
                    }
                }
                break;
            case ACTORTYPE_RADAR_MARKER:
                hud_craft_script_b(rec);
                p = NULL;
                break;
            default:
                p = NULL;
                break;
        }
        if (p != NULL) {
            if (Actor_GetStageCount(rec, g_Difficulty) == 1) {
                id = rec->id;
                if (flag != 0) {
                    id |= 0x4000;
                }
                if (*p != 0) {
                    p++;
                    if (*p != 0) {
                        do {
                            q = p;
                            while (*q != 0 && *q != '|') {
                                q++;
                            }
                            if (*q == 0) {
                                q--;
                            } else {
                                *q = 0;
                            }
                            if (p[0] == 'p' && p[1] == 'l' && p[2] == 'y' && p[3] == 0) {
                                for (i = 0; i < 0x3F; i++) {
                                    if (ply_list[i] == 0xFFFF) {
                                        ply_list[i] = id;
                                        i++;
                                        ply_list[i] = 0xFFFF;
                                        break;
                                    }
                                }
                            } else {
                                act = Actor_Find(p);
                                if (act != NULL) {
                                    for (i = 0; i < 0xB; i++) {
                                        if (act->refs[i] == 0xFFFF) {
                                            act->refs[i] = id;
                                            i++;
                                            act->refs[i] = 0xFFFF;
                                            break;
                                        }
                                    }
                                }
                            }
                            p = q + 1;
                        } while (*p != 0);
                    }
                }
            }
        }
        count--;
        recs++;
    }
}

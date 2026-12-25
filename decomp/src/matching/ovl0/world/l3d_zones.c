/* Merged Pure-C TU: ovl0/tu_8009b9b0 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u8 pad[0x3C]; u8 **f3C; } World_801281a8;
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
    s32 f34;
    u8 pad38[0x44 - 0x38];
    s32 f44;
    u8 pad48[0x58 - 0x48];
    s32 f58;
    u8 pad5C[0x68 - 0x5C];
    s32 f68;
    u8 pad6C[0x80 - 0x6C];
    s32 f80;
} Rec;

extern World_801281a8 *g_TrigGrid;
extern s32 g_Difficulty;

extern void Actor_ApplyEventResult(void *, s32);
extern void hud_craft_script_a(void);
extern u16 *Player_GetZoneList(s32);
extern Actor *Actor_Find(u8 *);
extern void hud_craft_script_b(Rec *);
extern s32 Actor_GetStageCount(Rec *, s32);

s32 L3d_CheckZone(u8 *arg0, f32 arg1, u16 *arg2) {
    u16 *p = arg2;
    if (*p != 0xFFFF) {
        f32 px = *(f32 *)(arg0 + 0) + *(f32 *)(arg0 + 0x24) * arg1;
        f32 py = *(f32 *)(arg0 + 4) + *(f32 *)(arg0 + 0x28) * arg1;
        f32 pz = *(f32 *)(arg0 + 8) + *(f32 *)(arg0 + 0x2C) * arg1;
        u8 **arr = g_TrigGrid->f3C;
        while (*p != 0xFFFF) {
            u16 v = *p;
            u8 *obj = arr[v & 0xFFF];
            f32 dist2;
            f32 rad, rad2;
            if (v & 0x4000) {
                f32 d2, t;
                dist2 = px - *(f32 *)(obj + 0x10);
                d2 = dist2 * dist2;
                t = pz - *(f32 *)(obj + 0x18);
                dist2 = d2 + t * t;
            } else {
                f32 d2, t;
                dist2 = px - *(f32 *)(obj + 0x10);
                d2 = dist2 * dist2;
                t = py - *(f32 *)(obj + 0x14);
                d2 += t * t;
                t = pz - *(f32 *)(obj + 0x18);
                dist2 = d2 + t * t;
            }
            rad = *(f32 *)(obj + 0x1C);
            rad2 = rad * rad;
            if (v & 0x8000) {
                if (dist2 > (f32)(rad2 + 0.010000000000000002)) {
                    s32 type;
                    *p = v & 0x7FFF;
                    type = *(u16 *)obj;
                    if (type <= 0x19) {
                        if (type >= 0x18) {
                            Actor_ApplyEventResult(obj, 0);
                        }
                    }
                }
            } else if (dist2 < rad2) {
                s32 type;
                *p = v | 0x8000;
                type = *(u16 *)obj;
                if (type <= 0x19) {
                    if (type >= 0x18) {
                        Actor_ApplyEventResult(obj, 1);
                    }
                }
            }
            p++;
        }
    }
    do { return 0; } while (0);
}

void L3d_LinkZones(Rec **recs, s32 count) {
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
        rec = *recs;
        flag = 0;
        switch (rec->type) {
            case 0x18:
                p = (u8 *)(rec->f58 + (u32)rec);
                flag = rec->f34;
                break;
            case 0x19:
                {
                    Actor *a;
                    flag = rec->f44;
                    p = (u8 *)(rec->f68 + (u32)rec);
                    a = Actor_Find((u8 *)(rec->f80 + (u32)rec));
                    if (a != NULL) {
                        a->flags |= 4;
                    }
                }
                break;
            case 0x3A:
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

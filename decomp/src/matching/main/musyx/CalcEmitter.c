#include "bfn_constants.h"
#include "musyx_types.h"
#include "types.h"

extern float sqrtf(float);

typedef struct BfnSndEmitter {
    /* 0x00 */ F5_PTR_CELL(struct BfnSndEmitter) next;
    /* 0x04 */ F5_PTR_CELL(struct BfnSndEmitter) prev;
    /* 0x08 */ u32 flags;
    /* 0x0C */ SND_FVECTOR pos;
    /* 0x18 */ SND_FVECTOR dir;
    /* 0x24 */ f32 maxDis;
    /* 0x28 */ f32 maxVol;
    /* 0x2C */ f32 minVol;
    /* 0x30 */ f32 volPush;
    /* 0x34 */ SND_VOICEID vid;
    /* 0x38 */ u32 group;
    /* 0x3C */ SND_FXID fxid;
    /* 0x3E */ u16 VolLevelCnt;
    /* 0x40 */ f32 fade;
} BfnSndEmitter;

typedef struct BfnSndListener {
    /* 0x00 */ F5_PTR_CELL(struct BfnSndListener) next;
    /* 0x04 */ F5_PTR_CELL(struct BfnSndListener) prev;
    /* 0x08 */ u32 flags;
    /* 0x0C */ SND_FVECTOR pos;
    /* 0x18 */ SND_FVECTOR dir;
    /* 0x24 */ SND_FVECTOR heading;
    /* 0x30 */ SND_FVECTOR right;
    /* 0x3C */ SND_FVECTOR up;
    /* 0x48 */ SND_FMATRIX mat;
    /* 0x78 */ f32 surroundDisFront;
    /* 0x7C */ f32 surroundDisBack;
    /* 0x80 */ f32 soundSpeed;
    /* 0x84 */ f32 vol;
} BfnSndListener;

extern F5_PTR_CELL(BfnSndListener) s3dListenerRoot;
extern void salApplyMatrix(SND_FMATRIX *mat, SND_FVECTOR *in, SND_FVECTOR *out);
extern void vec3_normalize(SND_FVECTOR *v);

void CalcEmitter(BfnSndEmitter *em, f32 *vol, f32 *doppler, f32 *xPan, f32 *yPan, f32 *zPan) {
    BfnSndListener *li;
    SND_FVECTOR d;
    SND_FVECTOR v;
    SND_FVECTOR p;
    f32 relspeed;
    f32 distance;
    f32 new_distance;
    f32 ft;
    f32 vd;

    ft = 1.f / 60.f;
    *vol = 0.f;
    *doppler = 1.f;

    for (li = F5_PTR_GET(s3dListenerRoot, BfnSndListener); li != NULL; li = F5_PTR_GET(li->next, BfnSndListener)) {
        d.x = em->pos.x - li->pos.x;
        d.y = em->pos.y - li->pos.y;
        d.z = em->pos.z - li->pos.z;

        distance = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);

        if (em->maxDis >= distance) {
            vd = distance / em->maxDis;
            *vol += li->vol * (em->minVol + (em->maxVol - em->minVol) * (1.f - ((1.f - em->volPush) * vd + em->volPush * vd * vd)));

            if (em->flags & 0x80000) {
                continue;
            }
            if ((em->flags & 0x8) || (li->flags & 1)) {
                v.x = li->dir.x - em->dir.x;
                v.y = li->dir.y - em->dir.y;
                v.z = li->dir.z - em->dir.z;
                relspeed = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);

                if (relspeed > 0.f) {
                    d.x = (em->pos.x + em->dir.x * ft) - (li->pos.x + li->dir.x * ft);
                    d.y = (em->pos.y + em->dir.y * ft) - (li->pos.y + li->dir.y * ft);
                    d.z = (em->pos.z + em->dir.z * ft) - (li->pos.z + li->dir.z * ft);

                    new_distance = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);

                    if (new_distance < distance) {
                        *doppler = li->soundSpeed / (li->soundSpeed - relspeed);
                    } else {
                        *doppler = li->soundSpeed / (li->soundSpeed + relspeed);
                    }
                }
            }

            salApplyMatrix(&li->mat, &em->pos, &p);

            if (p.z >= 0.f) {
                *zPan = p.z < li->surroundDisFront ? p.z / li->surroundDisFront : 1.0;
            } else {
                *zPan = -li->surroundDisBack < p.z ? p.z / li->surroundDisBack : -1.0;
            }

            if (p.x != 0.0 || p.y != 0.0 || p.z != 0.f) {
                vec3_normalize(&p);
            }

            *xPan = p.x;
            *yPan = p.y;
        }
    }
}

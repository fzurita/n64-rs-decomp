typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct HalMatrix {
    f32 m[3][3];
    f32 pos[3];
} HalMatrix;

typedef struct HalQuat {
    f32 w, x, y, z;
} HalQuat;

typedef struct HalNode {
    struct HalNode *next;
    u32 unk_04;
    u32 unk_08;
    struct HalNode *children;
    u32 pad_10[3];
    HalMatrix local;
} HalNode;

typedef struct AsysNodeAnim {
    u32 numKeys;
    u32 keyFlags;
    s16 *keyTimes;
    s16 *positions;
    s16 *scales;
    s16 *rotations;
    s16 *offsets;
} AsysNodeAnim;

typedef struct AsysTrack {
    AsysNodeAnim *nodes;
    u32 flags;
    s16 delta[3];
    u16 numNodes;
} AsysTrack;

typedef struct AsysData {
    u32 numTracks;
    AsysTrack *tracks;
} AsysData;

typedef struct AsysNodeState {
    s32 key;
    f32 frac;
} AsysNodeState;

typedef struct AsysTrackState {
    f32 time;
    f32 length;
    u8 enabled;
    u8 pad[3];
    AsysNodeState *nodes;
} AsysTrackState;

typedef struct AsysSlot {
    HalMatrix **targets;
    u32 numTargets;
    AsysData *data;
    AsysTrackState *state;
    u8 inUse;
    u8 ownsTargets;
    u8 pad[2];
} AsysSlot;

#define ASYS_MAX 32

extern AsysSlot g_asysSlots[ASYS_MAX];
extern HalMatrix **g_asysFlatPtr;

extern void *gsys_malloc(u32 size, u32 flags);
extern void gsys_free(void *ptr);
extern void hal_QuatSlerp(HalQuat *a, HalQuat *b, f32 t, HalQuat *out);
extern void hal_QuatToMtx(HalQuat *q, HalMatrix *m);

static inline u8 asys_IsValid(u32 handle) {
    return (handle != 0 && handle <= ASYS_MAX && g_asysSlots[handle - 1].inUse == 1);
}


void asys_Apply(u32 handle) {
    u32 t, n;
    if (asys_IsValid(handle)) {
        for (t = 0; t < g_asysSlots[handle - 1].data->numTracks; t++) {
            if (g_asysSlots[handle - 1].state[t].enabled == 1) {
                for (n = 0; n < g_asysSlots[handle - 1].data->tracks[t].numNodes; n++) {
                    AsysNodeAnim *node = &g_asysSlots[handle - 1].data->tracks[t].nodes[n];
                    AsysNodeState *ns = &g_asysSlots[handle - 1].state[t].nodes[n];
                    HalMatrix *out = g_asysSlots[handle - 1].targets[n];
                    s32 k0 = ns->key;
                    s32 k1 = (k0 == (s32)node->numKeys - 1) ? k0 : k0 + 1;
                    f32 f1 = ns->frac;
                    f32 f0 = 1.0f - f1;
                    f32 posX, posY, posZ;
                    f32 sclX, sclY, sclZ;
                    f32 offX, offY, offZ;
                    HalMatrix rot;
                    HalQuat qr, qa, qb;

                    if (node->keyFlags & 1) {
                        posX = (f0 * (f32)node->positions[k0 * 3 + 0] + f1 * (f32)node->positions[k1 * 3 + 0]) * (1.0f / 256.0f);
                        posY = (f0 * (f32)node->positions[k0 * 3 + 1] + f1 * (f32)node->positions[k1 * 3 + 1]) * (1.0f / 256.0f);
                        posZ = (f0 * (f32)node->positions[k0 * 3 + 2] + f1 * (f32)node->positions[k1 * 3 + 2]) * (1.0f / 256.0f);
                    } else {
                        posX = (f32)node->positions[0] * (1.0f / 256.0f);
                        posY = (f32)node->positions[1] * (1.0f / 256.0f);
                        posZ = (f32)node->positions[2] * (1.0f / 256.0f);
                    }

                    if (node->keyFlags & 2) {
                        sclX = (f0 * (f32)node->scales[k0 * 3 + 0] + f1 * (f32)node->scales[k1 * 3 + 0]) * (1.0f / 4096.0f);
                        sclY = (f0 * (f32)node->scales[k0 * 3 + 1] + f1 * (f32)node->scales[k1 * 3 + 1]) * (1.0f / 4096.0f);
                        sclZ = (f0 * (f32)node->scales[k0 * 3 + 2] + f1 * (f32)node->scales[k1 * 3 + 2]) * (1.0f / 4096.0f);
                    } else {
                        sclX = (f32)node->scales[0] * (1.0f / 4096.0f);
                        sclY = (f32)node->scales[1] * (1.0f / 4096.0f);
                        sclZ = (f32)node->scales[2] * (1.0f / 4096.0f);
                    }

                    if (node->keyFlags & 4) {
                        qa.x = (f32)node->rotations[k0 * 4 + 0] * (1.0f / 4096.0f);
                        qa.y = (f32)node->rotations[k0 * 4 + 1] * (1.0f / 4096.0f);
                        qa.z = (f32)node->rotations[k0 * 4 + 2] * (1.0f / 4096.0f);
                        qa.w = (f32)node->rotations[k0 * 4 + 3] * (1.0f / 4096.0f);
                        qb.x = (f32)node->rotations[k1 * 4 + 0] * (1.0f / 4096.0f);
                        qb.y = (f32)node->rotations[k1 * 4 + 1] * (1.0f / 4096.0f);
                        qb.z = (f32)node->rotations[k1 * 4 + 2] * (1.0f / 4096.0f);
                        qb.w = (f32)node->rotations[k1 * 4 + 3] * (1.0f / 4096.0f);
                        hal_QuatSlerp(&qa, &qb, f1, &qr);
                        hal_QuatToMtx(&qr, &rot);
                    } else {
                        qa.x = (f32)node->rotations[0] * (1.0f / 4096.0f);
                        qa.y = (f32)node->rotations[1] * (1.0f / 4096.0f);
                        qa.z = (f32)node->rotations[2] * (1.0f / 4096.0f);
                        qa.w = (f32)node->rotations[3] * (1.0f / 4096.0f);
                        hal_QuatToMtx(&qa, &rot);
                    }

                    if (node->keyFlags & 8) {
                        offX = (f0 * (f32)node->offsets[k0 * 3 + 0] + f1 * (f32)node->offsets[k1 * 3 + 0]) * (1.0f / 256.0f);
                        offY = (f0 * (f32)node->offsets[k0 * 3 + 1] + f1 * (f32)node->offsets[k1 * 3 + 1]) * (1.0f / 256.0f);
                        offZ = (f0 * (f32)node->offsets[k0 * 3 + 2] + f1 * (f32)node->offsets[k1 * 3 + 2]) * (1.0f / 256.0f);
                    } else {
                        offX = (f32)node->offsets[0] * (1.0f / 256.0f);
                        offY = (f32)node->offsets[1] * (1.0f / 256.0f);
                        offZ = (f32)node->offsets[2] * (1.0f / 256.0f);
                    }

                    out->pos[0] = posX + offX - posX * (out->m[0][0] = rot.m[0][0] * sclX) - posY * (out->m[0][1] = rot.m[0][1] * sclY) - posZ * (out->m[0][2] = rot.m[0][2] * sclZ);
                    out->pos[1] = posY + offY - posX * (out->m[1][0] = rot.m[1][0] * sclX) - posY * (out->m[1][1] = rot.m[1][1] * sclY) - posZ * (out->m[1][2] = rot.m[1][2] * sclZ);
                    out->pos[2] = posZ + offZ - posX * (out->m[2][0] = rot.m[2][0] * sclX) - posY * (out->m[2][1] = rot.m[2][1] * sclY) - posZ * (out->m[2][2] = rot.m[2][2] * sclZ);
                }
            }
        }
    }
}

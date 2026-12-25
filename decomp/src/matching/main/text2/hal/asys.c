/* Merged Pure-C TU: main/text2/hal/asys (16 TUs, profile=kmc_o2_r4k_g32_asn64) */
#include "types.h"

#define ASYS_MAX 32

typedef struct HalMatrix {
    f32 m[3][3];
    f32 pos[3];
} HalMatrix;
typedef struct HalQuat {
    f32 w, x, y, z;
} HalQuat;
typedef struct HalNode {
    F5_PTR_CELL(struct HalNode) next;
    F5_PTR_CELL(struct HalNode) prev;
    F5_PTR_CELL(struct HalNode) parent;
    F5_PTR_CELL(struct HalNode) children;
    u32 pad_10[3];
    HalMatrix local;
} HalNode;
typedef struct AsysNodeAnim {
    u32 numKeys;
    u32 keyFlags;
    F5_PTR_CELL(s16) keyTimes;
    F5_PTR_CELL(s16) positions;
    F5_PTR_CELL(s16) scales;
    F5_PTR_CELL(s16) rotations;
    F5_PTR_CELL(s16) offsets;
} AsysNodeAnim;
typedef struct AsysTrack {
    F5_PTR_CELL(AsysNodeAnim) nodes;
    u32 flags;
    s16 delta[3];
    u16 numNodes;
} AsysTrack;
typedef struct AsysData {
    u32 numTracks;
    F5_PTR_CELL(AsysTrack) tracks;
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
    F5_PTR_CELL(AsysNodeState) nodes;
} AsysTrackState;
typedef struct AsysSlot {
    F5_PTR_CELL(F5Ptr32) targets;
    u32 numTargets;
    F5_PTR_CELL(AsysData) data;
    F5_PTR_CELL(AsysTrackState) state;
    u8 inUse;
    u8 ownsTargets;
    u8 pad[2];
} AsysSlot;

extern AsysSlot g_asysSlots[ASYS_MAX];
extern F5_PTR_CELL(F5Ptr32) g_asysFlatPtr;
extern s32 g_asysFlatPtr_raw;

extern void *gsys_malloc(u32 size, u32 flags);
extern void gsys_free(void *ptr);
extern void hal_QuatSlerp(HalQuat *a, HalQuat *b, f32 t, HalQuat *out);
extern void hal_QuatToMtx(HalQuat *q, HalMatrix *m);
extern void asys_FlattenNodes(void *node);

static inline u8 asys_IsValid(u32 handle) {
    return (handle != 0 && handle <= ASYS_MAX && g_asysSlots[handle - 1].inUse == 1);
}

void asys_Sample(u32 handle, u32 track, f32 u) {
    s16 t = (s16)(s32)(u * 4096.0f);
    AsysTrack *tr = &F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].data, AsysData)->tracks, AsysTrack)[track];
    u32 n;

    for (n = 0; n < tr->numNodes; n++) {
        if (F5_PTR_GET(tr->nodes, AsysNodeAnim)[n].numKeys != 0) {
            AsysNodeAnim *node = &F5_PTR_GET(tr->nodes, AsysNodeAnim)[n];
            s16 *kt = F5_PTR_GET(node->keyTimes, s16);
            s32 lo = 1;
            s32 hi = node->numKeys;
            s32 pos;
            do {
                pos = (lo + hi) >> 1;
                if (kt[pos - 1] == t) goto found;
                if (t < kt[pos - 1]) hi = pos - 1;
                else lo = pos + 1;
            } while (lo < hi);
            if (t < kt[lo - 1]) pos = lo - 1; else pos = lo;
            found:
            pos--;
            F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[track].nodes, AsysNodeState)[n].key = pos;
            if (pos != (s32)node->numKeys - 1) {
                F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[track].nodes, AsysNodeState)[n].frac =
                    (f32)(t - F5_PTR_GET(node->keyTimes, s16)[pos]) /
                    (f32)(F5_PTR_GET(node->keyTimes, s16)[pos + 1] - F5_PTR_GET(node->keyTimes, s16)[pos]);
            } else {
                F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[track].nodes, AsysNodeState)[n].frac = 0.0f;
            }
        } else {
            F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[track].nodes, AsysNodeState)[n].key = 0;
            F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[track].nodes, AsysNodeState)[n].frac = 0.0f;
        }
    }
    F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[track].time = u;
}

s32 asys_Init(void) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;

    var_a0 = 0;
    do {
        temp_v0 = var_a0 & 0xFFFF;
        var_a0 += 1;
        temp_v1 = temp_v0 * 0x14;
        (*(s32 *)((s8 *)((temp_v1 + 0x80130000)) + (-0x4AA0))) = 0;
        (*(s32 *)((s8 *)((temp_v1 + 0x80130000)) + (-0x4A9C))) = 0;
        (*(s32 *)((s8 *)((temp_v1 + 0x80130000)) + (-0x4A98))) = 0;
        (*(s8 *)((s8 *)((temp_v1 + 0x80130000)) + (-0x4A90))) = 0;
    } while ((u32) (var_a0 & 0xFFFF) < 0x20U);
    return 1;
}

u32 asys_Alloc(HalMatrix **targets, AsysData *data, u32 numTargets) {
    u32 i;
    u32 handle = 0;

    for (i = 0; i < ASYS_MAX; i++) {
        if (!g_asysSlots[i].inUse) {
            handle = i + 1;
            break;
        }
    }
    if (handle != 0) {
        F5_PTR_SET(g_asysSlots[handle - 1].targets, F5Ptr32, (F5Ptr32 *)targets);
        g_asysSlots[handle - 1].numTargets = numTargets;
        F5_PTR_SET(g_asysSlots[handle - 1].data, AsysData, data);
        F5_PTR_SET(g_asysSlots[handle - 1].state, AsysTrackState, (AsysTrackState *)gsys_malloc(data->numTracks * sizeof(AsysTrackState), 0));
        g_asysSlots[handle - 1].inUse = 1;
        g_asysSlots[handle - 1].ownsTargets = 0;
        for (i = 0; i < F5_PTR_GET(g_asysSlots[handle - 1].data, AsysData)->numTracks; i++) {
            F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[i].time = 0.0f;
            F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[i].length = 1.0f;
            F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[i].enabled = 0;
            F5_PTR_SET(F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[i].nodes, AsysNodeState, (AsysNodeState *)gsys_malloc(numTargets * sizeof(AsysNodeState), 0));
            F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[i].nodes, AsysNodeState)[0].key = 0;
            F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[i].nodes, AsysNodeState)[0].frac = 0.0f;
        }
    }
    return handle;
}

void asys_FlattenNodes(void *arg0) {
    s32 temp_v0;
    void *temp_a0;
    void *temp_a0_2;

    temp_v0 = g_asysFlatPtr_raw;
    g_asysFlatPtr_raw = temp_v0 + 4;
    (*(s32 *)(temp_v0)) = (s32) ((unsigned char *)(arg0) + 0x1C);
    temp_a0 = F5_PTR_LOAD((s8 *)(arg0) + (0xC), s32);
    if (temp_a0 != NULL) {
        asys_FlattenNodes(temp_a0);
    }
    temp_a0_2 = F5_PTR_LOAD(arg0, s32);
    if (temp_a0_2 != NULL) {
        asys_FlattenNodes(temp_a0_2);
    }
}

static inline void asys_FlattenNodes_inline(HalNode *node) {
    F5_PTR_STORE(F5_PTR_POSTINC(g_asysFlatPtr, F5Ptr32), HalMatrix, &node->local);
    if (F5_PTR_GET(node->children, struct HalNode) != NULL) {
        asys_FlattenNodes(F5_PTR_GET(node->children, struct HalNode));
    }
    if (F5_PTR_GET(node->next, struct HalNode) != NULL) {
        asys_FlattenNodes(F5_PTR_GET(node->next, struct HalNode));
    }
}

u32 asys_Create(HalNode *root, AsysData *data) {
    u32 n = F5_PTR_GET(data->tracks, AsysTrack)[0].numNodes;
    void *flat = gsys_malloc(n * sizeof(F5_PTR_CELL(HalMatrix)), 0);
    u32 h;

    F5_PTR_SET(g_asysFlatPtr, F5Ptr32, flat);
    asys_FlattenNodes_inline(root);
    h = asys_Alloc(flat, data, n);
    if (h != 0) {
        g_asysSlots[h - 1].ownsTargets = 1;
    }
    return h;
}

void asys_Relocate(AsysData *data) {
    u32 t, j;

    if (F5_PTR_GET(data->tracks, AsysTrack) != NULL) {
        F5_PTR_SET(data->tracks, AsysTrack, F5_PTR(AsysTrack, F5_PTR_ADDR(F5_PTR_GET(data->tracks, AsysTrack)) + F5_PTR_ADDR(data)));
        for (t = 0; t < data->numTracks; t++) {
            if (F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim) != NULL) {
                F5_PTR_SET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim, F5_PTR(AsysNodeAnim, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)) + F5_PTR_ADDR(data)));
                for (j = 0; j < F5_PTR_GET(data->tracks, AsysTrack)[t].numNodes; j++) {
                    if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].keyTimes, s16) != NULL) {
                        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].keyTimes, s16, F5_PTR(s16, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].keyTimes, s16)) + F5_PTR_ADDR(data)));
                    }
                    if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].positions, s16) != NULL) {
                        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].positions, s16, F5_PTR(s16, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].positions, s16)) + F5_PTR_ADDR(data)));
                    }
                    if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].scales, s16) != NULL) {
                        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].scales, s16, F5_PTR(s16, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].scales, s16)) + F5_PTR_ADDR(data)));
                    }
                    if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].rotations, s16) != NULL) {
                        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].rotations, s16, F5_PTR(s16, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].rotations, s16)) + F5_PTR_ADDR(data)));
                    }
                    if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].offsets, s16) != NULL) {
                        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].offsets, s16, F5_PTR(s16, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(data->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[j].offsets, s16)) + F5_PTR_ADDR(data)));
                    }
                }
            }
        }
    }
}

void asys_Free(u32 handle) {
    u32 t;

    handle--;
    for (t = 0; t < F5_PTR_GET(g_asysSlots[handle].data, AsysData)->numTracks; t++) {
        gsys_free(F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle].state, AsysTrackState)[t].nodes, AsysNodeState));
    }
    gsys_free(F5_PTR_GET(g_asysSlots[handle].state, AsysTrackState));
    if (g_asysSlots[handle].ownsTargets) {
        gsys_free(F5_PTR_GET(g_asysSlots[handle].targets, F5Ptr32));
    }
    F5_PTR_SET(g_asysSlots[handle].targets, F5Ptr32, NULL);
    g_asysSlots[handle].numTargets = 0;
    F5_PTR_SET(g_asysSlots[handle].data, AsysData, NULL);
    g_asysSlots[handle].inUse = 0;
}

u32 asys_EnableTrack(u32 handle, u32 track) {
    u32 ret = 0;
    if (asys_IsValid(handle)) {
        F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[track].enabled |= 1;
        ret = (handle << 16) + track;
    }
    return ret;
}

void asys_DisableTrack(u32 trackHandle) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    if (asys_IsValid(h)) {
        F5_PTR_GET(g_asysSlots[h - 1].state, AsysTrackState)[tr].enabled = 0;
    }
}

void asys_SetTrackTime(u32 trackHandle, f32 t) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    if (asys_IsValid(h)) {
        if (t < 0.0f) {
            t = 0.0f;
        } else if (t > F5_PTR_GET(g_asysSlots[h - 1].state, AsysTrackState)[tr].length) {
            t = F5_PTR_GET(g_asysSlots[h - 1].state, AsysTrackState)[tr].length;
        }
        asys_Sample(h, tr, t / F5_PTR_GET(g_asysSlots[h - 1].state, AsysTrackState)[tr].length);
    }
}

void asys_SetTime(u32 handle, f32 t) {
    u32 i;
    if (asys_IsValid(handle)) {
        for (i = 0; i < F5_PTR_GET(g_asysSlots[handle - 1].data, AsysData)->numTracks; i++) {
            f32 x;
            if (t < 0.0f) {
                x = 0.0f;
            } else if (t > F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[i].length) {
                x = F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[i].length;
            } else {
                x = t;
            }
            asys_Sample(handle, i, x / F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[i].length);
        }
    }
}

void asys_SetTrackLength(u32 trackHandle, f32 len) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    if (asys_IsValid(h)) {
        F5_PTR_GET(g_asysSlots[h - 1].state, AsysTrackState)[tr].length = len;
    }
}

f32 asys_GetTrackLength(u32 trackHandle) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    f32 ret;
    if (asys_IsValid(h)) {
        ret = F5_PTR_GET(g_asysSlots[h - 1].state, AsysTrackState)[tr].length;
    } else {
        ret = 1.0f;
    }
    return ret;
}

void asys_SetLength(u32 handle, f32 len) {
    u32 t;
    if (asys_IsValid(handle)) {
        for (t = 0; t < F5_PTR_GET(g_asysSlots[handle - 1].data, AsysData)->numTracks; t++) {
            F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[t].length = len;
        }
    }
}

u32 asys_GetTrackDelta(u32 trackHandle, f32 *out) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    if (asys_IsValid(h)) {
        if (F5_PTR_GET(F5_PTR_GET(g_asysSlots[h - 1].data, AsysData)->tracks, AsysTrack)[tr].flags & 1) {
            out[0] = (f32)F5_PTR_GET(F5_PTR_GET(g_asysSlots[h - 1].data, AsysData)->tracks, AsysTrack)[tr].delta[0] * F5_PTR_GET(g_asysSlots[h - 1].state, AsysTrackState)[tr].time * (1.0f / 256.0f);
            out[1] = (f32)F5_PTR_GET(F5_PTR_GET(g_asysSlots[h - 1].data, AsysData)->tracks, AsysTrack)[tr].delta[1] * F5_PTR_GET(g_asysSlots[h - 1].state, AsysTrackState)[tr].time * (1.0f / 256.0f);
            out[2] = (f32)F5_PTR_GET(F5_PTR_GET(g_asysSlots[h - 1].data, AsysData)->tracks, AsysTrack)[tr].delta[2] * F5_PTR_GET(g_asysSlots[h - 1].state, AsysTrackState)[tr].time * (1.0f / 256.0f);
            return 1;
        }
        return 0;
    }
    return 0;
}

void asys_Apply(u32 handle) {
    u32 t, n;
    if (asys_IsValid(handle)) {
        for (t = 0; t < F5_PTR_GET(g_asysSlots[handle - 1].data, AsysData)->numTracks; t++) {
            if (F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[t].enabled == 1) {
                for (n = 0; n < F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].data, AsysData)->tracks, AsysTrack)[t].numNodes; n++) {
                    AsysNodeAnim *node = &F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].data, AsysData)->tracks, AsysTrack)[t].nodes, AsysNodeAnim)[n];
                    AsysNodeState *ns = &F5_PTR_GET(F5_PTR_GET(g_asysSlots[handle - 1].state, AsysTrackState)[t].nodes, AsysNodeState)[n];
                    HalMatrix *out = F5_PTR_IDX_LOAD(F5_PTR_GET(g_asysSlots[handle - 1].targets, F5Ptr32), n, HalMatrix);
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
                        posX = (f0 * (f32)F5_PTR_GET(node->positions, s16)[k0 * 3 + 0] + f1 * (f32)F5_PTR_GET(node->positions, s16)[k1 * 3 + 0]) * (1.0f / 256.0f);
                        posY = (f0 * (f32)F5_PTR_GET(node->positions, s16)[k0 * 3 + 1] + f1 * (f32)F5_PTR_GET(node->positions, s16)[k1 * 3 + 1]) * (1.0f / 256.0f);
                        posZ = (f0 * (f32)F5_PTR_GET(node->positions, s16)[k0 * 3 + 2] + f1 * (f32)F5_PTR_GET(node->positions, s16)[k1 * 3 + 2]) * (1.0f / 256.0f);
                    } else {
                        posX = (f32)F5_PTR_GET(node->positions, s16)[0] * (1.0f / 256.0f);
                        posY = (f32)F5_PTR_GET(node->positions, s16)[1] * (1.0f / 256.0f);
                        posZ = (f32)F5_PTR_GET(node->positions, s16)[2] * (1.0f / 256.0f);
                    }

                    if (node->keyFlags & 2) {
                        sclX = (f0 * (f32)F5_PTR_GET(node->scales, s16)[k0 * 3 + 0] + f1 * (f32)F5_PTR_GET(node->scales, s16)[k1 * 3 + 0]) * (1.0f / 4096.0f);
                        sclY = (f0 * (f32)F5_PTR_GET(node->scales, s16)[k0 * 3 + 1] + f1 * (f32)F5_PTR_GET(node->scales, s16)[k1 * 3 + 1]) * (1.0f / 4096.0f);
                        sclZ = (f0 * (f32)F5_PTR_GET(node->scales, s16)[k0 * 3 + 2] + f1 * (f32)F5_PTR_GET(node->scales, s16)[k1 * 3 + 2]) * (1.0f / 4096.0f);
                    } else {
                        sclX = (f32)F5_PTR_GET(node->scales, s16)[0] * (1.0f / 4096.0f);
                        sclY = (f32)F5_PTR_GET(node->scales, s16)[1] * (1.0f / 4096.0f);
                        sclZ = (f32)F5_PTR_GET(node->scales, s16)[2] * (1.0f / 4096.0f);
                    }

                    if (node->keyFlags & 4) {
                        qa.x = (f32)F5_PTR_GET(node->rotations, s16)[k0 * 4 + 0] * (1.0f / 4096.0f);
                        qa.y = (f32)F5_PTR_GET(node->rotations, s16)[k0 * 4 + 1] * (1.0f / 4096.0f);
                        qa.z = (f32)F5_PTR_GET(node->rotations, s16)[k0 * 4 + 2] * (1.0f / 4096.0f);
                        qa.w = (f32)F5_PTR_GET(node->rotations, s16)[k0 * 4 + 3] * (1.0f / 4096.0f);
                        qb.x = (f32)F5_PTR_GET(node->rotations, s16)[k1 * 4 + 0] * (1.0f / 4096.0f);
                        qb.y = (f32)F5_PTR_GET(node->rotations, s16)[k1 * 4 + 1] * (1.0f / 4096.0f);
                        qb.z = (f32)F5_PTR_GET(node->rotations, s16)[k1 * 4 + 2] * (1.0f / 4096.0f);
                        qb.w = (f32)F5_PTR_GET(node->rotations, s16)[k1 * 4 + 3] * (1.0f / 4096.0f);
                        hal_QuatSlerp(&qa, &qb, f1, &qr);
                        hal_QuatToMtx(&qr, &rot);
                    } else {
                        qa.x = (f32)F5_PTR_GET(node->rotations, s16)[0] * (1.0f / 4096.0f);
                        qa.y = (f32)F5_PTR_GET(node->rotations, s16)[1] * (1.0f / 4096.0f);
                        qa.z = (f32)F5_PTR_GET(node->rotations, s16)[2] * (1.0f / 4096.0f);
                        qa.w = (f32)F5_PTR_GET(node->rotations, s16)[3] * (1.0f / 4096.0f);
                        hal_QuatToMtx(&qa, &rot);
                    }

                    if (node->keyFlags & 8) {
                        offX = (f0 * (f32)F5_PTR_GET(node->offsets, s16)[k0 * 3 + 0] + f1 * (f32)F5_PTR_GET(node->offsets, s16)[k1 * 3 + 0]) * (1.0f / 256.0f);
                        offY = (f0 * (f32)F5_PTR_GET(node->offsets, s16)[k0 * 3 + 1] + f1 * (f32)F5_PTR_GET(node->offsets, s16)[k1 * 3 + 1]) * (1.0f / 256.0f);
                        offZ = (f0 * (f32)F5_PTR_GET(node->offsets, s16)[k0 * 3 + 2] + f1 * (f32)F5_PTR_GET(node->offsets, s16)[k1 * 3 + 2]) * (1.0f / 256.0f);
                    } else {
                        offX = (f32)F5_PTR_GET(node->offsets, s16)[0] * (1.0f / 256.0f);
                        offY = (f32)F5_PTR_GET(node->offsets, s16)[1] * (1.0f / 256.0f);
                        offZ = (f32)F5_PTR_GET(node->offsets, s16)[2] * (1.0f / 256.0f);
                    }

                    out->pos[0] = posX + offX - posX * (out->m[0][0] = rot.m[0][0] * sclX) - posY * (out->m[0][1] = rot.m[0][1] * sclY) - posZ * (out->m[0][2] = rot.m[0][2] * sclZ);
                    out->pos[1] = posY + offY - posX * (out->m[1][0] = rot.m[1][0] * sclX) - posY * (out->m[1][1] = rot.m[1][1] * sclY) - posZ * (out->m[1][2] = rot.m[1][2] * sclZ);
                    out->pos[2] = posZ + offZ - posX * (out->m[2][0] = rot.m[2][0] * sclX) - posY * (out->m[2][1] = rot.m[2][1] * sclY) - posZ * (out->m[2][2] = rot.m[2][2] * sclZ);
                }
            }
        }
    }
}

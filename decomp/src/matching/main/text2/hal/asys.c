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
    struct HalNode *next;
    struct HalNode *prev;
    struct HalNode *parent;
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
    AsysTrack *tr = &g_asysSlots[handle - 1].data->tracks[track];
    u32 n;

    for (n = 0; n < tr->numNodes; n++) {
        if (tr->nodes[n].numKeys != 0) {
            AsysNodeAnim *node = &tr->nodes[n];
            s16 *kt = node->keyTimes;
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
            g_asysSlots[handle - 1].state[track].nodes[n].key = pos;
            if (pos != (s32)node->numKeys - 1) {
                g_asysSlots[handle - 1].state[track].nodes[n].frac =
                    (f32)(t - node->keyTimes[pos]) /
                    (f32)(node->keyTimes[pos + 1] - node->keyTimes[pos]);
            } else {
                g_asysSlots[handle - 1].state[track].nodes[n].frac = 0.0f;
            }
        } else {
            g_asysSlots[handle - 1].state[track].nodes[n].key = 0;
            g_asysSlots[handle - 1].state[track].nodes[n].frac = 0.0f;
        }
    }
    g_asysSlots[handle - 1].state[track].time = u;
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
        g_asysSlots[handle - 1].targets = targets;
        g_asysSlots[handle - 1].numTargets = numTargets;
        g_asysSlots[handle - 1].data = data;
        g_asysSlots[handle - 1].state = (AsysTrackState *)gsys_malloc(data->numTracks * sizeof(AsysTrackState), 0);
        g_asysSlots[handle - 1].inUse = 1;
        g_asysSlots[handle - 1].ownsTargets = 0;
        for (i = 0; i < g_asysSlots[handle - 1].data->numTracks; i++) {
            g_asysSlots[handle - 1].state[i].time = 0.0f;
            g_asysSlots[handle - 1].state[i].length = 1.0f;
            g_asysSlots[handle - 1].state[i].enabled = 0;
            g_asysSlots[handle - 1].state[i].nodes = (AsysNodeState *)gsys_malloc(numTargets * sizeof(AsysNodeState), 0);
            g_asysSlots[handle - 1].state[i].nodes[0].key = 0;
            g_asysSlots[handle - 1].state[i].nodes[0].frac = 0.0f;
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
    if (node->children != NULL) {
        asys_FlattenNodes(node->children);
    }
    if (node->next != NULL) {
        asys_FlattenNodes(node->next);
    }
}

u32 asys_Create(HalNode *root, AsysData *data) {
    u32 n = data->tracks[0].numNodes;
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

    if (data->tracks != NULL) {
        data->tracks = (AsysTrack *)((u32)data->tracks + (u32)data);
        for (t = 0; t < data->numTracks; t++) {
            if (data->tracks[t].nodes != NULL) {
                data->tracks[t].nodes = (AsysNodeAnim *)((u32)data->tracks[t].nodes + (u32)data);
                for (j = 0; j < data->tracks[t].numNodes; j++) {
                    if (data->tracks[t].nodes[j].keyTimes != NULL) {
                        data->tracks[t].nodes[j].keyTimes = (s16 *)((u32)data->tracks[t].nodes[j].keyTimes + (u32)data);
                    }
                    if (data->tracks[t].nodes[j].positions != NULL) {
                        data->tracks[t].nodes[j].positions = (s16 *)((u32)data->tracks[t].nodes[j].positions + (u32)data);
                    }
                    if (data->tracks[t].nodes[j].scales != NULL) {
                        data->tracks[t].nodes[j].scales = (s16 *)((u32)data->tracks[t].nodes[j].scales + (u32)data);
                    }
                    if (data->tracks[t].nodes[j].rotations != NULL) {
                        data->tracks[t].nodes[j].rotations = (s16 *)((u32)data->tracks[t].nodes[j].rotations + (u32)data);
                    }
                    if (data->tracks[t].nodes[j].offsets != NULL) {
                        data->tracks[t].nodes[j].offsets = (s16 *)((u32)data->tracks[t].nodes[j].offsets + (u32)data);
                    }
                }
            }
        }
    }
}

void asys_Free(u32 handle) {
    u32 t;

    handle--;
    for (t = 0; t < g_asysSlots[handle].data->numTracks; t++) {
        gsys_free(g_asysSlots[handle].state[t].nodes);
    }
    gsys_free(g_asysSlots[handle].state);
    if (g_asysSlots[handle].ownsTargets) {
        gsys_free(g_asysSlots[handle].targets);
    }
    g_asysSlots[handle].targets = NULL;
    g_asysSlots[handle].numTargets = 0;
    g_asysSlots[handle].data = NULL;
    g_asysSlots[handle].inUse = 0;
}

u32 asys_EnableTrack(u32 handle, u32 track) {
    u32 ret = 0;
    if (asys_IsValid(handle)) {
        g_asysSlots[handle - 1].state[track].enabled |= 1;
        ret = (handle << 16) + track;
    }
    return ret;
}

void asys_DisableTrack(u32 trackHandle) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    if (asys_IsValid(h)) {
        g_asysSlots[h - 1].state[tr].enabled = 0;
    }
}

void asys_SetTrackTime(u32 trackHandle, f32 t) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    if (asys_IsValid(h)) {
        if (t < 0.0f) {
            t = 0.0f;
        } else if (t > g_asysSlots[h - 1].state[tr].length) {
            t = g_asysSlots[h - 1].state[tr].length;
        }
        asys_Sample(h, tr, t / g_asysSlots[h - 1].state[tr].length);
    }
}

void asys_SetTime(u32 handle, f32 t) {
    u32 i;
    if (asys_IsValid(handle)) {
        for (i = 0; i < g_asysSlots[handle - 1].data->numTracks; i++) {
            f32 x;
            if (t < 0.0f) {
                x = 0.0f;
            } else if (t > g_asysSlots[handle - 1].state[i].length) {
                x = g_asysSlots[handle - 1].state[i].length;
            } else {
                x = t;
            }
            asys_Sample(handle, i, x / g_asysSlots[handle - 1].state[i].length);
        }
    }
}

void asys_SetTrackLength(u32 trackHandle, f32 len) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    if (asys_IsValid(h)) {
        g_asysSlots[h - 1].state[tr].length = len;
    }
}

f32 asys_GetTrackLength(u32 trackHandle) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    f32 ret;
    if (asys_IsValid(h)) {
        ret = g_asysSlots[h - 1].state[tr].length;
    } else {
        ret = 1.0f;
    }
    return ret;
}

void asys_SetLength(u32 handle, f32 len) {
    u32 t;
    if (asys_IsValid(handle)) {
        for (t = 0; t < g_asysSlots[handle - 1].data->numTracks; t++) {
            g_asysSlots[handle - 1].state[t].length = len;
        }
    }
}

u32 asys_GetTrackDelta(u32 trackHandle, f32 *out) {
    u32 h = trackHandle >> 16;
    u32 tr = trackHandle & 0xFFFF;
    if (asys_IsValid(h)) {
        if (g_asysSlots[h - 1].data->tracks[tr].flags & 1) {
            out[0] = (f32)g_asysSlots[h - 1].data->tracks[tr].delta[0] * g_asysSlots[h - 1].state[tr].time * (1.0f / 256.0f);
            out[1] = (f32)g_asysSlots[h - 1].data->tracks[tr].delta[1] * g_asysSlots[h - 1].state[tr].time * (1.0f / 256.0f);
            out[2] = (f32)g_asysSlots[h - 1].data->tracks[tr].delta[2] * g_asysSlots[h - 1].state[tr].time * (1.0f / 256.0f);
            return 1;
        }
        return 0;
    }
    return 0;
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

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

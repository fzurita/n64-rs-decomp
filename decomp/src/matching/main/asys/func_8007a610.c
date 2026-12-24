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

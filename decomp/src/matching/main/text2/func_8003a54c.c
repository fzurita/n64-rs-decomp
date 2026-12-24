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

typedef struct DrawPatch DrawPatch;
struct DrawPatch {
    DrawPatch *next;
    DrawPatch *prev;
    u8 pad8[8];
    u8 lod[5];
    u8 pad15;
    u16 morph[5];
};

typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[0xA];
    DrawPatch patch;
    u8 pad40[0x14];
    u8 col0[4];
    u8 pad58[0xC];
    u8 col1[4];
    u8 pad68[0x3C];
    u8 col2[4];
    u8 padA8[0xC];
    u8 col3[4];
} TerrainTile;

typedef struct SortNode SortNode;
struct SortNode {
    SortNode *prev;
    SortNode *next;
    f32 dist;
    s32 gx;
    s32 gz;
    TerrainTile *tile;
};

typedef struct {
    u8 pad0[0xC];
    u32 flags;
} GlobalState;

extern void func_8003d3c0(TerrainTile *, DrawPatch *, u8);
extern void func_80042d04(TerrainTile *);

extern f32 D_80091f64[5];
extern f32 D_80091f84;
extern GlobalState D_80121710;
extern s32 D_80123984;
extern s32 D_8012398c;
extern SortNode *D_80123990[64][64];

s32 func_8003a54c(SortNode *arg0, DrawPatch **arg1) {
    DrawPatch *split = NULL;
    SortNode *node;
    SortNode *stopNode;
    s32 band;
    s32 score;
    DrawPatch *patch;

    if (arg0 == NULL) {
        return 0;
    }

    band = 0;
    stopNode = NULL;
    while (arg0->dist < D_80091f64[band + 1]) {
        band++;
    }

    node = arg0;
    score = 0;
    while (1) {
        TerrainTile *tile = node->tile;
        u16 flags = tile->flags;
        u8 lod;
        f32 morph;
        patch = &tile->patch;

        while (node->dist < D_80091f64[band + 1]) {
            band++;
            if (band == 3) {
                stopNode = node->prev;
            }
        }

        switch (band) {
            case 0:
                score += 1;
                lod = 2;
                morph = 0.0f;
                break;
            case 1:
                score += 2;
                lod = 1;
                morph = (node->dist - D_80091f64[2]) / (D_80091f64[1] - D_80091f64[2]);
                break;
            case 2:
                score += 2;
                lod = 1;
                morph = 0.0f;
                break;
            case 3:
                score += 3;
                lod = 0;
                morph = (node->dist - D_80091f64[4]) / (D_80091f64[3] - D_80091f64[4]);
                break;
            default:
                score += 3;
                lod = 0;
                morph = 0.0f;
                break;
        }

        if (flags & 8) {
            morph = 0.0f;
            lod = 1;
            if (D_80121710.flags & 0x08000000) {
                node->tile->col0[1] = node->tile->col0[2] = node->tile->col1[0] = node->tile->col1[2] =
                    node->tile->col2[0] = node->tile->col2[2] = node->tile->col3[1] = node->tile->col3[2] = 0;
            }
        } else if (flags & 4) {
            lod = 2;
            if (D_80121710.flags & 0x08000000) {
                node->tile->col0[0] = node->tile->col0[1] = node->tile->col0[2] = 0xFF;
                node->tile->col1[0] = node->tile->col1[1] = node->tile->col1[2] = 0;
                node->tile->col2[0] = 0xFF;
                node->tile->col2[1] = 0xFF;
                node->tile->col2[2] = 0;
                node->tile->col3[0] = 0xFF;
                node->tile->col3[1] = 0;
                node->tile->col3[2] = 0xFF;
            }
        }

        if (lod == 2) {
            patch->lod[0] = patch->lod[1] = patch->lod[2] = patch->lod[3] = patch->lod[4] = lod;
            patch->morph[0] = patch->morph[1] = patch->morph[2] = patch->morph[3] = patch->morph[4] = 0;
        } else {
            patch->lod[0] = patch->lod[1] = patch->lod[2] = patch->lod[3] = patch->lod[4] = lod;
            patch->morph[0] = patch->morph[1] = patch->morph[2] = patch->morph[3] = patch->morph[4] = (u16)(morph * 65535.0f);
        }

        if (node->tile->flags & 0xC0) {
            func_8003d3c0(node->tile, patch, lod);
        }
        func_80042d04(node->tile);

        if (node->next == NULL) {
            node->tile->patch.next = NULL;
            break;
        }
        node->next->tile->patch.prev = &node->tile->patch;
        node->tile->patch.next = &node->next->tile->patch;
        if (split == NULL && node->dist < D_80091f84) {
            node->next->tile->patch.prev = NULL;
            node->tile->patch.next = NULL;
            split = &node->next->tile->patch;
            *arg1 = split;
        }
        node = node->next;
    }

    for (; node != stopNode; node = node->prev) {
        s32 gz;
        patch = &node->tile->patch;

        if (patch->lod[0] != 0) {
            continue;
        }
        gz = node->gz;
        { s32 da = (s32)node ^ 1; s32 db = (s32)stopNode ^ 2; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; }
        band = node->gx;
        {
            SortNode *sn;
            if ((gz > 0 && (sn = D_80123990[gz - 1][band]) != NULL && sn->tile->patch.lod[0] == 2) ||
                (gz < D_8012398c - 1 && (sn = D_80123990[gz + 1][band]) != NULL && sn->tile->patch.lod[0] == 2) ||
                (band > 0 && (sn = D_80123990[gz][band - 1]) != NULL && sn->tile->patch.lod[0] == 2) ||
                (band < D_80123984 - 1 && (sn = D_80123990[gz][band + 1]) != NULL && sn->tile->patch.lod[0] == 2)) {
                patch->lod[0] = patch->lod[1] = patch->lod[2] = patch->lod[3] = patch->lod[4] = 1;
                patch->morph[0] = patch->morph[1] = patch->morph[2] = patch->morph[3] = patch->morph[4] = 0;
                if ((((u32)node << 1) & 1U) != 0U) { ((u8 *)node)[0] = 1; ((u8 *)node)[1] = 1; ((u8 *)node)[2] = 1; ((u8 *)node)[3] = 1; ((u8 *)node)[4] = 1; ((u8 *)node)[5] = 1; ((u8 *)node)[6] = 1; ((u8 *)node)[7] = 1; ((u8 *)node)[8] = 1; ((u8 *)node)[9] = 1; ((u8 *)node)[10] = 1; ((u8 *)node)[11] = 1; ((u8 *)node)[12] = 1; ((u8 *)node)[13] = 1; ((u8 *)node)[14] = 1; ((u8 *)node)[15] = 1; ((u8 *)node)[16] = 1; ((u8 *)node)[17] = 1; ((u8 *)node)[18] = 1; ((u8 *)node)[19] = 1; ((u8 *)node)[20] = 1; ((u8 *)node)[21] = 1; ((u8 *)node)[22] = 1; ((u8 *)node)[23] = 1; ((u8 *)node)[24] = 1; ((u8 *)node)[25] = 1; ((u8 *)node)[26] = 1; ((u8 *)node)[27] = 1; ((u8 *)node)[28] = 1; ((u8 *)node)[29] = 1; }
            }
        }
    }

    for (node = arg0; node != NULL; node = node->next) {
        s32 gz;
        SortNode *sn;

        band = node->gx;
        patch = &node->tile->patch;
        gz = node->gz;

        if (gz > 0 && (sn = D_80123990[gz - 1][band]) != NULL) {
            DrawPatch *nb = &sn->tile->patch;
            if (nb->lod[0] < patch->lod[0]) {
                nb->lod[4] = patch->lod[3];
                nb->morph[4] = patch->morph[3];
            } else {
                patch->lod[3] = nb->lod[4];
                patch->morph[3] = nb->morph[4];
            }
        }
        if (band > 0 && (sn = D_80123990[gz][band - 1]) != NULL) {
            DrawPatch *nb = &sn->tile->patch;
            if (nb->lod[0] < patch->lod[0]) {
                nb->lod[2] = patch->lod[1];
                nb->morph[2] = patch->morph[1];
            } else {
                patch->lod[1] = nb->lod[2];
                patch->morph[1] = nb->morph[2];
            }
        }
    }

    arg0->tile->patch.prev = NULL;
    return score;
}

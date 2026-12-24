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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[3];
    s8 f03;
    s8 f04;
    u8 pad5[0x19];
} TileMeta;

typedef struct {
    u16 *grid;
    TileMeta *meta;
    u8 pad8[0x18];
    f32 originX;
    u8 pad24[8];
    f32 originZ;
    u8 pad30[8];
    u16 gridW;
    u16 gridH;
} TerrainInfo;

typedef struct {
    u8 pad0[8];
    s16 x;
    s16 y;
    s16 z;
    u8 padE[2];
    s8 f10;
} TileSubObj;

typedef struct {
    u8 pad0[0x20];
    TileSubObj sub;
} TileObj;

typedef struct TileNode TileNode;
struct TileNode {
    TileNode *next;
    TileNode *prev;
    f32 distSq;
    s32 gx;
    s32 gz;
    TileObj *obj;
};

extern TileObj *func_8003f8d8(s32, s32, s32);
extern void func_8003ff7c(TileObj *, f32);

extern u16 D_8012181c;
extern s8 D_80121980[];
extern s8 D_80122980[];
extern s32 D_80123980;
extern s32 D_80123984;
extern s32 D_80123988;
extern s32 D_8012398c;
extern TileNode *D_80123990[64][64];
extern TerrainInfo D_80127990;
extern TileNode *D_801279ec;

TileNode *func_80039f20(Vec3f *arg0, Vec3f *arg1) {
    TileNode *cur = NULL;
    TileNode *head = NULL;
    s32 count = 0;
    s32 clamped = 0;
    s32 w = D_80123984;
    s32 h = D_8012398c;
    f32 dz = ((f32)D_80123988 - arg0->z) + 0.5f;
    u16 *gridPtr;
    s32 z;
    s32 x;

    {
        s32 gridW = D_80127990.gridW;
        s32 minX = D_80123980;
        u16 *base = D_80127990.grid;
        if (minX < 0) {
            gridPtr = base;
            clamped = 1;
        } else if (minX >= gridW) {
            gridPtr = base + (gridW - 1);
            clamped = 1;
        } else {
            gridPtr = base + minX;
        }
    }

    if (D_80123988 >= (s32)D_80127990.gridH) {
        clamped = 1;
        gridPtr += D_80127990.gridW * (D_80127990.gridH - 1);
    } else if (D_80123988 < 0) {
        clamped = 1;
    } else {
        gridPtr += D_80127990.gridW * D_80123988;
    }

    if (D_80123980 + D_80123984 >= (s32)D_80127990.gridW) {
        clamped = 1;
    }
    if (D_80123988 + D_8012398c >= (s32)D_80127990.gridH) {
        clamped = 1;
    }

    for (z = 0; z < h; z++) {
        f32 dx = ((f32)D_80123980 - arg0->x) + 0.5f;
        for (x = 0; x < w; x++) {
            s32 idx = x + (z << 6);
            if (D_80121980[idx] != -128 || D_80122980[idx] != -128) {
                TileMeta *meta = &D_80127990.meta[*gridPtr & 0x1FFF];
                if (D_80121980[idx] < meta->f03 || meta->f04 < D_80122980[idx]) {
                    D_80122980[idx] = 0x7F;
                    D_80121980[idx] = 0x7F;
                    D_80123990[z][x] = NULL;
                } else {
                    TileNode *node = &D_801279ec[count];
                    count++;
                    if (count >= (s32)D_8012181c) {
                        break;
                    }
                    {
                        TileObj *obj = func_8003f8d8(x + D_80123980, z + D_80123988, 1);
                        node->obj = obj;
                        if (obj != NULL) {
                            node->gx = x;
                            node->gz = z;
                            node->distSq = dx * dx + dz * dz;
                            func_8003ff7c(obj, 1.0f);
                        }
                    }
                    if (node->obj == NULL) {
                        count--;
                        D_80122980[idx] = 0x7E;
                        D_80121980[idx] = 0x7E;
                        D_80123990[z][x] = NULL;
                    } else {
                        TileSubObj *sub;
                        D_80123990[z][x] = node;
                        sub = &node->obj->sub;
                        sub->x = (s16)(s32)((((f32)(x + D_80123980) + (f32)(x + D_80123980)) + D_80127990.originX - arg1->x) * 512.0f * 0.5f);
                        sub->z = (s16)(s32)((((f32)(z + D_80123988) + (f32)(z + D_80123988)) + D_80127990.originZ - arg1->z) * 512.0f * 0.5f);
                        sub->y = 0;
                        sub->f10 = 0;
                        if (cur == NULL) {
                            head = node;
                            head->prev = NULL;
                            head->next = NULL;
                        } else {
                            f32 distSq = node->distSq;
                            if (cur->distSq < distSq) {
                                TileNode *next = cur->next;
                                while (next != NULL) {
                                    next = cur->next;
                                    if (distSq <= next->distSq) {
                                        break;
                                    }
                                    cur = next;
                                    next = cur->next;
                                }
                                node->next = next;
                                if (next != NULL) {
                                    next->prev = node;
                                } else {
                                    head = node;
                                }
                                node->prev = cur;
                                cur->next = node;
                            } else {
                                TileNode *prev;
                                while ((prev = cur->prev) != NULL) {
                                    if (prev->distSq <= distSq) {
                                        break;
                                    }
                                    cur = prev;
                                }
                                node->prev = prev;
                                if (prev != NULL) {
                                    prev->next = node;
                                }
                                node->next = cur;
                                cur->prev = node;
                            }
                        }
                        cur = node;
                    }
                }
            } else {
                D_80123990[z][x] = NULL;
            }
            if (!clamped || (x + D_80123980 >= 0 && x + D_80123980 + 1 < (s32)D_80127990.gridW)) {
                gridPtr++;
            }
            dx += 1.0f;
        }
        if (!clamped) {
            gridPtr += (D_80127990.gridW - w);
        } else {
            if (D_80123980 < 0) {
                gridPtr = D_80127990.grid;
            } else if (D_80123980 >= (s32)D_80127990.gridW) {
                gridPtr = D_80127990.grid + (D_80127990.gridW - 1);
            } else {
                gridPtr = D_80127990.grid + D_80123980;
            }
            if (D_80123988 + z + 1 >= (s32)D_80127990.gridH) {
                gridPtr += D_80127990.gridW * (D_80127990.gridH - 1);
            } else if (D_80123988 + z >= 0) {
                gridPtr += D_80127990.gridW * (D_80123988 + z + 1);
            }
        }
        dz += 1.0f;
    }
    if ((((u32)arg0 << 1) & 1U) != 0U) {
        s32 z = (s32)gridPtr;
        do { z += (s32)gridPtr; z += (s32)gridPtr; z += (s32)gridPtr; } while (0); 
        *(s32 *)arg0 = z;
    }
    return head;
}

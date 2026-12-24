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

typedef struct DrawNode DrawNode;
struct DrawNode {
    DrawNode *next;
    DrawNode *prev;
    void *data;
    u8 padC[0x50];
};

typedef struct PartNode PartNode;
struct PartNode {
    PartNode *next;
    PartNode *prev;
    u8 pad8[8];
    DrawNode *draws;
    u8 pad14[0x38];
};

typedef struct {
    u16 count;
    u16 maxDraws;
} LodInfo;

typedef struct {
    u8 pad0[0x10];
    s32 tex;
    LodInfo *baseLod;
    LodInfo *lods[4];
    u8 pad28[0x10];
    u16 flags;
    u16 pad3A;
    u32 frame;
} ModelDef;

typedef struct {
    ModelDef *def;
    f32 *lodDists;
    u16 flags;
    u8 lod;
    u8 slot;
    PartNode parts[1];
} ModelInst;

extern u8 func_8001780c(void *, void *, void *, f32, f32 *);
extern void func_80051250(s32, s32, s32);

extern f32 D_80092d80[];
extern u8 D_80121709;
extern u32 D_8012946c;
extern u16 D_8012a0b2;
extern u16 D_8012a0b4;
extern u16 D_8012b030;
extern u8 D_8012b038[];

s32 func_8004f4f0(PartNode **arg0, ModelInst *arg1, void *arg2, f32 arg3) {
    f32 dist;
    ModelDef *def = arg1->def;
    s32 lod = -1;

    if (arg1->slot != 0) {
        if (!(arg1->flags & 0x20)) {
            u16 idx = ++D_8012b030;
            D_8012b038[idx] = arg1->slot;
            arg1->slot = 0;
        }
    }

    if (D_80121709 == 0) {
        if (D_8012946c & 1) {
            if (!(arg1->flags & 0x80)) {
                if (!(arg1->flags & 0x180)) {
                    if (D_8012a0b2 < D_8012a0b4) {
                        arg1->flags |= 0x80;
                        D_8012a0b2++;
                    } else {
                        arg1->flags |= 0x100;
                        D_8012a0b4++;
                    }
                }
                if (func_8001780c(arg0, NULL, arg2, arg3, &dist)) {
                    lod = 0;
                    arg1->flags |= 0x200;
                } else {
                    arg1->flags &= ~0x200;
                    return 0;
                }
            }
        } else {
            if (!(arg1->flags & 0x100)) {
                if (!(arg1->flags & 0x180)) {
                    if (D_8012a0b2 < D_8012a0b4) {
                        arg1->flags |= 0x80;
                        D_8012a0b2++;
                    } else {
                        arg1->flags |= 0x100;
                        D_8012a0b4++;
                    }
                }
                if (!func_8001780c(arg0, NULL, arg2, arg3, &dist)) {
                    arg1->flags &= ~0x200;
                    return 0;
                }
                lod = 0;
                arg1->flags |= 0x200;
            }
        }
    } else {
        if (func_8001780c(arg0, NULL, arg2, arg3, &dist)) {
            arg1->flags |= 0x200;
        } else {
            arg1->flags &= ~0x200;
        }
    }

    if (arg1->flags & 0x200) {
        if (def->lods[1] != NULL && lod == 0) {
            f32 *dists = arg1->lodDists;
            if (dists == NULL) {
                dists = D_80092d80;
            }
            while (lod < 4) {
                if (def->lods[lod + 1] == NULL) {
                    break;
                }
                if (dist < dists[lod]) {
                    break;
                }
                lod++;
            }
            if (lod != arg1->lod) {
                ModelDef *mdef = arg1->def;
                LodInfo *newLod = mdef->lods[lod];
                if (newLod != NULL) {
                    LodInfo *baseLod = mdef->baseLod;
                    if (baseLod->maxDraws >= newLod->maxDraws) {
                        void **src = (void **)((u8 *)newLod + 4);
                        s32 count = baseLod->count;
                        DrawNode *dst = (DrawNode *)&arg1->parts[count];
                        PartNode *part = arg1->parts;
                        s32 i;

                        for (i = 0; i < count; i++, part++, src++) {
                            DrawNode *prev = NULL;
                            if (*src != NULL) {
                                part->draws = dst;
                            draw_loop:
                                    dst->next = (src[1] != NULL) ? dst + 1 : NULL;
                                    dst->prev = prev;
                                    prev = dst;
                                    dst->data = *src;
                                    dst++;
                                    src++;
                                    if (*src != NULL) goto draw_loop;
                                    if ((((u32)i << 1) & 1U) != 0U) {
                                        s32 z2 = (s32)prev;
                                        z2 += (s32)prev;
                                        *(s32 *)prev = z2;
                                    }
                            } else {
                                part->draws = NULL;
                            }
                        }
                        if ((((u32)arg1 << 1) & 1U) != 0) {
                            s32 z = count;
                            do { do { do {
                                z += count; z += count; z += count; z += count;
                                z += count; z += count; z += count; z += count;
                            } while (0); } while (0); } while (0);
                            do {
                                z += (s32)dst; z += (s32)dst; z += (s32)dst;
                                
                            } while (0);
                            *(s32 *)arg1 = z;
                        }
                        arg1->lod = (u8)lod;
                    }
                }
            }
        }

        if ((arg1->flags & 8) && arg1->lod == 0 && def->frame <= D_8012946c) {
            def->frame = D_8012946c + 1;
            def->flags ^= 0x10;
            if (def->flags & 0x10) {
                func_80051250(def->tex, 0x120, 0x100000);
            } else {
                func_80051250(def->tex, 0xA0, 0x100000);
            }
        }

        {
            PartNode *head = *arg0;
            arg1->parts[0].next = head;
            if (head != NULL) {
                head->prev = &arg1->parts[0];
            }
            arg1->parts[0].prev = NULL;
            *arg0 = &arg1->parts[0];
        }
        return 1;
    }
    return 0;
}

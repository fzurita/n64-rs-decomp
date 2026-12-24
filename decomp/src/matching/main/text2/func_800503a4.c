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
    f32 r;
    f32 g;
    f32 b;
} ColorScale;

typedef struct {
    u32 flags;
    u32 word1;
} PolyHdr;

typedef struct HalMesh HalMesh;
struct HalMesh {
    HalMesh *next;
    u32 pad4;
    PolyHdr *polys;
    u32 numPolys;
};

typedef struct HalObj HalObj;
struct HalObj {
    HalObj *next;
    u8 pad4[0x1C];
    HalMesh *meshes;
};

static __inline__ u8 scale_ch(u8 c, f32 scale) {
    f32 v = (f32)c * scale;
    if (v < 0.0f) {
        return 0;
    }
    if (v >= 256.0f) {
        return 0xFF;
    }
    return (u8)v;
}

#define SCALE_CH(dst, scale) ((dst) = scale_ch((dst), (scale)))

void func_800503a4(HalObj *arg0, ColorScale *arg1) {
    while (arg0 != NULL) {
        if (arg0->meshes != NULL) {
            HalMesh *mesh = arg0->meshes;
            do {
                if (mesh->polys != NULL) {
                    PolyHdr *poly = mesh->polys;
                    u32 i;
                    for (i = 0; i < mesh->numPolys; i++) {
                        u8 *col = (u8 *)poly + ((poly->word1 >> 10) & 0xFC);
                        if (poly->flags & 0x10) {
                            SCALE_CH(col[0], arg1->r);
                            SCALE_CH(col[1], arg1->g);
                            SCALE_CH(col[2], arg1->b);
                            SCALE_CH(col[4], arg1->r);
                            SCALE_CH(col[5], arg1->g);
                            SCALE_CH(col[6], arg1->b);
                            SCALE_CH(col[8], arg1->r);
                            SCALE_CH(col[9], arg1->g);
                            SCALE_CH(col[10], arg1->b);
                            if (poly->flags & 8) {
                                SCALE_CH(col[12], arg1->r);
                                SCALE_CH(col[13], arg1->g);
                                SCALE_CH(col[14], arg1->b);
                            }
                        } else {
                            SCALE_CH(col[0], arg1->r);
                            SCALE_CH(col[1], arg1->g);
                            SCALE_CH(col[2], arg1->b);
                        }
                        poly = (PolyHdr *)((u8 *)poly + ((poly->word1 >> 22) & 0xFC));
                    }
                }
                mesh = mesh->next;
            } while (mesh != NULL);
        }
        arg0 = arg0->next;
    }
}

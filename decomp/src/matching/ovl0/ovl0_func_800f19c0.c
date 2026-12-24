/* @rodata_f32 0x3f800000=ovl0_D_8009a780 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} GlowVert_800f19c0;

typedef struct {
    u8 pad0[8];
    u8 *polys;
    u32 numPolys;
} HalMesh_800f19c0;

typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x10];
    HalMesh_800f19c0 *prims;
    GlowVert_800f19c0 *verts;
} HalObj_800f19c0;

typedef struct {
    HalObj_800f19c0 *fn;
} GlowEntry_800f19c0;

typedef struct {
    GlowEntry_800f19c0 *entries[4];
    u8 count;
    u8 quads;
    u8 pad12[2];
    GlowVert_800f19c0 *verts[4][4];
    GlowVert_800f19c0 rest[4][4];
    GlowVert_800f19c0 center[4];
    f32 prevSpeed;
    f32 glowScale;
} GlowState_800f19c0;

typedef struct {
    s32 inst;
    u8 pad4[0xB0];
    u16 craftType;
    u8 padB6[0x32];
    f32 speed;
} CraftVars_800f19c0;

extern GlowEntry_800f19c0 *func_80050d5c(s32, void *);
extern s32 ovl0_D_8009a770;
extern s32 ovl0_D_8009a778;
extern GlowState_800f19c0 ovl0_D_800feb28;

void ovl0_func_800f19c0(CraftVars_800f19c0 *cv) {
    u8 g;

    switch (cv->craftType) {
    case 0:
        ovl0_D_800feb28.entries[0] = func_80050d5c(cv->inst, &ovl0_D_8009a770);
        ovl0_D_800feb28.entries[1] = func_80050d5c(cv->inst, &ovl0_D_8009a778);
        ovl0_D_800feb28.count = 2;
        break;
    case 1:
    case 2:
    case 3:
    case 7:
        ovl0_D_800feb28.entries[0] = func_80050d5c(cv->inst, &ovl0_D_8009a770);
        ovl0_D_800feb28.count = 1;
        break;
    default:
        ovl0_D_800feb28.count = 0;
        break;
    }

    ovl0_D_800feb28.quads = 0;
    for (g = 0; g < ovl0_D_800feb28.count; g++) {
        HalObj_800f19c0 *obj = ovl0_D_800feb28.entries[g]->fn;
        u8 *poly;
        u32 p;

        obj->flags &= ~8;
        poly = obj->prims->polys;
        for (p = 0; p < obj->prims->numPolys; p++) {
            u16 *idx = (u16 *)(poly + (*(u16 *)(poly + 4) & 0xFC));

            ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][0] = &obj->verts[idx[0]];
            ovl0_D_800feb28.rest[ovl0_D_800feb28.quads][0] = obj->verts[idx[0]];
            ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][1] = &obj->verts[idx[1]];
            ovl0_D_800feb28.rest[ovl0_D_800feb28.quads][1] = obj->verts[idx[1]];
            ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][2] = &obj->verts[idx[2]];
            ovl0_D_800feb28.rest[ovl0_D_800feb28.quads][2] = obj->verts[idx[2]];
            ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][3] = &obj->verts[idx[3]];
            ovl0_D_800feb28.rest[ovl0_D_800feb28.quads][3] = obj->verts[idx[3]];

            ovl0_D_800feb28.center[ovl0_D_800feb28.quads].x = (u32)(ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][0]->x + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][1]->x +
                                                ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][2]->x + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][3]->x) >> 2;
            ovl0_D_800feb28.center[ovl0_D_800feb28.quads].y = (u32)(ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][0]->y + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][1]->y +
                                                ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][2]->y + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][3]->y) >> 2;
            ovl0_D_800feb28.center[ovl0_D_800feb28.quads].z = (u32)(ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][0]->z + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][1]->z +
                                                ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][2]->z + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][3]->z) >> 2;
            poly += (*(u8 *)(poly + 4) & 0x3F) * 4;
            ovl0_D_800feb28.quads++;
        }
    }
    ovl0_D_800feb28.prevSpeed = cv->speed;
    ovl0_D_800feb28.glowScale = 1.0f;
}

/* @rodata_f32 0x43800000=D_80000618 */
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
    u32 flags;
    u32 offsets;
    u16 matIdx;
} Prim;

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 x, y, z, pad;
} Vec3s;

typedef struct {
    u8 pad00[0xC];
    u32 flags;
    u8 pad10[0x14];
    void *verts;
} MeshObj;

extern void func_80013268(void *, u16 *, void *, void *, u32, void *, s32, MeshObj *);
extern u8 D_8002e5d0[];
extern u8 *D_80107fa4;

void func_8000b1b4(Prim *prim, u32 *colDst, u32 *colSrc, Vec3s *vtxDst, Vec3s *vtxSrc, s32 arg5, MeshObj *obj, u8 mask, u8 count) {
    u32 offsets = prim->offsets;
    s32 i;
    u32 pflags = prim->flags;
    u16 *indices = (u16 *)((u8 *)prim + ((offsets >> 16) & 0xFC));
    u32 *primCols = (u32 *)((u8 *)prim + ((offsets >> 10) & 0xFC));
    u32 oflags = obj->flags;

    if (oflags & 0x40) {
        s32 n = (pflags & 8) ? 4 : 3;
        s32 bit;
        if (oflags & 1) {
            Vec3f *fv = (Vec3f *)obj->verts;
            s32 j = 0;
            bit = 1;
            for (i = 0; i < n; i++, bit <<= 1) {
                if (mask & bit) {
                    Vec3f *p = &fv[indices[i]];
                    vtxDst[j].x = (s16)(s32)(p->x * 256.0f);
                    vtxDst[j].y = (s16)(s32)(p->y * 256.0f);
                    vtxDst[j].z = (s16)(s32)(p->z * 256.0f);
                    j++;
                }
            }
        } else {
            Vec3s *sv = (Vec3s *)obj->verts;
            s32 j = 0;
            bit = 1;
            for (i = 0; i < n; i++, bit <<= 1) {
                if (mask & bit) {
                    vtxDst[j++] = sv[indices[i]];
                }
            }
        }
    } else if (vtxSrc != NULL) {
        for (i = 0; i < count; i++) {
            vtxDst[i] = vtxSrc[i];
        }
    }

    if (obj->flags & 0x20) {
        if ((pflags & 0x40) && !(obj->flags & 0x100000)) {
            func_80013268(colDst, indices, primCols, (u8 *)prim + ((prim->offsets & 0xFC0) >> 4), pflags, (D_80107fa4 != NULL) ? (void *)(D_80107fa4 + prim->matIdx * 0x10) : (void *)D_8002e5d0, arg5, obj);
            return;
        }
        colDst[0] = primCols[0];
        if (pflags & 0x10) {
            colDst[1] = primCols[1];
            colDst[2] = primCols[2];
            if (pflags & 8) {
                colDst[3] = primCols[3];
            }
        } else if (pflags & 0x20) {
            colDst[1] = primCols[0];
            colDst[2] = primCols[0];
            if (pflags & 8) {
                colDst[3] = primCols[0];
            }
        }
    } else if (colSrc != NULL) {
        if (pflags & 0x30) {
            i = (pflags & 8) ? 3 : 2;
        } else {
            i = 0;
        }
        for (; i >= 0; i--) {
            colDst[i] = colSrc[i];
        }
    }
}

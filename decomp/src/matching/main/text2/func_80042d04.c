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
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u16 prev;
    u16 next;
    u16 kind;
    u16 pad6;
    void *ptr;
} LinkNode;

typedef struct {
    u8 pad0[0x10];
    f32 scaleY;
} WorldMap;

typedef struct {
    u8 pad0[8];
    u16 parentIdx;
    u16 normSlot[5];
    u16 flags;
    u16 pad16;
    s16 tx;
    s16 tz;
    u16 pad1C;
    u16 linkIdx;
    u8 pad20[0x10];
    u8 lod;
    u8 pad31[0x13];
    s8 *heights;
    Color *colorPtr;
    u8 pad4C[8];
    Color colors[25];
} CacheTile;

extern Color *func_8003d5a4(CacheTile *);
extern void func_80040be4(CacheTile *, WorldMap *);
extern void func_80040f8c(CacheTile *, WorldMap *);
extern void func_80041388(CacheTile *, WorldMap *);
extern void func_80041e68(CacheTile *);
extern void func_80042a18(Color *, Vec3f *, void **, Color *, f32, f32, f32);

extern WorldMap D_80127990;
extern LinkNode *D_80127b9c;
extern Color (*D_80128620)[25];
extern Vec3f *D_80128624;
extern CacheTile *D_8012862c;
extern s32 D_80128644;

void func_80042d04(CacheTile *arg0) {
    void *lights[10];
    Color *baseColors;
    Color *dstColors;
    s32 idx;
    s32 count;
    s8 *h;
    f32 baseX;
    f32 baseZ;
    f32 scaleY;
    Vec3f *norm;

    if (arg0->flags & 0x20) {
        if (arg0->flags & 0x40) {
            arg0->colorPtr = func_8003d5a4(arg0);
            return;
        }
        {
            CacheTile *parent = &D_8012862c[arg0->parentIdx];
            if (!(parent->flags & 0x40)) {
                if ((parent->flags & 3) == 0) {
                    arg0->colorPtr = parent->colors;
                    return;
                }
                if (parent->lod < 3 && (parent->flags & 3) == 3) {
                    func_80040be4(parent, &D_80127990);
                }
                if (parent->lod < 2 && (parent->flags & 3) == 2) {
                    func_80040f8c(parent, &D_80127990);
                }
                if (parent->lod == 0) {
                    func_80041388(parent, &D_80127990);
                }
                func_80041e68(parent);
            }
            arg0->colorPtr = parent->colors;
            return;
        }
    }

    if (!(arg0->flags & 0x40)) {
        if (arg0->lod < (arg0->flags & 3)) {
            if (arg0->lod < 3 && (arg0->flags & 3) == 3) {
                func_80040be4(arg0, &D_80127990);
            }
            if (arg0->lod < 2 && (arg0->flags & 3) == 2) {
                func_80040f8c(arg0, &D_80127990);
            }
            if (arg0->lod == 0) {
                func_80041388(arg0, &D_80127990);
            }
            func_80041e68(arg0);
            arg0->colors[0].a = 1;
        }
    }

    baseColors = arg0->colors;
    if (arg0->flags & 0xC0) {
        baseColors = func_8003d5a4(arg0);
    }

    idx = D_80127b9c[arg0->linkIdx].next;
    if (idx == 0xFFFF || D_80127b9c[idx].kind != 1) {
        arg0->colorPtr = baseColors;
        return;
    }

    if (D_80128644 <= 0) {
        arg0->colorPtr = arg0->colors;
        return;
    }

    D_80128644--;
    dstColors = D_80128620[D_80128644];
    arg0->colorPtr = dstColors;

    count = 0;
    do {
        lights[count++] = D_80127b9c[idx].ptr;
        idx = D_80127b9c[idx].next;
    } while (idx != 0xFFFF && D_80127b9c[idx].kind == 1 && count < 8);
    lights[count] = NULL;

    baseX = (f32)arg0->tx;
    h = arg0->heights;
    baseZ = (f32)arg0->tz;
    scaleY = D_80127990.scaleY * 0.00390625f * 0.5f;

    norm = &D_80128624[arg0->normSlot[0]];
    func_80042a18(&dstColors[0], norm++, lights, &baseColors[0], baseX + 0.0f, (f32)h[0] * scaleY, baseZ + 0.0f);
    func_80042a18(&dstColors[4], norm++, lights, &baseColors[4], baseX + 1.0f, (f32)h[4] * scaleY, baseZ + 0.0f);
    func_80042a18(&dstColors[20], norm++, lights, &baseColors[20], baseX + 0.0f, (f32)h[20] * scaleY, baseZ + 1.0f);
    func_80042a18(&dstColors[24], norm++, lights, &baseColors[24], baseX + 1.0f, (f32)h[24] * scaleY, baseZ + 1.0f);

    if (arg0->lod < 2) {
        norm = &D_80128624[arg0->normSlot[1]];
        func_80042a18(&dstColors[2], norm++, lights, &baseColors[2], baseX + 0.5f, (f32)h[2] * scaleY, baseZ + 0.0f);
        func_80042a18(&dstColors[10], norm++, lights, &baseColors[10], baseX + 0.0f, (f32)h[10] * scaleY, baseZ + 0.5f);
        func_80042a18(&dstColors[12], norm++, lights, &baseColors[12], baseX + 0.5f, (f32)h[12] * scaleY, baseZ + 0.5f);
        func_80042a18(&dstColors[14], norm++, lights, &baseColors[14], baseX + 1.0f, (f32)h[14] * scaleY, baseZ + 0.5f);
        func_80042a18(&dstColors[22], norm++, lights, &baseColors[22], baseX + 0.5f, (f32)h[22] * scaleY, baseZ + 1.0f);

        if (arg0->lod == 0) {
            norm = &D_80128624[arg0->normSlot[2]];
            func_80042a18(&dstColors[5], norm++, lights, &baseColors[5], baseX + 0.0f, (f32)h[5] * scaleY, baseZ + 0.25f);
            func_80042a18(&dstColors[6], norm++, lights, &baseColors[6], baseX + 0.25f, (f32)h[6] * scaleY, baseZ + 0.25f);
            func_80042a18(&dstColors[7], norm++, lights, &baseColors[7], baseX + 0.5f, (f32)h[7] * scaleY, baseZ + 0.25f);
            func_80042a18(&dstColors[8], norm++, lights, &baseColors[8], baseX + 0.75f, (f32)h[8] * scaleY, baseZ + 0.25f);
            func_80042a18(&dstColors[9], norm++, lights, &baseColors[9], baseX + 1.0f, (f32)h[9] * scaleY, baseZ + 0.25f);

            norm = &D_80128624[arg0->normSlot[3]];
            func_80042a18(&dstColors[15], norm++, lights, &baseColors[15], baseX + 0.0f, (f32)h[15] * scaleY, baseZ + 0.75f);
            func_80042a18(&dstColors[16], norm++, lights, &baseColors[16], baseX + 0.25f, (f32)h[16] * scaleY, baseZ + 0.75f);
            func_80042a18(&dstColors[17], norm++, lights, &baseColors[17], baseX + 0.5f, (f32)h[17] * scaleY, baseZ + 0.75f);
            func_80042a18(&dstColors[18], norm++, lights, &baseColors[18], baseX + 0.75f, (f32)h[18] * scaleY, baseZ + 0.75f);
            func_80042a18(&dstColors[19], norm++, lights, &baseColors[19], baseX + 1.0f, (f32)h[19] * scaleY, baseZ + 0.75f);

            norm = &D_80128624[arg0->normSlot[4]];
            func_80042a18(&dstColors[1], norm++, lights, &baseColors[1], baseX + 0.25f, (f32)h[1] * scaleY, baseZ + 0.0f);
            func_80042a18(&dstColors[3], norm++, lights, &baseColors[3], baseX + 0.75f, (f32)h[3] * scaleY, baseZ + 0.0f);
            func_80042a18(&dstColors[11], norm++, lights, &baseColors[11], baseX + 0.25f, (f32)h[11] * scaleY, baseZ + 0.5f);
            func_80042a18(&dstColors[13], norm++, lights, &baseColors[13], baseX + 0.75f, (f32)h[13] * scaleY, baseZ + 0.5f);
            func_80042a18(&dstColors[21], norm++, lights, &baseColors[21], baseX + 0.25f, (f32)h[21] * scaleY, baseZ + 1.0f);
            norm = &D_80128624[arg0->normSlot[0]];
            func_80042a18(&dstColors[23], norm + 4, lights, &baseColors[23], baseX + 0.75f, (f32)h[23] * scaleY, baseZ + 1.0f);
        }
    }
}

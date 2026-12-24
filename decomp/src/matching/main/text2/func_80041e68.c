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
    u8 pad0[8];
    u16 *cells;
    u8 padC[4];
    f32 scaleY;
    u8 pad14[0x24];
    u16 width;
    u16 height;
} WorldMap;

typedef struct {
    u8 pad0[0xA];
    u16 normSlot[5];
    u16 flags;
    u16 pad16;
    s16 tx;
    s16 tz;
    u8 pad1C[0x14];
    u8 lod;
    u8 pad31[0x13];
    s8 *heights;
    Color *colorPtr;
    u8 pad4C[8];
    Color colors[25];
} CacheTile;

extern void func_80041a94(Color *, Vec3f *, void **, f32, f32, f32);

extern WorldMap D_80127990;
extern LinkNode *D_80127b9c;
extern Vec3f *D_80128624;

void func_80041e68(CacheTile *arg0) {
    void *lights[10];
    u16 idx;
    s32 count = 0;
    s8 *h;
    f32 baseX;
    f32 baseZ;
    f32 scaleY;
    Vec3f *norm;

    if (D_80127990.cells != NULL) {
        idx = D_80127990.cells[arg0->tx + arg0->tz * D_80127990.width];
        if (idx != 0xFFFF) {
            idx = D_80127b9c[idx & 0x7FFF].next;
            if (idx != 0xFFFF) {
                do {
                    if (D_80127b9c[idx].kind == 2) {
                        lights[count++] = D_80127b9c[idx].ptr;
                    }
                    if (count >= 9) {
                        break;
                    }
                    idx = D_80127b9c[idx].next;
                } while (idx != 0xFFFF);
            }
        }
    }
    lights[count] = NULL;

    h = arg0->heights;
    baseX = (f32)arg0->tx;
    baseZ = (f32)arg0->tz;
    scaleY = D_80127990.scaleY * 0.00390625f * 0.5f;

    norm = &D_80128624[arg0->normSlot[0]];
    func_80041a94(&arg0->colors[0], norm++, lights, baseX + 0.0f, (f32)h[0] * scaleY, baseZ + 0.0f);
    func_80041a94(&arg0->colors[4], norm++, lights, baseX + 1.0f, (f32)h[4] * scaleY, baseZ + 0.0f);
    func_80041a94(&arg0->colors[20], norm++, lights, baseX + 0.0f, (f32)h[20] * scaleY, baseZ + 1.0f);
    func_80041a94(&arg0->colors[24], norm++, lights, baseX + 1.0f, (f32)h[24] * scaleY, baseZ + 1.0f);

    if (arg0->lod < 2) {
        norm = &D_80128624[arg0->normSlot[1]];
        func_80041a94(&arg0->colors[2], norm++, lights, baseX + 0.5f, (f32)h[2] * scaleY, baseZ + 0.0f);
        func_80041a94(&arg0->colors[10], norm++, lights, baseX + 0.0f, (f32)h[10] * scaleY, baseZ + 0.5f);
        func_80041a94(&arg0->colors[12], norm++, lights, baseX + 0.5f, (f32)h[12] * scaleY, baseZ + 0.5f);
        func_80041a94(&arg0->colors[14], norm++, lights, baseX + 1.0f, (f32)h[14] * scaleY, baseZ + 0.5f);
        func_80041a94(&arg0->colors[22], norm++, lights, baseX + 0.5f, (f32)h[22] * scaleY, baseZ + 1.0f);

        if (arg0->lod == 0) {
            norm = &D_80128624[arg0->normSlot[2]];
            func_80041a94(&arg0->colors[5], norm++, lights, baseX + 0.0f, (f32)h[5] * scaleY, baseZ + 0.25f);
            func_80041a94(&arg0->colors[6], norm++, lights, baseX + 0.25f, (f32)h[6] * scaleY, baseZ + 0.25f);
            func_80041a94(&arg0->colors[7], norm++, lights, baseX + 0.5f, (f32)h[7] * scaleY, baseZ + 0.25f);
            func_80041a94(&arg0->colors[8], norm++, lights, baseX + 0.75f, (f32)h[8] * scaleY, baseZ + 0.25f);
            func_80041a94(&arg0->colors[9], norm++, lights, baseX + 1.0f, (f32)h[9] * scaleY, baseZ + 0.25f);

            norm = &D_80128624[arg0->normSlot[3]];
            func_80041a94(&arg0->colors[15], norm++, lights, baseX + 0.0f, (f32)h[15] * scaleY, baseZ + 0.75f);
            func_80041a94(&arg0->colors[16], norm++, lights, baseX + 0.25f, (f32)h[16] * scaleY, baseZ + 0.75f);
            func_80041a94(&arg0->colors[17], norm++, lights, baseX + 0.5f, (f32)h[17] * scaleY, baseZ + 0.75f);
            func_80041a94(&arg0->colors[18], norm++, lights, baseX + 0.75f, (f32)h[18] * scaleY, baseZ + 0.75f);
            func_80041a94(&arg0->colors[19], norm++, lights, baseX + 1.0f, (f32)h[19] * scaleY, baseZ + 0.75f);

            norm = &D_80128624[arg0->normSlot[4]];
            func_80041a94(&arg0->colors[1], norm++, lights, baseX + 0.25f, (f32)h[1] * scaleY, baseZ + 0.0f);
            func_80041a94(&arg0->colors[3], norm++, lights, baseX + 0.75f, (f32)h[3] * scaleY, baseZ + 0.0f);
            func_80041a94(&arg0->colors[11], norm++, lights, baseX + 0.25f, (f32)h[11] * scaleY, baseZ + 0.5f);
            func_80041a94(&arg0->colors[13], norm++, lights, baseX + 0.75f, (f32)h[13] * scaleY, baseZ + 0.5f);
            func_80041a94(&arg0->colors[21], norm++, lights, baseX + 0.25f, (f32)h[21] * scaleY, baseZ + 1.0f);
            norm = &D_80128624[arg0->normSlot[0]];
            func_80041a94(&arg0->colors[23], norm + 4, lights, baseX + 0.75f, (f32)h[23] * scaleY, baseZ + 1.0f);
        }
    }
}

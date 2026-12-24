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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[8];
    Vec3f *pos;
} GameObj;

typedef struct {
    u16 ofs;
    u8 saved[4];
} RadarBlip;

typedef struct {
    u8 image[0x800];
    u8 pad800[0x438];
    RadarBlip blips[0x40];
    u16 numBlips;
} Radar;

extern u16 func_80036ff8(u16, void *);
extern u16 func_800362c4(void *);
extern GameObj *func_8003750c(u16);

extern u8 ovl0_D_800fbbd4[];
extern u16 D_8012a130[];
extern f32 ovl0_D_800fbbd0;
extern s16 ovl0_D_800fdbe0[];

void ovl0_func_800b6a90(Radar *r, Vec3f *player) {
    s32 minX = (s32)((player->x / 2.0f) * 2.0f - 28.8f);
    s32 maxX = (s32)((player->x / 2.0f) * 2.0f + 28.8f);
    s32 minZ = (s32)((player->z / 2.0f) * 2.0f - 28.8f);
    s32 maxZ = (s32)((player->z / 2.0f) * 2.0f + 28.8f);
    s32 i = 0;
    s32 n = 0;

    for (; ovl0_D_800fbbd4[i] != 0xFF && n < 0x40; i += 2) {
        u8 colour = ovl0_D_800fbbd4[i + 1];
        s32 it[2];
        s16 near = 0;
        u16 id;

        for (id = func_80036ff8(D_8012a130[ovl0_D_800fbbd4[i]], it); id != 0xFFFF; id = func_800362c4(it)) {
            GameObj *o = func_8003750c(id);
            Vec3f *pos;
            s32 x;
            s32 z;
            u16 ofs;

            if (o == NULL) {
                continue;
            }
            pos = o->pos;
            if (pos == NULL) {
                continue;
            }
            x = (s32)((pos->x / 2.0f) * 2.0f - 1.0f);
            z = (s32)((pos->z / 2.0f) * 2.0f - 1.0f);
            if (x <= minX || x >= maxX || z <= minZ || z >= maxZ) {
                continue;
            }
            ofs = (u16)(((x & 0x3F) >> 1) + ((z & 0x3F) << 5));
            r->blips[n].ofs = ofs;
            r->blips[n].saved[0] = r->image[ofs];
            r->blips[n].saved[1] = r->image[(ofs + 1) & 0x7FF];
            r->blips[n].saved[2] = r->image[(ofs + 0x20) & 0x7FF];
            r->blips[n].saved[3] = r->image[(ofs + 0x21) & 0x7FF];
            if (colour == 0xE) {
                if (x & 1) {
                    r->image[ofs] = (r->image[ofs] & 0xF0) | colour;
                } else {
                    r->image[ofs] = (r->image[ofs] & 0x0F) | (u8)(colour << 4);
                }
            } else if (x & 1) {
                r->image[ofs] = (r->image[ofs] & 0xF0) | colour;
                ofs = (ofs + 1) & 0x7FF;
                r->image[ofs] = (r->image[ofs] & 0x0F) | (u8)(colour << 4);
                ofs = (ofs + 0x1F) & 0x7FF;
                r->image[ofs] = (r->image[ofs] & 0xF0) | colour;
                ofs = (ofs + 1) & 0x7FF;
                r->image[ofs] = (r->image[ofs] & 0x0F) | (u8)(colour << 4);
            } else {
                r->image[ofs] = colour | (u8)(colour << 4);
                r->image[(ofs + 0x20) & 0x7FF] = colour | (u8)(colour << 4);
            }
            n++;
            if (n >= 0x40) {
                break;
            }
            if ((pos->x - player->x) * (pos->x - player->x) +
                (pos->z - player->z) * (pos->z - player->z) < ovl0_D_800fbbd0 * ovl0_D_800fbbd0) {
                near++;
            }
        }
        ovl0_D_800fdbe0[i >> 1] = near;
    }
    r->numBlips = n;
}

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 image[0x85C];
    s16 cell_x;
    s16 cell_z;
} Radar;

typedef struct {
    u16 *tile_map;
    u8 *tile_records;
    u8 pad8[0x38 - 8];
    u16 map_width;
    u16 map_height;
} WorldMap;

extern WorldMap D_80127990;

static __inline__ u8 radar_texels(const u8 *rec, s32 i) {
    return (u8)((((((s8)rec[i] + 0x80) << 4) / 0x16) & 0xF0) | (((u32)((s32)rec[i + 2] - 0x80) & 0xFFU) / 0x16U));
}

void ovl0_func_800b5c0c(Radar *r, s32 row) {
    s32 x = r->cell_x - 0x10;
    s32 end = r->cell_x + 0x10;
    s32 max_x = D_80127990.map_width - 1;
    u8 *dst = r->image + ((row & 0x1F) << 6);
    u16 *cell;
    u8 *tiles;

    if (row < 0) {
        cell = D_80127990.tile_map;
    } else if (row < D_80127990.map_height) {
        cell = D_80127990.tile_map + row * D_80127990.map_width;
    } else {
        cell = D_80127990.tile_map + (D_80127990.map_height - 1) * D_80127990.map_width;
    }

    if (x > 0) {
        if (x <= max_x) {
            cell += x;
        } else {
            cell += max_x;
        }
    }

    tiles = D_80127990.tile_records;
    while (x < end) {
        u8 *rec = tiles + (*cell & 0x1FFF) * 0x1E;
        u8 *p = dst + (x & 0x1F);
        p[0] = radar_texels(rec, 5);
        p[0x20] = radar_texels(rec, 0xF);
        x++;
        if (x > 0 && x < max_x) {
            cell++;
        }
    }
}

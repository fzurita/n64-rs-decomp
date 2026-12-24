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

void ovl0_func_800b5a60(Radar *r, s32 col) {
    s32 z = r->cell_z - 0x10;
    s32 end = r->cell_z + 0x10;
    s32 max_z = D_80127990.map_height - 1;
    u8 *dst = r->image + (col & 0x1F);
    u16 *cell;
    u8 *tiles;

    if (col < 0) {
        cell = D_80127990.tile_map;
    } else if (col >= D_80127990.map_width) {
        cell = D_80127990.tile_map + (D_80127990.map_width - 1);
    } else {
        cell = D_80127990.tile_map + col;
    }

    if (z > 0) {
        if (z <= max_z) {
            cell += z * D_80127990.map_width;
        } else {
            cell += max_z * D_80127990.map_width;
        }
    }

    tiles = D_80127990.tile_records;
    while (z < end) {
        u8 *rec = tiles + (*cell & 0x1FFF) * 0x1E;
        u8 *p = dst + ((z & 0x1F) << 6);
        p[0] = radar_texels(rec, 5);
        p[0x20] = radar_texels(rec, 0xF);
        z++;
        if (z > 0 && z < max_z) {
            cell += D_80127990.map_width;
        }
    }
}

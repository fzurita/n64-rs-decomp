/* @rodata_f32 0x437f0000=ovl2_D_80096d40 0x4f000000=ovl2_D_80096d44 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad[0x2F];
    u8 alpha;
} Layer;

typedef struct {
    u8 pad[0xC];
    Layer *layer;
} Backdrop;

extern Backdrop *ovl2_D_800a1914;
extern u8 ovl2_D_800a1918;
extern f32 ovl2_D_800a2ec8;

u8 ovl2_func_800a0538(s32 arg0, s32 arg1, f32 arg2) {
    if (ovl2_D_800a1914) {
        f32 a = ovl2_D_800a2ec8 * arg2 + (f32)ovl2_D_800a1914->layer->alpha;
        if (a > 255.0f) {
            ovl2_D_800a1914->layer->alpha = 0xFF;
            if (++ovl2_D_800a1918 > 6) {
                return 1;
            }
        } else {
            ovl2_D_800a1914->layer->alpha = (u8)a;
        }
    }
    return 0;
}

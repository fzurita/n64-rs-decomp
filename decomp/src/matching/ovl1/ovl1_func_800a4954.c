/* @rodata_f64 0x41f0000000000000=ovl1_D_80096d48 */
/* @rodata_f32 0x4f000000=ovl1_D_80096d50 */
/* @rodata_f32 0x3c800000=ovl1_D_80096d54 */
/* @rodata_f32 0x44da4000=ovl1_D_80096d58 */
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

typedef struct MatDef {
    u32 words[9];
} MatDef;

typedef struct TexDef {
    u8 *mip[2];
    u32 words[11];
} TexDef;

extern u16 func_8001d284(MatDef *, TexDef *, s32);
extern f32 func_8005ad34(f32);

extern const MatDef ovl1_D_80096c84;
extern const MatDef ovl1_D_80096ca8;
extern const TexDef ovl1_D_80096cd4;
extern const TexDef ovl1_D_80096d10;
extern u16 ovl1_D_800bfa50;
extern u16 ovl1_D_800bfa52;

void ovl1_func_800a4954(f32 scale) {
    u8 opaque[512];
    u8 alphaTD[512];
    u8 alphaLR[512];
    MatDef matLR;
    MatDef matTD;
    TexDef texLR;
    TexDef texTD;
    u32 i;
    u32 j;

    matLR = ovl1_D_80096c84;
    matTD = ovl1_D_80096ca8;
    texLR = ovl1_D_80096cd4;
    texTD = ovl1_D_80096d10;

    for (i = 0; i < 64; i++) {
        for (j = 0; j < 8; j++) {
            f32 v;
            opaque[i * 8 + j] = 0xFF;
            v = func_8005ad34((f32)i / 64.0f) * 1746.0f;
            if (scale < v) {
                v = scale;
            }
            alphaTD[i * 8 + j] = (u8)(u32)v;
            alphaLR[j * 64 + i] = (u8)(u32)v;
        }
    }

    texTD.mip[0] = opaque;
    texTD.mip[1] = alphaTD;
    texLR.mip[0] = opaque;
    texLR.mip[1] = alphaLR;

    ovl1_D_800bfa50 = func_8001d284(&matLR, &texLR, 1);
    ovl1_D_800bfa52 = func_8001d284(&matTD, &texTD, 1);
}

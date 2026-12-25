/* @rodata_f32 0x3fec835e=ovl1_D_80096f34,ovl1_D_80096f44 0x3f8a8bd4=ovl1_D_80096f38,ovl1_D_80096f50 0x3fb504f3=ovl1_D_80096f3c,ovl1_D_80096f48 0xc0273d75=ovl1_D_80096f40,ovl1_D_80096f4c */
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

typedef struct JpegComp {
    u8 pad00[3];
    u8 quantIdx;
    u32 pad04;
    u32 rowStride;
    u32 pad0C;
    u8 *outBuf;
    u8 pad14[0x18];
} JpegComp;

typedef struct JpegDec {
    u8 pad00[0x50];
    u8 *rangeLimit;
    u8 pad54[0x2A4];
    f32 quantTbl[4][64];
    JpegComp comps[4];
} JpegDec;

void ovl1_func_800a6b58(JpegDec *dec, u8 compIdx, s16 *inptr, s32 outX, s32 outY) {
    f32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    f32 tmp10, tmp11, tmp12, tmp13;
    f32 z5, z10, z11, z12, z13;
    f32 *quantptr;
    f32 *wsptr;
    u8 *outptr;
    u8 *rangeLimit;
    u32 ctr;
    f32 workspace[64];

    quantptr = dec->quantTbl[dec->comps[compIdx].quantIdx];
    rangeLimit = dec->rangeLimit + 128;
    wsptr = workspace;
    for (ctr = 8; ctr > 0; ctr--) {
        if (inptr[8] == 0 && inptr[16] == 0 && inptr[24] == 0 && inptr[32] == 0 &&
            inptr[40] == 0 && inptr[48] == 0 && inptr[56] == 0) {
            f32 dcval = (f32)inptr[0] * quantptr[0];
            wsptr[56] = dcval;
            wsptr[48] = dcval;
            wsptr[40] = dcval;
            wsptr[32] = dcval;
            wsptr[24] = dcval;
            wsptr[16] = dcval;
            wsptr[8] = dcval;
            wsptr[0] = dcval;
            inptr++;
            quantptr++;
            wsptr++;
            continue;
        }
        tmp0 = (f32)inptr[0] * quantptr[0];
        tmp1 = (f32)inptr[16] * quantptr[16];
        tmp2 = (f32)inptr[32] * quantptr[32];
        tmp3 = (f32)inptr[48] * quantptr[48];

        tmp10 = tmp0 + tmp2;
        tmp11 = tmp0 - tmp2;
        tmp13 = tmp1 + tmp3;
        tmp12 = (tmp1 - tmp3) * 1.414213562f - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        tmp4 = (f32)inptr[8] * quantptr[8];
        tmp5 = (f32)inptr[24] * quantptr[24];
        tmp6 = (f32)inptr[40] * quantptr[40];
        tmp7 = (f32)inptr[56] * quantptr[56];

        z13 = tmp6 + tmp5;
        z10 = tmp6 - tmp5;
        z11 = tmp4 + tmp7;
        z12 = tmp4 - tmp7;

        tmp7 = z11 + z13;
        tmp11 = (z11 - z13) * 1.414213562f;

        z5 = (z10 + z12) * 1.847759065f;
        tmp10 = 1.082392200f * z12 - z5;
        tmp12 = -2.613125930f * z10 + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        wsptr[0] = tmp0 + tmp7;
        wsptr[56] = tmp0 - tmp7;
        wsptr[8] = tmp1 + tmp6;
        wsptr[48] = tmp1 - tmp6;
        wsptr[16] = tmp2 + tmp5;
        wsptr[40] = tmp2 - tmp5;
        wsptr[32] = tmp3 + tmp4;
        wsptr[24] = tmp3 - tmp4;

        inptr++;
        quantptr++;
        wsptr++;
    }

    wsptr = workspace;
    for (ctr = 0; ctr < 8; ctr++) {
        outptr = &dec->comps[compIdx].outBuf[outX + (outY + ctr) * dec->comps[compIdx].rowStride];

        tmp10 = wsptr[0] + wsptr[4];
        tmp11 = wsptr[0] - wsptr[4];
        tmp13 = wsptr[2] + wsptr[6];
        tmp12 = (wsptr[2] - wsptr[6]) * 1.414213562f - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        z13 = wsptr[5] + wsptr[3];
        z10 = wsptr[5] - wsptr[3];
        z11 = wsptr[1] + wsptr[7];
        z12 = wsptr[1] - wsptr[7];

        tmp7 = z11 + z13;
        tmp11 = (z11 - z13) * 1.414213562f;

        z5 = (z10 + z12) * 1.847759065f;
        tmp10 = 1.082392200f * z12 - z5;
        tmp12 = -2.613125930f * z10 + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        outptr[0] = rangeLimit[(((s32)(tmp0 + tmp7) + 4) >> 3) & 0x3FF];
        outptr[7] = rangeLimit[(((s32)(tmp0 - tmp7) + 4) >> 3) & 0x3FF];
        outptr[1] = rangeLimit[(((s32)(tmp1 + tmp6) + 4) >> 3) & 0x3FF];
        outptr[6] = rangeLimit[(((s32)(tmp1 - tmp6) + 4) >> 3) & 0x3FF];
        outptr[2] = rangeLimit[(((s32)(tmp2 + tmp5) + 4) >> 3) & 0x3FF];
        outptr[5] = rangeLimit[(((s32)(tmp2 - tmp5) + 4) >> 3) & 0x3FF];
        outptr[4] = rangeLimit[(((s32)(tmp3 + tmp4) + 4) >> 3) & 0x3FF];
        outptr[3] = rangeLimit[(((s32)(tmp3 - tmp4) + 4) >> 3) & 0x3FF];
        wsptr += 8;
    }
}

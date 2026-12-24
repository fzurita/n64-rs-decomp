typedef float f32;

void func_8001700c(f32 *dst, f32 *src) {
    f32 c0 = src[4] * src[8] - src[7] * src[5];
    f32 c1 = -(src[3] * src[8] - src[6] * src[5]);
    f32 c2 = src[3] * src[7] - src[6] * src[4];
    f32 inv_det = 1.0f / (src[0] * c0 + src[1] * c1 + src[2] * c2);
    f32 neg_inv_det;

    dst[0] = inv_det * c0;
    dst[3] = inv_det * c1;
    dst[6] = inv_det * c2;
    neg_inv_det = -inv_det;
    dst[1] = neg_inv_det * (src[1] * src[8] - src[7] * src[2]);
    dst[4] = inv_det * (src[0] * src[8] - src[6] * src[2]);
    dst[7] = neg_inv_det * (src[0] * src[7] - src[6] * src[1]);
    dst[2] = inv_det * (src[1] * src[5] - src[4] * src[2]);
    dst[5] = neg_inv_det * (src[0] * src[5] - src[3] * src[2]);
    dst[8] = inv_det * (src[0] * src[4] - src[3] * src[1]);

    dst[9] = -src[9] * dst[0] - src[10] * dst[1] - src[11] * dst[2];
    dst[10] = -src[9] * dst[3] - src[10] * dst[4] - src[11] * dst[5];
    dst[11] = -src[9] * dst[6] - src[10] * dst[7] - src[11] * dst[8];
}

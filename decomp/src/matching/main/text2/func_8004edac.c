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

void func_8004edac(void *arg0, void *arg1) {
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_t2;
    s32 temp_t3;
    s32 var_t4;
    u8 *var_t5;
    u32 off;
    u8 *temp_a0;
    void *temp_v0;
    u8 *temp_v1_2;
    u8 *var_t0;

    temp_v0 = (*(void **)((s8 *)(*(void **)((s8 *)(arg0) + 0x1C)) + 0x20));
    var_t0 = (*(u8 **)((s8 *)(temp_v0) + 8));
    var_t4 = (*(s32 *)((s8 *)(temp_v0) + 0xC));
    var_t5 = (*(u8 **)((s8 *)(*(void **)((s8 *)(*(void **)((s8 *)(*(void **)((s8 *)(*(void **)(arg0)) + 0x10)) + 0x10)) + 0x20)) + 8));
    temp_t3 = ((*(u8 *)(arg1)) << 8) / 255;
    temp_t2 = ((*(u8 *)((s8 *)(arg1) + 1)) << 8) / 255;
    temp_a2 = ((*(u8 *)((s8 *)(arg1) + 2)) << 8) / 255;
    temp_a1 = ((*(u8 *)((s8 *)(arg1) + 3)) << 8) / 255;
    if (var_t4 > 0) {
        do {
            off = ((*(u32 *)(var_t0 + 4)) & 0x3F000) >> 0xA;
            temp_a0 = var_t5 + off;
            temp_v1_2 = var_t0 + off;
            temp_v1_2[0] = (s8)((temp_a0[0] * temp_t3) >> 8);
            temp_v1_2[1] = (s8)((temp_a0[1] * temp_t2) >> 8);
            temp_v1_2[2] = (s8)((temp_a0[2] * temp_a2) >> 8);
            temp_v1_2[3] = (s8)((temp_a0[3] * temp_a1) >> 8);
            if ((*(s32 *)(var_t0)) & 0x10) {
                temp_v1_2[4] = (s8)((temp_a0[4] * temp_t3) >> 8);
                temp_v1_2[5] = (s8)((temp_a0[5] * temp_t2) >> 8);
                temp_v1_2[6] = (s8)((temp_a0[6] * temp_a2) >> 8);
                temp_v1_2[7] = (s8)((temp_a0[7] * temp_a1) >> 8);
                temp_v1_2[8] = (s8)((temp_a0[8] * temp_t3) >> 8);
                temp_v1_2[9] = (s8)((temp_a0[9] * temp_t2) >> 8);
                temp_v1_2[10] = (s8)((temp_a0[10] * temp_a2) >> 8);
                temp_v1_2[11] = (s8)((temp_a0[11] * temp_a1) >> 8);
                if ((*(s32 *)(var_t0)) & 8) {
                    temp_v1_2[12] = (s8)((temp_a0[0] * temp_t3) >> 8);
                    temp_v1_2[13] = (s8)((temp_a0[1] * temp_t2) >> 8);
                    temp_v1_2[14] = (s8)((temp_a0[2] * temp_a2) >> 8);
                    temp_v1_2[15] = (s8)((temp_a0[3] * temp_a1) >> 8);
                }
            }
            var_t4 -= 1;
            off = ((*(u32 *)(var_t0 + 4)) & 0x3F000000) >> 0x16;
            var_t0 += off;
            var_t5 += off;
        } while (var_t4 > 0);
    }
}

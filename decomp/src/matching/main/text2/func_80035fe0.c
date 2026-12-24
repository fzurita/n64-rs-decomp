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

typedef struct M2cAutoStruct_func_80035fe0_arg0 { u8 pad_0[0x4]; s32 f_0x4; u8 pad_1[0xC]; u16 f_0x14; u8 pad_2[0x2]; u8 f_0x18; } M2cAutoStruct_func_80035fe0_arg0;
typedef struct M2cAutoStruct_func_80035fe0_temp_a1 { u8 f_0x0; u8 pad_0[0x43]; void *f_0x44; s32 f_0x48; } M2cAutoStruct_func_80035fe0_temp_a1;

extern void func_8000227c();
extern s32 D_80121790;
extern s32 D_80121794;

void func_80035fe0(M2cAutoStruct_func_80035fe0_arg0 *arg0) {
    s32 *var_a3;
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_v0_2;
    s32 temp_v0_5;
    u16 temp_v1;
    u8 temp_v0;
    M2cAutoStruct_func_80035fe0_temp_a1 *temp_a1;
    void *temp_v0_3;
    void *temp_v0_4;

    temp_v1 = arg0->f_0x14;
    if (temp_v1 & 4) {
        temp_a0 = arg0->f_0x4;
        if (temp_a0 != 0) {
            func_8000227c(temp_a0);
        }
    } else {
        if (temp_v1 & 1) {
            var_a3 = &D_80121790;
        } else {
            var_a3 = &D_80121794;
        }
        if (arg0->f_0x14 & 1) {
            u32 base = (u32)arg0->f_0x4 - 0x4C;
            u32 off = (u32)arg0->f_0x18 << 7;
            temp_a1 = (M2cAutoStruct_func_80035fe0_temp_a1 *)(base - off);
        } else {
            u32 base = (u32)arg0->f_0x4 - 0x4C;
            u32 off = (u32)arg0->f_0x18 << 8;
            temp_a1 = (M2cAutoStruct_func_80035fe0_temp_a1 *)(base - off);
        }
        temp_v0 = temp_a1->f_0x0 + 1;
        temp_a1->f_0x0 = temp_v0;
        (*(u8 *)((s8 *)(((unsigned char *)(temp_a1) + (s8) temp_v0)) + (1))) = (u8) arg0->f_0x18;
        if (temp_a1->f_0x48 == 0) {
            if ((temp_a1->f_0x44 == NULL) && ((s8) temp_a1->f_0x0 == 0)) {
                temp_v0_2 = *var_a3;
                temp_a1->f_0x48 = temp_v0_2;
                if (temp_v0_2 != 0) {
                    (*(s32 **)((s8 *)(temp_v0_2) + (0x44))) = temp_a1;
                }
                *var_a3 = (s32) temp_a1;
            } else if (temp_a1->f_0x48 != 0) {
                goto block_16;
            }
        } else {
block_16:
            temp_a2 = temp_a1->f_0x48;
            if ((*(s8 *)(temp_a2)) < (s8) temp_a1->f_0x0) {
                temp_v0_3 = temp_a1->f_0x44;
                if (temp_v0_3 != NULL) {
                    (*(s32 *)((s8 *)(temp_v0_3) + (0x48))) = temp_a2;
                } else {
                    *var_a3 = temp_a2;
                }
                (*(s32 **)((s8 *)(temp_a1->f_0x48) + (0x44))) = (void *) temp_a1->f_0x44;
                temp_v0_4 = (*(s32 **)((s8 *)(temp_a1->f_0x48) + (0x48)));
                if (temp_v0_4 != NULL) {
                    (*(s32 **)((s8 *)(temp_v0_4) + (0x44))) = temp_a1;
                }
                temp_v0_5 = temp_a1->f_0x48;
                temp_a1->f_0x44 = (void *) temp_v0_5;
                temp_a1->f_0x48 = (s32) (*(s32 **)((s8 *)(temp_v0_5) + (0x48)));
                (*(s32 *)((s8 *)(temp_a1->f_0x44) + (0x48))) = (s32) temp_a1;
            }
        }
        arg0->f_0x4 = 0;
        arg0->f_0x14 = (u16) (arg0->f_0x14 & 0xFFFC);
    }
}

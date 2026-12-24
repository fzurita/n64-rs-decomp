typedef unsigned char u8;
typedef int s32;
extern u8 ovl0_D_800fdee1;
extern u8 ovl0_D_800fdee5;
extern u8 ovl0_D_800fdee6;
extern u8 ovl0_D_800fdee7;
extern s32 ovl0_D_800fdee8;
extern s32 D_80128c30[];
extern u8 D_80129470[];

s32 ovl0_func_800df670(void) {
    if (ovl0_D_800fdee1 == 1) {
        if (ovl0_D_800fdee5 != 0) {
            if (D_80129470[ovl0_D_800fdee5 - 1] != ovl0_D_800fdee6) {
                return 0;
            }
            goto check7;
        }
        if (ovl0_D_800fdee7 != 0) {
check7:
            if (ovl0_D_800fdee7 != 0) {
                if (ovl0_D_800fdee8 < 0) {
                    if (D_80128c30[ovl0_D_800fdee7 - 1] >= -ovl0_D_800fdee8) {
                        return 0;
                    }
                } else {
                    if (D_80128c30[ovl0_D_800fdee7 - 1] < ovl0_D_800fdee8) {
                        return 0;
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}

#include "types.h"

extern s32 D_8012a720[];
extern u8 D_8012a740[];
extern f32 D_8012a820;
extern f32 D_8012a824;
extern f32 D_8012a828;

extern u8 func_8008f39c(s32);
extern void func_8008f434(s32, u8, s32, s32, s32);

static inline u8 is_playing(u8 id) {
    if (id != 0 && D_8012a720[id - 1] != -1) {
        return func_8008f39c(D_8012a720[id - 1]);
    }
    return 0;
}

void func_8005b7dc(f32 arg0) {
    u8 i;

    D_8012a828 = arg0;
    D_8012a824 = D_8012a820 * arg0;
    for (i = 1; i < 9; i++) {
        if (is_playing(i) == 1) {
            u8 vol = (u8)(D_8012a740[i - 1] * D_8012a824);
            if (D_8012a720[i - 1] != -1) {
                func_8008f434(D_8012a720[i - 1], vol, 0x40, 0, 0);
            }
        }
    }
}

#include "types.h"

typedef struct {
    u8 pad_0x00[0x0c];
    u8 medals[19];
} SaveProg;

typedef struct {
    u8 data[8];
} HighScoreEntry;

typedef struct {
    u8 pad_0x00[0x52];
    HighScoreEntry entries[10];
} HighScoreTable;

extern SaveProg D_801216e0;
extern u8 D_80121734;
extern HighScoreTable D_8012b160;
extern u8 D_80121704;

extern s32 func_80063ef4(u16);
extern s32 func_80063ea4(u8);
extern void func_80063e58(u8, u16, u8);

void func_800627d0(u8 arg0) {
    u8 counts[3];
    HighScoreEntry tmp;
    s32 i, j;
    s32 score;
    s32 idx;
    u16 packed;

    D_80121734 = 0;
    counts[0] = counts[1] = counts[2] = 0;
    for (i = 0; i < 19; i++) {
        if (D_801216e0.medals[i] != 0) {
            counts[D_801216e0.medals[i] - 1]++;
        }
    }

    score = func_80063ef4((u16)((counts[1] << 5) | counts[0] | (counts[2] << 10)));

    idx = -1;
    for (i = 0; i < 10; i++) {
        if (D_8012b160.entries[i].data[6] == D_80121704) {
            idx = i;
            break;
        }
    }

    if (idx != -1) {
        func_80063e58((u8)idx, (u16)((counts[1] << 5) | counts[0] | (counts[2] << 10)), arg0);
    } else {
        for (i = 0; i < 10; i++) {
            if (score >= func_80063ea4((u8)i)) {
                for (j = 8; j >= i; j--) {
                    D_8012b160.entries[j + 1] = D_8012b160.entries[j];
                }
                func_80063e58((u8)i, (u16)((counts[1] << 5) | counts[0] | (counts[2] << 10)), arg0);
                break;
            }
        }
    }

    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (func_80063ea4((u8)i) < func_80063ea4((u8)j)) {
                tmp = D_8012b160.entries[i];
                D_8012b160.entries[i] = D_8012b160.entries[j];
                D_8012b160.entries[j] = tmp;
            }
        }
    }

    D_80121734 = 0;
    for (i = 0; i < 10; i++) {
        if (D_8012b160.entries[i].data[6] == D_80121704) {
            D_80121734 = (u8)(i + 1);
            break;
        }
    }
}

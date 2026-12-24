#include "types.h"

typedef struct {
    u32 pad_0x00[3];
    u32 f_0x0c;
} Unk80121710;

extern Unk80121710 D_80121710;
extern u32 D_801216e8;

void func_800638a4(void) {
    u32 v = D_80121710.f_0x0c;
    u32 a = v & 0x007FFE00;

    a &= D_801216e8;
    D_80121710.f_0x0c = a | (v & 0xFF8001FF);
}

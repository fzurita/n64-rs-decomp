#include "musyx_types.h"

extern void func_80081458(void);
extern u32 func_80023ef0(u32);
extern u32 D_80135274;
extern void func_80080ae4(u32 *, u16, u16, u8);

s32 func_800814a0(u32 *frq, u16 voices, u16 flags, u32 mode) {
    u8 n;

    func_80081458();
    *frq = D_80135274 = func_80023ef0(*frq);
    if (mode & 0x10000) {
        n = 2;
    } else if (mode & 0x20000) {
        n = 3;
    } else if (mode & 0x40000) {
        n = 4;
    } else if (mode & 0x80000) {
        n = 0;
    } else {
        n = 1;
    }
    func_80080ae4(frq, voices, flags, n);
    return 0;
}

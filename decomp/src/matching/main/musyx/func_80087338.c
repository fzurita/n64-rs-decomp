#include "musyx_types.h"

extern u8 D_80095660;
extern u8 D_801387b8[];

void *func_80087338(void) {
    if (D_80095660 != 0) {
        return D_801387b8;
    }
    return 0;
}

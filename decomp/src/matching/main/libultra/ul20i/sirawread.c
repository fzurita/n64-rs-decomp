#define _LANGUAGE_C 1
#define _MIPS_SZLONG 32
#define _FINALROM 1
#define BUILD_VERSION 6
#include "PR/os_internal.h"
#include "assert.h"
#include "PRinternal/siint.h"








































// Adjust line numbers to match assert
#if BUILD_VERSION < VERSION_J
#line 45 "io/sirawread.c"
#endif

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

s32 __osSiRawReadIo(u32 devAddr, u32* data) {
    assert((devAddr & 0x3) == 0);
    assert(data != NULL);
    
    if (__osSiDeviceBusy()) {
        return -1;
    }

    *data = IO_READ(devAddr);
    return 0;
}

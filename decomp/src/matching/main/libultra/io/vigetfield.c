#define _LANGUAGE_C 1
#define _MIPS_SZLONG 32
#define _FINALROM 1
#define NDEBUG 1
#define BUILD_VERSION 8
#include "PR/os_internal.h"
#include "PR/rcp.h"

u32 osViGetCurrentField(void) {
    return IO_READ(VI_CURRENT_REG) & 1;
}

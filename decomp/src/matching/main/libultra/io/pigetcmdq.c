#define _LANGUAGE_C 1
#define _MIPS_SZLONG 32
#define _FINALROM 1
#define NDEBUG 1
#define BUILD_VERSION 8
#include "PR/os_internal.h"
#include "PRinternal/piint.h"

OSMesgQueue* osPiGetCmdQueue(void) {
    if (!__osPiDevMgr.active) {
        return NULL;
    } else {
        return __osPiDevMgr.cmdQueue;
    }
}

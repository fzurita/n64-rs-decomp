#ifndef _ULTRAERROR_H_
#define _ULTRAERROR_H_

/* Clean-room N64 OS debug error reporting codes and handler type. */

#include <PR/ultratypes.h>

#define ERR_OSAISETFREQUENCY          11
#define ERR_OSAISETNEXTBUFFER_ADDR    12
#define ERR_OSAISETNEXTBUFFER_SIZE    13
#define ERR_OSCREATEPIMANAGER         38
#define ERR_OSCREATEVIMANAGER         43
#define ERR_OSJAMMESG                 65
#define ERR_OSPIRAWREADIO             73
#define ERR_OSSPTASKLOAD_DRAM         109
#define ERR_OSSPTASKLOAD_OUT          110
#define ERR_OSSPTASKLOAD_OUTSIZE      111
#define ERR_OSSPTASKLOAD_YIELD        112

typedef void (*OSErrorHandler)(s16, s16, ...);

extern OSErrorHandler osSetErrorHandler(OSErrorHandler);
extern void __osError(s16, s16, ...);

#endif /* _ULTRAERROR_H_ */

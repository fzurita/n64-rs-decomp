#ifndef _GUINT_H_
#define _GUINT_H_

/* Clean-room internal helpers for N64 gu matrix/trig implementations. */

#include <PR/mbi.h>
#include <PR/gu.h>

#ifndef __GL_GL_H__
typedef float Matrix[4][4];
#endif

typedef union {
    struct {
        unsigned int hi;
        unsigned int lo;
    } word;
    double d;
} du;

typedef union {
    unsigned int i;
    float f;
} fu;

#define ROUND(d) ((int)(((d) >= 0.0) ? ((d) + 0.5) : ((d) - 0.5)))
#define ABS(d)   (((d) > 0) ? (d) : -(d))

extern float __libm_qnan_f;

#endif /* _GUINT_H_ */

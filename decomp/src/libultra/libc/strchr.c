#define _LANGUAGE_C 1
#define _MIPS_SZLONG 32
#define _FINALROM 1
#define NDEBUG 1
#define BUILD_VERSION 6
#include "PR/ultratypes.h"
#include "string.h"

// TODO: this comes from a header
#ident "$Revision: 1.23 $"

char* strchr(const char* s, int c) {
    const char ch = c;
    while (*s != ch) {
        if (*s == 0) {
            return NULL;
        }
        s++;
    }
    return (char*)s;
}


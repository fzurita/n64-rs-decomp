#ifndef _STDARG_H
#define _STDARG_H

/* Clean-room MIPS varargs macros for GCC 2.x freestanding libc. */

typedef char *va_list;

#if defined(__mips) && __mips >= 3
#define __va_rounded_size(T) (((sizeof(T) + 7) / 8) * 8)
#define va_start(ap, last)   ((ap) = (char *)__builtin_next_arg(last))
#define va_end(ap)           ((void)0)
#ifdef __MIPSEB__
#define va_arg(ap, T) \
    ((T *)(void *)((ap) = (char *)((((__PTRDIFF_TYPE__)(ap) + 7) & -8) + __va_rounded_size(T))))[-1]
#else
#define va_arg(ap, T) \
    (((ap) = (char *)((((__PTRDIFF_TYPE__)(ap) + 7) & -8) + __va_rounded_size(T))), \
     *(T *)(void *)((ap) - __va_rounded_size(T)))
#endif
#else
#define __va_rounded_size(T) (((sizeof(T) + sizeof(int) - 1) / sizeof(int)) * sizeof(int))
#define va_start(ap, last)   ((ap) = (char *)__builtin_next_arg(last))
#define va_end(ap)           ((void)0)
#ifdef __MIPSEB__
#define va_arg(ap, T) \
    (((ap) = (char *)((__alignof__(T) > 4 \
        ? (((int)(ap) + 7) & -8) \
        : (((int)(ap) + 3) & -4)) + __va_rounded_size(T))), \
     *(T *)(void *)((ap) - __va_rounded_size(T)))
#else
#define va_arg(ap, T) \
    ((T *)(void *)((ap) = (char *)((__alignof__(T) > 4 \
        ? (((int)(ap) + 7) & -8) \
        : (((int)(ap) + 3) & -4)) + __va_rounded_size(T))))[-1]
#endif
#endif

#endif /* _STDARG_H */

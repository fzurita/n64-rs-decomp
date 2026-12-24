#ifndef _ULTRATYPES_H_
#define _ULTRATYPES_H_

/* Clean-room N64 integer and floating-point ABI type definitions. */

#if defined(_LANGUAGE_C) || defined(_LANGUAGE_C_PLUS_PLUS) || !defined(_LANGUAGE_ASSEMBLY)

typedef signed char            s8;
typedef unsigned char          u8;
typedef signed short int       s16;
typedef unsigned short int     u16;
typedef signed int             s32;
typedef unsigned int           u32;
typedef signed long long int   s64;
typedef unsigned long long int u64;

typedef volatile unsigned char          vu8;
typedef volatile unsigned short int     vu16;
typedef volatile unsigned int           vu32;
typedef volatile unsigned long long int vu64;
typedef volatile signed char            vs8;
typedef volatile signed short int       vs16;
typedef volatile signed int             vs32;
typedef volatile signed long long int   vs64;

typedef float  f32;
typedef double f64;

#ifndef _SIZE_T_DEF
#define _SIZE_T_DEF
#ifdef PC_PORT
typedef __SIZE_TYPE__ size_t;
#else
typedef unsigned int size_t;
#endif
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#endif

#endif /* _ULTRATYPES_H_ */

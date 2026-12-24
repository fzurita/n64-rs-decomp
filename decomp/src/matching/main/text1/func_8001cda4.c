typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 flags;
    u16 idx;
} Slot4;

typedef struct {
    u8 pad0[0x14];
    char name[0x10];
} Elem24;

typedef struct {
    u8 pad0[0x7C];
    u16 f7C;
} StructC430;

extern s32 string_compare_max_len_bound(const char *, const char *, s32);
extern char (*D_80105f9c)[16];
extern Slot4 *D_8010c034;
extern StructC430 D_8010c430;
extern Elem24 *D_8011ab08;

u16 func_8001cda4(const char *arg0) {
    u16 i;

    for (i = 0; i < D_8010c430.f7C; i++) {
        Slot4 *s = (Slot4 *)((u32)(i * 4) + (u32)D_8010c034);
        if (s->flags != 0) {
            if (D_80105f9c != NULL) {
                if (s->flags & 2) {
                    if (string_compare_max_len_bound(D_80105f9c[i], arg0, 16) == 0) {
                        return i;
                    }
                } else {
                    if (string_compare_max_len_bound(D_8011ab08[s->idx].name, arg0, 16) == 0) {
                        return i;
                    }
                }
            } else if (s->flags & 1) {
                if (string_compare_max_len_bound(D_8011ab08[s->idx].name, arg0, 16) == 0) {
                    return i;
                }
            }
        }
    }
    return 0xFFFF;
}

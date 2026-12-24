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

extern s32 sprintf(char *, const char *, ...);
extern char *func_8004d09c(s32);
extern u32 D_801216e8;
extern u32 D_8012171c;
extern char D_8012b110[];

char *func_800630c4(u8 which) {
    s32 special = 0;
    u32 added;
    char *head;

    added = D_8012171c & 0x7FFE00U;
    added &= ~D_801216e8;
    if (which == 4 || which == 9) {
        special = 1;
    }
    head = func_8004d09c(special == 1 ? 0xE9 : 0xE8);
    if (added & 0x200U) {
        sprintf(D_8012b110, "%s %s%s", head, func_8004d09c(0x5F), func_8004d09c(0x61));
    }
    if (added & 0x400U) {
        sprintf(D_8012b110, "%s %s%s", head, func_8004d09c(0x5F), func_8004d09c(0x64));
    }
    if (added & 0x800U) {
        sprintf(D_8012b110, "%s %s", head, func_8004d09c(0x65));
    }
    if (added & 0x1000U) {
        sprintf(D_8012b110, "%s %s%s", head, func_8004d09c(0x5F), func_8004d09c(0x67));
    }
    if (added & 0x2000U) {
        sprintf(D_8012b110, "%s %s", head, func_8004d09c(0x69));
    }
    if (added & 0x4000U) {
        sprintf(D_8012b110, "%s %s", head, func_8004d09c(0x6A));
    }
    if (added & 0x8000U) {
        sprintf(D_8012b110, "%s %s%s", head, func_8004d09c(0x5F), func_8004d09c(0x66));
    }
    if (added & 0x10000U) {
        sprintf(D_8012b110, "%s %s%s", head, func_8004d09c(0x5F), func_8004d09c(0x60));
    }
    return added ? D_8012b110 : NULL;
}

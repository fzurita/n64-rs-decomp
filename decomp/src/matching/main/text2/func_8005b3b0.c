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

typedef struct { s32 id; void *ptr; } Song_8005b3b0;
extern void func_8000227c(void *);
extern Song_8005b3b0 D_8012a5a0[16];
void func_8005b3b0(s32 arg0) {
    s32 i;
    if (arg0 == -1) {
        for (i = 0; i < 16; i++) {
            if (D_8012a5a0[i].id != -1) {
                func_8000227c(D_8012a5a0[i].ptr);
                D_8012a5a0[i].id = -1;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            if (D_8012a5a0[i].id == arg0) {
                func_8000227c(D_8012a5a0[i].ptr);
                D_8012a5a0[i].id = -1;
            }
        }
    }
}

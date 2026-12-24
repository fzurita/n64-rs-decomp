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

extern void func_8000227c(void *);

typedef struct {
    u8 pad[0x18];
    void *f18;
    void *f1C;
    void *arr[14];
} Unk800bc1fc;

void ovl1_func_800bc1fc(Unk800bc1fc *arg0) {
    u8 i;

    func_8000227c(arg0->f18);
    func_8000227c(arg0->f1C);
    for (i = 2; i < 16; i++) {
        func_8000227c(arg0->arr[i - 2]);
    }
}

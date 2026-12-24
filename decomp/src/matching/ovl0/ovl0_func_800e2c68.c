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

static inline void swap_targets(f32 *keys, u16 *ids, s32 i, s32 j) {
    f32 tf;
    u16 tu;

    tf = keys[i];
    keys[i] = keys[j];
    keys[j] = tf;
    tu = ids[i];
    ids[i] = ids[j];
    ids[j] = tu;
}

void ovl0_func_800e2c68(f32 *keys, u16 *ids, s32 lo, s32 hi) {
    s32 last;
    s32 i;

    if (lo >= hi) {
        return;
    }
    swap_targets(keys, ids, lo, (lo + hi) / 2);
    last = lo;
    for (i = lo + 1; i <= hi; i++) {
        if (keys[i] < keys[lo]) {
            swap_targets(keys, ids, ++last, i);
        }
    }
    swap_targets(keys, ids, lo, last);
    ovl0_func_800e2c68(keys, ids, lo, last - 1);
    ovl0_func_800e2c68(keys, ids, last + 1, hi);
}

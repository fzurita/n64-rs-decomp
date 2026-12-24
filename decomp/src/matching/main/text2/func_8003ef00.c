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

typedef struct { s32 id; u8 *name; } Entry_8003ef00;
typedef struct { u8 pad[0x44]; Entry_8003ef00 **buckets; } World_8003ef00;

s32 func_8003ef00(World_8003ef00 *arg0, u8 *arg1) {
    u8 *p;
    u16 h = 0xFFFF;
    Entry_8003ef00 *e;

    for (p = arg1; *p != 0; p++) {
        h = h * 33 + *p;
    }
    e = arg0->buckets[h & 0xFF];
    if (e == NULL) {
        return 0;
    }
    while (e->id != -1) {
        u8 *b = e->name;
        p = arg1;
        while (*p == *b) {
            if (*p == 0) {
                break;
            }
            p++;
            b++;
        }
        if (*p == 0 && *b == 0) {
            return e->id;
        }
        e++;
    }
    return 0;
}

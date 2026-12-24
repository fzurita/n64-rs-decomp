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
    u32 kind;
    u32 frame;
    u32 args[4];
} CsEvent;

typedef struct {
    u8 pad[0x4E];
    u16 numEvents;
    u8 pad2[0x8];
    CsEvent events[1];
} CsScript;

extern void c_memcpy(void *, const void *, u32);

void ovl2_func_8009fa08(CsScript *script) {
    u16 i, j;
    CsEvent tmp;

    if (script->numEvents <= 1) {
        return;
    }
    for (i = 0; i < script->numEvents; i++) {
        for (j = i + 1; j < script->numEvents; j++) {
            CsEvent *a = &script->events[i];
            CsEvent *b = &script->events[j];
            if (a->frame > b->frame) {
                c_memcpy(&tmp, a, sizeof(CsEvent));
                c_memcpy(a, b, sizeof(CsEvent));
                c_memcpy(b, &tmp, sizeof(CsEvent));
            }
        }
    }
}

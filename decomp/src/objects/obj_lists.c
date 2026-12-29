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

extern s32 actor_list_alloc_node(void *);
extern s16 g_ObjListIds[];
void ObjLists_Create(void) {
    s16 *slot;
    s32 i;

    i = 0;
    slot = g_ObjListIds;
    do {
        *slot = actor_list_alloc_node(0);
        i += 1;
        slot += 1;
    } while (i < 0x20);
}

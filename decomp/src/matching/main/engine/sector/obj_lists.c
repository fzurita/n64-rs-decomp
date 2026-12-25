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
    s16 *var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = g_ObjListIds;
    do {
        *var_s0 = actor_list_alloc_node(0);
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 0x20);
}

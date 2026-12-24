typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct HeapBlock {
    struct HeapBlock *next;
    struct HeapBlock *prev;
    s32 size;
    s32 *owner;
} HeapBlock;
extern HeapBlock *D_80102e50;
extern HeapBlock *D_80102e54;
extern s32 D_80102e58;
extern s32 D_80102e5c;
s32 func_80005ab0(HeapBlock *arg0, s32 arg1) {
    if (arg0 != NULL) {
        s32 sz = arg1 - 0x10;
        D_80102e50 = arg0;
        D_80102e54 = (HeapBlock *)((u8 *)arg0 + sz);
        D_80102e58 = sz;
        D_80102e5c = arg1 - 0x36;
        arg0->next = D_80102e54;
        arg0->prev = NULL;
        arg0->size = sz;
        arg0->owner = NULL;
        D_80102e54->next = NULL;
        D_80102e54->prev = arg0;
        D_80102e54->size = 0;
        D_80102e54->owner = NULL;
        return 1;
    }
    D_80102e50 = NULL;
    return 0;
}
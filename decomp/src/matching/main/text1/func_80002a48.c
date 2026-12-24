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

typedef struct HeapHdr {
    u16 flags;
    u16 pad2;
    u32 size;
} HeapHdr;
extern HeapHdr *D_80101af0;
extern HeapHdr *D_80101b08;
u32 func_80002a48(void) {
    u32 best = 0;
    u32 i;
    HeapHdr *cur = D_80101b08;
    for (i = 0; i < 2; i++) {
        if (cur == NULL) {
            break;
        }
        while (!(cur->flags & 8)) {
            if (cur->flags & 1) {
                if (cur->size > best) {
                    best = cur->size;
                }
            }
            cur = (HeapHdr *)((u8 *)cur + cur->size + 0x10);
        }
        cur = D_80101af0;
    }
    return best;
}

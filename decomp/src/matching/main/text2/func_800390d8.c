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

typedef struct { u8 pad[0x134]; s32 unk134[2]; } E_800390d8;
extern s32 func_80035cac(u16, s32, E_800390d8 **);
void func_800390d8(u16 arg0, s32 arg1) {
    E_800390d8 *sp10 = NULL;
    s32 i;
    if (arg0 != 0xFFFF) {
        func_80035cac(arg0, 0x1000, &sp10);
        if (sp10 != NULL) {
            for (i = 0; i < 2; i++) {
                if (sp10->unk134[i] == 0) {
                    sp10->unk134[i] = arg1;
                    sp10->unk134[i + 1] = 0;
                    return;
                }
            }
        }
    }
}

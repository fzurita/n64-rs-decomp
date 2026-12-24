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

typedef struct { u8 name[0x38]; u16 flags; } ModelDef_8004f3b0;
typedef struct { u16 next; u16 pad; ModelDef_8004f3b0 *def; u32 unk8; } DirEntry_8004f3b0;
extern DirEntry_8004f3b0 D_80129bf0[];
extern u16 D_8012a080[25];
static inline s32 lookup(u8 *name) {
    s32 sum = 0;
    u8 *p = name;
    s32 idx;
    while (*p != 0) {
        sum += *p++;
    }
    idx = D_8012a080[sum % 25];
    while (idx != 0xFFFF) {
        u8 *b = D_80129bf0[idx].def->name;
        s32 i = 0;
        while (name[i] != 0) {
            if (name[i] != b[i]) {
                break;
            }
            if (++i >= 16) {
                break;
            }
        }
        if (name[i] == b[i]) {
            break;
        }
        idx = D_80129bf0[idx].next;
    }
    return idx;
}
ModelDef_8004f3b0 *func_8004f3b0(u8 *name) {
    s32 e = lookup(name);
    if (e != 0xFFFF) {
        ModelDef_8004f3b0 *def = D_80129bf0[e].def;
        if (def->flags & 1) {
            return def;
        }
    }
    return NULL;
}

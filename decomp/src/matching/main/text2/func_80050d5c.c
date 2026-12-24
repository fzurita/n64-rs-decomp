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

typedef struct { s32 id; u8 name[8]; } Named_80050d5c;
typedef struct { u8 pad[0x2C]; Named_80050d5c *list; } Def_80050d5c;
typedef struct { Def_80050d5c *def; } Inst_80050d5c;
Named_80050d5c *func_80050d5c(Inst_80050d5c *arg0, u8 *arg1) {
    Named_80050d5c *cur = arg0->def->list;
    if (cur == NULL) {
        return NULL;
    }
    while (cur->id != 0) {
        u32 i;
        for (i = 0; i < 7; i++) {
            if (cur->name[i] != arg1[i]) {
                break;
            }
            if (cur->name[i] == 0) {
                return cur;
            }
        }
        cur++;
    }
    return NULL;
}

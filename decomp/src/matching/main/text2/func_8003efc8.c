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
    void *val;
    u8 *name;
} HashEntry;

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
} EntryVal;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} OutInfo;

void *func_8003efc8(void *arg0, OutInfo *arg1, u8 *arg2) {
    u8 *s;
    u16 hash = 0xFFFF;
    HashEntry *ent;
    EntryVal *res;

    for (s = arg2; *s != 0; s++) {
        hash = hash * 33 + *s;
    }
    ent = (*(HashEntry ***)((u8 *)arg0 + 0x44))[hash & 0xFF];
    if (ent == NULL) {
        res = NULL;
    } else {
        while (ent->val != (void *)-1) {
            u8 *p2 = ent->name;
            s = arg2;
            while (*s == *p2 && *s != 0) {
                s++;
                p2++;
            }
            if (*s == 0 && *p2 == 0) {
                res = (EntryVal *)ent->val;
                goto found;
            }
            ent++;
        }
        res = NULL;
    }
found:
    if (res != NULL && arg1 != NULL) {
        arg1->unk0 = res->unk1C;
        arg1->unk4 = res->unk20;
        arg1->unk8 = res->unk20 + res->unk1C * 0xC;
    }
    return res;
}

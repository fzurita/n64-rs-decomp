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
    s32 type;
    f32 p0;
    f32 p1;
    s32 nameOff;
} PathBranch_800e4d80;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
    PathBranch_800e4d80 branches[8];
} PathNode_800e4d80;

typedef struct {
    u8 pad0[0x14];
    f32 unk14;
    u8 pad18[0xC];
    PathNode_800e4d80 *cur;
    PathNode_800e4d80 *next;
    u8 pad2C[8];
    s32 unk34;
    u8 pad38[0xCC];
    f32 unk104;
} PathState_800e4d80;

typedef struct {
    u8 pad0[0x1A5];
    s8 unk1A5;
} Ai_800e4d80;

extern PathNode_800e4d80 *func_8003eed8(void *);
extern void ovl0_func_800e4b98(void *, s32, void *);
extern void ovl0_func_800e4c30(void *, void *);
extern u8 ovl0_func_800e4d44(Ai_800e4d80 *, s32);
extern s32 D_80128c30[];
extern u8 D_80129470[];

static inline u8 check_flag_800e4d80(Ai_800e4d80 *arg0, s32 idx) {
    if (idx == 0) {
        return 1;
    }
    if (idx < 0x81) {
        return D_80129470[idx - 1] != 0;
    }
    return ovl0_func_800e4d44(arg0, idx);
}

s32 ovl0_func_800e4d80(Ai_800e4d80 *arg0, PathState_800e4d80 *arg1) {
    u8 nameBuf[0x40];
    PathBranch_800e4d80 *b;
    s32 i;

    b = arg1->cur->branches;
    i = 0;
    while (i < 8) {
        PathNode_800e4d80 *cur = arg1->cur;
        void *target = (u8 *)cur + b->nameOff;

        switch (b->type) {
        case 1:
            if (arg1->unk34 <= (s32)b->p0) {
                arg1->next = arg1->cur;
                return 1;
            }
            break;
        case 2:
            if (check_flag_800e4d80(arg0, (s32)b->p0) == (u32)(s32)b->p1) {
                ovl0_func_800e4b98(target, 0, nameBuf);
                arg1->next = func_8003eed8(nameBuf);
                arg1->unk34 = 0;
                return 1;
            }
            break;
        case 3:
            if ((s32)b->p0 > 0 && D_80128c30[(s32)b->p0 - 1] >= (s32)b->p1) {
                ovl0_func_800e4b98(target, 0, nameBuf);
                arg1->next = func_8003eed8(nameBuf);
                arg1->unk34 = 0;
                return 1;
            }
            break;
        case 4:
            ovl0_func_800e4c30(target, nameBuf);
            arg1->next = func_8003eed8(nameBuf);
            arg1->unk34 = 0;
            return 1;
        case 5:
            ovl0_func_800e4b98(target, 0, nameBuf);
            arg1->next = func_8003eed8(nameBuf);
            arg1->unk34 = 0;
            return 1;
        case 6:
            if ((s32)b->p0 == 1) {
                arg0->unk1A5 = 1;
            }
            return 0;
        case 7:
            ovl0_func_800e4b98(target, 0, nameBuf);
            arg1->next = func_8003eed8(nameBuf);
            arg1->unk34 = 0;
            arg1->unk104 = b->p0;
            if (arg1->next->unk50 == 1) {
                arg1->unk14 += 180.0f;
            }
            return 1;
        default:
            arg1->next = cur;
            return 1;
        }
        b++;
        i++;
    }
    arg1->next = arg1->cur;
    return 1;
}

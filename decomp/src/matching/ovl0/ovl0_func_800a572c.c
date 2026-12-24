typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern s32 ovl0_D_800fd330[];
extern u8 ovl0_D_800fd370[];

void ovl0_func_800a572c(s32 arg0) {
    s32 i;
    s32 *p;
    u8 *q;

    if (arg0 == 0x28C) {
        return;
    }
    i = 0;
    p = ovl0_D_800fd330;
    q = ovl0_D_800fd370;
loop:
    if (p[i] == arg0) {
        *(u8 *)((u32)i + (u32)q) = 0;
        return;
    }
    i++;
    if (i < 14) {
        goto loop;
    }
}

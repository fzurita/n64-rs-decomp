typedef unsigned char u8;
typedef int s32;
extern u8 ovl1_D_800be880[];
u8 *ovl1_func_8009f838(const u8 *s) {
    s32 n = 0;
    s32 i;
    for (i = 1; s[i] != 0 && s[i] != '#' && s[i] != '*'; i++) {
        ovl1_D_800be880[n++] = s[i];
    }
    ovl1_D_800be880[n] = 0;
    return ovl1_D_800be880;
}

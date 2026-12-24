typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef int s32;
extern u16 **D_8011aafc;
s32 func_8001d62c(u16 arg0, u8 arg1, u8 arg2, s8 arg3) {

    u16 *pal = D_8011aafc[arg0];
    u16 saved, i;
    if (arg3 < 0) {
        saved = pal[arg1];
        for (i = arg1 + 1; i < arg1 + arg2; i++) pal[i - 1] = pal[i];
        pal[i - 1] = saved;
    } else {
        i = arg1 + arg2 - 1;
        saved = pal[(u16)(arg1 + arg2 - 1)];
        while (i > arg1) { pal[i] = pal[i - 1]; i--; }
        pal[i] = saved;
    }
    return 1;

}

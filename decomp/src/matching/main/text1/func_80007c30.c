typedef unsigned char u8; typedef unsigned int u32; typedef int s32;
extern s32 func_8002bca0(const u8 *);
static __inline__ u8 to_lower(u8 c) { if (c >= 65 && c <= 90) c += 32; return c; }

static __inline__ s32 my_strnicmp(const u8 *s1, const u8 *s2, s32 n) {
    while (n > 0) {
        if (*s1 == 0 && *s2 == 0) return 0;
        if (to_lower(*s1) > to_lower(*s2)) return 1;
        if (to_lower(*s1) < to_lower(*s2)) return -1;
        s1++; s2++; n--;
    }
    return 0;
}

s32 func_80007c30(const u8 *a, const u8 *b) { s32 l0=func_8002bca0(a), l1=func_8002bca0(b); if (l1<l0) l1=l0; return my_strnicmp(a,b,l1); }

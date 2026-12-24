/* @rodata_f32 0x3e4ccccd=D_80031eb8 0x3f800000=D_80031ebc */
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
    s16 f0;
    u16 pad2;
    f32 f4;
    f32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[3];
    char name[16];
} MatDesc_8004ccd8;
typedef struct {
    u8 *mips[8];
    u8 *f20;
    u8 *f24;
    u8 pad28[6];
    u16 flags;
} TexHdr_8004ccd8;
typedef struct {
    u32 size;
    TexHdr_8004ccd8 hdr;
} TexRes_8004ccd8;
extern void func_8000227c(void *);
extern void record_name_field_copy(char *, char *, s32);
extern u16 func_8001d284(MatDesc_8004ccd8 *, void *, s32);
extern TexRes_8004ccd8 *func_800592ac(char *);
static inline void fixup_tex(TexHdr_8004ccd8 *hdr, u32 base) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (hdr->mips[i] != NULL) {
            hdr->mips[i] += base;
        }
    }
    if (hdr->f20 != NULL) {
        hdr->f20 += base;
    }
    if (hdr->f24 != NULL) {
        hdr->f24 += base;
    }
}
u16 func_8004ccd8(char *arg0, char *arg1, u16 arg2) {
    MatDesc_8004ccd8 desc;
    TexRes_8004ccd8 *res = func_800592ac(arg0);
    u16 ret;
    fixup_tex(&res->hdr, (u32)&res->hdr);
    desc.f0 = 1;
    desc.fC = 0;
    desc.f10 = 1;
    desc.f4 = 0.2f;
    desc.f8 = 1.0f;
    res->hdr.flags |= arg2;
    if (arg1 != NULL) {
        record_name_field_copy(desc.name, arg1, 16);
        res->hdr.f24 = (u8 *)desc.name;
    } else {
        record_name_field_copy(desc.name, (char *)res->hdr.f24, 16);
    }
    ret = func_8001d284(&desc, &res->hdr, 0);
    func_8000227c(res);
    return ret;
}

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern s32 sprintf(char *, const char *, ...);
extern void func_80007ff0(void *, s32, u32);
extern void record_name_field_copy(void *, const char *, u32);
extern const char D_80000440[];
extern u8 osAppNMIBuffer[];

static __inline__ void get_nmi_buf(u32 *addr, u32 *size) {
    *addr = (u32)osAppNMIBuffer;
    *size = 0x80000400U - (u32)osAppNMIBuffer;
}

void func_80002d4c(s32 fileStr, s32 exprStr, s32 lineNum) {
    char msgBuf[512];
    u32 nmiAddr;
    u32 nmiSize;
    u32 len;

    len = sprintf(msgBuf, D_80000440, fileStr, lineNum, exprStr) + 1;
    get_nmi_buf(&nmiAddr, &nmiSize);
    func_80007ff0((void *)nmiAddr, 0, (len > nmiSize) ? nmiSize : len);
    record_name_field_copy((void *)nmiAddr, msgBuf, len);
    while (1) {
    }
}

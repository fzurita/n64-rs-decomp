typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x44];
    u32 mode_flags;
} ModeCfg;

typedef struct {
    u32 start;
    u32 size;
} HeapDesc;

extern u32 D_80101aec;
extern u8 D_8010c492;
extern ModeCfg *D_801018a0;
extern u32 D_80107fc8[4];

extern u32 func_80016c20(void);
extern u32 func_80016bd8(void);
extern void func_80002b70(u32 *, u32, HeapDesc *, u32, u32, u8);

void func_80001f90(void) {
    HeapDesc descs[1];
    u32 base;
    if (D_80101aec == 0 && D_8010c492 == 0 && (D_801018a0->mode_flags & 0x80) == 0) {
        base = func_80016c20();
        if ((D_801018a0->mode_flags & 0x200) != 0) {
            func_80002b70(&D_80101aec, 0, 0, base, base + func_80016bd8(), 1);
        } else {
            descs[0].start = base + func_80016bd8();
            descs[0].size = D_80107fc8[3] - descs[0].start;
            if (descs[0].size == 0) {
                func_80002b70(&D_80101aec, 0, 0, base, base + func_80016bd8(), 1);
            } else {
                func_80002b70(&D_80101aec, 1, descs, base, D_80107fc8[3] + func_80016bd8(), 1);
            }
        }
    }
}

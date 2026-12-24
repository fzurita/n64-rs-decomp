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
    u8 pad_0[5];
    u8 f_0x5;
    u8 pad_6[0xe];
} SaveSlot;

typedef struct {
    u8 pad_0[0x14];
    SaveSlot slots[3];
    u8 f_0x50;
    u8 f_0x51;
} SaveData;

extern SaveData D_8012b160;
extern void c_memcpy(void *, void *, s32);
extern void func_80063c64(void);

void func_80063960(SaveSlot *arg0, u8 arg1) {
    if (arg0->f_0x5 > 16) {
        arg0->f_0x5 = 16;
    }
    if (arg0 != &D_8012b160.slots[arg1]) {
        c_memcpy(&D_8012b160.slots[arg1], arg0, sizeof(SaveSlot));
    }
    D_8012b160.f_0x51 = arg1;
    D_8012b160.f_0x50 |= 1 << arg1;
    func_80063c64();
}

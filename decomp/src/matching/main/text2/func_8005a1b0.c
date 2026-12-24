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
    u16 f_0x0;
    u8 pad_2;
    u8 f_0x3;
    u8 pad_4[0x3c];
    s32 f_0x40;
    u8 pad_44[0x28];
    s32 f_0x6c;
    u8 pad_70[0x18];
    s32 f_0x88;
} UnkObj;

extern u8 D_80121733;

s32 func_8005a1b0(UnkObj *arg0) {
    if (D_80121733 == 0 && arg0->f_0x3 != 0) {
        return 0;
    }
    switch (arg0->f_0x0) {
    case 0x00:
    case 0x14:
    case 0x18:
    case 0x4c:
    case 0x52:
        return 1;
    case 0x0c:
    case 0x0d:
    case 0x0e:
    case 0x0f:
    case 0x12:
    case 0x13:
    case 0x1e:
    case 0x1f:
    case 0x21:
    case 0x24:
    case 0x25:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x31:
    case 0x34:
    case 0x35:
    case 0x37:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x4a:
    case 0x4d:
    case 0x50:
        return (arg0->f_0x88 != 0) ? 1 : 2;
    case 0x33:
    case 0x36:
    case 0x44:
    case 0x4b:
    case 0x4f:
        return (arg0->f_0x6c != 0) ? 1 : 2;
    case 0x32:
        return (arg0->f_0x6c != 0) ? 1 : 2;
    case 0x19:
        return (arg0->f_0x40 != 0) ? 1 : 2;
    default:
        return 0;
    }
}

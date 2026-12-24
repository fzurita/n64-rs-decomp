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
    u8 pad_2[0x32];
    s32 f_0x34;
    s32 f_0x38;
    s32 f_0x3c;
    u8 pad_40[0x20];
    s32 f_0x60;
    s32 f_0x64;
    s32 f_0x68;
} UnkObj;

extern u8 D_80129470[];
extern s32 D_80128c30[];

s32 func_8005a248(UnkObj *arg0) {
    switch (arg0->f_0x0) {
    case 0x0c:
    case 0x0d:
    case 0x0e:
    case 0x0f:
    case 0x12:
    case 0x13:
    case 0x14:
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
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4f:
    case 0x50:
    case 0x52:
        if (arg0->f_0x60 != 0 && D_80129470[arg0->f_0x60 - 1] == 0) {
            return 0;
        }
        if (arg0->f_0x64 != 0 && D_80128c30[arg0->f_0x64 - 1] < arg0->f_0x68) {
            return 0;
        }
        return 1;
    case 0x19:
        if (arg0->f_0x34 != 0 && D_80129470[arg0->f_0x34 - 1] == 0) {
            return 0;
        }
        if (arg0->f_0x38 != 0 && D_80128c30[arg0->f_0x38 - 1] < arg0->f_0x3c) {
            return 0;
        }
        return 1;
    default:
        return 1;
    }
}

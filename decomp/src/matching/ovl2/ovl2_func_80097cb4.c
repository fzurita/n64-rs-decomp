/* @rodata_f32 0x3f666666=ovl2_D_800961e4 0x40a00000=ovl2_D_800961e8,ovl2_D_8009624c 0x41800000=ovl2_D_800961ec 0x41c00000=ovl2_D_800961f0 0x3fb4b4b5=ovl2_D_800961f4 0x3e99999a=ovl2_D_80096240 0x3f800000=ovl2_D_80096244 0x3f79999a=ovl2_D_80096248 */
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

extern s32 func_80012988();
extern u16 func_800373bc();
extern void func_800376e0();
extern s32 func_8003bab4();
extern void func_8003c758();
extern s32 func_8003cb3c(f32);
extern s32 func_8003cb48(f32, f32);
extern s32 func_8004c218();
extern s32 func_8004dbe0();
extern s32 func_8004dcec();
extern void func_8005604c();
extern void func_80058cc0();
extern u8 func_8005b4e0();
extern s32 func_800610f8();
extern s32 ovl2_func_8009d554();
extern void *ovl2_func_8009ef54();
extern s32 ovl2_func_800a0644();
extern s32 ovl2_D_80096198;
extern s32 ovl2_D_800961a0;
extern s32 ovl2_D_800961b0;
extern s32 ovl2_D_800961c0;
extern s32 ovl2_D_800961d4;
extern s32 ovl2_D_800961d8;
extern s32 ovl2_D_800961dc;
extern u16 ovl2_D_800a18ec[];
extern s32 ovl2_D_800a1ae0;
extern void *ovl2_D_800a1ae4;
extern void *ovl2_D_800a1ae8;
extern void *ovl2_D_800a1aec;
extern void *ovl2_D_800a1af0;
extern u8 D_80121708;
extern u8 D_80121732;
extern u16 D_80121772;
extern u8 D_801279e8[];
extern f32 D_80127b7c;
extern f32 D_80127b8c;

void ovl2_func_80097cb4(s32 arg0) {
    func_8004dbe0();
    D_80127b8c = 0.9f;
    D_80127b7c = 5.0f;
    func_80012988(1);
    func_8003c758(ovl2_D_800a18ec[arg0]);
    func_8003cb48(16.0f, 24.0f);
    func_8003cb3c(1.4117647f);
    D_80121772 = func_800373bc(&func_8003bab4, 0, 4, 0x64);
    switch (arg0) {
    case 2:
        D_80127b8c = 0.3f;
        break;
    case 3:
        if (D_80121708 != 0) {
            D_801279e8[0] = 0;
            D_801279e8[1] = 0;
            D_801279e8[2] = 0;
            ovl2_D_800a1af0 = ovl2_func_8009ef54(&ovl2_D_80096198, 0x40, 0x20, 0);
            func_80058cc0(ovl2_D_800a1ae0, ovl2_func_800a0644(ovl2_D_800a1af0), 0x14);
            ovl2_func_8009d554();
        }
        break;
    case 6:
        func_8004dcec(&ovl2_D_800961a0, 0, 1, 0);
        func_8004dcec(&ovl2_D_800961b0, 0, 1, 0);
        break;
    case 15:
        func_8004dcec(&ovl2_D_800961c0, 0, 0, 0);
        break;
    case 19:
        func_8003cb3c(1.0f);
        D_801279e8[0] = 0xFF;
        D_801279e8[1] = 0xFF;
        D_801279e8[2] = 0xFF;
        ovl2_D_800a1ae4 = ovl2_func_8009ef54(&ovl2_D_800961d4, 0x40, 0x40, 0);
        ovl2_D_800a1ae8 = ovl2_func_8009ef54(&ovl2_D_800961d8, 0x40, 0x20, 0);
        ovl2_D_800a1aec = ovl2_func_8009ef54(&ovl2_D_800961dc, 0x80, 0x20, 1);
        func_80058cc0(ovl2_D_800a1ae0, ovl2_func_800a0644(ovl2_D_800a1ae4), 0x14);
        func_80058cc0(ovl2_D_800a1ae0, ovl2_func_800a0644(ovl2_D_800a1ae8), 0x16);
        func_80058cc0(ovl2_D_800a1ae0, ovl2_func_800a0644(ovl2_D_800a1aec), 0x14);
        D_80127b8c = 0.975f;
        D_80127b7c = 5.0f;
        break;
    }
    func_8005604c();
    func_8004c218(0x10);
    func_800610f8();
    func_800376e0();
    func_8005b4e0(0, D_80121732);
}

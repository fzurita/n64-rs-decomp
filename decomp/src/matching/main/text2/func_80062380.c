#include "types.h"

typedef struct {
    u8 pad_0x00[0x10];
    s32 w;
    s32 h;
    s32 cx;
    s32 cy;
    f32 fov;
    f32 near;
    f32 far;
    u8 mtx[0x30];
} Cam5C;

typedef struct {
    u8 pad_0x00[0x20];
    u8 f_0x20;
    u8 f_0x21;
} Unk801216e0;

extern u8 D_8012b160[];
extern void *D_801288cc;
extern u8 D_8012b150;
extern u8 D_8012b151;
extern u8 D_8012173c;
extern u8 D_8012170a;
extern u8 D_80121709;
extern u8 D_80121770;
extern u8 D_80121708;
extern Unk801216e0 D_801216e0;
extern u8 D_80121726;

extern void func_80007ff0(void *, s32, s32);
extern void func_80017e0c(void *);
extern void func_80012998(s32, s32, s32);
extern void func_80003724(void);
extern void func_8001277c(void);
extern void func_800097c4(void);
extern void func_80011394(void *);
extern void func_80009e3c(void);
extern void func_8000a3a8(void);
extern void func_80062fc8(void);
extern void *func_80004f24(char *);
extern void *func_800592ac(char *);
extern u8 func_80006a68(void *, void *);
extern void func_80063b84(void);
extern void func_8000227c(void *);
extern void func_80063758(void);
extern u8 func_80063bd8(void);
extern u8 func_80063e44(void);
extern void func_800050c4(void *);
extern u8 func_8006ea44(s32);
extern void func_80062aa4(void);

void func_80062380(void) {
    Cam5C cam;
    u32 i;
    void *ptr;

    func_80007ff0(&cam, 0, sizeof(cam));
    cam.w = 320;
    cam.h = 224;
    cam.cx = 160;
    cam.cy = 112;
    cam.fov = 45.0f;
    cam.near = 0.5f;
    cam.far = 10.0f;
    func_80017e0c(cam.mtx);
    func_80012998(0, 0, 0);

    for (i = 0; i < 36; i++) {
        func_80003724();
        func_8001277c();
        func_800097c4();
        func_80011394(&cam);
        func_80009e3c();
        func_8000a3a8();
    }

    func_80007ff0(D_8012b160, 0, 0xB0);
    func_80062fc8();
    D_801288cc = func_80004f24("data");
    D_8012b150 = 0;
    D_8012b151 = 0;
    ptr = func_800592ac("gamesave");
    if (!func_80006a68(ptr, func_80063b84)) {
        D_8012173c = 1;
    }
    func_8000227c(ptr);
    if (D_8012b150 == 1) {
    clear_save:
        func_80063758();
        D_8012b150 = 0;
    } else if (!func_80063bd8() || func_80063e44()) {
        goto clear_save;
    }
    func_800050c4(D_801288cc);
    D_8012170a = 0;
    D_80121709 = 0;
    D_80121770 = 0;
    D_80121708 = 0;
    D_801216e0.f_0x20 = 1;
    D_801216e0.f_0x21 = 0;

    for (i = 0; i < 12; i++) {
        func_80003724();
        func_8001277c();
        func_800097c4();
        func_80011394(&cam);
        func_80009e3c();
        func_8000a3a8();
    }

    D_80121726 = !func_8006ea44(0);
    func_80062aa4();
}

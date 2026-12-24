typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mtx3x4;

typedef struct {
    u16 flags;
    s16 type;
    u16 mode;
    u8 pad6[0xA];
    Vec3f pos;
    Vec3f euler;
    Mtx3x4 view;
} CamObj;

extern void func_80013c14(Mtx3x4 *, Mtx3x4 *, Mtx3x4 *);
extern void func_800440d0(CamObj *);
extern void func_8009ae20(Mtx3x4 *, Vec3f *, Vec3f *);
extern void func_8009b84c(Mtx3x4 *, f32, f32, f32);
extern double fabs(double);

extern f32 D_800fd9c8[2];
extern u16 D_800fda0e;
extern u16 D_800fda28;
extern u16 D_80121758;

void func_800452d0(CamObj *arg0, f32 arg1) {
    Mtx3x4 rot;
    Vec3f tmp;
    f32 speed;
    f32 roll;
    f32 pitch;
    f32 yaw;

    if (arg0->mode != 0) {
        return;
    }

    speed = 0.0f;
    roll = 0.0f;
    pitch = 0.0f;
    yaw = 0.0f;

    if ((D_80121758 & D_800fda0e) &&
        (fabs(D_800fd9c8[0]) > (f64)0.1f || fabs(D_800fd9c8[1]) > (f64)0.1f)) {
        if (fabs(D_800fd9c8[0]) > (f64)0.1f) {
            yaw = D_800fd9c8[0] * -90.0f * arg1;
        }
        if (fabs(D_800fd9c8[1]) > (f64)0.1f) {
            pitch = D_800fd9c8[1] * 90.0f * arg1;
        }
    } else if (D_80121758 & D_800fda28) {
        if (fabs(D_800fd9c8[0]) > (f64)0.1f) {
            roll = D_800fd9c8[0] * -90.0f * arg1;
        }
    } else {
        if (fabs(D_800fd9c8[1]) > (f64)0.1f) {
            speed = (f32)(D_800fd9c8[1] * 2.5);
        }
        if (fabs(D_800fd9c8[0]) > (f64)0.1f) {
            yaw = D_800fd9c8[0] * -90.0f * arg1;
        }
    }

    if (D_80121758 & 0x2000) {
        speed *= 10.0f;
    }
    if (D_80121758 & 2) {
        speed /= 10.0f;
    }

    func_8009b84c(&rot, yaw, pitch, roll);
    tmp.x = arg0->view.pos.x;
    tmp.y = arg0->view.pos.y;
    tmp.z = arg0->view.pos.z;
    func_80013c14(&arg0->view, &rot, &arg0->view);
    arg0->view.pos.x = tmp.x;
    arg0->view.pos.y = tmp.y;
    arg0->view.pos.z = tmp.z;
    func_8009ae20(&arg0->view, &arg0->pos, &arg0->euler);

    if (speed != 0.0f) {
        tmp.x = arg0->view.m[0][2];
        tmp.y = arg0->view.m[1][2];
        tmp.z = arg0->view.m[2][2];
        arg0->pos.x += speed * arg1 * tmp.x;
        arg0->pos.y += speed * arg1 * tmp.y;
        arg0->pos.z += speed * arg1 * tmp.z;
        arg0->view.pos.y = arg0->pos.y;
        arg0->view.pos.x = arg0->pos.x;
        arg0->view.pos.z = arg0->pos.z;
    }
    func_800440d0(arg0);
}

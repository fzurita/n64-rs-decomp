typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mtx3x4;

typedef struct {
    u16 flags;
    s16 type;
    u8 pad4[0xC];
    Vec3f f10;
    Vec3f f1C;
    Mtx3x4 mtx;
    u8 pad58[0x1C];
    void *f74;
    u8 pad78[0x20];
    f32 f98;
    f32 f9C;
    f32 fA0;
    u8 padA4[0x18];
    void *fBC;
    void *fC0;
    f32 fC4;
    f32 fC8;
    f32 fCC;
    u8 padD0[0x28];
} ShipObj;

typedef struct {
    u8 pad0[4];
    ShipObj *cam;
    u8 pad8[0x13C];
} Slot144;

typedef struct {
    u8 pad0[0x1CC];
    s32 camMode;
    u8 pad1D0[0x84];
    u8 f254[0x4C];
} Struct2A0;

extern void func_800455c8(Slot144 *, ShipObj *, f32);
extern void func_8005b4a0(void);

extern Struct2A0 D_80128988[];
extern s32 D_80128e30;
extern ShipObj D_80128e38[1][6];
extern Slot144 *D_80129464;
extern ShipObj D_80129500[1][4];
extern Slot144 D_801298e8[];

static inline void Camera_HandOff(s32 v, ShipObj *src, ShipObj *dst, void *m, f32 duration, f32 delay) {
    ShipObj *hand;

    if (src == dst) {
        return;
    }
    hand = &D_80129500[v][0];
    hand->type = 4;
    hand->fBC = src;
    hand->fC0 = dst;
    hand->fC4 = 0.0f;
    hand->fC8 = duration;
    hand->fCC = delay;
    hand->f74 = m;
    hand->flags |= 1;
    if (D_80128e30 == 1) {
        D_80129464->cam = hand;
        D_801298e8[v].cam = hand;
    } else {
        D_801298e8[v].cam = hand;
    }
    hand->mtx = src->mtx;
    hand->f10 = src->f10;
    hand->f1C = src->f1C;
    src->flags |= 1;
    dst->flags |= 1;
    dst->mtx = src->mtx;
    dst->f10.x = dst->mtx.pos.x;
    dst->f10.y = dst->mtx.pos.y;
    dst->f10.z = dst->mtx.pos.z;
    dst->f98 = dst->fA0;
    dst->f9C = dst->fA0;
    D_801298e8[v].cam = hand;
    func_8005b4a0();
}

void func_800482dc(s32 arg0) {
    ShipObj *cam = &D_80128e38[arg0][5];

    cam->flags |= 0x400;
    D_801298e8[arg0].cam = cam;
    func_800455c8(&D_801298e8[arg0], cam, 0.0f);
    cam = &D_80128e38[arg0][D_80128988[arg0].camMode];
    Camera_HandOff(arg0, D_801298e8[arg0].cam, cam, D_80128988[arg0].f254, 1.0f, 1.0f);
}

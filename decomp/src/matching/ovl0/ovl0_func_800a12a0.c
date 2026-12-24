/* @rodata_f32 0xc1700000=ovl0_D_8009657c,ovl0_D_80096590 0x41700000=ovl0_D_80096580,ovl0_D_8009658c 0x3f000000=ovl0_D_80096584 0x41200000=ovl0_D_80096588 0x3f800000=ovl0_D_80096594 */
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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    u8 pad28[0x84 - 0x28];
    f32 min_y;
    f32 max_y;
    f32 margin;
} SpawnNode;

typedef struct {
    u8 pad0[4];
    Vec3f pos;
    u8 pad10[0xB6 - 0x10];
    u16 obj_id;
    s32 player;
    u8 padBC[0xCC - 0xBC];
    f32 unkCC;
} CraftObj;

typedef struct {
    u8 pad0[0x20];
    f32 min_x;
    f32 max_x;
    f32 unk28;
    f32 min_z;
    f32 max_z;
} WorldBounds;

typedef struct {
    f32 m[9];
    Vec3f pos;
    u8 pad30[0x2A0 - 0x30];
} OrientSlot;

extern void func_80017edc(void *, f32);
extern void func_80017f78(void *, f32);
extern void func_80018014(void *, f32);
extern void *func_8003750c(u16);
extern SpawnNode *func_8003eed8(void *);
extern void func_80051578(Vec3f *, OrientSlot *);
extern f32 func_8005c7e0(f32, f32, s32 *, s32);
extern void ovl0_func_8009ae20(OrientSlot *, Vec3f *, f32 *);
extern void ovl0_func_8009b84c(OrientSlot *, f32, f32, f32);
extern SpawnNode *ovl0_func_800a1148(s32);
extern void ovl0_func_800e45a0(void *);
extern s32 ovl0_D_80096564;
extern f32 ovl0_D_800fd380;
extern f32 ovl0_D_800fd384;
extern f32 ovl0_D_800fd388;
extern f32 ovl0_D_800fd38c;
extern f32 ovl0_D_800fd390;
extern f32 ovl0_D_800fd394;
extern WorldBounds D_80127990;
extern OrientSlot D_80128bdc[];
extern s32 D_80128c28;

void ovl0_func_800a12a0(CraftObj *arg0, s32 arg1) {
    Vec3f rot;
    SpawnNode *node;

    if (arg1 == 0 || (node = ovl0_func_800a1148(arg1)) == NULL) {
        SpawnNode *node2 = func_8003eed8(&ovl0_D_80096564);
        if (node2 != NULL) {
            arg0->pos.x = node2->pos.x;
            arg0->pos.y = node2->pos.y;
            arg0->pos.z = node2->pos.z;
            rot = node2->rot;
            ovl0_D_800fd380 = D_80127990.min_x + node2->margin;
            ovl0_D_800fd384 = D_80127990.max_x - node2->margin;
            ovl0_D_800fd388 = D_80127990.min_z + node2->margin;
            ovl0_D_800fd38c = D_80127990.max_z - node2->margin;
            if (node2->min_y < node2->max_y) {
                ovl0_D_800fd390 = node2->min_y;
                ovl0_D_800fd394 = node2->max_y;
            } else {
                ovl0_D_800fd390 = -15.0f;
                ovl0_D_800fd394 = 15.0f;
            }
        } else {
            arg0->pos.x = D_80127990.min_x + (D_80127990.max_x - D_80127990.min_x) * 0.5f;
            arg0->pos.z = D_80127990.min_z + (D_80127990.max_z - D_80127990.min_z) * 0.5f;
            arg0->pos.y = func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, 0) - 10.0f;
            rot.x = 0.0f;
            rot.y = 0.0f;
            rot.z = 1.0f;
            ovl0_D_800fd380 = D_80127990.min_x + 15.0f;
            ovl0_D_800fd384 = D_80127990.max_x - 15.0f;
            ovl0_D_800fd388 = D_80127990.min_z + 15.0f;
            ovl0_D_800fd38c = D_80127990.max_z - 15.0f;
            ovl0_D_800fd390 = -15.0f;
            ovl0_D_800fd394 = 15.0f;
        }
    } else {
        arg0->pos.x = node->pos.x;
        arg0->pos.y = node->pos.y;
        arg0->pos.z = node->pos.z;
        rot = node->rot;
    }
    ovl0_func_8009b84c(&D_80128bdc[arg0->player], 0.0f, 0.0f, 0.0f);
    func_80017edc(&D_80128bdc[arg0->player], rot.x);
    func_80017f78(&D_80128bdc[arg0->player], rot.y);
    func_80018014(&D_80128bdc[arg0->player], rot.z);
    D_80128bdc[arg0->player].pos.x = arg0->pos.x;
    D_80128bdc[arg0->player].pos.y = arg0->pos.y;
    D_80128bdc[arg0->player].pos.z = arg0->pos.z;
    func_80051578(&arg0->pos, &D_80128bdc[arg0->player]);
    ovl0_func_8009ae20(&D_80128bdc[arg0->player], &rot, &arg0->unkCC);
    ovl0_func_800e45a0(func_8003750c(arg0->obj_id));
}

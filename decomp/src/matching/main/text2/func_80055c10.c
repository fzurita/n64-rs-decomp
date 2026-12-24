typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f scale;
    void *frame;
    f32 speed;
    s32 type;
    u16 owner;
    u16 target;
    u16 damage;
    u16 pad1E;
} WeaponParams;

typedef struct {
    u32 pad0;
    s32 shotsFired;
} PlayerStats;

typedef struct {
    u16 laserEnemy[4];
    u16 ion[4];
    u16 bomb[4];
    u16 missile[4];
    u16 seeker[4];
    u16 rocket[4];
    u16 pad30[4];
    u16 laserPlayer[4];
} DamageTable;

extern s32 func_800373bc(void *, WeaponParams *, s32, s32);
extern s32 func_800540d4(void *, u32, void *);
extern s32 func_80055338(void *, u32, void *);
extern s32 func_80057208(void *, u32, void *);
extern u16 func_800613c4(s32);
extern void func_800e182c(s32);

extern u8 D_80121709;
extern PlayerStats D_80121748;
extern s32 D_801288b4;
extern u16 *D_8012a1ec;

u16 func_80055c10(s32 arg0, u16 arg1, void *arg2, Vec3f *arg3, s32 arg4, f32 arg5, f32 arg6) {
    WeaponParams p;
    u16 ret;

    if (D_80121709 == 0 && arg1 == func_800613c4(0)) {
        D_80121748.shotsFired++;
    }

    p.speed = arg5;
    p.frame = arg2;
    p.type = arg0;
    p.owner = arg1;
    p.target = arg4;

    switch (arg0) {
        case 9:
            if (D_80121709 == 0) {
                func_800e182c(0xFA);
            }
        case 8: {
            u16 dmg = D_8012a1ec[D_801288b4 + 8];
            p.scale.z = 0.1f;
            p.scale.y = 0.1f;
            p.scale.x = 0.1f;
            p.damage = dmg;
            break;
        }

        case 6:
            if (D_80121709 == 0) {
                func_800e182c(0xFA);
            }
            p.scale.x = arg3->x * 0.25f;
            p.scale.y = arg3->y * 0.25f;
            p.scale.z = arg3->z * 0.25f;
            p.damage = D_8012a1ec[D_801288b4 + 4];
            break;

        case 11:
            if (D_80121709 == 0) {
                func_800e182c(0xFA);
            }
        case 10: {
            u16 dmg = D_8012a1ec[D_801288b4 + 12];
            p.scale.z = 0.25f;
            p.scale.y = 0.25f;
            p.scale.x = 0.25f;
            p.damage = dmg;
            break;
        }

        case 14:
            p.damage = D_8012a1ec[D_801288b4 + 12];
            p.scale.x = arg3->x * 0.25f;
            p.scale.y = arg3->y * 0.25f;
            p.scale.z = arg3->z * 0.25f;
            break;

        case 13: {
            u16 dmg = D_8012a1ec[D_801288b4 + 20];
            p.scale.z = 0.25f;
            p.scale.y = 0.25f;
            p.scale.x = 0.25f;
            p.damage = dmg;
            break;
        }

        case 12:
            p.damage = D_8012a1ec[D_801288b4 + 16];
            goto scale_vec;

        case 2:
        case 3:
        case 4:
        case 5:
            if (D_80121709 == 0) {
                func_800e182c(0xFA);
            }
        default:
            if (arg1 == func_800613c4(0)) {
                p.damage = D_8012a1ec[D_801288b4 + 28];
            } else {
                p.damage = D_8012a1ec[D_801288b4];
            }
        scale_vec:
            if (arg3 != NULL) {
                p.scale.x = arg3->x * 0.25f;
                p.scale.y = arg3->y * 0.25f;
                p.scale.z = arg3->z * 0.25f;
            } else {
                p.scale.z = 0.25f;
                p.scale.y = 0.25f;
                p.scale.x = 0.25f;
            }
            break;
    }

    p.damage = (u16)((f32)p.damage * arg6);

    switch (arg0) {
        case 11:
            ret = func_800373bc(func_80057208, &p, 2, 0xC);
            break;
        case 10:
        case 13:
        case 14:
            ret = func_800373bc(func_80057208, &p, 2, 0x23);
            break;
        case 9:
            ret = func_800373bc(func_80055338, &p, 4, 0xC);
            break;
        case 8:
            ret = func_800373bc(func_80055338, &p, 4, 0x23);
            break;
        case 12:
            ret = func_800373bc(func_800540d4, &p, 2, 0x23);
            break;
        case 4:
        case 5:
            ret = func_800373bc(func_800540d4, &p, 4, 0xC);
            break;
        case 1:
            ret = func_800373bc(func_800540d4, &p, 4, 0x23);
            break;
        default:
            ret = func_800373bc(func_800540d4, &p, 2, (arg0 == 0) ? 0x23 : 0xC);
            break;
    }
    return ret;
}

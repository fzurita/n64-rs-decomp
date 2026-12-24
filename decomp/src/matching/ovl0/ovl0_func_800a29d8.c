/* @rodata_base_mod8 4 */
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
    u8 pad0[0xB4];
    u16 craft_id;
    u8 padB6[0xA];
    f32 hp;
    f32 max_hp;
    f32 shield_t;
} PlayerCraft;

extern void func_8005b934(s32, u8, f32, u16);
extern void ovl0_func_8009fc40(PlayerCraft *);
extern void ovl0_func_800a1cb4(PlayerCraft *);
extern void ovl0_func_800f2268(s32);

extern f32 ovl0_D_800fb2a0;
extern s32 ovl0_D_800fb2a4;
extern u8 ovl0_D_800fb2a8;
extern s32 ovl0_D_800fd330[14];
extern u8 ovl0_D_800fd370[14];
extern u8 D_80121710;

static __inline__ s32 pick_snd(s32 a, s32 b) {
    if (D_80121710 != 0xF) {
        return b;
    } else {
        return a;
    }
}

static __inline__ u8 play_once(s32 snd, u16 prio) {
    s32 i;
    if (snd == 0x28C) {
        return 0;
    }
    for (i = 0; i < 0xE; i++) {
        if (ovl0_D_800fd330[i] == snd) {
            if (ovl0_D_800fd370[i] != 0) {
                return 0;
            }
            ovl0_D_800fd370[i] = 1;
            i = 0xE;
            break;
        }
    }
    if ((D_80121710 != 0xF && snd == 0x104) || (D_80121710 == 0xF && snd == 0x28C)) {
        func_8005b934(snd, 0x78, 0.0f, prio);
    } else {
        func_8005b934(snd, 0x73, 0.0f, prio);
    }
    ovl0_D_800fb2a4 = snd;
    ovl0_D_800fb2a0 = 5.0f;
    return 1;
}

static __inline__ u8 check_shield(PlayerCraft *p) {
    if (p->shield_t > 0.0f) {
        if (p->shield_t == 1.0f) {
            p->shield_t -= 0.01f;
        }
        return 1;
    }
    return 0;
}

s32 ovl0_func_800a29d8(PlayerCraft *arg0, f32 arg1) {
    arg0->hp -= check_shield(arg0) ? 0.0f : arg1;
    if (arg0->hp <= 0.0f) {
        ovl0_func_800a1cb4(arg0);
        ovl0_func_800f2268(0);
        return 1;
    }

    switch (arg0->craft_id) {
    case 0:
    case 8:
        if (ovl0_D_800fb2a8 != 0 && (arg0->hp / arg0->max_hp) < 0.25f) {
                        play_once(pick_snd(0x28C, 0x272), 0);
                        play_once(pick_snd(0x28C, 0x104), 1);
            ovl0_D_800fb2a8 = 0;
        } else {
            ovl0_func_8009fc40(arg0);
        }
        break;
    case 1:
                if (!play_once(pick_snd(0x206, 0x122), 1)) {
                        if (!play_once(pick_snd(0x207, 0x123), 1)) {
                if (ovl0_D_800fb2a8 != 0 && (arg0->hp / arg0->max_hp) < 0.25f) {
                                        play_once(pick_snd(0x28C, 0x272), 0);
                                        play_once(pick_snd(0x28C, 0x104), 1);
                    ovl0_D_800fb2a8 = 0;
                } else {
                    ovl0_func_8009fc40(arg0);
                }
            }
        }
        break;
    case 2:
                if (!play_once(pick_snd(0x208, 0x124), 1)) {
            ovl0_func_8009fc40(arg0);
        }
        break;
    case 5:
                if (!play_once(pick_snd(0x28C, 0x132), 1)) {
            ovl0_func_8009fc40(arg0);
        }
        break;
    default:
        ovl0_func_8009fc40(arg0);
        break;
    }
    return 0;
}

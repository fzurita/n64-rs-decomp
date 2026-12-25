/* Merged Pure-C TU: ovl0/sys/level_load_2 (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x20]; f32 f20, f24, f28, f2C, f30; } Bounds_7990;
typedef struct { u8 active; u8 pad[0x291]; s16 f292; s32 f294; u8 pad2[8]; } Player2A0;
typedef struct { u8 pad[0x18]; s32 f18; } S_121710;
typedef struct { s32 w[4]; s8 b; } Str17;

extern const char *ovl0_D_800fbcec[];
extern const char *ovl0_D_800fcf90[];
extern void *ovl0_D_800fcfb4[];
extern S_121710 D_80121710;
extern s32 D_80121740;
extern Bounds_7990 D_80127990;
extern Vec3 D_801288b8;
extern Player2A0 D_80128988[];
extern u32 D_80121748;
extern f32 D_80121774;
extern s32 ovl0_D_800fe5d0;
extern u8 ovl0_D_800fe5e0;
extern u8 D_801216e4;
extern f32 ovl0_D_800fe5dc;
extern s32 ovl0_D_800fe60c;
extern u8 ovl0_D_800fe608;
extern s32 ovl0_D_800fe610;
extern s32 ovl0_D_800fda08;
extern u16 ovl0_D_800fdb98;

extern s32 sprintf(char *, const char *, ...);
extern s16 actor_create(void *, void *, s32, s32);
extern void hob_model_load(const char *, s32, s32, s32);
extern u8 Model_Exists(const char *);
extern void ovl0_func_800b8150(void);
extern void ovl0_func_800c3b78(void);
extern void func_80036fc8(void);
extern void func_800371a8(void);
extern void func_80038f18(void);
extern void func_8003ca98(void);
extern void func_8003ee88(void);
extern void func_8004c27c(void);
extern void func_8004d0d4(void);
extern void func_8004db40(void);
extern void hob_model_shutdown(void);
extern void func_80056404(void);
extern void func_8005a32c(void);
extern void func_8005b2e0(void);
extern void func_8005b300(void);
extern void func_8005c270(void);
extern void func_8005c334(void);
extern void ovl0_func_800b8bf0(void);
extern void actor_ai_pool_shutdown(void);
extern void SongMgr_Shutdown(void);
extern void ovl0_func_800ebb2c(void);
extern s32 speech_is_idle();
extern void func_80007ff0(void *, s32, s32);
extern void hud_craft_color_set(void *, f32);
extern s32 actor_send_msg(u16, s32, s32);
extern s32 speech_resume(void);
extern u16 func_800613c4(u8);
extern void ovl0_func_800b5878(void);
extern s32 ovl0_func_800b8bb8(void);
extern void ovl0_func_800de89c(void);
extern s32 ovl0_func_800e1674(void);
extern void func_8008d91c(s32, s32, s32);

void GameLoop_CreatePlayerCraft(s32 *arg0) {
    char buf[0x50];
    f32 id[8];
    s32 i;
    D_801288b8.y = 0.0f;
    D_801288b8.x = D_80127990.f20 + (D_80127990.f24 - D_80127990.f20) * 0.5f;
    D_801288b8.z = D_80127990.f2C + (D_80127990.f30 - D_80127990.f2C) * 0.5f;
    if (D_80121740 == 0x14) {
        D_80128988[0].f294 = 0;
        sprintf(buf, "imp_stuff/atst_hi");
        hob_model_load(buf, 0, 0, 0);
        id[0] = 0.0f;
        actor_create((void *)&ovl0_func_800c3b78, id, 2, 0x64);
        sprintf(buf, "pl_crafts/%s", ovl0_D_800fbcec[0]);
        hob_model_load(buf, 0, 0, 0);
        D_80128988[0].f292 = actor_create((void *)&ovl0_func_800b8150, id, 4, 0x64);
        return;
    }
    for (i = 0; i < 1; i++) {
        Player2A0 *p = &D_80128988[i];
        if (p->active != 0) {
            p->f294 = arg0[i];
            if (!Model_Exists(ovl0_D_800fcf90[p->f294])) {
                sprintf(buf, "%s/%s", (p->f294 != 6) ? "pl_crafts" : "imp_stuff", ovl0_D_800fcf90[p->f294]);
                if (p->f294 == 3 && (D_80121710.f18 & 2)) {
                    __builtin_memcpy(buf, "pl_crafts/rmobil", 17);
                }
                hob_model_load(buf, 0, 1, 0x10000);
            }
            id[0] = (f32)i;
            actor_create(ovl0_D_800fcfb4[p->f294], id, 4, 0x64);
            if (!Model_Exists(ovl0_D_800fbcec[p->f294])) {
                sprintf(buf, "pl_crafts/%s", ovl0_D_800fbcec[p->f294]);
                hob_model_load(buf, 0, 1, 0x10000);
            }
            p->f292 = actor_create((void *)&ovl0_func_800b8150, id, 4, 0x64);
        }
    }
}

void level_unload_cleanup(void) {
    extern void ovl0_func_800e0c70(f32);

    if ((D_80121748 = (u32)D_80121774) >= 0x1735U) {
        D_80121748 = 0x1734;
    }
    ovl0_func_800e0c70(0.8f);
    func_8005c270();
    func_8005c334();
    func_8004db40();
    func_80056404();
    func_8005a32c();
    func_8004d0d4();
    func_800371a8();
    func_80038f18();
    func_8005b2e0();
    func_8005b300();
    func_8004c27c();
    hob_model_shutdown();
    func_80036fc8();
    func_8003ee88();
    func_8003ca98();
    SongMgr_Shutdown();
    ovl0_func_800ebb2c();
    ovl0_func_800b8bf0();
    actor_ai_pool_shutdown();
}

void ovl0_func_800ed6ac(void) {
    if ((ovl0_D_800fe5e0 == 0) && (speech_is_idle() != 0)) {
        D_801216e4 = 2;
        ovl0_D_800fe5d0 |= 1;
        ovl0_D_800fe5e0 += 1;
    }
}

void ovl0_func_800ed708(void) {
    if ((ovl0_D_800fe5e0 == 0) && (speech_is_idle() != 0)) {
        D_801216e4 = 1;
        ovl0_D_800fe5d0 |= 1;
        ovl0_D_800fe5e0 += 1;
    }
}

void ovl0_func_800ed764(void) {

}

void ovl0_func_800ed76c(f32 arg0) {
    u8 sp10[4];

    func_80007ff0(sp10, 0, 4);
    sp10[3] = 0xFF;
    if (ovl0_D_800fe5dc > 0.5f) {
        if ((ovl0_D_800fe5dc - arg0) <= 0.5f) {
            hud_craft_color_set(sp10, 2.0f);
        }
    }
    ovl0_D_800fe5dc -= arg0;
    if (ovl0_D_800fe5dc < 0.0f) {
        ovl0_D_800fe60c |= 0x40;
    }
}

void ovl0_func_800ed810(f32 arg0) {
    ovl0_D_800fe5dc += arg0;
    if (ovl0_D_800fe5e0 == 0) {
        if (ovl0_D_800fe5dc > 7.0f) { ovl0_D_800fe5e0 = 1; return; }
    }
    if (ovl0_D_800fe5e0 == 1) {
        actor_send_msg(func_800613c4(ovl0_D_800fe608), 0xC, 0);
        ovl0_D_800fe5dc = 0.0f;
        ovl0_D_800fe5e0 = 2;
    } else if (ovl0_D_800fe5e0 == 2) {
        if (ovl0_D_800fe5dc >= 1.0f) {
            ovl0_func_800b5878(); ovl0_func_800b8bb8(); ovl0_func_800e1674();
            ovl0_func_800de89c(); func_8005c270(); speech_resume(); ovl0_D_800fe610 = 0;
        }
    }
}

s32 ovl0_func_800ed90c(void) {
    u16 *var_a0;
    s32 *var_a1;
    s32 var_a2;
    u16 temp_v1;

    var_a2 = 0;
    var_a0 = &ovl0_D_800fdb98;
    var_a1 = &ovl0_D_800fda08;
    do {
        temp_v1 = (*(u16 *)((s8 *)(var_a1) + (0x1A)));
        var_a1 += 9;
        var_a2 += 1;
        *var_a0 = (u16)(*var_a0 & ~temp_v1);
        var_a0 += 1;
    } while (var_a2 <= 0);
    if (ovl0_D_800fe610 != 6) {
        ovl0_D_800fe610 = 6;
        func_8008d91c(0, 0x3E8, 0xFF);
        ovl0_D_800fe5dc = 1.1f;
    }
    return 1;
}

s32 ovl0_func_800ed990(void) {
    extern f32 ovl0_func_800e0c70(f32);

    if (ovl0_D_800fe610 == 1) {
        ovl0_func_800e0c70(0.75f);
        ovl0_D_800fe5e0 += 1;
    }
    return 1;
}

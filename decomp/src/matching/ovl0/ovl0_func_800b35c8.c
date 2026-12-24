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
    u16 flags;
    s16 label;
    s16 param;
} MenuItem;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vtx3s;

typedef struct {
    u8 pad0[0x234];
    s32 player;
    u8 pad238[0x20];
    u8 state;
    u8 pad259[3];
    f32 fade;
    f32 spin;
    u8 pad264[0x7BC - 0x264];
    u16 saved_snd[4];
    u8 hint_idx;
    u8 active_hint;
    u8 pad7C6[0xC78 - 0x7C6];
    void *node_next;
    void *node_prev;
    void *node_parent;
    void *node_child;
    void *node_obj;
    s32 node_unk14;
    u8 padC90[4];
    f32 node_mtx[12];
    void *obj_next;
    void *obj_prev;
    void *obj_src;
    s32 obj_flags;
    s32 obj_fog;
    s32 obj_num_verts;
    s32 obj_num_norms;
    f32 obj_lights;
    void *obj_prims;
    void *obj_verts;
    void *obj_norms;
    u8 padCF0[0x30];
    void *mesh_next;
    void *mesh_prev;
    void *mesh_polys;
    s32 mesh_num_polys;
    s32 poly_flags;
    s32 poly_off;
    s32 poly_pad;
    s16 poly_v0;
    s16 poly_v1;
    s16 poly_v2;
    s16 poly_v3;
    u8 poly_rgba[4];
    Vtx3s verts[4];
    s16 sel;
    u8 menu_id;
    u8 btn_lock;
    u8 save_timer;
    u8 padD6D[3];
    f32 blink_t;
    f32 anim_t;
    f32 repeat_t;
    f32 repeat_t2;
    f32 hint_t;
} PauseMenu;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
} MissionProg;

typedef struct {
    u8 pad0[0xC];
    u32 ctrlFlags[1];
    u32 optFlags;
    u8 pad14[0xC];
    u8 vol[3];
} SaveOpts;

extern void func_80012900(void *);
extern void func_800180b0(void *, f32, f32, f32);
extern void func_8005bb58(s32, s32, f32, s32);
extern s32 func_8005c420(s32);
extern void func_80062c48(void);
extern void func_80062ef4(void);
extern void func_8008d91c(s32, s32, s32);
extern void func_8008db88(s32, s32, s32);
extern void sndFXAssignVolGroup2FXId(s32, s32);
extern u8 ovl0_func_800b33f0(s32, s32);

extern u8 ovl0_D_800fb970[][4];
extern MenuItem ovl0_D_800fb9c4[];
extern MenuItem ovl0_D_800fba14[];
extern MenuItem ovl0_D_800fba58[];
extern MenuItem ovl0_D_800fbadc[];
extern u16 ovl0_D_800fdb98[4];
extern u32 ovl0_D_800fe5d0;
extern u8 ovl0_D_800fe5e1;
extern u32 ovl0_D_800fe60c;
extern s32 ovl0_D_800fe610;
extern MissionProg D_801216e0;
extern SaveOpts D_80121710;
extern u32 D_80121720;
extern s32 D_80121740;
extern u8 D_80129408;
extern u32 D_80129468;
extern u8 D_801294f6;
extern u32 D_801294f8;

void ovl0_func_800b35c8(PauseMenu *arg0, f32 arg1) {
    s32 i;
    if (arg0->state == 0) {
        if (ovl0_D_800fe610 != 5) {
            return;
        }
        arg0->state = 1;
        arg0->sel = 0;
        arg0->menu_id = 0;
        arg0->btn_lock = 1;
        arg0->save_timer = 0;
        arg0->node_child = NULL;
        arg0->node_parent = NULL;
        arg0->node_prev = NULL;
        arg0->node_next = NULL;
        arg0->node_obj = &arg0->obj_next;
        arg0->node_unk14 = 0;
        arg0->repeat_t2 = arg0->repeat_t = arg0->anim_t = arg0->blink_t = arg0->spin = arg0->fade = 0.0f;
        func_800180b0(arg0->node_mtx, 0.0f, 0.0f, 1.0f);
        arg0->obj_flags = 0x02560000;
        arg0->obj_num_verts = 4;
        arg0->obj_prims = &arg0->mesh_next;
        arg0->obj_prev = NULL;
        arg0->obj_next = NULL;
        arg0->obj_src = NULL;
        arg0->obj_lights = 0.0f;
        arg0->obj_fog = 0;
        arg0->obj_num_norms = 0;
        arg0->obj_verts = arg0->verts;
        arg0->obj_norms = NULL;
        func_80012900(&arg0->obj_next);
        arg0->mesh_polys = &arg0->poly_flags;
        arg0->mesh_num_polys = 1;
        arg0->poly_flags = 8;
        arg0->poly_v2 = 1;
        arg0->poly_v0 = 3;
        arg0->poly_v1 = 2;
        arg0->verts[3].x = -0x100;
        arg0->verts[1].y = -0x100;
        arg0->verts[0].y = -0x100;
        arg0->verts[0].x = -0x100;
        arg0->mesh_prev = NULL;
        arg0->mesh_next = NULL;
        arg0->poly_off = 0x060C5140;
        arg0->poly_pad = 0;
        arg0->poly_v3 = 0;
        arg0->poly_rgba[0] = 0;
        arg0->poly_rgba[1] = 0;
        arg0->poly_rgba[2] = 0;
        arg0->poly_rgba[3] = 0;
        arg0->verts[3].y = 0x100;
        arg0->verts[2].y = 0x100;
        arg0->verts[2].x = 0x100;
        arg0->verts[1].x = 0x100;
        arg0->verts[3].z = 0;
        arg0->verts[2].z = 0;
        arg0->verts[1].z = 0;
        arg0->verts[0].z = 0;
        arg0->poly_flags |= 2;
        sndFXAssignVolGroup2FXId(0x17, 0xA);
        sndFXAssignVolGroup2FXId(0x16, 0xA);
        func_8008d91c(0x7F, 0, 0xA);
        arg0->hint_idx = 0;
        arg0->hint_t = 8.0f;
        for (i = 0; i < 4; i++) {
            arg0->saved_snd[i] = ovl0_D_800fdb98[i];
            ovl0_D_800fdb98[i] = 0;
        }
        if (!(D_80121720 & 1)) {
            D_80129468 = (D_80129468 & ~0x11) | 4;
            D_801294f8 = (D_801294f8 | 0x11) & ~4;
        } else {
            D_80129468 |= 0xC;
            D_801294f8 |= ~0xC;
        }
    }

    arg0->spin += arg1 * 0.25f * 3.1415927f;
    if (arg0->state == 1) {
        arg0->fade += arg1;
        if (arg0->fade >= 1.0f) {
            arg0->state = 3;
            arg0->fade = 1.0f;
        }
    } else if (arg0->state == 2) {
        arg0->fade -= arg1;
        if (arg0->fade <= 0.0f) {
            arg0->state = 0;
            ovl0_D_800fe5d0 |= 0x20;
            sndFXAssignVolGroup2FXId(0x17, 0xFE);
            sndFXAssignVolGroup2FXId(0x16, 0xFE);
            for (i = 0; i < 4; i++) {
                ovl0_D_800fdb98[i] = arg0->saved_snd[i];
            }
            if (!(D_80121720 & 1)) {
                D_80129468 &= ~0x15;
                D_801294f8 |= 0x15;
            } else {
                D_80129468 &= ~0xC;
                D_801294f8 |= 0xC;
            }
        }
        if (ovl0_D_800fe5e1 != 0 && (ovl0_D_800fe60c & 0x100) && arg0->fade < 0.5f) {
            ovl0_D_800fe60c &= ~0x100;
        }
    } else if (arg0->state == 3) {
            MenuItem *menu;
            MenuItem *cur;
            MenuItem *p;
            s32 count;

            cur = (arg0->menu_id == 0) ? ovl0_D_800fb9c4
                : (arg0->menu_id == 1) ? ovl0_D_800fba14
                : (arg0->menu_id == 2) ? ovl0_D_800fba58
                : ovl0_D_800fbadc;
            menu = cur;

            if (arg0->menu_id == 0) {
                if (arg0->save_timer != 0) {
                    arg0->save_timer--;
                    if (arg0->save_timer == 0) {
                        func_80062c48();
                    }
                }
            }

            count = 0;
            {
                s32 i;
                for (i = 0; menu[i].flags != 0xFFFF; i++) {
                    if (menu[i].flags & 1) {
                        if (count++ == arg0->sel) {
                            cur = &menu[i];
                        }
                    }
                }
            }

            if (!(D_80121720 & 8) && arg0->menu_id == 0 && func_8005c420(0) < 0) {
                arg0->hint_t -= arg1;
                if (arg0->hint_t <= 0.0f) {
                    if (ovl0_D_800fb970[D_80121740][arg0->hint_idx] != 0xFF &&
                        !((D_801216e0.f6 >> arg0->hint_idx) & 1) &&
                        !((D_801216e0.f5 >> arg0->hint_idx) & 1)) {
                        func_8005bb58(ovl0_D_800fb970[D_80121740][arg0->hint_idx] + 0x2C0, 0x73, 0.0f, 0x80);
                        arg0->active_hint = arg0->hint_idx;
                        arg0->hint_idx = (arg0->hint_idx + 1) % 4;
                        arg0->hint_t = (arg0->hint_idx == 0) ? 1000.0f : 0.5f;
                    } else {
                        arg0->hint_idx = (arg0->hint_idx + 1) % 4;
                        arg0->hint_t = (arg0->hint_idx == 0) ? 1000.0f : 0.1f;
                        arg0->active_hint = 0xFF;
                    }
                } else {
                    arg0->active_hint = 0xFF;
                }
            }

            arg0->blink_t += arg1;
            arg0->repeat_t -= arg1;
            arg0->repeat_t2 -= arg1;
            arg0->anim_t += arg1 * 0.75f;

            if (D_80129408 != 0) {
                D_80129468 &= ~0x1D;
                D_801294f8 |= 0x1D;
                if (D_801294f6 != 0) {
                    ovl0_D_800fe60c &= ~1;
                } else {
                    ovl0_D_800fe60c |= 1;
                }
                return;
            }

            if (ovl0_func_800b33f0(arg0->player, 4) && arg0->menu_id != 0 && arg0->btn_lock == 0) {
                arg0->btn_lock = 1;
                count = 1;
                arg0->menu_id = 0;
                arg0->sel = 0;
                arg0->hint_idx = 0;
                arg0->hint_t = 8.0f;
            } else if (ovl0_func_800b33f0(arg0->player, 6) || ovl0_func_800b33f0(arg0->player, 5)) {
                if (arg0->btn_lock == 0) {
                    arg0->btn_lock = 1;
                    if (cur->flags & 0x20) {
                        menu = (cur->param == 0) ? ovl0_D_800fb9c4
                             : (cur->param == 1) ? ovl0_D_800fba14
                             : (cur->param == 2) ? ovl0_D_800fba58
                             : ovl0_D_800fbadc;
                        count = 0;
                        for (i = 0; menu[i].flags != 0xFFFF; i++) {
                            if (menu[i].flags & 1) {
                                count++;
                                if ((menu[i].flags & 0x20) && menu[i].param == arg0->menu_id) {
                                    break;
                                }
                            }
                        }
                        arg0->menu_id = cur->param;
                        arg0->sel = count - 1;
                        arg0->hint_idx = 0;
                        arg0->hint_t = 8.0f;
                    } else if (cur->flags & 0x80) {
                        D_801216e0.f4 = 0;
                        ovl0_D_800fe5d0 |= 1;
                    } else if (cur->flags & 4) {
                        D_80121710.ctrlFlags[arg0->player] ^= 1 << cur->param;
                        arg0->save_timer = 3;
                    } else if (cur->flags & 8) {
                        D_80121710.optFlags ^= 1 << cur->param;
                        arg0->save_timer = 3;
                        if (cur->param == 7) {
                            func_80062ef4();
                        }
                    } else if (cur->flags & 2) {
                        ovl0_D_800fe60c ^= 1 << cur->param;
                        arg0->save_timer = 3;
                    } else if (cur->flags & 0x40) {
                        arg0->state = 2;
                    }
                    func_8008db88(0x17, 0x5F, 0x40);
                }
            } else {
                arg0->btn_lock = 0;
            }

            if (cur->flags & 0x200) {
                s32 changed = 0;
                f32 val;
                if (cur->param == 0) {
                    val = (f32)D_80121710.vol[0];
                } else if (cur->param == 1) {
                    val = (f32)D_80121710.vol[1];
                } else {
                    val = (f32)D_80121710.vol[2];
                }
                if (ovl0_func_800b33f0(arg0->player, 2)) {
                    val -= arg1 * 32.0f;
                    if (val < 0.0f) {
                        val = 0.0f;
                    }
                    changed = 1;
                } else if (ovl0_func_800b33f0(arg0->player, 3)) {
                    val += arg1 * 32.0f;
                    if (val > 127.0f) {
                        val = 127.0f;
                    }
                    changed = 1;
                }
                if (changed) {
                    if (cur->param == 0) {
                        D_80121710.vol[0] = (u8)val;
                    } else if (cur->param == 1) {
                        D_80121710.vol[1] = (u8)val;
                    } else {
                        D_80121710.vol[2] = (u8)val;
                    }
                    arg0->save_timer = 3;
                    func_80062ef4();
                }
            }

            if (ovl0_func_800b33f0(arg0->player, 0) || (cur->label == 0x32 && ovl0_func_800b33f0(arg0->player, 2))) {
                if (arg0->repeat_t <= 0.0f) {
                    arg0->repeat_t = 0.5f;
                    arg0->blink_t = 0.25f;
                    if (--arg0->sel < 0) {
                        arg0->sel = count - 1;
                    }
                    func_8008db88(0x16, 0x5F, 0x40);
                }
            } else if (ovl0_func_800b33f0(arg0->player, 1) || (cur->label == 0x31 && ovl0_func_800b33f0(arg0->player, 3))) {
                if (arg0->repeat_t <= 0.0f) {
                    arg0->repeat_t = 0.5f;
                    arg0->blink_t = 0.25f;
                    if (++arg0->sel >= count) {
                        arg0->sel = 0;
                    }
                    func_8008db88(0x16, 0x5F, 0x40);
                }
            } else {
                arg0->repeat_t = 0.0f;
            }

            if (D_80121710.ctrlFlags[arg0->player] & 8) {
                ovl0_D_800fe60c &= ~0x80;
            } else {
                ovl0_D_800fe60c |= 0x80;
            }
            if (ovl0_D_800fe610 != 5) {
                arg0->state = 2;
            }
    }
}

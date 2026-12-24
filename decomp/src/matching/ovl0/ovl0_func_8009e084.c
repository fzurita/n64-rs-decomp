/* @rodata_f32 0x3e000000=ovl0_D_800963a0 */
/* @rodata_f32 0x40000000=ovl0_D_800963a4 */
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
    f32 m[12];
} Mat3x4;

typedef struct {
    s32 pad0;
    s32 *vars;
    void *frame;
    void *inst;
    u8 pad10[6];
    u16 id;
} GameObj;

typedef struct {
    void *inst;
    u8 body[0xB0];
    u16 craft_type;
    u16 obj_id;
    s32 player;
    void *shadow;
    u8 padC0[0x178 - 0xC0];
    s32 secondary_type;
    s32 pad17C;
    u16 status_flags;
    u16 pad182;
    f32 invuln_timer;
    u8 pad188[0x29C - 0x188];
} CraftSlot;

typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot craft;
} PlayerEntry;

typedef struct {
    u8 pad0[4];
    u16 mode;
} CamMode;

typedef struct {
    s32 pad0;
    CamMode *cam;
    u8 pad8[0x13C];
} PlayerView;

typedef struct {
    void *view;
    s32 pad4;
    void *draw_list;
} DrawArgs;

typedef struct {
    u16 source_id;
} HitMsg;

typedef struct {
    s32 pad0;
    s32 f4;
    u8 pad8[0x10];
    u8 f18;
} Msg9;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern u16 func_800373bc(void *, void *, s32, s32);
extern s32 func_8004ba80(void);
extern void *func_8004e714(void *);
extern void func_8004f000(void *);
extern s32 func_8004f4f0(void *, void *, void *, f32);
extern void func_8004fbc4(void *, void *, s32, Mat3x4 *, s32, s32);
extern void func_800511d4(void *);
extern void *func_80060798(f32, f32, s32);
extern void func_80060948(void *, void *, void *, void *);
extern void ovl0_func_8009bdc0(s32 *, s32, u16);
extern void ovl0_func_8009c0b4(s32 *, f32);
extern void ovl0_func_8009da94(s32 *, f32);
extern void ovl0_func_8009e6f8(Mat3x4 *, s32 *, f32);
extern void ovl0_func_8009f03c(void *);
extern void ovl0_func_8009f418(void);
extern void ovl0_func_8009f4f8(void);
extern void ovl0_func_8009f670(s32);
extern void ovl0_func_800a12a0(CraftSlot *, void *);
extern void ovl0_func_800a5098(CraftSlot *, void *);
extern void ovl0_func_800a5598(CraftSlot *);
extern void ovl0_func_800a57c0(CraftSlot *);
extern s32 ovl0_func_800b0b40(void);
extern void ovl0_func_800eeedc(s32, void *, void *);
extern void ovl0_func_800f0000(void);
extern u8 ovl0_func_800f0864(s32);
extern void ovl0_func_800f090c(void);
extern void ovl0_func_800f2380(CraftSlot *, s32, void *);
extern void ovl0_func_800f2510(s32, f32);
extern void ovl0_func_800f2b00(s32);
extern void ovl0_func_800f2b68(s32);

extern u8 D_80092c8c;
extern s32 ovl0_D_8009632c;
extern s32 ovl0_D_80096364;
extern s32 ovl0_D_800fb23c;
extern s32 *ovl0_D_800fd2c0;
extern s32 ovl0_D_800fe60c;
extern PlayerEntry D_80128988[];
extern PlayerView D_801298e8[];
extern u16 D_8012a130[];

s32 ovl0_func_8009e084(GameObj *arg0, u16 arg1, void *arg2) {
    s32 *vars = arg0->vars;
    CraftSlot *cv;

    if (D_80092c8c != 0) {
        switch (arg1) {
            case 2:
                cv = &D_80128988[*vars].craft;
                ovl0_func_800a57c0(cv);
                func_8000227c(cv->shadow);
                func_8004f000(cv->inst);
                ovl0_func_800f0000();
                ovl0_func_800f2b00(0);
                ovl0_func_8009f4f8();
                break;
            case 3: {
                Mat3x4 mat;
                cv = &D_80128988[*vars].craft;
                func_8004fbc4(cv->inst, &ovl0_D_8009632c, 0, &mat, 0, 0);
                ovl0_func_8009e6f8(&mat, vars + 0xC, *(f32 *)arg2);
                ovl0_func_800f2510(0, *(f32 *)arg2);
                break;
            }
            case 4:
                cv = &D_80128988[*vars].craft;
                func_800511d4(cv->inst);
                ovl0_func_8009f03c(arg2);
                break;
            case 9:
                if (((Msg9 *)arg2)->f18 == 14) {
                    ovl0_func_8009f670(((Msg9 *)arg2)->f4);
                }
                break;
        }
    } else {
        if (arg1 != 2 && (ovl0_D_800fe60c & 4) != 0) {
            return 1;
        }
    switch (arg1) {
        case 1: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)arg2;

            vars = (s32 *)func_800020c0(0x120, 0);
            arg0->vars = vars;
            cv = &D_80128988[(s32)params[0]].craft;
            ovl0_D_800fd2c0 = vars;
            cv->inst = func_8004e714(&ovl0_D_80096364);
            cv->obj_id = arg0->id;
            arg0->inst = cv->inst;
            arg0->frame = cv->body;
            if (params[0] >= 0.0f) {
                D_80128988[(s32)params[0]].player_obj_id = arg0->id;
                cv->player = (s32)params[0];
                status = 1;
            } else {
                status = 0;
            }
            ovl0_func_800a12a0(cv, NULL);
            ovl0_func_8009bdc0(vars, (s32)params[0], status);
            cv->secondary_type = ovl0_func_800f0864(0);
            ovl0_func_8009f418();
            ovl0_func_800f2380(cv, 0, &ovl0_D_800fb23c);
            func_80035a54(D_8012a130[1], arg0);
            func_80035a54(D_8012a130[14], arg0);
            cv->shadow = func_80060798(0.125f, 0.125f, 4);
            sound_params[0] = arg0->id;
            sound_params[1] = cv->craft_type;
            func_800373bc(ovl0_func_800b0b40, sound_params, 1, 100);
            func_800373bc(func_8004ba80, &arg0->id, 1, 100);
            break;
        }
        case 12:
            cv = &D_80128988[*vars].craft;
            cv->invuln_timer = 2.0f;
            cv->status_flags = (cv->status_flags & ~0x20) | 0x40;
            ovl0_func_800a12a0(cv, cv->body);
            ovl0_func_8009bdc0(vars, cv->player, 0x40);
            ovl0_func_800f090c();
            ovl0_func_800f2b68(0);
            break;
        case 2:
            cv = &D_80128988[*vars].craft;
            ovl0_func_800a5598(cv);
            ovl0_func_800a57c0(cv);
            func_8000227c(cv->shadow);
            func_8004f000(cv->inst);
            ovl0_func_800f0000();
            ovl0_func_800f2b00(0);
            ovl0_func_8009f4f8();
            break;
        case 3:
            ovl0_func_8009c0b4(vars, *(f32 *)arg2);
            ovl0_func_8009da94(vars, *(f32 *)arg2);
            break;
        case 9:
            if (((Msg9 *)arg2)->f18 == 14) {
                ovl0_func_8009f670(((Msg9 *)arg2)->f4);
            }
            break;
        case 5: {
            HitMsg *hit = (HitMsg *)arg2;
            ovl0_func_800a5098(&D_80128988[*vars].craft, hit);
            if (hit->source_id != 0xFFFF) {
                func_80036144(hit->source_id);
            }
            break;
        }
        case 4: {
            DrawArgs *da = (DrawArgs *)arg2;
            cv = &D_80128988[*vars].craft;
            func_800511d4(cv->inst);
            if ((cv->status_flags & 0x100) == 0) {
                if (D_801298e8[cv->player].cam->mode != 3) {
                    func_8004f4f0(da->view, cv->inst, cv->body, 1.0f);
                    if ((cv->status_flags & 0x80) == 0) {
                        func_80060948(da->draw_list, da->view, cv->body, cv->shadow);
                    }
                }
                ovl0_func_800eeedc(0, da, cv->body);
                ovl0_func_8009f03c(da);
            }
            break;
        }
    }
    }
    return 1;
}

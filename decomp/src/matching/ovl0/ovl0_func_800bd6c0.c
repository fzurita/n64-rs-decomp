/* @rodata_f32 0x49742400=ovl0_D_80097e30 */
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
    Vec3f pos;
    f32 rest[9];
} ObjFrame;

typedef struct {
    u8 pad0[0xC];
    void *model;
} GameObj;

extern u16 func_800613c4(s32);
extern Vec3f *func_8003752c(u16);
extern u16 func_80036ff8(u16, void *);
extern f32 func_800188a4(Vec3f *);
extern GameObj *func_8003750c(u16);
extern void func_8004fbc4(void *, char *, s32, ObjFrame *, void *, s32);
extern u16 func_800362c4(void *);

extern u16 D_8012a150;
extern char *ovl0_D_800fc24c[];

u16 ovl0_func_800bd6c0(f32 max_dist, f32 *out_dist, ObjFrame *out_frames, s32 *out_corner) {
    u8 iter[8];
    ObjFrame frame;
    Vec3f diff;
    u16 best_id;
    GameObj *best_obj = NULL;
    Vec3f *player_pos;
    u16 id;

    player_pos = func_8003752c(func_800613c4(0));
    best_id = 0xFFFF;
    *out_dist = 1000000.0f;

    id = func_80036ff8(D_8012a150, iter);
    while (id != 0xFFFF) {
        Vec3f *pos = func_8003752c(id);
        diff.x = player_pos->x - pos->x;
        diff.y = player_pos->y - pos->y;
        diff.z = player_pos->z - pos->z;
        if (!(func_800188a4(&diff) > max_dist)) {
            GameObj *obj = func_8003750c(id);
            s32 idx = 0;
            while (ovl0_D_800fc24c[idx] != NULL) {
                f32 d;
                func_8004fbc4(obj->model, ovl0_D_800fc24c[idx], 0, &frame, NULL, 0);
                diff.x = player_pos->x - frame.pos.x;
                diff.y = player_pos->y - frame.pos.y;
                diff.z = player_pos->z - frame.pos.z;
                d = func_800188a4(&diff);
                if (!(d > *out_dist)) {
                    best_id = id;
                    *out_dist = d;
                    *out_frames = frame;
                    *out_corner = idx;
                    best_obj = obj;
                }
                idx++;
            }
        }
        id = func_800362c4(iter);
    }

    if (best_id != 0xFFFF) {
        s32 idx = *out_corner;
        s32 base = (idx < 4) ? 0 : 4;
        s32 i;
        for (i = 1; i < 4; i++) {
            idx++;
            if ((idx & 3) == 0) {
                idx = base;
            }
            func_8004fbc4(best_obj->model, ovl0_D_800fc24c[idx], 0, &out_frames[i], NULL, 0);
        }
    }
    return best_id;
}

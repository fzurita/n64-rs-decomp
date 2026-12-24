/* @rodata_f32 0x41200000=ovl0_D_80096460 */
/* @rodata_f32 0x41a00000=ovl0_D_80096464 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u32 pad0;
    Vec3f pos;
    u8 pad10[0xB8 - 0x10];
    s32 player;
    u8 padBC[0x198 - 0xBC];
    Vec3f impulse;
    u8 pad1A4[0x1C0 - 0x1A4];
    s32 rumble_handle;
    s32 rumble_prio;
} CraftSlot;

typedef struct {
    u8 data[0xC];
} RumbleRec;

extern f32 func_800188a4(Vec3f *);
extern u8 get_pad_record_active_flag(u8);
extern void func_800032d8(s32);
extern s32 pad_press_record_author(u8, RumbleRec *);

extern u32 D_80121720;
extern s32 ovl0_D_800fe610;
extern RumbleRec ovl0_D_800fd7c0[];

#define PLAY_RUMBLE(s, prio_val) \
    do { \
        s32 prio = (prio_val); \
        if ((D_80121720 & 0x60) == 0 && ovl0_D_800fe610 == 0) { \
            if ((s)->rumble_prio <= prio || get_pad_record_active_flag((u8)(s)->player) == 0) { \
                if ((s)->rumble_handle != -1) { \
                    func_800032d8((s)->rumble_handle); \
                } \
                (s)->rumble_handle = pad_press_record_author((u8)(s)->player, &ovl0_D_800fd7c0[prio]); \
                if ((s)->rumble_handle != -1) { \
                    (s)->rumble_prio = prio; \
                } \
            } \
        } \
    } while (0)

void ovl0_func_8009ffd8(CraftSlot *arg0, f32 arg1) {
    f32 len;

    arg0->pos.x += arg0->impulse.x * arg1;
    arg0->pos.y += arg0->impulse.y * arg1;
    arg0->pos.z += arg0->impulse.z * arg1;

    if (arg0->impulse.x != 0.0f || arg0->impulse.y != 0.0f || arg0->impulse.z != 0.0f) {
        len = func_800188a4(&arg0->impulse);
        if (len < 10.0f) {
            PLAY_RUMBLE(arg0, 3);
        } else if (len < 20.0f) {
            PLAY_RUMBLE(arg0, 2);
        } else {
            PLAY_RUMBLE(arg0, 1);
        }
    }
    arg0->impulse.x = arg0->impulse.y = arg0->impulse.z = 0.0f;
}

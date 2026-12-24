/* @rodata_f32 0x3e99999a=ovl2_D_800963d8 0x3f000000=ovl2_D_80096428 0x3f19999a=ovl2_D_8009642c,ovl2_D_80096434 0x3f333333=ovl2_D_80096430 0x3ecccccd=ovl2_D_80096438 0x3f4ccccd=ovl2_D_8009643c 0x42480000=ovl2_D_80096440 0x40000000=ovl2_D_80096444 */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad00[0x4A];
    u16 numObjects;
} CsScript;

typedef struct {
    u8 pad00[2];
    u8 craft;
    u8 flags;
    u8 pad04[0x6C];
    Vec3f pos;       /* 0x70 */
    u8 pad7C[0x40];
    u8 sound[0x44];  /* 0xBC */
    u8 volume;       /* 0x100 */
    u8 pad101[0x3B];
} CsSlot; /* 0x13C */

extern CsSlot *ovl2_D_800a28e0;
extern Vec3f ovl2_D_800a2a20;
extern u8 ovl2_D_800a2a30[];

extern void *func_80007ff0(void *dst, s32 val, u32 n);
extern u32 func_800864bc(void *em, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, u32 flags, u16 fxId, u8 maxVol, u8 minVol);
extern u32 func_800866c0(void *em, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, u32 flags, u16 fxId, u32 groupId, u8 maxVol, u8 minVol);
extern u32 func_80086074(void *li, Vec3f *pos, Vec3f *dir, Vec3f *heading, Vec3f *up, f32 frontSurDis, f32 backSurDis, f32 soundSpeed, u32 flags, u8 vol);

void ovl2_func_8009ad4c(CsScript *script, f32 *view) {
    Vec3f eye;
    Vec3f dir;
    Vec3f up;
    Vec3f still;
    u32 i;

    func_80007ff0(&still, 0, sizeof(still));
    for (i = 0; i < script->numObjects; i++) {
        if (ovl2_D_800a28e0[i].flags & 2) {
            ovl2_D_800a28e0[i].volume = 0;
            switch (ovl2_D_800a28e0[i].craft) {
                case 0:
                    func_800864bc(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.3f, 0xF, 0x0E, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x5A;
                    break;
                case 4:
                    func_800864bc(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.0f, 0xF, 0x12, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x5A;
                    break;
                case 1:
                    func_800864bc(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.3f, 0xF, 0x11, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x64;
                    break;
                case 2:
                    func_800864bc(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.5f, 0xF, 0x0D, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x64;
                    break;
                case 3:
                    func_800864bc(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.3f, 0xF, 0x10, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x64;
                    break;
                case 5:
                    func_800864bc(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 12.0f, 0.6f, 0xF, 0x2D, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x78;
                    break;
                case 6:
                    func_800864bc(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.7f, 0xF, 0x6E, 0x5A, 0);
                    ovl2_D_800a28e0[i].volume = 0x6E;
                    break;
                case 7:
                case 8:
                case 9:
                case 10:
                    func_800866c0(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 21.0f, 0.6f, 0xF, 6, 1, 0x7F, 0x28);
                    ovl2_D_800a28e0[i].volume = 0x7F;
                    break;
                case 15:
                case 16:
                case 17:
                    func_800866c0(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.4f, 0xF, 0x38, 1, 0x5A, 0x28);
                    ovl2_D_800a28e0[i].volume = 0x78;
                    break;
                case 14:
                    func_800866c0(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 34.0f, 0.8f, 0xF, 0x37, 1, 0x7F, 0x50);
                    ovl2_D_800a28e0[i].volume = 0x7F;
                    break;
            }
        }
    }
    eye.x = view[9];
    eye.y = view[10];
    eye.z = view[11];
    dir.x = view[2];
    dir.y = view[5];
    dir.z = view[8];
    up.x = -view[1];
    up.y = -view[4];
    up.z = -view[7];
    func_80086074(ovl2_D_800a2a30, &eye, &dir, &dir, &up, 2.0f, 2.0f, 50.0f, 1, 0x7F);
    ovl2_D_800a2a20 = eye;
}

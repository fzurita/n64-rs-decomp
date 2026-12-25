/* Merged Pure-C TU: ovl0/levels/kileii (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_8009aa20;
extern s32 ovl0_D_8009aa28;
extern s32 ovl0_D_8009aa30;
extern s32 ovl0_D_8009aa38;
extern s32 ovl0_D_8009aa4c;
extern s32 ovl0_D_800fec80;
extern s32 ovl0_D_800fec84;
extern s32 ovl0_D_800fec88;
extern s32 ovl0_D_800fec8c;
extern s32 ovl0_D_800fec90;

extern s32 ovl0_func_800b8e0c();
extern s32 ovl0_func_800b8e68();
extern s32 ovl0_func_800b8eb8();
extern s32 ovl0_func_800b8ee8();
extern s32 ovl0_func_800b8f7c();
extern s32 ovl0_func_800b9038();
extern s32 ovl0_func_800b9150();
extern s32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b9664();
extern s32 ovl0_func_800b95b8(f32);

s32 ovl0_func_800f60d0(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;

    temp_v0 = ovl0_func_800b8e68(0x61);
    if ((temp_v0 == 1) && (ovl0_func_800b8e68(0x62) == 0) && (ovl0_func_800b8e68(0x63) == 0) && (ovl0_D_800fec88 == 0)) {
        ovl0_D_800fec88 = temp_v0;
        ovl0_func_800b9150(&ovl0_D_8009aa20);
        ovl0_func_800b8e0c(0x3D, 1);
        ovl0_func_800b95e8(0x8A, 0.5f);
        ovl0_func_800b95e8(0x11A, 0.5f);
    }
    if (ovl0_func_800b8e68(0x61) == 0) {
        temp_v0_2 = ovl0_func_800b8e68(0x62);
        if ((temp_v0_2 == 1) && (ovl0_func_800b8e68(0x63) == 0) && (ovl0_D_800fec80 == 0)) {
            ovl0_D_800fec80 = temp_v0_2;
            ovl0_func_800b9150(&ovl0_D_8009aa28);
            ovl0_func_800b8e0c(0x40, 1);
            ovl0_func_800b95e8(0x2A6, 0.5f);
            ovl0_func_800b95e8(0x8B, 3.0f);
        }
    }
    if ((ovl0_func_800b8e68(0x61) == 0) && (ovl0_func_800b8e68(0x62) == 0)) {
        temp_v0_3 = ovl0_func_800b8e68(0x63);
        if ((temp_v0_3 == 1) && (ovl0_D_800fec84 == 0)) {
            ovl0_D_800fec84 = temp_v0_3;
            ovl0_func_800b9150(&ovl0_D_8009aa30);
            ovl0_func_800b8e0c(0x43, 1);
            ovl0_func_800b95e8(0x2A6, 0.5f);
            ovl0_func_800b95e8(0x8A, 3.0f);
        }
    }
    if ((ovl0_func_800b8ee8(0x14) >= 0x15) && (ovl0_func_800b8e68(0x61) == 0)) {
        ovl0_func_800b8e0c(0x61, 1);
        ovl0_func_800b8eb8(0x63, 1);
        ovl0_func_800b8f7c(2);
        ovl0_func_800b8e0c(0x78, 1);
    }
    if ((ovl0_func_800b8ee8(0x1E) >= 0xA) && (ovl0_func_800b8e68(0x62) == 0)) {
        ovl0_func_800b8e0c(0x62, 1);
        ovl0_func_800b8eb8(0x63, 1);
        ovl0_func_800b8f7c(1);
        ovl0_func_800b8e0c(0x79, 1);
    }
    if ((ovl0_func_800b8ee8(0x28) >= 6) && (ovl0_func_800b8e68(0x63) == 0)) {
        ovl0_func_800b8e0c(0x63, 1);
        ovl0_func_800b8eb8(0x63, 1);
        ovl0_func_800b8f7c(3);
        ovl0_func_800b8e0c(0x7A, 1);
    }
    if ((ovl0_func_800b8ee8(0x28) >= 6) && (ovl0_func_800b8ee8(0x1E) >= 0xA) && (ovl0_func_800b8e68(0x6A) == 0) && (ovl0_D_800fec8c == 0)) {
        ovl0_D_800fec8c = 1;
        ovl0_func_800b8e0c(0x29, 1);
        ovl0_func_800b9150(&ovl0_D_8009aa38);
        ovl0_func_800b9664(3);
    }
    if (ovl0_func_800b8ee8(0x14) >= 0x13) {
        temp_v0_4 = ovl0_func_800b8e68(0x62);
        if (temp_v0_4 == 1) {
            temp_v0_5 = ovl0_func_800b8e68(0x63);
            if ((temp_v0_5 == temp_v0_4) && (ovl0_D_800fec90 == 0)) {
                ovl0_D_800fec90 = temp_v0_5;
                ovl0_func_800b8e0c(0x32, 1);
                ovl0_func_800b9150(&ovl0_D_8009aa4c);
                ovl0_func_800b95e8(0x23D, 0.0f);
                ovl0_func_800b95e8(0x155, 0.5f);
                ovl0_func_800b95e8(0x89, 0.0f);
                ovl0_func_800b95e8(0x103, 0.0f);
                ovl0_func_800b95e8(0x156, 0.5f);
                ovl0_func_800b95e8(0x149, 0.5f);
            }
        }
    }
    temp_v0_6 = ovl0_func_800b8e68(0x61);
    if ((temp_v0_6 == 1) && (ovl0_func_800b8ee8(0x1E) >= 8)) {
        temp_v0_7 = ovl0_func_800b8e68(0x63);
        if ((temp_v0_7 == temp_v0_6) && (ovl0_D_800fec90 == 0)) {
            ovl0_D_800fec90 = temp_v0_7;
            ovl0_func_800b8e0c(0x32, 1);
            ovl0_func_800b9150(&ovl0_D_8009aa4c);
            ovl0_func_800b95e8(0x23D, 0.0f);
            ovl0_func_800b95e8(0x155, 0.5f);
            ovl0_func_800b95e8(0x89, 0.0f);
            ovl0_func_800b95e8(0x103, 0.0f);
            ovl0_func_800b95e8(0x156, 0.5f);
            ovl0_func_800b95e8(0x149, 0.5f);
        }
    }
    temp_v0_8 = ovl0_func_800b8e68(0x61);
    if (temp_v0_8 == 1) {
        temp_v0_9 = ovl0_func_800b8e68(0x62);
        if ((temp_v0_9 == temp_v0_8) && (ovl0_func_800b8ee8(0x28) >= 4) && (ovl0_D_800fec90 == 0)) {
            ovl0_D_800fec90 = temp_v0_9;
            ovl0_func_800b8e0c(0x32, 1);
            ovl0_func_800b9150(&ovl0_D_8009aa4c);
            ovl0_func_800b95e8(0x23D, 0.0f);
            ovl0_func_800b95e8(0x155, 0.5f);
            ovl0_func_800b95e8(0x89, 0.0f);
            ovl0_func_800b95e8(0x103, 0.0f);
            ovl0_func_800b95e8(0x156, 0.5f);
            ovl0_func_800b95e8(0x149, 0.5f);
        }
    }
    if (ovl0_func_800b8ee8(0x63) >= 3) {
        ovl0_func_800b9038();
    }
    return 0;
}

s32 ovl0_func_800f65fc(void) {
    ovl0_D_800fec80 = 0;
    ovl0_D_800fec84 = 0;
    ovl0_D_800fec88 = 0;
    ovl0_D_800fec8c = 0;
    ovl0_D_800fec90 = 0;
    ovl0_func_800b95b8(7.5f);
    return 0;
}

s32 ovl0_func_800f6648(void) {
    return 0;
}

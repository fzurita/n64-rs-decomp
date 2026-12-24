#include "types.h"

typedef struct {
    u8 c[4];
} Col4;

typedef struct LightNode {
    u8 f_0x00;
    u8 f_0x01;
    u16 f_0x02;
    u8 f_0x04;
    u8 f_0x05;
    u8 f_0x06;
    u8 pad_0x07;
    struct LightNode *children;
    u8 pad_0x0c[0x0c];
    s16 f_0x18;
    u16 f_0x1a;
    u8 pad_0x1c[0x08];
    f32 f_0x24;
    f32 f_0x28;
    f32 f_0x2c;
    s16 f_0x30;
    s16 f_0x32;
    Col4 f_0x34;
} LightNode;

extern f32 D_80093d84[];
extern u32 D_80121720;
extern Col4 D_80093d38[];
extern u16 *D_801217d8;

extern s32 func_80050f8c(void *, void *, s32 *);
extern void *func_800020c0(s32, s32);

s32 func_80065b64(LightNode *node, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp18;
    s32 count;
    f32 val;

    count = func_80050f8c(arg1, arg2, &sp18);
    if (count > 0) {
        if ((count >= 2 || (arg3 & 0x80)) && arg4 < 0) {
            if (node->f_0x00 == 0xFF) {
                node->f_0x00 = 0x80;
                node->f_0x04 = 0;
                node->children = (LightNode *)func_800020c0(0x2A0, 0);
            }
            sp18 = 0;
            while (node->f_0x04 < 12 && sp18 < count) {
                node->children[node->f_0x04].f_0x00 = 0xFF;
                func_80065b64(&node->children[node->f_0x04], arg1, arg2, arg3 & ~0x80, sp18, arg5);
                sp18++;
                node->f_0x04++;
            }
            return 1;
        }

        if (node->f_0x00 != 0xFF && (node->f_0x00 & 0x80)) {
            if (node->f_0x04 >= 12) {
                return 0;
            }
            node->f_0x04++;
            node = &node->children[node->f_0x04 - 1];
        }

        node->f_0x00 = arg3;
        node->f_0x01 = 0;
        node->f_0x02 = arg5;
        node->f_0x04 = (u8)sp18;
        if (arg4 >= 0) {
            node->f_0x05 = (u8)arg4;
        } else {
            node->f_0x05 = 0;
        }

        node->f_0x18 = 0x301;
        node->f_0x06 = 0;
        node->f_0x30 = node->f_0x32 = 0;
        node->f_0x24 = 45.0f;

        val = D_80093d84[arg3 & 0x1F];
        if (val <= 0.5f) {
            node->f_0x28 = node->f_0x2c = val * ((D_80121720 & 1) ? 1.1f : 1.3f);
        } else {
            node->f_0x28 = node->f_0x2c = val;
        }
        node->f_0x34 = D_80093d38[arg3 & 0x1F];
        node->f_0x1a = D_801217d8[0x24 / 2];
    } else {
        node->f_0x00 = 0xFF;
    }

    return 0;
}

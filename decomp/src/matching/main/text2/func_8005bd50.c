/* @rodata_f32 0x3f000000=D_80033530 0x3e800000=D_80033534 0x4f000000=D_80033538 */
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
    f32 delay;
    u16 id;
    u16 flags;
    u8 vol;
    u8 pad09[3];
} SpeechEntry;

extern void func_8004db74(u16, s32);
extern void func_8004dbc4(void);
extern u8 func_8005b650(u16, u8);
extern void func_8008da34(s32, s32, s32);
extern void func_8008f30c(s32);
extern u8 func_8008f39c(s32);
extern void func_8008f434(s32, u8, s32, s32, s32);

extern u16 D_800931e0[];
extern s32 D_80121720;
extern s32 D_8012a720[];
extern u8 D_8012a740[];
extern SpeechEntry D_8012a750[];
extern u8 D_8012a810;
extern u8 D_8012a811;
extern u8 D_8012a812;
extern u8 D_8012a813;
extern u16 D_8012a814;
extern f32 D_8012a818;
extern f32 D_8012a81c;
extern f32 D_8012a824;
extern u8 D_8012a82d;
extern u8 D_8012a82f;

static inline u8 is_voice_playing(u8 slot) {
    if (slot != 0 && D_8012a720[slot - 1] != -1) {
        return func_8008f39c(D_8012a720[slot - 1]);
    }
    return 0;
}

static inline void stop_voice(u8 slot) {
    if (slot > 0 && slot <= 8) {
        u8 ch = slot - 1;
        if (D_8012a720[ch] != -1) {
            if (func_8008f39c(D_8012a720[ch])) {
                func_8008f30c(D_8012a720[ch]);
            }
            D_8012a720[ch] = -1;
        }
    }
}

void func_8005bd50(f32 dt) {
    if (D_8012a811 != D_8012a810 || D_8012a812 != 0x10) {
        if (!is_voice_playing(D_8012a813)) {
            if (D_8012a82d == 0 || (D_8012a81c <= 0.0f && (D_8012a750[D_8012a810].flags & 0x80))) {
                if (D_8012a818 <= 0.0f) {
                    D_8012a813 = func_8005b650(D_8012a750[D_8012a810].id, D_8012a750[D_8012a810].vol);
                    D_8012a814 = D_8012a750[D_8012a810].id;
                    if ((D_8012a750[D_8012a810].flags & 1) && !(D_80121720 & 0x10)) {
                        func_8004db74(D_800931e0[D_8012a750[D_8012a810].id], D_8012a720[D_8012a813 - 1]);
                    }
                    D_8012a810 = (D_8012a810 + 1) % 16;
                    D_8012a812++;
                    if (D_8012a811 != D_8012a810) {
                        D_8012a818 = D_8012a750[D_8012a810].delay;
                    } else {
                        D_8012a818 = 0.0f;
                    }
                } else if (D_8012a82f == 0 && (D_8012a750[D_8012a810].flags & 6)) {
                    D_8012a818 -= dt;
                    if (D_8012a818 < 0.5f) {
                        func_8008da34(0x46, 0x258, 0xFD);
                        func_8008da34(0x5A, 0x258, 0xFE);
                        D_8012a82f = 1;
                    }
                } else {
                    D_8012a818 -= dt;
                    if (D_8012a818 < 0.0f) {
                        D_8012a818 = 0.0f;
                    }
                }
            }
        }
    } else if (D_8012a82f != 0) {
        if (!is_voice_playing(D_8012a813)) {
            D_8012a818 += dt;
            if (D_8012a818 >= 0.25f) {
                func_8008da34(0x7F, 0x12C, 0xFF);
                D_8012a82f = 0;
            }
        }
    }
    if (D_8012a81c > 0.0f) {
        D_8012a81c -= 2.0f * dt;
        if (D_8012a81c < 0.0f) {
            D_8012a81c = 0.0f;
            stop_voice(D_8012a813);
            func_8004dbc4();
        }
        if (is_voice_playing(D_8012a813)) {
            u8 vol = (u8)((f32)D_8012a740[D_8012a813 - 1] * D_8012a824 * D_8012a81c);
            u8 s = D_8012a813;
            if (D_8012a720[s - 1] != -1) {
                func_8008f434(D_8012a720[s - 1], vol, 0x40, 0, 0);
            }
        }
    }
}

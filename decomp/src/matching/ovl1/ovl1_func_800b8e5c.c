/* @rodata_f32 0x432a0000=ovl1_D_80099ebc,ovl1_D_80099ec8,ovl1_D_80099ecc 0x3f000000=ovl1_D_80099ec0,ovl1_D_80099ed0 0xc32a0000=ovl1_D_80099ec4 0x3f810004=ovl1_D_80099ed4 */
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

typedef struct Layer {
    u8 pad00[0x24];
    f32 scaleX;
    f32 scaleY;
} Layer;

typedef struct Credits {
    u8 *text;
    u8 pad04[0xC];
    u32 mask;
    u8 pad14;
    u8 active;
    u8 pad16[2];
    u8 *leftBuf;
    u8 *rightBuf;
    u8 *centerBufs[14];
    f32 scroll;
    f32 speed;
} Credits;

extern void func_800590cc(void *, Layer *, s32);
extern void func_80077ca4(s32, u8, f32);
extern Layer *func_800799b0(s32, u8);
extern void func_80079a70(s32, u8 *, u8, s16, s16);
extern void func_80079ba0(s32, s32, s32);
extern s16 func_80079f64(s32);
extern void ovl1_func_800bc1fc(Credits *);

extern void *ovl1_D_800c0868;

s32 ovl1_func_800b8e5c(Credits *c, f32 dt) {
    u8 *bufs[16];
    u16 lens[16];
    f32 ys[16];
    u8 *p;
    f32 y;
    f32 firstY = 0.0f;
    u8 col;
    u8 numCenter;
    u8 midMax;
    u8 vis;
    u8 done;
    u8 hasFirst;
    u8 i;

    bufs[0] = c->leftBuf;
    bufs[1] = c->rightBuf;
    for (i = 2; i < 16; i++) {
        bufs[i] = c->centerBufs[i - 2];
    }
    for (i = 0; i < 16; i++) {
        func_800590cc(ovl1_D_800c0868, func_800799b0(9, i), 0);
        *bufs[i] = 0;
        lens[i] = 0;
    }

    col = 0;
    midMax = 2;
    numCenter = 2;
    vis = 0;
    hasFirst = 0;
    done = 0;
    p = c->text;
    y = -c->scroll - 170.0f;

    while (!done) {
        u8 ch = *p++;
        if (ch == 0) {
            break;
        }
        if (ch == '~') {
            c->active = 0;
            ovl1_func_800bc1fc(c);
            return 1;
        }
        if (ch == '\t') {
            col = 1;
            continue;
        }
        if (ch == '#') {
            col = numCenter;
            if (vis == 1) {
                numCenter++;
                midMax = numCenter;
            }
            ys[col] = y;
            continue;
        }
        if (ch == '\n') {
            if (vis == 1) {
                for (i = 0; i < 2; i++) {
                    bufs[i][lens[i]++] = '\n';
                    bufs[i][lens[i]] = 0;
                }
            }
            col = 0;
            y += (f32)func_80079f64(9) * 0.5f;
            if (y >= -170.0f && y <= 170.0f) {
                if (!hasFirst) {
                    firstY = y;
                    hasFirst = 1;
                }
                vis = 1;
            } else {
                vis = 0;
                if (y > 170.0f) {
                    done = 1;
                }
            }
            continue;
        }
        if (vis == 1) {
            bufs[col][lens[col]++] = ch;
            bufs[col][lens[col]] = 0;
        }
    }

    func_80079ba0(0x10, 0, 0);
    func_80079a70(9, c->leftBuf, 0, -7, (s16)firstY);
    {
        Layer *l = func_800799b0(9, 0);
        l->scaleX = l->scaleY = 0.5f;
    }
    func_80079ba0(1, 0, 0);
    func_80079a70(9, c->rightBuf, 1, 7, (s16)firstY);
    {
        Layer *l = func_800799b0(9, 1);
        l->scaleX = l->scaleY = 0.5f;
    }
    func_80079ba0(2, 0x280, 0);
    for (i = 2; i < numCenter; i++) {
        func_80079a70(9, c->centerBufs[i - 2], i, -0x140, (s16)ys[i]);
        func_80077ca4(9, i, 0.6f);
    }
    c->mask = (1 << midMax) - 1;
    c->scroll += (dt * c->speed) * 1.007813f;
    return 0;
}

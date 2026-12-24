/* @rodata_base_mod8 4 */
/* @rodata_f32 0xc3a00000=ovl1_D_80099e8c 0xc3e00000=ovl1_D_80099e90 0x43000000=ovl1_D_80099e94 0x43550000=ovl1_D_80099e98,ovl1_D_80099e9c 0x40a00000=ovl1_D_80099ea0,ovl1_D_80099eb0 0x3f000000=ovl1_D_80099ea4,ovl1_D_80099eb8 0x44fa0000=ovl1_D_80099eb4 */
/* @rodata_f64 0x41f0000000000000=ovl1_D_80099ea8 */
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

typedef struct FontLayer {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    s16 *positions;
    u8 pad14[8];
    f32 y;
    u8 pad20[8];
    f32 scaleY;
} FontLayer;

typedef struct Credits {
    u8 *text;
    u8 *script;
    f32 hold;
    u8 pad0C[9];
    u8 scrolls;
    u8 pad16[0x4A];
    u8 isLast;
} Credits;

extern f32 func_80077ca4(s32, u16, f32);
extern FontLayer *func_800799b0(s32, u16);
extern void func_80079a70(s32, u8 *, u16, s16, s16);
extern void func_80079ba0(s32, s32, s32);
extern s16 func_80079ec8(s32);

u32 ovl1_func_800b88cc(Credits *c) {
    u8 buf[0x80];
    s32 type = 0;
    f32 scale[16] = {0.75f, 0.5f, 0.4f};
    f32 groupY = 0.0f;
    u8 done = 0;
    s32 currLayer = -1;
    s32 len = -1;
    s16 groupSize = -1;
    s16 grp = 0;
    f32 curY;
    s32 prevType;
    u32 mask;
    f32 minY;
    f32 maxY;
    u32 i;
    FontLayer *l;
    u8 ch;

    func_80079ba0(2, 0x280, 0);
    curY = 0.0f;

    while (!done) {
        ch = *c->text++;
        if (ch == 0) {
            c->text = c->script;
            c->hold = 5.0f;
            break;
        }
        if (ch == '#') {
            ch = *c->text++;
            switch (ch) {
            case 's':
                prevType = type;
                ch = *c->text++;
                type = *c->text - '0';
                c->text++;
            flush:
                if (currLayer != -1) {
                    f32 x = -320.0f;
                    f32 dy;
                    s32 h;
                    if (groupSize == 2 && grp == 1) {
                        x = x - 128.0f;
                    }
                    if (groupSize == 2 && grp == 2) {
                        x = x + 128.0f;
                    }
                    if (groupSize == 3 && grp == 1) {
                        x = x - 213.0f;
                    }
                    if (groupSize == 3 && grp == 3) {
                        x = x + 213.0f;
                    }
                    func_80079a70(9, buf, currLayer, (s16)x, (s16)curY);
                    dy = func_80077ca4(9, currLayer, scale[prevType]);
                    l = func_800799b0(9, currLayer);
                    l->y -= dy;
                    h = l->positions[l->cols * 2 - 1] + func_80079ec8(9);
                    curY = l->y + (f32)h * l->scaleY;
                    curY += 5.0f;
                }
                currLayer++;
                len = 0;
                break;
            case 'p': {
                s32 gap;
                ch = *c->text++;
                gap = *c->text - '0';
                c->text++;
                curY += (f32)(gap * func_80079ec8(9)) * 0.5f;
                break;
            }
            case 'g':
                groupY = curY;
                ch = *c->text++;
                groupSize = *c->text - '0';
                c->text++;
                break;
            case 'e':
                curY = groupY;
                ch = *c->text++;
                grp = *c->text - '0';
                c->text++;
                break;
            case 'l':
                func_80079ba0(1, 0x280, 0);
                grp = 0;
                break;
            case 'r':
                func_80079ba0(0x10, 0x280, 0);
                grp = 0;
                break;
            case 'q':
                c->isLast = 1;
                break;
            case 'c':
                func_80079ba0(2, 0x280, 0);
                grp = 0;
                break;
            case 'm':
                ch = *c->text++;
                c->scrolls = *c->text++ - '0';
                if (c->scrolls == 1) {
                    return 0;
                }
                break;
            case '#': {
                u32 n = 0;
                ch = *c->text++;
                for (;;) {
                    u8 d;
                    ch = *c->text++;
                    d = ch - '0';
                    if (d < 10) {
                        n = n * 10 + d;
                    } else {
                        c->text--;
                        break;
                    }
                }
                c->hold = (f32)n;
                done = 1;
                prevType = type;
                goto flush;
            }
            }
        } else {
            buf[len++] = ch;
            buf[len] = 0;
        }
    }

    if (currLayer != 0) {
        if (currLayer != -1) {
            mask = (1U << currLayer) - 1;
        } else {
            mask = 0;
        }
    } else {
        mask = 0;
    }
    minY = 2000.0f;
    maxY = 0.0f;
    for (i = 0; i < 16; i++) {
        if (mask & (1U << i)) {
            f32 y;
            f32 bottom;
            l = func_800799b0(9, i);
            y = l->y;
            minY = (minY < y) ? minY : y;
            bottom = (f32)(l->positions[l->cols * 2 - 1] + func_80079ec8(9)) * l->scaleY + l->y;
            maxY = (bottom < maxY) ? maxY : bottom;
        }
    }
    for (i = 0; i < 16; i++) {
        if (mask & (1U << i)) {
            l = func_800799b0(9, i);
            l->y -= (maxY - minY) * 0.5f;
        }
    }
    return mask;
}

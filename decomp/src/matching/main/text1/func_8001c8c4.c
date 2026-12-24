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

typedef struct CacheNode {
    struct CacheNode *next;
    struct CacheNode *prev;
    u16 age;
    u16 padA;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 padF;
    u32 f10;
    s32 f14;
} CacheNode;

typedef struct {
    u32 w0;
    u32 w1;
} GfxCmd;

extern GfxCmd *func_80008338(void);
extern GfxCmd *func_8001c644(GfxCmd *, u16, s32);
extern u8 D_80105f98;
extern s32 D_80107fb8[1];
extern GfxCmd *D_80107fc4;
extern s32 *D_80107fec;
extern u8 D_8010c491;
extern u8 D_8010c500;
extern CacheNode **D_8011ab00;

GfxCmd *func_8001c8c4(GfxCmd *arg0, u16 arg1, s32 arg2) {
    CacheNode *node;
    CacheNode *found;

    if (D_80107fec == &D_80107fb8[D_8010c491] && (node = D_8011ab00[arg1]) != NULL) {
        u32 mode = arg2 & 7;
        u32 flag = D_8010c500 & 0x80;
        do {
            if (node->f10 == mode) {
                u8 c = node->fC;
                if (((c & 0x7F) == 2 && flag != 0) || (c == node->fE && flag == 0)) {
                    node->age = 0;
                    found = node;
                    goto have_found;
                }
            }
            node = node->next;
        } while (node != NULL);
    }
    found = NULL;
have_found:
    if (found == NULL) {
        arg0 = func_8001c644(arg0, arg1, arg2);
    } else {
        GfxCmd *cmd;
        if (arg0 >= D_80107fc4) {
            arg0->w0 = 0xB5000000;
            arg0->w1 = 0;
            arg0 = func_80008338();
        }
        cmd = arg0++;
        cmd->w0 = 0x06000000;
        cmd->w1 = found->f14 - 8;
        D_8010c500 = found->fC;
        D_80105f98 = found->fD;
    }
    return arg0;
}

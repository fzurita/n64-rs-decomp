/* @rodata_f32 0x41f00000=ovl1_D_800968cc 0x3f800000=ovl1_D_800968d0 0x437f0000=ovl1_D_800968d4 0x4f000000=ovl1_D_800968d8 */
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

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct ModelInst {
    u8 pad00[0xC];
    ListNode node;
} ModelInst;

typedef struct View {
    ListNode *root;
    u32 pad04;
    s32 f08;
} View;

typedef struct LevelObj {
    u32 f00;
    ModelInst *inst;
    u8 pad08[0x18];
} LevelObj;

extern void func_80003724(void);
extern void func_800097c4(void);
extern void func_80009e3c(void);
extern void func_8000a3a8(void);
extern void func_80011394(View *);
extern void func_8001277c(void);
extern s32 func_80058ea8(s32);
extern void func_8006e830(void);
extern void func_800779e4(s32, s32, u8);
extern void func_80078874(s32, f32, f32);
extern void ovl1_func_800a072c(void);
extern void ovl1_func_800a11d0(void);
extern void ovl1_func_800a16d8(void);
extern void ovl1_func_800a187c(void);
extern void ovl1_func_800a197c(f32);
extern void ovl1_func_800a2c78(f32);
extern void ovl1_func_800a3014(u8, u8, f32);
extern void ovl1_func_800a3650(f32);
extern u8 ovl1_func_800a52bc(s32, View *, f32);
extern f32 ovl1_func_800bd404(void);

extern u8 ovl1_D_800bee21;
extern u8 ovl1_D_800bee23;
extern s32 ovl1_D_800bee2c;
extern f32 ovl1_D_800bee5c;
extern f32 ovl1_D_800bee70;
extern f32 ovl1_D_800bee74;
extern View ovl1_D_800befe0;
extern s32 ovl1_D_800bf03c;
extern LevelObj ovl1_D_800bf050[4];
extern s32 ovl1_D_800bf304;
extern s32 ovl1_D_800bf308;
extern f32 ovl1_D_800bfa04;
extern f32 ovl1_D_800bfa08;

#define LINK_MODEL(m) \
    do { \
        if (((m)->node.next = ovl1_D_800befe0.root) != NULL) { \
            (m)->node.next->prev = &(m)->node; \
        } \
        (m)->node.prev = NULL; \
        ovl1_D_800befe0.root = &(m)->node; \
    } while (0)

s32 ovl1_func_800a0440(void) {
    ovl1_D_800bee70 = ovl1_func_800bd404();
    func_80003724();
    func_8006e830();
    ovl1_D_800bee74 += ovl1_D_800bee70 * 30.0f;
    func_8001277c();
    ovl1_func_800a2c78(ovl1_D_800bee70);
    ovl1_func_800a072c();
    ovl1_func_800a187c();
    ovl1_func_800a3650(ovl1_D_800bee70);
    func_80078874(ovl1_D_800bf304, ovl1_D_800bee5c, ovl1_D_800bee70);
    func_80078874(ovl1_D_800bf308, ovl1_D_800bee5c, ovl1_D_800bee70);
    ovl1_D_800bfa04 += ovl1_D_800bfa08 * ovl1_D_800bee70;
    if (ovl1_D_800bfa04 > 1.0f) {
        ovl1_D_800bfa04 = 1.0f;
    }
    if (ovl1_D_800bfa04 < 0.0f) {
        ovl1_D_800bfa04 = 0.0f;
    }
    ovl1_func_800a3014(ovl1_D_800bee21, ovl1_D_800bee23, ovl1_D_800bfa04);
    func_800779e4(2, 0, (u8)(ovl1_D_800bee5c * 255.0f));
    ovl1_func_800a197c(ovl1_D_800bee70);
    ovl1_D_800befe0.root = NULL;
    ovl1_func_800a11d0();
    LINK_MODEL(ovl1_D_800bf050[3].inst);
    LINK_MODEL(ovl1_D_800bf050[1].inst);
    LINK_MODEL(ovl1_D_800bf050[2].inst);
    LINK_MODEL(ovl1_D_800bf050[0].inst);
    func_800097c4();
    ovl1_D_800befe0.f08 = func_80058ea8(ovl1_D_800bf03c);
    func_80011394(&ovl1_D_800befe0);
    func_80009e3c();
    func_8000a3a8();
    ovl1_func_800a16d8();
    if (ovl1_func_800a52bc(ovl1_D_800bf03c, &ovl1_D_800befe0, ovl1_D_800bee70)) {
        { s32 r = 0xFFFFFE; if (ovl1_D_800bee2c != 0xFFFFFE) r = ovl1_D_800bee2c; return r; }
    }
    return 0xFFFFFF;
}

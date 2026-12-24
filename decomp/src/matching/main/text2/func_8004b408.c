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
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x14];
    void *verts;
} MeshObj;

typedef struct {
    char *name;
} ModelInst;

typedef struct {
    s16 f0;
    s16 type;
    ModelInst *inst;
    MeshObj **f8;
    MeshObj **fC;
    MeshObj **f10;
    MeshObj **engMesh[2];
    void *engVerts[2];
    s16 engState[2];
    u8 pad28[4];
    f32 f2C;
    f32 f30;
} CraftFx;

extern void *func_800020c0(s32, s32);
extern s32 func_80007e08(const char *, const char *);
extern void c_memcpy(void *, void *, s32);
extern s32 sprintf(char *, const char *, ...);
extern MeshObj **func_80050d5c(ModelInst *, const char *);
extern void func_80050e04(MeshObj *, u16, u16);

extern u16 D_80128840;

void func_8004b408(ModelInst *arg0, CraftFx *arg1) {
    char nameBuf[16];
    char *name = arg0->name;
    s16 type;
    s32 i;

    if (func_80007e08(name, "awing") != 0) {
        if (func_80007e08(name, "vwing") != 0) {
            if (func_80007e08(name, "xwing") != 0) {
                if (func_80007e08(name, "ywing") != 0) {
                    if (func_80007e08(name, "snowspeeder") != 0) {
                        if (func_80007e08(name, "falcon") != 0) {
                            if (func_80007e08(name, "tie_inter") != 0) {
                                if (func_80007e08(name, "koelsch") != 0) {
                                    if (func_80007e08(name, "t16") == 0) {
                                        type = 7;
                                    } else {
                                        type = -1;
                                    }
                                } else {
                                    type = 8;
                                }
                            } else {
                                type = 6;
                            }
                        } else {
                            type = 5;
                        }
                    } else {
                        type = 4;
                    }
                } else {
                    type = 3;
                }
            } else {
                type = 2;
            }
        } else {
            type = 1;
        }
    } else {
        type = 0;
    }

    arg1->type = type;
    if (type < 0) {
        return;
    }

    arg1->inst = arg0;
    arg1->f8 = func_80050d5c(arg0, "wnd_a");
    if (arg1->f8 != NULL) {
        (*arg1->f8)->flags &= ~8;
        func_80050e04(*arg1->f8, 0xFFFF, D_80128840);
    }

    arg1->fC = NULL;
    arg1->f10 = NULL;
    for (i = 0; i < 2; i++) {
        arg1->engVerts[i] = func_800020c0(0x80, 0);
        sprintf(nameBuf, "eng_%c", i + 'a');
        arg1->engMesh[i] = func_80050d5c(arg0, nameBuf);
        if (arg1->engMesh[i] != NULL) {
            (*arg1->engMesh[i])->flags &= ~8;
            c_memcpy(arg1->engVerts[i], (*arg1->engMesh[i])->verts, 0x80);
        }
        arg1->engState[i] = 0;
    }

    switch (arg1->type) {
    case 0:
        arg1->f2C = 3.0f;
        arg1->f30 = 5.625f;
        break;
    case 1:
        arg1->f2C = 3.0f;
        arg1->f30 = 4.5f;
        break;
    case 2:
        arg1->f2C = 1.875f;
        arg1->f30 = 3.75f;
        break;
    case 3:
        arg1->f2C = 2.25f;
        arg1->f30 = 3.375f;
        break;
    case 4:
        arg1->f2C = 2.625f;
        arg1->f30 = 3.5625f;
        break;
    case 5:
        arg1->f2C = 2.25f;
        arg1->f30 = 5.625f;
        break;
    case 6:
        arg1->f2C = 2.625f;
        arg1->f30 = 4.5f;
        break;
    case 8:
        arg1->fC = func_80050d5c(arg0, "crm_a");
        if (arg1->fC != NULL) {
            (*arg1->fC)->flags &= ~8;
        }
        arg1->f10 = func_80050d5c(arg0, "crm_b");
        if (arg1->f10 != NULL) {
            (*arg1->f10)->flags &= ~8;
        }
        /* fallthrough */
    case 7:
        arg1->f2C = 2.25f;
        arg1->f30 = 6.0f;
        if (((u32)arg1 << 1) & 1U) {
            arg1->f0 = i;
        }
        break;
    }
}

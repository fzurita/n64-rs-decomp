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

typedef struct { u8 pad[0xC]; u32 flags; } HalObj_8004f000;
typedef struct { u16 numNodes; u16 pad; HalObj_8004f000 *obj[1]; } Lod_8004f000;
typedef struct { u8 pad0[0x18]; Lod_8004f000 *lod[4]; u8 pad28[0x12]; u16 refCount; } ModelDef_8004f000;
typedef struct { ModelDef_8004f000 *def; void *lodDist; u16 flags; u8 lod; u8 sphereSlot; } ModelInst_8004f000;
extern void func_8000227c(void *);
extern u8 func_80012854(HalObj_8004f000 *);
extern u16 D_8012a0b2;
extern u16 D_8012a0b4;
extern u8 *D_8012a0b8;
extern u8 D_8012a0c0[];
extern u8 D_8012a120;
extern s32 D_8012a124;
extern u16 D_8012b030;
extern u8 D_8012b038[];
void func_8004f000(ModelInst_8004f000 *inst) {
    ModelDef_8004f000 *def = inst->def;
    if ((inst->flags & 0x1000) == 0) {
        def->refCount--;
        if (def->refCount == 0) {
            s32 lod;
            for (lod = 0; lod < 4 && def->lod[lod] != NULL; lod++) {
                HalObj_8004f000 **entry = def->lod[lod]->obj;
                s32 n;
                for (n = def->lod[lod]->numNodes; n > 0; n--) {
                    HalObj_8004f000 *obj;
                    while ((obj = *entry) != NULL) {
                        if (obj->flags & 0x10) {
                            func_80012854(obj);
                            obj->flags |= 8;
                        }
                        entry++;
                    }
                    entry++;
                }
            }
        }
    }
    if (inst->sphereSlot != 0) {
        D_8012b038[++D_8012b030] = inst->sphereSlot;
    }
    if (inst->flags & 0x80) D_8012a0b2--;
    if (inst->flags & 0x100) D_8012a0b4--;
    if (inst->flags & 4) {
        D_8012a0c0[D_8012a120++] = (u8)((u32)((u8 *)inst - D_8012a0b8) / 180U);
        D_8012a124--;
    } else if ((inst->flags & 1) == 0 || (inst->flags & 0x1000) != 0) {
        func_8000227c(inst);
    }
}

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

typedef struct { u8 pad[0xC]; u32 flags; } HalObj_8004f1dc;
typedef struct { u16 numNodes; u16 pad; HalObj_8004f1dc *obj[1]; } Lod_8004f1dc;
typedef struct { u8 pad0[0x18]; Lod_8004f1dc *lod[4]; u8 pad28[0x10]; u16 flags; } ModelDef_8004f1dc;
typedef struct { ModelDef_8004f1dc *def; } ModelInst_8004f1dc;
typedef struct { u16 next; u16 pad; ModelDef_8004f1dc *def; u32 unk8; } DirEntry_8004f1dc;
extern u8 func_80012854(HalObj_8004f1dc *);
extern DirEntry_8004f1dc D_80129bf0[];
extern u16 D_8012a080[25];
static inline void uncache_def(ModelDef_8004f1dc *def) {
    s32 lod;
    for (lod = 0; lod < 4 && def->lod[lod] != NULL; lod++) {
        HalObj_8004f1dc **entry = def->lod[lod]->obj;
        s32 n;
        for (n = def->lod[lod]->numNodes; n > 0; n--) {
            HalObj_8004f1dc *obj;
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
void func_8004f1dc(ModelInst_8004f1dc *arg0) {
    if (arg0 == NULL) {
        s32 b;
        for (b = 0; b < 25; b++) {
            s32 e = D_8012a080[b];
            while (e != 0xFFFF) {
                ModelDef_8004f1dc *def = D_80129bf0[e].def;
                if ((def->flags & 2) == 0) {
                    uncache_def(def);
                }
                e = D_80129bf0[e].next;
            }
        }
    } else {
        uncache_def(arg0->def);
    }
}

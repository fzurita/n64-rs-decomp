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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjFrame;

typedef struct {
    f32 m[9];
    Vec3f t;
} Matrix;

typedef struct {
    u16 mode;
    u16 parentId;
    ObjFrame *initFrame;
    Vec3f *offset;
    void *model;
    u16 pad10;
    s16 partIdx;
    u16 flags;
} AttachParams;

typedef struct {
    ObjFrame frame;
    Matrix relMtx;
    Vec3f offset;
    u16 parentId;
    u16 refNode;
    void *model;
    s16 partIdx;
    s16 mode;
    u16 flags;
} AttachVars;

typedef struct {
    u32 pad0;
    AttachVars *vars;
    ObjFrame *frame;
    u32 padC;
    u8 pad10[6];
    u16 id;
} GameObj;

typedef struct {
    GameObj *obj;
    u16 next;
    u16 pad6;
} RefEntry;

extern void c_memcpy(void *, void *, s32);
extern void func_80013c14(Matrix *, Matrix *, Matrix *);
extern void func_80013e38(Matrix *, Vec3f *, Vec3f *);
extern void func_8001700c(Matrix *, Matrix *);
extern u16 func_800359c8(s32);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern void func_80036498(u16);
extern void func_8004fde0(void *, s32, s32, s32 *, ObjFrame *, s32, s32);
extern void func_800513b0(Matrix *, ObjFrame *, f32);
extern void func_80051578(ObjFrame *, Matrix *);

extern RefEntry *D_80121780;
extern u16 D_8012a16e[];

#define GET_OBJ_FRAME(id) ((D_80121780[(id)].obj != NULL) ? D_80121780[(id)].obj->frame : NULL)

static inline u16 ref_get_id(u16 ref) {
    if (D_80121780[ref].next == 0xFFFF) return 0xFFFF; return D_80121780[D_80121780[ref].next].obj->id;
}

s32 func_800365a0(GameObj *arg0, u32 arg1, void *arg2) {
    AttachVars *vars = arg0->vars;
    u16 msg = (u16)arg1;
    ObjFrame *pf;
    Matrix pm;
    Matrix inv;
    Vec3f diff;
    ObjFrame rel;
    Matrix pm2;
    Matrix wm;
    s32 part;

    switch (msg) {
        case 1: {
            AttachParams *p = (AttachParams *)arg2;
            u16 ref;

            if (p->initFrame != NULL) {
                c_memcpy(&vars->frame, p->initFrame, sizeof(ObjFrame));
            }
            vars->frame.vel.x = vars->frame.vel.y = vars->frame.vel.z = 0.0f;
            arg0->frame = &vars->frame;
            arg0->padC = 0;
            func_80035a54(D_8012a16e[0], arg0);
            vars->flags = p->flags;
            vars->mode = p->mode;
            vars->model = p->model;
            vars->partIdx = p->partIdx;
            vars->parentId = p->parentId;

            switch (vars->mode) {
                case 0:
                    pf = GET_OBJ_FRAME(p->parentId);

                    func_800513b0(&pm, pf, 1.0f);
                    pm.t.x = pm.t.y = pm.t.z = 0.0f;
                    func_8001700c(&inv, &pm);
                    diff.x = vars->frame.pos.x - pf->pos.x;
                    diff.y = vars->frame.pos.y - pf->pos.y;
                    diff.z = vars->frame.pos.z - pf->pos.z;
                    func_80013e38(&inv, &diff, &rel.pos);
                    func_80013e38(&inv, &vars->frame.fwd, &rel.fwd);
                    func_80013e38(&inv, &vars->frame.up, &rel.up);
                    func_800513b0(&vars->relMtx, &rel, 1.0f);
                    break;
                case 1:
                    if (vars->flags & 1) {
                        vars->offset = *p->offset;
                    }
                    break;
                case 2:
                    pf = GET_OBJ_FRAME(p->parentId);
                    c_memcpy(&vars->frame, pf, sizeof(ObjFrame));
                    vars->offset = *p->offset;
                    break;
            }

            ref = 0xFFFF;
            if (vars->parentId != 0xFFFF) {
                u16 pid = vars->parentId;
                if (D_80121780[pid].obj != NULL) {
                    ref = func_800359c8(0);
                    if (ref != 0xFFFF) {
                        func_80035a54(ref, D_80121780[pid].obj);
                    }
                }
            }
            vars->refNode = ref;
            return 1;
        }

        case 2:
            if (vars->refNode != 0xFFFF) {
                func_80036498(vars->refNode);
                return 1;
            }
            return 1;

        case 3: {
            u16 ref = vars->refNode;
            if (ref != 0xFFFF) {
                u16 id = ref_get_id(ref);
                if (id == vars->parentId) {
                    switch (vars->mode) {
                        case 0:
                            pf = GET_OBJ_FRAME(id);
                            func_800513b0(&pm2, pf, 1.0f);
                            func_80013c14(&pm2, &vars->relMtx, &wm);
                            func_80051578(&vars->frame, &wm);
                            vars->frame.vel = pf->vel;
                            break;
                        case 1:
                            part = vars->partIdx;
                            func_8004fde0(vars->model, 0, 0, &part, &vars->frame, 0, 0);
                            if (vars->flags & 1) {
                                vars->frame.pos.x += vars->frame.fwd.x * vars->offset.x;
                                vars->frame.pos.y += vars->frame.fwd.y * vars->offset.y;
                                vars->frame.pos.z += vars->frame.fwd.z * vars->offset.z;
                            }
                            pf = GET_OBJ_FRAME(vars->parentId);
                            vars->frame.vel = pf->vel;
                            break;
                        case 2:
                            pf = GET_OBJ_FRAME(id);
                            func_800513b0(&pm2, pf, 1.0f);
                            func_80013e38(&pm2, &vars->offset, &vars->frame.pos);
                            vars->frame.fwd = pf->fwd;
                            vars->frame.up = pf->up;
                            vars->frame.vel = pf->vel;
                            break;
                        default:
                            return 1;
                    }
                    return 1;
                }
            }
            func_80036144(arg0->id);
            return 1;
        }
    }
    return 1;
}

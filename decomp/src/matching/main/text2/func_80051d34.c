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
extern float fabsf(float);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

typedef struct {
    f32 m[3][3];
    Vec3f t;
} Matrix;

typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    u8 pad8[0x14];
    Matrix local;
};

typedef struct {
    u8 pad0[8];
    void *source;
    u8 padC[0x50];
} HalObj;

typedef struct {
    u8 pad0[0x5C];
} HalShape;

typedef struct {
    f32 height;
    f32 speed;
    f32 offX;
    f32 offZ;
    f32 lastX;
    f32 lastZ;
    u8 cells[4][4];
    u8 pad28[0x10];
} CloudLayer;

typedef struct {
    HalNode nodes[50];
    HalObj objs[50];
    HalShape shapes[30];
    u8 pad2B98[0x18];
    CloudLayer layers[4];
} CloudVars;

typedef struct {
    u8 pad0[0xF00];
    CloudVars *clouds;
} SkyVars;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
} ObjFrame;

extern s16 func_80003b60(void);
extern void func_80013c14(Matrix *, Matrix *, Matrix *);
extern f32 func_80016ce0(f32);
extern u8 func_8001780c(void *, void *, Vec3f *, f32, void *);
extern f32 func_80017dc0(f32, f32);
extern void func_80017e4c(Matrix *, f32, f32, f32);
extern void func_800180f0(Matrix *, f32, f32, f32);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern void func_8001863c(Quat *, Matrix *);
extern f32 func_800188d0(Vec3f *);
extern f32 func_8002b2e0(f32);

extern f32 D_80092db0[];

void func_80051d34(HalNode **arg0, void *arg1, SkyVars *arg2, ObjFrame *arg3, Vec3f *arg4) {
    CloudVars *cv = arg2->clouds;
    HalShape *shapes = cv->shapes;
    s32 used = 0;
    s32 l;

    for (l = 0; l < 4; l++) {
        CloudLayer *layer = &cv->layers[l];
        Vec3f pos;
        Matrix lean;
        Matrix unusedMtx;
        Vec3f axis;
        Vec3f dir;
        Vec3f unusedV;
        Quat q;
        f32 tilt;
        f32 off;
        f32 cellZ;
        s32 i;
        s32 z;

        pos.y = arg4->y + layer->height;

        off = layer->offX + (arg4->x * layer->speed - layer->lastX);
        layer->offX = off;
        if (off < 0.0f) {
            layer->offX = 30.0f - func_80017dc0(-off, 30.0f);
            for (z = 0; z < 4; z++) {
                for (i = 3; i > 0; i--) {
                    layer->cells[z][i] = layer->cells[z][i - 1];
                }
                layer->cells[z][0] = 0xFF;
            }
        } else if (off > 30.0f) {
            layer->offX = func_80017dc0(off, 30.0f);
            for (z = 0; z < 4; z++) {
                for (i = 1; i < 4; i++) {
                    layer->cells[z][i - 1] = layer->cells[z][i];
                }
                layer->cells[z][i - 1] = 0xFF;
            }
        }
        layer->lastX = arg4->x * layer->speed;

        off = layer->offZ + (arg4->z * layer->speed - layer->lastZ);
        layer->offZ = off;
        if (off < 0.0f) {
            layer->offZ = 30.0f - func_80017dc0(-off, 30.0f);
            for (z = 3; z > 0; z--) {
                for (i = 0; i < 4; i++) {
                    layer->cells[z][i] = layer->cells[z - 1][i];
                }
            }
            for (i = 0; i < 4; i++) {
                layer->cells[0][i] = 0xFF;
            }
        } else if (off > 30.0f) {
            layer->offZ = func_80017dc0(off, 30.0f);
            for (z = 1; z < 4; z++) {
                for (i = 0; i < 4; i++) {
                    layer->cells[z - 1][i] = layer->cells[z][i];
                }
            }
            for (i = 0; i < 4; i++) { layer->cells[0][i + 12] = 0xFF; }
        }
        layer->lastZ = arg4->z * layer->speed;

        off = fabsf(arg3->fwd.y);
        if (off < 0.999f) {
            tilt = 1.0f - (func_80016ce0(off) * 0.63661975f);
            tilt = (1.0f - func_8002b2e0((0.5f - tilt) * 3.1415927f)) * 0.5f;
            dir.x = arg3->fwd.x;
            dir.y = 0.0f;
            dir.z = arg3->fwd.z;
            func_800188d0(&dir);
            axis.x = dir.z;
            axis.y = 0.0f;
            axis.z = -dir.x;
            func_800184c0(&q, &axis, D_80092db0[l] * tilt);
            func_8001863c(&q, &lean);
            func_80017e4c(&lean, arg3->pos.x, arg3->pos.y, arg3->pos.z);
        } else {
            tilt = 0.0f;
        }

        cellZ = -30.0f;
        for (i = 0; i < 16 && used < 50; cellZ += 30.0f) {
            f32 cellX = -30.0f;
            for (z = 0; z < 4; i++, z++, cellX += 30.0f) {
                if (layer->cells[0][i] == 0xFF) {
                    layer->cells[0][i] = func_80003b60() % 7;
                }
                pos.x = (arg4->x - layer->offX) + cellX;
                pos.z = (arg4->z - layer->offZ) + cellZ;
                if (func_8001780c(arg1, NULL, &pos, 30.0f, NULL)) {
                    HalNode *node = &cv->nodes[used];
                    HalNode *head;
                    cv->objs[used].source = &shapes[(l >= 3) ? (layer->cells[0][i] + 7) : layer->cells[0][i]];
                    func_800180f0(&node->local, 30.0f, 1.0f, 30.0f);
                    func_80017e4c(&node->local, pos.x, pos.y, pos.z);
                    if (tilt != 0.0f) {
                        func_80017e4c(&node->local, -arg3->pos.x, -arg3->pos.y, -arg3->pos.z);
                        func_80013c14(&lean, &node->local, &node->local);
                    }
                    head = *arg0;
                    node->next = head;
                    if (head != NULL) {
                        head->prev = node;
                    }
                    node->prev = NULL;
                    *arg0 = node;
                    used++;
                    if (used >= 50) {
                        break;
                    }
                }
            }
        }
    }
}

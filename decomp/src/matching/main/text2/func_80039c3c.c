typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern void func_80039668(Vec3f *, Vec3f *, Vec3f *, f32);

extern s8 D_80121980[64][64];
extern s8 D_80122980[64][64];
extern s32 D_80123980;
extern s32 D_80123984;
extern s32 D_80123988;
extern s32 D_8012398c;
extern f32 D_801279a0;

void func_80039c3c(Vec3f *arg0) {
    Vec3f pts[5];
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 scale;
    s32 i;
    s32 x;
    s32 z;
    s32 adj;

    scale = 512.0f / D_801279a0;
    minX = maxX = arg0[0].x;
    minZ = maxZ = arg0[0].z;

    for (i = 1; i < 5; i++) {
        if (arg0[i].x < minX) {
            minX = arg0[i].x;
        } else if (arg0[i].x > maxX) {
            maxX = arg0[i].x;
        }
        if (arg0[i].z < minZ) {
            minZ = arg0[i].z;
        } else if (arg0[i].z > maxZ) {
            maxZ = arg0[i].z;
        }
    }

    D_80123980 = (minX < 0.0f) ? ((s32)minX - 1) : (s32)minX;
    D_80123984 = (maxX >= 0.0f) ? ((s32)maxX + 1) : (s32)maxX;
    D_80123988 = (minZ < 0.0f) ? ((s32)minZ - 1) : (s32)minZ;
    D_8012398c = (maxZ >= 0.0f) ? ((s32)maxZ + 1) : (s32)maxZ;

    for (i = 0; i < 5; i++) {
        pts[i].x = arg0[i].x - D_80123980;
        pts[i].y = arg0[i].y;
        pts[i].z = arg0[i].z - D_80123988;
    }

    D_80123984 -= D_80123980;
    D_8012398c -= D_80123988;

    for (z = 0; z < D_8012398c; z++) {
        for (x = 0; x < D_80123984; x++) {
            D_80121980[z][x] = D_80122980[z][x] = -128;
        }
    }

    func_80039668(&pts[0], &pts[1], &pts[2], scale);
    func_80039668(&pts[0], &pts[2], &pts[3], scale);
    func_80039668(&pts[0], &pts[3], &pts[4], scale);
    func_80039668(&pts[0], &pts[4], &pts[1], scale);
    func_80039668(&pts[1], &pts[4], &pts[3], scale);
    func_80039668(&pts[3], &pts[2], &pts[1], scale);
}

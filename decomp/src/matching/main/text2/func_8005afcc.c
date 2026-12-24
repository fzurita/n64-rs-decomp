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

typedef struct { s32 id; void *data; } Song_8005afcc;
typedef struct { s32 id; char *name; } SongName_8005afcc;
extern void *func_800020c0(u32, s32);
extern s32 func_800051dc(s32, s32, s32, char *, s32);
extern u8 func_800053a0(s32, s32);
extern u32 func_8000548c(s32, char *);
extern u8 func_800055a0(s32, s32, s32, s32, u32, void *);
extern s32 sprintf(char *, const char *, ...);
extern const char D_800334f4[];
extern SongName_8005afcc D_80092ed4[];
extern s32 D_801288cc;
extern Song_8005afcc D_8012a5a0[16];
s32 func_8005afcc(s32 thread, s32 songId) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_8012a5a0[i].id == songId) {
            return 1;
        }
    }
    for (i = 0; i < 16; i++) {
        if (D_8012a5a0[i].id == -1) {
            s32 n;
            for (n = 0; D_80092ed4[n].id != -1; n++) {
                if (D_80092ed4[n].id == songId) {
                    char path[40];
                    u32 size;
                    s32 res;
                    sprintf(path, D_800334f4, D_80092ed4[n].name);
                    size = func_8000548c(D_801288cc, path);
                    D_8012a5a0[i].data = func_800020c0(size, 0);
                    res = func_800051dc(thread, 0, D_801288cc, path, 0);
                    func_800055a0(thread, 0, res, 0, size, D_8012a5a0[i].data);
                    func_800053a0(thread, res);
                    D_8012a5a0[i].id = songId;
                    return 1;
                }
            }
        }
    }
    return 0;
}

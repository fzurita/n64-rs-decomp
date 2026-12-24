
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct 
{
  u8 fmt;
  u8 pad1[3];
  u16 w;
  u16 h;
  u32 pad8;
  u8 pal[0x30];
  u8 pixels[1];
} FontImg;
typedef struct 
{
  u32 w[3];
} Vec3W;
typedef struct 
{
  u8 pad0[0x14];
  Vec3W v;
  u8 pad20[8];
} MatDesc;
typedef struct 
{
  void *pixels;
  u8 pad4[0x1C];
  void *pal;
  void *name;
  u16 w;
  u16 h;
  u8 f2c;
  u8 pad2d;
  u16 flags;
  u8 f30;
  u8 f31;
  u8 f32;
  u8 pad33[5];
} TexDesc;
extern s32 func_80004f24(const char *);
extern u32 func_8000548c(s32, const char *);
extern FontImg *func_800020c0(u32, u16);
extern s32 func_800051dc(s32, void *, s32, const char *, u16);
extern volatile unsigned short func_800055a0(s32, void *, s32, s32, u32, void *);
extern unsigned short func_800053a0(s32, s32);
extern u16 func_8001d284(MatDesc *, TexDesc *, s32);
extern void func_8000227c(void *);
extern s32 func_800050c4(s32);
extern const char D_80000a0c[];
extern const char D_80000a18[];
extern const char D_80000a24[];
extern Vec3W D_80000a30;
extern u8 g_dbg_font_ready;
extern s16 g_dbg_font_char_count;
extern u16 D_8011ab22;
extern u16 D_8011db2a;
extern u16 D_8011db2c;
void func_8001e844(s32 arg0)
{
  MatDesc mat;
  TexDesc tex;
  s32 drive;
  u16 tmp2;
  u32 sz;
  FontImg *buf;
  int tmp0;
  s32 fd;
  tmp0 = 0;
  g_dbg_font_ready = tmp0;
  g_dbg_font_char_count = 0;
  drive = func_80004f24(D_80000a0c);
  if (drive != (-1))
  {
    sz = func_8000548c(drive, D_80000a18);
    buf = func_800020c0(sz, 8);
    fd = func_800051dc(arg0, (void *) 0, drive, D_80000a18, 0);
    func_800055a0(arg0, (void *) 0, fd, 0, sz, buf);
    func_800053a0(arg0, fd);
    tex.pixels = buf->pixels;
    tex.pal = buf->pal;
    tex.name = (void *) D_80000a24;
    tex.w = buf->w;
    tmp2 = buf->h;
    tex.f2c = 1;
    tex.h = tmp2;
    tex.flags = buf->fmt | 0x4000;
    tex.f30 = 0;
    tex.f31 = 0;
    tex.f32 = 0;
    mat.v = D_80000a30;
    D_8011ab22 = func_8001d284(&mat, &tex, 1);
    func_8000227c(buf);
    func_800050c4(drive);
    D_8011db2a = 0x28;
    D_8011db2c = 0x10;
    g_dbg_font_ready = 1;
  }
}

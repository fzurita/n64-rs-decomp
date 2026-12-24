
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
typedef struct 
{
  u8 pad0[0x14];
  u16 f14;
  u16 f16;
  u8 pad18[0xC];
} Unk800bdc90;
extern Unk800bdc90 ovl1_D_800bdc90[];
extern s8 ovl1_D_800c0940;
s16 ovl1_func_800bbc5c(s32 arg0)
{
  u16 res = 0;
  u16 tmp0;
  tmp0 = ovl1_D_800bdc90[ovl1_D_800c0940].f16;
  if (((s16) arg0) < tmp0)
  {
    res = ovl1_D_800bdc90[ovl1_D_800c0940].f14;
  }
  return res;
}

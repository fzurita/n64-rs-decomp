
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
  void *ptr;
  u16 unk4;
  u16 unk6;
} Ref_800375e8;
extern Ref_800375e8 *D_80121780;
u16 func_800375e8(u16 arg0)
{
  Ref_800375e8 *tbl;
  u16 id;
  if ((arg0 == 0xFFFF) || ((tbl = D_80121780, (id = tbl[arg0].unk4) == 0xFFFF)))
  {
    return 0xFFFF;
  }
  return *((u16 *) (((u8 *) tbl[tbl[arg0].unk4].ptr) + 0x16));
}

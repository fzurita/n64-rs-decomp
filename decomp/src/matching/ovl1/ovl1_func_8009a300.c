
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
extern u8 func_8005a8d4(s32 *, void *, s32, s32, s32, s32);
typedef struct 
{
  s32 f00;
  s32 *f04;
  u8 pad08[0x38];
  u16 f40;
  u8 pad42[0x22F];
  u8 f271;
  u8 pad272[6];
} HangarEntry;
extern s32 ovl1_D_800be9d0;
extern HangarEntry *ovl1_D_800bedbc;
void ovl1_func_8009a300(u32 arg0)
{
  u16 idx = (u16) arg0;
  HangarEntry *e;
  u16 flags = (&ovl1_D_800bedbc[idx])->f40;
  if ((flags & 8) || func_8005a8d4(&ovl1_D_800be9d0, (&ovl1_D_800bedbc[idx])->f04 + 0xA, (*(&ovl1_D_800bedbc[idx])->f04) + 0x5C, (*(&ovl1_D_800bedbc[idx])->f04) + 0x68, (flags >> 4) & 1, (&ovl1_D_800bedbc[idx])->f00))
  {
    *((s32 *) (((s8 *) ovl1_D_800bedbc[idx].f04) + 0xC)) = ovl1_D_800be9d0;
    if (ovl1_D_800be9d0 != 0)
    {
      void *temp_v0 = ovl1_D_800bedbc[idx].f04;
      *((s32 **) (((s8 *) (*((s32 *) (((s8 *) temp_v0) + 0xC)))) + 4)) = (s32 *) (((u8 *) temp_v0) + 0xC);
    }
    *((s32 *) (((s8 *) ovl1_D_800bedbc[idx].f04) + 0x10)) = 0;
    ovl1_D_800be9d0 = (s32) (((u8 *) ovl1_D_800bedbc[idx].f04) + 0xC);
    ovl1_D_800bedbc[idx].f271 = 1;
    return;
  }
  ovl1_D_800bedbc[idx].f271 = 0;
}

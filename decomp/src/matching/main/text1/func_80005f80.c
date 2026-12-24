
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
extern s32 func_80005ca0();
extern s32 func_80007358();
extern s32 func_800074cc();
extern s32 osCreateMesgQueue();
extern s32 D_80102e78;
extern s32 D_80102e80;
extern s32 D_801042a0;
extern s32 D_801042a4;
extern volatile int D_801042a8;
extern s32 D_801042ac;
s32 func_80005f80(void)
{
  s32 (*tmp0)();
  s32 temp_v0;
  long tmp3;
  s32 (*tmp2)();
  osCreateMesgQueue(&D_80102e80, &D_80102e78, 1);
  temp_v0 = 0;
  D_801042a4 = temp_v0;
  D_801042a0 = temp_v0;
  tmp2 = &func_80005ca0;
  tmp2 = tmp2;
  tmp0 = tmp2;
  tmp3 = temp_v0;
  D_801042a8 = tmp3;
  temp_v0 = func_80007358(4, 0x200, 0x78, tmp0);
  D_801042ac = temp_v0;
  func_800074cc(temp_v0);
  return 1;
}

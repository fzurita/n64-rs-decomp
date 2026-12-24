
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
void func_80007ff0(s8 *arg0, s8 arg1, u32 arg2)
{
  s8 *var_v0;
  u32 var_v1;
  int tmp0;
  tmp0 = arg2 != 0;
  var_v1 = 0;
  if (tmp0)
  {
    var_v0 = arg0;
    do
    {
      var_v0 = arg0 + var_v1;
      *var_v0 = arg1;
      var_v1 += 1;
    }
    while (var_v1 < arg2);
  }
}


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
  u8 pad[7];
  u8 f7;
  u8 f8;
  u8 f9;
} S1710_80063e58;
typedef struct 
{
  u8 f0;
  u8 f1;
  u8 f2;
  s8 f3;
  s16 f4;
  u8 f6;
  u8 f7;
} Elem_80063e58;
typedef struct 
{
  u8 pad[0x52];
  Elem_80063e58 arr[16];
} S_80063e58;
extern u8 D_80121704;
extern S1710_80063e58 D_80121710;
extern S_80063e58 D_8012b160;
void func_80063e58(u32 arg0, s16 arg1, s8 arg2)
{
  u8 t;
  D_8012b160.arr[arg0 & 0xFF].f0 = D_80121710.f7;
  D_8012b160.arr[arg0 & 0xFF].f1 = D_80121710.f8;
  t = D_80121710.f9;
  D_8012b160.arr[arg0 & 0xFF].f3 = arg2;
  D_8012b160.arr[arg0 & 0xFF].f4 = arg1;
 do { D_8012b160.arr[arg0 & 0xFF].f2 = t; } while (0);
  D_8012b160.arr[arg0 & 0xFF].f6 = D_80121704;
}

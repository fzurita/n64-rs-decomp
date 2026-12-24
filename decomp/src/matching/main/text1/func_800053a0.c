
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
typedef struct ResMsg
{
  u16 type;
  u8 pad2[0xE];
  u16 *reply;
  s32 task;
  s32 handle;
  u8 pad1c[0xC];
} ResMsg;
extern u16 *func_80007654(s32);
extern s32 func_800076a8(s32, s32, ResMsg *, s32);
extern s32 func_800077a0(s32, u16 *);
extern s32 D_80102944;
extern ResMsg D_80102cf0[];
extern s32 D_80102e38;
extern s32 D_80102e40;
s32 func_800053a0(s32 arg0, s32 arg1)
{
  u16 reply[10];
  ResMsg *msg;
  u16 *recv;
  s32 idx;
  idx = D_80102e38;
  D_80102e38 = (D_80102e38 + 1) % 8;
  ;
  (&D_80102cf0[idx])->type = 0x8001;
  (&D_80102cf0[idx])->reply = reply;
  (&D_80102cf0[idx])->task = arg0;
  (&D_80102cf0[idx])->handle = arg1;
  reply[0] = 0x80FF;
  D_80102e40--;
  func_800076a8(arg0, D_80102944, &D_80102cf0[idx], 1);
  do
  {
    recv = func_80007654(arg0);
    if ((*recv) == 0x80FF)
    {
      break;
    }
    func_800077a0(arg0, recv);
  }
  while ((*recv) != 0x80FF);
  return 1;
}

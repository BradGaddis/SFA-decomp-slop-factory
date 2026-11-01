#pragma optimization_level 3
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
typedef unsigned long long u64;
typedef signed long long s64;
extern const f32 lbl_80386F20;
extern u32 fn_8015CDF8();
extern u32 fn_8015CE2C();
extern u32 fn_8015D1C4();
extern u32 fn_8015E974(u8 *, u32);
u32 fn_8002045C(u32 a0, u32 a1)
{
  u8 buf[0x10] __attribute__((aligned(16)));
  fn_8015D1C4();
  fn_8015CDF8();
  fn_8015CE2C();
  fn_8015E974((u8 *)(buf), (u32)(a1));
  *(f32 *)(((u8 *)(a0))) = (*(f32 *)(buf) / *(f32 *)(((u8 *)(buf) + 0xc)));
  *(f32 *)(((u8 *)(a0) + 0x4)) = (*(f32 *)(((u8 *)(buf) + 0x4)) / *(f32 *)(((u8 *)(buf) + 0xc)));
  *(f32 *)(((u8 *)(a0) + 0x8)) = (*(f32 *)(((u8 *)(buf) + 0x8)) / *(f32 *)(((u8 *)(buf) + 0xc)));
  if (*(f32 *)(((u8 *)(buf) + 0xc)) < lbl_80386F20)
  {
    *(f32 *)(((u8 *)(a0) + 0x8)) = (-*(f32 *)(((u8 *)(a0) + 0x8)));
    return (u32)-1;
  }
  return 0;
}

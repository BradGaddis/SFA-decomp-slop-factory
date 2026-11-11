typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef float f32;
typedef int M2C_UNK;

extern f32 fn_80070990(u32, u8 *, f32, f32);
extern u32 fn_8015D214(u8 *);
extern u32 fn_80019BE0();
extern void fn_80019A1C();
extern void fn_80019C50(u8 *);
extern void fn_80019808();
extern void fn_80019898();
extern void fn_80162610();
extern void fn_8001DA20();
extern f32 fn_8015ECE4(f32 *);
extern u32 fn_8016255C();
extern void fn_801625C0();
extern void fn_8015D2A4();
extern void fn_8015D484();
extern void fn_8015D660();
extern void fn_801621B0();
extern void fn_8008ABB4();
extern u32 fn_800198B8();
extern void fn_80019B90();

extern f32 lbl_8038A7E8;
extern f32 lbl_8038A804;
extern f32 lbl_8038A80C;

#define VL (*(volatile u16 *)(arg0 + 0x100))
#define F(t, off) (*(t *)(arg0 + (off)))

void fn_80123034(u32 arg0, f32 farg0, f32 farg1, f32 farg2)
{
  f32 v[3];
  f32 f31;
  f32 f30;
  f32 f0;
  f32 f1;
  f32 f2;
  s16 s1;
  s16 s2;
  s16 s3;
  M2C_UNK (*temp_r12)();

  f31 = fn_80070990(F(u32, 0xa8), (u8 *)(arg0 + 0x40), F(f32, 0xf0), farg1);
  f0 = F(f32, 0x184);
  if (f0 < f31) {
    f31 = f0;
  }
  if (lbl_8038A80C == f31) {
    VL = (u16)(VL & 0xfffffeff);
    return;
  }
  VL = (u16)(VL | 0x100);
  if (VL & 0x1000) {
    fn_80019BE0(fn_8015D214((u8 *)(arg0 + 0x40)));
    fn_80019A1C(0);
    fn_80019A1C(1);
    if (lbl_8038A80C == F(f32, 0xe8)) {
      fn_80019C50((u8 *)(arg0 + 0x190));
      fn_80019808(0, (u8 *)(arg0 + 0x1b8), (u8 *)(arg0 + 0x1a0));
      fn_80019898(0, 1);
    }
    else {
      fn_80162610(1);
      f30 = lbl_8038A804 * F(f32, 0xe8) + lbl_8038A804;
      fn_8001DA20(0, v);
      v[0] = F(f32, 0x70) - v[0];
      v[1] = F(f32, 0x74) - v[1];
      v[2] = F(f32, 0x78) - v[2];
      f1 = fn_8015ECE4(v);
      if (f1 < lbl_8038A80C) {
        f2 = -fn_8015ECE4(v);
      }
      else {
        f2 = fn_8015ECE4(v);
      }
      fn_801625C0(fn_8016255C(0, lbl_8038A80C, lbl_8038A7E8 * f2), f30, f30, f30);
    }
    s1 = F(s16, 0x1dc);
    if (s1 != 0) {
      fn_8015D2A4(s1);
    }
    s2 = F(s16, 0x1de);
    if (s2 != 0) {
      fn_8015D484(s2);
    }
    s3 = F(s16, 0x1e0);
    if (s3 != 0) {
      fn_8015D660(s3);
    }
    fn_801621B0(F(u32, 0xa8), f31);
    temp_r12 = (M2C_UNK (*)())F(u32, 0x1d8);
    if (temp_r12) {
      temp_r12(arg0);
    }
    fn_8008ABB4();
    fn_80162610(0);
    fn_800198B8(fn_800198B8());
    fn_80019B90();
  }
}

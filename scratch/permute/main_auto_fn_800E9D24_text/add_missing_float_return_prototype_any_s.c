typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef float f32;
typedef double f64;
typedef int M2C_UNK;

extern void fn_800EA074();
extern void fn_800EA180();
extern void fn_800D5908();
extern void fn_800D5B34();
extern void fn_800D5B0C();
extern u32 fn_801F9500();
extern u32 fn_8001DB04();
extern f64 __frsqrte(f64);
extern void fn_800D624C();
extern void fn_800D5A64();

extern u32 lbl_8025B080[];
extern u8 lbl_8025B030[];
extern u8 lbl_802A2B60[];

extern const f32 lbl_803897A0;
extern const f32 lbl_803897A4;
extern const f32 lbl_803897A8;
extern const f32 lbl_803897B0;
extern const f32 lbl_803897B8;
extern const f32 lbl_803897C8;
extern const f32 lbl_803897CC;
extern const f64 lbl_803897D0;

#define F(t, off) (*(t *)(arg0 + (off)))

void fn_800E9D24(u8 *arg0, f32 *arg1, s32 arg2, s32 arg3)
{
  f32 sp14;
  f32 sp10;
  f32 spC;
  s32 sp8;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f2;
  f32 temp_f3;
  f32 temp_f4;
  f32 temp_f6;
  f32 temp_f7;
  f32 var_f1;
  f32 var_f1_2;
  f32 var_f4;
  f32 var_f5;
  f32 var_f8;
  f64 var_f0;
  s32 temp_r29;
  s32 var_r6;
  u32 temp_r3;
  u8 temp_r0;
  u8 *temp_r5;

  var_f1 = lbl_803897B8;
  F(u32, 0x20) = (u32)fn_800EA180;
  F(u32, 0x2c) = (u32)fn_800EA074;
  if ((f32)arg2 < var_f1) {
  }
  else {
    var_f1 = lbl_803897A8;
    if ((f32)arg2 > var_f1) {
    }
    else {
      var_f1 = (f32)arg2;
    }
  }
  var_f1_2 = lbl_803897B8;
  temp_r29 = (s32)var_f1;
  if ((f32)arg3 < var_f1_2) {
  }
  else {
    var_f1_2 = lbl_803897C8;
    if ((f32)arg3 > var_f1_2) {
    }
    else {
      var_f1_2 = (f32)arg3;
    }
  }
  sp8 = lbl_8025B080[(s32)var_f1_2];
  fn_800D5908(arg0, &sp8, 0xffffffff);
  fn_800D5B34(arg0, 0);
  fn_800D5B0C(arg0, 1);
  F(s8, 0x4c) = (s8)(1 << temp_r29);
  F(f32, 0x3ec) = arg1[0];
  F(f32, 0x3f0) = arg1[1];
  F(f32, 0x3f4) = arg1[2];
  F(u32, 0x3f8) = 0;
  F(f32, 0x3fc) = lbl_803897B8 + ((lbl_803897A4 * (f32)fn_801F9500()) / lbl_803897B0);
  /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
  temp_r3 = fn_8001DB04(temp_r29);
  if (temp_r3 != 0) {
    var_r6 = 0;
    temp_r0 = *(u8 *)(lbl_802A2B60 + 0x13f);
    if (temp_r0 == 1) {
      var_r6 = 3;
    }
    else if (temp_r0 == 2) {
      var_r6 = 4;
    }
    else {
      temp_r0 = *(u8 *)(temp_r3 + 4);
      if (temp_r0 == 6) {
        var_r6 = 1;
      }
      else if (temp_r0 == 7) {
        var_r6 = 2;
      }
    }
    temp_r5 = lbl_8025B030 + (var_r6 * 0x10);
    var_f8 = *(f32 *)(temp_r5 + 0xc);
    if (*(u8 *)(lbl_802A2B60 + 0x153) == 1) {
      var_f8 = var_f8 * lbl_803897A0;
    }
    else {
      var_f8 = var_f8 * (lbl_803897CC / *(f32 *)(lbl_8025B030 + 0xc));
    }
    temp_f3 = arg1[1] - *(f32 *)(temp_r3 + 0x84);
    temp_f1 = arg1[0] - *(f32 *)(temp_r3 + 0x80);
    temp_f4 = arg1[2] - *(f32 *)(temp_r3 + 0x88);
    var_f5 = lbl_803897B8;
    spC = temp_f1;
    sp10 = temp_f3;
    sp14 = temp_f4;
    temp_f6 = (f32)temp_f3;
    temp_f7 = (f32)temp_f1;
    temp_f2 = (f32)temp_f4;
    temp_f1_2 = (temp_f2 * temp_f2) + ((temp_f7 * temp_f7) + (temp_f6 * temp_f6));
    if (temp_f1_2 != var_f5) {
      if (var_f5 == temp_f1_2) {
        var_f0 = lbl_803897D0;
      }
      else {
        var_f0 = (f64)temp_f1_2 * __frsqrte(temp_f1_2);
      }
      var_f5 = (f32)var_f0;
    }
    var_f4 = *(f32 *)(temp_r5 + 0);
    if (var_f5 < *(f32 *)(temp_r5 + 0)) {
    }
    else if (var_f5 > *(f32 *)(temp_r5 + 4)) {
      var_f4 = *(f32 *)(temp_r5 + 4);
    }
    else {
      var_f4 = var_f5;
    }
    fn_800D624C(arg0, (var_f4 * ((var_f8 - *(f32 *)(temp_r5 + 8)) / (*(f32 *)(temp_r5 + 4) - *(f32 *)(temp_r5 + 0)))) + *(f32 *)(temp_r5 + 8));
  }
  fn_800D5A64(arg0, 1, arg0 + 0x2e4, arg0 + 0x33c, 0, 0, 0, 0);
}

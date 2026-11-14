typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern u8 lbl_802D1920[];
extern u8 lbl_802D19A0[];
extern f32 lbl_80388E20;
extern f32 lbl_80388E3C;
extern s32 memcpy();
extern s8 *fn_80132D18();

void fn_800A6ED8(s32 p0, f32 pf0, f32 pf1, f32 pf2, f32 pf3, f32 pf4, f32 pf5) {
  s32 v0;
  *(u32 *)((char *)lbl_802D1920 + 8) = 0;
  *(u32 *)((char *)lbl_802D1920 + 4) = 0;
  *(f32 *)((char *)lbl_802D1920 + 28) = lbl_80388E3C;
  *(f32 *)((char *)lbl_802D1920 + 24) = lbl_80388E3C;
  v0 = memcpy(((char *)lbl_802D1920 + 44), lbl_802D19A0, 48, lbl_802D1920);
  *(f32 *)((char *)((char *)lbl_802D1920 + 44) + 0) = pf0;
  *(f32 *)((char *)lbl_802D1920 + 48) = pf1;
  *(f32 *)((char *)lbl_802D1920 + 52) = lbl_80388E20;
  *(f32 *)((char *)lbl_802D1920 + 56) = pf4;
  *(f32 *)((char *)lbl_802D1920 + 60) = pf2;
  *(f32 *)((char *)lbl_802D1920 + 64) = pf3;
  *(f32 *)((char *)lbl_802D1920 + 68) = lbl_80388E20;
  *(f32 *)((char *)lbl_802D1920 + 72) = pf5;
  *(f32 *)((char *)lbl_802D1920 + 88) = lbl_80388E20;
  *(f32 *)((char *)lbl_802D1920 + 84) = lbl_80388E20;
  *(f32 *)((char *)lbl_802D1920 + 80) = lbl_80388E20;
  *(f32 *)((char *)lbl_802D1920 + 76) = lbl_80388E20;
}

s32 fn_800A6FE8(s8 *p0) {
  s32 v0;
  s32 sum = 0;
  while (*p0 != 0) {
    p0 = fn_80132D18(p0, &v0);
    sum = v0 + (s8) * (u8 *)((char *)lbl_802D1920 + 0x26) + sum;
  }
  return (s32)((f32)sum * *(f32 *)((char *)lbl_802D1920 + 0x18));
}

s32 fn_800A7084(s8 *a) {
  s32 v;
  fn_80132D18(a, &v);
  return (s32)((f32)v * *(f32 *)((char *)lbl_802D1920 + 0x18));
}

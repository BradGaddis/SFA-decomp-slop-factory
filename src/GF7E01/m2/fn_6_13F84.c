#pragma optimization_level 3
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern const f32 lbl_6_rodata_A00;
extern const f32 lbl_6_rodata_C58;
extern const f32 lbl_6_rodata_C5C;
extern u8 lbl_6_rodata_BB4[];
extern u8 lbl_6_rodata_C48[];
extern u8 lbl_6_rodata_C64[];
extern u8 lbl_6_rodata_C70[];
extern u8 lbl_6_rodata_C74[];
extern u8 lbl_6_rodata_C7C[];
extern u8 lbl_6_rodata_C84[];
extern u8 lbl_6_rodata_C8C[];
extern u8 lbl_6_rodata_C94[];
extern u8 lbl_80222EE0[];
extern u8 lbl_802A2D0C[];

extern void fn_6_C1B8(s32, s32, s32, u8 *);
extern s32 fn_6_C108(s32, s32, u8 *);
extern s32 fn_6_17F1C(s32);
extern s32 fn_8001BC30(s32);
extern s32 fn_8001C924(s32);
extern u8 *fn_8001CAB4(s32);
extern s32 fn_8001CC7C(s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_800A6738(const char *, ...);
extern u32 fn_800A6CF4(u32, ...);
extern s32 fn_800A6FE8(char *);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A719C(s32, s32);
extern void fn_800A8774(u32, s32);
extern void fn_800A8E6C(u32, u32);
extern u32 fn_800A8E98(u32, u8 *, s32);
extern void fn_801F7320(char *, const u8 *, ...);

void fn_6_13F84(u8 *a0)
{
  char label[16];
  char text1[32];
  char text2[32];
  s32 c8;
  u8 *c5;
  s32 c6;
  s32 c7;
  s32 i;
  s32 n;
  s32 pct;
  s32 val2;
  s32 x;
  s32 c9;
  s32 state;
  u8 *e;

  fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
              *(f32 *)(a0 + 0xb8));
  fn_6_C1B8(0, 9, 640, lbl_6_rodata_C7C);
  fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
              lbl_6_rodata_A00);
  if (fn_8001CC7C(fn_6_C108(70, 54, lbl_6_rodata_C84)) == 0) return;
  switch (*(s8 *)(a0 + 0x50)) {
  case 0x74: break;
  default: return;
  }
  fn_800A719C(360, 54);
  if (fn_8001CC7C(fn_800A6CF4(160, fn_8001C924(*(s8 *)(a0 + 0x151)))) >= 2) {
    fn_800A1160(0x10020010, 330, 55, *(f32 *)(a0 + 0xb4));
    fn_800A1160(0x10020011, 520, 55, *(f32 *)(a0 + 0xb4));
  }
  fn_6_C1B8(30, 106, 360, lbl_6_rodata_C8C);
  fn_6_C1B8(412, 106, 194, lbl_6_rodata_C48);
  c5 = fn_8001CAB4(*(s8 *)(a0 + 0x151));
  c6 = fn_8001BC30((s32)c5);
  fn_800A1160(0x10020084, 190, 128, *(f32 *)(a0 + 0xb4));
  fn_800A1160(0x10020085, 190, 388, *(f32 *)(a0 + 0xb4));
  n = 0;
  for (i = 0; i < 7;) {
    x = n + *(s8 *)(a0 + 0x153);
    if (x >= c6) return;
    n++;
    c7 = fn_6_17F1C(x);
    if (c7 < 0) continue;
    fn_801F7320(label, lbl_6_rodata_C94, c7 + 1);
    c8 = (s32)(lbl_6_rodata_C5C * (f32)i + lbl_6_rodata_C58);
    fn_800A8E6C(60, c8);
    fn_800A8774(fn_800A8E98(*(u32 *)(a0 + 0x4c), (u8 *)label,
                ((u32)((1 - *(u8 *)(lbl_802A2D0C + 6)) | (*(u8 *)(lbl_802A2D0C + 6) - 1))) >> 31), 2);
    e = lbl_80222EE0 + c7 * 22;
    state = *(s8 *)(e + 1);
    switch (state) {
    case 3: {
      if (*(s32 *)(c5 + 0xf4) != 0)
        pct = (*(s32 *)(c5 + (*(s8 *)(e) << 2) + 0xf0)) * 100 / *(s32 *)(c5 + 0xf4);
      else
        pct = 0;
      if (state == 0) goto tail;
      switch (state) {
      case 1:
        fn_801F7320(text1, lbl_6_rodata_BB4, pct);
        break;
      case 2: {
        s32 t = (s32)*(f32 *)&pct;
        fn_801F7320(text1, lbl_6_rodata_C64, t / 3600, (t / 60) % 60, t % 60);
        break;
      }
      case 3:
        fn_801F7320(text1, lbl_6_rodata_C70, pct);
        break;
      case 4:
        fn_801F7320(text1, lbl_6_rodata_C74, pct >> 8, pct & 0xff);
        break;
      }
      c9 = fn_800A6FE8(text1);
      fn_800A719C(580 - c9, c8);
      fn_800A6738(text1);
    }
    break;
    default: {
      val2 = *(s32 *)(c5 + (*(s8 *)(e) << 2) + 0xf0);
      if (state == 0) goto tail;
      switch (state) {
      case 1:
        fn_801F7320(text2, lbl_6_rodata_BB4, val2);
        break;
      case 2: {
        s32 t = (s32)*(f32 *)&val2;
        fn_801F7320(text2, lbl_6_rodata_C64, t / 3600, (t / 60) % 60, t % 60);
        break;
      }
      case 3:
        fn_801F7320(text2, lbl_6_rodata_C70, val2);
        break;
      case 4:
        fn_801F7320(text2, lbl_6_rodata_C74, val2 >> 8, val2 & 0xff);
        break;
      }
      c9 = fn_800A6FE8(text2);
      fn_800A719C(580 - c9, c8);
      fn_800A6738(text2);
    }
    break;
    }
  tail:
    i++;
  }
}

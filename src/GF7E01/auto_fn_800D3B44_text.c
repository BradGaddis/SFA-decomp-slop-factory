#pragma optimization_level 3
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern u8 lbl_802B2900[];
extern f32 lbl_8038946C;

extern u32 fn_8003CFD0(u8 *, u32);
extern u32 fn_800EBD3C(u32, u32, f32, f32);
extern u32 fn_800EBFD4();
extern u32 fn_800EC044(u32);
extern u32 fn_800EC064(u32);
extern u32 fn_800EC084(u32);
extern u32 fn_800EC0A4(u32);
extern u32 fn_800EC0C4(u32);
extern u32 fn_800EC0E4(u32);

u32 fn_800D3B44(u8 *self, u32 arg)
{
  u32 t2;
  u32 t1;
  u32 t3;
  u32 t4;
  u32 t5;
  u32 t6;
  u32 t7;
  u32 t8;
  u32 t9;

  t1 = fn_800EBFD4();
  if (t1 != 0) goto L_BD8;

  if (*(u32 *)(self + 0x1A4) != 0) {
    fn_8003CFD0(lbl_802B2900, *(u32 *)(self + 0x1A4));
    *(u32 *)(self + 0x1A4) = 0;
  }
  *(u8 *)(self + 0x1A8) = 0;
  if (*(u8 *)(self + 0x1A8) != 0) {
    *(u32 *)(self + 0x18C) = 0;
    *(u32 *)(self + 0x190) = 0;
    *(u32 *)(self + 0x194) = 0;
    *(u32 *)(self + 0x198) = 0;
    *(u32 *)(self + 0x19C) = 0;
    *(u32 *)(self + 0x1A0) = 0;
    *(u16 *)(self + 0x44) = *(u16 *)(self + 0x44) | 0x800;
  } else {
    *(u16 *)(self + 0x44) = *(u16 *)(self + 0x44) & ~0x800;
  }
  t2 = 0;
  goto L_D0;

L_BD8:
  t2 = fn_800EBD3C(t1, arg, lbl_8038946C, lbl_8038946C);
  if (t2 == 0) {
    fn_8003CFD0(lbl_802B2900, t1);
    t2 = 0;
    goto L_D0;
  }

  t3 = fn_800EC0E4(t1);
  t4 = fn_800EC044(t1);
  if (*(u8 *)(t1 + 0x3A) != 0) {
    t5 = 0;
  } else {
    t5 = fn_800EC064(t1);
  }
  t6 = fn_800EC084(t1);
  t7 = fn_800EC0A4(t1);
  t8 = fn_800EC0C4(t1);
  t9 = *(u8 *)(t1 + 0x3B);
  if (*(u32 *)(self + 0x1A4) != 0) {
    fn_8003CFD0(lbl_802B2900, *(u32 *)(self + 0x1A4));
    *(u32 *)(self + 0x1A4) = 0;
  }
  *(u8 *)(self + 0x1A8) = t9;
  if (*(u8 *)(self + 0x1A8) != 0) {
    *(u32 *)(self + 0x18C) = t8;
    *(u32 *)(self + 0x190) = t7;
    *(u32 *)(self + 0x194) = t6;
    *(u32 *)(self + 0x198) = t5;
    *(u32 *)(self + 0x19C) = t4;
    *(u32 *)(self + 0x1A0) = t3;
    *(u16 *)(self + 0x44) = *(u16 *)(self + 0x44) | 0x800;
  } else {
    *(u16 *)(self + 0x44) = *(u16 *)(self + 0x44) & ~0x800;
  }
  *(u32 *)(self + 0x1A4) = t1;

L_D0:
  return t2;
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned char undefined1;
typedef unsigned int undefined4;

u8 *fn_80169320();

u32 fn_80160F48(undefined4 param_1, int param_2, u32 *param_3, u32 *param_4)
{
  int uVar1;
  u8 *p;
  int unaff_r31;

  p = fn_80169320();
  if (p == (u8 *)0) {
    return 0;
  }
  if ((int)*(u8 *)(p + 8) < 4) {
    if ((int)*(u8 *)(p + 8) >= 1) {
      goto done;
    }
  }
  unaff_r31 = *(u16 *)(p + 10);
  p = p + 0x20;
  if (param_2 >= unaff_r31) {
    return 0;
  }
  if (param_3 != (u32 *)0x0) {
    *param_3 = 0;
  }
  if (param_4 != (u32 *)0x0) {
    *param_4 = 0;
  }
  if (param_2 == -1) {
    for (uVar1 = unaff_r31; uVar1 != 0; uVar1 = uVar1 - 1) {
      if (param_3 != (u32 *)0x0) {
        *param_3 = *param_3 + (u32)*(u16 *)(p + 0x64);
      }
      if (param_4 != (u32 *)0x0) {
        *param_4 = *param_4 + (u32)*(u16 *)(p + 0x6c);
      }
      p = p + 0x80;
    }
  }
  else {
    p = p + param_2 * 0x80;
    if (param_3 != (u32 *)0x0) {
      *param_3 = (u32)*(u16 *)(p + 0x64);
    }
    if (param_4 != (u32 *)0x0) {
      *param_4 = (u32)*(u16 *)(p + 0x6c);
    }
  }
done:
  return unaff_r31;
}

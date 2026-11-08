#include "types.h"

extern u32 lbl_8022A188[];
extern s32 lbl_802B8708[];
extern u8 lbl_802B8980[];
extern s32 lbl_80385DA8;
extern s32 lbl_80385DAC;
extern s32 lbl_80385DB0;
extern s32 lbl_80385DB8;
extern s32 lbl_80385DBC;
extern s32 lbl_80385DC0;
extern u8 lbl_80386148;

extern void fn_80068098(void);
extern s32 fn_800C54D8(void);
extern s32 fn_8001A0C8(u32);
extern s32 fn_800C53EC(s32, u32);
extern s32 fn_8001A884(s32, u32, s32, u32);

u32 fn_80068420(u32 arg0)
{
  u8 *ent;
  s32 avail;
  s32 size;
  s32 m;
  s32 off;
  s32 i;
  s32 *p;

  if (lbl_80385DBC >= 8) {
    return -1;
  }
  if ((s32) arg0 < 0 || (s32) arg0 >= 0x4F) {
    lbl_80385DB8 = 1;
    return -1;
  }
  m = lbl_80385DA8;
  if (m >= 0x4F) {
    lbl_80385DB8 = 2;
    return -1;
  }
  p = lbl_802B8708;
  for (i = 0; i < m; i++) {
    if ((s32) arg0 == p[i]) {
      return 1;
    }
  }
  ent = lbl_802B8980 + (lbl_80385DBC * 0x10);
  avail = lbl_80385DB0 - lbl_80385DC0;
  if ((s8) lbl_80386148 != 0) {
    size = (fn_800C54D8() + 0x1F) & ~0x1F;
  } else {
    size = (fn_8001A0C8(lbl_8022A188[arg0]) + 0x1F) & ~0x1F;
  }
  if (size <= 0) {
    return -1;
  }
  if (size >= avail) {
    lbl_80385DB8 = 0x80;
    return -1;
  }
  off = lbl_80385DC0;
  *(s32 *) (ent + 4) = off;
  *(u32 *) (ent + 0) = arg0;
  *(s32 *) (ent + 8) = size;
  lbl_80385DBC++;
  if ((s8) lbl_80386148 != 0) {
    *(s32 *) (ent + 0xC) = fn_800C53EC(lbl_80385DAC + off, (u32) fn_80068098);
  } else {
    *(s32 *) (ent + 0xC) = fn_8001A884(lbl_80385DAC + off, lbl_8022A188[arg0], avail,
                                     (u32) fn_80068098);
  }
  lbl_80385DC0 = lbl_80385DC0 + size;
  return 0;
}

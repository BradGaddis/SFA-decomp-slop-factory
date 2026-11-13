typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
s32 l8(u32 idx, u8* p, u32 carry) {
  u8 c; s32 t; s8 d;
  while (idx != 0) { c = *--p; t = c + carry - 48; d = (s8)t; carry = d > 9;
    if (!carry) { if (d != 0) { *p = d + 48; break; } } idx--; }
  return carry;
}
s32 l9(s32 idx, u8* p, u32 carry) {
  u8 c; s32 t; s8 d;
  for (;;) { if (!(idx != 0)) break; c = *--p; t = c + carry - 48; d = (s8)t; carry = d > 9;
    if (!carry) { if (d != 0) { *p = d + 48; break; } } idx--; }
  return carry;
}

typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
s32 l6(s32 idx, u8* p, u32 carry) {
  u8 c; s32 t; s8 d;
  for (; idx != 0; idx--) {
    c = *--p; t = c + carry - 48; d = (s8)t; carry = d > 9;
    if (carry) continue;
    if (d != 0) { *p = d + 48; break; }
  }
  return carry;
}
s32 l7(s32 idx, u8* p, u32 carry) {
  u8 c; s32 t; s8 d;
  while (idx != 0) {
    c = *--p; t = c + carry - 48; d = (s8)t; carry = d > 9;
    if (carry) goto dec;
    if (d != 0) { *p = d + 48; break; }
dec:
    idx--;
  }
  return carry;
}

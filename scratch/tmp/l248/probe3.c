typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
s32 l3(s32 idx, u8* p, u32 carry) {
  u8 c; s32 t; s8 d;
  if (idx != 0) {
    do { c = *--p; t = c + carry - 48; d = (s8)t; carry = d > 9;
      if (!carry) { if (d != 0) { *p = d + 48; break; } } idx--;
    } while (idx != 0);
  }
  return carry;
}
s32 l4(s32 idx, u8* p, u32 carry) {
  u8 c; s32 t; s8 d;
  goto test;
body:
  c = *--p; t = c + carry - 48; d = (s8)t; carry = d > 9;
  if (!carry) { if (d != 0) { *p = d + 48; goto done; } }
  idx--;
test:
  if (idx != 0) goto body;
done:
  return carry;
}
s32 l5(s32 idx, u8* p, u32 carry) {
  u8 c; s32 t; s8 d;
  while (idx != 0) { c = *--p; t = c + carry - 48; d = (s8)t; carry = d > 9;
    if (!carry && d != 0) { *p = d + 48; break; } idx--; }
  return carry;
}

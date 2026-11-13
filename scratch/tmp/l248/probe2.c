typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
void f1(u8* p, u32 carry, s8* out) { *out = (s8)(*--p + carry - 48); }
void f2(u8* p, u32 carry, s8* out) { s32 t = *--p + carry - 48; *out = (s8)t; }
void f3(u8* p, u32 carry, s8* out) { u8 c = *--p; s32 t = c + carry - 48; *out = (s8)t; }
s32 loop1(s32 idx, u8* p, u32 carry) {
  u8 c; s32 t; s8 d;
  while (idx != 0) { c = *--p; t = c + carry - 48; d = (s8)t; carry = d > 9;
    if (!carry) { if (d != 0) { *p = d + 48; break; } } idx--; }
  return carry;
}
s32 loop2(s32 idx, u8* p, u32 carry) {
  u8 c; s32 t; s8 d;
  for (;;) { if (idx == 0) break; c = *--p; t = c + carry - 48; d = (s8)t; carry = d > 9;
    if (!carry) { if (d != 0) { *p = d + 48; break; } } idx--; }
  return carry;
}

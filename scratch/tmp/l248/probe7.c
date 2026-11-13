typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
u8* f1(u32 a, u8 b) { return (u8*)a + b + 0x6C; }
u8* f2(u32 a, u8 b) { u8* t = (u8*)a + b; return t + 0x6C; }
u8* f3(u32 a, u8 b) { u8* t = (u8*)a + b; if (t) return t + 0x6C; return 0; }
s32 f4(u8* p, u32 c) { u32 t = *--p + c; s32 d = t - 48; return d; }
s32 f5(u8* p, u32 c) { u32 t = *--p + c; u32 u = t - 48; return (s32)u; }

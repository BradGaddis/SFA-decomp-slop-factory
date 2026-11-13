typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
u8* g1(u32 a, u8 b) { u8* t; t = (u8*)a + b; return t + 0x6C; }
u8* g2(u32 a, u8 b) { u32 t; t = a + b; return (u8*)(t + 0x6C); }
u8* g3(u32 a, u8 b, u8 c) { u8* t; t = (u8*)a + b; if (b) return t + 0x6C; return (u8*)0; }

typedef unsigned int u32; typedef unsigned char u8;
u32 a1(u32 q, u32 w1){ return ((q & 1) << 11) | (((w1 & 0xFE) << 5) & 0x7E0); }
u32 a2(u32 q, u32 w1){ return ((q & 1) << 11) | ((w1 & 0xFE) * 32); }
u32 a3(u32 q, u32 w1){ return ((q & 1) << 11) + ((w1 & 0xFE) << 5); }
u32 a4(u32 q, u32 w1){ u32 t = (w1 & 0xFE); return ((q & 1) << 11) | (t << 5); }
u32 a5(u32 q, u32 w1){ u32 t = w1 & 0xFE; u32 u = t << 5; return u | ((q & 1) << 11); }
u32 a6(u32 q, u32 w1){ return ((q & 1) << 11) | ((w1 * 32) & 0x7E0); }
u32 a7(u32 q, u32 w1){ return ((q & 1) << 11) | ((w1 & 0xFE) << 5) & 0x7E0; }
u32 a8(u32 q, u32 w1){ u32 t = (w1 & 0xFE) << 5; return (t & 0x7E0) | ((q & 1) << 11); }

typedef unsigned int u32; typedef unsigned char u8;
u32 k1(u32 q, u8 w1){ u32 t = ((w1 & 0xFE) << 5) & 0x7E0; t |= (q & 1) << 11; return t; }
u32 k2(u32 q, u8 w1){ u32 m = w1 & 0xFE; u32 t = (m << 5) & 0x7E0; t |= (q & 1) << 11; return t; }
u32 k3(u32 q, u8 w1){ u32 t = ((w1 & 0xFE) << 5); t &= 0x7E0; t |= (q & 1) << 11; return t; }
u32 k4(u32 q, u8 w1){ u32 t = (w1 << 5) & 0x7E0; t |= (q & 1) << 11; return t; }
u32 k5(u32 q, u8 w1){ u8 m = w1 & 0xFE; u32 t = (m << 5) & 0x7E0; t |= (q & 1) << 11; return t; }

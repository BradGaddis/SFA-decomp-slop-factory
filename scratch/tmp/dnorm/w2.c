typedef unsigned int u32; typedef unsigned char u8;
u32 h1(u32 q, u8 w1){ u32 t = ((q & 1) << 11); t |= (w1 << 5) & 0x7E0; return t; }
u32 h2(u32 q, u8 w1){ u32 t = ((q & 1) << 11); return t | ((w1 << 5) & 0x7E0); }
u32 h3(u32 q, u8 w1){ u32 t = (w1 << 5) & 0x7E0; t |= ((q & 1) << 11); return t; }
u32 h4(u32 q, u32 w1){ u32 t = ((q & 1) << 11); t |= (w1 << 5) & 0x7E0; return t; }
u32 h5(u32 q, u8 w1){ return ((q & 1) << 11) | ((w1 & 0xFE) << 5); }

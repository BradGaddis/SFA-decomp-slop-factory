typedef unsigned int u32; typedef unsigned char u8;
u32 g1(u32 q, u32 w1){ return ((q & 1) << 11) | ((w1 & 0xFE) << 5); }
u32 g2(u32 q, u8 w1){ return ((q & 1) << 11) | ((w1 & 0xFE) << 5); }
u32 g3(u32 q, u32 w1){ return ((w1 & 0xFE) << 5) | ((q & 1) << 11); }
u32 g4(u32 q, u32 w1){ return ((q & 1) << 11) | ((w1 << 5) & 0x1FE0); }
u32 g5(u32 q, u32 w1){ return ((q & 1) << 11) | ((w1 << 5) & 0x7E0); }
u32 g6(u32 q, u32 w1){ return ((q & 1) << 11) + ((w1 & 0xFE) << 5); }
u32 g7(u32 q, u32 w1){ return (q * 2) & 0x1FC; }
u32 g8(u32 q, u32 w1){ return ((q & 0xFE) << 1); }
u32 g9(u32 q, u32 w1){ return (w1 >> 1) & 4; }

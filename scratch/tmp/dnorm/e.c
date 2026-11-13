typedef unsigned int u32;
u32 f1(u32 x){ return (x & 1) << 2; }
u32 f2(u32 x){ return (x >> 1) & 4; }
u32 f3(u32 x){ return (x & 4) >> 1; }
u32 f4(u32 x){ return (x << 2) & 4; }
u32 f5(u32 x){ return (x & 2) << 1; }
u32 f6(u32 x){ return (x >> 6) | ((x & 1) << 2); }
u32 f7(u32 x){ return ((x >> 6) & 3) | ((x & 1) << 2); }
u32 f8(u32 x){ return ((x >> 6) & 3) ^ ((x & 1) << 2); }

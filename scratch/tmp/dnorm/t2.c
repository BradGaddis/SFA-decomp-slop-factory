typedef unsigned int u32;
u32 f(u32 a){ u32 total, io, vo; total = io = vo = 0; return total+io+vo+a; }
u32 g(u32 a){ u32 total, io, vo; vo = 0; io = vo; total = vo; return total+io+vo+a; }
u32 h(u32 a){ u32 total, io, vo; io = 0; total = io; vo = io; return total+io+vo+a; }
u32 k(u32 a){ u32 total, io, vo; total = 0; vo = total; io = total; return total+io+vo+a; }

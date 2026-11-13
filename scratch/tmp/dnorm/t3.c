typedef unsigned int u32;
extern void use(u32,u32,u32);
void f(void){ u32 total, io, vo; total = io = vo = 0; use(total,io,vo); }
void g(void){ u32 total, io, vo; vo = 0; io = vo; total = vo; use(total,io,vo); }
void h(void){ u32 total, io, vo; io = 0; total = io; vo = io; use(total,io,vo); }
void k(void){ u32 total, io, vo; total = 0; vo = total; io = total; use(total,io,vo); }
void m(void){ u32 total, io, vo; total = 0; io = 0; vo = 0; use(total,io,vo); }

typedef unsigned int u32;
typedef unsigned char u8;
u32 g;
int a(u32 x){ u32 t=*(u32*)x; if (t > 0) { g=t; return 1;} return 0; }
int b(u32 x){ u32 t=*(u32*)x; if (t >= 1) { g=t; return 1;} return 0; }
int c(u32 x){ u32 t=*(u32*)x; if (t != 0U) { g=t; return 1;} return 0; }
int dd(u32 x){ u8 *t=*(u8**)x; if (t > 0) { g=(u32)t; return 1;} return 0; }
int ee(u32 x){ u32 t=*(u32*)x; if (t) { g=t; return 1;} return 0; }
int ff(u32 x){ u32 t=*(u32*)x; if ((s32)t < 0) { g=t; return 1;} return 0; }

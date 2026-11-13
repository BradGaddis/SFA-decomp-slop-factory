typedef unsigned int u32;
extern u32 g;
extern "C" int f(void *p);
extern "C" int f2(u32 v);
int t1(void *p) { if (p != 0) return 1; return 0; }
int t2(u32 v) { if (v != 0U) return 1; return 0; }
int t3(u32 v) { if ((u32)v > 0U) return 1; return 0; }
int t4(void *p) { if ((u32)p != 0U) return 1; return 0; }
int t5(u32 v) { return v ? 1 : 0; }

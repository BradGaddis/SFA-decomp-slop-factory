typedef unsigned int u32;
int t1(void *p) { if (p != 0) return 1; return 0; }
int t2(u32 v) { if (v != 0U) return 1; return 0; }
int t3(u32 v) { if ((u32)v > 0U) return 1; return 0; }
int t4(void *p) { if ((u32)p != 0U) return 1; return 0; }
int t5(u32 v) { return v ? 1 : 0; }
int t6(void *p) { if ((unsigned long)p != 0) return 1; return 0; }

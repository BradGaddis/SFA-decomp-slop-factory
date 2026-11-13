typedef unsigned int u32;
extern int sink(int);
int t1(void *p) { if (p != 0) return sink(1); return 0; }
int t2(u32 v) { if (v != 0U) return sink(1); return 0; }
int t3(void *p) { if ((u32)p == 0U) return 0; return sink(1); }
int t4(u32 v) { if (v) return sink(1); return 0; }
int t5(void *p) { if (p) return sink(1); return 0; }

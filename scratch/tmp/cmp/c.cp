typedef unsigned int u32;
extern int sink(int);
int a1(u32 v) { if (v > 0U) return sink(1); return 0; }
int a2(u32 v) { if (v >= 1U) return sink(1); return 0; }
int a3(u32 v) { if (0U != v) return sink(1); return 0; }
int a4(u32 v) { if ((int)v > 0) return sink(1); return 0; }
int a5(u32 v) { if ((u32)(v & 0xffffffffU) != 0U) return sink(1); return 0; }
int a6(void* p) { if ((u32)p > 0U) return sink(1); return 0; }
int a7(u32 v) { if (v != 0) return sink(1); return 0; }
